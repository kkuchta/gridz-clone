# One step of a `live` session, logged like menus-1's steps.jsonl, with a screenshot after it.
# usage: step.py RUN NAME click X Y WAIT | hover X Y WAIT | key COMBO WAIT | menu MX MY IX IY WAIT | wait WAIT
# Screenshots go to harness/out/RUN/shots/TICK-NAME.png and rows to harness/out/RUN/steps.jsonl.
import json, os, socket, sys
run, name, kind, args = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "out", run)

def call(**req):
    s = socket.socket(socket.AF_UNIX); s.connect(os.path.join(out, "live.sock"))
    f = s.makefile("rw"); f.write(json.dumps(req) + "\n"); f.flush()
    r = json.loads(f.readline()); s.close()
    if "error" in r: sys.exit(r["error"])
    return r

def steer(x, y, step=12):
    call(cmd="event", type="mouse_to", x=x, y=y, max_step=step)
    for _ in range(300):
        if call(cmd="run", ticks=1)["pending_mouse"] == 0: return

row = {"name": name, "kind": kind}
if kind in ("click", "hover"):
    x, y, wait = int(args[0]), int(args[1]), int(args[2]); steer(x, y); row.update(x=x, y=y)
    if kind == "click":
        row["press"] = call(cmd="event", type="button", down=True)["tick"] + 1
        call(cmd="run", ticks=4); call(cmd="event", type="button", down=False)
    else:
        row["press"] = call(cmd="state")["tick"]
elif kind == "menu":
    mx, my, ix, iy, wait = map(int, args); steer(mx, my)
    row.update(x=mx, y=my, item=[ix, iy], press=call(cmd="event", type="button", down=True)["tick"] + 1)
    call(cmd="run", ticks=30); steer(ix, iy, 8); call(cmd="run", ticks=20); call(cmd="event", type="button", down=False)
elif kind == "key":
    wait = int(args[1]); row.update(key=args[0], press=call(cmd="event", type="key", key=args[0], hold_ms=50)["tick"] + 1)
else:
    wait = int(args[0]); row["press"] = call(cmd="state")["tick"]
r = call(cmd="run", ticks=wait)
os.makedirs(os.path.join(out, "shots"), exist_ok=True)
row["tick"] = r["tick"]; row["shot"] = f"shots/{r['tick']:06d}-{name}.png"
call(cmd="shot", path=os.path.join(out, row["shot"]))
with open(os.path.join(out, "steps.jsonl"), "a") as f: f.write(json.dumps(row) + "\n")
print(json.dumps(row))
