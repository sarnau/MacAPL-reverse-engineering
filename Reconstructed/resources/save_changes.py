"""ALRT 326, "Save changes?" (kAlertSaveChanges), from its RMaker source SaveChanges.r.

MacAPL calls Alert(326) on Close of a changed workspace but doesn't have the resource;
the "MacAPL Key" file supplied it. tools/make_key.py (the key file) and
consulair/link/build_app.py --saver (the application with the saver built in) take it
from here:

    import save_changes
    attrs, name, data = save_changes.alert()      # (0x20, b'Chg', 12 bytes)

Run on its own, it compiles SaveChanges.r with Consulair's RMaker (in macemu, like
build.py) and checks that RMaker's ALRT 326 is exactly what alert() reads:

    python3 Reconstructed/resources/save_changes.py
"""
import os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SOURCE = os.path.join(HERE, 'SaveChanges.r')


def alert(source=SOURCE):
    """(attributes, name, data) of the ALRT in the RMaker source: the lines after
    'TYPE ALRT' that aren't comments are 'name,id (attrs)', the rectangle (top left
    bottom right), the DITL id and the stages in hex"""
    lines = open(source, encoding='mac_roman').read().splitlines()
    body = [l.strip() for l in lines[lines.index('TYPE ALRT') + 1:] if l.strip() and not l.startswith('*')]
    m = re.fullmatch(r'(\w*),(-?\d+)(?: \((\d+)\))?', body[0])
    name, rid, attrs = m.group(1).encode('mac_roman'), int(m.group(2)), int(m.group(3) or 0)
    assert rid == 326, rid
    rect = [int(x) for x in body[1].split()]
    data = struct.pack('>4hhH', *rect, int(body[2]), int(body[3], 16))
    return attrs, name or None, data


def check():
    sys.path.insert(0, HERE)
    import build
    import macemu
    vol = os.path.join(build.ROOT, 'Reconstructed', 'build', 'rmaker-alert')
    build.setup(SOURCE, vol)
    why, out = build.rmaker(source=SOURCE, vol=vol)
    made = macemu.parse_resource_fork(open(os.path.join(vol, 'SaveChanges.rsrc.rsrc'), 'rb').read())
    mine = alert()
    theirs = made.get((b'ALRT', 326))
    same = theirs is not None and (theirs[0], theirs[1], theirs[2]) == mine and len(made) == 1
    print('ALRT 326 from RMaker: %s' % ('identical to save_changes.alert(): %s' % mine[2].hex()
                                         if same else 'DIFFERENT: %r vs %r (%s)' % (theirs, mine, why)))
    return 0 if same else 1


if __name__ == '__main__':
    sys.exit(check())
