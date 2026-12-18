# Unpacks the PEF's pattern-initialised data section and prints words: pefdata.py pef addr n [f]
import struct, sys
d = open(sys.argv[1], 'rb').read()
sc = struct.unpack('>H', d[32:34])[0]
secs = []
for i in range(sc):
    no, da, tot, unp, clen, coff, kind, share, align, _ = struct.unpack('>iIIIIIBBBB', d[40+28*i:68+28*i])
    secs.append((da, tot, unp, clen, coff, kind))
def unpack(b):
    out = bytearray(); i = 0
    def cnt():
        nonlocal i
        v = 0
        while True:
            c = b[i]; i += 1; v = (v << 7) | (c & 0x7f)
            if not c & 0x80: return v
    while i < len(b):
        op = b[i] >> 5; c = b[i] & 0x1f; i += 1
        if c == 0: c = cnt()
        if op == 0: out += bytes(c)
        elif op == 1: out += b[i:i+c]; i += c
        elif op == 2: r = cnt(); out += b[i:i+c] * (r + 1); i += c
        elif op == 3:
            cs = c; us = cnt(); rc = cnt()
            common = b[i:i+cs]; i += cs; out += common
            for _ in range(rc): out += b[i:i+us]; i += us; out += common
        elif op == 4:
            cs = c; us = cnt(); rc = cnt(); out += bytes(cs)
            for _ in range(rc): out += b[i:i+us]; i += us; out += bytes(cs)
        else: raise Exception('op %d' % op)
    return out
mem = {}
DATA = int(sys.argv[4], 16) if len(sys.argv) > 4 else 0
for da, tot, unp, clen, coff, kind in secs:
    raw = d[coff:coff+clen]
    if kind == 2: data = unpack(raw)
    elif kind in (0, 1): data = raw
    else: continue
    da = 0x10000000 if kind == 0 else DATA
    mem[da] = bytes(data) + bytes(max(0, tot - len(data)))
def word(a):
    for base, m in mem.items():
        if base <= a < base + len(m) - 3: return struct.unpack('>I', m[a-base:a-base+4])[0]
    return None
a = int(sys.argv[2], 16); n = int(sys.argv[3])
for k in range(n):
    w = word(a + 4*k)
    if w is None: print(hex(a+4*k), 'n/a'); continue
    print(hex(a+4*k), '%08x' % w, struct.unpack('>f', struct.pack('>I', w))[0])
if len(sys.argv) > 5:
    import re as _re
    m = mem[DATA]
    for pat in sys.argv[5:]:
        for mm in _re.finditer(pat.encode(), m):
            s = m[mm.start():m.index(b'\0', mm.start())]
            print(hex(DATA + mm.start()), s)
