# Run from the repository root: .venv python game/tools/fit-charcoal.py; it writes /tmp/cl/charcoal12.json, which goes to game/src/charcoal12.json.
# Fits Charcoal 12 (the Mac OS 9 dialog font) from menus-1's typed name shots. Ink segments are
# assigned to characters by hand; merged ones split at their faintest column (or beside a
# glyph seen alone). Unknowns: the pen start, each char's advance and left bearing; solved by
# least squares on every character's ink-left edge. Writes game/src/charcoal12.json:
# { ch: { lb, adv, top, rows: [coverage 0-255 strings as hex] } }.
import json, numpy as np
from PIL import Image
TOP, BOT, X0, X1 = 232, 252, 163, 472
SHOTS = [
  ('038895-name-typed', 'The quick brown fox Jumps over 0123456789',
   ['T','h','e','q','u','i','c','k','b','r','o','wn','fo','x','J','u','m','p','s','ove','r','0','1','2','34','5','6','78','9']),
  ('039498-name2-typed', '3456789 a lazy dog', ['34','5','6','78','9','a','l','a','zy','d','o','g']),
]
alone = {}
items = []  # (shot, char index in text, char, ink left, ink right exclusive)
for si, (f, text, assign) in enumerate(SHOTS):
    g = np.asarray(Image.open(f'harness/captures/menus-1/shots/{f}.png').convert('L')).astype(int)[TOP:BOT, X0:X1]
    cov = 255 - g; cov[cov < 16] = 0
    cols = cov.any(0)
    segs, i = [], 0
    while i < len(cols):
        if cols[i]:
            j = i
            while j < len(cols) and cols[j]: j += 1
            segs.append((i, j)); i = j
        else: i += 1
    assert len(segs) == len(assign), (f, len(segs), len(assign))
    pos = [k for k, ch in enumerate(text) if ch != ' ']
    p = 0
    for (a, b), s in zip(segs, assign):
        for ch in s: items.append([si, pos[p], ch, a, b, cov]); p += 1
    # remember single glyph widths
    for (a, b), s in zip(segs, assign):
        if len(s) == 1: alone.setdefault(s, b - a)
# split merged segments
for si in range(len(SHOTS)):
    run = [it for it in items if it[0] == si]
    k = 0
    while k < len(run):
        a, b = run[k][3], run[k][4]
        grp = [it for it in run if it[3] == a and it[4] == b]
        if len(grp) > 1:
            cov = grp[0][5]
            cuts = [a]
            for n in range(len(grp) - 1):
                left = grp[n][2]
                lo = cuts[-1]
                if left in alone: cut = lo + alone[left]
                else:
                    sums = cov[:, lo + 2:b - 2].sum(0)
                    cut = lo + 2 + int(np.argmin(sums))
                    # the faintest column belongs to the left glyph's edge; cut after it
                    cut += 1
                cuts.append(cut)
            # a last glyph also seen alone fixes the cut before it
            if grp[-1][2] in alone and len(grp) > 1: cuts[-1] = b - alone[grp[-1][2]]
            cuts.append(b)
            for n, it in enumerate(grp): it[3], it[4] = cuts[n], cuts[n + 1]
        k += len(grp)
chars = sorted({it[2] for it in items})
idx = {c: i for i, c in enumerate(chars)}
nC = len(chars)
# unknowns: pen0 per shot, adv[c], lb[c], adv[space]
A, y = [], []
for si, (f, text, _) in enumerate(SHOTS):
    for it in items:
        if it[0] != si: continue
        row = np.zeros(2 + 2 * nC + 1)
        row[si] = 1
        for ch in text[:it[1]]:
            if ch == ' ': row[2 + 2 * nC] += 1
            else: row[2 + idx[ch]] += 1
        A.append(row); y.append(it[3] + X0)
A, y = np.array(A), np.array(y, float)
# gauge: lb of 'T' and '3' fixed to 0 (only differences are seen)
sol, *_ = np.linalg.lstsq(A, y, rcond=None)
res = np.floor(A @ sol + 0.5) - y
for r_, it in zip(res, [it for si in range(2) for it in items if it[0] == si]):
    if abs(r_) > 0.5: print('off', it[0], it[1], it[2], r_)
print('pen0', sol[:2], 'space', sol[-1], 'max residual (rounded)', np.abs(res).max())
out = {' ': {'lb': 0, 'adv': round(float(sol[-1]), 3), 'top': 0, 'rows': []}}
for c in chars:
    # The copy with the fewest inked rows: the insertion point, a full-height line, sits against
    # the first shot's last "9".
    it = min((it for it in items if it[2] == c), key=lambda it: int(it[5][:, it[3]:it[4]].any(1).sum()))
    cov = it[5][:, it[3]:it[4]]
    rr = np.nonzero(cov.any(1))[0]
    out[c] = {'lb': 0, 'adv': round(float(sol[2 + idx[c]]), 3), 'top': int(rr[0]) + TOP,
              'rows': [''.join(f'{v:02x}' for v in cov[r]) for r in range(rr[0], rr[-1] + 1)]}
    
# The second shot's ink starts 1 right of the first's: its first character, "3", has a left
# bearing of 1. Mid-line, the first shot folds it into the "2" before and the "3"'s own advance.
d = int(round(sol[1] - sol[0]))
out['3']['lb'] = d; out['2']['adv'] = round(out['2']['adv'] - d, 3); out['3']['adv'] = round(out['3']['adv'] + d, 3)
json.dump({'pen': 166, 'glyphs': out}, open('/tmp/cl/charcoal12.json', 'w'))
