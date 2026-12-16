"""Dump every controller state table (Stbl) and animation list (Alst) in the extracted quilt.

Layouts come from Controller::CheckState @ 0x1005e8c0 and Controller::CheckNextStep @ 0x1005dee0
(big-endian):

Stbl: +0 short ?, +2 short id, +4 long defaultMethod, +8 long defaultArg, +0xc short count,
      then count records of 0x10 bytes:
      +0 short stateId, +2 short nextStbl (0 keep, 999 saved), +4 short animList (0 keep, 999 saved),
      +6 short animIndex, +8 long method, +0xc long arg
Alst: +4 short id, +6 short count, then count steps of 0x16 bytes:
      +0 long durationTicks, +4 short repeat, +6 short frame, +8 short flags,
      +0xa short jumpList (0 = none), +0xc short indexAdvance (or index in jumpList),
      +0xe long method, +0x12 long arg

A method is dispatched through the controller's virtual DoMethod(method, arg).
Usage: python3 -I re/scripts/dump_control_scripts.py <quilt dir> > re/decomp/control_scripts.txt
"""
import os, struct, sys

quilt = sys.argv[1]


def stbl(d):
    _, sid, dm, da, n = struct.unpack('>hhiih', d[:14])
    out = [f'  Stbl {sid}: default method {dm} arg {da}']
    for i in range(n):
        st, nxt, al, ai, m, a = struct.unpack('>hhhhii', d[14 + 16 * i:30 + 16 * i])
        out.append(f'    state {st:5d} (0x{st:03x}): stbl {nxt:4d} anim {al:4d}/{ai:<3d} method {m:5d} (0x{m:03x}) arg {a}')
    return out


def alst(d):
    aid, n = struct.unpack('>hh', d[4:8])
    out = [f'  Alst {aid}: {n} steps']
    for i in range(n):
        dur, rep, fr, fl, jl, adv, m, a = struct.unpack('>ihhhhhii', d[8 + 22 * i:30 + 22 * i])
        jump = f'goto list {jl} idx {adv}' if jl else f'advance {adv:+d}'
        meth = f' method {m} (0x{m:03x}) arg {a}' if m else ''
        out.append(f'    {i:2d}: {dur:4d} ticks x{rep} frame {fr} flags 0x{fl & 0xffff:x} {jump}{meth}')
    return out


for name in sorted(os.listdir(quilt)):
    p = os.path.join(quilt, name)
    if not os.path.isdir(p) or not any(os.path.isdir(os.path.join(p, t)) for t in ('Stbl', 'Alst')):
        continue
    print(f'== {name}')
    for typ, fn in (('Stbl', stbl), ('Alst', alst)):
        tp = os.path.join(p, typ)
        if not os.path.isdir(tp):
            continue
        ids = sorted(int(f[:-4]) for f in os.listdir(tp) if f.endswith('.bin'))
        for rid in ids:
            with open(os.path.join(tp, f'{rid}.bin'), 'rb') as fh:
                print('\n'.join(fn(fh.read())))
    print()
