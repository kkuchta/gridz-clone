"""Write <out>/INDEX.md from <out>/resources/index.json."""
import collections, json, os, sys

out = sys.argv[1]
idx = json.load(open(os.path.join(out, 'resources', 'index.json')))

DESC = {
    'PICT': 'QuickDraw picture → `.png`',
    'snd ': 'Sampled sound, 8-bit unsigned mono → `.wav` (+ `.json` with exact Fixed sample rate and loop points)',
    'clut': 'Colour table → `.png` swatch + `.json`. 1001 Standard Palette is the one every Quilt image uses',
    'pltt': 'Palette Manager palette → `.png` swatch + `.json`',
    'STR#': 'String list → `.json`',
    'vers': 'Version (1.5.1) → `.json`',
    'MENU': 'Menu → `.json`', 'DLOG': 'Dialog template → `.json`', 'ALRT': 'Alert template → `.json`',
    'DITL': 'Dialog item list → `.json`', 'WIND': 'Window template → `.json`',
    'SIZE': 'Memory partition and flags → `.json`', 'FREF': 'File reference → `.json`',
    'BNDL': 'Finder bundle (raw only)', 'GrdZ': 'Creator signature string → `.json`',
    'ICON': '32×32 1-bit icon → `.png`', 'ICN#': '32×32 icon + mask → `.png`', 'ics#': '16×16 icon + mask → `.png`',
    'icm#': '16×12 mini icon + mask → `.png`', 'icl4': '32×32 4-bit icon → `.png`', 'icl8': '32×32 8-bit icon → `.png`',
    'ics4': '16×16 4-bit icon → `.png`', 'ics8': '16×16 8-bit icon → `.png`', 'icm4': 'mini 4-bit icon → `.png`',
    'icm8': 'mini 8-bit icon → `.png`', 'icns': 'Icon family → `.png` (largest)', 'cicn': 'Colour icon → `.png`',
    'CURS': '16×16 cursor + mask → `.png`', 'acur': 'Animated cursor frame list → `.json`',
    'Lvls': 'Campaign table, 31 levels × 11 shorts → `.json` as words; fields are documented in `docs/decompile/gridz-reference.md` (Levels)',
    'Slst': 'Sound ID list for a screen → `.json` (-2/-1 look like markers)',
    'cfrg': 'Code fragment entry: the PowerPC code is the data fork (`data_fork.pef`)',
    'DLGX': 'Appearance dialog extension (raw only)', 'dlgx': 'Appearance dialog extension (raw only)',
    'dctb': 'Dialog colour table (raw only)', 'actb': 'Alert colour table (raw only)',
    'ictb': 'Item colour table (raw only)', 'mctb': 'Menu colour table (raw only)',
    'plst': 'Carbon property list (empty)', 'styl': 'TextEdit style run for the Read Me (raw only)',
    'moov': 'QuickTime movie header; merged with the data fork into a playable `movie.mov`',
    'pnot': 'QuickTime preview reference (raw only)',
    'qDir': 'Quilt Patchwork directory: 60-byte entries (type, id, size, offset into data fork, group name). Unpacked under `quilt/`',
    'frms': 'Frame rectangles of the matching PICT record → `.json`',
    '#Img': 'Sprite sheet header, 9 words → `.json` (meaning not yet decoded)',
    'PNT#': 'One point per frame, likely the sprite hot spot → `.json`',
    'ANAM': 'Name of the PICR group an animation plays → `.json`',
    'Alst': 'Animation list → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/`',
    'Stbl': 'State table for a control or bot → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/`',
    'TILE': '128×128 board texture, 8-bit, row stride 144 → `.png`',
    'RECT': 'Tile rectangle → `.json`',
}
QDESC = {'PICT': 'Raw 8-bit pixels, not QuickDraw. Rows padded to a 16-byte multiple; frames stacked top to bottom per `frms`. Written as indexed `.png` (one `.fNN.png` per frame) using clut 1001, so palette indices survive exactly'}

files = collections.OrderedDict()
for r in idx:
    files.setdefault(r['file'], []).append(r)

L = ['# Gridz 1.5.1 resource index', '',
     'Generated from `resources/index.json`, which lists every resource with its size, attributes, and output files. '
     'Each resource sits at `resources/<file>/<TYPE>/<id>[ name].bin` with its conversions beside it. '
     'In folder names, `#` and spaces in type codes become `_` (`ICN#` → `ICN_`, `snd ` → `snd_`).', '']
quilt = collections.OrderedDict()
seen = sorted({r['type'] for r in idx if ' :: ' not in r['file']})
L += ['## What each type holds', '', '| Type | Holds |', '|---|---|']
L += ['| `%s` | %s |' % (t, DESC.get(t, 'raw only')) for t in seen] + ['']
folders = collections.OrderedDict()
for f, rs in files.items():
    if ' :: ' in f:
        quilt[f.split(' :: ', 1)[1]] = rs
        continue
    by = collections.OrderedDict()
    for r in sorted(rs, key=lambda r: (r['type'], r['id'])):
        by.setdefault(r['type'], []).append(r)
    def ids(g):
        i = [r['id'] for r in g]
        return ', '.join(map(str, i)) if len(i) <= 6 else '%d–%d' % (min(i), max(i))
    if f.endswith('Gridz™') or f.endswith('Sound'):
        L += ['## %s' % f, '', '| Type | Count | IDs |', '|---|---|---|']
        L += ['| `%s` | %d | %s |' % (t, len(g), ids(g)) for t, g in by.items()]
        named = [r for r in rs if r['name'] and r['type'] in ('PICT', 'clut', 'Lvls', 'Slst')]
        if named:
            L += ['', 'Named: ' + '; '.join('`%s` %d %s' % (r['type'], r['id'], r['name']) for r in named)]
        if f.endswith('Sound'):
            L += ['', '| ID | Name | Rate (Hz) | Samples |', '|---|---|---|---|']
            for r in sorted([r for r in rs if r['type'] == 'snd '], key=lambda r: r['id']):
                j = json.load(open(os.path.join(out, [o for o in r['outputs'] if o.endswith('.json')][0])))
                L.append('| %d | %s | %.2f | %d |' % (r['id'], r['name'], j['sampleRateHz'], j['samples']))
        L.append('')
    else:
        d, _, base = f.rpartition('/')
        folders.setdefault(d or '(volume root)', []).append(
            '| %s | %s |' % (base, '; '.join('`%s` %s' % (t, ids(g)) for t, g in by.items()) or 'no resources'))
for d, rows in folders.items():
    L += ['## %s' % d, '', '| File | Resources (type and IDs) |', '|---|---|'] + rows + ['']

if quilt:
    L += ['## Gridz™ Bits: Quilt groups', '',
          'All sprites, backgrounds, buttons and bot animations live here, %d records in %d groups. Types inside groups:' % (
              sum(len(v) for v in quilt.values()), len(quilt)), '']
    for t in ('PICT', 'frms', '#Img', 'PNT#', 'ANAM', 'Alst', 'Stbl', 'TILE', 'RECT'):
        L.append('- `%s`: %s' % (t, QDESC.get(t, DESC[t])))
    L += ['', '| Group | Records | Frames |', '|---|---|---|']
    for g, rs in quilt.items():
        c = collections.Counter(r['type'] for r in rs)
        frames = sum(len([o for o in r['outputs'] if o.endswith('.png')]) for r in rs if r['type'] in ('PICT', 'TILE'))
        L.append('| %s | %s | %s |' % (g, ', '.join('%s×%d' % (t, n) for t, n in c.items()), frames or ''))
open(os.path.join(out, 'INDEX.md'), 'w').write('\n'.join(L) + '\n')
