# crash_chain.py SRC FROM_TICK: replay to FROM_TICK, break at UseThing's final vcall (code+0x1f64) with r3 = 0xe0f0450,
# then walk 4 frames (back chain, saved LR, the 3 words below each entry SP) and dump the objects in r29-r31 of each.
import json, os, shutil, sys
sys.path.insert(0, "harness"); import gridz_harness as g
src, t0 = sys.argv[1], int(sys.argv[2])
srcdir = os.path.join(g.HERE, "out", src); meta = json.load(open(os.path.join(srcdir, "run.json")))
m = meta["machine"]; B = int(meta["code_base"], 16)
rd = g.fresh_run_dir(src + "-chain" + os.environ.get("BP", ""))
shutil.copy(os.path.join(srcdir, "replay.bin"), os.path.join(rd, "replay.bin"))
shutil.copy(g.machine_disk(m), os.path.join(rd, "machine.qcow2"))
proc, sess = g.open_session(m, rd, "replay", {}, False, [], {}, meta.get("pokes", []))
code = lambda v: f"code+{v - B:#x}" if B <= v < B + 0x200000 else hex(v)
w = lambda a: int.from_bytes(sess.gdb.read(a, 4), "big")
def rd_(a, n):
    try: return sess.gdb.read(a, n).hex()
    except RuntimeError as e: return str(e)
try:
    g.run_ticks(sess, t0, {}, 10 ** 9)
    pc = B + int(os.environ.get("BP", "0x1f64"), 16)
    print("bp", sess.gdb.cmd(f"Z0,{pc:x},4"), flush=True)
    hits = 0
    while True:
        reply = sess.gdb.cmd("c")
        if "watch:" in reply: sess.tick += 1; continue
        r = sess.gdb.regs(); hits += 1
        if r["pc"] != pc or r["r3"] != 0xe0f0450:
            if sess.tick > t0 + 10: print("not found by", sess.tick, hits); break
            continue
        rec = {"bp": hex(pc - B), "piece": rd_(0xe0f0450, 0x20), "ctl": rd_(0xe0f0180, 0x100), "tick": sess.tick, "icount": sess.icount(), "hits": hits, "gprs": {f"r{i}": hex(r[f"r{i}"]) for i in range(32)},
               "lr": code(r["lr"]), "r12": hex(r["r12"]), "frames": []}
        sp = r["r1"]
        for _ in range(5):
            entry = w(sp)
            fr = {"sp": hex(sp), "entrySP": hex(entry), "returnTo": code(w(entry + 8)),
                  "savedR29": hex(w(entry - 0xc)), "savedR30": hex(w(entry - 8)), "savedR31": hex(w(entry - 4)),
                  "below": rd_(entry - 0x40, 0x40)}
            for k in ("savedR29", "savedR30", "savedR31"):
                a = int(fr[k], 16)
                if 0xd000000 <= a < 0xf000000: fr[k + "_obj"] = rd_(a, 0x40)
            rec["frames"].append(fr); sp = entry
            if not entry: break
        for k in ("r29", "r30", "r31", "r28", "r27"):
            a = r[k]
            if 0xd000000 <= a < 0xf000000: rec["mem_" + k] = rd_(a, 0x100)
        print(json.dumps(rec), flush=True); break
finally:
    g.stop_qemu(proc, sess)
