"""Read a Macintosh resource fork: {(type, id): data}."""
import struct


def read(path):
    d = open(path, 'rb').read()
    do, mo, dl, ml = struct.unpack('>4L', d[:16])
    m = d[mo:mo + ml]
    tlo = struct.unpack('>H', m[24:26])[0]
    tl = m[tlo:]
    out = {}
    for i in range(struct.unpack('>H', tl[:2])[0] + 1):
        t, c, o = struct.unpack('>4sHH', tl[2 + 8 * i:10 + 8 * i])
        for j in range(c + 1):
            rid, no, a, off = struct.unpack('>hHB3s', tl[o + 12 * j:o + 12 * j + 8])
            off = int.from_bytes(off, 'big')
            ln = struct.unpack('>L', d[do + off:do + off + 4])[0]
            out[(t.decode('mac_roman'), rid)] = d[do + off + 4:do + off + 4 + ln]
    return out
