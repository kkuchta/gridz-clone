# Where each method id lands in a DoMethod's compare tree, read from the machine code.
# Usage: python3 -I re/scripts/domethod-dispatch.py re/bin/Gridz.pef re/decomp/raw/all.c re/decomp/control_scripts.txt [script ...]
# Each DoMethod tests the method id (r4) with cmpwi/cmplwi/cmpw and branches; CodeWarrior builds a
# binary tree. For every method id a script uses, this follows that tree from the function's entry
# with the id in r4 and reports the landing block's first calls: a named function, "base" for a
# call to another DoMethod (the class's default), or "nothing" for the epilogue. Each script is
# matched to the DoMethod classes whose tree tests most of its ids. Needs `pip install capstone`.
import re, sys, struct, bisect, capstone

pef, src, scr = sys.argv[1:4]
want = set(sys.argv[4:])
d = open(pef, 'rb').read()
md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_32 | capstone.CS_MODE_BIG_ENDIAN)
md.detail = False

fns = []
for line in open(src):
    m = re.match(r'^// ==== \.(\S+) @ ([0-9a-f]+) ====', line)
    if m:
        fns.append((int(m.group(2), 16), m.group(1)))
fns.sort()
starts = [a for a, _ in fns]
def fname(a):
    i = bisect.bisect_right(starts, a) - 1
    return fns[i][1] if i >= 0 and fns[i][0] == a else hex(a)

_cache = {}
def ins(a):
    if a in _cache: return _cache[a]
    _cache[a] = _ins(a)
    return _cache[a]
def _ins(a):
    off = 0x1c40 + (a - 0x10000000)
    x = list(md.disasm(d[off:off + 4], a))
    return (x[0].mnemonic, x[0].op_str) if x else ('.word', '')

def num(s): return int(s, 0)
def s32(v): v &= 0xffffffff; return v - (1 << 32) if v & 0x80000000 else v

def land(entry, mid):
    """Follow the compare tree for method id `mid`; return (landing address, path length)."""
    regs = {'r4': mid}          # registers whose value is known
    cr = {}                      # cr field -> (lt, gt, eq)
    a, steps, decided = entry, 0, entry
    while steps < 400:
        steps += 1
        m, o = ins(a)
        ops = [x.strip() for x in o.split(',')] if o else []
        if m in ('mr',):
            if ops[1] in regs: regs[ops[0]] = regs[ops[1]]
            else: regs.pop(ops[0], None)
        elif m == 'li': regs[ops[0]] = num(ops[1])
        elif m == 'lis': regs[ops[0]] = num(ops[1]) << 16
        elif m in ('addi', 'subi') and ops[1] in regs:
            regs[ops[0]] = regs[ops[1]] + (num(ops[2]) if m == 'addi' else -num(ops[2]))
        elif m == 'ori' and ops[1] in regs: regs[ops[0]] = regs[ops[1]] | num(ops[2])
        elif m in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw'):
            f = 'cr0'
            if ops[0].startswith('cr'): f, ops = ops[0], ops[1:]
            # A compare on anything but the id belongs to the handler body: the tree ended.
            if ops[0] not in regs: return decided, None
            x = regs[ops[0]]
            y = num(ops[1]) if m.endswith('i') else regs.get(ops[1])
            if y is None: return decided, None
            if m.startswith('cmpl'): x, y = x & 0xffffffff, y & 0xffffffff
            else: x, y = s32(x), s32(y)
            cr[f] = (x < y, x > y, x == y)
        elif m.startswith('b') and m not in ('bl', 'blr', 'bctr', 'bctrl') and not m.startswith('bdn') and not m.startswith('bdz'):
            mm = m.rstrip('+-')
            f = 'cr0'
            if ops and ops[0].startswith('cr'): f, ops = ops[0], ops[1:]
            tgt = num(ops[-1]) if ops else None
            if mm == 'b':
                a = decided = tgt; continue
            if f not in cr: return decided, 'unknown'
            lt, gt, eq = cr[f]
            take = {'beq': eq, 'bne': not eq, 'blt': lt, 'bge': not lt, 'bgt': gt, 'ble': not gt}.get(mm)
            if take is None: return a, 'unknown'
            decided = tgt if take else a + 4
            a = decided; continue
        elif m == 'bctr':
            return a, 'jump table'
        elif m in ('bl', 'blr'):
            return decided, None
        else:
            dst = ops[0] if ops else None
            if dst in regs and m not in ('stw', 'stwu', 'stmw', 'sth', 'stb', 'stfd', 'stfs'):
                regs.pop(dst, None)
        a += 4
    return decided, 'too long'

def calls(a, n=4):
    out = []
    for _ in range(60):
        m, o = ins(a)
        if m == 'bl':
            t = num(o)
            nm = fname(t)
            if t == 0x100a3200:   # the pointer glue of a virtual call: name its vtable slot
                slot = next((ins(a - 4*k)[1].split(',')[1].strip().split('(')[0] for k in range(1, 8)
                             if ins(a - 4*k)[0] == 'lwz' and ins(a - 4*k)[1].startswith('r12, ') and ins(a - 4*k)[1].endswith('(r12)')), '?')
                nm = 'vcall slot ' + slot
            out.append(nm)
            if len(out) >= n: break
        if m == 'blr' or (m == 'b' and out):
            break
        if m == 'b':
            a = num(o); continue
        if m == 'lwz' and o.startswith('r0') and '(r1)' in o and not out:
            return ['nothing']
        a += 4
    return out or ['nothing']

dms = [(a, n) for a, n in fns if n.startswith('DoMethod__')]
cls = {a: re.sub(r'^DoMethod__\d+|FUlUl$', '', n) for a, n in dms}

def describe(entry, mid):
    at, err = land(entry, mid)
    if err: return at, err
    c = calls(at)
    c = ['base ' + cls[next(x for x, nm in fns if nm == c[0])] if c[0].startswith('DoMethod__') else c[0]] + c[1:] if c else c
    return at, ', '.join(re.sub(r'__\d*(\w+?)F\w*$', r' (\1)', x) if '__' in x else x for x in c)

name, methods = None, {}
for line in open(scr):
    m = re.match(r'^== (.+)$', line)
    if m: name = m.group(1).strip(); methods[name] = set(); continue
    for x in re.findall(r'method\s+(\d+)', line):
        if int(x): methods[name].add(int(x))

robot = re.compile(r'^(Builder|Striker|Hacker|Enslaver|Breaker|Hammer) ?\d* Control$')
# Each class's default: the landing most ids reach (a sweep plus every id the scripts use).
from collections import Counter
sweep = set(range(0, 0x1000, 3)) | set().union(*methods.values())
default = {e: Counter(land(e, i)[0] for i in sweep).most_common(1)[0][0] for e, _ in dms}
for s, ids in methods.items():
    if want and s not in want: continue
    if not want and (robot.search(s) or not ids): continue
    # The classes whose tree sends the most of this script's ids somewhere other than its default.
    score = []
    for e, _ in dms:
        score.append((sum(land(e, i)[0] != default[e] for i in ids), e))
    best = max(score)[0]
    picks = [e for sc, e in score if sc == best and best > 0]
    print(f'== {s}: ' + (', '.join(cls[e] for e in picks) if picks else 'no DoMethod tests these ids'))
    for i in sorted(ids):
        row = '; '.join(f'{cls[e]}: ' + ('default' if land(e, i)[0] == default[e] else describe(e, i)[1]) for e in picks) or '-'
        print(f'  {i:5d} (0x{i:x})  {row}')
