# strref.py all.dis functions.tsv addr... : instructions computing a data address (r2-relative bases, one level)
import re, sys, bisect
R2 = 0x100b23d0
funcs = sorted((int(l.split('\t')[0], 16), l.split('\t')[1]) for l in open(sys.argv[2]) if re.match(r'[0-9a-f]{8}\t', l))
fa = [f[0] for f in funcs]
targets = [int(a, 16) for a in sys.argv[3:]]
regs = {}; cur = None
for line in open(sys.argv[1]):
    m = re.match(r'([0-9a-f]+)\s+(\S+)\s*(.*)', line)
    if not m: continue
    a = int(m.group(1), 16); op = m.group(2); args = [x.strip() for x in m.group(3).split(',')]
    i = bisect.bisect_right(fa, a) - 1
    if i != cur: regs = {}; cur = i
    if op == 'addi' and len(args) == 3:
        try: imm = int(args[2], 16) if 'x' in args[2] else int(args[2])
        except: continue
        if args[1] == 'r2': regs[args[0]] = R2 + imm; v = R2 + imm
        elif args[1] in regs: v = regs[args[1]] + imm
        else: regs.pop(args[0], None); continue
        for t in targets:
            if v == t: print(hex(a), funcs[i][1], hex(t))
