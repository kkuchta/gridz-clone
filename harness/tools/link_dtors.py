"""link_dtors.py FILE: give ctor rows dtorTick (when this object, with this id, is destroyed in the file) and dtor
rows ctorTick and the ctor's lr/caller; rewrites FILE."""
import json, sys
rows = [json.loads(l) for l in open(sys.argv[1])]
live = {}
for r in rows:
    if r["hook"] == "GDCObjectCtor": live[(r["object"], r["id"])] = r
    elif r["hook"] == "GDCObjectDtor":
        c = live.pop((r["object"], r["id"]), None)
        if c:
            c["dtorTick"] = r["tick"]; r["ctorTick"] = c["tick"]; r["ctorCaller"] = c["caller"]
with open(sys.argv[1], "w") as o:
    for r in rows: o.write(json.dumps(r, separators=(",", ":")) + "\n")
