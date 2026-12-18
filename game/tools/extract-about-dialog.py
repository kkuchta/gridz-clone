# Cuts the About box (DLOG/DITL 2002) out of dialog-1's tick 10740, where it is open and the
# mouse is off it:
#   game/assets/about-dialog.png   the box with its frame, the registration lines (items 7-9,
#                                  ^1-^3, the harness's name and code) emptied
#   game/assets/about-ok-pressed.png  OK (item 1) held down, from tick 10846 with the cursor taken out
#
# Usage (needs Pillow and numpy): python3 game/tools/extract-about-dialog.py
import json, os
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(__file__), '..', '..')
img = np.array(Image.open(os.path.join(ROOT, 'harness/captures/dialog-1/frames/010740.png')).convert('RGB')).astype(int)
# The 304 x 348 content (DLOG 2002) shows at screen (167, 75), not the DLOG's (165, 57); the
# dBoxProc frame is 3 pixels each side of it, black outside, as in the controls dialog.
LEFT, TOP, W, H = 167, 75, 304, 348
out = img[TOP - 3:TOP + H + 3, LEFT - 3:LEFT + W + 3].copy()
ditl = json.load(open(os.path.join(ROOT, 'original/resources/Gridz f/GridzTM/DITL/2002 About Dialog _2.json')))['decoded']
grey = np.array([216, 216, 216])  # the content's fill
for item in (7, 8, 9):
    t, l, b, r = ditl[item - 1]['rect']
    out[3 + t:3 + b, 3 + l:3 + r] = grey
Image.fromarray(out.astype(np.uint8)).save(os.path.join(ROOT, 'game/assets/about-dialog.png'))
print(out.shape, 'fill', grey)

# OK held down is dark grey with white text. The cursor sits on it in the only frame that shows
# it, so each pixel the cursor changed takes the pressed colour of its unpressed colour, the most
# common such pair inside the button.
pressed = np.array(Image.open(os.path.join(ROOT, 'harness/captures/dialog-1/frames/010846.png')).convert('RGB')).astype(int)
t, l, b, r = ditl[0]['rect']
y0, x0, y1, x1 = TOP + t, LEFT + l, TOP + b, LEFT + r
up, down = img[y0:y1, x0:x1], pressed[y0:y1, x0:x1].copy()
inner = (slice(3, -3), slice(3, -3))
pairs = {}
for u, d in zip(up[inner].reshape(-1, 3), down[inner].reshape(-1, 3)):
    pairs.setdefault(tuple(u), []).append(tuple(d))
like = {u: max(set(ds), key=ds.count) for u, ds in pairs.items()}
# Only inside the cursor's box (columns 28-47 of the button); elsewhere the frame is right as is.
ys, xs = np.mgrid[3:y1 - y0 - 3, 28:48]
for y, x in zip(ys.ravel(), xs.ravel()):
    want = like[tuple(up[y, x])]
    if tuple(down[y, x]) != want: down[y, x] = want
# The cursor's tail also crosses the bottom edge, which is the same all along away from the
# corners: take it from column 10, left of the cursor.
down[-3:, 4:-4] = down[-3:, 10:11]
Image.fromarray(down.astype(np.uint8)).save(os.path.join(ROOT, 'game/assets/about-ok-pressed.png'))
print('OK at', (x0, y0), down.shape)
