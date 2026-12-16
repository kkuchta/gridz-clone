"""QuickDraw PICT (v1 and v2) parser and pixel renderer."""
import struct

import numpy as np


class R:
    def __init__(self, d, p=0):
        self.d, self.p = d, p

    def u8(self):
        v = self.d[self.p]; self.p += 1; return v

    def u16(self):
        v = struct.unpack_from('>H', self.d, self.p)[0]; self.p += 2; return v

    def s16(self):
        v = struct.unpack_from('>h', self.d, self.p)[0]; self.p += 2; return v

    def u32(self):
        v = struct.unpack_from('>I', self.d, self.p)[0]; self.p += 4; return v

    def rect(self):
        t, l, b, r = struct.unpack_from('>hhhh', self.d, self.p); self.p += 8
        return (t, l, b, r)

    def take(self, n):
        if self.p + n > len(self.d):
            raise ValueError('truncated at %d (+%d)' % (self.p, n))
        v = self.d[self.p:self.p + n]; self.p += n; return v

    def align(self):
        self.p += self.p & 1


def read_region(r):
    start = r.p
    size = r.u16()
    bbox = r.rect()
    body = r.d[start + 10:start + size]
    r.p = start + size
    return bbox, body


def region_mask(bbox, body, frame):
    """Rasterise a QuickDraw region to a boolean mask in frame coordinates."""
    ft, fl, fb, fr = frame
    h, w = fb - ft, fr - fl
    m = np.zeros((h, w), bool)
    t, l, b, rr = bbox
    if not body:
        m[max(t - ft, 0):max(b - ft, 0), max(l - fl, 0):max(rr - fl, 0)] = True
        return m
    vals = struct.unpack('>%dh' % (len(body) // 2), body)
    row = np.zeros(w, bool)
    i, prev_y = 0, None
    while i < len(vals) and vals[i] != 0x7FFF:
        y = vals[i]; i += 1
        if prev_y is not None:
            m[max(prev_y - ft, 0):max(min(y - ft, h), 0)] = row
        toggle = np.zeros(w + 1, bool)
        while vals[i] != 0x7FFF:
            a, c = vals[i], vals[i + 1]; i += 2
            a, c = min(max(a - fl, 0), w), min(max(c - fl, 0), w)
            toggle[a] ^= True; toggle[c] ^= True
        i += 1
        row = row ^ (np.cumsum(toggle[:w]) % 2 == 1)
        prev_y = y
    return m


def unpack_bits(src, n, unit=1):
    out = bytearray()
    i = 0
    while i < len(src) and len(out) < n * unit:
        c = src[i]; i += 1
        if c < 128:
            k = (c + 1) * unit
            out += src[i:i + k]; i += k
        elif c > 128:
            out += src[i:i + unit] * (257 - c); i += unit
    return bytes(out)


def read_pixdata(r, row_bytes, height, pack_type, pixel_size):
    rows = []
    for _ in range(height):
        if row_bytes < 8 or pack_type == 1 or (pack_type == 2 and pixel_size == 32):
            n = row_bytes if not (pack_type == 2 and pixel_size == 32) else row_bytes * 3 // 4
            rows.append(r.take(n))
            continue
        cnt = r.u16() if row_bytes > 250 else r.u8()
        rows.append(unpack_bits(r.take(cnt), row_bytes // (2 if pack_type == 3 else 1),
                                2 if pack_type == 3 else 1))
    r.align()
    return rows


def read_pixmap(r, op, v2):
    """Parse a BitsRect/PackBits/DirectBits payload; return dict."""
    direct = op in (0x9A, 0x9B)
    if direct:
        r.u32()  # baseAddr
    rb = r.u16()
    pm = dict(op=op, ctable=None)
    if rb & 0x8000:
        pm['bounds'] = r.rect()
        (pm['pmVersion'], pm['packType'], pm['packSize'], pm['hRes'], pm['vRes'],
         pm['pixelType'], pm['pixelSize'], pm['cmpCount'], pm['cmpSize'],
         pm['planeBytes'], pm['pmTable'], pm['pmReserved']) = struct.unpack_from(
            '>hhIIIhhhhIII', r.d, r.p)
        r.p += 36
        if not direct:
            r.u32()
            pm['ctFlags'] = r.u16()
            n = r.s16() + 1
            ct = []
            for i in range(n):
                v, cr, cg, cb = struct.unpack_from('>HHHH', r.d, r.p); r.p += 8
                ct.append((v, cr >> 8, cg >> 8, cb >> 8))
            pm['ctable'] = ct
    else:
        pm['bounds'] = r.rect()
        pm.update(pixelSize=1, packType=0, cmpCount=1)
    pm['rowBytes'] = rb & 0x3FFF
    pm['src'] = r.rect()
    pm['dst'] = r.rect()
    pm['mode'] = r.u16()
    pm['rgn'] = read_region(r) if op in (0x91, 0x99, 0x9B) else None
    bt, bl, bb, br = pm['bounds']
    pt = pm.get('packType', 0)
    if pm['pixelSize'] == 32 and pt == 0:
        pt = 4
    pm['rows'] = read_pixdata(r, pm['rowBytes'], bb - bt,
                              0 if op in (0x90, 0x91) else pt, pm['pixelSize'])
    if op in (0x90, 0x91) and v2:
        r.align()
    return pm


# Fixed-size opcode payloads (v2 opcode numbering).
FIXED = {0x00: 0, 0x02: 8, 0x03: 2, 0x04: 1, 0x05: 2, 0x06: 4, 0x07: 4, 0x08: 2,
         0x09: 8, 0x0A: 8, 0x0B: 4, 0x0C: 4, 0x0D: 2, 0x0E: 4, 0x0F: 4, 0x10: 8,
         0x15: 2, 0x16: 2, 0x17: 0, 0x18: 0, 0x19: 0, 0x1A: 6, 0x1B: 6, 0x1C: 0,
         0x1D: 6, 0x1E: 0, 0x1F: 6, 0x20: 8, 0x21: 4, 0x22: 6, 0x23: 2,
         0xA0: 2, 0x0C00: 24}


def walk(data):
    """Yield (opcode, info) for each opcode; info carries pixmap details."""
    for op, payload in ops(data):
        if isinstance(payload, dict) and 'rows' in payload:
            yield op, (payload['pixelSize'], payload.get('packType', 0), payload['mode'])
        else:
            yield op, None


def ops(data):
    r = R(data)
    r.u16()
    frame = r.rect()
    v2 = False
    if data[10:12] == b'\x11\x01':
        r.p = 12
    elif data[10:14] == b'\x00\x11\x02\xff':
        v2 = True
        r.p = 14
    else:
        raise ValueError('unknown PICT version %r' % data[10:14])
    yield 'frame', frame
    while True:
        if v2:
            r.align()
            op = r.u16()
        else:
            op = r.u8()
        if op == 0xFF:
            yield op, None
            return
        if op in FIXED:
            yield op, r.take(FIXED[op])
        elif op == 0x01 or 0x80 <= op <= 0x87 or 0x70 <= op <= 0x77:
            yield op, read_region(r)
        elif op == 0x11:
            yield op, r.take(1)
        elif op in (0x12, 0x13, 0x14):
            pt = r.u16(); r.take(8)
            if pt == 1:
                pm = read_pixmap_pattern(r)
                yield op, pm
            else:
                r.take(6); yield op, None
        elif 0x24 <= op <= 0x27 or op in (0x2C, 0x2D, 0x2E, 0x2F) or 0x92 <= op <= 0x97 \
                or 0x9C <= op <= 0x9F or 0xA2 <= op <= 0xAF:
            yield op, r.take(r.u16())
        elif op == 0x28:
            r.take(4); yield op, r.take(r.u8())
        elif op in (0x29, 0x2A):
            r.take(1); yield op, r.take(r.u8())
        elif op == 0x2B:
            r.take(2); yield op, r.take(r.u8())
        elif 0x30 <= op <= 0x37 or 0x40 <= op <= 0x47 or 0x50 <= op <= 0x57:
            yield op, r.rect()
        elif 0x38 <= op <= 0x3F or 0x48 <= op <= 0x4F or 0x58 <= op <= 0x5F \
                or 0x78 <= op <= 0x7F or 0x88 <= op <= 0x8F or 0xB0 <= op <= 0xCF:
            yield op, None
        elif 0x60 <= op <= 0x67:
            yield op, r.take(12)
        elif 0x68 <= op <= 0x6F:
            yield op, r.take(4)
        elif op in (0x90, 0x91, 0x98, 0x99, 0x9A, 0x9B):
            yield op, read_pixmap(r, op, v2)
        elif op == 0xA1:
            kind = r.u16(); yield op, (kind, r.take(r.u16()))
        elif 0xD0 <= op <= 0xFE or 0x8100 <= op <= 0xFFFF:
            yield op, r.take(r.u32())
        elif 0x0100 <= op <= 0x7FFF:
            yield op, r.take((op >> 8) * 2)
        elif 0x8000 <= op <= 0x80FF:
            yield op, None
        else:
            raise ValueError('opcode %#x at %d' % (op, r.p))


def read_pixmap_pattern(r):
    rb = r.u16() & 0x3FFF
    r.rect(); r.take(36)
    r.u32(); r.u16(); n = r.s16() + 1; r.take(8 * n)
    t, l, b, rr = struct.unpack_from('>hhhh', r.d, r.p - 8 * n - 8 - 36 - 8)
    for _ in range(b - t):
        if rb < 8:
            r.take(rb)
        else:
            r.take(r.u16() if rb > 250 else r.u8())
    return None


def pixmap_rgba(pm):
    """Decode pixmap rows to an RGBA array of the pixmap bounds."""
    bt, bl, bb, br = pm['bounds']
    h, w = bb - bt, br - bl
    ps = pm['pixelSize']
    out = np.zeros((h, w, 4), np.uint8)
    out[..., 3] = 255
    if ps <= 8:
        lut = np.zeros((256, 3), np.uint8)
        if pm['ctable'] is None:
            lut[0] = (255, 255, 255)  # 1-bit BitMap: 0 white, 1 black
        else:
            for idx, (v, cr, cg, cb) in enumerate(pm['ctable']):
                lut[idx if pm.get('ctFlags', 0) & 0x8000 else v & 0xFF] = (cr, cg, cb)
        for y, row in enumerate(pm['rows']):
            bits = np.unpackbits(np.frombuffer(row, np.uint8))
            px = bits.reshape(-1, ps)
            px = (px * (1 << np.arange(ps - 1, -1, -1))).sum(1)[:w]
            if len(px) < w:
                px = np.pad(px, (0, w - len(px)))
            out[y, :, :3] = lut[px]
    elif ps == 16:
        for y, row in enumerate(pm['rows']):
            v = np.frombuffer(row[:w * 2].ljust(w * 2, b'\0'), '>u2').astype(np.uint32)
            for c, sh in enumerate((10, 5, 0)):
                x = (v >> sh) & 31
                out[y, :, c] = (x << 3) | (x >> 2)
    else:
        cc = pm.get('cmpCount', 3)
        for y, row in enumerate(pm['rows']):
            if pm.get('packType') == 4 or (pm.get('packType') == 0):
                planes = np.frombuffer(row[:cc * w].ljust(cc * w, b'\0'), np.uint8).reshape(cc, w)
                out[y, :, :3] = planes[cc - 3:].T
            else:
                px = np.frombuffer(row[:3 * w].ljust(3 * w, b'\0'), np.uint8).reshape(w, 3)
                out[y, :, :3] = px
    return out


def render(data):
    """Render a PICT to RGBA; untouched pixels stay transparent.

    Returns (image, notes) where notes lists opcodes that were not drawn.
    """
    frame = None
    img = None
    fg, bg = (0, 0, 0), (255, 255, 255)
    notes = set()
    origin = (0, 0)
    for op, p in ops(data):
        if op == 'frame':
            frame = p
            t, l, b, r = frame
            img = np.zeros((max(b - t, 1), max(r - l, 1), 4), np.uint8)
            continue
        if op == 0x1A:
            c = struct.unpack('>HHH', p); fg = tuple(x >> 8 for x in c)
        elif op == 0x1B:
            c = struct.unpack('>HHH', p); bg = tuple(x >> 8 for x in c)
        elif op == 0x0C:
            dh, dv = struct.unpack('>hh', p); origin = (origin[0] + dv, origin[1] + dh)
        elif op in (0x31, 0x32, 0x34):
            t, l, b, r = p
            col = bg if op == 0x32 else fg
            ft, fl = frame[0], frame[1]
            img[max(t - ft, 0):max(b - ft, 0), max(l - fl, 0):max(r - fl, 0)] = col + (255,)
            if op == 0x34:
                notes.add('fillRect drawn as solid foreground colour')
        elif isinstance(p, dict) and 'rows' in p:
            blit(img, frame, p)
        elif op in (0x00, 0x01, 0x03, 0x04, 0x05, 0x07, 0x08, 0x09, 0x0D, 0x0E, 0x0F,
                    0x11, 0x1E, 0xA0, 0xA1, 0x0C00, 0xFF, 0x2C, 0x1C, 0x1D, 0x1F, 0x02, 0x0A):
            pass
        else:
            notes.add('opcode %#06x not drawn' % op)
    return img, sorted(notes)


def blit(img, frame, pm):
    src = pixmap_rgba(pm)
    bt, bl = pm['bounds'][0], pm['bounds'][1]
    st, sl, sb, sr = pm['src']
    dt, dl, db, dr = pm['dst']
    s = src[max(st - bt, 0):sb - bt, max(sl - bl, 0):sr - bl]
    dh, dw = db - dt, dr - dl
    if s.shape[0] != dh or s.shape[1] != dw:
        if s.shape[0] == 0 or s.shape[1] == 0 or dh <= 0 or dw <= 0:
            return
        yi = np.arange(dh) * s.shape[0] // dh
        xi = np.arange(dw) * s.shape[1] // dw
        s = s[yi][:, xi]
    ft, fl, fb, fr = frame
    mask = np.ones(s.shape[:2], bool)
    if pm['mode'] & 0x3F == 36:  # transparent: background-coloured pixels skipped
        mask &= ~((s[..., 0] == 255) & (s[..., 1] == 255) & (s[..., 2] == 255))
    if pm['rgn'] is not None:
        rm = region_mask(pm['rgn'][0], pm['rgn'][1], (dt, dl, db, dr))
        mask &= rm
    y0, x0 = dt - ft, dl - fl
    ys0, xs0 = max(-y0, 0), max(-x0, 0)
    y1, x1 = min(dh, img.shape[0] - y0), min(dw, img.shape[1] - x0)
    if y1 <= ys0 or x1 <= xs0:
        return
    sub = img[y0 + ys0:y0 + y1, x0 + xs0:x0 + x1]
    m = mask[ys0:y1, xs0:x1]
    sub[m] = s[ys0:y1, xs0:x1][m]
