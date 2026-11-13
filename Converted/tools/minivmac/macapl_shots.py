#!/usr/bin/env python3
"""Screenshots of MacAPL 2.11 running on an emulated Mac Plus (scripted Mini vMac).

    python3 Converted/tools/minivmac/macapl_shots.py [--original] [--out DIR] [--only NAME ...]

Builds the scripted Mini vMac first if it is missing (setup_minivmac.sh, into
Reconstructed/build/minivmac), then:

  - a copy of the 400K System disk (Mac-C-boot.dsk from the Gato project; the original is
    never written) and an 800K HFS disk "MacAPL" with MacAPL, Reference and MacAPL Summary
    (hformat/hcopy -m), both in Reconstructed/build/minivmac/run/
  - one Mini vMac script ($MVM_SCRIPT, see AUTOMATE.h) per screenshot: boot, open the
    MacAPL disk in the Finder, double-click MacAPL, then that shot's steps; APL lines
    are turned into key presses (keymod MODS HEX) through PROBED, what each key with
    Shift/Option gives in MacAPL on this System (measured with --probe-keys; the
    System's Option-Shift layer is not a modern US one, so run_macapl.py's Typist,
    which assumes a modern US keyboard, would type some glyphs wrong)
  - runs Mini vMac on it, converts the PBM screen to PNG (512x342) and a 2x
    nearest-neighbour PNG (NAME@2x.png) in docs/screenshots/

The application is the rebuilt MacAPL (Reconstructed/build/MacAPL-rebuilt/MacAPL.bin,
built from source with Consulair Mac C), or with --original the 1987 application
(Extracted/MacAPL/MacAPL.rsrc); --out then defaults to Reconstructed/build/minivmac/original.

    python3 Converted/tools/minivmac/macapl_shots.py --explore STEPS.txt OUT.png

runs one ad-hoc script instead: the boot and launch steps, then the lines of STEPS.txt
(Mini vMac script commands, plus "apl TEXT" for an APL line with Return), and a final
shot to OUT.png. For finding coordinates.
"""
import argparse, os, shutil, struct, subprocess, sys, zlib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
BUILD = os.path.join(ROOT, 'Reconstructed', 'build', 'minivmac')
APP = os.path.join(BUILD, 'minivmac.app', 'Contents', 'MacOS', 'minivmac')
RUN = os.path.join(BUILD, 'run')
GATO = '/Users/sarnau/Downloads/Gato/other-versions/mac/reconstructed/native'
ROM = os.path.join(GATO, 'emulator', 'vMac.ROM')
BOOT_DISK = os.path.join(GATO, 'build', 'Mac-C-boot.dsk')
MVM_SRC = '/Users/sarnau/vMac/minivmac'
REBUILT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-rebuilt', 'MacAPL.bin')
ORIGINAL_RSRC = os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc')
DOCS = os.path.join(ROOT, 'MacAPL')          # Reference, MacAPL Summary (native files)
SHOTS = os.path.join(ROOT, 'docs', 'screenshots')

sys.path.insert(0, os.path.join(ROOT, 'Converted', 'tools'))
from aplmap import APL as FONT_TO_UNICODE    # noqa: E402  APL font byte -> Unicode

# Mac virtual key codes (Mini vMac's MKC_*)
KEY_RETURN, KEY_BACKSPACE = 0x24, 0x33


# --- the disk ------------------------------------------------------------------------

def crc16(b):
    """CRC-16/XMODEM, MacBinary II's header CRC"""
    c = 0
    for x in b:
        c ^= x << 8
        for _ in range(8):
            c = ((c << 1) ^ 0x1021) if c & 0x8000 else c << 1
    return c & 0xFFFF


def macbinary(name, ftype, creator, flags, data, rsrc):
    """a MacBinary II file (hcopy -m wants the header CRC)"""
    h = bytearray(128)
    n = name.encode('mac_roman')
    h[1] = len(n); h[2:2 + len(n)] = n
    h[65:69] = ftype; h[69:73] = creator; h[73] = flags
    h[83:87] = len(data).to_bytes(4, 'big'); h[87:91] = len(rsrc).to_bytes(4, 'big')
    h[122] = h[123] = 129
    h[124:126] = crc16(h[:124]).to_bytes(2, 'big')
    pad = lambda b: b + bytes((-len(b)) % 128)
    return bytes(h) + pad(data) + pad(rsrc)


def native_macbinary(path):
    """a host file with its resource fork and Finder info as MacBinary"""
    info = subprocess.run(['xattr', '-px', 'com.apple.FinderInfo', path],
                          capture_output=True, text=True, check=True).stdout.split()
    info = bytes(int(x, 16) for x in info)
    data = open(path, 'rb').read()
    rsrc = open(path + '/..namedfork/rsrc', 'rb').read()
    return macbinary(os.path.basename(path), info[0:4], info[4:8], info[8] & ~0x01, data, rsrc)


def app_macbinary(original):
    if original:
        return macbinary('MacAPL', b'APPL', b'APLi', 0x21, b'', open(ORIGINAL_RSRC, 'rb').read())
    if not os.path.exists(REBUILT):
        raise SystemExit('%s missing: python3 Reconstructed/consulair/link/build_app.py' % REBUILT)
    b = open(REBUILT, 'rb').read()                   # MacBinary I: re-wrap it
    dl, rl = struct.unpack('>II', b[83:91])
    d0 = 128 + dl + (-dl) % 128
    return macbinary('MacAPL', b[65:69], b[69:73], b[73], b[128:128 + dl], b[d0:d0 + rl])


def make_disks(original):
    os.makedirs(RUN, exist_ok=True)
    boot = os.path.join(RUN, 'System.dsk')
    shutil.copyfile(BOOT_DISK, boot)                 # a fresh copy each run
    disk = os.path.join(RUN, 'MacAPL.dsk')
    with open(disk, 'wb') as f:
        f.truncate(800 * 1024)
    env = {**os.environ, 'HOME': RUN}                 # hfsutils keep their state in ~/.hcwd
    hfs = lambda *a: subprocess.run(a, check=True, env=env, stdout=subprocess.DEVNULL)
    hfs('hformat', '-l', 'MacAPL', disk)
    files = {'MacAPL': app_macbinary(original),
             'Reference': native_macbinary(os.path.join(DOCS, 'Reference')),
             'MacAPL Summary': native_macbinary(os.path.join(DOCS, 'MacAPL Summary'))}
    hfs('hmount', disk)
    try:
        for name, mb in files.items():
            tmp = os.path.join(RUN, name.replace(' ', '_') + '.bin')
            open(tmp, 'wb').write(mb)
            hfs('hcopy', '-m', tmp, ':' + name)
            os.unlink(tmp)
    finally:
        hfs('humount')
    return boot, disk


# --- typing APL ----------------------------------------------------------------------

# What each key of the emulated Mac Plus keyboard gives in MacAPL's session window (the
# APL-font byte, after the System's key translation and MacAPL's gKeyMap), measured
# with --probe-keys on this System disk: per modifier, the bytes of PROBE_CODES in order.
# (The Option-Shift layer of this System differs from a modern US layout: e.g. the
# rotate glyph is Option-Shift-comma here, not Option-Shift-N.)
PROBE_CODES = [0x32, 0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x1A, 0x1C, 0x19, 0x1D, 0x1B, 0x18,
               0x0C, 0x0D, 0x0E, 0x0F, 0x11, 0x10, 0x20, 0x22, 0x1F, 0x23, 0x21, 0x1E, 0x2A,
               0x00, 0x01, 0x02, 0x03, 0x05, 0x04, 0x26, 0x28, 0x25, 0x29, 0x27,
               0x06, 0x07, 0x08, 0x09, 0x0B, 0x2D, 0x2E, 0x2B, 0x2F, 0x2C]
KEY_SPACE = 0x31
PROBED = {
    '-': '60313233343536373839302d3d71776572747975696f705b5d5c6173646667686a6b6c3b277a786376626e6d2c2e2f',
    's': '7e2140232425e9262a28295f2b51574552545955494f507b7d7c4153444647484a4b4c3a225a584356424e4d3c3e3f',
    'o': '60c1aa3ca23da43ea5bbbcd0ad3fb7aba87eb4ace9bf2ad2d4c78ca7b65fa9fac627c2c9bebdc58dc3ba7e7cb2b3d6',
    'so': 'd9dadbdcdddedfe0a1e1e22db1cee3abe5e6ace8e9afb8d3d5c881eaebecedeeeff0b2f2aef3f4c7d7f5f6f7f8f9c0',
}


def font_keys():
    """APL-font byte -> (modifiers, key code), the plainest key first"""
    keys = {0x20: ('-', KEY_SPACE)}
    for mods in ('-', 's', 'o', 'so'):
        for code, b in zip(PROBE_CODES, bytes.fromhex(PROBED[mods])):
            keys.setdefault(b, (mods, code))
    return keys


def font_byte(ch):
    """the APL-font byte that shows the Unicode character ch"""
    for b in range(0x20, 0x100):
        u = FONT_TO_UNICODE.get(b) or (chr(b) if b < 0x7F else bytes([b]).decode('mac_roman'))
        if u == ch and b in FONT_KEYS:
            return b
    raise SystemExit('no key for %r' % ch)


FONT_KEYS = font_keys()


def apl(line, ret=True):
    """Mini vMac commands that type an APL line (then Return)"""
    out = []
    for ch in line:
        mods, code = FONT_KEYS[font_byte(ch)]
        out.append('keymod %s %X' % (mods, code))
    if ret:
        out.append('key %X' % KEY_RETURN)
    return out


def probe_steps(dump):
    """type every key with each modifier (a Q after each) into the session; dump RAM"""
    out = ['mouse 500 300']
    for mods in ('-', 's', 'o', 'so'):
        out += ['keymod s C', 'keymod s 6', 'keymod s C', 'keymod s 6']     # QZQZ
        for code in PROBE_CODES:
            out += ['keymod %s %X' % (mods, code), 'keymod s C']
    return out + ['waitidle 20 600', 'dump ' + dump]


def probe_result(dump):
    ram = open(dump, 'rb').read()
    n = len(PROBE_CODES)
    for k in range(len(ram)):
        k = ram.find(b'QZQZ', k)
        if k < 0:
            break
        blk = ram[k:k + 4 * (4 + 2 * n)]
        rows = [blk[j * (4 + 2 * n):(j + 1) * (4 + 2 * n)] for j in range(4)]
        if all(r[:4] == b'QZQZ' and r[5::2] == b'Q' * n for r in rows):
            for mods, r in zip(('-', 's', 'o', 'so'), rows):
                print("    %r: '%s'," % (mods, r[4::2].hex()))
            return
    raise SystemExit('no complete probe text in RAM')


# --- the scripts ---------------------------------------------------------------------

# The Finder (on the boot disk), after boot: the MacAPL disk's icon, then MacAPL in its window
DISK_ICON = (472, 108)
APP_ICON = (110, 108)

BOOT = [
    'fast',
    'wait 900',
    'waitidle 30 1200',
]


def launch():
    return BOOT + [
        'mouse %d %d' % DISK_ICON, 'click', 'wait 10', 'cmd o',  # open the MacAPL disk
        'wait 120', 'waitidle 30 1200',
        'mouse %d %d' % APP_ICON, 'click', 'wait 10', 'cmd o',   # open MacAPL
        'wait 300', 'waitidle 60 3600',
    ]


def lines(*apl_lines, idle=40):
    out = []
    for l in apl_lines:
        out += apl(l) + ['waitidle %d 3600' % idle]
    return out


AWAY = 'mouse 500 20'    # the pointer out of the way: the right end of the menu bar


def define_avg():
    """Commands > Edit Object... (Command-E): a new function AVG in the function editor;
    Command-L closes the editor, which defines it"""
    return (['cmd e', 'wait 60', 'waitidle 20 600', 'type AVG', 'wait 10', 'ret', 'wait 60',
             'waitidle 20 600', 'key %X' % KEY_BACKSPACE, 'key %X' % KEY_BACKSPACE,
             'key %X' % KEY_BACKSPACE, 'wait 10']            # the editor starts with the name
            + apl('Z←AVG X') + apl('Z←(+/X)÷⍴X') + ['waitidle 20 600', 'cmd l', 'wait 30',
                                                    'waitidle 40 3600'])


def menu_pick(h, v):
    """choose the item at v of the menu whose title is at h"""
    return ['mouse %d 10' % h, 'down', 'wait 20', 'mouse %d %d' % (h, v), 'wait 20', 'up',
            'wait 60', 'waitidle 20 600']


APPLE, FILE, EDIT, COMMANDS = 20, 52, 90, 150     # menu titles (h)

SHOTS_DEF = [            # (name, description, steps after launch)
    ('startup', 'MacAPL just started: the session window of a clear workspace',
     [AWAY]),
    ('session', 'APL in the session window: iota, reshape, reduce, pi, reverse, a LENGTH ERROR',
     [AWAY] + lines('⍳10', 'A←3 4⍴⍳12', 'A', '+/A', '○1', "⌽'HELLO, WORLD'", '1 2+3 4 5')),
    ('edit-object', 'Commands > Edit Object...: the object list with the function AVG',
     [AWAY] + define_avg() + lines("T←'MacAPL 2.11'") + ['cmd e', 'wait 60', 'waitidle 20 600']),
    ('function-editor', 'The function editor with AVG, after running it in the session',
     [AWAY] + define_avg() + lines('AVG 1 2 3 4 10', 'AVG 2.5 3.5 7')
     + ['cmd e', 'wait 60', 'waitidle 20 600', 'type AVG', 'wait 10', 'ret', 'wait 60',
        'waitidle 20 600', 'mouse 240 44', 'down', 'wait 10', 'mouse 240 150', 'wait 10', 'up',
        'wait 30', AWAY]),
    ('about', 'Apple > About MacAPL...',
     menu_pick(APPLE, 27) + [AWAY]),
    ('commands-menu', 'The Commands menu pulled down',
     [AWAY] + lines('A←3 4⍴⍳12', '⍴A') + ['mouse %d 10' % COMMANDS, 'down', 'wait 20',
                                         'mouse %d 75' % COMMANDS, 'wait 30']),
    ('reference', 'Apple > APL Reference (Command-R), after typing the rho key into it',
     [AWAY, 'cmd r', 'wait 120', 'waitidle 30 1200'] + apl('⍴', ret=False)
     + ['wait 60', 'waitidle 20 600']),
]


def write_script(path, steps, shot):
    with open(path, 'w') as f:
        for s in steps + ['wait 30', 'waitidle 20 600', 'shot ' + shot, 'quit']:
            f.write(s + '\n')


def run_emulator(script, boot, disk):
    if not os.path.exists(APP):
        subprocess.run(['sh', os.path.join(HERE, 'setup_minivmac.sh'), MVM_SRC, ROM, BUILD], check=True)
    log = script + '.log'
    if os.path.exists(log):
        os.unlink(log)
    env = {**os.environ, 'MVM_SCRIPT': script, 'MVM_LOG': log}
    subprocess.run([APP, boot, disk], check=True, env=env, cwd=BUILD, timeout=900)


# --- PBM -> PNG ----------------------------------------------------------------------

def read_pbm(path):
    with open(path, 'rb') as f:
        assert f.readline().strip() == b'P4'
        w, h = map(int, f.readline().split())
        data = f.read()
    assert len(data) == (w + 7) // 8 * h, path
    return w, h, data


def write_png(path, w, h, data, scale=1):
    """1-bit PBM bits (1 = black) -> PNG (1-bit grayscale, 1 = white)"""
    row = (w + 7) // 8
    raw = bytearray()
    for y in range(h):
        bits = bytes(~b & 0xFF for b in data[y * row:(y + 1) * row])
        if scale != 1:
            px = ''.join(format(b, '08b') for b in bits)[:w]
            px = ''.join(c * scale for c in px)
            px += '0' * ((-len(px)) % 8)
            bits = bytes(int(px[i:i + 8], 2) for i in range(0, len(px), 8))
        for _ in range(scale):
            raw += b'\0' + bits
    chunk = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    png = (b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w * scale, h * scale, 1, 0, 0, 0, 0))
           + chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))
    open(path, 'wb').write(png)


def shoot(name, steps, out, boot_disk, disk, double=True):
    script = os.path.join(RUN, name + '.script')
    pbm = os.path.join(RUN, name + '.pbm')
    if os.path.exists(pbm):
        os.unlink(pbm)
    write_script(script, steps, pbm)
    run_emulator(script, boot_disk, disk)
    if not os.path.exists(pbm):
        raise SystemExit('%s: no screenshot (see %s.log)' % (name, script))
    w, h, data = read_pbm(pbm)
    write_png(out, w, h, data)
    if double:
        write_png(out[:-4] + '@2x.png', w, h, data, 2)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--original', action='store_true', help='the 1987 MacAPL instead of the rebuilt one')
    ap.add_argument('--out', help='output directory (default docs/screenshots)')
    ap.add_argument('--only', nargs='*', help='only these shots')
    ap.add_argument('--explore', nargs=2, metavar=('STEPS', 'PNG'))
    ap.add_argument('--no-launch', action='store_true', help='--explore: boot only, no MacAPL launch')
    ap.add_argument('--probe-keys', action='store_true', help='measure the PROBED key table again')
    ap.add_argument('--system', help='another System disk image to boot (copied first)')
    a = ap.parse_args()
    if a.system:
        global BOOT_DISK
        BOOT_DISK = a.system
    if a.probe_keys:
        boot, disk = make_disks(a.original)
        dump = os.path.join(RUN, 'probe.ram')
        shoot('probe', launch() + probe_steps(dump), os.path.join(RUN, 'probe.png'), boot, disk, double=False)
        probe_result(dump)
        return
    out = a.out or (os.path.join(BUILD, 'original') if a.original else SHOTS)
    if a.explore:
        steps = []
        for l in open(a.explore[0]).read().splitlines():
            steps += apl(l[4:]) if l.startswith('apl ') else [l]
        boot, disk = make_disks(a.original)
        shoot('explore', (BOOT if a.no_launch else launch()) + steps, a.explore[1], boot, disk, double=False)
        return
    os.makedirs(out, exist_ok=True)
    for name, desc, steps in SHOTS_DEF:
        if a.only and name not in a.only:
            continue
        boot, disk = make_disks(a.original)          # a fresh pair of disks per shot
        print('%-20s %s' % (name, desc))
        shoot(name, launch() + steps, os.path.join(out, name + '.png'), boot, disk)


if __name__ == '__main__':
    main()
