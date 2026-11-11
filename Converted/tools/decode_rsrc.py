import sys, os, struct, json, zlib
sys.path.insert(0, sys.argv[1]); from rsrc import parse
src, out = sys.argv[2], sys.argv[3]
os.makedirs(out, exist_ok=True)
mr = lambda b: b.decode('mac_roman')
def pstr(b, i): n = b[i]; return mr(b[i+1:i+1+n]), i+1+n
def rect(b, i): return list(struct.unpack('>4h', b[i:i+8]))
def png(path, w, h, rgba):
    raw = b''.join(b'\0' + bytes(rgba[y*w*4:(y+1)*w*4]) for y in range(h))
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t+d) & 0xffffffff)
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw)) + ch(b'IEND', b''))
def bits_to_rgba(bits, w, h, rowbytes, mask=None, scale=1):
    px = bytearray()
    for y in range(h*scale):
        for x in range(w*scale):
            yy, xx = y//scale, x//scale
            on = (bits[yy*rowbytes + xx//8] >> (7 - xx%8)) & 1
            a = 255 if mask is None else 255*((mask[yy*rowbytes + xx//8] >> (7 - xx%8)) & 1)
            v = 0 if on else 255
            px += bytes([v, v, v, a])
    return px
DITL_TYPES = {0:'userItem',4:'button',5:'checkBox',6:'radioButton',7:'control',8:'staticText',16:'editText',32:'icon',64:'picture'}
def dec(t, rid, name, d):
    if t == 'STR ': return pstr(d, 0)[0]
    if t == 'APLi': return pstr(d, 0)[0]
    if t == 'STR#':
        n = struct.unpack('>H', d[:2])[0]; i = 2; L = []
        for _ in range(n): s, i = pstr(d, i); L.append(s)
        return L
    if t == 'SIZE':
        f, pref, mn = struct.unpack('>HII', d)
        return dict(flags=hex(f), preferredSize=pref, minimumSize=mn)
    if t == 'MENU':
        mid, w, h, proc, _, en = struct.unpack('>hhhhhI', d[:14]); title, i = pstr(d, 14)
        if title == '\x14': title = ''  # apple menu
        items = []
        while d[i]:
            s, i = pstr(d, i); icon, key, mark, style = d[i:i+4]; i += 4
            items.append(dict(text=s, key=chr(key) if key else '', icon=icon, mark=mark, style=style))
        return dict(id=mid, title=title, enableFlags=hex(en), items=items)
    if t == 'DITL':
        n = struct.unpack('>h', d[:2])[0] + 1; i = 2; items = []
        for _ in range(n):
            r = rect(d, i+4); ty = d[i+12]; ln = d[i+13]; data = d[i+14:i+14+ln]
            it = dict(type=DITL_TYPES.get(ty & 0x7f, ty & 0x7f), enabled=not ty & 0x80, rect=r)
            it['text' if (ty & 0x7f) in (4,5,6,8,16) else 'data'] = mr(data) if (ty & 0x7f) in (4,5,6,8,16) else (struct.unpack('>h', data)[0] if ln == 2 else data.hex())
            items.append(it); i += 14 + ln + (ln & 1)
        return items
    if t == 'DLOG':
        r = rect(d, 0); proc, vis, goaway, ref, items = struct.unpack('>hBxBxih', d[8:20]); title = pstr(d, 20)[0]
        return dict(rect=r, procID=proc, visible=bool(vis), goAway=bool(goaway), refCon=ref, itemsID=items, title=title)
    if t == 'ALRT':
        return dict(rect=rect(d, 0), itemsID=struct.unpack('>h', d[8:10])[0], stages=hex(struct.unpack('>H', d[10:12])[0]))
    if t == 'WIND':
        r = rect(d, 0); proc, vis, goaway, ref = struct.unpack('>hBxBxi', d[8:18]); title = pstr(d, 18)[0]
        return dict(rect=r, procID=proc, visible=bool(vis), goAway=bool(goaway), refCon=ref, title=title)
    if t == 'CNTL':
        r = rect(d, 0); val, vis, mx, mn, proc, ref = struct.unpack('>hBxhhhi', d[8:22]); title = pstr(d, 22)[0]
        return dict(rect=r, value=val, visible=bool(vis), max=mx, min=mn, procID=proc, refCon=ref, title=title)
    if t == 'FREF':
        ft, lid = struct.unpack('>4sh', d[:6]); return dict(fileType=mr(ft), localIconID=lid, name=pstr(d, 6)[0])
    if t == 'BNDL':
        sig, sid, nt = struct.unpack('>4shh', d[:8]); i = 8; types = {}
        for _ in range(nt + 1):
            ty, cnt = struct.unpack('>4sh', d[i:i+6]); i += 6
            types[mr(ty)] = [dict(localID=a, resID=b) for a, b in (struct.unpack('>hh', d[i+k*4:i+k*4+4]) for k in range(cnt + 1))]
            i += 4 * (cnt + 1)
        return dict(signature=mr(sig), signatureResID=sid, types=types)
    if t == 'FOND':
        flags, fid, first, last, asc, desc, lead, wmax, wo, ko, so = struct.unpack('>hhhhhhhhiii', d[:28])
        n = struct.unpack('>h', d[52:54])[0] + 1
        assoc = [dict(size=a, style=b, fontResID=c) for a, b, c in (struct.unpack('>hhh', d[54+k*6:60+k*6]) for k in range(n))]
        return dict(familyID=fid, firstChar=first, lastChar=last, fontAssoc=assoc)
    if t == 'CODE':
        if rid == 0:
            above, below, jtlen, jtoff = struct.unpack('>IIII', d[:16])
            ents = []
            for k in range(jtlen // 8):
                off, push, seg, trap = struct.unpack('>HHHH', d[16+k*8:24+k*8])
                ents.append(dict(entry=k, segment=seg, offset=hex(off)))
            return dict(aboveA5=above, belowA5=below, jumpTableSize=jtlen, jumpTableOffset=jtoff, entries=ents)
        first, n = struct.unpack('>HH', d[:4])
        return dict(firstJumpTableEntryOffset=first, jumpTableEntries=n, codeBytes=len(d) - 4)
    return None
def font_sheet(d, path):
    (ft, first, last, wmax, kmax, nd, fw, fh, owt, asc, desc, lead, rw) = struct.unpack('>13h', d[:26])
    bits = d[26:26 + rw*2*fh]
    locs = struct.unpack('>%dH' % (last-first+3), d[26+rw*2*fh: 26+rw*2*fh + 2*(last-first+3)])
    # sheet: 16 columns per row, cell = (fw+4) x (fh+4), drawn 3x
    cw, chh, sc = max(fw, 8) + 4, fh + 4, 3
    rows = (last - first + 16) // 16
    W, H = 16*cw*sc, rows*chh*sc
    px = bytearray([255]*W*H*4)
    for c in range(first, last+1):
        a, b = locs[c-first], locs[c-first+1]
        cx, cy = ((c-first) % 16)*cw, ((c-first)//16)*chh
        for y in range(fh):
            row = int.from_bytes(bits[y*rw*2:(y+1)*rw*2], 'big')
            for x in range(a, b):
                if (row >> (rw*16 - 1 - x)) & 1:
                    for dy in range(sc):
                        for dx in range(sc):
                            p = ((cy+2+y)*sc+dy)*W + (cx+2+x-a)*sc+dx
                            px[p*4:p*4+3] = b'\0\0\0'
    png(path, W, H, px)
    return dict(firstChar=first, lastChar=last, widMax=wmax, fRectHeight=fh, ascent=asc, descent=desc, leading=lead)
index = []; decoded = {}
for t, rid, name, d in parse(src):
    tt = t.replace(' ', '_').replace('#', '_hash')
    base = f'{rid}' + (f'_{name}' if name else '')
    rawf = f'raw/{tt}/{base}.bin'
    info = None
    if t == 'ICON' and len(d) == 128:
        os.makedirs(f'{out}/images', exist_ok=True)
        png(f'{out}/images/ICON_{base}.png', 128, 128, bits_to_rgba(d, 32, 32, 4, scale=4)); info = 'images/ICON_%s.png' % base
    elif t == 'ICN#' and len(d) == 256:
        os.makedirs(f'{out}/images', exist_ok=True)
        png(f'{out}/images/ICNhash_{base}.png', 128, 128, bits_to_rgba(d[:128], 32, 32, 4, mask=d[128:], scale=4)); info = 'images/ICNhash_%s.png' % base
    elif t == 'FONT' and len(d) > 26:
        os.makedirs(f'{out}/images', exist_ok=True)
        meta = font_sheet(d, f'{out}/images/FONT_{rid}.png')
        fam, size = rid >> 7, rid & 0x7f
        meta.update(family=fam, pointSize=size); decoded[f'FONT {rid}'] = meta; info = f'images/FONT_{rid}.png'
    else:
        v = dec(t, rid, name, d)
        if v is not None: decoded[f'{t.strip()} {rid}' + (f' "{name}"' if name else '')] = v
    index.append((t, rid, name, len(d), rawf, info))
json.dump(decoded, open(f'{out}/decoded.json', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
json.dump(index, open(f'{out}/.index.json', 'w'), ensure_ascii=False)
print(len(decoded), 'decoded;', sum(1 for x in index if x[5]), 'images')
