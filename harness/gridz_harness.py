#!/usr/bin/env python3
"""Runs classic Mac software in QEMU (PowerMac mac99) one guest tick at a time.

The guest runs with a deterministic instruction counter (-icount) and, during
`play`, under QEMU record/replay. A GDB write watchpoint on the Mac OS low-memory
global Ticks (0x16A) stops the VM each time the 60 Hz tick counter changes. While
the VM is stopped the harness captures the screen, low memory, registers, and any
named memory regions, then injects the inputs scheduled for that tick.

Subcommands:
  prepare   Boot a user-supplied Mac OS 9 disk with the Gridz CD attached, let a
            person (VNC) get the game to the start point, then save snapshot "start".
  play      Load "start", play an input script tick by tick, capture every tick,
            and write a QEMU replay log.
  replay    Re-run a play's replay log and capture again (proves determinism).
  compare   Compare the captures of two runs tick by tick.
"""
import argparse
import hashlib
import json
import os
import re
import select
import shutil
import socket
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
# GRIDZ_WORK selects another machine (its machine.json, disk overlay and "start" snapshot),
# such as one with a bigger display; QEMU itself always comes from harness/work.
WORK = os.environ.get("GRIDZ_WORK") or os.path.join(HERE, "work")
MACHINE_JSON = os.path.join(WORK, "machine.json")

# Mac OS low-memory globals read on every tick (big-endian).
LOWMEM = {
    "RndSeed": (0x156, 4),   # system random seed (QuickDraw's own seed lives in the app's QD globals)
    "Ticks": (0x16A, 4),
    "MBState": (0x172, 1),   # 0x80 = button up
    "KeyMap": (0x174, 16),
    "MTemp": (0x828, 4),     # cursor position as Point (v, h)
    "RawMouse": (0x82C, 4),
    "Mouse": (0x830, 4),
}
TICKS_ADDR = 0x16A

# Stock QEMU drops input sent while the VM is paused; build_qemu.sh builds one that queues it.
QEMU = os.path.join(HERE, "work", "qemu", "bin", "qemu-system-ppc")


# ---------------------------------------------------------------- QMP client

class QMP:
    def __init__(self, path, timeout=60, proc=None):
        self.sock = socket.socket(socket.AF_UNIX)
        deadline = time.time() + timeout
        while True:
            try:
                self.sock.connect(path)
                break
            except OSError:
                if proc is not None and proc.poll() is not None:
                    log = os.path.join(os.path.dirname(path), "qemu.log")
                    sys.exit(f"QEMU exited during startup:\n{open(log).read()}")
                if time.time() > deadline:
                    raise
                time.sleep(0.1)
        self.f = self.sock.makefile("rwb")
        self._read()  # greeting
        self.cmd("qmp_capabilities")

    def _read(self):
        line = self.f.readline()
        if not line:
            raise EOFError("QMP closed")
        return json.loads(line)

    def cmd(self, name, **args):
        self.f.write(json.dumps({"execute": name, "arguments": args}).encode() + b"\n")
        self.f.flush()
        while True:
            msg = self._read()
            if "return" in msg:
                return msg["return"]
            if "error" in msg:
                raise RuntimeError(f"QMP {name}: {msg['error']}")
            # asynchronous events are ignored

    def hmp(self, line):
        return self.cmd("human-monitor-command", **{"command-line": line})


# ---------------------------------------------------------- GDB remote client

class GDB:
    def __init__(self, path, timeout=60):
        self.sock = socket.socket(socket.AF_UNIX)
        deadline = time.time() + timeout
        while True:
            try:
                self.sock.connect(path)
                break
            except OSError:
                if time.time() > deadline:
                    raise
                time.sleep(0.1)
        self.buf = b""
        self.kick = None
        self.cmd("?")

    def _recv_byte(self):
        while not self.buf:
            # Under record/replay QEMU's main loop can miss a wakeup: an idle guest's
            # virtual clock stops warping, and gdbstub requests go unanswered until
            # some other socket activity wakes the loop. After 20 ms of silence,
            # self.kick sends a QMP query to wake it. With sleep=off the clock warps
            # straight to the next timer deadline, so when the kick arrives doesn't
            # change what the guest sees.
            if self.kick and not select.select([self.sock], [], [], 0.02)[0]:
                self.kick()
                continue
            chunk = self.sock.recv(65536)
            if not chunk:
                raise EOFError("gdbstub closed")
            self.buf += chunk
        b, self.buf = self.buf[:1], self.buf[1:]
        return b

    def _send(self, data):
        pkt = b"$" + data.encode() + b"#" + b"%02x" % (sum(data.encode()) & 0xFF)
        while True:
            self.sock.sendall(pkt)
            ack = self._recv_byte()
            while ack not in (b"+", b"-"):
                ack = self._recv_byte()
            if ack == b"+":
                return

    def _recv_packet(self):
        while self._recv_byte() != b"$":
            pass
        data = b""
        while True:
            c = self._recv_byte()
            if c == b"#":
                break
            data += c
        self._recv_byte(), self._recv_byte()  # checksum
        self.sock.sendall(b"+")
        return data.decode()

    def cmd(self, data):
        self._send(data)
        return self._recv_packet()

    def read_phys(self, addr, size):
        """Reads guest physical memory, whatever the CPU's current mapping is."""
        self.cmd("Qqemu.PhyMemMode:1")
        try:
            return self.read(addr, size)
        finally:
            self.cmd("Qqemu.PhyMemMode:0")

    def read(self, addr, size):
        out = b""
        while size:
            n = min(size, 0x400)
            reply = self.cmd(f"m{addr:x},{n:x}")
            if reply.startswith("E"):
                raise RuntimeError(f"gdb read {addr:#x}: {reply}")
            out += bytes.fromhex(reply)
            addr += n
            size -= n
        return out

    def write(self, addr, data):
        reply = self.cmd(f"M{addr:x},{len(data):x}:{data.hex()}")
        if reply != "OK":
            raise RuntimeError(f"gdb write {addr:#x}: {reply}")

    def regs(self):
        raw = bytes.fromhex(self.cmd("g"))
        r = {f"r{i}": int.from_bytes(raw[4 * i:4 * i + 4], "big") for i in range(32)}
        base = 32 * 4  # QEMU's ppc core register set: GPRs, then these (FPRs are a separate feature)
        for i, name in enumerate(["pc", "msr", "cr", "lr", "ctr", "xer"]):
            r[name] = int.from_bytes(raw[base + 4 * i:base + 4 * i + 4], "big")
        return r


# -------------------------------------------------------------- QEMU launch

def qemu_args(m, run_dir, rr=None, extra_display=None):
    """Builds the QEMU command line. Every run of one machine uses the same args."""
    w, h, depth = m["resolution"].split("x")
    rr_opts = ""
    if rr:
        rr_opts = f",rr={rr},rrfile={os.path.join(run_dir, 'replay.bin')}"
    disk = os.path.join(run_dir, "machine.qcow2")
    args = [
        QEMU,
        "-M", f"mac99,via={m['via']}",
        "-m", str(m["ram_mb"]),
        "-g", f"{w}x{h}x{depth}",
        "-prom-env", "boot-args=-v" if m.get("verbose_boot") else "auto-boot?=true",
        "-prom-env", "vga-ndrv?=true",
        "-boot", "c",
        "-rtc", f"base={m['rtc_base']},clock=vm",
        "-icount", f"shift={m['icount_shift']},align=off,sleep=off{rr_opts}",
        "-net", "none",
        "-serial", "none",
        "-qmp", f"unix:{os.path.join(run_dir, 'qmp.sock')},server=on,wait=off",
        "-chardev", f"socket,id=gdb0,path={os.path.join(run_dir, 'gdb.sock')},server=on,wait=off",
        "-gdb", "chardev:gdb0",
        "-S",
    ]
    if m["via"] == "pmu":
        args += ["-device", "usb-kbd", "-device", "usb-mouse"]
    # Record/replay requires every block device to go through blkreplay.
    drives = [(disk, "qcow2", False)] + [(p, "raw", True) for p in m["extra_disks"]]
    for i, (path, fmt, ro) in enumerate(drives):
        ro_opt = ",read-only=on" if ro else ""
        if rr:
            args += ["-drive", f"file={path},format={fmt},if=none,id=raw{i}{ro_opt}",
                     "-drive", f"driver=blkreplay,if=none,image=raw{i},id=d{i}{ro_opt}"]
        else:
            args += ["-drive", f"file={path},format={fmt},if=none,id=d{i}{ro_opt}"]
        # The OS disk is a hard disk on the first IDE bus; the Gridz image is a CD-ROM on the second.
        dev = "ide-cd" if ro else "ide-hd"
        args += ["-device", f"{dev},drive=d{i},bus=ide.{min(i, 1)},unit={max(i - 1, 0)}"]
    args += ["-display", extra_display or "none"]
    return args


def start_qemu(m, run_dir, rr=None, display=None):
    for s in ("qmp.sock", "gdb.sock"):
        try:
            os.unlink(os.path.join(run_dir, s))
        except FileNotFoundError:
            pass
    args = qemu_args(m, run_dir, rr, display)
    with open(os.path.join(run_dir, "qemu_args.json"), "w") as f:
        json.dump(args, f, indent=1)
    log = open(os.path.join(run_dir, "qemu.log"), "w")
    proc = subprocess.Popen(args, stdout=log, stderr=subprocess.STDOUT)
    return proc


def machine_disk(m):
    """The machine's disk overlay, which holds its "start" snapshot."""
    return os.path.join(m.get("work", WORK), "machine.qcow2")


def load_machine():
    if not os.path.exists(MACHINE_JSON):
        sys.exit(f"{MACHINE_JSON} is missing: run `prepare` first.")
    with open(MACHINE_JSON) as f:
        return json.load(f)


def fresh_run_dir(name):
    run_dir = os.path.join(HERE, "out", name)
    if os.path.exists(run_dir):
        shutil.rmtree(run_dir)
    os.makedirs(os.path.join(run_dir, "frames"))
    return run_dir


# ---------------------------------------------------------------- prepare

def cmd_prepare(a):
    os.makedirs(WORK, exist_ok=True)
    gridz_img = os.path.join(WORK, "gridz15.img")
    if not os.path.exists(gridz_img):
        sys.exit("Run harness/fetch_gridz.sh first.")
    os_disk = os.path.abspath(a.os_disk)
    fmt = subprocess.run(["qemu-img", "info", "--output=json", os_disk],
                         capture_output=True, text=True, check=True)
    base_fmt = json.loads(fmt.stdout)["format"]
    m = {
        "os_disk": os_disk,
        "via": a.via,
        "ram_mb": a.ram,
        "resolution": a.resolution,
        "icount_shift": a.icount_shift,
        "rtc_base": a.rtc_base,
        "extra_disks": [gridz_img],
        "snapshot": "start",
        # Mac OS 9 maps logical page 0 (low memory) to physical 0x4000, but the CPU is often
        # stopped in nanokernel or interrupt context where logical 0 is unmapped or elsewhere.
        "lowmem_phys": int(a.lowmem_phys, 0),
    }
    # The machine image is a qcow2 overlay; the user's disk is never written.
    machine = os.path.join(WORK, "machine.qcow2")
    if os.path.exists(machine) and not a.reset:
        print(f"Reusing {machine} (pass --reset to start over from the OS disk).")
    else:
        subprocess.run(["qemu-img", "create", "-q", "-f", "qcow2", "-F", base_fmt,
                        "-b", os_disk, machine], check=True)
    with open(MACHINE_JSON, "w") as f:
        json.dump(m, f, indent=1)

    proc = start_qemu(m, WORK, rr=None, display=a.display)
    qmp = QMP(os.path.join(WORK, "qmp.sock"), proc=proc)
    qmp.cmd("cont")
    # QEMU's QMP socket takes one client at a time; disconnect so other tools can drive the VM.
    qmp.f.close()
    qmp.sock.close()
    print(f"QEMU is running ({a.display}). Boot Mac OS, install/launch Gridz from the 'Gridz 1.5' disk,")
    print("and stop at the screen where recordings should start. Then press Enter here.")
    input()
    qmp = QMP(os.path.join(WORK, "qmp.sock"), proc=proc)
    qmp.cmd("stop")
    print(qmp.hmp("savevm start") or "Saved snapshot 'start'.")
    qmp.cmd("quit")
    proc.wait()
    settle_snapshot(m)


def settle_snapshot(m, limit=20000):
    """Re-saves snapshot "start" once guest USB input works when loaded the harness's way.

    After loading a snapshot taken from a free-running VM, Mac OS 9 ignores USB
    input for about 5000 ticks. A snapshot saved after input recovers takes input
    from its first tick. A ten-pixel mouse probe detects recovery; the probe is
    undone before saving.
    """
    run_dir = fresh_run_dir("settle")
    shutil.copy(machine_disk(m), os.path.join(run_dir, "machine.qcow2"))
    proc, sess = open_session(m, run_dir, None, {}, False)
    try:
        for delta in (1, -1):
            sess.step()
            start = sess.mouse()
            sess.send(f"mouse_move {10 * delta} 0", {"type": "settle"})
            while sess.mouse() == start:
                if sess.tick > limit:
                    sys.exit("guest input never recovered after loadvm")
                sess.step()
                if sess.tick % 1000 == 0:
                    print(f"tick {sess.tick}: waiting for guest input", flush=True)
        print(f"Guest input works after {sess.tick} ticks; saving snapshot 'start' from here.")
        sess.gdb.cmd(f"z2,{TICKS_ADDR:x},4")
        sess.gdb.cmd("D")
        sess.qmp.cmd("stop")
        reply = sess.qmp.hmp("savevm start")
        if reply.strip():
            raise RuntimeError(reply)
    finally:
        stop_qemu(proc, sess)
    shutil.move(os.path.join(run_dir, "machine.qcow2"), os.path.join(WORK, "machine.qcow2"))


# ------------------------------------------------------------- tick engine

QCODES = {c: c for c in "abcdefghijklmnopqrstuvwxyz0123456789"}
QCODES.update({" ": "spc", "\n": "ret", ";": "semicolon", "-": "minus", "=": "equal",
               ",": "comma", ".": "dot", "/": "slash", "'": "apostrophe"})
SHIFTED = {":": ";", "@": "2", "!": "1", "+": "=", "_": "-", "\"": "'", "?": "/",
           "<": ",", ">": ".", "(": "9", ")": "0", "*": "8", "#": "3", "$": "4", "%": "5"}


def key_combos(text):
    """Expands typed text to sendkey combos such as "shift-a"."""
    out = []
    for ch in text:
        shift = ch.isupper() or ch in SHIFTED
        q = QCODES[SHIFTED.get(ch, ch.lower())]
        out.append(f"shift-{q}" if shift else q)
    return out


def resolve(expr, code_base=None):
    """Turns "0x1234" or "code+0x5d7d0" (an offset in the app's PEF code section) into an address."""
    expr = str(expr)
    if expr.startswith("code+"):
        if code_base is None:
            sys.exit(f"{expr} needs --code-base (run `locate` to find it)")
        return int(str(code_base), 0) + int(expr[5:], 0)
    return int(expr, 0)


def gprs(regs):
    """The registers an interrupt handler restores: r0-r31, pc, and lr."""
    return tuple(regs[f"r{i}"] for i in range(32)) + (regs["pc"], regs["lr"])


def region_addr(expr, regs):
    """Region addresses may be relative to a register at the stop, such as "r2+0x668c" (r2 = the TOC)."""
    expr = str(expr)
    if expr in regs:
        return regs[expr]
    for sign in "+-":
        reg, _, off = expr.partition(sign)
        if off and reg in regs:
            return (regs[reg] + (1 if sign == "+" else -1) * int(off, 0)) & 0xFFFFFFFF
    return int(expr, 0)


class Session:
    def __init__(self, run_dir, qmp, gdb, regions, capture_screens=True, frame_pcs=(), ret_hooks=None,
                 lowmem_phys=None, pokes=()):
        self.run_dir, self.qmp, self.gdb = run_dir, qmp, gdb
        self.pokes = [dict(p) for p in pokes]  # writes applied once, at the first hit of their pc; see --poke
        self.lowmem_phys = lowmem_phys
        self.frame_pcs = set(frame_pcs)
        self.poke_pcs = {p["pc"] for p in pokes}
        self.ret_hooks = ret_hooks or {}  # function entry -> name; logs r3 when the call returns
        self.pending = {}  # return address -> (hook name, registers at entry)
        self.next_pcs = {}  # hook pc -> where a completed step from it lands
        self.interrupted = None  # general registers at a breakpoint whose step an interrupt cut short
        self.hook_log = open(os.path.join(run_dir, "hooks.jsonl"), "w")
        self.regions = regions
        self.capture_screens = capture_screens
        self.state_log = open(os.path.join(run_dir, "state.jsonl"), "w")
        self.input_log = open(os.path.join(run_dir, "inputs_applied.jsonl"), "w")
        self.key_log = open(os.path.join(run_dir, "keys.jsonl"), "w")
        self.last_keymap = None
        self.last_ticks = None
        self.tick = -1
        self.typing = []  # pending sendkey combos
        self.frame_log = open(os.path.join(run_dir, "frames.jsonl"), "w")
        self.frame = -1
        self.frame_ticks = None
        self.full_regs_pcs = set()  # frame hooks that log all 32 GPRs (the --window-hook ones)

    def log_frame(self, regs):
        ticks = int.from_bytes(self.low(TICKS_ADDR, 4), "big")
        self.frame += 1
        rec = {"frame": self.frame, "tick": self.tick, "guest_ticks": ticks,
               "dt": None if self.frame_ticks is None else ticks - self.frame_ticks,
               "icount": self.icount(), "pc": regs["pc"], "lr": regs["lr"], "r3": regs["r3"], "r4": regs["r4"],
               "r5": regs["r5"], "r6": regs["r6"], "r7": regs["r7"], "r8": regs["r8"], "r9": regs["r9"],
               "r10": regs["r10"], "r12": regs["r12"], "r1": regs["r1"], "r29": regs["r29"]}
        if regs["pc"] in self.full_regs_pcs:
            rec["gprs"] = [regs[f"r{i}"] for i in range(32)]
        self.frame_ticks = ticks
        rec["regions"] = self.read_regions(regs, regs["pc"], False)
        if not rec["regions"]:
            del rec["regions"]
        self.frame_log.write(json.dumps(rec, separators=(",", ":")) + "\n")
        self.frame_log.flush()

    def read_regions(self, regs, pc, at_return):
        """Reads the regions meant for a stop at pc: those without "at", or whose "at" lists pc.
        At a ret hook's return (at_return), only the "ret" regions for its entry pc, read with
        the registers it had at entry."""
        regions = {}
        for name, r in self.regions.items():
            if "at" in r and pc not in r["at"]:
                continue
            if bool(r.get("ret")) != at_return or (at_return and "at" not in r):
                continue
            # A register-relative region may point nowhere at some hooks (r3 is a time
            # at ChangeTime but an object at Camera_Thing); record those as null.
            try:
                if "fpr" in r:
                    # FPRs follow QEMU ppc's 71 core registers in gdbstub numbering, as 8-byte doubles.
                    regions[name] = self.gdb.cmd(f"p{71 + int(r['fpr']):x}")
                    continue
                regions[name] = self.gdb.read(self.addr_of(r, regs), int(str(r["size"]), 0)).hex()
            except RuntimeError:
                regions[name] = None
        return regions

    def next_pc(self, pc):
        """Where a completed step from pc lands: the target of b/bl, else pc + 4. Hooks
        don't sit on conditional or register branches."""
        if pc not in self.next_pcs:
            try:
                w = int.from_bytes(self.gdb.read(pc, 4), "big")
            except RuntimeError:
                return pc + 4  # code page not mapped for data reads right now; try again next hit
            if w >> 26 == 18:
                li = w & 0x03FFFFFC
                li -= (li & 0x02000000) << 1
                self.next_pcs[pc] = (li if w & 2 else pc + li) & 0xFFFFFFFF
            else:
                self.next_pcs[pc] = pc + 4
        return self.next_pcs[pc]

    def addr_of(self, r, regs):
        addr = region_addr(r["addr"], regs)
        # "deref": [o1, o2, ...] follows pointers: addr = *addr + o1, then *addr + o2, ...
        # An offset may be "rN*S", a register times a constant, to index an array.
        for off in r.get("deref", []):
            reg, _, scale = str(off).partition("*")
            off = regs[reg] * int(scale, 0) if scale else int(str(off), 0)
            addr = (int.from_bytes(self.gdb.read(addr, 4), "big") + off) & 0xFFFFFFFF
        return addr

    def apply_pokes(self, regs):
        for p in self.pokes:
            if p["pc"] != regs["pc"]:
                continue
            p["hits"] = p.get("hits", 0) + 1
            if p["hits"] != p.get("hit", 1):
                continue
            data = bytes.fromhex(p["bytes"])
            if re.fullmatch(r"r\d+", p["addr"]):
                # A register: gdbstub numbers r0-r31 0-31.
                value = data.rjust(4, b"\0").hex()
                reply = self.gdb.cmd(f"P{int(p['addr'][1:]):x}={value}")
                if reply != "OK":
                    raise RuntimeError(f"gdb register write {p['addr']}: {reply}")
                where = p["addr"]
                regs[p["addr"]] = int(value, 16)  # so a re-run after an interrupted step reads as the same call
            else:
                where = self.addr_of(p, regs)
                self.gdb.write(where, data)
            self.hook_log.write(json.dumps({"poke": p["bytes"], "addr": where, "tick": self.tick,
                                            "icount": self.icount()}) + "\n")
            self.hook_log.flush()
        pc = regs["pc"]
        if (all(p["hits"] >= p.get("hit", 1) for p in self.pokes if p["pc"] == pc)
                and pc not in self.frame_pcs and pc not in self.ret_hooks and pc in self.poke_pcs):
            # Every poke here is done: stop breaking on a function that may run every frame.
            self.gdb.cmd(f"z0,{pc:x},4")
            self.poke_pcs.discard(pc)

    def low(self, addr, size):
        """Reads Mac OS low memory (logical address addr)."""
        if self.lowmem_phys is None:
            return self.gdb.read(addr, size)
        return self.gdb.read_phys(self.lowmem_phys + addr, size)

    def log_hook(self, pending, regs):
        name, entry = pending
        r3 = regs["r3"]
        rec = {"hook": name, "frame": self.frame, "tick": self.tick, "icount": self.icount(),
               "r3": r3, "short": (r3 & 0xFFFF) - 0x10000 if r3 & 0x8000 else r3 & 0xFFFF,
               "entry_r3": entry["r3"], "entry_r4": entry["r4"], "entry_r5": entry["r5"], "entry_lr": entry["lr"]}
        # The caller's caller: the LR saved in the frame above the caller's (back chain + 8), so a
        # draw through GetRandom names GetRandom's caller and not GetRandom.
        try:
            back = int.from_bytes(self.gdb.read(entry["r1"], 4), "big")
            rec["entry_caller"] = int.from_bytes(self.gdb.read(back + 8, 4), "big")
        except RuntimeError:
            pass
        regions = self.read_regions(entry, entry["pc"], True)
        if regions:
            rec["regions"] = regions
        self.hook_log.write(json.dumps(rec, separators=(",", ":")) + "\n")
        self.hook_log.flush()

    def step(self):
        """Runs the guest until Ticks changes. Returns the new Ticks value.

        A stop at a frame breakpoint (--frame-pc) logs one game frame and
        continues: Gridz advances its world by however many ticks passed since
        its previous frame, so frames.jsonl records each frame's tick delta.
        """
        while True:
            reply = self.gdb.cmd("c")
            if not reply.startswith("T"):
                raise RuntimeError(f"unexpected gdb stop: {reply}")
            if "watch:" not in reply:
                regs = self.gdb.regs()
                pc = regs["pc"]
                if pc in self.pending:
                    self.log_hook(self.pending.pop(pc), regs)
                    self.gdb.cmd(f"z0,{pc:x},4")
                # When an interrupt cuts the step over a breakpoint short, the guest
                # returns to the same instruction and stops here again with the same
                # general registers. That is the same call, so it is logged once.
                again = self.interrupted == gprs(regs)
                self.interrupted = None
                if not again:
                    self.apply_pokes(regs)
                if pc in self.frame_pcs and not again:
                    self.log_frame(regs)
                if pc in self.ret_hooks and regs["lr"] not in self.pending:
                    # Break once at the caller's return address to read the result in r3.
                    self.pending[regs["lr"]] = (self.ret_hooks[pc], dict(regs))
                    self.gdb.cmd(f"Z0,{regs['lr']:x},4")
                if pc not in self.frame_pcs and pc not in self.ret_hooks and pc not in self.poke_pcs:
                    continue
                # The gdbstub would stop at this breakpoint again, so step over it
                # with the breakpoint removed, as a GDB client does.
                self.gdb.cmd(f"z0,{pc:x},4")
                reply = self.gdb.cmd("s")
                self.gdb.cmd(f"Z0,{pc:x},4")
                if self.gdb.regs()["pc"] != self.next_pc(pc):
                    self.interrupted = gprs(regs)
                if "watch:" not in reply:
                    continue
            low = self.low(TICKS_ADDR, 0x1A)  # Ticks (0x16A) through KeyMap (0x174..0x183)
            ticks = int.from_bytes(low[:4], "big")
            if ticks != self.last_ticks:
                self.last_ticks = ticks
                self.tick += 1
                self.log_keys(low[0xA:])
                return ticks

    def log_keys(self, keymap):
        """Logs each change of the guest's KeyMap: the tick a key really went down or up.
        A sendkey reaches the guest later than it was sent when an earlier sendkey's
        hold is still queued (QEMU waits the hold time again after each release)."""
        if keymap == self.last_keymap:
            return
        old = self.last_keymap or bytes(16)
        bits = lambda km: {i * 8 + b for i in range(16) for b in range(8) if km[i] >> b & 1}
        self.key_log.write(json.dumps({"tick": self.tick, "guest_ticks": self.last_ticks, "icount": self.icount(),
                                       "KeyMap": keymap.hex(), "down": sorted(bits(keymap) - bits(old)),
                                       "up": sorted(bits(old) - bits(keymap))}) + "\n")
        self.key_log.flush()
        self.last_keymap = keymap

    def sample(self, secs):
        """Runs the guest freely for secs without the Ticks watchpoint, interrupts it, and
        returns its registers. Ticks that pass meanwhile aren't counted."""
        self.gdb.cmd(f"z2,{TICKS_ADDR:x},4")
        self.gdb._send("c")
        time.sleep(secs)
        self.gdb.sock.sendall(b"\x03")
        self.gdb._recv_packet()
        regs = self.gdb.regs()
        self.gdb.cmd(f"Z2,{TICKS_ADDR:x},4")
        self.last_ticks = int.from_bytes(self.low(TICKS_ADDR, 4), "big")
        return regs

    def icount(self):
        try:
            return self.qmp.cmd("query-replay").get("icount")
        except RuntimeError:
            return None

    def capture(self):
        lm = {k: self.low(addr, n).hex() for k, (addr, n) in LOWMEM.items()}
        rec = {
            "tick": self.tick,
            "guest_ticks": self.last_ticks,
            "icount": self.icount(),
            "mouse": point(lm["MTemp"]),
            "button_down": int(lm["MBState"], 16) & 0x80 == 0,
            "lowmem": lm,
            "regs": self.gdb.regs(),
        }
        regions = {}
        for name, r in self.regions.items():
            # Register-relative regions (r2+...) only mean something at a hook stop inside the app.
            # Regions with "at" belong to their hooks only.
            if "addr" in r and "at" not in r and not str(r["addr"]).startswith("r"):
                regions[name] = self.gdb.read(int(str(r["addr"]), 0), int(str(r["size"]), 0)).hex()
        if regions:
            rec["regions"] = regions
        if self.capture_screens:
            png = os.path.join(self.run_dir, "frames", f"{self.tick:06d}.png")
            self.qmp.cmd("screendump", filename=png, format="png")
            rec["screen_sha1"] = sha1_png_pixels(png)
        self.state_log.write(json.dumps(rec, separators=(",", ":")) + "\n")
        self.state_log.flush()
        return rec

    def mouse(self):
        lm = self.low(LOWMEM["MTemp"][0], 4)
        return point(lm.hex())

    def send(self, hmp_line, note):
        # The VM is paused here. The patched QEMU queues these events so they reach the
        # guest at this exact instruction count; record/replay logs them.
        reply = self.qmp.hmp(hmp_line)
        if reply.strip():
            raise RuntimeError(f"{hmp_line}: {reply.strip()}")
        self.input_log.write(json.dumps({"tick": self.tick, "icount": self.icount(),
                                         "hmp": hmp_line, "from": note}) + "\n")
        self.input_log.flush()

    def apply(self, ev, mouse_targets):
        kind = ev["type"]
        if kind == "move":
            self.send(f"mouse_move {ev['dx']} {ev['dy']}", ev)
        elif kind == "mouse_to":
            mouse_targets.append(ev)
        elif kind == "button":
            self.send(f"mouse_button {1 if ev['down'] else 0}", ev)
        elif kind == "key":
            # Press and release; the hold runs on QEMU's virtual clock, so it is deterministic.
            self.send(f"sendkey {ev['key']} {ev.get('hold_ms', 50)}", ev)
        elif kind == "type":
            self.typing += key_combos(ev["text"])
        else:
            raise ValueError(f"unknown input type {kind}")

    def steer_mouse(self, mouse_targets):
        """Moves the cursor toward pending mouse_to targets with relative motion.

        Mac OS accelerates mouse motion, so each tick sends the remaining distance
        (clamped) and reads the real cursor position back from MTemp next tick.
        """
        if not mouse_targets:
            return
        t = mouse_targets[0]
        pos = self.mouse()
        dx, dy = t["x"] - pos["x"], t["y"] - pos["y"]
        if dx == 0 and dy == 0:
            mouse_targets.pop(0)
            return
        clamp = lambda v: max(-t.get("max_step", 8), min(t.get("max_step", 8), v))
        self.send(f"mouse_move {clamp(dx)} {clamp(dy)}", {"type": "mouse_to", "target": t})


def point(hexstr):
    v = int(hexstr[0:4], 16)
    h = int(hexstr[4:8], 16)
    sign = lambda x: x - 0x10000 if x & 0x8000 else x
    return {"x": sign(h), "y": sign(v)}


def sha1_png_pixels(path):
    # The PNG encoder output is stable for identical pixels, so hashing the file is enough.
    with open(path, "rb") as f:
        return hashlib.sha1(f.read()).hexdigest()


def load_inputs(path):
    with open(path) as f:
        spec = json.load(f)
    by_tick = {}
    for ev in spec.get("events", []):
        by_tick.setdefault(int(ev["tick"]), []).append(ev)
    return spec, by_tick


def run_ticks(sess, n_ticks, by_tick, capture_every, mouse_targets=None, window=None, window_pcs=()):
    mouse_targets = [] if mouse_targets is None else mouse_targets
    armed = False
    for _ in range(n_ticks):
        # Hooks in window_pcs only stop the guest on window ticks; the next step makes tick + 1.
        want = any(lo <= sess.tick + 1 <= hi for lo, hi in window or [])
        if window_pcs and want != armed:
            for pc in window_pcs:
                sess.gdb.cmd(f"{'Z0' if want else 'z0'},{pc:x},4")
            armed = want
        sess.step()
        if sess.tick % capture_every == 0 or any(lo <= sess.tick <= hi for lo, hi in window or []):
            sess.capture()
        for ev in by_tick.get(sess.tick, []):
            sess.apply(ev, mouse_targets)
        # Typed text goes out one key every 4 ticks, each held for 2 ticks (33 ms).
        if sess.typing and sess.tick % 4 == 0:
            sess.send(f"sendkey {sess.typing.pop(0)} 33", {"type": "type"})
        sess.steer_mouse(mouse_targets)


def open_session(m, run_dir, rr, regions, screens, frame_pcs=(), ret_hooks=None, pokes=(), window_pcs=()):
    proc = start_qemu(m, run_dir, rr=rr)
    try:
        qmp = QMP(os.path.join(run_dir, "qmp.sock"), proc=proc)
        if m.get("snapshot"):
            qmp.hmp(f"loadvm {m['snapshot']}")
        gdb = GDB(os.path.join(run_dir, "gdb.sock"))
        gdb.kick = lambda: qmp.cmd("query-status")
        reply = gdb.cmd(f"Z2,{TICKS_ADDR:x},4")
        if reply != "OK":
            raise RuntimeError(f"gdbstub refused the Ticks watchpoint: {reply}")
        for pc in (set(frame_pcs) | set(ret_hooks or {}) | {p["pc"] for p in pokes}) - set(window_pcs):
            reply = gdb.cmd(f"Z0,{pc:x},4")
            if reply != "OK":
                raise RuntimeError(f"gdbstub refused the breakpoint at {pc:#x}: {reply}")
    except Exception:
        proc.kill()
        raise
    return proc, Session(run_dir, qmp, gdb, regions, screens, frame_pcs, ret_hooks, m.get("lowmem_phys"), pokes)


def stop_qemu(proc, sess):
    try:
        sess.qmp.cmd("quit")
        proc.wait(timeout=30)
    except Exception:
        proc.kill()
        proc.wait()


def load_regions(path, code_base=None):
    """A region may list the hooks it is read at ("at": ["code+0x..."]), and with "ret": true
    be read when that hooked call returns (see --ret-hook) instead of at its entry."""
    if not path:
        return {}
    with open(path) as f:
        regions = json.load(f)
    for r in regions.values():
        if "at" in r:
            r["at"] = [resolve(x, code_base) for x in r["at"]]
    return regions


def start_recording(a, n):
    """Starts a recording run of the 'start' snapshot with the hooks given on the command line."""
    m = load_machine()
    if a.no_snapshot:
        m["snapshot"] = None
    run_dir = fresh_run_dir(a.name)
    # Each run gets its own copy of the machine image so every run starts from identical disk state.
    shutil.copy(machine_disk(m), os.path.join(run_dir, "machine.qcow2"))
    regions = load_regions(a.regions, a.code_base)
    frame_pcs = [resolve(x, a.code_base) for x in a.frame_pc or []]
    ret_hooks = {}
    for h in a.ret_hook or []:
        name, _, addr = h.partition("=")
        ret_hooks[resolve(addr, a.code_base)] = name
    pokes = []
    for spec in a.poke or []:
        # PC[#N]:ADDR=HEX, e.g. code+0x48800:r3+0x15c=0009 writes 00 09 at r3+0x15c on the first call
        where, _, data = spec.partition("=")
        pc, _, addr = where.partition(":")
        pc, _, hit = pc.partition("#")
        # ADDR may follow pointers with '>': r3+0x306>0x186 writes at *(r3+0x306) + 0x186.
        addr, *deref = addr.split(">")
        pokes.append({"pc": resolve(pc, a.code_base), "hit": int(hit or 1), "addr": addr, "bytes": data,
                      **({"deref": deref} if deref else {})})
    meta = {"machine": m, "ticks": n, "capture_every": a.every, "regions": regions,
            "code_base": a.code_base, "frame_pcs": frame_pcs, "pokes": pokes,
            "ret_hooks": {str(k): v for k, v in ret_hooks.items()}, "rr": "record"}
    with open(os.path.join(run_dir, "run.json"), "w") as f:
        json.dump(meta, f, indent=1)
    proc, sess = open_session(m, run_dir, "record", regions, not a.no_screens, frame_pcs, ret_hooks, pokes)
    return m, run_dir, meta, proc, sess


def finish_recording(a, m, run_dir, proc, sess):
    try:
        # Record one tick past the last capture: replay exits when its log runs out.
        sess.step()
        if a.dump_ram:
            sess.qmp.cmd("pmemsave", val=0, size=m["ram_mb"] << 20, filename=os.path.join(run_dir, "ram.bin"))
    finally:
        stop_qemu(proc, sess)
    os.unlink(os.path.join(run_dir, "machine.qcow2"))
    print(f"Captured {sess.tick + 1} ticks to {run_dir}")


def cmd_play(a):
    spec, by_tick = load_inputs(a.inputs)
    n = a.ticks or spec.get("ticks") or (max(by_tick) + 1 if by_tick else 60)
    m, run_dir, meta, proc, sess = start_recording(a, n)
    shutil.copy(a.inputs, os.path.join(run_dir, "inputs.json"))
    try:
        run_ticks(sess, n, by_tick, a.every)
    except BaseException:
        stop_qemu(proc, sess)
        raise
    finish_recording(a, m, run_dir, proc, sess)


def cmd_live(a):
    """Records a session driven one request at a time over run_dir/live.sock.

    Each connection sends one JSON object and gets one JSON reply:
      {"cmd": "run", "ticks": n}        advance n ticks (captures and mouse_to steering run as in play)
      {"cmd": "event", "type": ...}     an input-script event, applied at the next tick
      {"cmd": "shot", "path": p}        screenshot now
      {"cmd": "state"}                  tick, guest ticks, and cursor position
      {"cmd": "hmp", "line": l}         run a QEMU monitor command, such as "gva2gpa 0x..."
      {"cmd": "read", "addr": a, "size": n}  read guest virtual memory (hex)
      {"cmd": "sample", "ms": n}        let the guest run freely for n ms, stop it, and return its registers;
                                        the tick count doesn't advance, so later ticks no longer match a replay
      {"cmd": "stop"}                   finish the recording
    The events are written to inputs.json with their ticks, so `play` can re-run the script.
    The replay log reproduces the session exactly.
    """
    m, run_dir, meta, proc, sess = start_recording(a, None)
    events, by_tick, targets = [], {}, []
    path = os.path.join(run_dir, "live.sock")
    srv = socket.socket(socket.AF_UNIX)
    srv.bind(path)
    srv.listen(1)
    print(f"Live session on {path}", flush=True)
    try:
        while True:
            conn, _ = srv.accept()
            cmd = None
            try:
                with conn, conn.makefile("rw") as f:
                    req = json.loads(f.readline())
                    cmd = req.pop("cmd")
                    reply = {}
                    if cmd == "run":
                        run_ticks(sess, int(req["ticks"]), by_tick, a.every, targets)
                    elif cmd == "event":
                        req["tick"] = sess.tick + 1
                        events.append(req)
                        by_tick.setdefault(req["tick"], []).append(req)
                    elif cmd == "hmp":
                        reply["out"] = sess.qmp.hmp(req["line"])
                    elif cmd == "read":
                        reply["hex"] = sess.gdb.read(int(str(req["addr"]), 0), int(str(req["size"]), 0)).hex()
                    elif cmd == "sample":
                        reply["regs"] = sess.sample(float(req.get("ms", 10)) / 1000)
                    elif cmd == "shot":
                        sess.qmp.cmd("screendump", filename=os.path.abspath(req["path"]), format="png")
                    elif cmd != "state" and cmd != "stop":
                        reply["error"] = f"unknown cmd {cmd}"
                    reply.update(tick=sess.tick, guest_ticks=sess.last_ticks, mouse=sess.mouse(),
                                 pending_mouse=len(targets))
                    f.write(json.dumps(reply) + "\n")
            except (BrokenPipeError, ConnectionResetError):
                pass  # The client left before reading the reply; its command still ran.
            if cmd == "stop":
                break
    except BaseException:
        stop_qemu(proc, sess)
        raise
    finally:
        srv.close()
        os.unlink(path)
    meta["ticks"] = sess.tick + 1
    with open(os.path.join(run_dir, "run.json"), "w") as f:
        json.dump(meta, f, indent=1)
    with open(os.path.join(run_dir, "inputs.json"), "w") as f:
        json.dump({"ticks": sess.tick + 1, "events": events}, f, indent=1)
    finish_recording(a, m, run_dir, proc, sess)


def memsave_virtual(qmp, start, end, path):
    """Saves guest logical memory start..end through the MMU (Mac OS maps the heap page by page, so
    ram.bin offsets are not addresses). Unmapped pages are zero-filled."""
    tmp = path + ".page"
    with open(path, "wb") as out:
        for a in range(start, end, 0x1000):
            try:
                qmp.cmd("memsave", val=a, size=0x1000, filename=tmp)
                with open(tmp, "rb") as f:
                    out.write(f.read())
            except RuntimeError:
                out.write(bytes(0x1000))
    os.unlink(tmp)


def cmd_replay(a):
    src = os.path.join(HERE, "out", a.source)
    with open(os.path.join(src, "run.json")) as f:
        meta = json.load(f)
    m = meta["machine"]
    run_dir = fresh_run_dir(a.name)
    shutil.copy(os.path.join(src, "replay.bin"), os.path.join(run_dir, "replay.bin"))
    shutil.copy(machine_disk(m), os.path.join(run_dir, "machine.qcow2"))
    meta["rr"] = "replay"
    # Hooks only stop and read the guest, so a replay may use different ones than the recording.
    if a.frame_pc:
        meta["frame_pcs"] = [resolve(x, meta["code_base"]) for x in a.frame_pc]
    if a.regions:
        meta["regions"] = load_regions(a.regions, meta["code_base"])
    if a.ticks:
        meta["ticks"] = min(a.ticks, meta["ticks"])
    if a.every:
        meta["capture_every"] = a.every
    for h in a.ret_hook or []:
        name, _, addr = h.partition("=")
        meta.setdefault("ret_hooks", {})[str(resolve(addr, meta["code_base"]))] = name
    window = [[int(t) for t in w.split(":")] for w in a.window.split(",")] if a.window else None
    if window:
        meta["capture_window"] = window
    window_pcs = [resolve(x, meta["code_base"]) for x in a.window_hook or []]
    if window_pcs:
        meta["window_pcs"] = window_pcs
    with open(os.path.join(run_dir, "run.json"), "w") as f:
        json.dump(meta, f, indent=1)
    ret_hooks = {int(k): v for k, v in meta.get("ret_hooks", {}).items()}
    proc, sess = open_session(m, run_dir, "replay", meta["regions"], True, meta.get("frame_pcs", []), ret_hooks,
                              meta.get("pokes", []), window_pcs)
    sess.full_regs_pcs = set(window_pcs)
    try:
        # Inputs come from the replay log; the harness only steps and captures.
        run_ticks(sess, meta["ticks"], {}, meta["capture_every"], window=window, window_pcs=window_pcs)
        if a.dump_ram:
            sess.qmp.cmd("pmemsave", val=0, size=m["ram_mb"] << 20, filename=os.path.join(run_dir, "ram.bin"))
        if a.memsave:
            memsave_virtual(sess.qmp, *(int(x, 0) for x in a.memsave.split(":")), os.path.join(run_dir, "virt.bin"))
    finally:
        stop_qemu(proc, sess)
    os.unlink(os.path.join(run_dir, "machine.qcow2"))
    print(f"Replayed {sess.tick + 1} ticks to {run_dir}")


def cmd_locate(a):
    """Finds where the PEF code section of the running app sits in guest RAM."""
    m = load_machine()
    with open(a.pef, "rb") as f:
        pef = f.read()
    if pef[:12] != b"Joy!peffpwpc":
        sys.exit(f"{a.pef} is not a PowerPC PEF data fork")
    off, raw = int.from_bytes(pef[60:64], "big"), int.from_bytes(pef[56:60], "big")
    code = pef[off:off + raw]
    if a.ram:
        with open(a.ram, "rb") as f:
            ram = f.read()
    else:
        run_dir = fresh_run_dir("locate")
        shutil.copy(machine_disk(m), os.path.join(run_dir, "machine.qcow2"))
        proc = start_qemu(m, run_dir)
        qmp = QMP(os.path.join(run_dir, "qmp.sock"), proc=proc)
        try:
            qmp.hmp(f"loadvm {m['snapshot']}")
            dump = os.path.join(run_dir, "ram.bin")
            qmp.cmd("pmemsave", val=0, size=m["ram_mb"] << 20, filename=dump)
            with open(dump, "rb") as f:
                ram = f.read()
            os.unlink(dump)
        finally:
            qmp.cmd("quit")
            proc.wait()
        os.unlink(os.path.join(run_dir, "machine.qcow2"))
    # Relocated words differ, so match a run of the section's first bytes.
    probe = code[:64]
    hits = []
    i = ram.find(probe)
    while i >= 0 and len(hits) < 20:
        hits.append(i)
        i = ram.find(probe, i + 1)
    for h in hits:
        same = sum(1 for k in range(0, min(raw, len(ram) - h), 4) if ram[h + k:h + k + 4] == code[k:k + 4])
        print(f"code section at {h:#x} ({100 * same // (raw // 4)}% of words match the file)")
    if not hits:
        print("code section not found: is Gridz running at that point?")


def cmd_compare(a):
    def load(name):
        with open(os.path.join(HERE, "out", name, "state.jsonl")) as f:
            return [json.loads(l) for l in f]
    ra, rb = load(a.a), load(a.b)
    keys = ["guest_ticks", "icount", "lowmem", "regs", "regions", "screen_sha1"]
    diffs = 0
    # Runs with different --every or --window capture different ticks; compare the shared ones.
    tb = {y["tick"]: y for y in rb}
    for x in ra:
        y = tb.get(x["tick"])
        bad = [k for k in keys if y and x.get(k) != y.get(k)]
        if bad:
            diffs += 1
            if diffs <= 10:
                print(f"tick {x['tick']}: differs in {', '.join(bad)}")
    if not set(x["tick"] for x in ra) & set(tb):
        print("no ticks in common")
        diffs += 1
    # Play records one tick past the end so replay has log to finish on; compare
    # only the frames both runs saw, those that ran before the last captured tick.
    def records(name, log):
        with open(os.path.join(HERE, "out", name, "run.json")) as f:
            last = json.load(f)["ticks"] - 1
        path = os.path.join(HERE, "out", name, log)
        if not os.path.exists(path):
            return [], last
        # Compare what the game saw. The harness's own bookkeeping can differ between
        # record and replay: the instruction count read at a breakpoint lags by part of
        # a translation block, and a hit on a tick boundary can land on either tick.
        keep = ("frame", "pc", "lr", "r3", "short", "hook", "regions")
        with open(path) as f:
            recs = [json.loads(l) for l in f]
        return [{k: r[k] for k in keep if k in r} for r in recs if r["tick"] < last], last
    for log in ("frames.jsonl", "hooks.jsonl"):
        if records(a.a, log) != records(a.b, log):
            print(f"{log} differs")
            diffs += 1
    print("identical" if not diffs else f"{diffs} ticks differ")
    sys.exit(1 if diffs else 0)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)

    pp = sub.add_parser("prepare", help="boot Mac OS interactively and save the 'start' snapshot")
    pp.add_argument("--os-disk", required=True, help="bootable Mac OS 9 disk image you are licensed to use")
    pp.add_argument("--via", default="pmu", choices=["pmu", "cuda"], help="pmu: USB input (Mac OS 9); cuda: ADB")
    pp.add_argument("--ram", type=int, default=256)
    pp.add_argument("--resolution", default="640x480x32")
    pp.add_argument("--icount-shift", type=int, default=5, help="virtual ns per instruction = 2^shift")
    pp.add_argument("--rtc-base", default="1998-01-01T12:00:00")
    pp.add_argument("--lowmem-phys", default="0x4000", help="physical address of Mac OS low memory")
    pp.add_argument("--display", default="vnc=:1", help="QEMU -display value, e.g. vnc=:1 or gtk")
    pp.add_argument("--reset", action="store_true", help="discard work/machine.qcow2 and start over")
    pp.set_defaults(func=cmd_prepare)

    pl = sub.add_parser("play", help="play an input script from the 'start' snapshot and capture each tick")
    pl.add_argument("inputs")
    pl.add_argument("--ticks", type=int)
    lv = sub.add_parser("live", help="record a session driven step by step over a socket (see cmd_live)")
    for p_ in (pl, lv):
        p_.add_argument("--name", required=True)
        p_.add_argument("--every", type=int, default=1, help="capture every Nth tick")
        p_.add_argument("--regions", help="JSON map of named memory regions to capture each tick")
        p_.add_argument("--no-screens", action="store_true")
        p_.add_argument("--code-base", help="guest address of the app's PEF code section, from `locate`")
        p_.add_argument("--frame-pc", action="append", help="address (0x... or code+0x...) of code that runs once "
                        "per game frame; each hit logs the frame, its tick delta, and r3 to frames.jsonl")
        p_.add_argument("--ret-hook", action="append", metavar="NAME=ADDR", help="function entry (0x... or "
                        "code+0x...); each call logs its result (r3 at return) to hooks.jsonl, e.g. Random=code+0xa2c88")
        p_.add_argument("--poke", action="append", metavar="PC:ADDR=HEX", help="write HEX bytes at ADDR (a region "
                        "address such as r3+0x15c, or a register such as r4) the first time PC runs, or its Nth time "
                        "with PC#N; replay repeats it. code+0x48800:r3+0x15c=0009 starts a new game on level 10. '>' follows a pointer: r3+0x306>0x186")
        p_.add_argument("--dump-ram", action="store_true", help="save guest RAM to ram.bin at the end (for `locate --ram`)")
        p_.add_argument("--no-snapshot", action="store_true", help="cold boot instead of loading 'start'")
    pl.set_defaults(func=cmd_play)
    lv.set_defaults(func=cmd_live)

    rp = sub.add_parser("replay", help="replay a play run's log and capture again")
    rp.add_argument("source")
    rp.add_argument("--name", required=True)
    rp.add_argument("--frame-pc", action="append", help="replace the recording's frame breakpoints")
    rp.add_argument("--regions", help="replace the recording's regions")
    rp.add_argument("--ticks", type=int, help="stop after this many ticks")
    rp.add_argument("--every", type=int, help="capture every Nth tick instead of the recording's rate")
    rp.add_argument("--ret-hook", action="append", metavar="NAME=ADDR", help="also log NAME's return, "
                    "with the regions marked \"ret\" for it")
    rp.add_argument("--window", metavar="FROM:TO[,FROM:TO...]", help="also capture every tick in these ranges")
    rp.add_argument("--window-hook", action="append", metavar="ADDR", help="arm this --frame-pc or --ret-hook "
                    "only on --window ticks, for code that runs too often to hook everywhere")
    rp.add_argument("--dump-ram", action="store_true", help="save guest RAM to ram.bin after the last tick")
    rp.add_argument("--memsave", metavar="FROM:TO", help="save guest logical memory FROM..TO to virt.bin "
                    "after the last tick, through the MMU")
    rp.set_defaults(func=cmd_replay)

    st = sub.add_parser("settle", help="re-save snapshot 'start' once guest input works (prepare runs this)")
    st.set_defaults(func=lambda a: settle_snapshot(load_machine()))

    lc = sub.add_parser("locate", help="find the app's PEF code section in guest RAM at the 'start' snapshot")
    lc.add_argument("--ram", help="a RAM dump from `play --dump-ram` instead of the 'start' snapshot")
    lc.add_argument("pef", help="the app's data fork (PEF), e.g. Gridz\u2122 extracted from the CD image")
    lc.set_defaults(func=cmd_locate)

    cp = sub.add_parser("compare", help="compare two runs tick by tick")
    cp.add_argument("a")
    cp.add_argument("b")
    cp.set_defaults(func=cmd_compare)

    a = p.parse_args()
    a.func(a)


if __name__ == "__main__":
    main()
