import sys, re
sys.path.insert(0, sys.argv[1]); from mw import *; from aplmap import decode
src, out_md = sys.argv[2], sys.argv[3]
d = open(src, 'rb').read()
REAL_PICS = {61: ('fig61.png', 'MacAPL keyboard layout'),
             300: ('fig300.png', 'A picture variable and its boolean matrix'),
             333: ('fig333.png', 'The function editor window')}
def code_line(t):
    # expand tabs so ⍝ comments line up
    if t.startswith('\t'): t = '      ' + t.lstrip('\t')
    if '\t' in t:
        a, b = t.split('\t', 1)
        t = a.ljust(32) + b.lstrip('\t').replace('\t', '  ')
    return t.rstrip()
def emph(t, fl):
    if not t.strip() or not (fl & 1 or fl & 2): return t
    m = re.match(r'^(\s*)(.*?)(\s*)$', t, re.S)
    mark = '***' if (fl & 3) == 3 else '**' if fl & 1 else '*'
    return m.group(1) + mark + m.group(2) + mark + m.group(3)
blocks = []          # ('code', line) | ('text', md) | ('blank',)
for e in entries(d, 0x12f82, 782):
    if e['h'] < 0:
        if e['i'] in REAL_PICS:
            f, alt = REAL_PICS[e['i']]
            blocks.append(('text', f'![{alt}](images/{f})'))
        continue
    if e['h'] == 0: continue  # ruler
    raw, runs = read_text(d, e['pos'], e['status'] & 8)
    segs = []
    for k, (pos, sz, fl, font) in enumerate(runs):
        end = runs[k+1][0] if k+1 < len(runs) else len(raw)
        t = decode(raw[pos:end], font == 242).replace('\n', '').replace('\xa0', ' ')
        if t: segs.append((t, sz, fl, font))
    text = ''.join(s[0] for s in segs)
    if not text.strip(): blocks.append(('blank',)); continue
    if all(f == 242 or not t.strip() for t, _, _, f in segs):
        blocks.append(('code', code_line(text))); continue
    vis = [s for s in segs if s[0].strip()]
    if all(s[1] == 18 for s in vis):
        lvl = '#' if e['i'] == 2 else '##' if vis[0][2] & 4 else '###'
        blocks.append(('text', f'{lvl} {text.strip()}')); continue
    if all(s[2] & 1 and s[1] == 10 for s in vis) and len(text) < 60:
        blocks.append(('text', f'#### {text.strip()}')); continue
    if re.match(r'^\s+-?\d+\s', text) and len(text) < 40:
        blocks.append(('pre', text.expandtabs(4).rstrip())); continue
    md, first = '', True
    for t, sz, fl, font in segs:
        if font == 242 and t.strip():
            lead = t[:len(t)-len(t.lstrip())]; trail = t[len(t.rstrip()):]
            md += lead + '`' + t.strip() + '`' + trail
        else:
            md += emph(t, fl)
    # definition rows: "`⍴B`\tShape of - ..."
    m = re.match(r'^(`[^`]+`)(?:\t+| {2,})(.*)$', md, re.S)
    if m: md = f'- {m.group(1)} — {m.group(2)}'
    md = re.sub(r'\t+', ' ', md)
    md = re.sub(r'(?<=\S) {3,}', '  ', md)
    blocks.append(('text', md.rstrip()))
# assemble: group code lines into fences; blank lines inside code kept if code continues
out, i = [], 0
while i < len(blocks):
    b = blocks[i]
    if b[0] in ('code', 'pre'):
        kind = b[0]; j = i; lines = []
        while j < len(blocks):
            if blocks[j][0] == kind: lines.append(blocks[j][1]); j += 1
            elif blocks[j][0] == 'blank':
                k = j
                while k < len(blocks) and blocks[k][0] == 'blank': k += 1
                if k < len(blocks) and blocks[k][0] == kind and k - j <= 1:
                    lines.append(''); j = k
                else: break
            else: break
        out += ['', '```apl' if kind == 'code' else '```', *lines, '```', '']; i = j
    elif b[0] == 'blank':
        out.append(''); i += 1
    else:
        if b[1].startswith('#'): out += ['', b[1], '']
        else: out += [b[1], '']
        i += 1
txt = '\n'.join(out)
txt = re.sub(r'\n{3,}', '\n\n', txt).strip() + '\n'
open(out_md, 'w', encoding='utf-8').write(txt)
print(len(txt.splitlines()), 'lines')
