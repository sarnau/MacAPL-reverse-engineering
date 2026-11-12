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
Two more kinds of input: "menu:ID:ITEM" clicks that menu item in the menu bar
(MenuSelect returns it if it is enabled; "menu!:ID:ITEM" even if not), and
"key:K" posts one key as it is, without the key map or Return (K: a character,
a code, or return, enter, tab, esc, backspace, space).

Dialogs: each --dialog answers, in order, the next modal dialog or alert:
  item:N           a click in the middle of item N (a control only if it is active)
  text:N:TEXT      select all of edit-text item N, then type TEXT (a key-down each)
  key:K            a key-down (K as for "key:" inputs), e.g. key:return
  list:CELL[,...]  clicks in the dialog's List Manager list: the first plain, the
                   others with Command; a CELL is a row (0 = the first) or the text
                   of the cell, with or without its one- or two-byte prefix
  alert:N          the item an alert returns (an alert without one: its default item)
  print:ok|cancel  the answer of the Print Manager's Page Setup or job dialog (else OK)
Every answer is one event that goes to the dialog's filterProc first, as the Toolbox
does, with a null event before it; MacAPL's list dialogs need their filters for
the List Manager. One ModalDialog call may take several answers (a list click, typing,
a dimmed button) until one of them makes it return an item. A ModalDialog with no
answer left stops the run. --show-dialogs then prints every dialog and alert shown
(its texts after ParamText, its buttons, check boxes [x] and radio buttons (*), edit
texts {...}), each item hit, each list after a click (* = selected), Standard File
answers, the windows left and why the run stopped. --show-printed prints the pages
printed to macemu's fake printer, one line per pen position, 6 pixels a column.

For example, to define a function through Commands > Edit Object... and run it:
    run_macapl.py APP.bin -i ⌘E -d text:3:FOO -d item:1 -i key:backspace -i key:backspace \
        -i key:backspace -i "Z←FOO X" -i "Z←X×2" -i ⌘L -i "FOO 21" --show-dialogs
(a new function's editor holds its name, hence the three backspaces; ⌘L closes the
editor, which defines the function).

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
        if line.startswith('key:'):                 # one key, as it is (no key map, no Return)
            return [key_event(0, parse_key(line[4:]), 0, when)]
        out = []
        for ch in line:
            code, mods, b = self.key_for(ch)
            out.append(key_event(code, b, mods, when))
        out.append(key_event(RETURN_KEY[0], RETURN_KEY[1], 0, when))
        return out


KEY_NAMES = {'return': 13, 'enter': 3, 'tab': 9, 'esc': 27, 'backspace': 8, 'space': 32}


def parse_key(k):
    if k.lower() in KEY_NAMES:
        return KEY_NAMES[k.lower()]
    if k.isdigit() and len(k) > 1:
        return int(k)
    return k.encode('mac_roman')[0]


def parse_dialog(spec):
    """a --dialog answer -> a macemu dialog_queue entry (see the module docstring)"""
    kind, _, rest = spec.partition(':')
    if kind == 'item':
        return ('item', int(rest))
    if kind == 'text':
        n, _, text = rest.partition(':')
        return ('text', int(n), text.encode('mac_roman'))
    if kind == 'key':
        return ('key', parse_key(rest))
    if kind == 'list':
        return ('list', [int(c) if c.isdigit() else font_bytes(c) for c in rest.split(',')])
    if kind == 'alert':
        return ('alert', int(rest))
    if kind == 'print':
        return ('print', rest.lower() in ('ok', 'yes', '1', ''))
    raise SystemExit('--dialog %r: expected item:N, text:N:TEXT, key:K, list:CELL[,CELL], alert:N or print:ok|cancel' % spec)


def font_bytes(text):
    """text in the APL font: each character to its first font byte"""
    out = bytearray()
    for ch in text:
        for b in range(256):
            u = FONT_TO_UNICODE.get(b) or (chr(b) if 0x20 <= b < 0x7F else bytes([b]).decode('mac_roman'))
            if u == ch:
                out.append(b); break
        else:
            out += ch.encode('mac_roman')
    return bytes(out)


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

    snapshot = b''                                  # the session text before the last input

    def text(self):
        """the session window's text; when there is none (closed, or Quit), the last seen"""
        te = self.session_te()
        return self.m.te_text(te) if te else self.snapshot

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
        self.snapshot = self.text()
        if line.startswith(('menu:', 'menu!:')):    # a click in the menu bar, MenuSelect's choice
            _, mid, item = line.split(':')
            m.menu_pick = (int(mid), int(item), line.startswith('menu!'))
            m.events.append(struct.pack('>HIIhhH', 1, 0, m.ticks, 10, 10, 0x0080))
            return
        m.events.extend(self.typist.events(line, m.ticks))

    def run(self, max_insns):
        self.m.launch([])
        return self.m.run(max_insns)


WINDOW_KINDS = {2: 'dialog', 128: 'session', 129: 'clipboard', 130: 'state indicator', 131: 'reference',
                132: 'function editor', 133: 'variable editor', 134: 'picture'}


def window_desc(m, w):
    kind = m.r16s(w + 108)
    th = m.r32(w + 134)
    title = m.pstr(m.r32(th) & 0xFFFFFF) if th in m.handles else b''
    return '%s "%s"' % (WINDOW_KINDS.get(kind, 'kind %d' % kind), decode(title))


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('app', help='MacAPL as MacBinary')
    ap.add_argument('--input', '-i', action='append', default=[], help='an APL line to type (repeatable)')
    ap.add_argument('--sf', action='append', default=[],
                    help='a file name Standard File answers with, in order (repeatable); then Cancel')
    ap.add_argument('--dialog', '-d', action='append', default=[],
                    help='a dialog answer, in order (repeatable): item:N, text:N:TEXT, key:K, '
                         'list:CELL[,CELL...], alert:N, print:ok|cancel')
    ap.add_argument('--show-dialogs', action='store_true', help='then print the dialogs and alerts shown')
    ap.add_argument('--show-printed', action='store_true', help='then print the pages printed')
    ap.add_argument('--volume', help='host directory for the Mac volume (default: an empty temporary one)')
    ap.add_argument('--idle', type=int, default=40, help='event-loop passes without work that count as idle')
    ap.add_argument('--max-insns', type=int, default=2_000_000_000)
    ap.add_argument('--raw', action='store_true', help='print the text as Mac Roman, not the APL font')
    ap.add_argument('-v', '--verbose', action='store_true', help='also print why it stopped and a trap count')
    a = ap.parse_args()
    vol = a.volume or tempfile.mkdtemp(prefix='macapl-vol-')
    s = Session(a.app, vol, a.input, a.idle, a.verbose)
    s.m.sf_queue = list(a.sf)
    s.m.dialog_queue = [parse_dialog(d) for d in a.dialog]
    try:
        why = s.run(a.max_insns)
    finally:
        if not a.volume:
            shutil.rmtree(vol, ignore_errors=True)
    sys.stdout.write(decode(s.text(), a.raw))
    if not s.text().endswith(b'\r'):
        sys.stdout.write('\n')
    m = s.m
    if a.show_dialogs:
        print('--- dialogs')
        for line in getattr(m, 'dialog_log', []):
            print(decode(line, raw=True))
        if m.dialog_queue:
            print('(answers left over: %r)' % (m.dialog_queue,))
    if a.show_printed:
        for k, page in enumerate(getattr(m, 'printed', []), 1):
            print('--- printed page %d' % k)
            blank = 0                               # three or more blank lines: counted
            for l in m.page_lines(page):
                if not l:
                    blank += 1; continue
                if blank:
                    sys.stdout.write('\n' * blank if blank < 3 else '[%d blank lines]\n' % blank)
                    blank = 0
                sys.stdout.write(decode(l, a.raw) + '\n')
    if a.show_dialogs:
        print('--- windows: ' + (', '.join(window_desc(m, w) for w in m.windows if m.r8(w + 110)) or 'none'))
        print('--- end: ' + why)
    ok = why.startswith('done') or why == 'exited'
    if a.verbose or not ok:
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
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
