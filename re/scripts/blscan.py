import sys,struct
d=open(sys.argv[1],'rb').read()
base=0x1c40
targets={int(t,16) for t in sys.argv[2:]}
for off in range(base,len(d)-3,4):
    w=struct.unpack('>I',d[off:off+4])[0]
    if (w>>26)==18 and (w&3)==1:
        li=w&0x3fffffc
        if li&0x2000000: li-=0x4000000
        a=0x10000000+off-base
        if a+li in targets: print(hex(a),'->',hex(a+li))
