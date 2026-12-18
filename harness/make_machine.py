#!/usr/bin/env python3
"""Builds a machine with a bigger display from harness/work's machine, with no person at VNC.

usage: python3 harness/make_machine.py WIDTHxHEIGHT --menu-y Y --icon X,Y [--rtc-base T --name NAME]
       python3 harness/make_machine.py WIDTHxHEIGHT --menu-y Y   (stops at the new desktop: WORK/desktop.png)
       python3 harness/make_machine.py WIDTHxHEIGHT --inspect

It writes harness/work-WIDTHxHEIGHT/: a machine.json at WIDTHxHEIGHTx32 and a disk overlay on
harness/work/machine.qcow2 (Mac OS with Gridz installed). It cold-boots that disk under QEMU with
`-g WIDTHxHEIGHT`, presses Return on Disk First Aid's "did not shut down properly" dialog
(tick 17000), and waits for the Finder. Mac OS comes back at the 640x480 its Monitors settings
keep, so at tick 26200 it opens the Control Strip's resolution menu (229,467) and releases on the
item at --menu-y. At tick 26700 it clicks the Gridz(TM) icon at --icon, so that the recordings'
Cmd-O opens Gridz, as on the 640x480 machine. At tick 27000 it saves snapshot "start", then runs
`settle` like `prepare`. --inspect stops with the menu open and saves it to WORK/menu.png.

Use the machine with GRIDZ_WORK=harness/work-WIDTHxHEIGHT for live, play and replay.
"""
import argparse, json, os, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ap = argparse.ArgumentParser()
ap.add_argument("size")
ap.add_argument("--menu-y", type=int)
ap.add_argument("--icon")
ap.add_argument("--inspect", action="store_true")
ap.add_argument("--rtc-base", help="the guest clock at boot (default: harness/work's), e.g. 1998-01-01T09:00:00 for an AM menu-bar clock")
ap.add_argument("--name", help="the machine directory, harness/work-NAME (default: the size)")
a = ap.parse_args()
work = os.path.join(HERE, f"work-{a.name or a.size}")
os.environ["GRIDZ_WORK"] = work
sys.path.insert(0, HERE)
import gridz_harness as g  # noqa: E402  (reads GRIDZ_WORK)

os.makedirs(work, exist_ok=True)
with open(os.path.join(HERE, "work", "machine.json")) as f:
    m = json.load(f)
m.update(resolution=f"{a.size}x32", work=work)
if a.rtc_base:
    m["rtc_base"] = a.rtc_base
with open(os.path.join(work, "machine.json"), "w") as f:
    json.dump(m, f, indent=1)
base = os.path.join(HERE, "work", "machine.qcow2")
rd = g.fresh_run_dir(f"make-{a.name or a.size}")
subprocess.run([os.path.join(HERE, "work", "qemu", "bin", "qemu-img"), "create", "-q", "-f", "qcow2",
                "-F", "qcow2", "-b", base, os.path.join(rd, "machine.qcow2")], check=True)

cold = dict(m, snapshot=None)
proc, s = g.open_session(cold, rd, None, {}, False)
try:
    events = {17000: [{"type": "key", "key": "ret"}],
              26200: [{"type": "mouse_to", "x": 229, "y": 467, "max_step": 20}],
              26280: [{"type": "button", "down": True}]}
    if not a.inspect:
        events[26320] = [{"type": "mouse_to", "x": 280, "y": a.menu_y, "max_step": 8}]
        events[26380] = [{"type": "button", "down": False}]
        if a.icon:
            x, y = map(int, a.icon.split(","))
            events[26700] = [{"type": "mouse_to", "x": x, "y": y, "max_step": 8}]
            events[26800] = [{"type": "button", "down": True}]
            events[26803] = [{"type": "button", "down": False}]
    g.run_ticks(s, 26330 if a.inspect else 27000, events, 10 ** 9)
    if a.inspect or not a.icon:
        shot = os.path.join(work, "menu.png" if a.inspect else "desktop.png")
        s.qmp.cmd("screendump", filename=shot, format="png")
        sys.exit(f"Saved {shot}; rerun with --icon X,Y")
    s.qmp.cmd("screendump", filename=os.path.join(work, "desktop.png"), format="png")
    s.gdb.cmd(f"z2,{g.TICKS_ADDR:x},4")
    s.gdb.cmd("D")
    s.qmp.cmd("stop")
    reply = s.qmp.hmp("savevm start")
    if reply.strip():
        raise RuntimeError(reply)
finally:
    g.stop_qemu(proc, s)
shutil.move(os.path.join(rd, "machine.qcow2"), os.path.join(work, "machine.qcow2"))
g.settle_snapshot(m)
print(f"Machine ready: GRIDZ_WORK={work}")
