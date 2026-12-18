import sys,struct,re,bisect
d=open(sys.argv[1],'rb').read(); base=0x1c40
funcs=[]
for l in open(sys.argv[2]):
    m=re.match(r'// ==== (\S+) @ ([0-9a-f]+) ====',l)
    if m: funcs.append((int(m.group(2),16),m.group(1)))
funcs.sort(); fa=[f[0] for f in funcs]
W=lambda o:struct.unpack('>I',d[o:o+4])[0]
for off in range(base,len(d)-3,4):
    w=W(off)
    if (w>>26)==14 and ((w>>21)&31)==3 and (w&0xffff) in (0xa0,0xac,0xb8):  # addi r3,rA,imm
        a=0x10000000+off-base
        for k in range(1,8):
            w2=W(off+4*k)
            if (w2>>26)==18 and (w2&3)==1:
                li=w2&0x3fffffc
                if li&0x2000000: li-=0x4000000
                t=a+4*k+li; i=bisect.bisect_right(fa,a)-1
                print(hex(a),hex(w&0xffff),'->',hex(t),funcs[i][1]); break
