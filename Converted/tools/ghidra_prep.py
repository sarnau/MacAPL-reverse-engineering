"""Prepare MacAPL for Ghidra: per-segment code images, a loaded A5 world
(initialized globals from CODE 255 + jump table in loaded form), and a
symbols.json with function names, labels and trap comments.

usage: python3 ghidra_prep.py <MacAPL app> <disasm dir> <consulair_names.json> <outdir>
"""
import sys, os, json, re, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rsrc import parse

app, disdir, namesf, out = sys.argv[1:5]
os.makedirs(out, exist_ok=True)
SEGBASE = lambda n: 0x10000 * n          # CODE n code (after its 4-byte header)
A5 = 0x00800000

R = {(t, i): d for t, i, n, d in parse(app)}
NJ = json.load(open(namesf)); MODS = NJ.pop('_modules', {})

# --- segments ---------------------------------------------------------------
segs = []
for (t, i), d in sorted(R.items()):
    if t != 'CODE' or i in (0, 255): continue
    fn = f'CODE_{i:03d}.bin'
    open(f'{out}/{fn}', 'wb').write(d[4:])
    segs.append({'id': i, 'file': fn, 'base': SEGBASE(i), 'size': len(d) - 4})

# --- jump table ---------------------------------------------------------------
jt0 = R[('CODE', 0)]
above, below, jtlen, jtoff = struct.unpack('>IIII', jt0[:16])
JT = []
for k in range(jtlen // 8):
    off, _, seg, _ = struct.unpack('>HHHH', jt0[16 + k*8: 24 + k*8])
    JT.append((k, seg, off))

# --- A5 world -----------------------------------------------------------------
world = bytearray(below + above)
def put(a5off, data):                      # a5off relative to A5
    p = below + a5off; world[p:p + len(data)] = data
for k, seg, off in JT:                     # loaded form: seg.w, JMP abs.l
    put(jtoff + 8*k, struct.pack('>HHI', seg, 0x4EF9, SEGBASE(seg) + off))
# CODE 255 records, as unpacked by Consulair __GetGlobals
g = R[('CODE', 255)]
nrec = 0
for p in range(6, len(g) - 7, 8):
    d0, d1 = struct.unpack('>II', g[p:p + 8])
    typ, size, a5off = (d0 >> 26) & 0x3F, (d0 >> 24) & 3, struct.unpack('>h', struct.pack('>H', d0 & 0xFFFF))[0]
    if typ == 0:   val = d1
    elif typ == 1: val = A5 + struct.unpack('>h', struct.pack('>H', d1 & 0xFFFF))[0]
    else:          val = SEGBASE(1) + d1
    put(a5off, struct.pack('>I', val & 0xFFFFFFFF)[-(1, 2, 4, 4)[size]:]); nrec += 1
open(f'{out}/A5World.bin', 'wb').write(world)

# --- symbols ------------------------------------------------------------------
funcs, labels, comments, plates = {}, [], {}, {}
for k, seg, off in JT:
    funcs.setdefault(SEGBASE(seg) + off, {'name': f'JT{k}', 'jt': []})['jt'].append(k)
    labels.append({'addr': A5 + jtoff + 8*k + 2, 'name': f'jt_JT{k}'})
for key, v in NJ.items():
    seg, off = map(int, key.split(':')); a = SEGBASE(seg) + off
    if v.get('exported') or a in funcs:
        f = funcs.setdefault(a, {'name': v['primary'], 'jt': []}); f['name'] = v['primary']
    else:
        labels.append({'addr': a, 'name': v['primary']})
    for al in v.get('aliases', []): labels.append({'addr': a, 'name': al})
for m, v in MODS.items():
    plates[SEGBASE(v['seg']) + v['start']] = (f"Consulair Mac C library module {m.strip('_')}\n"
        f"({v['library'].split('/')[-1].replace('.data', '')}, {v['size']} bytes)")
LINE = re.compile(r'^  ([0-9A-F]{6})  [0-9a-f]+\s+(_\w+(?:,\w+)*)\s+; trap \$([0-9A-F]{4})(.*)$')
for s in segs:
    for ln in open(f"{disdir}/CODE_{s['id']:03d}.s"):
        m = LINE.match(ln.rstrip())
        if m:
            extra = m.group(4).strip()
            comments[s['base'] + int(m.group(1), 16)] = f"{m.group(2)}  (${m.group(3)})" + (f'  {extra}' if extra else '')

sym = {'A5': A5, 'a5_start': A5 - below, 'a5_size': below + above, 'jt_off': jtoff, 'segments': segs,
       'functions': [{'addr': a, **f} for a, f in sorted(funcs.items())],
       'labels': labels, 'comments': [{'addr': a, 'text': t} for a, t in sorted(comments.items())],
       'plates': [{'addr': a, 'text': t} for a, t in sorted(plates.items())]}
json.dump(sym, open(f'{out}/symbols.json', 'w'), indent=0)
print(f"{len(segs)} segments, A5 world {below}+{above} bytes, {nrec} CODE 255 records, "
      f"{len(funcs)} functions, {len(labels)} labels, {len(comments)} trap comments")
