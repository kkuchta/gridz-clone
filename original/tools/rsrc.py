"""MacBinary and resource fork parsing."""
import struct


def macroman(b):
    return b.decode('mac_roman')


def read_macbinary(data):
    """Return dict with name, type, creator, flags, data fork, resource fork."""
    if data[0] != 0 or data[74] != 0 or data[82] != 0:
        raise ValueError('not MacBinary')
    nlen = data[1]
    name = macroman(data[2:2 + nlen])
    ftype = data[65:69]
    creator = data[69:73]
    flags = (data[73] << 8) | data[101]
    dlen, rlen = struct.unpack('>II', data[83:91])
    sec2 = struct.unpack('>H', data[120:122])[0] if data[122] >= 129 else 0
    off = 128 + ((sec2 + 127) // 128) * 128
    dfork = data[off:off + dlen]
    off += (dlen + 127) // 128 * 128
    rfork = data[off:off + rlen]
    return dict(name=name, type=ftype, creator=creator, flags=flags,
                data=dfork, rsrc=rfork)


def parse_rsrc(r):
    """Return list of dicts: type (bytes), id, name, attrs, data."""
    if len(r) < 16:
        return []
    doff, moff, dlen, mlen = struct.unpack('>IIII', r[:16])
    m = r[moff:moff + mlen]
    attrs_map, tloff, nloff = struct.unpack('>HHH', m[22:28])
    ntypes = struct.unpack('>h', m[tloff:tloff + 2])[0] + 1
    out = []
    for i in range(ntypes):
        e = tloff + 2 + i * 8
        rtype = m[e:e + 4]
        cnt, refoff = struct.unpack('>HH', m[e + 4:e + 8])
        for j in range(cnt + 1):
            re = tloff + refoff + j * 12
            rid, noff = struct.unpack('>hH', m[re:re + 4])
            attr = m[re + 4]
            dptr = int.from_bytes(m[re + 5:re + 8], 'big')
            name = None
            if noff != 0xFFFF:
                p = nloff + noff
                name = macroman(m[p + 1:p + 1 + m[p]])
            p = doff + dptr
            ln = struct.unpack('>I', r[p:p + 4])[0]
            out.append(dict(type=rtype, id=rid, name=name, attrs=attr,
                            data=r[p + 4:p + 4 + ln]))
    return out
