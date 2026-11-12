#!/usr/bin/env python3
"""Run MacAPL headless in macemu: type APL lines into its session window, print the session.

    python3 run_macapl.py APP.bin [--input "1+2" --input "⍳5" ...] [-v]

MacAPL is launched without documents, so it opens a clear workspace. Once it is
idle at its prompt, each --input line is typed as key-down events followed by
Return, the next one when MacAPL is idle again. At the end the session
window's text (its TextEdit record) is printed, decoded from the APL font.
An input of ⌘ and a letter is a Command key instead (a menu command: ⌘S Save, ⌘A
Save As..., ⌘O Open...), and each --sf NAME answers one Standard File dialog, in
order, with that file on the volume (then Cancel). With --volume DIR the files stay.

Typing: each character is mapped to the APL-font byte that shows it, then to a
byte that MacAPL's own key table (gKeyMap, A5-$24E, read from the running
program) turns into that font byte, preferring one that is the same byte, and
then to the US keyboard key and modifiers (Shift, Option) that give that byte.
For example × is Option-hyphen and ÷ is Option-=. A character with no key on
the US keyboard is posted with its byte and no key code.

"Idle" means: the last IDLE event-loop passes (GetNextEvent to GetNextEvent)
made no Toolbox calls but the event loop's own, that is, the interpreter did
no work in between.
"""
import argparse, collections, os, shutil, struct, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.environ.get('MACEMU_DIR', HERE))   # MACEMU_DIR: another macemu.py, for testing
import macemu

try:
    sys.path.insert(0, os.path.dirname(HERE))
    from aplmap import APL as FONT_TO_UNICODE        # APL font byte -> Unicode
except ImportError:
    FONT_TO_UNICODE = {}

KEYMAP_OFFSET = -0x24E                              # gKeyMap, 256 bytes below A5
SESSION_KIND = 0x80                                 # windowKind of a session window

# The event loop's own traps (DoOneEvent between two GetNextEvents)
LOOP_TRAPS = {'_SetPort', '_GetPort', '_SystemTask', '_FrontWindow', '_GetWRefCon', '_TEIdle',
              '_GetMouse', '_PtInRect', '_GetCursor', '_SetCursor', '_InitCursor', '_GetNextEvent'}

# ... and HLock/HUnlock, which a suspended workspace does on every pass
LOOP_OS_TRAPS = {0xA029: '_HLock', 0xA02A: '_HUnlock'}
LOOP_TRAPS |= set(LOOP_OS_TRAPS.values())

# US keyboard: virtual key code -> (plain, shift, option, shift-option) characters
US_KEYS = {
    0x32: '`~\0`', 0x12: '1!¡⁄', 0x13: '2@™¤', 0x14: '3#£‹', 0x15: '4$¢›', 0x17: '5%∞ﬁ',
    0x16: '6^§ﬂ', 0x1A: '7&¶‡', 0x1C: '8*•°', 0x19: '9(ª·', 0x1D: '0)º‚', 0x1B: '-_–—',
    0x18: '=+≠±', 0x0C: 'qQœŒ', 0x0D: 'wW∑„', 0x0E: 'eE\0´', 0x0F: 'rR®‰', 0x11: 'tT†ˇ',
    0x10: 'yY¥Á', 0x20: 'uU\0¨', 0x22: 'iI\0ˆ', 0x1F: 'oOøØ', 0x23: 'pPπ∏', 0x21: '[{“”',
    0x1E: ']}‘’', 0x2A: '\\|«»', 0x00: 'aAåÅ', 0x01: 'sSßÍ', 0x02: 'dD∂Î', 0x03: 'fFƒÏ',
    0x05: 'gG©˝', 0x04: 'hH˙Ó', 0x26: 'jJ∆Ô', 0x28: 'kK˚', 0x25: 'lL¬Ò', 0x29: ';:…Ú',
    0x27: '\'"æÆ', 0x06: 'zZΩ¸', 0x07: 'xX≈˛', 0x08: 'cCçÇ', 0x09: 'vV√◊', 0x0B: 'bB∫ı',
    0x2D: 'nN\0˜', 0x2E: 'mMµÂ', 0x2B: ',<≤¯', 0x2F: '.>≥˘', 0x2C: '/?÷¿', 0x31: '  \xa0\xa0',
}
MODS = (0, 0x0200, 0x0800, 0x0A00)                  # none, shiftKey, optionKey, both
RETURN_KEY = (0x24, 0x0D)


def us_keyboard():
    """Mac Roman byte -> (key code, modifiers), for the keys of a US keyboard"""
    table = {}
    for code, chars in US_KEYS.items():
        for k, ch in enumerate(chars):
            if ch == '\0':
                continue                            # a dead key
            try:
                b = ch.encode('mac_roman')[0]
            except UnicodeEncodeError:
                continue
            table.setdefault(b, (code, MODS[k]))
    return table


class Typist:
    def __init__(self, keymap):
        self.keymap = keymap                        # typed byte -> font byte
        self.keys = us_keyboard()
        self.uni_to_font = {}                       # Unicode -> the font bytes that show it
        for b in range(256):
            if 0x20 <= b < 0x7F and b not in FONT_TO_UNICODE:
                u = chr(b)                          # plain ASCII is itself
            else:
                u = FONT_TO_UNICODE.get(b) or bytes([b]).decode('mac_roman')
            self.uni_to_font.setdefault(u, []).append(b)

    def key_for(self, ch):
        """(key code, modifiers, typed byte) for one character"""
        fonts = self.uni_to_font.get(ch)
        if not fonts:
            raise SystemExit('no APL font character for %r' % ch)
        best = None
        for f in fonts:
            cands = [b for b in range(256) if self.keymap[b] == f]
            typed = [b for b in cands if b in self.keys]
            # a key on the keyboard first, the byte that is itself first
            for rank, pool in ((0, [b for b in typed if b == f]), (1, typed), (2, cands)):
                if pool and (best is None or rank < best[0]):
                    best = (rank, pool[0])
        if best is None:
            raise SystemExit('no key gives %r (APL font byte %s)' % (ch, ' '.join('$%02X' % f for f in fonts)))
        b = best[1]
        code, mods = self.keys.get(b, (0, 0))
        return code, mods, b

    def events(self, line, when):
        if len(line) == 2 and line[0] == '⌘':      # a Command key: a menu command, no Return
            return [key_event(0, ord(line[1].lower()), 0x0100, when)]
        out = []
        for ch in line:
            code, mods, b = self.key_for(ch)
            out.append(key_event(code, b, mods, when))
        out.append(key_event(RETURN_KEY[0], RETURN_KEY[1], 0, when))
        return out


def key_event(code, char, mods, when):
    return struct.pack('>HIIIH', 3, (code << 8) | char, when, 0, mods | 0x0080)   # keyDown, btnState up


def decode(b, raw=False):
    if raw:
        return b.replace(b'\r', b'\n').decode('mac_roman')
    return ''.join('\n' if x == 0x0D else FONT_TO_UNICODE.get(x) or bytes([x]).decode('mac_roman') for x in b)


class Session:
    def __init__(self, app, volume, inputs, idle_passes=40, verbose=False):
        self.m = m = macemu.Mac(app, volume)
        m.max_idle = 1 << 62                        # our own idle test decides
        m.idle_hook = self.on_idle
        self.inputs = list(inputs)
        self.idle_passes = idle_passes
        self.verbose = verbose
        self.last = 0
        self.quiet = 0
        self.typist = None
        self.log = []                               # (line, session text before it)

    def session_te(self):
        """the TEHandle of the first session window, found through the window list"""
        m = self.m
        for w in m.windows:
            if m.r16(w + 108) == SESSION_KIND:
                for te in getattr(m, 'te_list', ()):
                    if te in m.handles and m.r32(m.te_ptr(te) + 82) == w:
                        return te
        return None

    def text(self):
        te = self.session_te()
        return self.m.te_text(te) if te else b''

    max_passes = 200_000                            # event-loop passes before giving up

    def on_idle(self, m):
        self.passes = getattr(self, 'passes', 0) + 1
        if self.passes > self.max_passes:
            raise macemu.StopRun('gave up: %d event-loop passes without becoming idle' % self.max_passes)
        names = [m.names.get(w & 0xFBFF, '') if w & 0x800 else LOOP_OS_TRAPS.get(w & 0xF9FF, '')
                 for w in m.trace[self.last:]]
        self.pass_names = names
        self.last = len(m.trace)
        if all(n in LOOP_TRAPS for n in names):
            self.quiet += 1
        else:
            self.quiet = 0
        if self.quiet < self.idle_passes:
            return
        self.quiet = 0
        if self.typist is None:
            self.typist = Typist(m.r(m.a5 + KEYMAP_OFFSET, 256))
        if not self.inputs:
            raise macemu.StopRun('done: idle at the prompt, no more input')
        line = self.inputs.pop(0)
        if self.verbose:
            print('[typing %r]' % line, file=sys.stderr)
        m.events.extend(self.typist.events(line, m.ticks))

    def run(self, max_insns):
        self.m.launch([])
        return self.m.run(max_insns)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('app', help='MacAPL as MacBinary')
    ap.add_argument('--input', '-i', action='append', default=[], help='an APL line to type (repeatable)')
    ap.add_argument('--sf', action='append', default=[],
                    help='a file name Standard File answers with, in order (repeatable); then Cancel')
    ap.add_argument('--volume', help='host directory for the Mac volume (default: an empty temporary one)')
    ap.add_argument('--idle', type=int, default=40, help='event-loop passes without work that count as idle')
    ap.add_argument('--max-insns', type=int, default=2_000_000_000)
    ap.add_argument('--raw', action='store_true', help='print the text as Mac Roman, not the APL font')
    ap.add_argument('-v', '--verbose', action='store_true', help='also print why it stopped and a trap count')
    a = ap.parse_args()
    vol = a.volume or tempfile.mkdtemp(prefix='macapl-vol-')
    s = Session(a.app, vol, a.input, a.idle, a.verbose)
    s.m.sf_queue = list(a.sf)
    try:
        why = s.run(a.max_insns)
    finally:
        if not a.volume:
            shutil.rmtree(vol, ignore_errors=True)
    sys.stdout.write(decode(s.text(), a.raw))
    if not s.text().endswith(b'\r'):
        sys.stdout.write('\n')
    if a.verbose or not why.startswith('done'):
        print('--- stopped:', why, file=sys.stderr)
    if a.verbose:
        m = s.m
        names = dict(m.names)
        try:                                        # OS trap names, for the summary only
            import json
            tj = json.load(open(os.path.join(os.path.dirname(HERE), 'traps.json')))['traps']
            for k, v in tj.items():
                names.setdefault(int(k, 16), '_' + v['name'])
        except (OSError, ValueError, KeyError):
            pass
        c = collections.Counter(names.get(w & 0xFBFF if w & 0x800 else w & 0xF9FF, '$%04X' % w) for w in m.trace)
        print('--- %d traps:' % len(m.trace), file=sys.stderr)
        for n, k in sorted(c.items(), key=lambda x: -x[1]):
            print('  %7d %s' % (k, n), file=sys.stderr)
    return 0 if why.startswith('done') else 1


if __name__ == '__main__':
    sys.exit(main())
