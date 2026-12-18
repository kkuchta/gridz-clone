# Drives a running QEMU over QMP: shot <png>, move dx dy, click, key <combo>, hmp <line>
import sys, os, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")); import gridz_harness as g
sock = os.environ.get("QMP", "/tmp/os9qmp.sock")
q = g.QMP(sock, timeout=5)
cmd, args = sys.argv[1], sys.argv[2:]
if cmd == "shot": q.cmd("screendump", filename=args[0], format="png")
elif cmd == "move": print(q.hmp(f"mouse_move {args[0]} {args[1]}"))
elif cmd == "click":
    import time; q.hmp("mouse_button 1"); time.sleep(0.15); q.hmp("mouse_button 0")
elif cmd == "dclick":
    import time
    for _ in range(2): q.hmp("mouse_button 1"); time.sleep(0.08); q.hmp("mouse_button 0"); time.sleep(0.08)
elif cmd == "down": q.hmp("mouse_button 1")
elif cmd == "up": q.hmp("mouse_button 0")
elif cmd == "key": print(q.hmp(f"sendkey {args[0]} 100"))
elif cmd == "hmp": print(q.hmp(" ".join(args)))
if cmd == "goto":
    # Slam to the top-left corner, then move in small steps (Mac OS accelerates big jumps).
    import time
    x, y = round(int(args[0]) * 2.05), round(int(args[1]) * 1.92); step = int(args[2]) if len(args) > 2 else 4
    for _ in range(60): q.hmp("mouse_move -40 -40"); time.sleep(0.005)
    time.sleep(0.1)
    while x > 0 or y > 0:
        dx, dy = min(step, x), min(step, y); x -= dx; y -= dy
        q.hmp(f"mouse_move {dx} {dy}"); time.sleep(0.02)
if cmd == "rmove":
    import time
    x, y = round(int(args[0]) * 2.05), round(int(args[1]) * 1.92)
    while x or y:
        dx = max(-4, min(4, x)); dy = max(-4, min(4, y)); x -= dx; y -= dy
        q.hmp(f"mouse_move {dx} {dy}"); time.sleep(0.02)
def pos():
    r = q.hmp("xp /2hx 0x4828").split(":")[1].split()
    return int(r[1], 16), int(r[0], 16)  # (h, v)
if cmd == "to":
    import time
    tx, ty = int(args[0]), int(args[1])
    for _ in range(200):
        x, y = pos()
        if (x, y) == (tx, ty): break
        dx, dy = tx - x, ty - y
        q.hmp(f"mouse_move {max(-6, min(6, dx))} {max(-6, min(6, dy))}"); time.sleep(0.03)
    print("at", pos())
if cmd == "type":
    import time
    for c in g.key_combos(" ".join(args)):
        q.hmp(f"sendkey {c} 60"); time.sleep(0.15)
