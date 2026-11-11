import sys, struct
def parse(path):
    d = open(path + "/..namedfork/rsrc", "rb").read()
    doff, moff, dlen, mlen = struct.unpack(">IIII", d[:16])
    m = d[moff:moff+mlen]
    tloff, nloff = struct.unpack(">HH", m[24:28])
    tl = m[tloff:]
    n = struct.unpack(">h", tl[:2])[0] + 1
    out = []
    for i in range(n):
        t, cnt, roff = struct.unpack(">4sHH", tl[2+i*8:10+i*8])
        for j in range(cnt + 1):
            e = m[tloff+roff+j*12: tloff+roff+j*12+12]
            rid, noff, attr_off = struct.unpack(">hhI", e[:8])
            off = attr_off & 0xFFFFFF
            ln = struct.unpack(">I", d[doff+off:doff+off+4])[0]
            data = d[doff+off+4:doff+off+4+ln]
            name = ""
            if noff != -1:
                p = nloff + noff
                name = m[p+1:p+1+m[p]].decode("mac_roman")
            out.append((t.decode("mac_roman"), rid, name, data))
    return out
if __name__ == "__main__":
    for t, rid, name, data in parse(sys.argv[1]):
        print(f"{t!r:8} {rid:6} {len(data):7} {name}")
