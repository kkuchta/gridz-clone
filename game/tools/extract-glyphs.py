# Measures the original's bitmap text from capture screenshots and writes game/src/glyphs.json.
# No Apple font file is read: every glyph is the ink a capture shows for a line whose string and
# pen are known, so only characters some capture shows are available.
#
# QuickDraw draws each line in one exact colour (the captures' 16-bit f8f800 and f80000), glyph
# by glyph: a glyph's ink starts lb pixels after the pen and the pen then moves by its advance.
# Glyphs here never touch, so the ink splits into one run of columns per character. Every pair
# of neighbouring characters gives ink(next) - ink(this) = advances between + lb(next) - lb(this),
# and a left-aligned line also pins ink(first) - pen. Exact elimination solves for every
# character's lb and advance, with any bearing the lines leave free at 0; the script then checks
# that every equation holds and that most occurrences of a character agree on its bitmap.
#
# Usage (needs Pillow): python3 game/tools/extract-glyphs.py
import json, os, sys
from fractions import Fraction
from collections import defaultdict
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(__file__), '..', '..')
CAP = lambda name, tick: os.path.join(ROOT, 'harness', 'captures', name, 'frames', f'{tick:06d}.png')
YELLOW, RED, GREEN = (248, 248, 0), (248, 0, 0), (0, 248, 0)

# Font, capture, colour, string, pen x (or ('centre', x) for mode 0x11), baseline row: QuickDraw's, the row under
# the ink of letters without descenders, on the screen with its menu bar. The summary's are
# ShowGameSummery's y (view) + 134 (view top) + 20 (menu bar) + 3 (TextBackground::SetText puts the
# baseline at an 18-row offscreen's row 12, the offscreen centred on the point). The red messages
# are centred: their pen is 320 − ⌊width/2⌋ + ⌊width/2⌋ − ⌊StringWidth/2⌋ with the widths text.jsonl
# logs (offscreen 536 and StringWidth 475 for the win, 256 and 230 for the loss).
LINES = [
    ('geneva12b', CAP('hacker-1', 13200), RED, 'This grid has been cleared. All enemy domains have been destroyed.', 320 - (475 >> 1), 0x4b + 157),
    ('geneva12b', CAP('enslaver-2', 15330), RED, 'Your domain has been destroyed.', 320 - (230 >> 1), 0x4b + 157),
    ('geneva12b', CAP('hacker-1', 13200), YELLOW, 'Tokens Collected:', 220, 0x73 + 157),
    ('geneva12b', CAP('hacker-1', 13200), YELLOW, 'Total Tokens:', 220, 0x9b + 157),
    ('geneva12b', CAP('hacker-1', 13200), YELLOW, 'Percent of Gridz Owned:', 220, 0xc3 + 157),
    ('monaco12b', CAP('hacker-1', 13200), YELLOW, '0  (3 left on board)', 420, 0x73 + 157),
    ('monaco12b', CAP('hacker-1', 13200), YELLOW, '0', 420, 0x9b + 157),
    ('monaco12b', CAP('hacker-1', 13200), YELLOW, '1', 420, 0xc3 + 157),
    # Default lines are Geneva 9 bold (TextBackground's constructor). ShowLevelSummery's label
    # sits top left at view (0x26, 0x2c): its 14-row offscreen puts the baseline 10 rows down.
    ('geneva9b', CAP('play-1', 10470), YELLOW, 'Level 1', 0x26, 134 + 0x2c + 10 + 20),
    ('geneva9b', CAP('hacker-1', 14700), YELLOW, 'Level 2', 0x26, 134 + 0x2c + 10 + 20),
    ('geneva9b', CAP('level18-1', 12060), YELLOW, 'Level 18', 0x26, 134 + 0x2c + 10 + 20),
    ('geneva9b', CAP('level21-1', 10830), YELLOW, 'Level 21', 0x26, 134 + 0x2c + 10 + 20),
    # The title's copyright (NextTitleStep: MakeTextLine(0xd2, 0x1ad, ..., 0x10) in green), the
    # only line that shows a ©. Its 14-row offscreen is centred on 0x1ad: baseline 3 rows below.
    ('geneva9b', CAP('play-1', 1740), GREEN, '© 1997, 1998 Green Dragon Creations, Inc.', 0xd2, 0x1ad + 3 + 20),
    # The help line's first text and the token count on a level's first pass (play-1 9649).
    ('geneva9b', os.path.join(ROOT, 'harness/captures/play-1/frames-level-start/009649.png'), YELLOW, 'None', 50, 170),
    ('geneva9b', os.path.join(ROOT, 'harness/captures/play-1/frames-level-start/009649.png'), YELLOW, '0', ('centre', 36), 177),
    # digits-1 pokes the numbers so that every digit shows. Its "12345 + 67890" loses the 1 off the
    # window's left edge.
    ('geneva9b', CAP('digits-1', 9690), YELLOW, 'Level 1234567890', 0x26, 134 + 0x2c + 10 + 20),
    ('geneva9b', CAP('digits-1', 9690), YELLOW, '1234567890', ('centre', 36), 177),
    ('geneva9b', CAP('digits-1', 12150), YELLOW, '2345 + 67890', ('centre', 36), 177),
    ('monaco12b', CAP('digits-1', 13200), YELLOW, '1234567890  (1029384756', 420, 0x73 + 157),
    ('monaco12b', CAP('digits-1', 13200), YELLOW, '1234567890', 420, 0x9b + 157),
    ('monaco12b', CAP('digits-1', 13200), YELLOW, '98765', 420, 0xc3 + 157),
    # The setup screen's name (Geneva 18 bold, centred on (0x17d, 0x107)), typed in the name dialog.
    # Bold 18 glyphs often touch, so 39129's "The quick brown fox..." can't be split, and the "y"
    # of "lazy" draws in two runs, so 39732 stops before it.
    ('geneva18b', os.path.join(ROOT, 'harness/captures/menus-1/shots/038185-newgame-open.png'), YELLOW, 'Harness', ('centre', 0x17d, 280, 521), 288),
    ('geneva18b', os.path.join(ROOT, 'harness/captures/menus-1/shots/039732-name2-ok.png'), YELLOW, '3456789 a laz', ('centre', 0x17d, 280, 521), 288),
]
# menus-1's Help screenshots (with the menu bar, so window row + 20): the hub's labels, the
# compass's "next" and "previous", and every left-aligned tutorial line (TUTORIAL_TEXT in
# game/src/menus.js, read through node). A line's offscreen is 14 rows with the baseline 10 down,
# and GetTextFromResource puts an STR#'s lines 14 rows apart. Step help-pK shows page K + 1.
MENUS = os.path.join(ROOT, 'harness', 'captures', 'menus-1', 'shots')
HELP_SHOTS = {1: '008482-help-howto.png', 3: '009637-help-page2.png',
              **{k + 1: f'{t:06d}-help-p{k}.png' for k, t in zip(range(3, 20), range(10542, 26000, 905))}}
STR = os.path.join(ROOT, 'original', 'resources', 'Gridz f', 'GridzTM', 'STR_')


def help_lines():
    import subprocess
    table = json.loads(subprocess.run(['node', '--input-type=module', '-e',
        "import { TUTORIAL_TEXT, HELP_HUB } from './game/src/menus.js'; console.log(JSON.stringify({ TUTORIAL_TEXT, HELP_HUB }))"],
        cwd=ROOT, capture_output=True, text=True, check=True).stdout)
    strs = {int(f.split(' ')[0]): json.load(open(os.path.join(STR, f)))['decoded']
            for f in os.listdir(STR) if f.endswith('.json') and f.split(' ')[0].isdigit()}
    out = [('geneva9b', os.path.join(MENUS, '008133-help.png'), YELLOW, t, x, y + 10 + 20) for t, x, y in table['HELP_HUB']['labels']]
    for page, shot in HELP_SHOTS.items():
        path = os.path.join(MENUS, shot)
        out += [('geneva9b', path, YELLOW, 'next', 0x193, 400 + 30), ('geneva9b', path, YELLOW, 'previous', 0xbf, 399 + 30)]
        for x, y, sid, mode in table['TUTORIAL_TEXT'].get(str(page), []):
            # Mode 0 puts the offscreen's top on the point and 0x10 its middle (7 rows higher);
            # centred lines (0x11) are left out.
            if mode == 0x11: continue
            out += [('geneva9b', path, YELLOW, t, x, y + 14 * k + 30 - (7 if mode else 0)) for k, t in enumerate(strs[sid]) if t.strip()]
    return out


LINES += help_lines()
# StringWidth results the harness logged (text.jsonl). Geneva is font 3, and style 1 is bold. At 9
# points StringWidth is the sum of the drawn advances, so each width is one more equation, even
# for strings no screenshot shows. At 12 points it is not: MacWindow::DrawString turns
# anti-aliased text off around DrawString but StringWidth leaves it on, so StringWidth measures the
# smoothed outline font while the bitmap draws (475 for the win message, whose advances add up to
# 486). extract-geneva.py now takes Geneva 9, 12 and 18 bold, widths included, from the font.
TEXT_LOGS = [os.path.join(ROOT, 'harness', 'captures', c, 'text.jsonl') for c in ('hacker-1', 'enslaver-2', 'digits-1')]
WIDTH_FONTS = {(3, 9, 1): 'geneva9b', (3, 12, 1): 'geneva12b'}
SMOOTHED = {'geneva12b'}
FROM_FONT = {'geneva9b', 'geneva12b', 'geneva18b'}
ABOVE, BELOW = 12, 4  # rows kept above and below the baseline
ABOVE_18 = 14         # Geneva 18's capitals reach 13 rows up
# A constraint the lines alone cannot give: Monaco is monospaced, so its space, seen only between
# glyphs, has the digits' advance.
MONOSPACED = {'monaco12b'}


def runs(mask):
    cols = mask.any(0)
    out, start = [], None
    for x, on in enumerate(list(cols) + [False]):
        if on and start is None: start = x
        if not on and start is not None: out.append((start, x)); start = None
    return out


def main():
    occurrences = defaultdict(list)  # (font, char) -> bitmaps
    equations = defaultdict(list)    # font -> (coefficients {(kind, char): k}, value)
    skipped = []
    lines = []  # (font, is Help, text, [(char, bitmap)], equations)
    for font, path, colour, text, pen, base in LINES:
        a = np.asarray(Image.open(path).convert('RGB')).astype(int)
        ab = ABOVE_18 if font == 'geneva18b' else ABOVE
        band = a[base - ab:base + BELOW + 1]
        mask = (band == colour).all(-1)
        help_line = path.startswith(MENUS)
        # Help's lines sit 14 rows apart, so only the line's own offscreen counts: 10 rows above
        # the baseline to 3 below.
        if help_line: mask[:ABOVE - 10] = False; mask[ABOVE + 4:] = False
        chars = [c for c in text if c != ' ']
        found = runs(mask)
        if isinstance(pen, int): found = [r for r in found if r[0] >= pen - 2]
        # A centred line can give the columns its text spans, to leave out art in its band.
        elif len(pen) > 2: found = [r for r in found if pen[2] <= r[0] and r[1] <= pen[3]]
        if len(found) < len(chars):
            # Bold glyphs can touch ("ff" in Geneva 9), which joins their ink; such a Help line
            # is left out, since its letters show elsewhere.
            if help_line: skipped.append(text); continue
            sys.exit(f'{text!r}: {len(found)} ink runs for {len(chars)} characters')
        found = found[:len(chars)]
        eqs = []
        # Neighbouring inks, with the spaces between them.
        idx = [i for i, c in enumerate(text) if c != ' ']
        for k in range(len(idx) - 1):
            coef = defaultdict(int)
            for j in range(idx[k], idx[k + 1]): coef['adv', text[j]] += 1
            coef['lb', text[idx[k + 1]]] += 1
            coef['lb', text[idx[k]]] -= 1
            eqs.append((dict(coef), found[k + 1][0] - found[k][0]))
        if isinstance(pen, int): eqs.append(({('lb', text[idx[0]]): 1}, found[0][0] - pen))
        else: equations[font + ':centred'].append((text, found[0][0], pen[1]))
        lines.append((font, help_line, text, [(c, mask[:, x0:x1]) for c, (x0, x1) in zip(chars, found)], eqs))
    # Touching glyphs that still leave enough runs, a glyph in two pieces (a quote mark) or art in
    # the band shift a Help line's runs against its text. Such a line disagrees with the rest:
    # solve them all by least squares and drop the worst Help line until every equation holds.
    for font in {l[0] for l in lines}:
        mine = [l for l in lines if l[0] == font]
        while True:
            eqs = [(i, c, v) for i, l in enumerate(mine) for c, v in l[4]]
            keys = sorted({k for _, c, _ in eqs for k in c})
            A = np.array([[c.get(k, 0) for k in keys] for _, c, _ in eqs], float)
            b = np.array([v for _, _, v in eqs], float)
            res = np.abs(A @ np.linalg.lstsq(A, b, rcond=None)[0] - b)
            if res.max() < 1e-6: break
            worst = defaultdict(float)
            for (i, _, _), r in zip(eqs, res):
                if mine[i][1]: worst[i] += r
            if not worst: break
            i = max(worst, key=worst.get)
            skipped.append(mine[i][2]); lines.remove(mine[i]); del mine[i]
    for font, _, _, glyphs, eqs in lines:
        for c, m in glyphs: occurrences[font, c].append(m)
        equations[font] += eqs
    for log in TEXT_LOGS:
        for line in open(log):
            r = json.loads(line)
            font = WIDTH_FONTS.get((r.get('font'), r.get('size'), r.get('style')))
            if r.get('hook') != 'StringWidth' or not font or not r['text']: continue
            if font in SMOOTHED: continue
            coef = defaultdict(int)
            for c in r['text']: coef['adv', c] += 1
            equations[font].append((dict(coef), r['width']))

    fonts = {}
    for font in sorted({f for f, _ in occurrences}):
        eqs = equations[font]
        chars = sorted({c for f, c in occurrences if f == font})
        same = chars + [' '] if font in MONOSPACED else []
        eqs += [({('adv', c): 1, ('adv', same[0]): -1}, 0) for c in same[1:]]
        ink = {c: occurrences[font, c][0].shape[1] for c in chars}
        # Exact elimination over fractions, the space's advance first and bearings last. Whatever
        # the lines leave free is then a bearing, set to 0, or a glyph's advance, set to its ink
        # width + bearing + 1 as most Geneva 12 glyphs have it (such as "l", only ever seen before
        # a space in Geneva 9, where only the two advances' sum shows).
        keys = sorted({k for coef, _ in eqs for k in coef}, key=lambda k: (k[0] != 'adv', k[1] != ' ', k))
        rows = [[Fraction(coef.get(k, 0)) for k in keys] + [Fraction(v)] for coef, v in eqs]
        pivots, r = [], 0
        for c in range(len(keys)):
            p = next((i for i in range(r, len(rows)) if rows[i][c]), None)
            if p is None: continue
            rows[r], rows[p] = rows[p], rows[r]
            rows[r] = [x / rows[r][c] for x in rows[r]]
            for i in range(len(rows)):
                if i != r and rows[i][c]: rows[i] = [x - rows[i][c] * y for x, y in zip(rows[i], rows[r])]
            pivots.append(c); r += 1
        if any(row[-1] for row in rows[r:]): sys.exit(f'{font}: the lines contradict each other')
        free = {k: Fraction(ink.get(k[1], 0) + 1) if k[0] == 'adv' else Fraction(0)
                for i, k in enumerate(keys) if i not in pivots}
        for k in free:
            if k[0] == 'adv': free[k] += free.get(('lb', k[1]), 0)
        sol = dict(free)
        for i, c in enumerate(pivots):
            sol[keys[c]] = rows[i][-1] - sum(rows[i][keys.index(k)] * v for k, v in free.items())
        if any(v.denominator != 1 for v in sol.values() if isinstance(v, Fraction)): sys.exit(f'{font}: no whole-number solution with free bearings at 0')
        sol = {k: int(v) for k, v in sol.items()}
        bad = [(coef, v) for coef, v in eqs if sum(sol[k] * n for k, n in coef.items()) != v]
        if bad: sys.exit(f'{font}: {len(bad)} equations fail, first {bad[0]}')
        # A character only ever seen last on its line has no measured advance (None).
        glyphs = {}
        for (f, c), maps in sorted(occurrences.items()):
            if f != font: continue
            # The most common bitmap wins: a copy can be covered, such as by the Mac's mouse
            # pointer over "has" at hacker-1 13200.
            keyed = defaultdict(list)
            for m in maps: keyed[m.shape, m.tobytes()].append(m)
            ranked = sorted(keyed.values(), key=len, reverse=True)
            if len(ranked) > 1:
                if len(ranked[0]) == len(ranked[1]): sys.exit(f'{font} {c!r}: no majority among {len(maps)} copies')
                print(f'{font} {c!r}: {len(maps) - len(ranked[0])} of {len(maps)} copies differ and are ignored')
            first = ranked[0][0]
            rows = [y for y in range(first.shape[0]) if first[y].any()]
            glyphs[c] = {'lb': sol.get(('lb', c), 0), 'adv': sol.get(('adv', c)), 'top': rows[0] - (ABOVE_18 if font == 'geneva18b' else ABOVE),
                         'rows': [''.join('#' if v else '.' for v in first[y]) for y in range(rows[0], rows[-1] + 1)]}
        if ('adv', ' ') in sol: glyphs[' '] = {'lb': 0, 'adv': int(sol['adv', ' ']), 'top': 0, 'rows': []}
        # A centred line's pen should be its centre − ⌊StringWidth/2⌋ (SetText in mode 0x11). The
        # summary's messages land right of that, by more on the longer one, so StringWidth there
        # is less than the drawn advances add up to; this reports by how much.
        for text, ink, centre in equations[font + ':centred']:
            if any(glyphs[c]['adv'] is None for c in text): continue
            off = ink - glyphs[text[0]]['lb'] - (centre - (sum(glyphs[c]['adv'] for c in text) >> 1))
            if off: print(f'{font} {text[:24]!r}...: {off} right of where centre - StringWidth/2 puts it')
        fonts[font] = glyphs
    if skipped: print(f'{len(skipped)} Help lines left out (touching glyphs or art in the band), such as {skipped[0]!r}')
    # Geneva 9, 12 and 18 bold come from the font itself (extract-geneva.py); keep those.
    out_path = os.path.join(ROOT, 'game', 'src', 'glyphs.json')
    kept = json.load(open(out_path))
    for font, g in fonts.items():
        if font not in FROM_FONT: kept[font] = g
    with open(out_path, 'w') as f:
        json.dump(kept, f, indent=1)
    for font, g in fonts.items(): print(font, ''.join(sorted(g)), '(kept from the font)' if font in FROM_FONT else '')


main()
