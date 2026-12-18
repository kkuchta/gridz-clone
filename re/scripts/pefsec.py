import struct,sys
d=open(sys.argv[1],'rb').read()
tag1,tag2,arch,fv,ts,odv,ocv,cv,sc,isc,res=struct.unpack('>4s4s4sIIIIIHHI',d[:40])
print(tag1,tag2,arch,'sections',sc)
names=40+28*sc
for i in range(sc):
    no,da,tot,unp,clen,coff,kind,share,align,_=struct.unpack('>iIIIIIBBBB',d[40+28*i:68+28*i])
    print(i,'defaultAddr',hex(da),'total',hex(tot),'unpacked',hex(unp),'containerLen',hex(clen),'containerOff',hex(coff),'kind',kind)
