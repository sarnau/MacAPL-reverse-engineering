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


def run(app, lines, volume=None, sf=()):
    args = [sys.executable, os.path.join(EMU, 'run_macapl.py'), app]
    for l in lines:
        args += ['--input', l]
    for n in sf:
        args += ['--sf', n]
    if volume:
        args += ['--volume', volume]
    return subprocess.run(args, capture_output=True, text=True, cwd=EMU)


def original_app(tmp):
    orig = os.path.join(tmp, 'MacAPL.bin')
    fork = open(os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc'), 'rb').read()
    h = bytearray(128); h[1] = 6; h[2:8] = b'MacAPL'; h[65:73] = b'APPLAPLi'
    h[87:91] = len(fork).to_bytes(4, 'big')
    open(orig, 'wb').write(bytes(h) + fork + bytes((-len(fork)) % 128))
    return orig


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
