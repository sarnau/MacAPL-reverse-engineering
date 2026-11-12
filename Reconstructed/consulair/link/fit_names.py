"""Write consulair/include/LinkNames.h: link names that give MacAPL's jump-table order.

The Consulair Linker orders each segment's jump-table entries by its hash of their names
(jtpredict.py): bucket ascending, and within a bucket the most recently inserted symbol
first. Leptonic's names are lost. The library's (Standard Library, CODE 9's glue,
CODE 12's PrLink) are real, and MacAPL's table has them in exact hash order. For the
application's own functions, this keeps a source name when its hash already lands
between its neighbours, and otherwise gives it a *link name*: the source name plus the
shortest suffix that does. `#define SourceName LinkName` in LinkNames.h renames it in
every file, so the source keeps its readable names. These link names fit the hash; they
are not a claim about Leptonic's.

    python3 Reconstructed/consulair/link/fit_names.py LINKED.MAP

LINKED.MAP is the map of a link made without LinkNames.h (or with it: names already
fitted keep their suffix only if they still need one).
"""
import itertools, os, re, string, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, HERE)
from jthash import jthash
CONS = os.path.join(ROOT, 'Reconstructed', 'consulair')
OUT = os.path.join(CONS, 'include', 'LinkNames.h')
FIXED = ('Standard Library.Rel', 'Glue.Rel', 'PrLink.Rel')
SUFFIXES = [''] + ['_' + ''.join(p) for n in (1, 2, 3)
                   for p in itertools.product(string.ascii_uppercase + string.digits, repeat=n)]


def read_map(path):
    """{(segment, offset): [(name, object file)]} for code symbols"""
    m = open(path, 'rb').read().decode('mac_roman').replace('\r', '\n')
    src, at = None, {}
    for line in m.split('\n'):
        mm = re.match(r'(\S+) from (.*)', line)
        if mm:
            src = mm.group(2).strip()
        s = re.match(r'\s+(\w+)=(\d+):([0-9A-F]+)$', line)
        if s:
            at.setdefault((int(s.group(2)), int(s.group(3), 16)), []).append((s.group(1), src))
    return at


def source_spellings():
    """upper-case name -> the spelling used in consulair/ (the first definition seen)"""
    out = {}
    files = [os.path.join(CONS, f) for f in sorted(os.listdir(CONS)) if f.endswith('.c')]
    for p in files:
        for m in re.finditer(r'^(?:[A-Za-z_][\w \t\*]*?[\s\*])?([A-Za-z_]\w*)\s*\(', open(p, encoding='latin-1').read(), re.M):
            out.setdefault(m.group(1).upper(), m.group(1))
    return out


def source_name(linkname, spell, old):
    """the source spelling of a name in the map: a link name this script made earlier
    (from LinkNames.h, or by its suffix), or the name itself"""
    if linkname in old:
        return old[linkname]
    if linkname in spell:
        return spell[linkname]
    m = re.fullmatch(r'(\w+?)_[A-Z0-9]{1,3}', linkname)
    if m and m.group(1) in spell:
        return spell[m.group(1)]
    return linkname


def main():
    at = read_map(sys.argv[1])
    spell = source_spellings()
    old = {}
    if os.path.exists(OUT):
        for m in re.finditer(r'#define (\w+) (\w+)', open(OUT).read()):
            old[m.group(2).upper()] = m.group(1)
    taken = {n for v in at.values() for n, _ in v if source_name(n, spell, old) == n}   # not link names
    c0 = open(os.path.join(ROOT, 'Extracted', 'MacAPL', 'raw', 'CODE', '0.bin'), 'rb').read()
    n = struct.unpack('>L', c0[8:12])[0] // 8
    seq = {}
    for i in range(1, n):                       # entry 0 is the start symbol, written apart
        o, s = struct.unpack('>HxxHxx', c0[16 + 8 * i:24 + 8 * i])
        seq.setdefault(s, []).append(at[(s, o)])
    defines, kept = [], 0
    for seg in sorted(seq):
        slots = seq[seg]
        fixed = [all(src in FIXED for _, src in e) for e in slots]
        fb, used, prev = {}, set(), -1         # the fixed slots' buckets; aliases (LDIVS and
        for i, entry in enumerate(slots):      # LMODS share an address) take the name that fits
            if fixed[i]:
                b, nm = next(x for x in sorted((jthash(nm), nm) for nm, _ in entry if nm not in used)
                             if x[0] >= prev)
                used.add(nm)
                fb[i] = prev = b
        prev = -1
        for i, entry in enumerate(slots):
            if fixed[i]:
                prev = fb[i]
                continue
            nxt = next((j for j in range(i + 1, len(slots)) if fixed[j]), None)
            if nxt is None:
                hi = 124 - (len(slots) - 1 - i)
            else:                               # a tie with the library name on the right is
                hi = fb[nxt] - (nxt - 1 - i)    # fine: inserted later, it comes first
            linkname = entry[0][0]
            base = source_name(linkname, spell, old)
            for suf in SUFFIXES:
                cand = base + suf
                if prev < jthash(cand.upper()) <= hi and (suf == '' or cand.upper() not in taken):
                    break
            else:
                raise SystemExit('no name fits for %s in CODE %d' % (base, seg))
            prev = jthash(cand.upper())
            if suf:
                defines.append((seg, base, cand))
                taken.add(cand.upper())
            else:
                kept += 1
    out = ['/* LinkNames.h - link names for MacAPL\'s jump-table order (generated by',
           ' * link/fit_names.py; see link/README.md). The Consulair Linker orders a segment\'s',
           ' * jump-table entries by its hash of their names; these names land each function in',
           ' * MacAPL\'s slot. Leptonic\'s own names are unknown: the suffixes fit the hash, nothing',
           ' * more. %d functions keep their source name as it is. */' % kept, '']
    seg0 = None
    for seg, base, cand in defines:
        if seg != seg0:
            out.append('/* CODE %d */' % seg)
            seg0 = seg
        out.append('#define %s %s' % (base, cand))
    open(OUT, 'w').write('\n'.join(out) + '\n')
    print('%d link names, %d kept' % (len(defines), kept))


if __name__ == '__main__':
    main()
