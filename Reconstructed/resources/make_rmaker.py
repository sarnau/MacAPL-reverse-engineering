"""Write MacAPL's non-CODE resources as RMaker source: Reconstructed/resources/MacAPL.r.

    python3 Reconstructed/resources/make_rmaker.py [--check]

The input is MacAPL's resource fork (Extracted/MacAPL/MacAPL.rsrc). The output is the
source of record for build.py, which compiles it with Consulair's RMaker 2.0 (Apple's
Resource Compiler, Andy Hertzfeld 1984, updated by Bo3b Bernadette, 7/30/86) in macemu.

RMaker 2.0 knows ALRT BNDL CNTL DITL DLOG FREF MENU STR STR# WIND (and PROC, which reads
a code file); other types are 'TYPE xxxx = GNRL' with .I (16-bit integers), .L (32-bit),
.H (hex), .P (Pascal string) and .S (string without a length byte) fields. Each resource
is written in RMaker's own format where that gives MacAPL's bytes, and the generator
models the bytes RMaker will make from what it wrote (build.py checks the model against
RMaker's output). Where the native format cannot say MacAPL's bytes:

  MENU              GNRL (the menus keep the width, height and menuProc handle of a menu
                    that was used and saved again; RMaker's MENU writes zeros)
  WIND DLOG CNTL    native anyway, and different from MacAPL: RMaker looks the TYPE
  DITL STR STR#     line's types up in its table in the order DITL DLOG STR STR# WIND
                    CNTL GNRL ALRT MENU PROC FREF BNDL and the first entry matching
                    either type wins, so 'TYPE WIND = GNRL' is a native WIND. RMaker
                    writes TRUE Booleans as $FFFF (MacAPL: $0100), pads DITL texts with 0
                    (MacAPL: leftover bytes), gives a userItem no data, cannot put bytes
                    after a STR's string and adds two bytes to a CNTL
  names             a header line with TYPE in it (any case, anywhere) is a type
                    declaration, so STR 342 "NetType" is written without its name

Line rules found by running RMaker (README.md has the list): CR line ends (MacAPL.r is
kept with LF; build.py converts), a blank line ends a resource, a line starting with
'*' is a comment (also when an escape makes the '*'), \\XX is a hex byte, 'text++'
continues on the next line, .I takes -32767..32767 (several per line; others vanish
without an error), .L one value per line, an empty .P ends the resource (so it is .H 00).
"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools', 'macemu'))
import macemu
ORIG = os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc')
OUT = os.path.join(HERE, 'MacAPL.r')
OUTPUT_FILE = 'MacAPL.rsrc'          # the file RMaker writes (a Mac name)
ORDER = [b'SIZE', b'APLi', b'BNDL', b'FREF', b'ICN#', b'ICON', b'MENU', b'WIND', b'CNTL', b'DLOG',
         b'ALRT', b'DITL', b'STR ', b'STR#', b'FOND', b'FONT', b'LDEF', b'PACK']
ATTRS = [(0x40, 'sysheap'), (0x20, 'purgeable'), (0x10, 'locked'), (0x08, 'protected'), (0x04, 'preload')]
LINE = 200                            # longest string piece on one line ('++' continues)


class Unsayable(Exception):
    pass


# ---------------------------------------------------------------- text

def esc(b):
    """bytes -> RMaker string text; printable ASCII stays, the rest is \\XX"""
    out = []
    for x in b:
        out.append(chr(x) if 0x20 <= x < 0x7F and x != 0x5C else '\\%02X' % x)
    s = ''.join(out)
    if s.startswith('*'):
        raise Unsayable('starts with *: RMaker would take the line for a comment')
    if s.rstrip(' ').endswith('++'):
        raise Unsayable('ends with ++')
    return s


def split(s):
    """a long string as lines joined by RMaker's '++' (never inside an escape)"""
    lines = []
    while len(s) > LINE:
        k = LINE
        while '\\' in s[k - 2:k]:
            k -= 1
        lines.append(s[:k] + '++')
        s = s[k:]
    return lines + [s]


def hexlines(b, width=16):
    """hex, `width` bytes per line in groups of two"""
    h = b.hex().upper()
    out = []
    for i in range(0, len(h), width * 2):
        row = h[i:i + width * 2]
        out.append(' '.join(row[j:j + 4] for j in range(0, len(row), 4)))
    return out


# ---------------------------------------------------------------- GNRL fields

class G:
    """a GNRL resource body: a list of (kind, value) fields and the bytes they make"""
    def __init__(self):
        self.fields = []

    def I(self, *vs):
        for v in vs:
            if -32767 <= v <= 32767:
                self.fields.append(('I', v))
            else:
                self.H(struct.pack('>H', v & 0xFFFF))
        return self

    def L(self, *vs):
        for v in vs:
            self.fields.append(('L', v))
        return self

    def H(self, b, width=16):
        if b:
            self.fields.append(('H', (bytes(b), width)))
        return self

    def P(self, b):
        """a Pascal string; empty or unsayable ones as hex"""
        try:
            if not b:
                raise Unsayable('empty')
            esc(b)
            if b[:1] == b'.':
                pass                        # \2E at the start keeps it from looking like .P
            self.fields.append(('P', b))
        except Unsayable:
            self.H(bytes([len(b)]) + b)
        return self

    def S(self, b):
        try:
            if not b:
                return self
            esc(b)
            self.fields.append(('S', b))
        except Unsayable:
            self.H(b)
        return self

    def comment(self, text):
        self.fields.append(('*', text))
        return self

    def data(self):
        out = b''
        for k, v in self.fields:
            if k == 'I': out += struct.pack('>h', v)
            elif k == 'L': out += struct.pack('>I', v & 0xFFFFFFFF)
            elif k == 'H': out += v[0]
            elif k == 'P': out += bytes([len(v)]) + v
            elif k == 'S': out += v
        return out

    def lines(self):
        out, cur = [], None
        for k, v in self.fields:
            if k == '*':
                out.append('* ' + v); cur = None; continue
            if k != cur or k in 'PS':
                out.append('.' + k); cur = k
            if k == 'I':
                if out[-1] != '.I' and len(out[-1]) < 60:
                    out[-1] += ' %d' % v
                else:
                    out.append('%d' % v)
            elif k == 'L':
                out.append('%d' % (v if v < 0x80000000 else v - 0x100000000))
            elif k == 'H':
                out += hexlines(*v)
            else:
                s = esc(v)
                if s.startswith('.'):
                    s = '\\2E' + s[1:]
                out += split(s)
        return out


# ---------------------------------------------------------------- per type

def rect(d, p=0):
    return struct.unpack('>4h', d[p:p + 8])


def why_bools(d, n):
    """WIND, DLOG and CNTL: RMaker's TRUE Boolean is $FFFF"""
    have = ' '.join('$' + d[p:p + 2].hex().upper() for p in (10, 12)[:n])
    return 'RMaker writes a TRUE Boolean as $FFFF; MacAPL has %s (a Pascal Boolean byte and a zero)' % have


def why_wind(d): return why_bools(d, 2)
def why_dlog(d): return why_bools(d, 2)
def why_cntl(d): return why_bools(d, 1) + '; RMaker also adds two zero bytes after the title'


def why_str(d):
    return '%d bytes after the string' % (len(d) - 1 - d[0])


def menu_items(d):
    p = 14 + 1 + d[14]
    items = []
    while d[p]:
        t = d[p + 1:p + 1 + d[p]]
        p += 1 + d[p]
        items.append((t, d[p:p + 4]))
        p += 4
    return items, p


def g_menu(d):
    mid, w, h = struct.unpack('>3h', d[:6])
    g = G().comment('menuID, width, height (as computed when the menu was last used)').I(mid, w, h)
    g.comment('menuProc handle (a leftover of the running menu), enableFlags').H(d[6:10]).H(d[10:14])
    g.comment('title').P(d[15:15 + d[14]])
    items, p = menu_items(d)
    for t, f in items:
        g.comment('item: text; icon, key, mark, style').P(t).H(f)
    g.comment('end of items').H(d[p:])
    return g, 'width %d, height %d and menuProc $%s are a used menu\'s, where RMaker\'s MENU writes zeros' % (
        w, h, d[6:10].hex().upper())


def ditl_items(d):
    n = struct.unpack('>h', d[:2])[0] + 1
    p, items = 2, []
    for _ in range(n):
        t, l = d[p + 12], d[p + 13]
        body = d[p + 14:p + 14 + l]
        pad = d[p + 14 + l:p + 14 + l + (l & 1)]
        items.append((d[p:p + 4], rect(d, p + 4), t, body, pad))
        p += 14 + l + (l & 1)
    return items, d[p:]


DITL_KIND = {4: 'Button', 5: 'CheckBox', 6: 'RadioButton', 8: 'StaticText', 16: 'EditText',
             32: 'IconItem', 64: 'PicItem', 0: 'UserItem'}


def why_ditl(d):
    why = []
    for i, (hdl, r, t, body, pad) in enumerate(ditl_items(d)[0], 1):
        if pad not in (b'', b'\0'):
            why.append('[%d] pad byte $%02X' % (i, pad[0]))
        if t & 0x7F == 0 and body:
            why.append('[%d] userItem data $%s' % (i, body.hex().upper()))
    return 'RMaker pads odd texts with 0 and gives a userItem no data; MacAPL has ' + ', '.join(why)


def native_ditl(d):
    items, rest = ditl_items(d)
    if rest:
        raise Unsayable('trailing bytes')
    lines, model = ['%d' % len(items)], struct.pack('>h', len(items) - 1)
    for hdl, r, t, body, pad in items:
        kind = DITL_KIND.get(t & 0x7F)
        if kind is None or hdl != bytes(4):
            raise Unsayable('item type %d' % t)
        lines += ['%s %s' % (kind, 'Disabled' if t & 0x80 else 'Enabled'), '%d %d %d %d' % r]
        if t & 0x7F in (4, 5, 6, 8, 16):
            lines += split(esc(body)) if body else ['']
            data = body
        elif t & 0x7F in (32, 64):
            lines.append('%d' % struct.unpack('>h', body)[0])
            data = body
        else:
            data = b''
        model += hdl + struct.pack('>4h', *r) + bytes([t, len(data)]) + data + bytes(len(data) & 1)
        lines.append('')
    return lines[:-1], model


def vis(d, p, yes, no):
    return yes if d[p:p + 2] != b'\0\0' else no


def ffff(d, p):
    return b'\xff\xff' if d[p:p + 2] != b'\0\0' else b'\0\0'


def native_wind(d):
    title = d[19:19 + d[18]]
    lines = (split(esc(title)) if title else ['']) + ['%d %d %d %d' % rect(d),
             vis(d, 10, 'Visible', 'Invisible') + ' ' + vis(d, 12, 'GoAway', 'NoGoAway'),
             '%d' % struct.unpack('>h', d[8:10])[0], '%d' % struct.unpack('>i', d[14:18])[0]]
    return lines, d[:10] + ffff(d, 10) + ffff(d, 12) + d[14:19 + d[18]]


def native_dlog(d):
    title = d[21:21 + d[20]]
    lines = (split(esc(title)) if title else ['']) + ['%d %d %d %d' % rect(d),
             vis(d, 10, 'Visible', 'Invisible') + ' ' + vis(d, 12, 'GoAway', 'NoGoAway'),
             '%d' % struct.unpack('>h', d[8:10])[0], '%d' % struct.unpack('>i', d[14:18])[0],
             '%d' % struct.unpack('>h', d[18:20])[0]]
    return lines, d[:10] + ffff(d, 10) + ffff(d, 12) + d[14:21 + d[20]]


def native_cntl(d):
    title = d[23:23 + d[22]]
    value, mx, mn, proc = struct.unpack('>4h', d[8:10] + d[12:18])
    lines = (split(esc(title)) if title else ['']) + ['%d %d %d %d' % rect(d), vis(d, 10, 'Visible', 'Invisible'),
             '%d' % proc, '%d' % struct.unpack('>i', d[18:22])[0], '%d %d %d' % (mn, mx, value)]
    t = d[22:23 + d[22]]
    return lines, d[:10] + ffff(d, 10) + d[12:22] + t + bytes(2)    # RMaker's CNTL is 2 bytes longer


def native_alrt(d):
    r = rect(d)
    return ['%d %d %d %d' % r, '%d' % struct.unpack('>h', d[8:10])[0], d[10:12].hex().upper()], d[:12]


def native_str(d):
    s = d[1:1 + d[0]]
    return (split(esc(s)) if s else ['']), d[:1 + d[0]]


def native_strlist(d):
    n = struct.unpack('>h', d[:2])[0]
    p, lines = 2, ['%d' % n]
    for _ in range(n):
        s = d[p + 1:p + 1 + d[p]]
        lines += split(esc(s)) if s else ['']
        p += 1 + d[p]
    return lines, d[:p]


def native_fref(d):
    t, i, fn = d[:4], struct.unpack('>h', d[4:6])[0], d[7:7 + d[6]]
    return ['%s %d%s' % (t.decode('mac_roman'), i, ' ' + esc(fn) if fn else '')], d[:7 + d[6]]


def native_bndl(d):
    owner, oid, nt = d[:4], struct.unpack('>h', d[4:6])[0], struct.unpack('>h', d[6:8])[0] + 1
    lines = ['%s %d' % (owner.decode('mac_roman'), oid)]
    p = 8
    for _ in range(nt):
        t, n = d[p:p + 4], struct.unpack('>h', d[p + 4:p + 6])[0] + 1
        pairs = struct.unpack('>%dh' % (2 * n), d[p + 6:p + 6 + 4 * n])
        lines += [t.decode('mac_roman'), ' '.join('%d' % v for v in pairs)]
        p += 6 + 4 * n
    return lines, d[:p]


def g_size(d):
    return G().comment('flags, preferred size, minimum size').H(d[:2]).L(*struct.unpack('>2I', d[2:10])).H(d[10:]), None


def g_apli(d):
    g = G().comment("signature string; version (major, minor) and serial number as longs")
    g.P(d[1:1 + d[0]])
    p = 1 + d[0]
    while p + 4 <= len(d):
        g.L(struct.unpack('>I', d[p:p + 4])[0]); p += 4
    return g.H(d[p:]), None


def g_fond(d):
    g = G().comment('ffFlags').H(d[:2])
    g.comment('ffFamID ffFirstChar ffLastChar ffAscent ffDescent ffLeading ffWidMax').I(*struct.unpack('>7h', d[2:16]))
    g.comment('ffWTabOff ffKernOff ffStylOff').L(*struct.unpack('>3I', d[16:28]))
    g.comment('ffProperty (9 words), ffIntl (2 words), ffVersion').I(*struct.unpack('>12h', d[28:52]))
    n = struct.unpack('>h', d[52:54])[0] + 1
    g.comment('font association table: entries - 1; then size, style, FONT id each').I(n - 1)
    p = 54
    for _ in range(n):
        g.I(*struct.unpack('>3h', d[p:p + 6])); p += 6
    return g.H(d[p:]), None


def g_font(d):
    g = G()
    if not d:
        return g.comment('no data: the font family name resource'), None
    g.comment('fontType firstChar lastChar widMax kernMax nDescent fRectWidth fRectHeight')
    g.comment('owTLoc ascent descent leading rowWords')
    g.I(*struct.unpack('>13h', d[:26]))
    first, last, rowwords, fh = struct.unpack('>h', d[2:4])[0], struct.unpack('>h', d[4:6])[0], \
        struct.unpack('>h', d[24:26])[0], struct.unpack('>h', d[14:16])[0]
    strike = 26 + 2 * rowwords * fh
    g.comment('bit image: %d rows of %d bytes' % (fh, 2 * rowwords))
    for y in range(fh):
        g.H(d[26 + 2 * rowwords * y:26 + 2 * rowwords * (y + 1)], 32)
    nloc = last - first + 3
    g.comment('location table (%d words)' % nloc).H(d[strike:strike + 2 * nloc])
    g.comment('offset/width table and the rest').H(d[strike + 2 * nloc:])
    return g, None


def g_icon(d):
    return G().comment('32 rows of 32 bits').H(d, 4), None


def g_icnh(d):
    g = G().comment('icon: 32 rows of 32 bits').H(d[:128], 4)
    return g.comment('mask').H(d[128:], 4), None


def g_hex(d):
    return G().comment('%d bytes of 68000 code' % len(d)).H(d), None


NATIVE = {b'ALRT': native_alrt, b'DITL': native_ditl, b'STR ': native_str, b'STR#': native_strlist,
          b'FREF': native_fref, b'BNDL': native_bndl, b'WIND': native_wind, b'DLOG': native_dlog,
          b'CNTL': native_cntl}
# RMaker looks a TYPE line's two types up in its table DITL DLOG STR STR# WIND CNTL GNRL ALRT
# MENU PROC FREF BNDL, the first entry that matches either type wins: 'TYPE WIND = GNRL'
# is a native WIND, 'TYPE MENU = GNRL' a GNRL one. These six can only be native.
NATIVE_ONLY = {b'DITL', b'DLOG', b'STR ', b'STR#', b'WIND', b'CNTL'}
WHY = {b'WIND': why_wind, b'DLOG': why_dlog, b'CNTL': why_cntl, b'DITL': why_ditl, b'STR ': why_str}
GNRL = {b'MENU': g_menu, b'SIZE': g_size, b'APLi': g_apli, b'FOND': g_fond, b'FONT': g_font, b'ICON': g_icon,
        b'ICN#': g_icnh, b'LDEF': g_hex, b'PACK': g_hex}


def sayable_name(name):
    """RMaker takes any line with 'TYPE' in it (any case, anywhere: it searches the line)
    for a type declaration, so a resource named NetType cannot be written"""
    return name is None or b'TYPE' not in name.upper()


def head(t, rid, name, attrs):
    if name is not None and sayable_name(name):
        n = name.decode('mac_roman')
        if any(c in n for c in ',()\\') or n != n.strip() or not n.isprintable():
            raise ValueError('name %r' % n)
    else:
        n = ''
    return '%s,%d%s' % (n, rid, ' (%d)' % attrs if attrs else '')


def attr_note(attrs):
    return ' '.join(w for b, w in ATTRS if attrs & b) or 'no attributes'


def generate():
    res = macemu.parse_resource_fork(open(ORIG, 'rb').read())
    keys = sorted((k for k in res if k[0] != b'CODE'), key=lambda k: (ORDER.index(k[0]), k[1]))
    out = ['* MacAPL.r -- MacAPL 2.11\'s resources (everything but CODE), RMaker 2.0 source.',
           '* Written by Reconstructed/resources/make_rmaker.py from MacAPL\'s resource fork;',
           '* build.py compiles it with RMaker in macemu (LF line ends become CR there).',
           '* Native RMaker formats where they give MacAPL\'s bytes, GNRL fields elsewhere;',
           '* the comment above a GNRL resource of a type RMaker knows says why.',
           '', OUTPUT_FILE, 'RSRC????', '']
    report, cur = [], None
    for k in keys:
        t, rid = k
        attrs, name, d = res[k]
        how, lines, why, model = None, None, None, d
        if t in NATIVE:
            try:
                lines, model = NATIVE[t](d)
                how = 'native'
                if model != d:
                    if t not in NATIVE_ONLY:
                        raise Unsayable('bytes differ')
                    why = WHY[t](d)
                    how = 'native, differs'
            except Unsayable:
                lines, model = None, d
        if not sayable_name(name):
            why = (why + '; ' if why else '') + 'the name %s: RMaker would read a line with TYPE in it as a type declaration' % name.decode('mac_roman')
            how = how if how != 'native' else 'native, differs'
        if lines is None:
            g, why = GNRL.get(t, lambda d: (G().H(d), 'RMaker\'s format cannot say the bytes'))(d)
            assert g.data() == d, (t, rid)
            lines, how = g.lines(), 'GNRL'
        tline = 'TYPE %s%s' % (t.decode('mac_roman').rstrip(), ' = GNRL' if how == 'GNRL' else '')
        if tline != cur:
            out += ['', tline] if cur is not None else [tline]
            cur = tline
        note = ''
        if how == 'GNRL' and t in NATIVE:
            note = ': GNRL, as ' + why
        elif how == 'native, differs':
            note = ': MacAPL\'s bytes are not sayable in RMaker (%s)' % why
        out.append('* %s %d%s, %s%s' % (t.decode('mac_roman').strip(), rid,
                   ' "%s"' % name.decode('mac_roman') if name is not None else '', attr_note(attrs), note))
        out += [head(t, rid, name, attrs)] + lines + ['']
        report.append((t, rid, how, why, model))
    return '\n'.join(out) + '\n', report


def main():
    text, report = generate()
    open(OUT, 'w', encoding='ascii', newline='\n').write(text)
    if '--check' in sys.argv:
        for t, rid, how, why, model in report:
            print('%s %6d  %-6s %s' % (t.decode('mac_roman'), rid, how, why or ''))
    n = sum(1 for r in report if r[2].startswith('native'))
    x = sum(1 for r in report if r[2] == 'native, differs')
    print('wrote %s: %d resources, %d in RMaker formats (%d of them not exactly sayable), %d GNRL' % (
        OUT, len(report), n, x, len(report) - n))


if __name__ == '__main__':
    main()
