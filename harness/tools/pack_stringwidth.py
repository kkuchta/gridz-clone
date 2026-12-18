# Packs a StringWidth replay's frames.jsonl (+hooks.jsonl) into play-1's sw row format.
import json, sys
frames, hooks, base = sys.argv[1], sys.argv[2], int(sys.argv[3], 16)
H = {0x5d7d0: "ChangeTime", 0xa1728: "SetPort", 0xa16e0: "TextFont", 0xa16f8: "TextSize", 0xa1710: "TextFace",
     0xa1b60: "TextMode", 0xa1908: "DrawString", 0xa1b48: "StringWidth", 0x90a68: "TextBackground::SetText:StringWidth"}
def pstr(h):
    b = bytes.fromhex(h); return b[1:1 + b[0]].decode("mac_roman")
def s16(h): v = int(h, 16); return v - 0x10000 if v & 0x8000 else v
rets = [json.loads(l) for l in open(hooks)]
port, st, out = None, {}, []
for l in open(frames):
    f = json.loads(l); name = H[f["pc"] - base]; lr = f"code+{f['lr'] - base:x}"
    r = {"hook": name, "tick": f["tick"], "icount": f["icount"]}
    reg = f.get("regions", {})
    if name == "ChangeTime": r["now"] = f["r3"]
    elif name == "SetPort": port = f"{f['r3']:#x}"; r.update(port=port, lr=lr)
    elif name in ("TextFont", "TextSize", "TextFace", "TextMode"):
        r.update(value=f["r3"], lr=lr); st.setdefault(port, {})[name] = f["r3"]
    elif name in ("DrawString", "StringWidth"):
        s = st.get(port, {})
        r.update(text=pstr(reg["swText"]), lr=lr, port=port, font=s.get("TextFont"), size=s.get("TextSize"), face=s.get("TextFace"))
        if name == "StringWidth":
            ret = next(h for h in rets if h["icount"] > f["icount"])
            r.update(lr=f"code+{ret['entry_lr'] - base:x}", width=ret["short"], returnTick=ret["tick"])
    else:
        t = bytes.fromhex(reg["traits"]); pr = bytes.fromhex(reg["portRect"])
        r.update(text=pstr(reg["text"]), width=f["r3"], portRect=[s16(pr[i:i+2].hex()) for i in range(0, 8, 2)],
                 font=s16(t[0:2].hex()), size=s16(t[2:4].hex()), style=s16(t[4:6].hex()), moveToH=s16(reg["mode"]))
    out.append(r)
for r in out: print(json.dumps(r, ensure_ascii=False))
