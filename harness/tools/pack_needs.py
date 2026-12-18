"""pack_needs.py RUN OUT: AIPGController4::CheckNeeds entries (with decoded fields) and the CheckState that follows each,
plus ChangeTime and Random rows, in instruction order."""
import json, struct, sys
run, out = sys.argv[1], sys.argv[2]
B = int(json.load(open(f"{run}/run.json"))["code_base"], 16)
code = lambda v: f"code+{v - B:#x}" if B <= v < B + 0x200000 else hex(v)
sh = lambda b, o: struct.unpack_from(">h", b, o)[0]
lg = lambda b, o: struct.unpack_from(">i", b, o)[0]
rows = []
for f in map(json.loads, open(f"{run}/frames.jsonl")):
    p, g = f["pc"] - B, f.get("regions") or {}
    r = {"tick": f["tick"], "icount": f["icount"]}
    if p == 0x5d7d0:
        r.update(hook="ChangeTime", now=f["r3"], dt=int(g["dt"], 16) if g.get("dt") else None)
    elif p in (0x61670, 0x613c0):
        b = bytes.fromhex(g["aiController"])
        r.update(hook="CheckNeeds" if p == 0x61670 else "AIPGController4::PrivateChange", controller=hex(f["r3"]), lr=code(f["lr"]), owner=sh(b, 0xfc),
                 needThreshold=[sh(b, 0x144 + 2 * i) for i in range(5)],
                 prevNeed=[sh(b, 0x14e + 2 * i) for i in range(5)],
                 need=[sh(b, 0x158 + 2 * i) for i in range(5)],
                 needBonus=[sh(b, 0x162 + 2 * i) for i in range(5)],
                 energy=lg(b, 0x16c), percentOwned=lg(b, 0x170), claimedPercent=lg(b, 0x174),
                 activePosts=lg(b, 0x178), inactivePosts=lg(b, 0x17c), allInactivePosts=lg(b, 0x180),
                 builders=[lg(b, 0x190 + 4 * i) for i in range(5)], strikers=[lg(b, 0x1a4 + 4 * i) for i in range(5)],
                 hackers=[lg(b, 0x1b8 + 4 * i) for i in range(5)], waitEnergyTimer=lg(b, 0x1e8),
                 costs=[sh(b, 0x1fc + 2 * i) for i in range(3)], raw="0x" + g["aiController"])
    elif p == 0x5e8c0:
        r.update(hook="CheckState", r3=hex(f["r3"]), state=hex(f["r4"]), lr=code(f["lr"]))
    else:
        continue
    rows.append(r)
for h in map(json.loads, open(f"{run}/hooks.jsonl")):
    if h.get("hook") == "Random" and any(a["tick"] <= h["tick"] for a in rows if a["hook"] != "ChangeTime"):
        rows.append({"hook": "Random", "tick": h["tick"], "icount": h["icount"], "short": h["short"],
                     "caller": code(h["entry_caller"]) if h.get("entry_caller") else None})
rows.sort(key=lambda r: r["icount"])
with open(out, "w") as o:
    for r in rows: o.write(json.dumps(r, separators=(",", ":")) + "\n")
print(len(rows), "rows", sum(r["hook"] == "CheckNeeds" for r in rows), "CheckNeeds")
