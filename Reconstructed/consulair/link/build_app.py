"""Put the rebuilt MacAPL together: the CODE resources the Consulair Linker made (link.py)
and every other resource from MacAPL's own file (menus, dialogs, fonts, strings, ...;
those are data, not compiled), and check it against the original.

    python3 Reconstructed/consulair/link/build_app.py [--rmaker]

Without options it is MacAPL's file exactly: CODE 0-46 and 255 from the link, and no
CODE 47 (MacAPL has none; a "MacAPL Key" file supplies it). --saver builds the
application with the saver inside: link.py --saver's link (CODE 10 compiled with
BUILTIN_SAVER, no key check), CODE 47 and the ALRT 326 the key file supplied, into
Reconstructed/build/MacAPL-saver/.

--rmaker takes the other resources from RMaker instead (Reconstructed/resources/build.py
compiles Reconstructed/resources/MacAPL.r with Consulair's RMaker) and writes
Reconstructed/build/MacAPL-rmaker/ instead.

Writes Reconstructed/build/MacAPL-rebuilt/: MacAPL.rsrc (the resource fork), MacAPL.bin
(MacBinary, type APPL, creator APLi, as the original) and, on macOS, MacAPL (a real file
with that resource fork and Finder info, for an emulator or a classic Mac).
"""
import os, struct, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools', 'macemu'))
import macemu
ORIG = os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc')
LINKED = os.path.join(ROOT, 'Reconstructed', 'build', 'consulair-link', 'MacAPL.rsrc')
OUT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-rebuilt')
RMAKER = '--rmaker' in sys.argv
SAVER = '--saver' in sys.argv
if SAVER:
    LINKED = os.path.join(ROOT, 'Reconstructed', 'build', 'consulair-link-saver', 'MacAPL.rsrc')
    OUT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-saver')
if RMAKER:
    OUT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-saver-rmaker' if SAVER else 'MacAPL-rmaker')
    RMADE = os.path.join(ROOT, 'Reconstructed', 'build', 'rmaker', 'MacAPL.rsrc.rsrc')
# --saver also adds ALRT 326 ("Save changes?", CODE 6 CloseWorkspace): MacAPL has only its
# items (DITL 327) and the key file supplied the alert. Its source of record is
# resources/SaveChanges.r (RMaker), which save_changes.py reads.
sys.path.insert(0, os.path.join(ROOT, 'Reconstructed', 'resources'))
import save_changes
FINDER = b'APPLAPLi' + b'\x21\x00' + bytes(22)      # type, creator, flags (bundle bit)


def macbinary(name, rsrc):
    h = bytearray(128)
    h[1] = len(name); h[2:2 + len(name)] = name
    h[65:73] = FINDER[:8]
    h[73] = FINDER[8]
    struct.pack_into('>II', h, 83, 0, len(rsrc))
    return bytes(h) + rsrc + bytes((-len(rsrc)) % 128)


def main():
    orig = macemu.parse_resource_fork(open(ORIG, 'rb').read())
    linked = macemu.parse_resource_fork(open(LINKED, 'rb').read())
    if RMAKER:
        subprocess.run([sys.executable, os.path.join(ROOT, 'Reconstructed', 'resources', 'build.py')])
        made = macemu.parse_resource_fork(open(RMADE, 'rb').read())
        res = {k: v for k, v in made.items() if k[0] != b'CODE'}
    else:
        res = {k: v for k, v in orig.items() if k[0] != b'CODE'}
    for k, v in linked.items():
        if k == (b'CODE', 47) and not SAVER:
            continue                            # MacAPL has no CODE 47: the key file does
        if k[0] == b'CODE':                     # the original's attributes and names
            res[k] = [orig[k][0], orig[k][1], v[2]] if k in orig else v
    if SAVER:
        res[(b'ALRT', 326)] = list(save_changes.alert())
    fork = macemu.build_resource_fork(res)
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'MacAPL.rsrc'), 'wb').write(fork)
    open(os.path.join(OUT, 'MacAPL.bin'), 'wb').write(macbinary(b'MacAPL', fork))
    app = os.path.join(OUT, 'MacAPL')
    if sys.platform == 'darwin':
        open(app, 'wb').close()
        open(app + '/..namedfork/rsrc', 'wb').write(fork)
        subprocess.run(['xattr', '-wx', 'com.apple.FinderInfo', FINDER.hex(), app], check=True)
    back = macemu.parse_resource_fork(fork)
    same = [k for k in orig if k in back and back[k][2] == orig[k][2] and back[k][:2] == orig[k][:2]]
    expected = [(b'CODE', 10)] if SAVER else []      # BUILTIN_SAVER: no key check, by design
    differ = [k for k in orig if k not in same and k not in expected]
    new = [k for k in back if k not in orig]
    codes = sum(1 for k in orig if k[0] == b'CODE')
    print('%d resources: %d of MacAPL\'s identical (%d CODE), %d differ, %d new %s' % (
        len(back), len(same), sum(1 for k in same if k[0] == b'CODE'), len(differ), len(new),
        ' '.join('%s %d' % (k[0].decode('mac_roman'), k[1]) for k in new)))
    if expected:
        print('CODE 10 differs from MacAPL by design (BUILTIN_SAVER: no "MacAPL Key" check)')
    if differ:
        print('differ:', ' '.join('%s %d' % (k[0].decode('mac_roman'), k[1]) for k in differ))
    print('wrote', OUT)
    return 1 if differ or codes - len(expected) != sum(1 for k in same if k[0] == b'CODE') else 0


if __name__ == '__main__':
    sys.exit(main())
