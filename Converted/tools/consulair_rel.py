"""Minimal reader for Consulair Mac C 5.x .Rel library files.
Yields code sections as byte patterns (None = linker-filled byte) plus symbols."""
import re, sys, collections
HDR = re.compile(rb'([\x02-\x30])([_A-Za-z][_A-Za-z0-9]*)(..)(..)(\x9b...)[\x81\x00](...)', re.S)
def sections(d):
    out = []
    for m in HDR.finditer(d):
        n = m.group(1)[0]
        if len(m.group(2)) != n: continue
        p = m.end(); pat = []; unk = collections.Counter(); ok = True
        while p < len(d):
            b = d[p]
            if b == 0xC0: p += 1; break
            if b == 0xC2:
                if d[p+1] == 0xC0: p += 2; break
                p += 1; continue
            if b == 0xC3: p += 2 + d[p+1]; continue           # source file marker
            if b == 0x40:                                      # literal block, length byte
                k = d[p+1]; pat += list(d[p+2:p+2+k]); p += 2 + k; continue
            if b == 0x7F: pat += [None]; p += 1; continue             # 8-bit indexed displacement
            if 0x41 <= b <= 0x4F:                              # n literal bytes
                k = b - 0x40; pat += list(d[p+1:p+1+k]); p += 1 + k; continue
            if b == 0x03: p += 3; continue                     # reference to symbol id
            if b == 0xD3: pat += [d[p+1], None]; p += 2; continue   # opcode + 8-bit disp
            if b == 0x00: pat += [None]*4; p += 4; continue           # linker-chosen insn + operand (jsr/lea to symbol)
            if b == 0x51: pat += [None]*2; p += 2; continue           # A5-relative offset
            if b == 0x70: pat += [None, None]; p += 1; continue      # 16-bit disp/addr
            if b == 0x71: pat += [None]*4; p += 1; continue          # 32-bit (guess)
            unk[hex(b)] += 1; ok = False; break
        # symbol table: [flag] len name id(2) value(4) ... (flag precedes next entry)
        size = int.from_bytes(d[p+2:p+6], 'big') if ok else None
        syms = []; q = p + 10
        while q < len(d) - 7:
            n2 = d[q]
            name = d[q+1:q+1+n2]
            if n2 == 0 or not re.fullmatch(rb'[#_A-Za-z0-9@$.]+', name): break
            sid = int.from_bytes(d[q+1+n2:q+3+n2], 'big'); val = int.from_bytes(d[q+3+n2:q+7+n2], 'big')
            flag = d[q+7+n2]
            syms.append((name.decode(), sid, val, flag)); q += 8 + n2
        out.append(dict(name=m.group(2).decode(), pos=m.start(), pat=pat, ok=ok and size == len(pat), size=size, unk=unk, syms=syms))
    return out
if __name__ == '__main__':
    d = open(sys.argv[1], 'rb').read()
    S = sections(d); bad = collections.Counter()
    for s in S:
        bad.update(s['unk'])
        print(f"{s['name']:28s} {len(s['pat']):5d}/{s['size']} bytes ok={s['ok']} xdef={[x[0] for x in s['syms'] if x[3]==6][:6]}")
    print('unknown tags', bad)
