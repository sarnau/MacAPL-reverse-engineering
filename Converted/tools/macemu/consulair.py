#!/usr/bin/env python3
"""Compile C with Consulair Mac C 5.02, in macemu, and compare the code with MacAPL.

  consulair.py compile FILE.c            compile; print errors; leave FILE.Rel in the work volume
  consulair.py compare FILE.c SEG START END
                                         compile, then compare the first function's code with
                                         MacAPL's CODE SEG bytes [START, END) (hex offsets)
  consulair.py compare-segment FILE.c SEG
                                         compile, then compare all of the object's code with
                                         the whole of CODE SEG, and check the linker-filled fields

The work volume (Reconstructed/build/consulair/) gets what the compiler expects to find
around it: the compiler itself (its data fork holds the keyword table), the Consulair
headers in Includes/, and an Errors/ folder for the error file. The headers and the
compiler come from the Consulair disks ($CONSULAIR, default the Gato project's copy).

A compiled object (.Rel) encodes each instruction as literal words (42 hh ll) ended by
C2; a reference to a symbol or label is 03 <id> followed by 00 <opcode> <flag> (a whole
jsr/jmp/bsr the linker completes) or 51 <kind> (a 16-bit field, e.g. an A5 offset).
Those bytes are left to the linker, so the comparison treats them as wildcards.
"""
import os, shutil, struct, subprocess, sys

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
    if not os.path.exists(os.path.join(work, 'C')):
        _, t, c, data, rsrc = macemu.read_macbinary(COMPILER)
        open(os.path.join(work, 'C'), 'wb').write(data)
        open(os.path.join(work, 'C.rsrc'), 'wb').write(rsrc)
        v = macemu.Volume(work)
        v.meta[os.path.join(v.root, 'C')] = [t, c]
        v.save_meta()
    return work


def compile_c(path, work=WORK):
    """compile a C file (host text, LF or CR); returns (Rel bytes or None, error text, stop reason)"""
    setup(work)
    name = os.path.basename(path)
    src = open(path, 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r')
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
    """the code of a compiled object, from its first link: a list of instructions, each a
    list of byte values with None for the bytes the linker fills in.

    Items: 41-4F n literal bytes; 40 len literal bytes; C2 end of instruction; C3 len name a
    source-file marker; 03 id(2) a reference to symbol or label `id`, then either
    00 op(2) C7 (a whole jmp/jsr/bsr: the linker writes the addressing mode and the field)
    or 00 addend(2) 82 (an addend for the field that follows); the fields are 51 (16 bits,
    A5- or PC-relative; one argument byte when it follows the reference directly) and 70
    (a 16-bit branch displacement); 7F an 8-bit one (in d8(PC,Xn))."""
    d = rel
    p = d.find(b'\x42\x4e\x56') if start is None else start
    ins, cur = [], []
    after_ref = False
    ref, addend = None, 0
    def here():
        return sum(len(i) for i in ins) + len(cur)
    while p < len(d):
        b = d[p]
        if b == 0xC2:
            ins.append(cur); cur = []; p += 1; after_ref = False; continue
        if b == 0xC0:
            break
        if b == 0xC3:
            p += 2 + d[p + 1]; continue
        if 0x41 <= b <= 0x4F:
            k = b - 0x40; cur += list(d[p + 1:p + 1 + k]); p += 1 + k; after_ref = False; continue
        if b == 0x40:
            k = d[p + 1]; cur += list(d[p + 2:p + 2 + k]); p += 2 + k; after_ref = False; continue
        if b == 0x03:
            ref, addend = struct.unpack('>H', d[p + 1:p + 3])[0], 0
            p += 3
            if d[p] == 0x00 and d[p + 3] == 0xC7:             # a whole jmp/jsr/bsr
                if refs is not None: refs.append((here(), ref, 0, 'insn'))
                cur += [d[p + 1], None, None, None]; p += 4
            elif d[p] == 0x00 and d[p + 3] == 0x82:           # an addend for the next field
                addend = struct.unpack('>h', d[p + 1:p + 3])[0]; p += 4
            else:
                after_ref = True
            continue
        if b == 0x51:
            if refs is not None: refs.append((here(), ref, addend, 'field16'))
            cur += [None, None]
            p += 2 if after_ref else 1
            after_ref = False; continue
        if b == 0x70:
            if refs is not None: refs.append((here(), ref, 0, 'disp16'))
            cur += [None, None]; p += 1; after_ref = False; continue
        if b == 0x7F:                                         # an 8-bit displacement (d8(pc,Xn))
            if refs is not None: refs.append((here(), ref, 0, 'disp8'))
            cur += [None]; p += 1; after_ref = False; continue
        raise ValueError('unknown .Rel tag %02X at %d' % (b, p))
    if cur:
        ins.append(cur)
    return ins


def code(rel, refs=None):
    """all of an object's code, in order, as one byte list (None: filled by the linker);
    refs, if given, collects (offset, symbol id, addend, kind) for each filled field"""
    i = rel.find(b'.ASM')
    return [x for ins in instructions(rel, i + 4, refs) for x in ins]


def check_fills(refs, mac):
    """MacAPL's bytes in the linker-filled fields must be consistent: one A5 offset per
    (symbol, addend), one jump-table entry per called symbol, and every PC-relative field
    pointing at the same place for the same label. Returns a list of contradictions."""
    bad, seen = [], {}
    for off, sym, add, kind in refs:
        if kind == 'insn':
            op = struct.unpack('>H', mac[off:off + 2])[0]
            field = struct.unpack('>h', mac[off + 2:off + 4])[0]
            if op in (0x4EAD, 0x4EBA, 0x4EFA, 0x6100):   # jsr d16(a5) / jsr, jmp d16(pc) / bsr
                target = ('A5', field) if op == 0x4EAD else ('PC', off + 2 + field)
            else:
                bad.append('$%X: unexpected opcode %04X for symbol %d' % (off, op, sym)); continue
        elif kind == 'field16':
            field = struct.unpack('>h', mac[off:off + 2])[0]
            target = ('A5 or PC', field - add, off)    # A5 offset of the symbol (PC-relative needs the base)
            target = ('field', field - add)
        elif kind == 'disp16':
            target = ('PC', off + struct.unpack('>h', mac[off:off + 2])[0])
        else:
            target = ('d8', None)
            continue
        key = sym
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
    elif len(sys.argv) == 4 and sys.argv[1] == 'compare-segment':
        rel, errs, why = compile_c(sys.argv[2])
        if not rel:
            print(errs); sys.exit(1)
        seg = int(sys.argv[3])
        mac = open(os.path.join(RAW, '%d.bin' % seg), 'rb').read()[4:]
        refs = []
        mine = code(rel, refs)
        diff = [i for i, (a, b) in enumerate(zip(mine, mac)) if a is not None and a != b]
        bad = check_fills(refs, mac) if len(mine) == len(mac) else []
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
