"""Find MacAPL routines that return an APLError code (0 = OK, 1..36 = STR# 339 index),
from the decompiled C in Extracted/MacAPL/ghidra/decomp/.

A routine qualifies when every `return` is an integer literal 0..36 (at least one non-zero),
an err* enum name, or a variable/call whose value comes from a known error routine.
Iterated to a fixpoint, seeded with routines already typed APLError.
usage: python3 find_error_returns.py <decomp dir> <out.json>
"""
import sys, re, glob, json
d, out = sys.argv[1], sys.argv[2]
funcs = {}
for f in glob.glob(f'{d}/CODE_*.c'):
    for part in re.split(r'^// ==== ', open(f).read(), flags=re.M)[1:]:
        head, _, body = part.partition('\n')
        m = re.match(r'(\S+) @ ([0-9a-f]+)', head)
        if not m: continue
        sig = re.search(r'^(\S[^\n(]*?)\b' + re.escape(m.group(1)) + r'\s*\(', body, re.M)
        funcs[m.group(1)] = {'addr': m.group(2), 'body': body, 'ret': sig.group(1).strip() if sig else ''}
known = {n for n, f in funcs.items() if 'APLError' in f['ret']}
NONINT = ('void', 'bool', 'Boolean', 'char', 'byte', 'Handle', '*', 'Ptr', 'WindowPtr', 'float', 'short', 'undefined2', 'undefined1', 'INTEGER')
def returns(body): return [r.strip() for r in re.findall(r'\breturn\s+([^;]*);', body)]
changed = True
while changed:
    changed = False
    for n, f in funcs.items():
        if n in known or any(t in f['ret'] for t in NONINT) or not f['ret']: continue
        rs = returns(f['body'])
        if not rs: continue
        ok, strong = True, False
        for r in rs:
            r = re.sub(r'^\((?:int|uint|undefined4|APLError)\)', '', r).strip()
            if re.fullmatch(r'(0x[0-9a-f]+|\d+)', r):
                v = int(r, 0)
                if v > 36: ok = False; break
                if v >= 2: strong = True
            elif re.fullmatch(r'err[A-Z]\w*', r): strong = True
            elif re.fullmatch(r'[A-Za-z_]\w*', r):
                # variable: must be assigned from a known error routine or literal error codes somewhere
                srcs = re.findall(r'\b' + re.escape(r) + r'\s*=\s*([A-Za-z_]\w*)\s*\(', f['body'])
                lits = re.findall(r'\b' + re.escape(r) + r'\s*=\s*(0x[0-9a-f]+|\d+|err[A-Z]\w*)\s*;', f['body'])
                if any(s in known for s in srcs): strong = True
                elif lits and all((l.startswith('err') or int(l, 0) <= 36) for l in lits):
                    vals = {int(l, 0) for l in lits if not l.startswith('err')}
                    # error codes (>= 3), but not an enumeration-like 1, 2, 3... (e.g. an operand kind)
                    if (any(l.startswith('err') for l in lits) or any(v >= 3 for v in vals)) and not {1, 2} <= vals: strong = True
                    elif not srcs and vals - {0}: ok = False; break
                elif not srcs and not lits: ok = False; break
            else:
                m = re.fullmatch(r'([A-Za-z_]\w*)\s*\(.*\)', r)
                if m and m.group(1) in known: strong = True
                else: ok = False; break
        if ok and strong:
            known.add(n); changed = True
res = sorted((funcs[n]['addr'], n) for n in known if n in funcs)
json.dump([{'addr': '0x' + a, 'name': n} for a, n in res], open(out, 'w'), indent=0)
print(len(res), 'error-returning routines of', len(funcs))
