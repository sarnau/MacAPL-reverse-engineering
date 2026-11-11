import sys, struct, zlib
def png(path, w, h, px):  # px: list of rows of 0/1 (1=black)
    raw = b''.join(b'\0' + bytes(0 if v else 255 for v in row) for row in px)
    ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t+d) & 0xffffffff)
    open(path,'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 0, 0, 0, 0)) + ch(b'IDAT', zlib.compress(raw)) + ch(b'IEND', b''))
def unpackbits(src, i, n):
    out = bytearray()
    while len(out) < n:
        c = src[i]; i += 1
        if c < 128: out += src[i:i+c+1]; i += c+1
        elif c > 128: out += bytes([src[i]]) * (257-c); i += 1
    return bytes(out[:n]), i
def render(pic):
    top, left, bot, right = struct.unpack('>4h', pic[2:10])
    W, H = right-left, bot-top
    px = [[0]*W for _ in range(H)]
    i = 10; unknown = []
    assert pic[i:i+2] == b'\x11\x01'; i += 2
    while i < len(pic):
        op = pic[i]; i += 1
        if op == 0xFF: break
        elif op == 0x00: pass
        elif op == 0x01: i += struct.unpack('>H', pic[i:i+2])[0]
        elif op == 0xA0: i += 2
        elif op == 0xA1: i += 4 + struct.unpack('>H', pic[i+2:i+4])[0]
        elif op in (0x90, 0x98):
            rb = struct.unpack('>H', pic[i:i+2])[0]; i += 2
            bt, bl, bb, br = struct.unpack('>4h', pic[i:i+8]); i += 8
            st, sl, sb, sr = struct.unpack('>4h', pic[i:i+8]); i += 8
            dt, dl, db, dr = struct.unpack('>4h', pic[i:i+8]); i += 8
            i += 2  # mode
            rows = []
            for r in range(bb-bt):
                if op == 0x98 and rb >= 8:
                    n = pic[i] if rb <= 250 else struct.unpack('>H', pic[i:i+2])[0]
                    i += 1 if rb <= 250 else 2
                    row, _ = unpackbits(pic, i, rb); i += n
                else:
                    row = pic[i:i+rb]; i += rb
                rows.append(row)
            for y in range(sb-st):
                for x in range(sr-sl):
                    sy, sx = st-bt+y, sl-bl+x
                    if (rows[sy][sx>>3] >> (7-(sx&7))) & 1:
                        Y, X = dt-top+y, dl-left+x
                        if 0 <= Y < H and 0 <= X < W: px[Y][X] = 1
        else:
            unknown.append(hex(op)); break
    return W, H, px, unknown
if __name__ == '__main__':
    for f in sys.argv[1:]:
        pic = open(f,'rb').read()[512:]
        W, H, px, unk = render(pic)
        png(f.replace('.pict', '.png'), W, H, px)
        print(f, W, H, 'stopped at unsupported opcode' if unk else 'ok', unk)
