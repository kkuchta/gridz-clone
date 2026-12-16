"""Extract every Gridz 1.5.1 resource into <out>/ (raw bytes + PNG/WAV/JSON conversions).

usage: python3 -I extract.py <macbinary root> <out dir>
"""
import collections, json, os, re, shutil, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image
from rsrc import read_macbinary, parse_rsrc
from sources import all_files, quilt_entries
from pict import render
from quilt_img import clut_lut, decode_frames
import decoders as D

root, out = sys.argv[1], sys.argv[2]
RES = os.path.join(out, 'resources')
INDEX = []          # one row per resource
NOTES = collections.Counter()


def safe(s):
    s = s.replace('™', 'TM').replace('ƒ', 'f').replace('’', "'")
    return re.sub(r'[^A-Za-z0-9._,\' -]', '_', s).strip() or '_'


def tdir(t):
    return safe(t.decode('mac_roman'))


def save_png(img, path, outs):
    img.save(path, optimize=True)
    outs.append(os.path.relpath(path, out))


def indexed_png(idx, lut):
    im = Image.fromarray(np.ascontiguousarray(idx), 'P')
    im.putpalette(lut.reshape(-1).tolist())
    return im


app = read_macbinary(open(os.path.join(root, 'Gridz ƒ/Gridz™.bin'), 'rb').read())
APP_RES = parse_rsrc(app['rsrc'])
STD_LUT = clut_lut([r for r in APP_RES if r['type'] == b'clut' and r['id'] == 1001][0]['data'])


def handle(src, d, rs, group_lookup):
    """Write raw + converted outputs for resources rs into directory d."""
    names = {}
    for r in rs:
        t = r['type']
        td = os.path.join(d, tdir(t))
        os.makedirs(td, exist_ok=True)
        base = str(r['id']) + ('' if not r['name'] else ' ' + safe(r['name']))
        stem = os.path.join(td, base)
        open(stem + '.bin', 'wb').write(r['data'])
        outs = [os.path.relpath(stem + '.bin', out)]
        info = {}
        try:
            if t == b'PICT' and 'qoff' not in r:
                img, notes = render(r['data'])
                save_png(Image.fromarray(img), stem + '.png', outs)
                for n in notes:
                    NOTES['PICT: ' + n] += 1
                if notes:
                    info['notes'] = notes
            elif t == b'PICT':  # Quilt pixel record: raw 8-bit frames
                frms = group_lookup(b'frms', r['id'])
                frames = decode_frames(frms, r['data'])
                info['frames'] = len(frames)
                for i, a in enumerate(frames):
                    p = stem + ('.png' if len(frames) == 1 else '.f%02d.png' % i)
                    save_png(indexed_png(a, STD_LUT), p, outs)
            elif t == b'TILE':
                rect = group_lookup(b'RECT', 1000)
                tt, l, b, rr = struct.unpack('>4h', rect)
                h, w = b - tt, rr - l
                a = np.frombuffer(r['data'], np.uint8).reshape(h, -1)[:, :w]
                save_png(indexed_png(a, STD_LUT), stem + '.png', outs)
            elif t == b'snd ':
                wav, info = D.snd_to_wav(r['data'])
                open(stem + '.wav', 'wb').write(wav)
                outs.append(os.path.relpath(stem + '.wav', out))
            elif t in (b'clut', b'pltt'):
                info = D.clut_entries(t, r['data'])
                save_png(D.swatch(info['entries']), stem + '.png', outs)
            else:
                lookup = lambda mt: next((x['data'] for x in rs if x['type'] == mt and x['id'] == r['id']), None)
                for suf, im in D.icon_images(t, r['data'], lookup):
                    save_png(im, stem + suf + '.png', outs)
                j = D.text_decode(t, r['data'])
                if j is not None:
                    info['decoded'] = j
        except Exception as e:
            info['error'] = repr(e)
            NOTES['%s: %s' % (t.decode('mac_roman'), type(e).__name__)] += 1
        if info:
            p = stem + '.json'
            json.dump(info, open(p, 'w'), indent=1, ensure_ascii=False)
            outs.append(os.path.relpath(p, out))
        INDEX.append(dict(file=src, type=t.decode('mac_roman'), id=r['id'], name=r['name'],
                          size=len(r['data']), attrs=r['attrs'], outputs=outs))


shutil.rmtree(RES, ignore_errors=True)
shutil.rmtree(os.path.join(out, 'macbinary'), ignore_errors=True)
for rel, mb in all_files(root):
    fname = rel[:-4]  # strip .bin
    d = os.path.join(RES, *[safe(x) for x in fname.split('/')])
    os.makedirs(d, exist_ok=True)
    meta = dict(name=mb['name'], type=mb['type'].decode('mac_roman'),
                creator=mb['creator'].decode('mac_roman'), finderFlags='0x%04x' % mb['flags'],
                dataForkSize=len(mb['data']), resourceForkSize=len(mb['rsrc']))
    rs = parse_rsrc(mb['rsrc'])
    mbo = os.path.join(out, 'macbinary', *[safe(x) for x in rel.split('/')])
    os.makedirs(os.path.dirname(mbo), exist_ok=True)
    shutil.copyfile(os.path.join(root, rel), mbo)
    if mb['data'][:8] == b'Joy!peff':
        open(os.path.join(d, 'data_fork.pef'), 'wb').write(mb['data'])
    if mb['type'] == b'ttro':
        open(os.path.join(d, 'text.txt'), 'w').write(mb['data'].decode('mac_roman').replace('\r', '\n'))
    if mb['type'] == b'MooV':
        mv = [r for r in rs if r['type'] == b'moov'][0]['data']
        flat = bytearray(mb['data']); flat[0:4] = struct.pack('>I', len(flat))
        mov = os.path.join(d, 'movie.mov')
        open(mov, 'wb').write(bytes(flat) + mv)
        probe = subprocess.run(['ffprobe', '-v', 'error', '-show_entries', 'stream=codec_type,codec_name,width,height,r_frame_rate,sample_rate',
                                '-of', 'json', mov], capture_output=True, text=True)
        meta['movie'] = json.loads(probe.stdout)['streams']
        if any(s['codec_type'] == 'audio' for s in meta['movie']):
            subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', mov, '-vn', os.path.join(d, 'movie_audio.wav')], check=True)
    json.dump(meta, open(os.path.join(d, 'file.json'), 'w'), indent=1, ensure_ascii=False)
    handle(fname, d, rs, None)
    if any(r['type'] == b'qDir' for r in rs):
        for g, grs in quilt_entries(mb):
            gd = os.path.join(d, 'quilt', safe(g))
            look = lambda t, i, grs=grs: next(x['data'] for x in grs if x['type'] == t and x['id'] == i)
            for x in grs:
                x['name'] = None
            handle(fname + ' :: ' + g, gd, grs, look)
    print(fname, len(rs), file=sys.stderr)

json.dump(INDEX, open(os.path.join(RES, 'index.json'), 'w'), indent=0, ensure_ascii=False)
print(json.dumps(NOTES, indent=1))
print(len(INDEX), 'resources')
