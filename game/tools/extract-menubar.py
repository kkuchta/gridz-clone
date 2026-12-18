# Cuts the Mac OS 8/9 menu bar, Gridz's menus and the menu bar clock's glyphs out of capture
# screenshots, since no system font or menu bar art ships with the game:
#   game/assets/menubar.png        the 640 x 20 bar (robot-options-1 17000) with its clock box empty
#   game/assets/menus/*.png        each title highlighted, and each menu plain and with its enabled
#                                  items highlighted, blue (running) and grey (paused); the ✓ mark
#   game/src/menubar.json          where each title, menu and item sits, and which items are enabled
#   game/src/clock.json            the clock's glyphs, as grey levels over the bar's grey (216)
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

# The menus come from menus-2 (every menu opened during a level-1 game, File also while paused).
# Gridz's pull-down menus are blue while the game runs in real time and the Mac OS grey while it
# is paused. Each frame below shows one menu open; the mouse covers a different place in each, so
# a pixel's most common value across them is the menu without the mouse.
F = lambda t: CAP(f'menus-2/frames/{t:06d}.png')
def mode(frames, ys, xs):
  stack = np.stack([f[ys, xs] for f in frames]).astype(int)
  key = (stack[..., 0] << 16) | (stack[..., 1] << 8) | stack[..., 2]
  out = np.zeros(stack.shape[1:], float)
  for y in range(key.shape[1]):
    for x in range(key.shape[2]):
      v, n = np.unique(key[:, y, x], return_counts=True); k = v[n.argmax()]
      out[y, x] = [(k >> 16) & 255, (k >> 8) & 255, k & 255]
  return out
# Learn a colour map from pairs of images (most common target per source colour), and apply it;
# colours never seen keep their own.
def learn(src, dst, mask=None):
  pairs = {}
  for a, b in zip(src.reshape(-1, 3)[mask.reshape(-1) if mask is not None else slice(None)],
                  dst.reshape(-1, 3)[mask.reshape(-1) if mask is not None else slice(None)]):
    pairs.setdefault(tuple(a), {}).setdefault(tuple(b), 0); pairs[tuple(a)][tuple(b)] += 1
  return {a: max(c, key=c.get) for a, c in pairs.items()}
def apply(m, img):
  out = img.copy()
  for y in range(img.shape[0]):
    for x in range(img.shape[1]):
      out[y, x] = m.get(tuple(img[y, x]), tuple(img[y, x]))
  return out

# Titles (x ranges on the bar) and menus: the box (left, right, bottom; every menu's top is row
# 19), each item's rows, which items are enabled, and the frames showing it unhighlighted (body)
# and with an item highlighted (hl, item index). Items between separators are 17 rows.
MENUS = {
  'apple': {'title': (9, 37)},
  'file': {'title': (37, 72), 'box': (37, 147, 60), 'items': [('pause', 21, 38, 1), ('quit', 40, 58, 1)],
           'body': [10530, 10544, 10560, 10564, 11059, 16701, 18052, 18060, 18072], 'hl': {11113: 0, 16752: 1}},
  'edit': {'title': (72, 109), 'box': (72, 197, 130),
           'items': [('undo', 21, 38, 0), ('cut', 40, 57, 0), ('copy', 57, 74, 0), ('paste', 74, 91, 0), ('clear', 91, 108, 0), ('serial', 110, 128, 1)],
           'body': [10650, 10664, 10680, 10684, 18178, 18180, 18198, 18418, 18420, 18469], 'hl': {11919: 5}},
  'controls': {'title': (109, 175), 'box': (109, 313, 76),
               'items': [('default', 21, 37, 1), ('custom', 37, 54, 1), ('isp', 56, 74, 0)],
               'body': [10770, 10788, 10800, 10808, 13080, 13084, 13104, 18294, 18300, 18314], 'hl': {12688: 0, 13241: 1},
               'clean': (13241, 36)},
  'help': {'title': (175, 215), 'box': (175, 339, 66), 'items': [('balloonHelp', 21, 38, 1), ('balloons', 40, 60, 1)],
           'body': [10916, 10920, 10935, 10936], 'hl': {14060: 0}},
}
TOP = 19
frames = {}
f = lambda t: frames.setdefault(t, F(t))
# Highlighted titles: the bar's own ink recoloured, learnt over every open menu's title (the
# mouse covers a minority of those pixels).
plainBar = bar[:19].copy()
blueTitle, greyTitle = {}, {}
for name, m in MENUS.items():
  if 'body' not in m: continue
  l, r = m['title']
  for t in m['body'][:4]:
    for a, b in learn(plainBar[:, l:r], f(t)[:19, l:r]).items(): blueTitle.setdefault(a, b)
for t in [11400, 11411, 11430, 11431, 11515, 11520, 11550]:
  for a, b in learn(plainBar[:, 37:72], f(t)[:19, 37:72]).items(): greyTitle.setdefault(a, b)

blue, grey = {}, {}
layout = {'barH': 20, 'top': TOP, 'menus': {}}
for name, m in MENUS.items():
  l, r = m['title']
  save(apply(blueTitle, plainBar[:, l:r]), f'assets/menus/{name}-title-blue.png')
  save(apply(greyTitle, plainBar[:, l:r]), f'assets/menus/{name}-title-grey.png')
  if 'box' not in m: continue
  bl, br, bb = m['box']
  body = mode([f(t) for t in m['body']], slice(TOP, bb), slice(bl, br))
  # Every body frame has the mouse on the title, so its tip shows in the menu's top rows. Those
  # rows are one colour across, and Controls' tip reaches "Use": take its rows above Set Custom
  # Controls from a frame with the mouse lower down (and Set Custom Controls highlighted).
  for y in range(4):
    v, n = np.unique(body[y, 3:-4].reshape(-1, 3), axis=0, return_counts=True)
    body[y, 3:-4] = v[n.argmax()]
  body[4:9, 3:20] = body[3, 10]  # the tip's last rows, left of every item's text
  # and its white edge, with the black pixel after it, over the first letter's top row
  white = [x for x in range(20, 30) if (body[4, x] == WHITE).all()]
  for x in white: body[4, x] = body[5, x]
  if white: body[4, white[-1] + 1] = body[5, white[-1] + 1]
  if 'clean' in m:
    t, y1 = m['clean']
    body[:y1 - TOP] = f(t)[TOP:y1, bl:br]
  hl = body.copy()
  for t, k in m['hl'].items():
    _, y0, y1, _ = m['items'][k]
    hlMap = learn(body[y0 - TOP:y1 - TOP], f(t)[y0:y1, bl:br])
    blue.update({a: b for a, b in hlMap.items() if a != b})
  blue_body = body
  for _, y0, y1, on in m['items']:
    if on: hl[y0 - TOP:y1 - TOP] = apply(blue, body[y0 - TOP:y1 - TOP])
  m['blue'], m['blueHl'] = blue_body, hl
  layout['menus'][name] = {'title': [l, r], 'box': [bl, TOP, br, bb],
                           'items': [{'name': n, 'top': y0, 'bottom': y1, 'enabled': bool(on)} for n, y0, y1, on in m['items']]}
# Grey (paused) menus: only File was opened while paused (11400-11431 plain, 11515-11580 Pause
# highlighted, ✓ in both), so the blue-to-grey colours are learnt from it and applied to the
# others, outside the File menu's mark column.
fileGrey = mode([f(t) for t in [11400, 11411, 11430, 11431]], slice(TOP, 60), slice(37, 147))
MARK = (slice(21 - TOP, 38 - TOP), slice(0, 22))
unmarked = np.ones(fileGrey.shape[:2], bool); unmarked[MARK] = False
toGrey = learn(MENUS['file']['blue'], fileGrey, unmarked)
greyHl = learn(fileGrey[21 - TOP:38 - TOP], mode([f(t) for t in [11515, 11520, 11550, 11566, 11580]], slice(21, 38), slice(37, 147)),
               unmarked[21 - TOP:38 - TOP])
# The ✓ (mark 0x12): grey ink in the plain and the highlighted Pause row, cut from the mark column.
check = fileGrey[MARK].copy()
checkHl = mode([f(t) for t in [11515, 11520, 11550, 11566, 11580]], slice(21, 38), slice(37, 59))
for name, m in MENUS.items():
  if 'box' not in m: continue
  g = fileGrey.copy() if name == 'file' else apply(toGrey, m['blue'])
  if name == 'file': g[MARK] = apply(toGrey, m['blue'])[MARK]  # the mark is drawn separately
  gh = g.copy()
  for _, y0, y1, on in m['items']:
    if on: gh[y0 - TOP:y1 - TOP] = apply(greyHl, g[y0 - TOP:y1 - TOP])
  for style, img in [('blue', m['blue']), ('blue-hl', m['blueHl']), ('grey', g), ('grey-hl', gh)]:
    save(img, f'assets/menus/{name}-{style}.png')
# No capture opens the Apple menu. Its item 1, "About Gridz...", is spliced from Help's "About
# Balloon Help..." and the bar's own "Gridz" (the application menu, x 581-612), whose grey levels
# become the item's ink over its face; desk accessories, the system's, are left out.
gridz = bar[:, 581:613, 0]
for style in ['blue', 'blue-hl', 'grey', 'grey-hl']:
  h = np.asarray(Image.open(OUT(f'assets/menus/help-{style}.png')).convert('RGB')).astype(float)
  face, inkRgb = h[10, 10], h[9, 22]    # the item's face, and a solid pixel of its "A"
  # The bar's capitals start on row 5 and Help's on row 23: 18 rows apart.
  word = np.zeros((19, 32, 3))
  for y in range(19):
    v = gridz[TOP + y - 18] if 0 <= TOP + y - 18 < 18 else np.full(32, 216.0)
    word[y] = inkRgb + (face - inkRgb) * np.clip(v / 216, 0, 1)[:, None]
  word[:2] = h[:2, 58:90]               # the item's top border rows
  item = np.concatenate([h[:19, :62], word, h[:19, 140:149], h[:19, 149:]], axis=1)
  bottom = h[44:47, :item.shape[1]].copy()
  bottom[:, 62:] = h[44:47, -(item.shape[1] - 62):]
  save(np.concatenate([item, bottom]), f'assets/menus/apple-{style}.png')
MENUS['apple']['box'] = (9, 9 + item.shape[1], TOP + item.shape[0] + 3)
layout['menus']['apple'] = {'title': list(MENUS['apple']['title']), 'box': [9, TOP, 9 + item.shape[1], TOP + item.shape[0] + 3],
                            'items': [{'name': 'about', 'top': 21, 'bottom': 38, 'enabled': True}]}
# The ✓ as ink over any face: black on the plain row, white on the highlighted one.
ink = lambda rgb, a: np.concatenate([np.full(a.shape + (3,), rgb, float), 255 * a[..., None]], axis=2)
save(ink(0, np.clip((GREY - check[..., 0]) / GREY, 0, 1)), 'assets/menus/check.png')
save(ink(WHITE, np.clip((checkHl[..., 0] - 48) / (WHITE - 48), 0, 1)), 'assets/menus/check-hl.png')
# The clock: Charcoal 12 at rows 1-17, its digits in 7-pixel cells, ":" and " " 3 pixels, the
# string right-aligned so M's cell starts at x 531. Each capture names its time; a glyph is cut
# from its cell and must agree wherever it appears.
TIMES = {'menus-2/frames/011370.png': '9:13 AM', 'menus-2/frames/018030.png': '9:15 AM', 'robot-options-1/frames/017000.png': '12:31 PM', 'robot-options-1/frames/018930.png': '12:32 PM',
         'level18-1/frames/009630.png': '12:28 PM', 'digits-1/frames/002400.png': '12:27 PM',
         'hacker-1/frames/014400.png': '12:30 PM', 'level21-1/frames/010500.png': '12:29 PM',
         'play-1/frames/000420.png': '12:26 PM', 'menus-1/shots/023212-help-p17.png': '12:33 PM',
         'menus-1/shots/026832-help-p21.png': '12:34 PM', 'menus-1/shots/029898-hub-done.png': '12:35 PM',
         'menus-1/shots/034609-custom-open.png': '12:36 PM', 'menus-1/shots/038185-newgame-open.png': '12:37 PM',
         'menus-1/shots/045263-setup-ok.png': '12:39 PM'}
ADV = {':': 3, ' ': 3, 'P': 7, 'M': 11, 'A': 8}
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
json.dump({'top': 1, 'right': 542, 'advance': {c: adv(c) for c in '0123456789: APM'},
           'glyphs': {c: [list(map(int, row)) for row in g] for c, g in sorted(glyphs.items())}},
          open(OUT('src/clock.json'), 'w'), separators=(',', ':'))
print('glyphs', ''.join(sorted(glyphs)))
json.dump(layout, open(OUT('src/menubar.json'), 'w'), separators=(',', ':'))
