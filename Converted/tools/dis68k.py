"""Disassemble MacAPL CODE/PACK/LDEF resources with capstone, annotating
A-line traps, SANE/Pack selectors, jump-table (A5) calls and local labels."""
import sys, os, json, struct, re
from capstone import Cs, CS_ARCH_M68K, CS_MODE_M68K_000, CS_MODE_BIG_ENDIAN
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from rsrc import parse
src, out, trapfile = sys.argv[1], sys.argv[2], sys.argv[3]
NJ = json.load(open(sys.argv[4])) if len(sys.argv) > 4 else {}
MODS = NJ.pop('_modules', {})
NAMES = {tuple(map(int, k.split(':'))): v for k, v in NJ.items()}
MODSTART = {(v['seg'], v['start']): f"Consulair Mac C library module {k.strip('_')} ({v['library'].split('/')[-1].replace('.data','')}, {v['size']} bytes)" for k, v in MODS.items()}
TJ = json.load(open(trapfile)); TRAPS = {int(k, 16): v['name'] for k, v in TJ['traps'].items()}
SEL = {int(k, 16): v for k, v in TJ['selectors'].items()}
TRAPS.update({0xA9F0: 'LoadSeg', 0xA9F1: 'UnloadSeg', 0xA9FF: 'Debugger', 0xABFF: 'DebugStr', 0xA9FE: 'PutScrap', 0xA9FD: 'GetScrap'})
FP_OPS = {0x00:'FOADD',0x02:'FOSUB',0x04:'FOMUL',0x06:'FODIV',0x08:'FOCMP',0x0A:'FOCPX',0x0C:'FOREM',0x0E:'FOZ2X',
          0x10:'FOX2Z',0x12:'FOSQRT',0x14:'FORTI',0x16:'FOTTI',0x18:'FOSCALB',0x1A:'FOLOGB',0x1C:'FOCLASS',
          0x01:'FOSETENV',0x03:'FOGETENV',0x05:'FOSETHV',0x07:'FOGETHV',0x09:'FOD2B',0x0B:'FOB2D',0x0D:'FONEG',
          0x0F:'FOABS',0x11:'FOCPYSGN',0x13:'FONEXT',0x15:'FOSETXCP',0x17:'FOPROCENTRY',0x19:'FOPROCEXIT',0x1B:'FOTESTXCP'}
FP_FMT = {0x0000:'ext',0x0800:'dbl',0x1000:'sgl',0x2000:'int',0x2800:'comp',0x3000:'long'}
ELEMS = {0x00:'FOLNX',0x02:'FOLOG2X',0x04:'FOLN1X',0x06:'FOLOG21X',0x08:'FOEXPX',0x0A:'FOEXP2X',0x0C:'FOEXP1X',
         0x0E:'FOEXP21X',0x8010:'FOXPWRI',0x8012:'FOXPWRY',0xC014:'FOCOMPOUND',0xC016:'FOANNUITY',0x18:'FOSINX',
         0x1A:'FOCOSX',0x1C:'FOTANX',0x1E:'FOATANX',0x20:'FORANDX'}
def trap_name(w):
    if w in TRAPS: return TRAPS[w]
    if w & 0x0800:  # toolbox: bit 10 = auto-pop
        n = TRAPS.get(0xA800 | (w & 0x03FF)); return n and n + (',autoPop' if w & 0x0400 else '')
    n = TRAPS.get(0xA000 | (w & 0x00FF))   # OS: bits 8-10 are flags
    if n:
        fl = [f for b, f in ((0x400, 'IMMED'), (0x200, 'SYS/ASYNC'), (0x100, 'CLEAR')) if w & b]
        return n + (',' + ','.join(fl) if fl else '')
    return None
R = {(t, i): (n, d) for t, i, n, d in parse(src)}
jt0 = R[('CODE', 0)][1]
jt_len = struct.unpack('>I', jt0[8:12])[0]
JT = {}  # A5 offset of entry -> (seg, off)
for k in range(jt_len // 8):
    off, _, seg, _ = struct.unpack('>HHHH', jt0[16+k*8:24+k*8])
    JT[32 + 8*k + 2] = (seg, off, k)
ENTRIES = {}
for a5, (seg, off, k) in JT.items(): ENTRIES.setdefault(seg, {})[off] = f'JT{k}'
md = Cs(CS_ARCH_M68K, CS_MODE_M68K_000 | CS_MODE_BIG_ENDIAN); md.detail = False
def disasm(code, origin, labels, seg=None, data=None):
    """linear sweep; returns list of (addr, bytes, text, comment). data maps an offset
    to (length, [(text, comment)...]) for bytes that are not instructions."""
    lines = []; pc = 0; prev = b''
    while pc < len(code):
        if data and pc in data:
            n, items = data[pc]
            for k, (txt, cmt, size) in enumerate(items):
                lines.append((pc, code[pc:pc + size], txt, cmt)); pc += size
            prev = b''; continue
        w = struct.unpack('>H', code[pc:pc+2])[0] if pc + 1 < len(code) else None
        if w is None: lines.append((pc, code[pc:pc+1], 'dc.b', '')); pc += 1; continue
        if w & 0xF000 == 0xA000:
            name = trap_name(w); cmt = ''
            if (prev[:2] == b'\x3f\x3c' and len(prev) == 4) or prev == b'\x42\x67':   # move.w #sel,-(sp) / clr.w -(sp)
                s = struct.unpack('>H', prev[2:4])[0] if len(prev) == 4 else 0
                if w == 0xA9EB: cmt = FP_OPS.get(s & 0xFF, '?') + '.' + FP_FMT.get(s & 0x3800, hex(s & 0x3800))
                elif w == 0xA9EC: cmt = ELEMS.get(s, '?')
                else:
                    f = SEL.get(w, {}).get(f'0x3f3c 0x{s:04x}')
                    if f: cmt = f
            elif prev[:1] == b'\x70' and len(prev) == 2:   # moveq #sel,d0
                f = SEL.get(w, {}).get(f'0x70{prev[1]:02x}')
                if f: cmt = f
            lines.append((pc, code[pc:pc+2], f'_{name}' if name else f'dc.w ${w:04X}', (f'trap ${w:04X}' + (f'  {cmt}' if cmt else '')))); prev = code[pc:pc+2]; pc += 2; continue
        ins = next(md.disasm(code[pc:pc+10], pc), None)
        if ins is None:
            lines.append((pc, code[pc:pc+2], f'dc.w ${w:04X}', '')); prev = code[pc:pc+2]; pc += 2; continue
        txt = f'{ins.mnemonic:8s} {ins.op_str}'.rstrip(); cmt = ''
        m = re.search(r'\$([0-9a-f]+)\(a5\)', ins.op_str)
        if m and ins.mnemonic in ('jsr', 'jmp', 'pea', 'lea'):
            a5 = int(m.group(1), 16)
            if a5 in JT:
                s, o, k = JT[a5]; cmt = f'-> CODE {s} {labels_global(s, o)}'
        if ins.mnemonic.startswith(('bsr', 'bra', 'b', 'db')) and re.fullmatch(r'\$[0-9a-f]+', ins.op_str.split(',')[-1].strip()):
            tgt = int(ins.op_str.split(',')[-1].strip()[1:], 16)
            if 0 <= tgt < len(code): labels.setdefault(tgt, f'sub_{tgt:04X}' if ins.mnemonic.startswith('bsr') else f'loc_{tgt:04X}')
        m = re.search(r'\$([0-9a-f]+)\(pc\)', ins.op_str)
        if m and ins.mnemonic in ('jsr', 'jmp'):
            tgt = int(m.group(1), 16)
            if 0 <= tgt < len(code): labels.setdefault(tgt, f'sub_{tgt:04X}' if ins.mnemonic == 'jsr' else f'loc_{tgt:04X}')
        lines.append((pc, bytes(ins.bytes), txt, cmt)); prev = bytes(ins.bytes); pc += ins.size
    return lines
def labels_global(seg, off):
    jt = ENTRIES.get(seg, {}).get(off)
    if (seg, off) in NAMES: return NAMES[(seg, off)]['primary'] + (f' ({jt})' if jt else '')
    return jt or f'+${off:04X}'
def render(lines, labels, header, seg=None):
    o = [header, '']
    for pc, b, txt, cmt in lines:
        if (seg, pc) in MODSTART: o += ['', '; ' + '-'*70, '; ' + MODSTART[(seg, pc)], '; ' + '-'*70]
        if pc in labels:
            nm = NAMES.get((seg, pc)); jt = ENTRIES.get(seg, {}).get(pc)
            o += ['', f'{labels[pc]}:' + (f'{"":24s}; {jt}' if nm and jt else '')]
            if nm: o += [f'{a}:' for a in nm['aliases']]
        # rewrite branch targets to labels
        m = re.search(r'\$([0-9a-f]+)$', txt)
        if m and re.match(r'(b[\w.]+|db[\w.]+)\s', txt):
            t = int(m.group(1), 16)
            if t in labels: txt = txt[:m.start()] + labels[t]
        m = re.match(r'(jsr|jmp)(\s+)\$([0-9a-f]+)\(pc\)$', txt)
        if m and int(m.group(3), 16) in labels: txt = f'{m.group(1)}{m.group(2)}{labels[int(m.group(3), 16)]}(pc)'
        hexb = b.hex()
        o.append(f'  {pc:06X}  {hexb:<20s} {txt:<40s}' + (f' ; {cmt}' if cmt else ''))
    return '\n'.join(l.rstrip() for l in o) + '\n'
# names of the PACK 0 / LDEF 0 routines, as in the reconstructed C (from the Ghidra loader)
PACK0_SELECTORS = ['Pack0_' + n for n in ('LActivate LAddColumn LAddRow LAddToCell LAutoScroll LCellSize LClick LClrCell LDelColumn '
                   'LDelRow LDispose LDoDraw LDraw LFind LGetCell LGetSelect LLastClick LNew LNextCell LRect LScroll '
                   'LSearch LSetCell LSetSelect LSize LUpdate').split()]
CODE_RES_NAMES = {('LDEF', 0): {0x0C: 'TextListDef'}, ('PACK', 0): {0x0C: 'Pack0_Dispatch', 0x2C: 'Pack0_RestoreState'}}
_pl = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'ghidra', 'MacAPLPackLdef.java')
if os.path.exists(_pl):
    for m in re.finditer(r'\{0x([0-9A-F]+)L, "(\w+)"', open(_pl).read()):
        CODE_RES_NAMES[('PACK', 0)].setdefault(int(m.group(1), 16), m.group(2))
os.makedirs(out, exist_ok=True)
summary = []
# CODE 0: jump table listing
o = ['; CODE 0 - jump table', f'; above A5: {struct.unpack(">I", jt0[0:4])[0]}  below A5: {struct.unpack(">I", jt0[4:8])[0]}  size: {jt_len}', '']
for a5, (s, off, k) in sorted(JT.items()):
    o.append(f'  JT{k:<4d} A5+${a5:04X}  -> CODE {s:>3}  offset ${off:04X}')
open(f'{out}/CODE_000_jumptable.txt', 'w').write('\n'.join(o) + '\n')
for (t, rid), (name, d) in sorted(R.items(), key=lambda x: (x[0][0], x[0][1])):
    if t == 'CODE' and rid == 255:
        o = ['; CODE 255 - not code: the A5-world initialization data that the Consulair runtime', ';   startup in CODE 1 loads with GetResource(\'CODE\', 255) to set up initialized globals.', '']
        for k in range(0, len(d), 16):
            ch = d[k:k+16]; o.append(f'  {k:06X}  {ch.hex(" "):<47s}  ' + ''.join(chr(c) if 32 <= c < 127 else '.' for c in ch))
        open(f'{out}/CODE_255_data.txt', 'w').write('\n'.join(o) + '\n'); summary.append(('CODE 255', len(d), 0, 0, 0, 'CODE_255_data.txt')); continue
    if t == 'CODE' and rid > 0:
        first, n = struct.unpack('>HH', d[:4]); code = d[4:]
        labels = {off: lab for off, lab in ENTRIES.get(rid, {}).items()}
        labels.update({o: v['primary'] for (s, o), v in NAMES.items() if s == rid})
        lines = disasm(code, 0, labels, rid)   # pass 1 collects labels
        lines = disasm(code, 0, labels, rid)
        hdr = f'; CODE {rid}  ({len(code)} bytes; first jump-table entry at A5+${first+32:04X}, {n} entries)\n; addresses are offsets from the start of the segment code (resource offset + 4)'
        for (s, o), v in NAMES.items():
            if s == rid: labels[o] = v['primary']
        open(f'{out}/CODE_{rid:03d}.s', 'w').write(render(lines, labels, hdr, rid))
        traps = sum(1 for l in lines if l[3].startswith('trap'))
        bad = sum(1 for l in lines if l[2].startswith('dc.w') and not l[3])
        summary.append((f'CODE {rid}', len(code), len(lines), traps, bad, f'CODE_{rid:03d}.s'))
    elif t in ('PACK', 'LDEF'):
        # the 12-byte code-resource header: bra.s entry; flags; type; id; version
        flags, rtype, hid, ver = struct.unpack('>H4shH', d[2:12])
        data = {2: (10, [(f'dc.w     ${flags:04X}', 'header: flags', 2),
                         (f"dc.b     '{rtype.decode('mac_roman')}'", 'header: resource type', 4),
                         (f'dc.w     {hid}', 'header: resource id', 2), (f'dc.w     {ver}', 'header: version', 2)])}
        labels = {0: 'entry'}
        names = CODE_RES_NAMES.get((t, rid), {})
        if (t, rid) == ('PACK', 0):
            # the selector table at $36: 26 word offsets from $36, indexed by selector/2
            tab = []
            for k, nm in enumerate(PACK0_SELECTORS):
                o = struct.unpack('>h', d[0x36 + 2 * k:0x38 + 2 * k])[0]
                tab.append((f'dc.w     ${o & 0xFFFF:04X}', f'selector {4 * k}: {nm} at ${0x36 + o:04X}', 2))
                names.setdefault(0x36 + o, nm)
            data[0x36] = (2 * len(tab), tab)
            labels[0x36] = 'selector_table'
        labels.update(names)
        lines = disasm(d, 0, labels, data=data); lines = disasm(d, 0, labels, data=data)
        fn = f'{t}_{rid}.s'
        hdr = f'; {t} {rid} ({len(d)} bytes)' + ('\n; reconstructed as C in Reconstructed/src/' + {'PACK': 'PACK0_listmgr.c', 'LDEF': 'LDEF0_textlist.c'}[t]
                                                if rid == 0 else '')
        open(f'{out}/{fn}', 'w').write(render(lines, labels, hdr))
        summary.append((f'{t} {rid}', len(d), len(lines), sum(1 for l in lines if l[3].startswith('trap')), sum(1 for l in lines if l[2].startswith('dc.w') and not l[3]), fn))
json.dump(summary, open(f'{out}/.summary.json', 'w'))
for s in summary: print(*s)
