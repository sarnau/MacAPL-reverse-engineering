"""Compile Reconstructed/resources/MacAPL.r with Consulair's RMaker 2.0, headless in
macemu, and compare every resource it makes with MacAPL's.

    python3 Reconstructed/resources/build.py [-v]

The run happens in Reconstructed/build/rmaker/, a volume holding RMaker (its resource
fork: RMaker reads its own menus, alerts and Path Manager PATH resource) and MacAPL.r
with CR line ends. RMaker is driven as a user would: Command-O (File > Compile...),
Standard File answers MacAPL.r, and RMaker writes MacAPL.rsrc (host file
MacAPL.rsrc.rsrc, the resource fork). An error alert stops the build with RMaker's
message and the source line it was reading.

Compared: type, id, name, attributes and data of each of MacAPL's resources other than
CODE, and that RMaker made nothing else. Exit status 0 when all are identical.
"""
import os, re, shutil, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools', 'macemu'))
import macemu
import make_rmaker
FILES = os.environ.get('CONSULAIR', os.path.expanduser('~/Downloads/Gato/other-versions/mac/consulair/files'))
RMAKER = os.path.join(FILES, 'Mac C', 'RMaker.bin')
SOURCE = os.path.join(HERE, 'MacAPL.r')
ORIG = os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc')
VOL = os.path.join(ROOT, 'Reconstructed', 'build', 'rmaker')
OUTPUT = os.path.join(VOL, 'MacAPL.rsrc.rsrc')     # the resource fork of Mac file MacAPL.rsrc


def setup(source=SOURCE, vol=VOL):
    shutil.rmtree(vol, ignore_errors=True)
    os.makedirs(vol)
    _, t, c, data, rsrc = macemu.read_macbinary(RMAKER)
    open(os.path.join(vol, 'RMaker'), 'wb').write(data)
    open(os.path.join(vol, 'RMaker.rsrc'), 'wb').write(rsrc)
    text = open(source, 'rb').read().replace(b'\r\n', b'\n').replace(b'\n', b'\r')
    open(os.path.join(vol, os.path.basename(source)), 'wb').write(text)


def rmaker(verbose=False, source=SOURCE, vol=VOL):
    """run RMaker on a source set up in vol; returns (stop reason, the text RMaker drew)"""
    m = macemu.Mac(RMAKER, vol)
    m.sf_queue = [os.path.basename(source)]
    m.launch()
    m.events.append(struct.pack('>HIIIH', 3, ord('o'), 0, 0, 0x0100))   # Command-O: Compile...
    why = m.run(2000000000)
    out = b''.join(m.output).decode('mac_roman')
    if verbose:
        print(out)
    return why, out


def describe(k):
    return '%s %d' % (k[0].decode('mac_roman'), k[1])


def compare():
    orig = {k: v for k, v in macemu.parse_resource_fork(open(ORIG, 'rb').read()).items() if k[0] != b'CODE'}
    made = macemu.parse_resource_fork(open(OUTPUT, 'rb').read())
    bytype, bad = {}, []
    for k in sorted(set(orig) | set(made), key=lambda k: (k[0], k[1])):
        o, n = orig.get(k), made.get(k)
        if o is None or n is None:
            why = 'missing from RMaker\'s output' if n is None else 'not in MacAPL'
        else:
            why = ', '.join(w for w, ok in (('attributes %d, MacAPL %d' % (n[0], o[0]), n[0] == o[0]),
                                            ('name %r, MacAPL %r' % (n[1], o[1]), n[1] == o[1]),
                                            ('data differs (%d bytes, MacAPL %d)' % (len(n[2]), len(o[2])), n[2] == o[2]))
                            if not ok)
        s = bytype.setdefault(k[0], [0, 0])
        s[0 if not why else 1] += 1
        if why:
            bad.append((k, why))
    return orig, made, bytype, bad


def main():
    setup()
    why, out = rmaker('-v' in sys.argv)
    alerts = re.findall(r'\[(?:Stop|Note|Caution)?Alert \d+\] ([^\n]*)', out)
    if alerts or not os.path.exists(OUTPUT):
        tail = out[:out.find('[StopAlert')] if '[StopAlert' in out else out
        print('RMaker failed: %s (%s)\n... %s' % ('; '.join(alerts) or 'no output', why, tail[-300:]))
        return 2
    orig, made, bytype, bad = compare()
    text, report = make_rmaker.generate()
    if text != open(SOURCE, encoding='ascii').read():
        print('note: MacAPL.r is not what make_rmaker.py writes now (edited by hand?)')
    model = {(t, rid): (how, why, m) for t, rid, how, why, m in report}
    for t, (same, differ) in sorted(bytype.items()):
        print('%-4s %3d identical%s' % (t.decode('mac_roman'), same, ', %d differ' % differ if differ else ''))
    for k, w in bad:
        how, why, m = model.get(k, (None, None, None))
        predicted = k in made and made[k][2] == m
        print('  %s: %s\n      %s%s' % (describe(k), w, why or 'no known reason',
              '; RMaker\'s bytes are the predicted ones' if predicted else '; NOT as predicted'))
    print('%d of MacAPL\'s %d non-CODE resources identical (type, id, name, attributes, data); RMaker made %d' % (
        sum(s for s, _ in bytype.values()), len(orig), len(made)))
    print('wrote', OUTPUT)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
