"""Predict the CODE 0 jump-table order the Consulair Linker 5.01 (Mac, 1986) produces.

The linker keeps every global name in one symbol table (A5-$1D0): 125 buckets, each a
singly linked chain; a new symbol is pushed on the FRONT of its bucket's chain
(CODE 1 $4846).  The hash (CODE 1 $48D2), over the name's bytes as stored (no length byte,
case as in the .Rel):

    h = 0;  for each byte c:  h = rol32(h + c, 1)
    bucket = h mod 125   (divu.w #125; on overflow h = (hi16 + lo16) & $FFFF, retry)

Symbols are inserted in the order the linker first meets them: files in link-file order,
modules in file order (a library contributes ALL its modules, linked or not), and within a
module its symbol records in ascending symbol-id order (CODE 2 $11F0 walks the module's
id-indexed array), skipping local labels/statics (.Rel flag 2, 3) and names already present.

The jump-table writer (CODE 1 $57CA), for segment s = 1..n, walks buckets 0..124 and each
chain front to back (CODE 1 $4936 = "next symbol"), emitting an entry for every symbol with
the JT flag ($B bit 3) whose segment byte ($A) is s.  Entry 0 (the /Start symbol, segment 1)
is written separately before the walk.  So within a segment the order is
(bucket ascending, and within a bucket the most recently inserted first).

The JT flag is set (CODE 1 $5AD6) at the end of each object module: every symbol the module
mentioned that is not data and is either still undefined or defined in another segment.
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import relsyms
from jthash import jthash

DEF_CODE, DEF_DATA = 6, 7
REFS = {8, 9, 12}
GLOBAL = {6, 7, 8, 9, 12}


def parse_link(path):
    """-> (start symbol, [(segment, .Rel path), ...]) from a Consulair .Link file"""
    vol = os.path.dirname(path)
    txt = open(path, 'rb').read().decode('mac_roman')
    toks = [t.strip() for t in re.split(r'[,\r\n]+', txt) if t.strip()]
    seg, start, files = 1, None, []
    for t in toks:
        low = t.lower()
        if low.startswith('/start'):
            start = t.split(None, 1)[1].strip().upper()
        elif low.startswith('/seg'):
            seg += 1
        elif low.startswith('/end'):
            break
        elif not t.startswith('/'):
            p = os.path.join(vol, t if t.lower().endswith('.rel') else t + '.Rel')
            files.append((seg, p))
    return start, files


def load(files):
    """[(segment, is_library, module name, symbols)] in link order"""
    out = []
    for seg, p in files:
        lib = open(p, 'rb').read(4) == b'LIB1'
        for name, syms in relsyms.modules(p):
            out.append((seg, lib, name, syms))
    return out


def insertion_order(mods):
    order, seen = [], set()
    for seg, lib, mname, syms in mods:
        for name, sid, val, flag in sorted(syms, key=lambda x: x[1]):
            if flag in GLOBAL and name not in seen:
                seen.add(name); order.append(name)
    return order


def walk_order(names):
    """table walk order for symbols inserted in this order"""
    idx = {n: i for i, n in enumerate(names)}
    return sorted(names, key=lambda n: (jthash(n), -idx[n]))


def linked_library_modules(mods, start):
    defs = {}
    for k, (seg, lib, mname, syms) in enumerate(mods):
        if lib:
            for n, sid, v, f in syms:
                if f in (DEF_CODE, DEF_DATA):
                    defs.setdefault(n, k)
    need = {k for k, m in enumerate(mods) if not m[1]}
    todo = list(need)
    if start in defs and defs[start] not in need:
        need.add(defs[start]); todo.append(defs[start])
    while todo:
        k = todo.pop()
        for n, sid, v, f in mods[k][3]:
            if f in REFS and n in defs and defs[n] not in need:
                need.add(defs[n]); todo.append(defs[n])
    return need


def jt_symbols(mods, start):
    """{symbol: segment} of the symbols that get an entry (besides the start entry).

    The linker marks every symbol a linked module mentions; when a segment ends
    (CODE 1 $5A44 loop) each marked symbol that is not defined in that segment and is not
    an already-defined data symbol gets the JT flag.  So a function gets an entry when it is
    referenced from any segment other than its own; a global variable only when it is
    referenced from a segment that ends before the module defining it (the dead entry)."""
    linked = linked_library_modules(mods, start)
    home = {}                                      # name -> (segment, is data, module index)
    for k, (seg, lib, mname, syms) in enumerate(mods):
        if lib and k not in linked:
            continue
        for n, sid, v, f in syms:
            if f in (DEF_CODE, DEF_DATA):
                home.setdefault(n, (seg, f == DEF_DATA, k))
    jt = {}
    for k, (seg, lib, mname, syms) in enumerate(mods):
        if lib and k not in linked:
            continue
        for n, sid, v, f in syms:
            if f not in REFS or n not in home:
                continue
            dseg, data, dk = home[n]
            if dseg == seg:
                continue
            if data and dseg < seg:                # defined (data) by the time this segment ends
                continue
            jt[n] = dseg
    return jt


def predict(files, start='QUICKSTART'):
    """files: [(segment, .Rel path)] in link order -> {segment: [symbol, ...]} JT order"""
    mods = load(files)
    walk = walk_order(insertion_order(mods))
    jt = jt_symbols(mods, start)
    nseg = max(s for s, p in files)
    out = {s: [] for s in range(1, nseg + 1)}
    out[1].append(start)
    for s in range(1, nseg + 1):
        out[s] += [n for n in walk if jt.get(n) == s]
    return out


def predict_link(linkfile):
    start, files = parse_link(linkfile)
    return predict(files, start or 'QUICKSTART')


if __name__ == '__main__':
    for s, names in predict_link(sys.argv[1]).items():
        print(s, names)
