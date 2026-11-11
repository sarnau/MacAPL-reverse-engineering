import sys, re, glob, os, json, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from consulair_rel import sections
CONS = '/Users/sarnau/Downloads/Gato/other-versions/mac/consulair/files'
APP = '/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/raw/CODE'
# official spelling from the library sources
case = {}
for f in glob.glob(CONS + '/**/*', recursive=True):
    if not re.search(r'\.(asm|c|h|d)\.data$', f, re.I): continue
    t = open(f, 'rb').read().decode('mac_roman', 'replace')
    for m in re.finditer(r'(?:XDEF\s+|^\s*(?:[A-Za-z_][\w\s\*]*?\s)?)([A-Za-z_]\w*)\s*(?=[\(:;\s])', t, re.M):
        case.setdefault(m.group(1).upper(), m.group(1))
for w in ('CatchSignal', 'Signal', 'localSignal', 'FINDSTACK', 'CtoPStr', 'PtoCStr', 'pbCall', '__GetGlobals', 'SEGSTART'):
    case[w.upper()] = w
segs = {int(os.path.basename(f)[:-4]): open(f, 'rb').read()[4:] for f in glob.glob(APP + '/*.bin') if os.path.basename(f)[:-4] not in ('0', '255')}
found = {}
for rel in sorted(glob.glob(CONS + '/**/*.R[Ee][Ll]*.data', recursive=True)):
    d = open(rel, 'rb').read()
    for s in sections(d):
        if not s['ok'] or len(s['pat']) < 8: continue
        lits = sum(1 for b in s['pat'] if b is not None)
        if lits < 8: continue
        rx = re.compile(b''.join(b'.' if b is None else re.escape(bytes([b])) for b in s['pat']), re.S)
        hits = [(seg, m.start()) for seg, code in segs.items() for m in rx.finditer(code) if m.start() % 2 == 0]
        if hits:
            key = s['name']
            found.setdefault(key, dict(lib=os.path.relpath(rel, CONS), size=len(s['pat']), literal=lits, hits=hits,
                syms=[(case.get(n, n), v, f) for n, sid, v, f in s['syms'] if not n.startswith('#')]))
json.dump(found, open(sys.argv[1], 'w'), indent=1)
for k, v in sorted(found.items(), key=lambda x: x[1]['hits'][0]):
    xd = [n for n, val, f in v['syms'] if f == 6]
    print(f"{k:22s} {v['size']:5d}B lit {v['literal']:4d}  hits {[(s, hex(o)) for s, o in v['hits']][:3]}  {v['lib'].split('/')[-1][:24]:24s} {xd[:6]}")
