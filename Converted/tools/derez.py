#!/usr/bin/env python3
"""Decompile a classic Mac resource fork into Rez source (.r files), one file per
resource type, plus a top-level file that includes them all.

usage: derez.py <resource fork file> <outdir> [--notes INDEX.md] [--verify]

The templates are period ones (Inside Macintosh I-III, MPW Types.r of 1986),
written to <outdir>/Types1986.r. They differ from Retro68's System 7 era Types.r, which
adds an auto-position word to ALRT, DLOG and WIND. Types with no template here
FONT is written as annotated data (header, strike rows, per-character tables); the code resources CODE, LDEF and PACK are left out (see SKIP). Strings keep their bytes:
everything outside printable ASCII is a \\0xNN escape, and strings that use the
APL font get a comment showing them in APL characters.

--verify compiles <outdir>/<base>.r with Retro68's Rez and checks that every
resource (type, id, name, attributes, data) comes back byte for byte.
--notes takes a Markdown table with `TYPE` | id | name | bytes | contents columns
(Extracted/MacAPL/INDEX.md) and puts each resource's contents above it as a comment.
"""
import os, re, struct, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from aplmap import APL  # noqa: E402

REZ = os.path.expanduser('~/Retro68-build/toolchain/bin/Rez')

# not written: the code resources (CODE, LDEF 0, PACK 0) are in the disassembly and the reconstructed C
SKIP = {b'CODE', b'LDEF', b'PACK'}

ATTRS = [(0x40, 'sysheap'), (0x20, 'purgeable'), (0x10, 'locked'), (0x08, 'protected'), (0x04, 'preload')]


# ---------------------------------------------------------------- reading

def read_fork(data):
    """[(type, id, name or None, attrs, bytes)] in file order."""
    doff, moff, dlen, mlen = struct.unpack('>IIII', data[:16])
    m = data[moff:moff + mlen]
    tloff, nloff = struct.unpack('>HH', m[24:28])
    ntypes = struct.unpack('>h', m[tloff:tloff + 2])[0] + 1
    out = []
    for i in range(ntypes):
        t, cnt, roff = struct.unpack('>4sHH', m[tloff + 2 + i * 8:tloff + 10 + i * 8])
        for j in range(cnt + 1):
            e = m[tloff + roff + j * 12:tloff + roff + j * 12 + 12]
            rid, noff, aoff = struct.unpack('>hhI', e[:8])
            attrs, off = aoff >> 24, aoff & 0xFFFFFF
            ln = struct.unpack('>I', data[doff + off:doff + off + 4])[0]
            name = None
            if noff != -1:
                p = nloff + noff
                name = m[p + 1:p + 1 + m[p]]
            out.append((t, rid, name, attrs, data[doff + off + 4:doff + off + 4 + ln]))
    return out


# ---------------------------------------------------------------- Rez literals

def rstr(b):
    """A Rez string literal with the exact bytes."""
    out = []
    for x in b:
        if x == 0x22:
            out.append('\\"')
        elif x == 0x5C:
            out.append('\\\\')
        elif 0x20 <= x < 0x7F:
            out.append(chr(x))
        else:
            out.append('\\0x%02X' % x)
    return '"' + ''.join(out) + '"'


# Strings shown in the APL font (the session's error and message lists); every
# other string is drawn in the system font and is rendered as Mac Roman.
APL_FONT = False


def apl_note(b):
    """A comment showing the text when it has non-ASCII bytes: in APL characters for
    the APL-font lists, else in Mac Roman. CR is shown as a pilcrow."""
    if not any(x >= 0x80 for x in b):
        return ''
    if APL_FONT:
        s = ''.join(APL.get(x, bytes([x]).decode('mac_roman')) if x >= 0x20 else '¶' for x in b)
        return '  /* APL font: %s */' % s.replace('*/', '* /')
    s = ''.join('¶' if x == 0x0D else bytes([x]).decode('mac_roman') if x >= 0x20 else '·' for x in b)
    return '  /* %s */' % s.replace('*/', '* /')


def hexlines(b, indent='\t'):
    lines = []
    for i in range(0, len(b), 32):
        chunk = b[i:i + 32].hex().upper()
        words = ' '.join(chunk[k:k + 4] for k in range(0, len(chunk), 4))
        lines.append('%s$"%s"' % (indent, words))
    return '\n'.join(lines) if lines else indent + '$""'


def ostype(b):
    return "'" + b.decode('mac_roman').replace("'", "\\'") + "'"


class Bad(Exception):
    """The data doesn't fit the template exactly: fall back to hex."""


class R:
    """A cursor over resource data that fails loudly on anything unexpected."""
    def __init__(self, b):
        self.b, self.p = b, 0

    def take(self, n):
        if self.p + n > len(self.b):
            raise Bad('short')
        v = self.b[self.p:self.p + n]
        self.p += n
        return v

    def u8(self): return self.take(1)[0]
    def i16(self): return struct.unpack('>h', self.take(2))[0]
    def u16(self): return struct.unpack('>H', self.take(2))[0]
    def i32(self): return struct.unpack('>i', self.take(4))[0]
    def u32(self): return struct.unpack('>I', self.take(4))[0]

    def pstr(self):
        n = self.u8()
        return self.take(n)

    def rect(self):
        t, l, b, r = struct.unpack('>hhhh', self.take(8))
        return '{%d, %d, %d, %d}' % (t, l, b, r)

    def end(self):
        if self.p != len(self.b):
            raise Bad('%d bytes left over' % (len(self.b) - self.p))

    def align(self):
        if self.p & 1:
            if self.u8() != 0:
                raise Bad('non-zero pad')


def named(v, names):
    return names.get(v, str(v))


PROCS = {0: 'documentProc', 1: 'dBoxProc', 2: 'plainDBox', 3: 'altDBoxProc', 4: 'noGrowDocProc',
         8: 'zoomDocProc', 12: 'zoomNoGrow', 16: 'rDocProc'}


# ---------------------------------------------------------------- formatters
# Each returns the text between the braces, or raises Bad.

def f_str(b):
    r = R(b); s = r.pstr(); r.end()
    return '\t%s%s' % (rstr(s), apl_note(s))


def f_strl(b):
    r = R(b); n = r.u16(); items = []
    for i in range(n):
        s = r.pstr()
        items.append('\t\t/* [%d] */ %s%s' % (i + 1, rstr(s), apl_note(s)))
    r.end()
    return '\t{\n' + ',\n'.join(items) + '\n\t}'


def f_wind(b, dlog=False):
    r = R(b)
    rect = r.rect(); proc = r.i16(); vis = r.u8()
    if r.u8(): raise Bad('fill')
    goaway = r.u8()
    if r.u8(): raise Bad('fill')
    refcon = r.u32()
    items = r.i16() if dlog else None
    title = r.pstr()
    r.end()
    if vis > 1 or goaway > 1: raise Bad('flag byte')
    f = ['\t%s,' % rect, '\t%s,' % named(proc, PROCS), '\t%s,' % ('visible' if vis else 'invisible'),
         '\t%s,' % ('goAway' if goaway else 'noGoAway'), '\t$%08X,' % refcon]
    if dlog:
        f.append('\t%d,  /* DITL */' % items)
    f.append('\t%s%s' % (rstr(title), apl_note(title)))
    return '\n'.join(f)


def f_alrt(b):
    r = R(b); rect = r.rect(); items = r.i16(); stages = r.u16(); r.end()
    st = []
    for k in range(4):                                  # stage 4 first: the high nibble
        nib = (stages >> (12 - 4 * k)) & 0xF
        st.append('%s, %s, %s' % ('Cancel' if nib & 8 else 'OK', 'visible' if nib & 4 else 'invisible',
                                  ['silent', 'sound1', 'sound2', 'sound3'][nib & 3]))
    return '\t%s,\n\t%d,  /* DITL */\n\t{\t/* stages 4, 3, 2, 1 */\n%s\n\t}' % (
        rect, items, ',\n'.join('\t\t' + s for s in st))


DITL_KINDS = {0: 'userItem', 4: 'button', 5: 'checkBox', 6: 'radioButton', 7: 'control',
              8: 'staticText', 16: 'editText', 32: 'iconItem', 64: 'picItem'}


def f_ditl(b):
    r = R(b); n = r.i16() + 1; items = []
    for i in range(n):
        if r.u32() != 0: raise Bad('item handle')
        rect = r.rect(); kind = r.u8(); ln = r.u8()
        en = 'disabled' if kind & 0x80 else 'enabled'
        k = kind & 0x7F
        if k not in DITL_KINDS: raise Bad('item kind %d' % k)
        data = r.take(ln)
        r.align()
        if k == 0:
            if ln: raise Bad('user item data')
            body = '%s, UserItem { %s }' % (rect, en)
        elif k in (7, 32, 64):
            if ln != 2: raise Bad('id length')
            body = '%s, %s { %s, %d }' % (rect, {7: 'Control', 32: 'Icon', 64: 'Picture'}[k], en,
                                          struct.unpack('>h', data)[0])
        else:
            body = '%s, %s { %s, %s }%s' % (rect, {4: 'Button', 5: 'CheckBox', 6: 'RadioButton', 8: 'StaticText',
                                             16: 'EditText'}[k], en, rstr(data), apl_note(data))
        items.append('\t\t/* [%d] */ %s' % (i + 1, body))
    r.end()
    return '\t{\n' + ',\n'.join(items) + '\n\t}'


def f_menu(b):
    r = R(b)
    mid = r.i16(); w = r.i16(); h = r.i16(); proc = r.i16(); ph = r.u16()
    flags = r.u32(); title = r.pstr(); items = []
    while True:
        s = r.pstr()
        if not s:
            break
        icon, key, mark, style = r.u8(), r.u8(), r.u8(), r.u8()
        items.append((s, icon, key, mark, style))
    r.end()
    lines = ['\t%d,' % mid, '\t%d, %d,  /* width, height (as last computed when saved) */' % (w, h),
             '\t%s,' % ('textMenuProc' if proc == 0 else str(proc)),
             '\t$%04X,  /* low word of the menuProc handle placeholder */' % ph,
             '\t%s,  /* items 1-31 (item n is bit n-1 from the right)%s */' % (
                 'allEnabled' if flags >> 1 == 0x7FFFFFFF else '0b' + format(flags >> 1, '031b'),
                 '' if flags >> 1 == 0x7FFFFFFF else '; disabled: ' + ', '.join(
                     str(n) for n in range(1, len(items) + 1) if not flags & (1 << n))),
             '\t%s,' % ('enabled' if flags & 1 else 'disabled'),
             '\t%s,' % ('apple' if title == b'\x14' else rstr(title) + apl_note(title))]
    out = []
    for i, (s, icon, key, mark, style) in enumerate(items):
        out.append('\t\t/* [%d] */ %s, %s, %s, %s, %s%s' % (
            i + 1, rstr(s), 'noIcon' if icon == 0 else str(icon),
            'noKey' if key == 0 else rstr(bytes([key])), 'noMark' if mark == 0 else rstr(bytes([mark])),
            'plain' if style == 0 else str(style), '' if flags & (1 << (i + 1)) else '  /* disabled */'))
        if apl_note(s):
            out[-1] += apl_note(s)
    return '\n'.join(lines) + '\n\t{\n' + ',\n'.join(out) + '\n\t}'


def f_cntl(b):
    r = R(b)
    rect = r.rect(); val = r.i16(); vis = r.u8()
    if r.u8(): raise Bad('fill')
    mx = r.i16(); mn = r.i16(); proc = r.i16(); refcon = r.u32(); title = r.pstr(); r.end()
    if vis > 1: raise Bad('visible byte')
    return '\t%s,\n\t%d,  /* value */\n\t%s,\n\t%d,  /* max */\n\t%d,  /* min */\n\t%d,  /* procID */\n\t$%08X,\n\t%s' % (
        rect, val, 'visible' if vis else 'invisible', mx, mn, proc, refcon, rstr(title))


def f_size(b):
    r = R(b); flags = r.u16(); pref = r.u32(); mn = r.u32(); r.end()
    return '\t$%04X,  /* flags */\n\t%d,  /* preferred size */\n\t%d  /* minimum size */' % (flags, pref, mn)


def f_fref(b):
    r = R(b); t = r.take(4); icon = r.i16(); name = r.pstr(); r.end()
    return '\t%s,\n\t%d,  /* local icon id */\n\t%s' % (ostype(t), icon, rstr(name))


def f_bndl(b):
    r = R(b); sig = r.take(4); vers = r.i16(); nt = r.i16() + 1; types = []
    for _ in range(nt):
        t = r.take(4); nm = r.i16() + 1
        maps = ['%d, %d' % (r.i16(), r.i16()) for _ in range(nm)]
        types.append('\t\t%s, { %s }' % (ostype(t), ', '.join(maps)))
    r.end()
    return '\t%s,\n\t%d,\n\t{\n%s\n\t}' % (ostype(sig), vers, ',\n'.join(types))


def f_icon(b):
    if len(b) != 128: raise Bad('icon size')
    return hexlines(b)


def f_icnl(b):
    if len(b) % 128: raise Bad('icon list size')
    parts = ['\t\t/* %s */\n%s' % ('icon' if i == 0 else 'mask' if i == 1 else '[%d]' % i,
                                   hexlines(b[i * 128:(i + 1) * 128], '\t\t'))
             for i in range(len(b) // 128)]
    return '\t{\n' + ',\n'.join(parts) + '\n\t}'


def f_apli(b):
    r = R(b); s = r.pstr(); a, c, d = r.i32(), r.i32(), r.i32(); r.end()
    return '\t%s,\n\t%d, %d,  /* version */\n\t%d  /* serial number */' % (rstr(s), a, c, d)


# ---- annotated raw data, for resources a template can't reproduce exactly
# (non-zero padding, trailing bytes): exact hex and text, one commented line per field

def raw_line(parts, note=''):
    out = []
    for kind, v in parts:
        if kind == 'h':
            if v:
                h = v.hex().upper()
                out.append('$"%s"' % ' '.join(h[k:k + 4] for k in range(0, len(h), 4)))
        else:
            out.append(rstr(v))
    return '\t' + ' '.join(out) + ('  /* %s */' % note.replace('*/', '* /') if note else '')


def raw_ditl(b):
    r = R(b); n = r.i16() + 1
    lines = [raw_line([('h', b[:2])], '%d items' % n)]
    for i in range(n):
        start = r.p
        r.u32(); rect = r.rect(); kind = r.u8(); ln = r.u8(); data = r.take(ln)
        k = kind & 0x7F
        pad = r.take(1) if r.p & 1 else b''
        what = DITL_KINDS.get(k, 'kind %d' % k)
        note = '[%d] %s %s%s' % (i + 1, what, rect, ', disabled' if kind & 0x80 else '')
        if pad and pad != b'\0':
            note += ', pad byte $%02X' % pad[0]
        if k in (4, 5, 6, 8, 16):
            parts = [('h', b[start:start + 14]), ('s', data), ('h', pad)]
            if apl_note(data):
                note += ': ' + apl_note(data)[5:-3]
        else:
            parts = [('h', b[start:r.p])]
            if k in (7, 32, 64) and ln == 2:
                note += ' id %d' % struct.unpack('>h', data)[0]
            elif ln:
                note += ', %d data bytes' % ln
        lines.append(raw_line(parts, note))
    if r.p != len(b):
        lines.append(raw_line([('h', b[r.p:])], 'trailing bytes'))
    return '\n'.join(lines)


def raw_str(b):
    n = b[0]
    return raw_line([('h', b[:1]), ('s', b[1:1 + n])], 'length %d' % n) + '\n' + \
        raw_line([('h', b[1 + n:])], '%d bytes after the string' % (len(b) - 1 - n))


FONT_HDR = ['fontType', 'firstChar', 'lastChar', 'widMax', 'kernMax', 'nDescent', 'fRectWidth',
            'chHeight', 'owTLoc', 'ascent', 'descent', 'leading', 'rowWords']


def raw_font(b, apl=False):
    """A FONT record (Inside Macintosh I-227): the header field by field, the strike
    one pixel row per line, then the location and offset/width tables per character."""
    if len(b) < 26:
        raise Bad('short font')
    h = struct.unpack('>13h', b[:26])
    f = dict(zip(FONT_HDR, h))
    n = f['lastChar'] - f['firstChar'] + 3          # characters, the missing symbol, the end entry
    rowBytes = f['rowWords'] * 2
    strike = rowBytes * f['chHeight']
    loc = 26 + strike
    ow = loc + 2 * n
    wid = ow + 2 * n                                # optional tables (Inside Macintosh IV-35)
    hasWid, hasHt = bool(f['fontType'] & 2), bool(f['fontType'] & 1)
    ht = wid + (2 * n if hasWid else 0)
    if ht + (2 * n if hasHt else 0) != len(b) or 16 + 2 * f['owTLoc'] != ow:
        raise Bad('font layout')
    lines = [raw_line([('h', b[2 * i:2 * i + 2])], '%s %d' % (FONT_HDR[i], h[i]) if i else
                      'fontType $%04X' % (h[0] & 0xFFFF)) for i in range(13)]
    for r in range(f['chHeight']):
        row = b[26 + r * rowBytes:26 + (r + 1) * rowBytes]
        lines.append('\t/* strike row %d */\n%s' % (r, hexlines(row)))

    def name(i):
        c = f['firstChar'] + i
        if i == n - 2:
            return 'missing symbol'
        if i == n - 1:
            return 'end'
        ch = APL.get(c) if apl and c in APL else (bytes([c]).decode('mac_roman') if c >= 0x20 else None)
        return '$%02X%s' % (c, " '%s'" % ch if ch and ch not in "\x7f" else '')
    for i in range(n):
        v = struct.unpack('>h', b[loc + 2 * i:loc + 2 * i + 2])[0]
        lines.append(raw_line([('h', b[loc + 2 * i:loc + 2 * i + 2])], 'locTable %s: bit %d' % (name(i), v)))
    for i in range(n):
        o, w = b[ow + 2 * i], b[ow + 2 * i + 1]
        lines.append(raw_line([('h', b[ow + 2 * i:ow + 2 * i + 2])],
                              'owTable %s: %s' % (name(i), 'none' if o == 0xFF and w == 0xFF else 'offset %d, width %d' % (o, w))))
    if hasWid:
        for i in range(n):
            v = struct.unpack('>H', b[wid + 2 * i:wid + 2 * i + 2])[0]
            lines.append(raw_line([('h', b[wid + 2 * i:wid + 2 * i + 2])], 'width table %s: %.4g' % (name(i), v / 256)))
    if hasHt:
        for i in range(n):
            a, c = b[ht + 2 * i], b[ht + 2 * i + 1]
            lines.append(raw_line([('h', b[ht + 2 * i:ht + 2 * i + 2])], 'height table %s: first row %d, %d rows' % (name(i), a, c)))
    return '\n'.join(lines)


RAW = {b'DITL': raw_ditl, b'STR ': raw_str, b'FONT': raw_font}


def f_fond(b):
    r = R(b)
    v = [r.u16()] + [r.i16() for _ in range(7)] + [r.i32() for _ in range(3)]
    prop = [r.i16() for _ in range(9)]; intl = [r.i16() for _ in range(2)]; vers = r.i16()
    na = r.i16() + 1
    assoc = ['\t\t%d, %d, %d' % (r.i16(), r.i16(), r.i16()) for _ in range(na)]
    r.end()
    if any(v[8:11]):
        raise Bad('FOND with tables')
    names = ['ffFlags', 'ffFamID', 'ffFirstChar', 'ffLastChar', 'ffAscent', 'ffDescent', 'ffLeading', 'ffWidMax']
    out = ['\t$%04X,  /* ffFlags */' % v[0]] + ['\t%d,  /* %s */' % (v[i], names[i]) for i in range(1, 8)]
    out.append('\t0, 0, 0,  /* no width, kerning or style tables */')
    out.append('\t{ %s },  /* ffProperty */' % ', '.join(map(str, prop)))
    out.append('\t{ %s },  /* ffIntl */' % ', '.join(map(str, intl)))
    out.append('\t%d,  /* ffVersion */' % vers)
    out.append('\t{\t/* size, style, FONT id */\n%s\n\t}' % ',\n'.join(assoc))
    return '\n'.join(out)


FORMATTERS = {
    b'STR ': f_str, b'STR#': f_strl, b'WIND': f_wind, b'DLOG': lambda b: f_wind(b, True),
    b'ALRT': f_alrt, b'DITL': f_ditl, b'MENU': f_menu, b'CNTL': f_cntl, b'SIZE': f_size,
    b'FREF': f_fref, b'BNDL': f_bndl, b'ICON': f_icon, b'ICN#': f_icnl, b'APLi': f_apli, b'FOND': f_fond,
}

TYPES_R = r'''/* Types1986.r - resource templates as of 1986 (Inside Macintosh I-III, MPW Types.r).
 * Written by Converted/tools/derez.py. These are the original formats: ALRT, DLOG
 * and WIND have no auto-position word, and SIZE is the 10-byte MultiFinder 1.0 form. */

type 'STR '  { pstring; };
type 'STR#'  { integer = $$CountOf(strings); array strings { pstring; }; };
type 'APLi'  {                 /* MacAPL's signature resource, read by quad-VERSION */
	pstring;                       /* owner string */
	longint; longint;              /* version */
	longint;                       /* serial number */
};

type 'WIND' {
	rect;
	integer documentProc, dBoxProc, plainDBox, altDBoxProc, noGrowDocProc,
		zoomDocProc = 8, zoomNoGrow = 12, rDocProc = 16;
	byte invisible, visible;
	fill byte;
	byte noGoAway, goAway;
	fill byte;
	unsigned hex longint;          /* refCon */
	pstring;                       /* title */
};

type 'DLOG' {
	rect;
	integer documentProc, dBoxProc, plainDBox, altDBoxProc, noGrowDocProc,
		zoomDocProc = 8, zoomNoGrow = 12, rDocProc = 16;
	byte invisible, visible;
	fill byte;
	byte noGoAway, goAway;
	fill byte;
	unsigned hex longint;          /* refCon */
	integer;                       /* DITL id */
	pstring;                       /* title */
};

type 'ALRT' {
	rect;
	integer;                       /* DITL id */
	array [4] {                    /* stages 4, 3, 2, 1 (high nibble first) */
		boolean OK, Cancel;
		boolean invisible, visible;
		unsigned bitstring[2] silent, sound1, sound2, sound3;
	};
};

type 'DITL' {
	integer = $$CountOf(items) - 1;
	array items {
		fill long;                 /* handle placeholder */
		rect;
		switch {
		case UserItem:
			boolean enabled, disabled;
			key bitstring[7] = 0;
			fill byte;
		case Button:
			boolean enabled, disabled;
			key bitstring[7] = 4;
			pstring;
		case CheckBox:
			boolean enabled, disabled;
			key bitstring[7] = 5;
			pstring;
		case RadioButton:
			boolean enabled, disabled;
			key bitstring[7] = 6;
			pstring;
		case Control:
			boolean enabled, disabled;
			key bitstring[7] = 7;
			byte = 2;
			integer;
		case StaticText:
			boolean enabled, disabled;
			key bitstring[7] = 8;
			pstring;
		case EditText:
			boolean enabled, disabled;
			key bitstring[7] = 16;
			pstring;
		case Icon:
			boolean enabled, disabled;
			key bitstring[7] = 32;
			byte = 2;
			integer;
		case Picture:
			boolean enabled, disabled;
			key bitstring[7] = 64;
			byte = 2;
			integer;
		};
		align word;
	};
};

type 'MENU' {
	integer;                       /* menu id */
	integer; integer;              /* width, height: recomputed by the Menu Manager */
	integer textMenuProc = 0;      /* with the next word: the menuProc handle placeholder */
	unsigned hex integer;
	unsigned hex bitstring[31] allEnabled = 0x7FFFFFFF;
	boolean disabled, enabled;     /* the menu title */
	pstring apple = "\0x14";
	array {
		pstring;
		byte noIcon;
		char noKey = "\0x00";
		char noMark = "\0x00", check = "\0x12";
		byte plain;
	};
	byte = 0;
};

type 'CNTL' {
	rect;
	integer;                       /* value */
	byte invisible, visible;
	fill byte;
	integer;                       /* max */
	integer;                       /* min */
	integer pushButProc, checkBoxProc, radioButProc, scrollBarProc = 16;
	unsigned hex longint;          /* refCon */
	pstring;                       /* title */
};

type 'SIZE' {
	unsigned hex integer;          /* flags */
	unsigned longint;              /* preferred size */
	unsigned longint;              /* minimum size */
};

type 'FREF' { literal longint; integer; pstring; };

type 'BNDL' {
	literal longint;               /* signature */
	integer;                       /* version */
	integer = $$CountOf(types) - 1;
	array types {
		literal longint;
		integer = $$CountOf(maps) - 1;
		array maps { integer; integer; };   /* local id, resource id */
	};
};

type 'FOND' {                  /* font family (Inside Macintosh IV-36) */
	unsigned hex integer;          /* ffFlags */
	integer;                       /* ffFamID */
	integer; integer;              /* ffFirstChar, ffLastChar */
	integer; integer; integer;     /* ffAscent, ffDescent, ffLeading */
	integer;                       /* ffWidMax */
	longint; longint; longint;     /* ffWTabOff, ffKernOff, ffStylOff (0: no tables) */
	array [9] { integer; };        /* ffProperty */
	array [2] { integer; };        /* ffIntl */
	integer;                       /* ffVersion */
	integer = $$CountOf(assoc) - 1;
	array assoc { integer; integer; integer; };   /* size, style, FONT id */
};

type 'ICON' { hex string[128]; };
type 'ICN#' { array { hex string[128]; }; };
'''


# ---------------------------------------------------------------- writing

def header(t, rid, name, attrs):
    parts = ['%d' % rid]
    if name is not None:
        parts.append(rstr(name))
    parts += [w for bit, w in ATTRS if attrs & bit]
    return '(%s)' % ', '.join(parts)


def fname(t):
    return t.decode('mac_roman').strip().replace('/', '_') or 'TYPE'


def comment_for(t, rid, data, notes):
    n = notes.get((t, rid))
    return ('/* %s */\n' % n) if n else ''


def write(res, outdir, base, notes, force_hex=frozenset()):
    os.makedirs(outdir, exist_ok=True)
    open(os.path.join(outdir, 'Types1986.r'), 'w').write(TYPES_R)
    by_type = {}
    for r in res:
        by_type.setdefault(r[0], []).append(r)
    files = []
    fallback = []
    for t in sorted(by_type):
        code = False
        out = ['/* %s resources of %s, decompiled by Converted/tools/derez.py.%s */' % (
                   t.decode('mac_roman'), base,
                   '\n * 68000 code, as hex: the annotated disassembly is in ../disasm/, and C source\n'
                   ' * reconstructed from it in Reconstructed/ at the top of the repository.' if code else ''),
               '#include "Types1986.r"', '']
        global APL_FONT
        APL_FONT = t == b'STR#'
        for (tt, rid, name, attrs, data) in sorted(by_type[t], key=lambda r: r[1]):
            fmt = FORMATTERS.get(t)
            body = None
            if fmt and (t, rid) not in force_hex:
                try:
                    body = fmt(data)
                except Bad as e:
                    fallback.append('%s %d (%s)' % (t.decode('mac_roman'), rid, e))
            out.append(comment_for(t, rid, data, notes) + ('resource %s %s {' % (ostype(t), header(t, rid, name, attrs))
                       if body is not None else 'data %s %s {' % (ostype(t), header(t, rid, name, attrs))))
            if body is None and t in RAW:
                try:
                    body_raw = RAW[t](data, rid // 128 == 242) if t == b'FONT' else RAW[t](data)
                except Bad:
                    body_raw = None
                out[-1] = out[-1]  # header already says data
                out.append(body_raw if body_raw is not None else hexlines(data))
            else:
                out.append(body if body is not None else hexlines(data))
            out.append('};\n')
        fn = fname(t) + '.r'
        open(os.path.join(outdir, fn), 'w').write('\n'.join(out))
        files.append(fn)
    top = ['/* %s.r - every resource of %s as Rez source (Converted/tools/derez.py).' % (base, base),
           ' * Compile with: Rez -o %s.rsrc %s.r */' % (base, base), '']
    top += ['#include "%s"' % f for f in files]
    open(os.path.join(outdir, base + '.r'), 'w').write('\n'.join(top) + '\n')
    return files, fallback


def verify(res, outdir, base):
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, 'out.rsrc')
        p = subprocess.run([REZ, '-I', outdir, '-o', out, os.path.join(outdir, base + '.r')],
                           capture_output=True, text=True, cwd=outdir)
        if p.returncode:
            print(p.stdout, p.stderr)
            raise SystemExit('Rez failed')
        got = read_fork(open(out, 'rb').read()) if os.path.getsize(out) else read_fork(open(out + '/..namedfork/rsrc', 'rb').read())
    want = {(r[0], r[1]): r for r in res}
    have = {(r[0], r[1]): r for r in got}
    bad = []
    for k, w in want.items():
        h = have.get(k)
        if h is None:
            bad.append((k, 'missing'))
        elif h[2:] != w[2:]:
            why = 'data' if h[4] != w[4] else 'name' if h[2] != w[2] else 'attrs %02X/%02X' % (h[3], w[3])
            bad.append((k, why))
    extra = set(have) - set(want)
    return bad, extra


def main():
    src, outdir = sys.argv[1], sys.argv[2]
    data = open(src, 'rb').read()
    res = [r for r in read_fork(data) if r[0] not in SKIP]
    base = os.path.splitext(os.path.basename(src))[0]
    notes = {}
    if '--notes' in sys.argv:
        for l in open(sys.argv[sys.argv.index('--notes') + 1]):
            m = re.match(r'\| `(.{4})` \| (-?\d+) \|[^|]*\|[^|]*\| ([^|]*?) \|', l)
            if m and m.group(3).strip():
                notes[(m.group(1).encode('mac_roman'), int(m.group(2)))] = m.group(3).strip()
    files, fallback = write(res, outdir, base, notes)
    print('%d resources, %d files' % (len(res), len(files)))
    for f in fallback:
        print('  hex (does not fit the template):', f)
    if '--verify' in sys.argv:
        bad, extra = verify(res, outdir, base)
        if bad:
            # templates that don't reproduce a resource exactly: write those as hex
            write(res, outdir, base, notes, force_hex=frozenset(k for k, _ in bad))
            for k, why in bad:
                print('  hex (template mismatch: %s): %s %d' % (why, k[0].decode('mac_roman'), k[1]))
            bad, extra = verify(res, outdir, base)
        print('verify:', 'OK, all %d resources identical' % len(res) if not bad and not extra else (bad, extra))


if __name__ == '__main__':
    main()
