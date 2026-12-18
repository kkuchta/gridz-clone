import sys,struct,re,bisect
d=open(sys.argv[1],'rb').read(); base=0x1c40; imm=int(sys.argv[3],16)
funcs=[]
for l in open(sys.argv[2]):
    m=re.match(r'// ==== (\S+) @ ([0-9a-f]+) ====',l)
    if m: funcs.append((int(m.group(2),16),m.group(1)))
funcs.sort(); fa=[f[0] for f in funcs]
for off in range(base,len(d)-3,4):
    w=struct.unpack('>I',d[off:off+4])[0]
    if (w>>26) in (14,24) and (w&0xffff)==imm:   # addi/li, ori
        a=0x10000000+off-base; i=bisect.bisect_right(fa,a)-1
        print(hex(a),'op%d rD=%d rA=%d'%(w>>26,(w>>21)&31,(w>>16)&31),funcs[i][1])
