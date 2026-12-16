"""Decode Quilt Patchwork 'PICT' records: raw 8-bit frames described by 'frms'."""
import struct

import numpy as np


def clut_lut(data):
    """Return a (256, 3) uint8 array from a 'clut' resource."""
    flags, n = struct.unpack_from('>Hh', data, 4)
    lut = np.zeros((256, 3), np.uint8)
    for i in range(n + 1):
        v, r, g, b = struct.unpack_from('>HHHH', data, 8 + 8 * i)
        lut[i if flags & 0x8000 else v & 0xFF] = (r >> 8, g >> 8, b >> 8)
    return lut


def frame_rects(frms):
    return [struct.unpack_from('>4h', frms, i) for i in range(0, len(frms), 8)]


def decode_frames(frms, pict):
    """Split a pixel record into one index array per frame rect.

    All rects in one record share a width; rows are padded to a 16-byte
    multiple at least 4 bytes past the width, so the stride comes from the
    record length.
    """
    rects = frame_rects(frms)
    total_h = sum(b - t for t, l, b, r in rects)
    rb, rem = divmod(len(pict), total_h)
    w0 = rects[0][3] - rects[0][1]
    if rem or rb % 16 or not 4 <= rb - w0 <= 19:
        raise ValueError('unexpected stride %d for width %d' % (rb, w0))
    out = []
    p = 0
    for t, l, b, r in rects:
        w, h = r - l, b - t
        a = np.frombuffer(pict, np.uint8, rb * h, p).reshape(h, rb)[:, :w]
        out.append(a)
        p += rb * h
    if p != len(pict):
        raise ValueError('frame layout uses %d of %d bytes' % (p, len(pict)))
    return out


def to_rgba(idx, lut, transparent=None):
    rgba = np.empty(idx.shape + (4,), np.uint8)
    rgba[..., :3] = lut[idx]
    rgba[..., 3] = 255
    if transparent is not None:
        rgba[idx == transparent, 3] = 0
    return rgba
