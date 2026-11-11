"""Build classic Macintosh Toolbox types and trap prototypes for Ghidra from the
Retro68 'multiversal' interfaces (Multiverse.h), preprocessed by m68k gcc.

usage: python3 mac_toolbox_types.py <Retro68 toolchain dir> <outdir>

Writes:
  mac_types.h       type declarations only (typedef/struct/union/named enum), Ghidra CParser-ready
  mac_sizes.json    sizeof() of every struct/union typedef as laid out by m68k gcc (for checking)
  mac_traps.json    trap word -> {name, ret, params[[type,name]], regs{ret, args[]}} for single-trap calls
"""
import sys, os, re, json, subprocess, tempfile

tc, out = sys.argv[1], sys.argv[2]
gcc = os.path.join(tc, 'bin', 'm68k-apple-macos-gcc')
os.makedirs(out, exist_ok=True)
tmp = os.path.join(out, '_build'); os.makedirs(tmp, exist_ok=True)
src = os.path.join(tmp, 'all.c'); open(src, 'w').write('#include <Multiverse.h>\n')
pre = subprocess.run([gcc, '-E', '-P', src], capture_output=True, text=True, check=True).stdout

pragmas = {}
for m in re.finditer(r'#pragma parameter\s+(__\w+)?\s*(\w+)\(([^)]*)\)', pre):
    pragmas[m.group(2)] = {'ret': (m.group(1) or '').replace('__', '') or None,
                           'args': [a.strip().replace('__', '') for a in m.group(3).split(',') if a.strip()]}
text = re.sub(r'^#.*$', '', pre, flags=re.M)

# split into top-level statements
stmts, depth, cur = [], 0, []
for ch in text:
    cur.append(ch)
    if ch == '{': depth += 1
    elif ch == '}': depth -= 1
    elif ch == ';' and depth == 0:
        stmts.append(''.join(cur).strip()); cur = []

def clean(s):
    s = re.sub(r'__attribute__\s*\(\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)\)', '', s)
    s = s.replace('__extension__', '').replace('_Bool', 'unsigned char')
    return re.sub(r'\s+', ' ', s).strip()

decls, protos, tnames = [], {}, []
for s in stmts:
    c = clean(s)
    if not c: continue
    if re.match(r'(typedef\b|struct\b|union\b|enum\b)', c):
        if re.match(r'enum\s*\{', c):           # anonymous constant groups: skipped (curated enums are added separately)
            continue
        if 'max_align_t' in c or 'long double' in c or '__typeof__' in c or 'nullptr' in c: continue
        decls.append(c)
        m = re.match(r'typedef\s+(?:struct|union)\s+(\w+)\s+(\w+)\s*;', c)
        if m and m.group(1) == m.group(2): tnames.append(m.group(2))
        continue
    m = re.match(r'(.*?)\b(\w+)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*=\s*\{([^}]*)\}\s*;$', c)
    if m and 'pascal' in s:
        ret, name, args, words = m.group(1).strip(), m.group(2), m.group(3).strip(), m.group(4)
        w = [int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', words)]
        params = []
        if args and args != 'void':
            for a in [x.strip() for x in args.split(',')]:
                am = re.match(r'(.*?)(\w+)\s*(\[\s*\d*\s*\])?$', a)
                if not am: params.append([a, 'arg%d' % len(params)]); continue
                t, n = am.group(1).strip(), am.group(2)
                if am.group(3) or not t: t, n = (t + '*' if am.group(3) else a), (n if t else 'arg')
                params.append([t, n])
        entry = {'name': name, 'ret': ret.replace('const ', '').strip(), 'params': params,
                 'words': w, 'regs': pragmas.get(name)}
        if len(w) == 1 and (w[0] & 0xF000) == 0xA000:
            protos.setdefault('%04X' % w[0], []).append(entry)

# array bounds written as enum constants: let gcc evaluate them
consts = sorted(set(re.findall(r'\[\s*([A-Za-z_]\w*)\s*\]', '\n'.join(decls))))
if consts:
    cf = os.path.join(tmp, 'consts.c')
    open(cf, 'w').write('#include <Multiverse.h>\n' + ''.join(f'const long cv_{c} = {c};\n' for c in consts))
    asm = subprocess.run([gcc, '-S', '-o', '-', cf], capture_output=True, text=True, check=True).stdout
    val = {m.group(1): m.group(2) for m in re.finditer(r'cv_(\w+):\s*\n\s*\.long\s+(-?\d+)', asm)}
    decls = [re.sub(r'\[\s*([A-Za-z_]\w*)\s*\]', lambda m: f'[{val.get(m.group(1), m.group(1))}]', d) for d in decls]

# traps that the interfaces implement as glue rather than an inline trap word
protos.setdefault('A9E3', [{'name': 'PtrToHand', 'ret': 'OSErr', 'params': [['const void *', 'srcPtr'], ['LONGINT', 'size']],
                            'words': [0xA9E3], 'regs': {'ret': 'D0', 'args': ['A0', 'D0']}}])   # new handle returned in A0
protos.setdefault('A03B', [{'name': 'Delay', 'ret': 'LONGINT', 'params': [['LONGINT', 'numTicks']],
                            'words': [0xA03B], 'regs': {'ret': 'D0', 'args': ['A0']}}])          # D0 = finalTicks

hdr = ('/* Classic Macintosh Toolbox types, generated from Retro68 multiversal Multiverse.h\n'
       '   by mac_toolbox_types.py (m68k layout: 2-byte alignment, int = 4 bytes). */\n' + '\n'.join(decls) + '\n')
open(os.path.join(out, 'mac_types.h'), 'w').write(hdr)

# sizes as m68k gcc lays them out
chk = os.path.join(tmp, 'sz.c')
names = list(tnames)
while True:                                  # drop incomplete (opaque) types gcc can't size
    open(chk, 'w').write('#include <Multiverse.h>\n' + ''.join(f'const long sz_{n} = sizeof({n});\n' for n in names))
    r = subprocess.run([gcc, '-S', '-o', '-', chk], capture_output=True, text=True)
    if r.returncode == 0: asm = r.stdout; break
    bad = {int(x) - 2 for x in re.findall(r'sz\.c:(\d+):\d+: error', r.stderr)}
    if not bad: sys.exit(r.stderr[:2000])
    names = [n for i, n in enumerate(names) if i not in bad]
sizes = {}
for m in re.finditer(r'sz_(\w+):\s*\n\s*\.long\s+(\d+)', asm): sizes[m.group(1)] = int(m.group(2))
json.dump(sizes, open(os.path.join(out, 'mac_sizes.json'), 'w'), indent=0, sort_keys=True)
json.dump(protos, open(os.path.join(out, 'mac_traps.json'), 'w'), indent=1, sort_keys=True)
print(f'{len(decls)} declarations, {len(tnames)} struct/union types ({len(sizes)} sized), '
      f'{sum(len(v) for v in protos.values())} trap prototypes for {len(protos)} trap words, {len(pragmas)} register specs')
