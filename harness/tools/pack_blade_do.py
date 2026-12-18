"""pack_blade_do.py RUN CAP OUT: selection-3's draw-order rows (ChangeTime, BuildScene, OrderedCollection::Add entry and
return, ProjectedZSort returns, RenderThing) plus AddToScene, CopyTo and scaler rows, each tagged with the RenderThing it
belongs to, with destination rects in view-offscreen and window coordinates. Positions come from CAP/camera.jsonl."""
import json, struct, sys
run, cap, out = sys.argv[1], sys.argv[2], sys.argv[3]
import os; B = int(os.environ.get("GRIDZ_BASE", "0x3e2cdc40"), 0)
code = lambda v: f"code+{v - B:#x}" if B <= v < B + 0x200000 else hex(v)
f32 = lambda h: {"hex": h, "value": struct.unpack(">f", bytes.fromhex(h))[0]}
s32 = lambda v: v - (1 << 32) if v & 0x80000000 else v
rect = lambda h: list(struct.unpack(">4h", bytes.fromhex(h))) if h else None
SCALERS = {0x4e000: "ScalePixMapTransparent", 0x4e260: "Scale_4e260", 0x4e530: "Scale_4e530", 0x4e7d0: "Scale_4e7d0",
           0x4fb50: "Scale_4fb50", 0x51f68: "Copy0x24TableCall"}
COPYTO = {0x57fcc: "AnimWorld::CopyFrame:CopyToCall", 0x598d0: "MultiWorld::CopyFrame:CopyToCall",
          0x51940: "OffScreen::CopyTo(OffScreen,s,Rect,s,UChar,OffScreen)"}
cams = {c["tick"]: {w[0]: w[1:] for w in c.get("woken") or []} for c in map(json.loads, open(f"{cap}/camera.jsonl"))}
pos = {}
frames = [json.loads(l) for l in open(f"{run}/frames.jsonl")]
VIEW = 0xdeaa750
# The view offscreen's pixel base: a CopyTo into it followed by a scaler call gives r10 - (top*656 + left).
from collections import Counter
cands = Counter()
for i, f in enumerate(frames):
    if f["pc"] - B in COPYTO and f["r4"] == VIEW:
        t, l, _, _ = rect((f.get("regions") or {})["ctRect"])
        nxt = next((x for x in frames[i + 1:i + 30] if x["pc"] - B in SCALERS and x["r9"] == 656), None)
        if nxt: cands[nxt["r10"] - (t * 656 + l)] += 1
base = cands.most_common(1)[0][0] if cands else None
print("base candidates", [(hex(k), v) for k, v in cands.most_common(4)])
win = next(rect((f.get("regions") or {}).get("rect5")) for f in frames if f["pc"] - B == 0x54390 and f["r3"] == VIEW)
dv, dh = win[0], win[1]
rows, cur, order, bs = [], None, 0, None
for f in frames:
    p, g = f["pc"] - B, f.get("regions") or {}
    r = {"tick": f["tick"], "icount": f["icount"]}
    if p == 0x5d7d0:
        r.update(hook="ChangeTime", now=f["r3"]); pos = cams.get(f["tick"], {})
    elif p == 0x1d40:
        r.update(hook="Thing::BuildScene", camera=hex(f["r3"]), lr=code(f["lr"])); order = 0; cur = None; bs = f["tick"]
    elif p == 0x45e30:
        th = hex(f["r4"])
        r.update(hook="OrderedCollection::Add", collection=hex(f["r3"]), thing=th, lr=code(f["lr"]),
                 thing84=f32(g["thing84"]), thingType=int(g["thingType"], 16) if g.get("thingType") else None, pos=pos.get(th))
    elif p == 0x14c0:
        th = hex(f["r3"]); cur = th
        r.update(hook="RenderThing", order=order, r3=th, r4=hex(f["r4"]), r5=hex(f["r5"]), lr=code(f["lr"]),
                 r3_84=f32(g["rtThing84"]), r3Type=int(g["rtType"], 16), pos=pos.get(th)); order += 1
    elif p in (0x89e40, 0x84f80):
        r.update(hook="PieceSprite::AddToScene" if p == 0x89e40 else "Sprite_gdc::AddToScene", thing=hex(f["r3"]),
                 renderThing=cur)
    elif p in COPYTO:
        rr = rect(g.get("ctRect"))
        r.update(hook=COPYTO[p], this=hex(f["r3"]), dest=hex(f["r4"]), dstRect=rr, renderThing=cur)
        if f["r4"] == VIEW and rr: r["windowRect"] = [rr[0] + dv, rr[1] + dh, rr[2] + dv, rr[3] + dh]
    elif p in SCALERS:
        r.update(hook=SCALERS[p], srcW=s32(f["r3"]), srcH=s32(f["r4"]), dstW=s32(f["r7"]), dstH=s32(f["r8"]),
                 dstRowBytes=s32(f["r9"]), dst=hex(f["r10"]), renderThing=cur)
        if f["r9"] == 656 and base is not None and p != 0x51f68:
            v, h = divmod(f["r10"] - base, 656)
            r["dstPoint"] = {"v": v, "h": h}
            r["windowRect"] = [v + dv, h + dh, v + dv + s32(f["r8"]), h + dh + s32(f["r7"])]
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
print(len(rows), "rows; view base", hex(base) if base else None, "window offset", (dv, dh))
