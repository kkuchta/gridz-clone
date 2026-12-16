"""Decoders for classic Mac resource types: icons, sounds, colour tables, text-ish types."""
import io
import struct
import wave

import numpy as np
from PIL import Image

PAL4 = [(0xFF, 0xFF, 0xFF), (0xFC, 0xF3, 0x05), (0xFF, 0x64, 0x02), (0xDD, 0x08, 0x06),
        (0xF2, 0x08, 0x84), (0x46, 0x00, 0xA5), (0x00, 0x00, 0xD4), (0x02, 0xAB, 0xEA),
        (0x1F, 0xB7, 0x14), (0x00, 0x64, 0x11), (0x56, 0x2C, 0x05), (0x90, 0x71, 0x3A),
        (0xC0, 0xC0, 0xC0), (0x80, 0x80, 0x80), (0x40, 0x40, 0x40), (0x00, 0x00, 0x00)]


def system_pal8():
    """The standard Mac OS 8-bit system palette."""
    pal = []
    for i in range(215):
        pal.append(((5 - i // 36) * 0x33, (5 - (i // 6) % 6) * 0x33, (5 - i % 6) * 0x33))
    ramp = [0xEE, 0xDD, 0xBB, 0xAA, 0x88, 0x77, 0x55, 0x44, 0x22, 0x11]
    for c in range(3):
        for v in ramp:
            p = [0, 0, 0]; p[c] = v; pal.append(tuple(p))
    for v in ramp:
        pal.append((v, v, v))
    pal.append((0, 0, 0))
    return pal


PAL8 = system_pal8()


def pstr(d, p):
    n = d[p]
    return d[p + 1:p + 1 + n].decode('mac_roman'), p + 1 + n


def bits(data, w, h):
    rb = (w + 7) // 8
    a = np.unpackbits(np.frombuffer(data[:rb * h], np.uint8)).reshape(h, rb * 8)[:, :w]
    return a.astype(bool)


def mono_png(data, w, h, mask=None):
    """1-bit image: set bits black; with a mask, unmasked pixels transparent."""
    px = bits(data, w, h)
    rgba = np.full((h, w, 4), 255, np.uint8)
    rgba[px, :3] = 0
    if mask is not None:
        rgba[..., 3] = np.where(bits(mask, w, h), 255, 0)
    return Image.fromarray(rgba)


def indexed_png(data, w, h, depth, pal, mask=None):
    rb = w * depth // 8
    raw = np.unpackbits(np.frombuffer(data[:rb * h], np.uint8)).reshape(h, w, depth)
    idx = (raw * (1 << np.arange(depth - 1, -1, -1))).sum(-1).astype(np.uint8)
    rgba = np.empty((h, w, 4), np.uint8)
    rgba[..., :3] = np.array(pal, np.uint8)[idx]
    rgba[..., 3] = 255 if mask is None else np.where(bits(mask, w, h), 255, 0)
    return Image.fromarray(rgba)


ICON_SIZES = {b'ICN#': (32, 32), b'ics#': (16, 16), b'icm#': (16, 12)}
COLOR_ICONS = {b'icl4': (b'ICN#', 4), b'icl8': (b'ICN#', 8), b'ics4': (b'ics#', 4),
               b'ics8': (b'ics#', 8), b'icm4': (b'icm#', 4), b'icm8': (b'icm#', 8)}


def icon_images(rtype, data, lookup):
    """Return list of (suffix, PIL image) for icon-like resources."""
    if rtype == b'ICON':
        return [('', mono_png(data, 32, 32))]
    if rtype in ICON_SIZES:
        w, h = ICON_SIZES[rtype]
        n = w * h // 8
        out = []
        for i in range(len(data) // (2 * n)):
            pair = data[2 * n * i:2 * n * (i + 1)]
            out.append(('' if i == 0 else '.%d' % i, mono_png(pair[:n], w, h, pair[n:])))
        out.append(('.mask', mono_png(data[n:2 * n], w, h)))
        return out
    if rtype in COLOR_ICONS:
        mtype, depth = COLOR_ICONS[rtype]
        w, h = ICON_SIZES[mtype]
        m = lookup(mtype)
        mask = m[w * h // 8:w * h // 4] if m else None
        return [('', indexed_png(data, w, h, depth, PAL4 if depth == 4 else PAL8, mask))]
    if rtype == b'CURS':
        return [('', mono_png(data[:32], 16, 16, data[32:64]))]
    if rtype == b'icns':
        im = Image.open(io.BytesIO(data))
        sizes = sorted(im.info.get('sizes', []), reverse=True) if hasattr(im, 'info') else []
        im.load()
        return [('', im.convert('RGBA'))]
    if rtype == b'cicn':
        return [('', cicn_image(data))]
    return []


def cicn_image(d):
    # PixMap (50 bytes incl. baseAddr), mask BitMap (14), icon BitMap (14), iconData handle (4)
    rb = struct.unpack_from('>H', d, 4)[0] & 0x3FFF
    t, l, b, r = struct.unpack_from('>4h', d, 6)
    ps = struct.unpack_from('>h', d, 4 + 2 + 8 + 2 + 2 + 4 + 4 + 4 + 2)[0]
    mrb = struct.unpack_from('>H', d, 54)[0]
    brb = struct.unpack_from('>H', d, 68)[0]
    h, w = b - t, r - l
    p = 82
    mask = d[p:p + mrb * h]; p += mrb * h
    bmap = d[p:p + brb * h]; p += brb * h
    flags, n = struct.unpack_from('>Hh', d, p + 4)
    pal = [(0, 0, 0)] * 256
    for i in range(n + 1):
        v, cr, cg, cb = struct.unpack_from('>4H', d, p + 8 + 8 * i)
        pal[i if flags & 0x8000 else v & 0xFF] = (cr >> 8, cg >> 8, cb >> 8)
    p += 8 + 8 * (n + 1)
    px = d[p:p + rb * h]
    rows = b''.join(px[y * rb:y * rb + (w * ps + 7) // 8] for y in range(h))
    mrows = b''.join(mask[y * mrb:y * mrb + (w + 7) // 8] for y in range(h))
    return indexed_png(rows, w, h, ps, pal, mrows)


def clut_entries(rtype, d):
    if rtype == b'clut':
        seed, flags, n = struct.unpack_from('>IHh', d, 0)
        out = []
        for i in range(n + 1):
            v, r, g, b = struct.unpack_from('>4H', d, 8 + 8 * i)
            out.append(dict(index=i if flags & 0x8000 else v, rgb16=[r, g, b]))
        return dict(seed=seed, flags=flags, entries=out)
    n = struct.unpack_from('>H', d, 0)[0]
    out = []
    for i in range(n):
        r, g, b, usage, tol = struct.unpack_from('>3HHH', d, 16 + 16 * i)
        out.append(dict(index=i, rgb16=[r, g, b], usage=usage, tolerance=tol))
    return dict(entries=out)


def swatch(entries):
    im = np.zeros((16 * 16, 16 * 16, 3), np.uint8)
    for e in entries:
        i = e['index'] & 0xFF
        im[(i // 16) * 16:(i // 16 + 1) * 16, (i % 16) * 16:(i % 16 + 1) * 16] = [c >> 8 for c in e['rgb16']]
    return Image.fromarray(im)


def snd_to_wav(d):
    """Decode a sampled 'snd ' resource; return (wav bytes, info dict)."""
    fmt = struct.unpack_from('>H', d, 0)[0]
    if fmt == 1:
        nmods = struct.unpack_from('>H', d, 2)[0]
        p = 4 + 6 * nmods
    else:
        p = 4
    ncmds = struct.unpack_from('>H', d, p)[0]
    cmds = [struct.unpack_from('>HHI', d, p + 2 + 8 * i) for i in range(ncmds)]
    cmd, _, hoff = next(c for c in cmds if c[0] & 0x7FFF in (0x50, 0x51))
    ptr, length, rate, ls, le, enc, base = struct.unpack_from('>IIIIIBB', d, hoff)
    if enc != 0:
        raise ValueError('compressed/extended snd header %d' % enc)
    samples = d[hoff + 22:hoff + 22 + length]
    hz = rate / 65536
    buf = io.BytesIO()
    w = wave.open(buf, 'wb')
    w.setnchannels(1); w.setsampwidth(1); w.setframerate(round(hz))
    w.writeframes(samples)
    w.close()
    return buf.getvalue(), dict(format=fmt, sampleRateFixed=rate, sampleRateHz=hz,
                                wavSampleRate=round(hz), samples=length, loopStart=ls,
                                loopEnd=le, baseFrequency=base, encoding='8-bit unsigned mono')


def words(d):
    return list(struct.unpack('>%dh' % (len(d) // 2), d[:len(d) // 2 * 2]))


def text_decode(rtype, d):
    """Structured JSON for small, well-known types. Returns None when unknown."""
    if rtype == b'STR#':
        n = struct.unpack_from('>H', d, 0)[0]; p = 2; out = []
        for _ in range(n):
            s, p = pstr(d, p); out.append(s)
        return out
    if rtype in (b'STR ', b'GrdZ'):
        return pstr(d, 0)[0]
    if rtype == b'vers':
        a, b, stage, rel, region = struct.unpack_from('>BBBBH', d, 0)
        short, p = pstr(d, 6); long_, _ = pstr(d, p)
        return dict(version='%d.%d.%d' % (a, b >> 4, b & 15), stage=stage, release=rel,
                    region=region, short=short, long=long_)
    if rtype == b'MENU':
        mid, w, h, proc, _, enabled = struct.unpack_from('>hhhhhI', d, 0)
        title, p = pstr(d, 14); items = []
        while p < len(d) and d[p]:
            s, p = pstr(d, p)
            icon, key, mark, style = d[p:p + 4]; p += 4
            items.append(dict(text=s, icon=icon, key=chr(key) if key else '', mark=mark, style=style))
        return dict(id=mid, title=title, enableFlags=enabled, items=items)
    if rtype in (b'DLOG', b'WIND', b'ALRT'):
        rect = struct.unpack_from('>4h', d, 0)
        if rtype == b'ALRT':
            ditl, stages = struct.unpack_from('>hH', d, 8)
            return dict(rect=rect, ditl=ditl, stages=stages)
        proc, vis, _, goaway, _, refcon = struct.unpack_from('>hBBBBI', d, 8)
        p = 18
        if rtype == b'DLOG':
            ditl = struct.unpack_from('>h', d, 18)[0]; p = 20
        title, _ = pstr(d, p)
        out = dict(rect=rect, procID=proc, visible=bool(vis), goAway=bool(goaway),
                   refCon=refcon, title=title)
        if rtype == b'DLOG':
            out['ditl'] = ditl
        return out
    if rtype == b'DITL':
        n = struct.unpack_from('>h', d, 0)[0] + 1; p = 2; items = []
        kinds = {0: 'user', 4: 'button', 5: 'checkbox', 6: 'radio', 7: 'control',
                 8: 'statText', 16: 'editText', 32: 'icon', 64: 'picture'}
        for _ in range(n):
            rect = struct.unpack_from('>4h', d, p + 4); k = d[p + 12]; ln = d[p + 13]
            body = d[p + 14:p + 14 + ln]
            it = dict(rect=rect, type=kinds.get(k & 0x7F, k & 0x7F), disabled=bool(k & 0x80))
            if k & 0x7F in (4, 5, 6, 8, 16):
                it['text'] = body.decode('mac_roman')
            elif ln == 2:
                it['resID'] = struct.unpack('>h', body)[0]
            items.append(it)
            p += 14 + ln + (ln & 1)
        return items
    if rtype == b'SIZE':
        flags, pref, minimum = struct.unpack_from('>HII', d, 0)
        return dict(flags='0x%04x' % flags, preferredSize=pref, minimumSize=minimum)
    if rtype == b'FREF':
        t = d[0:4].decode('mac_roman'); lid = struct.unpack_from('>h', d, 4)[0]
        return dict(fileType=t, localIconID=lid, name=pstr(d, 6)[0] if len(d) > 6 else '')
    if rtype == b'acur':
        n, used = struct.unpack_from('>hh', d, 0)
        return dict(frames=[struct.unpack_from('>h', d, 4 + 4 * i)[0] for i in range(n)])
    if rtype in (b'Slst',):
        n = struct.unpack_from('>h', d, 0)[0]
        return dict(count=n, ids=words(d[2:]))
    if rtype == b'Lvls':
        n = struct.unpack_from('>h', d, 0)[0]
        rows = [words(d[2 + 22 * i:2 + 22 * (i + 1)]) for i in range(n)]
        return dict(count=n, levels=rows, trailing=words(d[2 + 22 * n:]))
    if rtype in (b'frms', b'RECT'):
        return [list(struct.unpack_from('>4h', d, i)) for i in range(0, len(d) - 7, 8)]
    if rtype == b'PNT#':
        return [list(struct.unpack_from('>2h', d, i)) for i in range(0, len(d) - 3, 4)]
    if rtype in (b'#Img', b'Stbl', b'Alst'):
        return words(d)
    if rtype == b'ANAM':
        return d.split(b'\0', 1)[0].decode('mac_roman')
    return None
