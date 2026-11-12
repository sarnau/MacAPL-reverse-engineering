#!/usr/bin/env python3
"""Rebuild the library code of MacAPL's CODE 9 and CODE 12 with Consulair Mac C 5.02
(compiler + built-in assembler, run in macemu) and compare it, function by function,
with MacAPL's segments.

  build.py                 compile/assemble Glue.c and PrLink.Asm and compare each with its
                           whole segment (CODE 9, CODE 12); link them with the Consulair
                           Linker and compare the linked segments; then match every function
                           of the Consulair disks' own sources (SOURCES) against CODE 9 and 12.
                           Exit status 1 if a reconstruction or the link doesn't match.
  build.py FILE [SEG]      compile/assemble one file (.c or .Asm) and match its functions
                           against CODE SEG (default 9) - for experiments
  build.py -v FILE SEG [START]
                           the same, plus a word-by-word listing of the object against the
                           segment from offset START (hex) on

Work volume: $CONSULAIR_WORK (default Reconstructed/build/consulair-lib). The script puts
the Consulair headers both in Includes/ and at the top of the volume (a quoted #include is
looked up next to the source only), and marks the assembler symbol dumps (MacTraps.D,
SysEqu.D, ToolEqu.D, ...) as type PSYM: the assembler reads a .D file as a symbol dump
only with that type, otherwise as text (and fails on every line).

Consulair's sources are read from the Consulair disks ($CONSULAIR, default the Gato
project's copy); they are not copied into this folder.
"""
import os, shutil, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'Converted', 'tools', 'macemu'))
os.environ.setdefault('CONSULAIR_WORK', os.path.join(REPO, 'Reconstructed', 'build', 'consulair-lib'))
import consulair, macemu                                   # noqa: E402

DISKS = consulair.CONSULAIR
EX1 = os.path.join(DISKS, 'Examples I')
TK = os.path.join(DISKS, 'Mac C Toolkit')
RAW = consulair.RAW

# (source, origin) - the original files, as they are on the Consulair disks, and this
# folder's reconstructions of the modules that are not on them
SOURCES = [
    (os.path.join(TK, 'stdfile.c.data'), 'Mac C 5.0 Standard Library'),
    (os.path.join(EX1, 'Packages.Asm.data'), 'IMLib, 8/31/85, modified 10/18/85'),
    (os.path.join(EX1, 'ToolUtils.c.data'), 'IMLib, 9/3/85'),
    (os.path.join(EX1, 'TECalls.c.data'), 'IMLib, 7/6/85, modified 10/18/85'),
    (os.path.join(EX1, 'LibList.c.data'), 'List Manager glue 1.0, 4/16/86'),
]

# this folder's reconstructions of the two segments, from MacAPL's bytes
RECONSTRUCTIONS = [
    (os.path.join(HERE, 'Glue.c'), 9),
    (os.path.join(HERE, 'PrLink.Asm'), 12),
]


def setup(work):
    consulair.setup(work)
    v = macemu.Volume(work)
    inc = os.path.join(work, 'Includes')
    for f in os.listdir(inc):
        p = os.path.join(inc, f)
        if f.upper().endswith('.D') and open(p, 'rb').read(1) != b';':
            v.meta[p] = [b'PSYM', b'ASM ']             # an assembler symbol dump
        elif f.lower().endswith('.h') and not os.path.exists(os.path.join(work, f)):
            shutil.copy(p, os.path.join(work, f))     # for #include "x.h"
    if not os.path.exists(os.path.join(work, 'Link.rsrc')):
        _, t, c, data, rsrc = macemu.read_macbinary(os.path.join(DISKS, 'Mac C', 'Link.bin'))
        open(os.path.join(work, 'Link'), 'wb').write(data)
        open(os.path.join(work, 'Link.rsrc'), 'wb').write(rsrc)
        v.meta[os.path.join(v.root, 'Link')] = [t, c]
    v.save_meta()


def build(src, work):
    """compile or assemble src (host path; .data = a data fork from the disks)"""
    name = os.path.basename(src)
    if name.endswith('.data'):
        name = name[:-5]
    tmp = os.path.join(work, '.src')
    os.makedirs(tmp, exist_ok=True)
    path = os.path.join(tmp, name)
    shutil.copy(src, path)
    rel, errs, why = consulair.compile_c(path, work)
    if rel is None or errs.strip():
        sys.exit('%s: %s\n%s' % (name, why, errs))
    return name, rel


def modules(rel):
    """the modules of a .Rel: [(module name, code bytes (None = linker-filled), refs,
    {symbol id: name}, [(name, offset, flag)] of the code symbols: 06 exported, 02 local)]"""
    out, p = [], 4
    while p + 6 <= len(rel) and rel[p:p + 2] == b'\x00\x02':
        n = struct.unpack('>I', rel[p + 2:p + 6])[0]
        m = rel[p + 6:p + 6 + n]
        p += 6 + n
        k = m[0]
        mname = m[1:1 + k].decode('mac_roman')
        start = 1 + k + 12                             # id(2), 0000006F, flags(2), size(4)
        refs = []
        code = [x for ins in consulair.instructions(m, start, refs) for x in ins]
        # the trailer: C0, id(2), code size(4), 0(4), then the symbols: len name id(2) value(4) flag
        tail = struct.pack('>I', len(code)) + b'\0\0\0\0'
        q = start
        while True:
            q = m.index(b'\xc0', q)
            if m[q + 3:q + 11] == tail:
                break
            q += 1
        q += 11
        names, defs = {}, []
        while q < len(m):
            k = m[q]
            nm = m[q + 1:q + 1 + k].decode('mac_roman')
            sid, val = struct.unpack('>HI', m[q + 1 + k:q + 7 + k])
            flag = m[q + 7 + k]
            names[sid] = nm
            if flag in (0x06, 0x02) and val < len(code) + 1:
                defs.append((nm, val, flag))
            q += 8 + k
        out.append((mname, code, refs, names, defs))
    return out


def functions(rel):
    """[(module, function name, code)] split at the module's exported symbols"""
    out = []
    for mname, code, refs, names, defs in modules(rel):
        ex = sorted({v for n, v, f in defs if f == 0x06})
        for n, v, f in sorted(defs, key=lambda d: d[1]):
            if f != 0x06 or not code:
                continue
            nxt = [e for e in ex if e > v]
            end = nxt[0] if nxt else len(code)
            fr = [(o - v, names.get(s, s), a, kd) for o, s, a, kd in refs if v <= o < end]
            out.append((mname, n, code[v:end], fr))
    return out


def find(code, seg):
    """offsets in CODE seg where code matches (None bytes match anything)"""
    hits = []
    for i in range(len(seg) - len(code) + 1):
        if all(a is None or a == seg[i + j] for j, a in enumerate(code)):
            hits.append(i)
    return hits


def segment(n):
    return open(os.path.join(RAW, '%d.bin' % n), 'rb').read()[4:]


def jt_targets():
    """A5 offset -> (segment, offset) of each jump-table entry of MacAPL's CODE 0 (the
    unloaded form: offset, move.w #segment,-(sp), _LoadSeg; a jsr d16(A5) goes to entry+2)"""
    d = open(os.path.join(RAW, '0.bin'), 'rb').read()
    jt = {}
    for i in range(16, len(d), 8):
        off, seg = struct.unpack('>H2xH', d[i:i + 6])
        jt[0x20 + i - 16 + 2] = (seg, off)
    return jt


def calls(fr, seg, at, jt):
    """where each jsr/jmp the linker completed goes in MacAPL: a jump-table entry
    (segment and offset of the routine) or a PC-relative target"""
    out = []
    for o, sym, add, kind in fr:
        if kind != 'insn':
            continue
        op, f = struct.unpack('>Hh', seg[at + o:at + o + 4])
        if op & 0x3F == 0x2D:
            out.append('%s = jt A5+$%X -> CODE %s $%X' % (sym, f, *jt.get(f, ('?', 0))))
        else:
            out.append('%s = PC $%X' % (sym, at + o + 2 + f))
    return out


def diff(code, seg, at):
    words = []
    for j in range(0, len(code), 2):
        a = code[j:j + 2]
        b = seg[at + j:at + j + 2]
        sa = ''.join('..' if x is None else '%02x' % x for x in a)
        mark = '' if all(x is None or x == y for x, y in zip(a, b)) else '   <<'
        words.append('    %04x  %-6s %s%s' % (at + j, sa, b.hex(), mark))
    return '\n'.join(words)


def whole(rel, segno):
    """the whole object against the whole segment: (identical?, text)"""
    seg = segment(segno)
    code, refs, base = [], [], 0
    for mname, mcode, mrefs, names, defs in modules(rel):
        refs += [(o + base, names.get(sy, sy), a, k) for o, sy, a, k in mrefs]
        code += mcode
        base += len(mcode)
    diffs = [i for i, (a, b) in enumerate(zip(code, seg)) if a is not None and a != b]
    bad = consulair.check_fills(refs, seg) if len(code) == len(seg) else []
    same = len(code) == len(seg) and not diffs and not bad
    return same, '%s: %d bytes compiled, %d in CODE %d; %d linker-filled fields%s%s' % (
        'IDENTICAL' if same else 'DIFFERENT', len(code), len(seg), segno, len(refs),
        ' (consistent)' if not bad else ' INCONSISTENT: ' + '; '.join(bad[:3]),
        '' if not diffs else '; differences at ' + ' '.join('$%X' % d for d in diffs[:12]))


def per_function(rel, segnos, jt, verbose=False):
    """each function of the object, matched in order against the segments: the first match
    at or after the end of the previous function's match, else the first match anywhere"""
    rows, pos = [], {}
    for mname, fname, code, fr in functions(rel):
        hits = [(s, h) for s in segnos for h in find(code, segment(s))]
        if hits:
            after = [x for x in hits if x[1] >= pos.get(x[0], 0)]
            s, h = (after or hits)[0]
            pos[s] = h + len(code)
            rows.append((fname, mname, s, h, len(code), calls(fr, segment(s), h, jt),
                         len(hits)))
        else:
            rows.append((fname, mname, None, None, len(code), [], 0))
    return rows


def show(rows, origin=None):
    for fname, mname, s, h, n, cl, nh in rows:
        where = 'CODE %d $%04X' % (s, h) if s is not None else '-'
        print('  %-18s %-16s %-14s %-9s %4d%s%s' % (
            fname, mname, where, 'identical' if s is not None else 'no match', n,
            '' if nh < 2 else '  (%d places)' % nh, ''.join('\n      ' + c for c in cl)))


def resources(fork):
    """{(type, id): data} of a resource fork"""
    doff, moff, dlen, mlen = struct.unpack('>IIII', fork[:16])
    m = fork[moff:moff + mlen]
    tl = struct.unpack('>H', m[24:26])[0]
    out = {}
    for i in range(struct.unpack('>h', m[tl:tl + 2])[0] + 1):
        t, c, ro = struct.unpack('>4sHH', m[tl + 2 + 8 * i:tl + 10 + 8 * i])
        for j in range(c + 1):
            rid, no, ao, _ = struct.unpack('>hhII', m[tl + ro + 12 * j:tl + ro + 12 * j + 12])
            off = doff + (ao & 0xFFFFFF)
            n = struct.unpack('>I', fork[off:off + 4])[0]
            out[(t, rid)] = fork[off + 4:off + 4 + n]
    return out


LINKFILE = """/Start Main
LinkTest
/Segment
Glue
/Segment
PrLink
/End
"""


def link_test(work, jt):
    """link Glue and PrLink, each in a segment of its own, behind a main() that calls every
    glue routine (with #Options M each function is a module of its own, and the linker
    takes only the modules that are referred to); then compare the linked CODE 2 and 3
    with MacAPL's CODE 9 and 12. The jump-table offsets differ (MacAPL's table is bigger),
    so for every jsr d16(A5) the routine it reaches is compared instead."""
    import re
    names = re.findall(r'^(\w+)\(\)\s*(?:/\*.*\*/)?\s*\n\{', open(os.path.join(HERE, 'Glue.c')).read(), re.M)
    os.makedirs(os.path.join(work, '.gen'), exist_ok=True)
    main_c = os.path.join(work, '.gen', 'LinkTest.c')
    with open(main_c, 'w') as f:
        f.write('extern %s;\nmain()\n{\n%s}\n' % (', '.join(n + '()' for n in names),
                                                   ''.join('\t%s();\n' % n for n in names)))
    for src in (main_c, os.path.join(HERE, 'Glue.c'), os.path.join(HERE, 'PrLink.Asm')):
        build(src, work)
    open(os.path.join(work, 'LinkTest.Link'), 'w').write(LINKFILE.replace('\n', '\r'))
    v = macemu.Volume(work)
    v.meta[os.path.join(v.root, 'LinkTest.Link')] = [b'TEXT', b'CONL']
    v.save_meta()
    for f in ('LinkTest', 'LinkTest.rsrc', 'LinkTest.MAP'):
        if os.path.exists(os.path.join(work, f)):
            os.remove(os.path.join(work, f))
    code = ('import sys; sys.path.insert(0, %r); import macemu; m = macemu.Mac(%r, %r); '
            'm.sf_queue = ["LinkTest.Link"]; m.launch(["LinkTest.Link"]); print(m.run(800000000)); '
            'print(repr(b"".join(m.output)[-300:]))' % (
                os.path.dirname(macemu.__file__), os.path.join(DISKS, 'Mac C', 'Link.bin'), work))
    import subprocess
    r = subprocess.run([sys.executable, '-c', code], capture_output=True, text=True, timeout=600)
    rf = os.path.join(work, 'LinkTest.rsrc')
    if not os.path.exists(rf) or 'Errors in Linking' in r.stdout:
        print('link failed:', r.stdout[-400:], r.stderr[-400:])
        return False
    res = resources(open(rf, 'rb').read())
    code0 = res[(b'CODE', 0)]
    ljt = {}
    for i in range(16, len(code0), 8):
        off, seg = struct.unpack('>H2xH', code0[i:i + 6])
        ljt[0x20 + i - 16 + 2] = (seg, off)
    ok = True
    for lseg, mseg in ((2, 9), (3, 12)):
        mine, mac = res[(b'CODE', lseg)][4:], segment(mseg)
        same, jsr, other = len(mine) == len(mac), 0, []
        i = 0
        while same and i < len(mac):
            if mac[i:i + 2] == b'\x4e\xad' and mine[i:i + 2] == b'\x4e\xad':
                # jsr d16(A5): the slot differs (MacAPL's table is bigger); compare its routine
                a = ljt.get(struct.unpack('>h', mine[i + 2:i + 4])[0])
                b = jt.get(struct.unpack('>h', mac[i + 2:i + 4])[0])
                if b is None or a != ({9: 2, 12: 3}.get(b[0]), b[1]):
                    other.append(i)
                jsr += 1
                i += 4
                continue
            if mine[i:i + 2] != mac[i:i + 2]:
                other.append(i)
            i += 2
        good = same and not other
        ok &= good
        print('linked CODE %d vs MacAPL CODE %d: %s (%d bytes; %d jsr d16(A5) reach the same '
              'routines, through other jump-table slots)%s' % (
                  lseg, mseg, 'IDENTICAL' if good else 'DIFFERENT', len(mine), jsr,
                  '' if not other else '; differences at ' + ' '.join('$%X' % o for o in other[:10])))
    return ok


def main():
    args = [a for a in sys.argv[1:] if a != '-v']
    verbose = '-v' in sys.argv
    work = os.environ['CONSULAIR_WORK']
    setup(work)
    jt = jt_targets()
    if args:                                    # one file, for experiments
        seg = int(args[1]) if len(args) > 1 else 9
        name, rel = build(os.path.abspath(args[0]), work)
        show(per_function(rel, [seg], jt))
        print(whole(rel, seg)[1])
        if verbose:
            at = int(args[2], 16) if len(args) > 2 else 0
            for mname, fname, code, fr in functions(rel):
                print(fname)
                print(diff(code, segment(seg), at))
                at += len(code)
        return
    ok = True
    print('== The reconstructions, each against its whole segment\n')
    for src, segno in RECONSTRUCTIONS:
        name, rel = build(src, work)
        same, text = whole(rel, segno)
        ok &= same
        print('%s: %s' % (name, text))
        show(per_function(rel, [segno], jt))
        print()
    print('== Linked with the Consulair Linker 5.01\n')
    ok &= link_test(work, jt)
    print()
    print('== The Consulair disks\' sources, function by function, against CODE 9 and 12\n')
    for src, origin in SOURCES:
        name, rel = build(src, work)
        print('%s (%s)' % (os.path.relpath(src, DISKS)[:-5], origin))
        show(per_function(rel, [9, 12], jt))
        print()
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
