"""Write consulair/Globals.c: every A5 global of MacAPL in A5 order, as one Consulair
module, from src/globals.c.

The Consulair Linker gives a module's globals ascending A5 offsets in definition order,
modules below the ones linked before them, the library's 256 bytes (QD) at the top.
MacAPL's application globals fill A5-$12BC .. A5-$104 (CODE 0's belowA5 is $12BC; from
-$104 up is the library's: QD, then the QuickDraw globals), and
CODE 255 lists their initial values in ascending order: one module. Each global is
declared with the size the next one's offset leaves it (alignment padding included);
the initialised ones keep their element type, since that decides CODE 255's records
(one per non-zero char, short or long).

    python3 Reconstructed/consulair/link/make_globals.py
"""
import os, re
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
SRC = os.path.join(ROOT, 'Reconstructed', 'src', 'globals.c')
OUT = os.path.join(ROOT, 'Reconstructed', 'consulair', 'Globals.c')
END = -0x104                                  # where the library's globals start (its QD, src/'s gQD)
TYPES = {'CharClass': 'short'}                # src/ typedefs in Consulair's terms


def main():
    src = open(SRC).read()
    items = []
    for m in re.finditer(r'/\* A5-\$([0-9A-Fa-f]+) ?(.*?)\*/\n([^;]*?);', src, re.S):
        decl = ' '.join(m.group(3).split())
        init = None
        if '=' in decl:
            decl, init = [s.strip() for s in decl.split('=', 1)]
        items.append((-int(m.group(1), 16), ' '.join(m.group(2).split()), decl, init))
    items = sorted(i for i in items if i[0] < END)
    out = ['/* Globals.c - MacAPL\'s A5 globals in A5 order, one Consulair module (generated',
           ' * by link/make_globals.py from src/globals.c). Each uninitialised global is a',
           ' * block of the size the next offset leaves it; its type in src/ is in the comment.',
           ' * The initialised ones keep their element type: CODE 255 has one record per',
           ' * non-zero element, its kind (byte, word) the element\'s. */', '']
    for i, (off, note, decl, init) in enumerate(items):
        size = (items[i + 1][0] if i + 1 < len(items) else END) - off
        name = re.search(r'(\w+)\s*(\[[^\]]*\])*$', decl).group(1)
        out.append('/* A5-$%X %s%s */' % (-off, decl, (': ' + note.replace('*/', '* /')) if note else ''))
        if init is None:
            out.append('char %s[%d];' % (name, size) if size != 1 else 'char %s;' % name)
            continue
        base = decl.split()[0] if not decl.startswith('unsigned') else 'unsigned char'
        base = TYPES.get(base, base)
        dims = re.findall(r'\[(\d+)\]', decl)
        el = {'char': 1, 'unsigned char': 1, 'short': 2, 'long': 4}[base]
        n = int(dims[0]) if dims else 1
        out.append('%s %s%s = %s;' % (base, name, '[%d]' % n if dims else '', init))
        gap = size - n * el
        if gap > 1 or gap == 1 and el == 1 and i + 1 < len(items) and items[i + 1][3] is not None:
            # unreferenced space up to the next global (the compiler pads only to even)
            out.append('/* A5-$%X: %d bytes no instruction refers to */' % (-(off + n * el), gap))
            out.append('char gUnused%X[%d];' % (-(off + n * el), gap))
    open(OUT, 'w').write('\n'.join(out) + '\n')
    print(len(items), 'globals,', -items[0][0] + END, 'bytes')


main()
