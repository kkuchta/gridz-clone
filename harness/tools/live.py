# Client for `gridz_harness.py live`. Usage: live.py <run name> <command> [args]
#   run N | state | shot PATH | stop | ev '{"type":...}'
#   to X Y            steer the cursor to (X, Y) and wait until it gets there
#   click [hold]      button down, hold ticks (default 3), button up, 3 ticks
#   drag X Y [hold]   button down at the cursor, steer to (X, Y), hold ticks, button up
#   key K [ms]        press a key (QEMU qcode or combo) for ms (default 50), run 6 ticks
import json, os, socket, sys
run, cmd, args = sys.argv[1], sys.argv[2], sys.argv[3:]
sock = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "out", run, "live.sock")

def call(**req):
    s = socket.socket(socket.AF_UNIX); s.connect(sock)
    f = s.makefile("rw"); f.write(json.dumps(req) + "\n"); f.flush()
    r = json.loads(f.readline()); s.close()
    if "error" in r: sys.exit(r["error"])
    return r

def steer(x, y, step=8):
    call(cmd="event", type="mouse_to", x=x, y=y, max_step=step)
    for _ in range(200):
        r = call(cmd="run", ticks=2)
        if r["pending_mouse"] == 0: return r
    return r

if cmd == "run": r = call(cmd="run", ticks=int(args[0]))
elif cmd == "state": r = call(cmd="state")
elif cmd == "shot": r = call(cmd="shot", path=args[0])
elif cmd == "stop": r = call(cmd="stop")
elif cmd == "hmp": r = call(cmd="hmp", line=" ".join(args))
elif cmd == "read": r = call(cmd="read", addr=args[0], size=args[1])
elif cmd == "sample": r = call(cmd="sample", ms=float(args[0]) if args else 10)
elif cmd == "ev": r = call(cmd="event", **json.loads(args[0])); r = call(cmd="run", ticks=1)
elif cmd == "to": r = steer(int(args[0]), int(args[1]))
elif cmd == "click":
    call(cmd="event", type="button", down=True); call(cmd="run", ticks=int(args[0]) if args else 3)
    call(cmd="event", type="button", down=False); r = call(cmd="run", ticks=3)
elif cmd == "drag":
    call(cmd="event", type="button", down=True); call(cmd="run", ticks=3)
    steer(int(args[0]), int(args[1]), 4); call(cmd="run", ticks=int(args[2]) if len(args) > 2 else 3)
    call(cmd="event", type="button", down=False); r = call(cmd="run", ticks=3)
elif cmd == "key":
    call(cmd="event", type="key", key=args[0], hold_ms=int(args[1]) if len(args) > 1 else 50)
    r = call(cmd="run", ticks=6)
else: sys.exit(f"unknown command {cmd}")
print(json.dumps(r))
