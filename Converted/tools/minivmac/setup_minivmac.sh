#!/bin/sh
# Build the scripted Mini vMac (used by macapl_shots.py; copied from the Defender of the Crown project).
#   setup_minivmac.sh <Mini vMac source tree (with src/, cfg/, Makefile)> <Mac Plus ROM> <output dir>
# Copies the tree, flattens src/ subfolders, hooks AUTOMATE.h into the Cocoa glue
# (Automate_Tick() once per emulated tick; host mouse and keyboard ignored while a script
# runs), enables run-in-background, disables debug
# logging, builds and ad-hoc signs minivmac.app, and copies the ROM as vMac.ROM.
set -e
SRC="$1"; ROM="$2"; OUT="$3"
HERE="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$OUT"
cp -R "$SRC/src" "$SRC/cfg" "$SRC/Makefile" "$OUT/"
mkdir -p "$OUT/bld"
cd "$OUT"
find src -mindepth 2 -type f \( -name '*.c' -o -name '*.h' -o -name '*.m' -o -name '*.icns' \) -exec cp -n {} src/ \;
cp "$HERE/AUTOMATE.h" src/
python3 - <<'PY'
p = 'src/OSGLUCCO.m'; s = open(p).read()
def patch(old, new):
    global s
    assert s.count(old) == 1, 'OSGLUCCO.m: no unique ' + repr(old)
    s = s.replace(old, new)
if 'AUTOMATE.h' not in s:
    patch('GLOBALOSGLUPROC DoneWithDrawingForTick(void)\n{',
          '#include "AUTOMATE.h"\n\nGLOBALOSGLUPROC DoneWithDrawingForTick(void)\n{\n\tAutomate_Tick();')
    # while a script runs, the host mouse and keyboard must not reach the emulated Mac
    # (a host pointer move would otherwise move the emulated mouse before a scripted click)
    patch('LOCALPROC MousePositionNotify(int NewMousePosh, int NewMousePosv)\n{\n',
          'LOCALVAR blnr AutomateOwnsInput = falseblnr;   /* set by AUTOMATE.h */\n\n'
          'LOCALPROC MousePositionNotify(int NewMousePosh, int NewMousePosv)\n{\n'
          '\tif (AutomateOwnsInput) return;\n')
    patch('{\n\tNSUInteger newMods = [event modifierFlags];\n',
          '{\n\tNSUInteger newMods = [event modifierFlags];\n\n\tif (AutomateOwnsInput) return;\n')
    patch('LOCALPROC ProcessKeyEvent(blnr down, NSEvent *event)\n{\n\tui3r scancode = [event keyCode];\n',
          'LOCALPROC ProcessKeyEvent(blnr down, NSEvent *event)\n{\n\tui3r scancode = [event keyCode];\n\n'
          '\tif (AutomateOwnsInput) return;\n')
    patch('\t\t\tif (([event window] == MyWindow)\n',
          '\t\t\tif ((! AutomateOwnsInput) && ([event window] == MyWindow)\n')
    patch('\t\t\tif (! MyMouseButtonState) {\n\t\t\t\t/* doesn\'t belong to us */\n'
          '\t\t\t\t[NSApp sendEvent: event];\n\t\t\t} else {\n\t\t\t\tMyMouseButtonSet(falseblnr);',
          '\t\t\tif (AutomateOwnsInput || ! MyMouseButtonState) {\n\t\t\t\t/* doesn\'t belong to us */\n'
          '\t\t\t\t[NSApp sendEvent: event];\n\t\t\t} else {\n\t\t\t\tMyMouseButtonSet(falseblnr);')
    open(p, 'w').write(s)
c = 'cfg/CNFGRAPI.h'; t = open(c).read().replace('#define WantInitRunInBackground 0', '#define WantInitRunInBackground 1')
open(c, 'w').write(t)
c = 'cfg/CNFGGLOB.h'; t = open(c).read().replace('#define dbglog_HAVE 1', '#define dbglog_HAVE 0')
open(c, 'w').write(t)
PY
make -j8
codesign --force --deep -s - minivmac.app
cp "$ROM" vMac.ROM
echo "scripted Mini vMac ready in $OUT"
