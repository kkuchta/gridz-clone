"""polls.jsonl: ChangeTime, DoClick, KeyboardSnapShot and CopyKeys hits in instruction order.
usage: pack_polls.py RUN OUT [BASE]"""
import json, sys
run, out = sys.argv[1], sys.argv[2]
B = int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x3e2cdc40
N = {0x5d7d0: "ChangeTime", 0x29c30: "DoClick", 0x14490: "KeyboardSnapShot", 0x147b0: "CopyKeys"}
code = lambda v: f"code+{v - B:#x}" if B <= v < B + 0x200000 else hex(v)
n = 0
with open(out, "w") as o:
    for f in map(json.loads, open(f"{run}/frames.jsonl")):
        p = f["pc"] - B
        if p not in N: continue
        r = {"hook": N[p], "tick": f["tick"], "icount": f["icount"]}
        if p == 0x5d7d0: r["now"] = f["r3"]
        else: r.update(r3=hex(f["r3"]), r4=hex(f["r4"]), lr=code(f["lr"]))
        o.write(json.dumps(r, separators=(",", ":")) + "\n"); n += 1
print(n, "rows")
