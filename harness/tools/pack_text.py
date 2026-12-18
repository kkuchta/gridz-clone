"""Writes text.jsonl: every centred TextBackground::SetText(PUc) StringWidth (code+0x90a68), and with
setText regions every SetText(PUc) entry (code+0x90830). usage: pack_text.py OUT_DIR CAPTURE_DIR"""
import json, struct, sys
src, dst = sys.argv[1], sys.argv[2]
base = 0x3e2cdc40
def pstr(h):
    b = bytes.fromhex(h); return b[1:1 + b[0]].decode("mac_roman")
rows = []
for l in open(f"{src}/frames.jsonl"):
    f = json.loads(l); off = f["pc"] - base; g = f.get("regions", {})
    if off == 0x90a68:
        top, left, bottom, right = struct.unpack(">4h", bytes.fromhex(g["portRect"]))
        font, size, style = struct.unpack(">3h", bytes.fromhex(g["traits"]))
        w = f["r3"] & 0xFFFF
        rows.append({"hook": "StringWidth", "tick": f["tick"], "icount": f["icount"], "text": pstr(g["text"]),
                     "width": w, "portRect": {"top": top, "left": left, "bottom": bottom, "right": right},
                     "font": font, "size": size, "style": style,
                     "moveToH": (right - left) // 2 - (w >> 1) + 1})
    elif off == 0x90830 and g.get("setText"):
        rows.append({"hook": "SetText", "tick": f["tick"], "icount": f["icount"], "textBackground": hex(f["r3"]),
                     "text": pstr(g["setText"]),
                     "helpLine": g.get("helpLine") is not None and int(g["helpLine"], 16) == f["r3"]})
with open(f"{dst}/text.jsonl", "w") as o:
    for r in rows: o.write(json.dumps(r, separators=(",", ":"), ensure_ascii=False) + "\n")
print(dst, len(rows))
