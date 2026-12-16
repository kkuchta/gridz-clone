"""Enumerate every resource across the Gridz MacBinary files, including Quilt packs."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rsrc import read_macbinary, parse_rsrc


def quilt_entries(mb):
    """Split a Quilt Patchwork file (qDir index + data fork) into groups."""
    qdir = [r for r in parse_rsrc(mb['rsrc']) if r['type'] == b'qDir'][0]['data']
    D = mb['data']
    groups = {}
    order = []
    for i in range(0, len(qdir), 60):
        e = qdir[i:i + 60]
        t, rid, sz, off = struct.unpack('>4sIII', e[:16])
        rid = struct.unpack('>h', e[6:8])[0]
        name = e[28:28 + e[27]].decode('mac_roman')
        if name not in groups:
            groups[name] = []
            order.append(name)
        groups[name].append(dict(type=t, id=rid, name=None, attrs=0,
                                 data=D[off:off + sz], qoff=off, qindex=i // 60))
    return [(n, groups[n]) for n in order]


def all_files(root):
    for dp, dn, fn in os.walk(root):
        dn.sort()
        for f in sorted(fn):
            p = os.path.join(dp, f)
            rel = os.path.relpath(p, root)
            yield rel, read_macbinary(open(p, 'rb').read())
