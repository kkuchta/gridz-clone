import sys,struct,re,bisect,collections
pef,allc=sys.argv[1],sys.argv[2]; roots=sys.argv[3:]
d=open(pef,'rb').read(); base=0x1c40
funcs=[]
for l in open(allc):
    m=re.match(r'// ==== (\S+) @ ([0-9a-f]+) ====',l)
    if m: funcs.append((int(m.group(2),16),m.group(1)))
funcs.sort(); fa=[f[0] for f in funcs]; name=dict(funcs)
edges=collections.defaultdict(set)
for off in range(base,len(d)-3,4):
    w=struct.unpack('>I',d[off:off+4])[0]
    if (w>>26)==18 and (w&3)==1:
        li=w&0x3fffffc
        if li&0x2000000: li-=0x4000000
        a=0x10000000+off-base; i=bisect.bisect_right(fa,a)-1
        if i>=0: edges[fa[i]].add(a+li)
targets={0x10013180:'GetRandom',0x100a2c88:'Random'}
for r in roots:
    r=int(r,16); seen={r:None}; q=[r]; found=[]
    while q:
        x=q.pop(0)
        for y in edges.get(x,()):
            if y in targets: found.append((x,y)); continue
            if y not in seen and y in name: seen[y]=x; q.append(y)
    print('==',name.get(r,hex(r)))
    for x,y in found:
        path=[];z=x
        while z is not None: path.append(name.get(z,hex(z))); z=seen[z]
        print('  ',targets[y],'<-',' <- '.join(path))
