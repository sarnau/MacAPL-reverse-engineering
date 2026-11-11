import sys, struct, collections
TBL = " etnroaisdlhcfp"
def u16(d,p): return struct.unpack('>H',d[p:p+2])[0]
def s16(d,p): return struct.unpack('>h',d[p:p+2])[0]
def entries(d, ipos, n):
    for i in range(n):
        e = d[ipos+i*16: ipos+i*16+16]
        yield dict(i=i, h=s16(e,0), y=s16(e,2), status=e[8], pos=int.from_bytes(e[9:12],'big'), raw=e)
def read_text(d, pos, compressed):
    n = u16(d,pos); p = pos+2
    if not compressed:
        raw = d[p:p+n]; p += n + (n & 1)
    else:
        out = bytearray(); nib = []; q = p
        def nextnib():
            nonlocal q
            if not nib:
                b = d[q]; q += 1; nib.extend([b>>4, b&15])
            return nib.pop(0)
        while len(out) < n:
            c = nextnib()
            if c < 15: out.append(ord(TBL[c]))
            else: out.append((nextnib()<<4) | nextnib())
        raw = bytes(out); p = q + ((q-p) & 1)
    flen = u16(d,p); runs = [d[p+2+k:p+8+k] for k in range(0,flen,6)]
    runs = [(u16(r,0), r[2], r[3], u16(r,4)) for r in runs]
    return raw, runs
