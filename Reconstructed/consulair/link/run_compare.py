"""Run the original and the rebuilt MacAPL headless (macemu) on the same APL lines and
compare their session windows' text.

    python3 Reconstructed/consulair/link/run_compare.py [LINE ...]

Without lines it types a standard set: arithmetic, errors, reshape, reduce, grade, the
circle functions, a system variable and a primitive this version lacks. Build the
rebuilt application first with link.py and build_app.py.

    python3 Reconstructed/consulair/link/run_compare.py --save

saves a workspace with the application that has the saver built in (link.py --saver,
build_app.py --saver) through File > Save As (Command-A), opens it in the original
MacAPL and in that application (Command-O) and compares what both show; and checks
that the original, without a "MacAPL Key", still saves nothing.

    python3 Reconstructed/consulair/link/run_compare.py --dialogs [-v] [NAME ...]

runs the dialog-driven parts of MacAPL (the menus, the About box, the Edit Object
dialog and the editor, the object-list dialogs, Copy Objects, printing to macemu's
fake printer, Page Setup and Page Format, Close and Quit) on both applications, with
the dialogs answered by run_macapl.py --dialog, and compares everything: the session,
the dialogs and alerts shown, the printed pages and the files written. Then the
"Save changes?" alert (ALRT 326) on Close: none without a key file, and Yes/No/Cancel
in the saver build and in the original with the key file (make key), which both carry
the reconstructed ALRT 326 that MacAPL itself lacks. -v prints every output.
"""
import os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
EMU = os.path.join(ROOT, 'Converted', 'tools', 'macemu')
sys.path.insert(0, EMU)
import macemu
REBUILT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-rebuilt', 'MacAPL.bin')
SAVER = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-saver', 'MacAPL.bin')
SAVE_LINES = ['A←2 3⍴⍳6', "B←'HELLO'", 'C←1.5 ¯2.25', 'D←1=1 0 1']
SHOW_LINES = ['A', 'B', 'C', 'D', '⍴A', 'A+1']
LINES = ['1+2', '2×3', '1 2 3+4', '1÷0', '2÷0.0', '1 2+3 4 5', 'X', '⍳5', 'A←2 3⍴⍳6', 'A',
         '2*10', '÷3', '1E300×1E300', '⎕VERSION', '+/⍳100', '⌽⍳5', '3○1', '⍋3 1 2', '2 2⍴4',
         '10⊥1 2 3', '1 0 1/⍳3', '×/⍳10']


def run(app, lines, volume=None, sf=(), dialogs=None):
    args = [sys.executable, os.path.join(EMU, 'run_macapl.py'), app]
    for l in lines:
        args += ['--input', l]
    for n in sf:
        args += ['--sf', n]
    if volume:
        args += ['--volume', volume]
    if dialogs is not None:
        for d in dialogs:
            args += ['--dialog', d]
        args += ['--show-dialogs', '--show-printed']
    return subprocess.run(args, capture_output=True, text=True, cwd=EMU)


def write_app(path, fork, name=b'MacAPL'):
    h = bytearray(128); h[1] = len(name); h[2:2 + len(name)] = name; h[65:73] = b'APPLAPLi'
    h[87:91] = len(fork).to_bytes(4, 'big')
    open(path, 'wb').write(bytes(h) + fork + bytes((-len(fork)) % 128))
    return path


def original_app(tmp):
    fork = open(os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc'), 'rb').read()
    return write_app(os.path.join(tmp, 'MacAPL.bin'), fork)


# The dialog tests: name, input lines, dialog answers, Standard File answers (see
# run_macapl.py). "menu:ID:ITEM" clicks a menu item; "menu!:..." even a disabled one.
FN = ['⌘E', 'key:backspace', 'key:backspace', 'key:backspace', 'Z←FOO X', 'Z←X×2', '⌘L']
FN_D = ['text:3:FOO', 'item:1']
OBJECTS = ['A←2 3⍴⍳6', "B←'HELLO'", 'C←1.5 ¯2']
DIALOG_TESTS = [
    ('about', ['menu:317:1', '1+1'], [], []),
    ('editor', FN + ['FOO 21', 'FOO ⍳3', '⎕NL 3',
                     '⌘E', '⌘L', '⌘Z',                   # FOO again, closed unchanged; ⌘Z: nothing
                     '⌘E',                                # a bad name: alert 344, Cancel
                     '⌘E', 'key:backspace', 'key:backspace', 'key:backspace', 'Z←BAR X', 'Z←(X',
                     '⌘L', '⌘Z',                          # syntax error: alert 349; Undo: alert 328, OK
                     '⎕NL 3', "V←'ABC'", '⌘E', 'XY', '⌘L', '1+1', '1+1', 'V', '⍴V'],
     FN_D + ['list:FOO', 'item:1', 'text:3:1BAD', 'item:1', 'item:2',
             'text:3:BAR', 'item:1', 'alert:1', 'alert:2', 'item:8', 'list:V', 'item:1'], []),
    ('expunge', OBJECTS + ['⌘U', '⎕NL 2', 'B'], ['list:B', 'item:1'], []),
    ('lock', OBJECTS + ['⌘K', '⎕NL 2', 'A', 'C', 'A←0', '⌘K'], ['list:A,C', 'item:1', 'item:2'], []),
    ('hide', OBJECTS + FN + ['⌘H', '⎕NL 2', '⎕NL 3', 'C', 'FOO 1'], FN_D + ['list:C,FOO', 'item:1'], []),
    ('copy', OBJECTS + ['⌘Y', 'menu!:320:5', '⎕NL 2'], ['list:B', 'item:1'], ['Other WS']),
    ('print text', OBJECTS + ['A', 'B', '⌘T'], [], []),
    ('print objects', OBJECTS + FN + ['⌘P', '⌘P'], FN_D + ['list:A,C,FOO', 'item:1', 'item:2'], []),
    ('page setup and format', OBJECTS + ['⌘G', '⌘F', '⌘F', '⌘P', '⌘T'],
     ['print:ok', 'item:3', 'item:5', 'item:7', 'text:9:Objects of TEST', 'item:1', 'item:2',
      'list:A,B', 'item:1', 'print:ok', 'print:cancel'], []),
    ('close', OBJECTS + ['⌘L'], [], []),
    ('quit', OBJECTS + ['⌘Q'], [], []),
]
SAVED = 'Saved WS'


def volume_files(vol):
    """the files a run left on the volume: name, size and a digest of each fork"""
    import hashlib
    out = []
    for f in sorted(os.listdir(vol)):
        p = os.path.join(vol, f)
        if f == '.finderinfo':
            out.append('  .finderinfo: ' + open(p, encoding='latin-1').read().strip().replace('\n', '; '))
        elif os.path.isfile(p):
            out.append('  %s: %d bytes, md5 %s' % (f, os.path.getsize(p), hashlib.md5(open(p, 'rb').read()).hexdigest()))
    return out


def dialog_run(app, lines, dialogs, sf, vol):
    r = run(app, lines, vol, sf, dialogs)
    text = r.stdout
    if r.returncode or r.stderr:
        text += '--- stopped: ' + (r.stderr.strip().splitlines() or ['?'])[-1] + '\n'
    files = volume_files(vol)
    return text + ('--- files\n' + '\n'.join(files) + '\n' if files else '')


def dialog_test(names, verbose):
    import tempfile
    failed = 0
    with tempfile.TemporaryDirectory() as tmp:
        orig = original_app(tmp)
        for name, lines, dialogs, sf in DIALOG_TESTS:
            if names and name not in names:
                continue
            outs = []
            for k, app in enumerate((orig, REBUILT)):
                vol = os.path.join(tmp, 'vol-%s-%d' % (name.replace(' ', '_'), k)); os.makedirs(vol)
                outs.append(dialog_run(app, lines, dialogs, sf, vol))
            same = outs[0] == outs[1]
            failed += not same
            if verbose or not same:
                print('=== %s (the rebuilt MacAPL)\n%s' % (name, outs[1]))
            if not same:
                print('--- the original MacAPL\n' + outs[0])
            print('%-22s %s' % (name + ':', 'identical' if same else 'DIFFERENT'))
        if not names or 'save' in names:
            failed += save_changes_test(tmp, orig, verbose)
    print('dialog tests: %s' % ('all identical' if not failed else '%d DIFFERENT' % failed))
    return 1 if failed else 0


def save_changes_test(tmp, orig, verbose):
    """Close of a changed workspace: "Save changes?" (ALRT 326, CODE 6 CloseWorkspace)"""
    lines = SAVE_LINES + ['⌘L']
    # the saver build and the key file (make key) both carry the reconstructed ALRT 326
    key = os.path.join(ROOT, 'Reconstructed', 'MacAPL Key.rsrc')
    cases = [                                  # name, app, key file?, answers
        ('original, no key file', orig, None, []),
        ('rebuilt, no key file', REBUILT, None, []),
        ('saver build: Yes', SAVER, None, ['alert:1']),
        ('saver build: No', SAVER, None, ['alert:2']),
        ('saver build: Cancel', SAVER, None, ['alert:3']),
        ('original + key file: Yes', orig, False, ['alert:1']),
    ]
    results, failed = {}, 0
    for name, app, keyfile, answers in cases:
        vol = os.path.join(tmp, 'vol-save-' + name.replace(' ', '_').replace(',', '').replace(':', '').replace('+', ''))
        os.makedirs(vol)
        if keyfile is not None:
            open(os.path.join(vol, 'MacAPL Key'), 'wb').close()
            open(os.path.join(vol, 'MacAPL Key.rsrc'), 'wb').write(open(key, 'rb').read())
        out = dialog_run(app, lines, answers, [SAVED], vol)
        saved = os.path.exists(os.path.join(vol, SAVED))
        loaded = ''
        if saved:                                # the original MacAPL opens what was saved
            loaded = run(orig, ['⌘O'] + SHOW_LINES, vol, [SAVED]).stdout
        results[name] = (out, saved, loaded)
        if verbose:
            print('=== close: %s\n%s' % (name, out) + ('--- the original MacAPL opens it\n' + loaded if loaded else ''))
        alert = [l for l in out.splitlines() if l.startswith('[Alert 326') or l.startswith('[Standard File')]
        print('%-40s %s; %s' % ('close, ' + name + ':', '; '.join(alert) or 'no alert',
                                'saved "%s", the original loads %s' % (SAVED, 'it' if 'HELLO' in loaded else 'NOTHING')
                                if saved else 'nothing saved'))
    want = {'original, no key file': False, 'rebuilt, no key file': False,
            'saver build: Yes': True, 'saver build: No': False, 'saver build: Cancel': False,
            'original + key file: Yes': True}
    for name, w in want.items():
        out, saved, loaded = results[name]
        if saved != w or (saved and 'HELLO' not in loaded):
            failed += 1
            print('close, %s: UNEXPECTED (saved: %s)' % (name, saved))
    if results['original, no key file'][0] != results['rebuilt, no key file'][0]:
        failed += 1
        print('close: the original and the rebuilt MacAPL DIFFER')
    a, b = results['saver build: Yes'], results['original + key file: Yes']
    if a[2] != b[2]:
        failed += 1
        print('close: what the saver build and the key file saved loads DIFFERENTLY')
    fa = [l for l in a[0].splitlines() if l.startswith('  ' + SAVED + ':')]
    fb = [l for l in b[0].splitlines() if l.startswith('  ' + SAVED + ':')]
    print('close: the saver build and the key file wrote %s files (%s)' % (
        'the same' if fa == fb else 'DIFFERENT', '; '.join(fa + fb)))
    return failed


def save_test():
    """the saver build saves; the original and the saver build load it back"""
    with tempfile.TemporaryDirectory() as tmp:
        orig = original_app(tmp)
        vol = os.path.join(tmp, 'vol'); os.makedirs(vol)
        run(SAVER, SAVE_LINES + ['⌘A'], vol, ['Test WS'])
        path = os.path.join(vol, 'Test WS')
        saved = os.path.exists(path) and os.path.getsize(path)
        a = run(orig, ['⌘O'] + SHOW_LINES, vol, ['Test WS'])
        b = run(SAVER, ['⌘O'] + SHOW_LINES, vol, ['Test WS'])
        vol2 = os.path.join(tmp, 'vol2'); os.makedirs(vol2)
        run(orig, SAVE_LINES + ['⌘A'], vol2, ['Test WS'])
        refused = not os.listdir(vol2) or os.listdir(vol2) == ['.finderinfo']
    print(a.stdout)
    ok = bool(saved) and a.stdout == b.stdout and a.returncode == b.returncode == 0 \
        and 'HELLO' in a.stdout and refused
    print('saved %s bytes; the original MacAPL %s; the original without a key file %s' % (
        saved or 'no', 'loads it as the saver build does' if a.stdout == b.stdout else 'shows something else',
        'saves nothing' if refused else 'SAVED A FILE'))
    return 0 if ok else 1


def main():
    if '--save' in sys.argv:
        return save_test()
    if '--dialogs' in sys.argv:
        args = [a for a in sys.argv[1:] if a not in ('--dialogs', '-v')]
        return dialog_test(args, '-v' in sys.argv)
    lines = sys.argv[1:] or LINES
    with tempfile.TemporaryDirectory() as tmp:
        orig = original_app(tmp)
        a, b = run(orig, lines), run(REBUILT, lines)
    print(b.stdout)
    same = a.stdout == b.stdout and a.returncode == b.returncode == 0
    print('%d lines: the rebuilt MacAPL\'s session text is %s' % (
        len(lines), 'identical to the original\'s' if same else 'DIFFERENT from the original\'s'))
    if not same:
        print('--- original ---\n' + a.stdout + a.stderr[-2000:])
    return 0 if same else 1


if __name__ == '__main__':
    sys.exit(main())
