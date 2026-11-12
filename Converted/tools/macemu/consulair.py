#!/usr/bin/env python3
"""Compile C with Consulair Mac C 5.02, in macemu, and compare the code with MacAPL.

  consulair.py compile FILE.c            compile; print errors; leave FILE.Rel in the work volume
  consulair.py compare FILE.c SEG START END
                                         compile, then compare the first function's code with
                                         MacAPL's CODE SEG bytes [START, END) (hex offsets)
  consulair.py compare-segment FILE.c SEG
                                         compile, then compare all of the object's code with
                                         the whole of CODE SEG, and check the linker-filled fields
  consulair.py compare-range FILE.c SEG START
                                         the same against CODE SEG from offset START (hex) on:
                                         for CODE 1, whose first $A04 bytes are Consulair's runtime

The work volume (Reconstructed/build/consulair/) gets what the compiler expects to find
around it: the compiler itself (its data fork holds the keyword table), the Consulair
headers in Includes/, and an Errors/ folder for the error file. The headers and the
compiler come from the Consulair disks ($CONSULAIR, default the Gato project's copy).

A compiled object (.Rel) encodes each instruction as literal words (42 hh ll) ended by
C2; a reference to a symbol or label is 03 <id> followed by 00 <opcode> <flag> (a whole
jsr/jmp/bsr the linker completes) or 51 <kind> (a 16-bit field, e.g. an A5 offset).
Those bytes are left to the linker, so the comparison treats them as wildcards.
"""
import os, re, shutil, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
CONSULAIR = os.environ.get('CONSULAIR', os.path.expanduser('~/Downloads/Gato/other-versions/mac/consulair/files'))
COMPILER = os.path.join(CONSULAIR, 'Mac C', 'C.bin')
WORK = os.environ.get('CONSULAIR_WORK', os.path.join(REPO, 'Reconstructed', 'build', 'consulair'))
RAW = os.path.join(REPO, 'Extracted', 'MacAPL', 'raw', 'CODE')

sys.path.insert(0, HERE)
import macemu


def setup(work=WORK):
    """the volume the compiler runs in"""
    inc = os.path.join(work, 'Includes')
    os.makedirs(inc, exist_ok=True)
    os.makedirs(os.path.join(work, 'Errors'), exist_ok=True)
    for d, _, files in os.walk(CONSULAIR):
        for f in files:
            if f.endswith('.h.data') or f.endswith('.H.data') or f.endswith('.D.data'):
                dst = os.path.join(inc, f[:-5])
                if not os.path.exists(dst):
                    shutil.copy(os.path.join(d, f), dst)
    # the reconstruction's shared headers (Reconstructed/consulair/include/), CR line
    # endings like the sources; copied every time, since they change. Their own
    # #includes are expanded in place: macemu's OpenWD ignores a working-directory
    # ioVRefNum, so the compiler can't open a header from inside a header in Includes/.
    own = os.path.join(REPO, 'Reconstructed', 'consulair', 'include')
    if os.path.isdir(own):
        def find(name):
            for d in (own, inc):
                for e in os.listdir(d):
                    if e.lower() == name.lower():
                        return os.path.join(d, e)
        def expand(path, stack):
            out = []
            for line in open(path, 'rb').read().replace(b'\r\n', b'\n').replace(b'\r', b'\n').split(b'\n'):
                m = re.match(rb'\s*#include\s*["<]([^">]+)[">]', line)
                sub = m and find(m.group(1).decode('mac_roman'))
                if sub and sub not in stack:
                    out.append(expand(sub, stack + [sub]))
                else:
                    out.append(line)
            return b'\n'.join(out)
        for f in os.listdir(own):
            if f.endswith('.h'):
                p = os.path.join(own, f)
                open(os.path.join(inc, f), 'wb').write(expand(p, [p]).replace(b'\n', b'\r'))
    if not os.path.exists(os.path.join(work, 'C')):
        _, t, c, data, rsrc = macemu.read_macbinary(COMPILER)
        open(os.path.join(work, 'C'), 'wb').write(data)
        open(os.path.join(work, 'C.rsrc'), 'wb').write(rsrc)
        v = macemu.Volume(work)
        v.meta[os.path.join(v.root, 'C')] = [t, c]
        v.save_meta()
    return work


def compile_c(path, work=WORK, defines=()):
    """compile a C file (host text, LF or CR); returns (Rel bytes or None, error text, stop
    reason). defines (also CONSULAIR_DEFINES, comma-separated) are #define'd before the
    first line; error line numbers then count from the first of them."""
    setup(work)
    name = os.path.basename(path)
    src = open(path, 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r')
    defines = list(defines) + [d for d in os.environ.get('CONSULAIR_DEFINES', '').split(',') if d]
    src = b''.join(b'#define %s\r' % d.replace('=', ' ', 1).encode() for d in defines) + src
    open(os.path.join(work, name), 'wb').write(src)
    base = name.rsplit('.', 1)[0]
    rel = os.path.join(work, base + '.Rel')
    if os.path.exists(rel):
        os.remove(rel)
    errdir = os.path.join(work, 'Errors')
    for f in os.listdir(errdir):
        os.remove(os.path.join(errdir, f))
    # each compile in its own process: Unicorn doesn't take many machines in one well
    code = ('import sys; sys.path.insert(0, %r); import macemu; m = macemu.Mac(%r, %r); '
            'm.launch([%r]); print(m.run())' % (HERE, COMPILER, work, name))
    r = subprocess.run([sys.executable, '-c', code], capture_output=True, text=True, timeout=600)
    why = (r.stdout + r.stderr).strip()[-400:]
    errs = ''.join(open(os.path.join(errdir, f), 'rb').read().decode('mac_roman') for f in os.listdir(errdir))
    return (open(rel, 'rb').read() if os.path.exists(rel) else None), errs.replace('\r', '\n'), why


def instructions(rel, start=None, refs=None):
    """the code of a compiled object: a list of instructions, each a list of byte values with
    None for the bytes the linker fills in; refs, if given, collects (offset, symbol, addend,
    kind) for every filled field.

    Items: 41-4F n literal bytes; 40 len literal bytes; C2 end of instruction; C0 end of
    code; C3 len name a source-file marker. 03 id(2) refers to symbol or label `id`; it is
    followed by 00 op(2) C7 (a whole jmp/jsr/bsr: the linker writes the addressing mode and
    the field), or by 00 addend(2) 82 (an addend), or by the instruction's literal bytes
    and fields. 16 addend(4) refers to the object's own static data. Fields: 51 (16 bits;
    the latest reference; one argument byte right after the reference), 55 (16 bits; the
    earlier of two references, as in move.l d16(a5),d16(a5)), 70 (a 16-bit branch
    displacement), 7F (an 8-bit one, in d8(PC,Xn)), D3 op (a short branch to the label).
    Records that start with 00 outside a reference are static-data initialisers (they go
    to the globals image, not into the code) and are skipped."""
    d = rel
    p = d.find(b'\x42\x4e\x56') if start is None else start
    ins, cur = [], []
    pending = []                 # references waiting for their fields: [symbol, addend]
    just_ref = False
    def here():
        return sum(len(i) for i in ins) + len(cur)
    def note(kind, r):
        if refs is not None:
            refs.append((here(), r[0], r[1], kind))
    while p < len(d):
        b = d[p]
        if b == 0xC2:
            ins.append(cur); cur = []; pending = []; just_ref = False; p += 1; continue
        if b == 0xC0:
            break
        if b == 0xC3:
            p += 2 + d[p + 1]; continue
        if 0x41 <= b <= 0x4F:
            k = b - 0x40; cur += list(d[p + 1:p + 1 + k]); p += 1 + k; just_ref = False; continue
        if b == 0x40:
            k = d[p + 1]; cur += list(d[p + 2:p + 2 + k]); p += 2 + k; just_ref = False; continue
        if b == 0x00 and not cur and not pending:              # a static-data initialiser
            q = d.find(b'\xc2', p)
            p = q + 1; continue
        if b == 0x03:
            r = [struct.unpack('>H', d[p + 1:p + 3])[0], 0]
            p += 3
            if d[p] == 0x00 and d[p + 3] == 0xC7:             # a whole jmp/jsr/bsr
                note('insn', r)
                cur += [d[p + 1], None, None, None]; p += 4
                just_ref = False
            elif d[p] == 0x00 and d[p + 3] == 0x82:           # an addend for its field
                r[1] = struct.unpack('>h', d[p + 1:p + 3])[0]; p += 4
                pending.append(r); just_ref = False
            else:
                pending.append(r); just_ref = True
            continue
        if b == 0x12:                                         # label minus table: 12 offset(4) 83, then the field
            if pending:
                pending[-1] = [pending[-1][0], ('table', struct.unpack('>I', d[p + 1:p + 5])[0])]
            p += 6; just_ref = False; continue
        if b == 0x16:                                         # the object's static data + addend
            pending.append(['static', struct.unpack('>i', d[p + 1:p + 5])[0]]); p += 5
            just_ref = True
            continue
        if b == 0x51:
            # a field straight after its reference belongs to it; a later one belongs to
            # the most recent reference that has no field yet (move.b g1+n(A5),g2(A5)
            # writes 03 g1 addend 82, opcode, 03 g2 51 xx, 51)
            r = pending[-1] if pending else [None, 0]
            if pending and not just_ref:
                free = [q for q in pending if len(q) == 2]
                if free:
                    r = free[-1]
            if pending and len(r) == 2:
                r.append('used')
            note('field16', r[:2])
            cur += [None, None]
            p += 2 if just_ref else 1
            just_ref = False; continue
        if b == 0x55:
            note('field16', pending[0] if pending else [None, 0])
            cur += [None, None]; p += 1; just_ref = False; continue
        if b == 0x70:
            note('disp16', pending[-1] if pending else [None, 0])
            cur += [None, None]; p += 1; just_ref = False; continue
        if b == 0x7F:
            note('disp8', pending[-1] if pending else [None, 0])
            cur += [None]; p += 1; just_ref = False; continue
        if b == 0xD3:
            note('disp8', pending[-1] if pending else [None, 0])
            cur += [d[p + 1], None]; p += 2; just_ref = False; continue
        raise ValueError('unknown .Rel tag %02X at %d' % (b, p))
    if cur:
        ins.append(cur)
    return ins


def code(rel, refs=None):
    """all of an object's code, in order, as one byte list (None: filled by the linker);
    refs, if given, collects (offset, symbol id, addend, kind) for each filled field"""
    i = rel.find(b'.ASM')
    return [x for ins in instructions(rel, i + 4, refs) for x in ins]


def symbols(rel):
    """the object's symbol table, {id: (name, value, flag)}: flag 2 a label (value: its
    offset in the object's code), 3 a static, 6 a defined function, 8 an external"""
    d = rel
    def chain(q):
        out = {}
        while q < len(d):
            n = d[q]
            if not 1 <= n <= 40 or q + 8 + n > len(d):
                return None
            nm = d[q + 1:q + 1 + n]
            if not all(c in b'#_$.@' or 48 <= c <= 57 or 65 <= c <= 90 or 97 <= c <= 122 for c in nm):
                return None
            sid, val, fl = struct.unpack('>HiB', d[q + 1 + n:q + 8 + n])
            out[sid] = (nm.decode('mac_roman'), val, fl)
            q += 8 + n
        return out if q == len(d) else None
    for q in range(max(0, d.rfind(b'\xc2\xc0') - 16), len(d)):
        c = chain(q)
        if c:
            return c
    return {}


def check_fills(refs, mac, labels=None):
    """MacAPL's bytes in the linker-filled fields must be consistent: one A5 offset per
    (symbol, addend), one jump-table entry per called symbol, and every PC-relative field
    pointing at the same place for the same label. With labels ({symbol id: offset in the
    object}, from symbols()), a PC-relative field must also land on its own label: a
    label used once has nothing else to disagree with. Returns a list of contradictions."""
    bad, seen = [], {}
    for off, sym, add, kind in refs:
        if kind == 'insn':
            op = struct.unpack('>H', mac[off:off + 2])[0]
            field = struct.unpack('>h', mac[off + 2:off + 4])[0]
            if op == 0x6100 or op & 0x3F == 0x3A:      # bsr, or any d16(PC) form (jsr, jmp, lea, pea ...)
                target = ('PC', off + 2 + field)
            elif op & 0x3F == 0x2D:                    # d16(A5): a jump-table entry or a global
                target = ('A5', field)
            else:
                bad.append('$%X: unexpected opcode %04X for symbol %d' % (off, op, sym)); continue
        elif kind == 'field16' and isinstance(add, tuple):   # a jump-table entry: label - table
            field = struct.unpack('>h', mac[off:off + 2])[0]
            if not 0 <= add[1] + field < len(mac):
                bad.append('$%X: table entry for label %d points outside the code' % (off, sym))
            continue
        elif kind == 'field16':
            field = struct.unpack('>h', mac[off:off + 2])[0]
            target = ('A5 or PC', field - add, off)    # A5 offset of the symbol (PC-relative needs the base)
            target = ('field', field - add)
        elif kind == 'disp16':
            target = ('PC', off + struct.unpack('>h', mac[off:off + 2])[0])
        else:
            target = ('d8', None)
            continue
        if labels and target[0] == 'PC' and isinstance(sym, int) and sym in labels \
                and target[1] != labels[sym] + (add if isinstance(add, int) else 0):
            bad.append('$%X: goes to $%X, but its label is at $%X' % (off, target[1], labels[sym] + add))
        key = (sym, add) if kind == 'field16' else sym
        if sym == 'static':
            continue                                   # static data: no symbol to agree with
        if key in seen and seen[key][0] != target and target[0] != 'PC':
            bad.append('$%X: symbol %d is %r here, %r at $%X' % (off, sym, target, seen[key][0], seen[key][1]))
        seen.setdefault(key, (target, off))
    return bad


def functions(rel):
    """each function's instructions, split at its link and ended by its rts"""
    out, p = [], 0
    while True:
        i = rel.find(b'\x42\x4e\x56', p)
        if i < 0:
            return out
        fn = []
        for ins in instructions(rel, i):
            fn.append(ins)
            if ins == [0x4E, 0x75]:
                break
        out.append(fn)
        p = i + 3


def compare(rel, seg, start, end, which=0):
    """(identical?, compiled bytes, MacAPL bytes) for function `which` of the object"""
    mac = open(os.path.join(RAW, '%d.bin' % seg), 'rb').read()[4:][start:end]
    mine = [x for ins in functions(rel)[which] for x in ins]
    same = len(mine) == len(mac) and all(a is None or a == b for a, b in zip(mine, mac))
    return same, mine, mac


def main():
    if len(sys.argv) >= 3 and sys.argv[1] == 'compile':
        rel, errs, why = compile_c(sys.argv[2])
        print(errs or '(no errors)')
        print('object:', '%d bytes' % len(rel) if rel else 'none', '-', why.splitlines()[-1] if why else '')
    elif len(sys.argv) == 6 and sys.argv[1] == 'compare':
        rel, errs, why = compile_c(sys.argv[2])
        if not rel:
            print(errs); sys.exit(1)
        seg, start, end = int(sys.argv[3]), int(sys.argv[4], 16), int(sys.argv[5], 16)
        same, mine, mac = compare(rel, seg, start, end)
        diff = [i for i, (a, b) in enumerate(zip(mine, mac)) if a is not None and a != b]
        fill = sum(1 for a in mine if a is None)
        print('%s: %d compiled bytes, %d of MacAPL\'s; %d filled by the linker; %s' % (
            'IDENTICAL' if same else 'DIFFERENT', len(mine), len(mac), fill,
            'differences at ' + ' '.join('%X' % i for i in diff[:20]) if diff else
            ('lengths differ' if len(mine) != len(mac) else 'no difference')))
        sys.exit(0 if same else 1)
    elif len(sys.argv) in (4, 5) and sys.argv[1] in ('compare-segment', 'compare-range'):
        rel, errs, why = compile_c(sys.argv[2])
        if not rel:
            print(errs); sys.exit(1)
        seg = int(sys.argv[3])
        mac = open(os.path.join(RAW, '%d.bin' % seg), 'rb').read()[4:]
        if sys.argv[1] == 'compare-range':          # the segment's code from START (hex) to its end
            mac = mac[int(sys.argv[4], 16):]
        refs = []
        mine = code(rel, refs)
        diff = [i for i, (a, b) in enumerate(zip(mine, mac)) if a is not None and a != b]
        labels = {i: v for i, (n, v, f) in symbols(rel).items() if f in (2, 6)}
        bad = check_fills(refs, mac, labels) if len(mine) == len(mac) else []
        same = len(mine) == len(mac) and not diff and not bad
        print('%s: %d compiled bytes, %d in CODE %d; %d filled by the linker (%d fields%s); %s' % (
            'IDENTICAL' if same else 'DIFFERENT', len(mine), len(mac), seg, sum(1 for a in mine if a is None),
            len(refs), ', consistent' if not bad else ', INCONSISTENT: ' + '; '.join(bad[:3]),
            'differences at ' + ' '.join('%X' % i for i in diff[:20]) if diff else
            ('lengths differ' if len(mine) != len(mac) else 'no difference')))
        sys.exit(0 if same else 1)
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
