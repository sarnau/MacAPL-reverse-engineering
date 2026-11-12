"""What each external symbol of the Consulair objects is in MacAPL.

For every object (one per segment file in consulair/), read its symbol table and find,
from MacAPL's own bytes in the linker-filled fields, what each external resolves to: a
jump-table entry (so a function in another segment, or one of this segment's own entry
points), a function inside the segment (a PC-relative call), or an A5 offset (a global).
Then name it the way gen_protos.tsv / globals.c name it, and list every symbol whose name
differs between the objects that use it (or between a definition and its references):
those must agree before the objects can be linked together.

    python3 Reconstructed/consulair/link/symbols.py OBJDIR [--all]

OBJDIR holds CODEnn.Rel compiled from Reconstructed/consulair/CODEnn.c (consulair.py
compare-segment leaves them in its work folder).
"""
import os, re, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools', 'macemu'))
import consulair
RAW = os.path.join(ROOT, 'Extracted', 'MacAPL', 'raw', 'CODE')
START = {1: 0xA04}          # where the application's object starts inside its segment


def symtab(d):
    """[(name, id, value, flag)]: flag 6 defined external, 8 external reference, 2 local"""
    def chain(q):
        out = []
        while q < len(d):
            n = d[q]
            if not 1 <= n <= 40 or q + 8 + n > len(d):
                return None
            nm = d[q + 1:q + 1 + n]
            if not re.fullmatch(rb'[#_A-Za-z0-9@$.]+', nm):
                return None
            out.append((nm.decode(), int.from_bytes(d[q + 1 + n:q + 3 + n], 'big'),
                        int.from_bytes(d[q + 3 + n:q + 7 + n], 'big'), d[q + 7 + n]))
            q += 8 + n
        return out if q == len(d) else None
    for q in range(max(0, d.rfind(b'\xc2\xc0') - 16), len(d)):
        c = chain(q)
        if c:
            return c
    raise ValueError('no symbol table')


def jump_table():
    d = open(os.path.join(RAW, '0.bin'), 'rb').read()
    n = struct.unpack('>L', d[8:12])[0] // 8
    return {34 + 8 * i: struct.unpack('>HxxHxx', d[16 + 8 * i:24 + 8 * i]) for i in range(n)}


def names():
    fn, gl = {}, {}
    for row in open(os.path.join(ROOT, 'Reconstructed', 'tools', 'gen', 'gen_protos.tsv')):
        f = row.rstrip('\n').split('\t')
        if len(f) > 2:
            fn[int(f[1], 16)] = f[2]
    src = open(os.path.join(ROOT, 'Reconstructed', 'src', 'globals.c')).read()
    for m in re.finditer(r'/\* A5-\$([0-9A-Fa-f]+)[^\n]*\*/\n[^;=]*?(\w+)\s*(?:\[[^\]]*\])*\s*[;=]', src):
        gl[-int(m.group(1), 16)] = m.group(2)
    return fn, gl


def resolve(seg, rel):
    """{symbol id: ('fn', address) | ('A5', offset) | ('?', ...)} from MacAPL's bytes"""
    mac = open(os.path.join(RAW, '%d.bin' % seg), 'rb').read()[4:]
    base = START.get(seg, 0)
    refs = []
    consulair.code(rel, refs)
    jt = jump_table()
    out = {}
    for off, sym, add, kind in refs:
        if not isinstance(sym, int):
            continue
        o = base + off
        if kind == 'insn':
            op, field = struct.unpack('>Hh', mac[o:o + 4])
            if op == 0x6100 or op & 0x3F == 0x3A:
                out.setdefault(sym, ('fn', seg * 0x10000 + o + 2 + field))
            elif op & 0x3F == 0x2D and field in jt:
                e, s = jt[field]
                out.setdefault(sym, ('fn', s * 0x10000 + e))
            elif op & 0x3F == 0x2D:
                out.setdefault(sym, ('A5', field))
        elif kind == 'field16' and not isinstance(add, tuple):
            field = struct.unpack('>h', mac[o:o + 2])[0]
            if field < 0:                       # only A5 globals have negative values
                out.setdefault(sym, ('A5', field - add))
            elif field in jt and add == 0:      # pea/lea of a jump-table entry: a function's address
                e, s = jt[field]
                out.setdefault(sym, ('fn', s * 0x10000 + e))
    return out


def main():
    objdir = sys.argv[1]
    fn, gl = names()
    uses = collections.defaultdict(set)      # target -> {(name, file, how)}
    for f in sorted(os.listdir(objdir)):
        m = re.fullmatch(r'CODE(\d\d)\.Rel', f)
        if not m:
            continue
        seg = int(m.group(1))
        if not os.path.exists(os.path.join(RAW, '%d.bin' % seg)):
            continue                            # CODE 47 is not in MacAPL's file
        rel = open(os.path.join(objdir, f), 'rb').read()
        tab = symtab(rel)
        res = resolve(seg, rel)
        base = seg * 0x10000 + START.get(seg, 0)
        for name, sid, val, flag in tab:
            if flag == 6:
                uses[('fn', base + val)].add((name, seg, 'def'))
            elif flag == 8:
                t = res.get(sid, ('?', name))
                uses[t].add((name, seg, 'ref'))
    bad = 0
    for t in sorted(uses, key=lambda t: (t[0], t[1] if isinstance(t[1], int) else 0)):
        ns = {n for n, _, _ in uses[t]}
        canon = fn.get(t[1]) if t[0] == 'fn' else gl.get(t[1]) if t[0] == 'A5' else None
        where = ('$%X' % t[1]) if t[0] == 'fn' else ('A5%+d' % t[1]) if t[0] == 'A5' else str(t[1])
        if len(ns) > 1 or '--all' in sys.argv or t[0] == '?':
            bad += len(ns) > 1
            print('%-4s %-10s %-24s %s' % (t[0], where, canon or '-',
                  ', '.join('%s@%d%s' % (n, s, '*' if h == 'def' else '') for n, s, h in sorted(uses[t], key=lambda u: u[1]))))
    print('%d targets, %d with more than one name' % (len(uses), bad))


if __name__ == '__main__':
    main()
