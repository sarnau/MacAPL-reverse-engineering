"""Link the Consulair objects into MacAPL with Consulair Linker 5.01, headless, and
compare the result with MacAPL.

    python3 Reconstructed/consulair/link/link.py [--compile]

Objects come from the work folder (CONSULAIR_WORK, default Reconstructed/build/consulair);
--compile first compiles every consulair/CODEnn.c and Globals.c there. The link happens
in Reconstructed/build/consulair-link/, a volume holding the linker, Standard Library and
the objects; MacAPL.Link there is the link file:

    /Start Quickstart          (entry 0: Standard Library's QUICKSTART at CODE 1 $0000)
    Standard Library           (CODE 1 $0000-$0A04: the runtime, START .. Dec2X)
    Globals                    (A5-$12BC .. -$104, and CODE 255)
    CODE01                     (CODE 1 from $0A04)
    /Segment  CODE02  ...  /Segment  CODE46  /Segment  CODE47  /End

CODE 9 and CODE 12 are library glue: lib/Glue.c and lib/PrLink.Asm, built by
lib/build.py into Reconstructed/build/consulair-lib (run it first; --stubs links the
old stand-ins STUB09/STUB12 instead). CODE 47 is not in MacAPL's file; consulair/CODE47.c is
a new saver in its place. MacAPL looks for it in a "MacAPL Key" file and disables Save
without one; --saver links an application with the saver built in (BUILTIN_SAVER) and
no key check, into Reconstructed/build/consulair-link-saver/.
"""
import os, sys, shutil, struct, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools', 'macemu'))
import consulair
CONS = os.path.join(ROOT, 'Reconstructed', 'consulair')
WORK = os.environ.get('CONSULAIR_WORK', os.path.join(ROOT, 'Reconstructed', 'build', 'consulair'))
VOL = os.path.join(ROOT, 'Reconstructed', 'build', 'consulair-link')
# --saver: the saver (CODE 47) is part of the application, so CODE 10 is compiled with
# BUILTIN_SAVER (no "MacAPL Key" check) into its own folder, and the link goes to its own
# volume. Only CODE 10 depends on the define.
SAVER = '--saver' in sys.argv
SAVER_DEFINES = ['BUILTIN_SAVER']
SAVER_WORK = WORK + '-saver'
if SAVER:
    VOL = os.path.join(ROOT, 'Reconstructed', 'build', 'consulair-link-saver')
FILES = os.environ.get('CONSULAIR', os.path.expanduser('~/Downloads/Gato/other-versions/mac/consulair/files'))
LINKER = os.path.join(FILES, 'Mac C', 'Link.bin')
SEGMENTS = [n for n in range(2, 48)]
LIBWORK = os.path.join(ROOT, 'Reconstructed', 'build', 'consulair-lib')
STUBS = {9: 'STUB09', 12: 'STUB12'} if '--stubs' in sys.argv else {9: 'Glue', 12: 'PrLink'}


def objects():
    return ['Globals', 'CODE01'] + [STUBS.get(n, 'CODE%02d' % n) for n in SEGMENTS]


def sources():
    for name in objects():
        if name in ('Glue', 'PrLink'):
            continue                            # lib/build.py builds these
        p = os.path.join(CONS, name + '.c')
        yield name, p if os.path.exists(p) else os.path.join(HERE, name + '.c')


def link_file():
    lines = ['/Start Quickstart', '', 'Standard Library', 'Globals', 'CODE01']
    for n in SEGMENTS:
        lines += ['/Segment', STUBS.get(n, 'CODE%02d' % n)]
    return '\r'.join(lines + ['/End']) + '\r'


def runtime_library():
    """Standard Library without the modules of its last object file, STDFILE.REL
    (STDFILE_GLOBALS, SFGETFILE, SFPUTFILE, SFPPUTFILE, SFPGETFILE). MacAPL's SFGetFile
    and SFPutFile are CODE 9's glue, and the linker rejects a second definition of
    either, so the library Leptonic linked into CODE 1 had no Standard File modules
    (IMLib.Doc: Standard File moved into the Standard Library with 5.0). A LIB1 file is
    a table of its object files (type 1 records), then their modules (type 2) in that
    order, then a zero word; the table is kept."""
    d = open(os.path.join(FILES, 'Mac C Toolkit', 'Standard Library.Rel.data'), 'rb').read()
    p = 4
    while p + 6 <= len(d):
        typ, ln = struct.unpack('>HI', d[p:p + 6])
        if typ == 2 and d[p + 7:p + 7 + d[p + 6]] == b'STDFILE_GLOBALS':
            return d[:p] + d[-2:]
        p += 6 + ln
    raise ValueError('no STDFILE_GLOBALS in Standard Library')


def setup():
    os.makedirs(VOL, exist_ok=True)
    if not os.path.exists(os.path.join(VOL, 'Link.rsrc')):   # the linker reads its own file
        _, t, c, data, rsrc = consulair.macemu.read_macbinary(LINKER)
        open(os.path.join(VOL, 'Link'), 'wb').write(data)
        open(os.path.join(VOL, 'Link.rsrc'), 'wb').write(rsrc)
    open(os.path.join(VOL, 'Standard Library.Rel'), 'wb').write(runtime_library())
    for name in objects():
        src = os.path.join(LIBWORK if name in ('Glue', 'PrLink') else
                           SAVER_WORK if SAVER and name == 'CODE10' else WORK, name + '.Rel')
        shutil.copy(src, os.path.join(VOL, name + '.Rel'))
    open(os.path.join(VOL, 'MacAPL.Link'), 'w', newline='').write(link_file())
    for f in ('MacAPL', 'MacAPL.rsrc', 'MacAPL.MAP'):
        if os.path.exists(os.path.join(VOL, f)):
            os.remove(os.path.join(VOL, f))


RUN = r'''
import sys, struct; sys.path.insert(0, %(emu)r)
import macemu
class M(macemu.Mac):
    presses = 0
    def t_GetNextEvent(self, mask, ev):        # an error message waits for OK: press Return
        if self.idle and self.idle %% 200 == 0 and self.presses < 3 and not self.events:
            self.presses += 1
            self.events.append(struct.pack('>HIIIH', 3, 0x0D, self.ticks, 0, 0))
        return macemu.Mac.t_GetNextEvent(self, mask, ev)
m = M(%(linker)r, %(vol)r)
m.sf_queue = ['MacAPL.Link']; m.launch(['MacAPL.Link'])
r = m.run(2000000000)
out = b''.join(m.output).decode('mac_roman')
print(out[out.find('Errors'):] if 'Errors in Linking' in out else 'no linking errors')
'''


def main():
    if '--compile' in sys.argv:
        for name, path in sources():
            rel, errs, why = consulair.compile_c(path, WORK)
            print('%-8s %s' % (name, '%d bytes' % len(rel) if rel else 'FAILED: ' + (errs or why)))
    if SAVER:
        rel, errs, why = consulair.compile_c(os.path.join(CONS, 'CODE10.c'), SAVER_WORK, SAVER_DEFINES)
        print('CODE10 with %s: %s' % (', '.join(SAVER_DEFINES), '%d bytes' % len(rel) if rel else 'FAILED: ' + (errs or why)))
    setup()
    subprocess.run([sys.executable, '-c', RUN % dict(emu=os.path.join(ROOT, 'Converted', 'tools', 'macemu'),
                                                    linker=LINKER, vol=VOL)], check=True)
    rsrc = os.path.join(VOL, 'MacAPL.rsrc')
    if os.path.exists(rsrc) and not SAVER:
        subprocess.run([sys.executable, os.path.join(HERE, 'compare_link.py'), rsrc], check=True)
    elif os.path.exists(rsrc):
        print('linked into', rsrc, '(CODE 10 differs from MacAPL by design; not compared)')


if __name__ == '__main__':
    main()
