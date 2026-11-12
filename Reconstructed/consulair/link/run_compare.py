"""Run the original and the rebuilt MacAPL headless (macemu) on the same APL lines and
compare their session windows' text.

    python3 Reconstructed/consulair/link/run_compare.py [LINE ...]

Without lines it types a standard set: arithmetic, errors, reshape, reduce, grade, the
circle functions, a system variable and a primitive this version lacks. Build the
rebuilt application first with link.py and build_app.py.
"""
import os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
EMU = os.path.join(ROOT, 'Converted', 'tools', 'macemu')
sys.path.insert(0, EMU)
import macemu
REBUILT = os.path.join(ROOT, 'Reconstructed', 'build', 'MacAPL-rebuilt', 'MacAPL.bin')
LINES = ['1+2', '2×3', '1 2 3+4', '1÷0', '2÷0.0', '1 2+3 4 5', 'X', '⍳5', 'A←2 3⍴⍳6', 'A',
         '2*10', '÷3', '1E300×1E300', '⎕VERSION', '+/⍳100', '⌽⍳5', '3○1', '⍋3 1 2', '2 2⍴4',
         '10⊥1 2 3', '1 0 1/⍳3', '×/⍳10']


def run(app, lines):
    args = [sys.executable, os.path.join(EMU, 'run_macapl.py'), app]
    for l in lines:
        args += ['--input', l]
    return subprocess.run(args, capture_output=True, text=True, cwd=EMU)


def main():
    lines = sys.argv[1:] or LINES
    with tempfile.TemporaryDirectory() as tmp:
        orig = os.path.join(tmp, 'MacAPL.bin')
        fork = open(os.path.join(ROOT, 'Extracted', 'MacAPL', 'MacAPL.rsrc'), 'rb').read()
        h = bytearray(128); h[1] = 6; h[2:8] = b'MacAPL'; h[65:73] = b'APPLAPLi'
        h[83:87] = bytes(4); h[87:91] = len(fork).to_bytes(4, 'big')
        open(orig, 'wb').write(bytes(h) + fork + bytes((-len(fork)) % 128))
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
