"""draw-order.jsonl for enslaver-2: ChangeTime, BuildScene, OrderedCollection::Add (entry + return),
ProjectedZSort returns and RenderThing, in instruction order. usage: pack_draworder.py RUN OUT"""
import json, struct, sys
run, out = sys.argv[1], sys.argv[2]
import os; B = int(os.environ.get("GRIDZ_BASE", "0x3e2cdc40"), 0)
code = lambda v: f"code+{v - B:#x}" if B <= v < B + 0x200000 else hex(v)
f32 = lambda h: {"hex": h, "value": struct.unpack(">f", bytes.fromhex(h))[0]}
s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
rows = []
for f in map(json.loads, open(f"{run}/frames.jsonl")):
    p, g = f["pc"] - B, f.get("regions") or {}
    r = {"tick": f["tick"], "icount": f["icount"]}
    if p == 0x5d7d0:
        r.update(hook="ChangeTime", now=f["r3"])
    elif p == 0x1d40:
        cam = f["r3"]
        r.update(hook="Thing::BuildScene", camera=hex(cam), lr=code(f["lr"]), game25c="0x" + g["game25c"],
                 game12="0x" + g["game12"],
                 which="+0x12" if cam == int(g["game12"], 16) else "+0x25c" if cam == int(g["game25c"], 16) else "?")
    elif p == 0x45e30:
        r.update(hook="OrderedCollection::Add", collection=hex(f["r3"]), thing=hex(f["r4"]), lr=code(f["lr"]),
                 thing84=f32(g["thing84"]), thingType=int(g["thingType"], 16))
    elif p == 0x14c0:
        r.update(hook="RenderThing", r3=hex(f["r3"]), r4=hex(f["r4"]), r5=hex(f["r5"]), lr=code(f["lr"]),
                 r3_84=f32(g["rtThing84"]), r3Type=int(g["rtType"], 16))
    else:
        continue
    rows.append(r)
for h in map(json.loads, open(f"{run}/hooks.jsonl")):
    if h.get("hook") == "OrderedCollection::Add":
        rows.append({"hook": "OrderedCollection::Add", "at": "return", "tick": h["tick"], "icount": h["icount"],
                     "result": s32(h["r3"]), "collection": hex(h["entry_r3"]), "thing": hex(h["entry_r4"])})
    elif h.get("hook") == "ProjectedZSort":
        rows.append({"hook": "ProjectedZSort", "at": "return", "tick": h["tick"], "icount": h["icount"],
                     "result": s32(h["r3"]), "entry_r3": hex(h["entry_r3"]), "entry_r4": hex(h["entry_r4"]),
                     "entry_lr": code(h["entry_lr"])})
rows.sort(key=lambda r: (r["icount"], "at" in r))
with open(out, "w") as o:
    for r in rows: o.write(json.dumps(r, separators=(",", ":")) + "\n")
print(len(rows), "rows")
