import struct, sys
def parse(path):
    d = open(path,'rb').read()
    doff, moff, dlen, mlen = struct.unpack('>IIII', d[:16])
    m = d[moff:moff+mlen]
    tl_off, nl_off = struct.unpack('>HH', m[24:28])
    tl = m[tl_off:]
    n = struct.unpack('>h', tl[:2])[0] + 1
    out = []
    for i in range(n):
        t, cnt, ref = struct.unpack('>4sHH', tl[2+8*i:10+8*i])
        for j in range(cnt+1):
            rid, noff, attr_off = struct.unpack('>hHI', tl[ref+12*j:ref+12*j+8])
            attr = attr_off >> 24; off = attr_off & 0xffffff
            name = None
            if noff != 0xffff:
                L = m[nl_off+noff]; name = m[nl_off+noff+1:nl_off+noff+1+L].decode('mac_roman')
            ln = struct.unpack('>I', d[doff+off:doff+off+4])[0]
            out.append((t.decode('mac_roman'), rid, name, attr, d[doff+off+4:doff+off+4+ln]))
    return out
if __name__ == '__main__':
    from collections import Counter
    rs = parse(sys.argv[1])
    c = Counter(r[0] for r in rs)
    for t,k in sorted(c.items()): print(repr(t), k, sum(len(r[4]) for r in rs if r[0]==t))
    if len(sys.argv) > 2:
        for r in rs:
            if r[0] == sys.argv[2]: print(r[1], r[2], len(r[4]), r[4][:48].hex())
