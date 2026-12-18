# Cuts the Set Custom Controls dialog (DLOG/DITL 4000) out of menus-2's tick 13500, where it shows
# the default keys, and its key-name glyphs out of the same fields:
#   game/assets/controls-dialog.png   the dialog with its frame, every key field emptied
#   game/src/controls-dialog.json     where it sits, and the glyphs as coverage over the field's white
#
# Usage (needs Pillow and numpy): python3 game/tools/extract-controls-dialog.py
import json, os
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(__file__), '..', '..')
img = np.array(Image.open(os.path.join(ROOT, 'harness/captures/menus-2/frames/013500.png')).convert('RGB')).astype(int)
# The dBoxProc frame: black at (141, 71), the 350 x 350 content at (144, 74), shadow to (496, 426).
AT, CONTENT, SIZE = (141, 71), (144, 74), 356
WHITE = 248
# The shown key fields (DITL 4000 editText items, local top, left, bottom, right) with the default
# keys' names in the dialog's key-name list (STR# 13002: 1-8, UP, LFT, DWN, RGT).
FIELDS = {6: '1', 7: '2', 8: '3', 9: '4', 10: '5', 11: '6', 12: '7', 13: '8', 20: 'LFT', 21: 'UP', 22: 'DWN', 26: 'RGT'}
# Touching letters: the run's index and the first letter's width (F's and G's bars meet T's; D's curve meets W).
SPLIT = {'LFT': {1: 5}, 'DWN': {0: 7}, 'RGT': {1: 7}}
ditl = json.load(open(os.path.join(ROOT, 'original/resources/Gridz f/GridzTM/DITL/4000.json')))['decoded']
out = img[AT[1]:AT[1] + SIZE, AT[0]:AT[0] + SIZE].copy()
glyphs = {}
for item, name in FIELDS.items():
    t, l, b, r = ditl[item - 1]['rect']
    x0, y0 = CONTENT[0] + l, CONTENT[1] + t
    # TextEdit draws from 2 pixels in, on the baseline 12 below the top (Charcoal 12's ascent).
    pen0, base = x0 + 2, y0 + 12
    area = img[y0 - 2:b - t + y0 + 2, x0 - 2:r - l + x0 + 2]
    cov = np.clip((WHITE - area.mean(2)) / WHITE, 0, 1)
    cols = cov.max(0) > 0.05
    segs, i = [], 0
    while i < len(cols):
        if cols[i]:
            j = i
            while j < len(cols) and cols[j]: j += 1
            segs.append((i, j)); i = j
        else: i += 1
    # Charcoal kerns some pairs into one ink run: split those where the letters meet.
    for k, w in SPLIT.get(name, {}).items():
        s0, e0 = segs[k]; segs[k:k + 1] = [(s0, s0 + w), (s0 + w, e0)]
    assert len(segs) == len(name), (item, name, segs)
    for k, (s, e) in enumerate(segs):
        ink = x0 - 2 + s
        rows = np.where(cov[:, s:e].max(1) > 0.05)[0]
        top = y0 - 2 + rows[0]
        nxt = x0 - 2 + segs[k + 1][0] if k + 1 < len(segs) else ink + (e - s) + 1
        pen = pen0 if k == 0 else glyphs.get(name[k - 1], {}).get('_pen', pen0)
        if name[k] not in glyphs:
            glyphs[name[k]] = {'lb': int(ink - pen), 'adv': int(nxt - ink + (ink - pen)), 'top': int(top - base),
                               'rows': [''.join(f'{int(round(v * 255)):02x}' for v in row) for row in cov[rows[0]:rows[-1] + 1, s:e]]}
        glyphs[name[k]]['_pen'] = nxt
    # Empty the field: its white inside the frame TextEdit drew 3 pixels out.
    out[y0 - 2 - AT[1]:b - t + y0 + 2 - AT[1], x0 - 2 - AT[0]:r - l + x0 + 2 - AT[0]] = WHITE
for g in glyphs.values(): g.pop('_pen')
Image.fromarray(out.astype(np.uint8)).save(os.path.join(ROOT, 'game/assets/controls-dialog.png'))
fields = {str(i): ditl[i - 1]['rect'] for i in FIELDS}
ok, cancel = ditl[0]['rect'], ditl[1]['rect']
json.dump({'at': AT, 'content': CONTENT, 'fields': fields, 'ok': ok, 'cancel': cancel, 'glyphs': glyphs},
          open(os.path.join(ROOT, 'game/src/controls-dialog.json'), 'w'), separators=(',', ':'))
print(sorted(glyphs), {k: (g['lb'], g['adv'], g['top']) for k, g in glyphs.items()})
