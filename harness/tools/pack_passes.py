"""Writes harness/captures/<cap>/passes.jsonl: for each frames/T.png, the game pass
whose window blit is the last one before the screenshot.

usage: python3 pack_passes.py CAPTURE SRC_RUN
"""
import json, os, sys, bisect, struct

BASE = int(os.environ.get("GRIDZ_BASE", "0x3e2cdc40"), 0)
CHANGETIME = BASE + 0x5d7d0
BLITS = {BASE + o: n for o, n in [(0x54390, "DuplicateToWindow"), (0x54590, "DuplicateToWindowHFlip"),
         (0x50500, "CopyTo"), (0x506e0, "CopyTo"), (0x50c60, "CopyTo"), (0x52210, "CopyTo"),
         (0x524e0, "CopyEveryScanLine16"), (0x52970, "CopyEveryOtherScanLine16")]}

cap, src = sys.argv[1], sys.argv[2]
run = f"harness/out/{src}"
ticks_icount = {}
for line in open(f"{run}/state.jsonl"):
    r = json.loads(line)
    ticks_icount[r["tick"]] = r["icount"]
passes, blits, consoles = [], [], []
for line in open(f"{run}/frames.jsonl"):
    r = json.loads(line)
    if r["pc"] == CHANGETIME:
        passes.append(r)
    elif r["pc"] in BLITS:
        if r["pc"] in (BASE + 0x54390, BASE + 0x54590):
            blits.append(r)
        elif r["pc"] == BASE + 0x50c60 and r["r4"] == 0 and (r.get("regions") or {}).get("rect6"):
            consoles.append(r)  # a null port: OffScreen::CopyTo copies to the screen device
    else:
        continue  # other hooks in the run
renders = [json.loads(l) for l in open(f"{run}/hooks.jsonl")]
renders = [r for r in renders if r.get("hook") == "Render"]
pi = [p["icount"] for p in passes]
bi = [b["icount"] for b in blits]
ri = [r["icount"] for r in renders]
ci = [c["icount"] for c in consoles]

out, missing = [], []
shots = sorted(int(f[:-4]) for f in os.listdir(f"harness/captures/{cap}/frames") if f.endswith(".png"))
for t in shots:
    if t not in ticks_icount:
        missing.append(t)
        continue
    s = ticks_icount[t]
    rec = {"tick": t, "icount": s}
    def pass_of(ic):
        j = bisect.bisect_left(pi, ic) - 1
        return passes[j] if j >= 0 else None
    k = bisect.bisect_left(bi, s) - 1
    last = {}
    for b in blits[max(0, k - 50):k + 1]:
        last[b["regions"]["rect5"]] = b
    shown = []
    for b in sorted(last.values(), key=lambda b: b["icount"]):
        p = pass_of(b["icount"])
        t, l, bo, ri_ = struct.unpack(">4h", bytes.fromhex(b["regions"]["rect5"]))
        shown.append({"fn": BLITS[b["pc"]], "rect": [t, l, bo, ri_], "src": hex(b["r3"]), "tick": b["tick"], "icount": b["icount"],
                      "pass": p and {"tick": p["tick"], "guest_ticks": p["guest_ticks"], "dt": p["dt"], "icount": p["icount"]}})
    if shown:
        rec["pass"] = shown[-1]["pass"]
        rec["blits"] = shown
        n = pass_of(s)
        if n and rec["pass"] and n["icount"] != rec["pass"]["icount"]:
            rec["next_pass_started"] = {"tick": n["tick"], "icount": n["icount"]}
    k = bisect.bisect_left(ci, s) - 1
    last = {}
    for b in consoles[max(0, k - 400):k + 1]:
        last[b["regions"]["rect6"]] = b
    con = []
    for b in sorted(last.values(), key=lambda b: b["icount"]):
        p = pass_of(b["icount"])
        con.append({"rect": list(struct.unpack(">4h", bytes.fromhex(b["regions"]["rect6"]))), "src": hex(b["r3"]),
                    "tick": b["tick"], "icount": b["icount"], "pass": p and p["tick"]})
    if con:
        rec["console"] = con
        if os.environ.get("CONSOLE_IN_BLITS"):
            for b in sorted(last.values(), key=lambda b: b["icount"]):
                p = pass_of(b["icount"])
                rec.setdefault("blits", []).append({"fn": "OffScreen::CopyTo(GrafPtr,s,Rect*,s)",
                    "rect": list(struct.unpack(">4h", bytes.fromhex(b["regions"]["rect6"]))), "src": hex(b["r3"]),
                    "tick": b["tick"], "icount": b["icount"],
                    "pass": p and {"tick": p["tick"], "guest_ticks": p["guest_ticks"], "dt": p["dt"], "icount": p["icount"]}})
            rec["blits"].sort(key=lambda b: b["icount"])
    m = bisect.bisect_left(ri, s) - 1
    if m >= 0:
        rec["render_return"] = {"tick": renders[m]["tick"], "icount": renders[m]["icount"]}
    out.append(rec)
with open(f"harness/captures/{cap}/passes.jsonl", "w") as f:
    for r in out:
        f.write(json.dumps(r, separators=(",", ":")) + "\n")
print(cap, len(out), "rows; missing", missing[:10], len(missing))
