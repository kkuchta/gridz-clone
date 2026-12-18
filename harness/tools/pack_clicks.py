"""Writes clicks.jsonl (play-1's format) from a click-hook replay; with --whip also whip.jsonl.

usage: pack_clicks.py OUT_DIR CAPTURE_DIR [--whip]
"""
import json, struct, sys

src, dst = sys.argv[1], sys.argv[2]
whip = "--whip" in sys.argv
import os; base = int(os.environ.get("GRIDZ_BASE", "0x3e2cdc40"), 0)
NAMES = {0x5d7d0: "ChangeTime", 0x29c30: "DoClick", 0x454a0: "HandleISpEvent", 0x73eb8: "CursorMoveBy",
         0x32e20: "PlayerMakeRobot", 0x2f800: "PlantPost", 0x5e8c0: "CheckState", 0x74c00: "StartDrag",
         0x74820: "EndDrag", 0x65fa0: "GuideRobot", 0x7eac0: "Board::PlantPost", 0x7ab80: "ArmController"}
CT_KEYS = ["dt", "lastTime", "gameMouse", "gameClickFlags", "gameLastClick", "gameClickedButton", "gameTrackFlag",
           "gameTool", "gameDragFlag", "cursorPos", "windowOrigin", "viewFloats"]


def s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


def f3(h):
    return list(struct.unpack(">3f", bytes.fromhex(h))) if h else None


def code(v):
    return f"code+{v - base:#x}" if base <= v < base + 0x100000 else hex(v)


clicks, arm_in = [], []
ct = -1
for line in open(f"{src}/frames.jsonl"):
    f = json.loads(line)
    name = NAMES.get(f["pc"] - base)
    if name is None:  # hooks packed elsewhere, such as Camera_Thing and bullets
        continue
    g = f.get("regions", {})
    if name == "ArmController":
        arm_in.append(f)
        continue
    r = {"hook": name}
    if name == "ChangeTime":
        ct += 1
        r.update(frame=ct, tick=f["tick"], icount=f["icount"], now=f["r4"])
        r.update({k: g.get(k) for k in CT_KEYS})
    else:
        r.update(tick=f["tick"], icount=f["icount"], r3=hex(f["r3"]), r4=hex(f["r4"]), lr=code(f["lr"]))
        if name == "DoClick":
            r.update(v=(f["r4"] >> 16) & 0xFFFF, h=f["r4"] & 0xFFFF)
        elif name == "CursorMoveBy":
            r.update(v=g.get("cursorV"), h=g.get("cursorH"), f1=g.get("f1"), f2=g.get("f2"), f3=g.get("f3"),
                     cursorPos=g.get("cursorPos"), mouse=g.get("gameMouse"))
        elif name == "PlantPost":
            r.update(cursorPos=g.get("cursorPos"))
        elif name == "Board::PlantPost":
            r.update(px=s32(f["r4"]), py=s32(f["r5"]), player=s32(f["r6"]), kind=s32(f["r7"]),
                     cursorPos=g.get("cursorPos"))
    clicks.append(r)
with open(f"{dst}/clicks.jsonl", "w") as o:
    for r in clicks:
        o.write(json.dumps(r, separators=(",", ":")) + "\n")
counts = {}
for r in clicks:
    counts[r["hook"]] = counts.get(r["hook"], 0) + 1
print(dst, counts)

if whip:
    rets = [json.loads(l) for l in open(f"{src}/hooks.jsonl")]
    rets = [h for h in rets if h.get("hook") == "ArmController"]
    rows, ri = [], 0
    for f in arm_in:
        g = f["regions"]
        # The return that follows this entry: the next ArmController return at or after its icount.
        while ri < len(rets) and rets[ri]["icount"] < f["icount"]:
            ri += 1
        ret = rets[ri] if ri < len(rets) and rets[ri].get("entry_r3") == f["r3"] else None
        if ret:
            ri += 1
        st = bytes.fromhex(g["armState"]) if g.get("armState") else None

        def arm(b):
            return None if b is None else {"whipping": b[0], "frame": struct.unpack(">h", b[2:4])[0],
                                            "timer": struct.unpack(">i", b[4:8])[0]}
        row = {"tick": f["tick"], "icount": f["icount"], "arm": hex(f["r3"]), "armThing": hex(f["r4"]),
               "enslaver": g.get("enslaver") and hex(int(g["enslaver"], 16)),
               "enslaverPos": f3(g.get("enslaverPos")), "enslaverRot": f3(g.get("enslaverRot")),
               "armPos": f3(g.get("armPos")), "before": arm(st)}
        if ret:
            rg = ret["regions"]
            row["returnIcount"] = ret["icount"]
            row["after"] = arm(bytes.fromhex(rg["armStateAfter"])) if rg.get("armStateAfter") else None
            row["armPosAfter"] = f3(rg.get("armPosAfter"))
            segs = bytes.fromhex(rg["segments"]) if rg.get("segments") else None
            row["segments"] = [{"thing": hex(struct.unpack(">I", segs[4 * i:4 * i + 4])[0]) if segs else None,
                                "pos": f3(rg.get(f"seg{i}Pos")),
                                "type": struct.unpack(">h", bytes.fromhex(rg[f"seg{i}Type"]))[0]
                                if rg.get(f"seg{i}Type") else None} for i in range(9)]
        else:
            row["returned"] = False
        rows.append(row)
    with open(f"{dst}/whip.jsonl", "w") as o:
        for r in rows:
            o.write(json.dumps(r, separators=(",", ":")) + "\n")
    print("whip rows", len(rows), "without return", sum(1 for r in rows if r.get("returned") is False))
