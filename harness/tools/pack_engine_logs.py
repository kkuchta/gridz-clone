"""pack_engine_logs.py HOOK_RUN CAPTURE: clicks.jsonl (pack_clicks), hooks.jsonl (Random returns and pokes) and a
camera.jsonl stub (one record per ChangeTime: tick, icount, now, lastTime; camera null)."""
import json, shutil, subprocess, sys
run, cap = sys.argv[1], sys.argv[2]
subprocess.check_call(["python3", "harness/tools/pack_clicks.py", run, cap])
shutil.copy(f"{run}/hooks.jsonl", f"{cap}/hooks.jsonl")
n = 0
with open(f"{cap}/camera.jsonl", "w") as o:
    for r in map(json.loads, open(f"{cap}/clicks.jsonl")):
        if r["hook"] != "ChangeTime": continue
        o.write(json.dumps({"frame": n, "tick": r["tick"], "icount": r["icount"], "now": r["now"],
                            "lastTime": int(r["lastTime"], 16), "camera": None, "woken": []}, separators=(",", ":")) + "\n"); n += 1
print(n, "passes")
