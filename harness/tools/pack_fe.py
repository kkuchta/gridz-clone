"""pack_fe.py RUN OUT T0 (then link_dtors.py OUT): object-id assignment from T0 on, in instruction order.
Rows: GDCObjectCtor (object, id, vtable then, final vtable/class from ram.bin), GetNextObjectID, SetObjectID,
and ChangeTime with the counter global. lr values are named by the function that holds them."""
import bisect, json, re, sys
run, out, t0 = sys.argv[1], sys.argv[2], int(sys.argv[3])
B = int(json.load(open(f"{run}/run.json"))["code_base"], 16)
# Data can move by a different amount than code; the base GDCObject vtable is 0xdb7778c on the committed snapshot.
_h = next(h for h in map(json.loads, open(f"{run}/hooks.jsonl")) if h.get("hook") == "GDCObjectCtor")
VT = 0x25375c0 + 0xdb7778c - int(_h["regions"]["ctorObject"][:8], 16)
funcs = []
for l in open("re/decomp/raw/all.c"):
    m = re.match(r"// ==== (\S+) @ ([0-9a-f]{8}) ====", l)
    if m: funcs.append((int(m.group(2), 16), m.group(1).lstrip(".")))
funcs.sort(); starts = [a for a, _ in funcs]
classes = {}; cur = None
for l in open("re/decomp/vtables.tsv"):
    m = re.match(r"== (.*) vtable @ ([0-9a-f]+)", l)
    if m: cur = int(m.group(2), 16); classes[cur] = m.group(1); continue
    m = re.match(r"\s+0x8\s+\S+\s+\.__dt__\d+(\w+?)Fv", l)
    if m and cur is not None and not classes[cur]: classes[cur] = m.group(1)
def where(v):
    if not (B <= v < B + 0x200000): return hex(v)
    s = v - B + 0x10000000; i = bisect.bisect_right(starts, s) - 1
    return f"code+{v-B:#x} {funcs[i][1]}+{s-funcs[i][0]:#x}" if i >= 0 else f"code+{v-B:#x}"
VB = 0xd000000; ram = open(f"{run}/virt.bin", "rb").read()  # replay --memsave 0xd000000:...
w32 = lambda a: int.from_bytes(ram[a-VB:a-VB+4], "big")
cls = lambda vt: classes.get((vt + VT) & 0xFFFFFFFF)
rows = []
fr = [d for d in map(json.loads, open(f"{run}/frames.jsonl")) if (d.get("regions") or {}).get("counterGlobal")]
before = [d for d in fr if d["tick"] < t0][-1:]  # the counter just before T0
for d in before + [d for d in fr if d["tick"] >= t0]:
    if True:
        c = d["regions"]["counterGlobal"]
        rows.append((d["icount"], {"hook": "ChangeTime", "tick": d["tick"], "icount": d["icount"], "now": d["r3"],
                                   "counter": int(c[:4], 16), "mask": int(c[4:], 16)}))
# Destructor: object, vtable and id at entry (frame rows) paired in order with the ret hook's lr/caller.
dfr = [d for d in map(json.loads, open(f"{run}/frames.jsonl")) if d["pc"] - B == 0x8ab0]
dhk = [h for h in map(json.loads, open(f"{run}/hooks.jsonl")) if h.get("hook") == "GDCObjectDtor"]
assert len(dfr) == len(dhk), (len(dfr), len(dhk))
for d, h in zip(dfr, dhk):
    assert d["r3"] == h["entry_r3"]
    if d["tick"] < t0: continue
    b = d["regions"]["dtorObject"]; vt = int(b[:8], 16)
    rows.append((d["icount"], {"hook": "GDCObjectDtor", "tick": d["tick"], "icount": d["icount"], "object": hex(d["r3"]),
                 "id": int(b[12:16], 16), "vtable": hex(vt), "vtableClass": cls(vt), "deleteFlag": h["entry_r4"] & 0xFFFF,
                 "lr": where(h["entry_lr"]), "caller": where(h["entry_caller"])}))
for h in map(json.loads, open(f"{run}/hooks.jsonl")):
    if h.get("hook") not in ("GetNextObjectID", "GDCObjectCtor", "SetObjectID"): continue
    if "hook" not in h or h["tick"] < t0 or h["hook"] == "Random": continue  # pokes have no hook
    r = {"hook": h["hook"], "tick": h["tick"], "icount": h["icount"]}
    g = h.get("regions") or {}
    if h["hook"] == "GetNextObjectID":
        r.update(high_r3=h["entry_r3"] & 0xFFFF, prev_r4=h["entry_r4"] & 0xFFFF, id=h["r3"] & 0xFFFF,
                 lr=where(h["entry_lr"]), caller=where(h["entry_caller"]))
    else:
        o = h["r3"] if h["hook"] == "GDCObjectCtor" else h["entry_r3"]
        b = g.get("ctorObject") or g.get("setIdObject")
        vt = int(b[:8], 16)
        r.update(object=hex(o), id=int(b[12:16], 16), vtable=hex(vt), vtableClass=cls(vt))
        if h["hook"] == "SetObjectID": r["id_r4"] = h["entry_r4"] & 0xFFFF
        r.update(lr=where(h["entry_lr"]), caller=where(h["entry_caller"]))
        for k in ("ctorCaller2", "ctorCaller3"):
            if g.get(k): r["caller" + k[-1]] = where(int(g[k], 16))
        # Final class from the RAM dump, if the object still carries this id there.
        fv = w32(o); fid = int.from_bytes(ram[o-VB+6:o-VB+8], "big")
        r.update(finalVtable=hex(fv), finalClass=cls(fv), finalIdMatches=fid == r["id"])
    rows.append((h["icount"], r))
# Text set on a TextBackground (help line included): object, Pascal string, caller. Repeats of the same text on
# the same object are dropped, so rows mark changes.
last = {}
for d in map(json.loads, open(f"{run}/frames.jsonl")):
    p = d["pc"] - B
    if d["tick"] < t0: continue
    if p == 0x29c30:
        rows.append((d["icount"], {"hook": "DoClick", "tick": d["tick"], "icount": d["icount"]})); continue
    if p != 0x90830: continue
    b = bytes.fromhex((d.get("regions") or {}).get("setText") or "")
    t = b[1:1 + b[0]].decode("mac_roman") if b else None
    if last.get(d["r3"]) == t: continue
    last[d["r3"]] = t
    rows.append((d["icount"], {"hook": "SetText", "tick": d["tick"], "icount": d["icount"], "object": hex(d["r3"]), "text": t,
                               "lr": where(d["lr"])}))
rows.sort(key=lambda x: x[0])
with open(out, "w") as f:
    for _, r in rows: f.write(json.dumps(r, separators=(",", ":")) + "\n")
import collections
ct = [r for _, r in rows if r["hook"] == "GDCObjectCtor"]
print(collections.Counter(r["hook"] for _, r in rows), "ctor ids", ct[0]["id"] if ct else None, "..", ct[-1]["id"] if ct else None)
import sys as _s
dt = [r for _, r in rows if r["hook"] == "GDCObjectDtor"]; print("dtors", len(dt))
print("final classes", collections.Counter(r["finalClass"] if r["finalIdMatches"] else "(gone)" for r in ct).most_common())
