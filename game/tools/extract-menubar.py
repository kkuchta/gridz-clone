# Cuts the Mac OS 8/9 menu bar, Gridz's File menu and the menu bar clock's glyphs out of capture
# screenshots, since no system font or menu bar art ships with the game:
#   game/assets/menubar.png      the 640 x 20 bar (robot-options-1 17000) with its clock box empty
#   game/assets/file-title.png   the File title while its menu is down (menus-1 45398)
#   game/assets/file-menu*.png   the File menu: items enabled, and with Pause or Quit highlighted
#   game/src/clock.json          the clock's glyphs, as grey levels over the bar's grey (216)
# menus-1 45398 shows the File menu with its items dimmed (a dialog was up), so the enabled and
# highlighted items are that ink recoloured: grey 112 is full ink, the bar's 216 none.
#
# Usage (needs Pillow and numpy): python3 game/tools/extract-menubar.py
import json, os
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(__file__), '..', '..')
CAP = lambda path: np.array(Image.open(os.path.join(ROOT, 'harness', 'captures', path)).convert('RGB')).astype(float)
OUT = lambda name: os.path.join(ROOT, 'game', name)
save = lambda a, name: Image.fromarray(np.clip(np.rint(a), 0, 255).astype(np.uint8), 'RGBA' if a.shape[2] == 4 else 'RGB').save(OUT(name))

GREY, DIM, BLUE, WHITE = 216, 112, np.array([48, 48, 152]), 248
# The clock box (x 476-547) is what the clock repaints each minute, over whatever the game drew.
CLOCK = (476, 548)

bar = CAP('robot-options-1/frames/017000.png')[:20]
bar[1:18, CLOCK[0]:CLOCK[1]] = GREY
save(bar, 'assets/menubar.png')

shot = CAP('menus-1/shots/045398-filemenu.png')
# The mouse's hand covers x 46-60 of rows 5-23. Under it, the title is the plain bar's ink in the
# highlight's colours (the bar's grey each maps to, learnt from the title's other pixels), and the
# menu is its blank face and edges.
HAND = (slice(5, 19), slice(46, 61))
title = shot[0:19, 37:72].copy()
plain = bar[0:19, 37:72, 0]
outside = np.ones(plain.shape, bool)
outside[HAND[0], HAND[1].start - 37:HAND[1].stop - 37] = False
learnt = {}
for v, rgb in zip(plain[outside], title[outside]): learnt.setdefault(v, rgb)
keys = np.array(sorted(learnt))
for y in range(HAND[0].start, HAND[0].stop):
  for x in range(HAND[1].start - 37, HAND[1].stop - 37):
    v = plain[y, x]
    title[y, x] = [np.interp(v, keys, [learnt[k][c] for k in keys]) for c in range(3)]
save(title, 'assets/file-title.png')
shot[19, 38:145] = 0
shot[20, 38:144] = WHITE
shot[21:23, 46:60] = GREY
shot[23, 46:59] = GREY

# The menu, x 37-145 and rows 19-59: a black frame, a 1-pixel shadow (32) right and below, and
# no pixels outside them.
menu = np.concatenate([shot[19:60, 37:146], np.full((41, 109, 1), 255.0)], axis=2)
menu[-1, 0:2, 3] = 0          # the shadow starts a pixel in
menu[0:2, -1, 3] = 0          # and a row down
ITEMS = {'pause': (21, 38), 'quit': (40, 57)}  # rows of each item's face, in screen rows
X0, X1 = 39 - 37, 143 - 37    # the face's columns, in the menu
def ink(rows):
  a = menu[rows[0] - 19:rows[1] - 19, X0:X1, :3]
  return np.clip((GREY - a[..., :1]) / (GREY - DIM), 0, 1)
enabled = menu.copy()
for rows in ITEMS.values():
  enabled[rows[0] - 19:rows[1] - 19, X0:X1, :3] = GREY * (1 - ink(rows))
save(enabled, 'assets/file-menu.png')
for name, rows in ITEMS.items():
  m = enabled.copy()
  m[rows[0] - 19:rows[1] - 19, X0:X1, :3] = BLUE + (WHITE - BLUE) * ink(rows)
  save(m, f'assets/file-menu-{name}.png')

# The clock: Charcoal 12 at rows 1-17, its digits in 7-pixel cells, ":" and " " 3 pixels, the
# string right-aligned so M's cell starts at x 531. Each capture names its time; a glyph is cut
# from its cell and must agree wherever it appears.
TIMES = {'robot-options-1/frames/017000.png': '12:31 PM', 'robot-options-1/frames/018930.png': '12:32 PM',
         'level18-1/frames/009630.png': '12:28 PM', 'digits-1/frames/002400.png': '12:27 PM',
         'hacker-1/frames/014400.png': '12:30 PM', 'level21-1/frames/010500.png': '12:29 PM',
         'play-1/frames/000420.png': '12:26 PM', 'menus-1/shots/023212-help-p17.png': '12:33 PM',
         'menus-1/shots/026832-help-p21.png': '12:34 PM', 'menus-1/shots/029898-hub-done.png': '12:35 PM',
         'menus-1/shots/034609-custom-open.png': '12:36 PM', 'menus-1/shots/038185-newgame-open.png': '12:37 PM',
         'menus-1/shots/045263-setup-ok.png': '12:39 PM'}
ADV = {':': 3, ' ': 3, 'P': 7, 'M': 11}
adv = lambda c: ADV.get(c, 7)
glyphs = {}
for path, text in TIMES.items():
  a = CAP(path)[1:18, :, 0]
  inked = np.nonzero((a[:, 470:548] < 200).any(0))[0]
  shift = inked[-1] + 470 - 541          # some captures sit a pixel off
  x = 542 + shift - sum(adv(c) for c in text)
  for c in text:
    if c != ' ':
      g = a[:, x:x + adv(c)].astype(int)
      if c in glyphs and not np.array_equal(glyphs[c], g):
        print(f'{c} in {path} differs in {int((glyphs[c] != g).sum())} pixels; keeping the first')
      glyphs.setdefault(c, g)
    x += adv(c)
# No capture shows the clock before noon, so A is drawn here in the style of P and M: two-pixel
# stems, cap height 9 (rows 4-12 of the glyph).
A = ['...##...', '...##...', '..#..#..', '..#..#..', '.##..##.', '.######.', '##....##', '##....##', '##....##']
ga = np.full((17, 8), GREY)
for r, row in enumerate(A):
  for k, ch in enumerate(row):
    if ch == '#': ga[4 + r, k] = 0
glyphs['A'] = ga
ADV['A'] = 9
json.dump({'top': 1, 'right': 542, 'advance': {c: adv(c) for c in '0123456789: APM'},
           'glyphs': {c: [list(map(int, row)) for row in g] for c, g in sorted(glyphs.items())}},
          open(OUT('src/clock.json'), 'w'), separators=(',', ':'))
print('glyphs', ''.join(sorted(glyphs)))
