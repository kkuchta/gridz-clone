# Builds the Geneva bold glyphs and their StringWidths from the font itself, the Geneva suitcase in
# the Mac OS 9.2.2 CD's System Folder (harness/fetch_macos9.sh downloads the CD), and writes them
# into game/src/glyphs.json as geneva9b, geneva12b and geneva18b.
#
# Drawing: Gridz draws with font smoothing off, so QuickDraw uses the size's bitmap strike (NFNT)
# and makes it bold by drawing each glyph again one pixel right: the ink is one column wider and
# the advance is the strike's width + 1.
# Measuring: StringWidth adds one pixel per character for bold to a per-character width. Below
# 12 points that width is the strike's (play-1: "None" 25, "This is a long string to make sure"
# 184). From 12 points up, where OS 9 smooths text on screen, it is the outline font's (sfnt)
# hdmx advance for that size (menus-1's names 452 and 198 at 18; hacker-1's and enslaver-2's
# summary lines 475 and 230 at 12), not the strike's.
#
# Each glyph is { lb, adv, top, rows, sw }: the ink's left edge from the pen, the drawn advance,
# the ink's top row from the baseline, the ink as '#'/'.' rows, and the StringWidth advance.
#
# Usage (needs machfs and fontTools): python3 game/tools/extract-geneva.py path/to/macos-922-uni.iso
import io, json, os, struct, sys
from machfs import Volume
from fontTools.ttLib import TTFont

ROOT = os.path.join(os.path.dirname(__file__), '..', '..')
OUT = os.path.join(ROOT, 'game/src/glyphs.json')
# The CD's Apple_HFS partition (its partition map, in 512-byte blocks).
HFS_START, HFS_BLOCKS = 329, 1184661
STRIKES = {'geneva9b': (9, 18766), 'geneva12b': (12, 1902), 'geneva18b': (18, 14368)}
SMOOTH_FROM = 12


def resources(fork):
    doff, moff, _, mlen = struct.unpack('>IIII', fork[:16])
    m = fork[moff:moff + mlen]
    tl, _ = struct.unpack('>HH', m[24:28])
    out = {}
    for i in range(struct.unpack('>H', m[tl:tl + 2])[0] + 1):
        t, cnt, ref = struct.unpack('>4sHH', m[tl + 2 + 8 * i:tl + 10 + 8 * i])
        for j in range(cnt + 1):
            rid, _, attr = struct.unpack('>hHI', m[tl + ref + 12 * j:tl + ref + 12 * j + 8])
            off = doff + (attr & 0xffffff)
            out[(t.decode('mac_roman'), rid)] = fork[off + 4:off + 4 + struct.unpack('>I', fork[off:off + 4])[0]]
    return out


def strike(b):
    _, first, last, _, kmax, _, _, height, owtloc, ascent, _, _, row_words = struct.unpack('>hhhhhhhhHhhhh', b[:26])
    n = last - first + 3
    image = b[26:26 + row_words * 2 * height]
    loc = struct.unpack(f'>{n}H', b[26 + len(image):26 + len(image) + 2 * n])
    ow = struct.unpack(f'>{n}h', b[16 + owtloc * 2:16 + owtloc * 2 + 2 * n])
    bit = lambda y, x: image[y * row_words * 2 + (x >> 3)] >> (7 - (x & 7)) & 1
    glyphs = {}
    for i in range(last - first + 1):
        if ow[i] == -1:
            continue
        ch = bytes([first + i]).decode('mac_roman')
        x0, w = loc[i], loc[i + 1] - loc[i]
        cols = [[bit(y, x0 + x) for x in range(w)] for y in range(height)]
        bold = [[(row[x] if x < w else 0) | (row[x - 1] if x > 0 else 0) for x in range(w + 1)] for row in cols] if w else []
        ink = [y for y, row in enumerate(bold) if any(row)]
        rows = [''.join('#' if v else '.' for v in bold[y]) for y in range(ink[0], ink[-1] + 1)] if ink else []
        glyphs[ch] = {'lb': kmax + (ow[i] >> 8 & 0xff), 'adv': (ow[i] & 0xff) + 1, 'top': (ink[0] - ascent) if ink else 0, 'rows': rows}
    return glyphs


def main(iso):
    with open(iso, 'rb') as f:
        f.seek(HFS_START * 512)
        vol = Volume()
        vol.read(f.read(HFS_BLOCKS * 512))
    res = resources(vol['System Folder']['Fonts']['Geneva'].rsrc)
    tt = TTFont(io.BytesIO(next(v for (t, _), v in res.items() if t == 'sfnt')))
    cmap, hdmx = tt.getBestCmap(), tt['hdmx'].hdmx
    data = json.load(open(OUT))
    for font, (size, rid) in STRIKES.items():
        glyphs = strike(res[('NFNT', rid)])
        for ch, g in glyphs.items():
            g['sw'] = (hdmx[size][cmap.get(ord(ch), '.notdef')] if size >= SMOOTH_FROM else g['adv'] - 1) + 1
        data[font] = glyphs
        data.get('widths', {}).pop(font, None)
    if not data.get('widths'):
        data.pop('widths', None)
    with open(OUT, 'w') as f:
        json.dump(data, f, indent=1)
    print('wrote', ', '.join(f'{k} ({len(data[k])})' for k in STRIKES))


if __name__ == '__main__':
    main(sys.argv[1])
