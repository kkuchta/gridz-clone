"""Usage: python3 -I re/scripts/check-heap-next-fit.py harness/captures/<run>/allocs.jsonl [v]

Replay an allocs.jsonl through a model of the MSL large-block heap (next-fit per chunk).
Only chunks created during the log are modelled (they start empty). Each logged large `new`
that lands in a modelled chunk is checked against the prediction, then the observed result is
forced into the model so later predictions start from the true state as far as the log shows it.
When the log has `malloc`/`free` rows (which include every `new`/`delete`), those are replayed
instead, so direct malloc callers are modelled too."""
import json, sys, collections
recs = [json.loads(l) for l in open(sys.argv[1])]
verbose = len(sys.argv) > 2
bs = lambda n: max(0x60, (n + 0x17) & ~0xF)

class Chunk:
    def __init__(s, base, size):
        s.base, s.size = base, size
        first = base + 0x18
        s.free = {first: size - 0x20}          # free block addr -> size
        s.nxt = {first: first}; s.prv = {first: first}
        s.rover = first
    def contains(s, a): return s.base <= a < s.base + s.size
    def unlink(s, b):
        n, p = s.nxt.pop(b), s.prv.pop(b)
        if n == b: s.rover = None; return
        s.nxt[p] = n; s.prv[n] = p
        if s.rover == b: s.rover = n
    def predict(s, req):
        b = s.rover
        if b is None: return None
        while True:
            if s.free[b] >= req: return b
            b = s.nxt[b]
            if b == s.rover: return None
    def take(s, blk, req):
        """carve [blk, blk+req) out of the free block containing it; returns False on conflict"""
        host = next((f for f, z in s.free.items() if f <= blk and blk + req <= f + z), None)
        if host is None: return False
        hz = s.free[host]
        if host == blk:
            if hz - req > 0x5f:
                rem = blk + req
                s.free[rem] = hz - req
                n = s.nxt[blk]; s.nxt[blk] = rem; s.prv[rem] = blk; s.nxt[rem] = n; s.prv[n] = rem
            s.rover = s.nxt[blk]
            del s.free[blk]; s.unlink(blk)
            if s.rover == blk: s.rover = None
        else:   # observed result is not at a free block's start: something unlogged split it
            s.free[host] = blk - host
            tail = host + hz - (blk + req)
            if tail > 0:
                rem = blk + req; s.free[rem] = tail
                n = s.nxt[host]; s.nxt[host] = rem; s.prv[rem] = host; s.nxt[rem] = n; s.prv[n] = rem
        return True
    def release(s, blk, z):
        # insert before rover, become rover, coalesce with physical neighbours
        if s.rover is None:
            s.free[blk] = z; s.nxt[blk] = s.prv[blk] = blk; s.rover = blk; return
        r = s.rover; p = s.prv[r]
        s.free[blk] = z; s.prv[blk] = p; s.nxt[p] = blk; s.nxt[blk] = r; s.prv[r] = blk; s.rover = blk
        prev = next((f for f, fz in s.free.items() if f + fz == blk), None)
        if prev is not None:
            s.free[prev] += s.free.pop(blk); s.rover = s.nxt[blk]; s.unlink(blk); s.rover = prev; blk = prev
        nb = blk + s.free[blk]
        if nb in s.free:
            s.free[blk] += s.free.pop(nb)
            if s.rover == nb: s.rover = s.nxt[nb]
            s.unlink(nb)
            if s.rover is None: s.rover = blk

# A malloc row is stamped at entry, so it precedes the NewPtr row of the chunk it creates; swap them.
for i in range(len(recs) - 1):
    r, q = recs[i], recs[i + 1]
    if r['hook'] in ('malloc', 'new') and q['hook'] == 'NewPtr' and \
            int(q['result'], 16) <= int(r['result'], 16) < int(q['result'], 16) + q['size']:
        recs[i], recs[i + 1] = q, r
ALLOC, FREE = ('malloc', 'free') if any(r['hook'] == 'malloc' for r in recs) else ('new', 'delete')
chunks = []
live = {}                     # user addr -> (chunk, blocksize)
stat = collections.Counter(); bad = []
for r in recs:
    h = r['hook']
    if h == 'NewPtr' and r['lr'] == 'code+0x9ddd0':
        chunks.append(Chunk(int(r['result'], 16), r['size']))
    elif h == 'DisposePtr':
        a = int(r['addr'], 16)
        chunks = [c for c in chunks if c.base != a]
    elif h == ALLOC and r['size'] >= 0x4d:
        a = int(r['result'], 16); blk = a - 8; z = bs(r['size'])
        c = next((c for c in chunks if c.contains(a)), None)
        if c is None: stat['untracked chunk'] += 1; continue
        p = c.predict(z)
        if p == blk: stat['predicted'] += 1
        else:
            stat['mispredicted'] += 1
            bad.append((r['tick'], r.get('callers', [r.get('lr')])[0], r['size'], hex(a), hex(p + 8) if p else None))
        if not c.take(blk, z): stat['conflict (model thinks occupied)'] += 1
        live[a] = (c, z)
    elif h == FREE:
        a = int(r['addr'], 16)
        if a in live:
            c, z = live.pop(a)
            if c in chunks: c.release(a - 8, z)
print(dict(stat))
for b in bad[: (200 if verbose else 25)]: print(b)
