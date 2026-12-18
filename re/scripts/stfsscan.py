import sys,struct,re,bisect
d=open(sys.argv[1],'rb').read(); base=0x1c40; disps={int(x,16) for x in sys.argv[3:]}
funcs=[]
for l in open(sys.argv[2]):
    m=re.match(r'// ==== (\S+) @ ([0-9a-f]+) ====',l)
    if m: funcs.append((int(m.group(2),16),m.group(1)))
funcs.sort(); fa=[f[0] for f in funcs]
seen={}
for off in range(base,len(d)-3,4):
    w=struct.unpack('>I',d[off:off+4])[0]
    if (w>>26) in (52,36) and (w&0xffff) in disps:
        a=0x10000000+off-base; i=bisect.bisect_right(fa,a)-1
        seen.setdefault(funcs[i][1],[]).append(hex(w&0xffff))
for k,v in seen.items():
    if any(x in k for x in ('Camera','PGCam','Scale','World','Game')): print(k,v)
