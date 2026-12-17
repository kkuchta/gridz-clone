# For each level-2 bullet seed in harness/captures/hacker-1 (seed-snapshots.jsonl), print the
# level-1 allocation whose bytes it reuses: the last operator-new block that covered the seed's
# address (class from the allocating MakeObject), or else the NewPtr chunk it lies in, with the
# offset, allocation and free ticks, and the value at the last level-1 frame (a) and at
# PrivateClearGame (b). Run from the repository root: python3 -I re/scripts/trace-bullet-seed-origins.py
import json, bisect
D = 'harness/captures/hacker-1/'
fn = []
for l in open('re/decomp/raw/functions.tsv', errors='replace'):
    p = l.rstrip('\n').split('\t')
    try: fn.append((int(p[0], 16), p[1]))
    except ValueError: pass
fn.sort(); fa = [f[0] for f in fn]
def name(lr):
    a = 0x10000000 + int(lr.split('+')[1], 16)
    return fn[bisect.bisect_right(fa, a) - 1][1]
blocks, live = [], {}
for r in map(json.loads, open(D + 'allocs.jsonl')):
    h = r['hook']
    if h in ('new', 'NewPtr', 'NewHandle') and r.get('result') not in (None, '0x0'):
        a = int(r['result'], 16); live[a] = [a, r['size'], r['lr'], r['tick'], None, h]; blocks.append(live[a])
    elif h in ('delete', 'DisposePtr', 'DisposeHandle'):
        a = int(r['addr'], 16)
        if a in live: live.pop(a)[4] = r['tick']
snaps = {s['label'][0:2].rstrip('-'): s for s in map(json.loads, open(D + 'seed-snapshots.jsonl'))}
pool_tick = min(x[3] for x in blocks if name(x[2]).startswith('.TestBullets')) if any(name(x[2]).startswith('.TestBullets') for x in blocks) else 13939
for sd in snaps['b']['seeds']:
    s = int(sd['seedAddr'], 16)
    a = next(q for q in snaps['a']['seeds'] if q['index'] == sd['index'])['seed']
    old = [x for x in blocks if x[0] <= s < x[0] + x[1] and x[3] < pool_tick]
    news = [x for x in old if x[5] == 'new']
    x = (news or old or [None])[-1]
    src = 'none' if x is None else f"{x[5]} {name(x[2])} size {x[1]} off {hex(s - x[0])} alloc {x[3]} free {x[4]}"
    print(sd['index'], sd['seed'], 'a=' + a, src)
