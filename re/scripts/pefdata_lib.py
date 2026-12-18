# Unpacks the PEF's pattern-initialised data section and prints words: pefdata.py pef addr n [f]
import struct, sys
d = open('re/bin/Gridz.pef', 'rb').read()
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
DATA = 0x100aa3d0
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

def fl(a):
    w = word(a)
    return None if w is None else struct.unpack('>f', struct.pack('>I', w))[0]
def cstr(a):
    for base, m in mem.items():
        if base <= a < base + len(m):
            o = a - base; e = m.find(b'\0', o)
            s = m[o:e]
            if 3 <= len(s) < 80 and all(32 <= c < 127 for c in s): return s.decode()
    return None
