"""Module/symbol-table reader for Consulair 5.x .Rel (REL1) and library (LIB1) files."""
import re, struct, sys
NAME = re.compile(rb'[\x20-\x7e]+')

def _syms(p, q, end):
    out = []
    while q < end:
        n = p[q]
        name = p[q+1:q+1+n]
        if n == 0 or q + 8 + n > end or not NAME.fullmatch(name):
            return None
        sid, val, flag = struct.unpack('>HiB', p[q+1+n:q+8+n])
        out.append((name.decode('mac_roman'), sid, val, flag)); q += 8 + n
    return out if q == end else None

def modules(path):
    """[(module name, [(symbol, id, value, flag), ...])] in file order"""
    d = open(path, 'rb').read()
    assert d[:4] in (b'REL1', b'LIB1'), d[:4]
    p, out = 4, []
    while p + 6 <= len(d):
        typ, ln = struct.unpack('>HI', d[p:p+6])
        body = d[p+6:p+6+ln]
        if typ == 2:
            name = body[1:1+body[0]].decode('mac_roman')
            syms = None
            for i in [m.start() for m in re.finditer(b'\xc0', body)]:
                s = _syms(body, i + 11, len(body))
                if s is not None:
                    syms = s; break
            assert syms is not None, name
            out.append((name, syms))
        p += 6 + ln
    return out

if __name__ == '__main__':
    for n, s in modules(sys.argv[1]):
        print(n, [(a, b, f) for a, b, c, f in s])
