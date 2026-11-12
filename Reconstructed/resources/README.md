# MacAPL's resources from RMaker source

MacAPL 2.11's resources other than CODE (menus, windows, dialogs, alerts, strings,
icons, the bundle, fonts, the List Manager PACK 0 and LDEF 0) as source for
**RMaker 2.0**, the resource compiler that came with Consulair Mac C 5.0 (Apple's
"Macintosh Resource Compiler" by Andy Hertzfeld, updated to 2.0 by Bo3b Bernadette,
7/30/86; `Mac C/RMaker.bin` on the Consulair disks), compiled by that RMaker running
headless in `Converted/tools/macemu`.

| file | what |
|---|---|
| `MacAPL.r` | the RMaker source, the source of record (ASCII, LF line ends; build.py hands RMaker a CR copy) |
| `make_rmaker.py` | writes `MacAPL.r` from `Extracted/MacAPL/MacAPL.rsrc`, and models the bytes RMaker makes from each resource it writes |
| `build.py` | runs RMaker on `MacAPL.r` in macemu and compares every resource with MacAPL's |

```
python3 Reconstructed/resources/make_rmaker.py [--check]   # regenerate MacAPL.r (--check: per-resource decisions)
python3 Reconstructed/resources/build.py [-v]              # RMaker -> Reconstructed/build/rmaker/MacAPL.rsrc(.rsrc), compare
python3 Reconstructed/consulair/link/build_app.py --rmaker  # the app with the linker's CODE and RMaker's resources
```

`build_app.py --rmaker` runs `build.py`, takes every non-CODE resource from RMaker's
output instead of from MacAPL's file, and writes `Reconstructed/build/MacAPL-rmaker/`
(MacAPL.rsrc, MacAPL.bin, MacAPL). Without the option it is unchanged (MacAPL's own
resources, `Reconstructed/build/MacAPL-rebuilt/`).

## Results

`build.py` compares type, id, name, attributes and data. RMaker makes all 89 resources;
**59 are identical, 30 differ**, every difference being the one `make_rmaker.py`
predicts:

| type | identical | how written | differences |
|---|---|---|---|
| ALRT | 7 / 7 | RMaker ALRT | |
| BNDL | 1 / 1 | RMaker BNDL | |
| FREF | 4 / 4 | RMaker FREF | |
| STR# | 2 / 2 | RMaker STR# | |
| STR  | 15 / 17 | RMaker STR | STR 338 has 2 zero bytes after its string; STR 342 "NetType" comes out without its name |
| DITL | 8 / 18 | RMaker DITL | 10 have non-zero pad bytes after odd-length texts and/or userItems with 2 data bytes |
| WIND | 0 / 6 | RMaker WIND | visible/goAway TRUE is $FFFF, MacAPL has $0100 |
| DLOG | 0 / 10 | RMaker DLOG | the same Booleans |
| CNTL | 0 / 2 | RMaker CNTL | the same Boolean, and RMaker writes 2 zero bytes after the title (25 bytes, MacAPL 23) |
| MENU | 4 / 4 | GNRL | (RMaker's MENU would zero width, height and menuProc, which MacAPL's menus have) |
| SIZE APLi ICON ICN# FOND FONT LDEF PACK | 1, 1, 4, 4, 2, 4, 1, 1 | GNRL | |

The app built with `--rmaker`: 107 of MacAPL's 137 resources identical (all 48 CODE
and 59 others), the same 30 differ; CODE 47 is the new saver. It runs: `run_compare.py`
pointed at `MacAPL-rmaker/MacAPL.bin` gives the original's session text for its 22 lines.
All 30 differences are bytes the Toolbox does not look at (a Boolean is its high byte;
pad bytes; a userItem's data; bytes after a string; CNTL's tail; MacAPL never asks for
a resource by the name NetType).

### Why those 30 cannot be identical

They are not sayable in RMaker 2.0 at all, so MacAPL's resources were not RMaker output
as they stand: they show a resource editor's hand (Booleans as $0100, garbage pad bytes,
menus saved with their computed size and a menuProc handle's low word).

- **No GNRL escape for six types.** RMaker looks up a `TYPE out = format` line in its
  handler table, ordered DITL DLOG STR STR# WIND CNTL GNRL ALRT MENU PROC FREF BNDL, and
  the first entry that matches *either* type wins (the dispatch loop in RMaker's
  CODE 1 compares each entry with the output type, then with the format type). So
  `TYPE MENU = GNRL` is a GNRL MENU, but `TYPE WIND = GNRL` is RMaker's WIND, and
  the same for DITL, DLOG, STR, STR#, CNTL: their bytes can only come from RMaker's own
  formats, which hard-code `$FFFF` Booleans (`move.w #$ffff`), zero pad bytes, no
  userItem data, nothing after a STR, and a 2-byte longer CNTL.
- **No name with TYPE in it.** A resource header line is recognized as a type
  declaration if it contains `TYPE` anywhere, in any case (RMaker searches the line), and
  escapes are decoded before that search; STR 342 "NetType" is written without a name.

The only other ways into RMaker's output are `INCLUDE file` (copies a resource file) and
the GNRL `.R` field (reads a resource from a file), both binary, so they would just copy
MacAPL's bytes; they are not used.

## RMaker 2.0 syntax (as found by running it)

```
* comment                    a line starting with *, anywhere
MacAPL.rsrc                  first lines: output file, then type and creator
RSRC????

TYPE WIND                    a type; its resources follow, each ended by a blank line
WS,323 (32)                  name,id (attributes, decimal); ",id" for no name
WS                           ... the type's fields, one per line
44 4 284 484
Invisible GoAway
8
0

TYPE MENU = GNRL             GNRL: fields as .I .L .H .P .S blocks
Desk,317 (4)
.I
317 142 48
.H
0000 F726
.P
\14
```

- Lines end with CR. A blank line ends a resource (so an empty string in a native
  STR/STR#/DITL is an empty line, but an empty `.P` would end the GNRL resource: written
  `.H 00`).
- `\XX` is a hex byte, in any line; a backslash not followed by two hex digits is literal
  (MacAPL.r writes every backslash as `\5C`). Escapes are decoded when the line is read:
  `\2A` at the start of a line makes it a comment, so a string cannot start with `*`.
- `text++` continues a string on the next line (`ab++` / `cd` is `abcd`).
- `.I`: 16-bit integers, several per line, only -32767..32767 (40000 and -32768 vanish
  without an error, so make_rmaker.py writes such words as `.H`). `.L`: one 32-bit value
  per line. `.H`: hex, spaces ignored, an odd final digit dropped. `.P`/`.S`: strings with
  and without a length byte, no padding; leading and trailing spaces kept.
- STR# starts with the count; DITL with the item count, then per item a kind line
  (`Button`, `CheckBox`, `RadioButton`, `StaticText`, `EditText`, `IconItem`, `PicItem`,
  `UserItem`, ... and `Enabled`/`Disabled`), the rectangle, the text or id; CNTL is
  title, rect, `Visible`, procID, refCon, `min max value`; DLOG is title, rect,
  `Visible GoAway`, procID, refCon, DITL id; ALRT is rect, DITL id, stages in hex; FREF
  `type localID [file name]`; BNDL `owner ownerID`, then per type a type line and a line
  of `localID resID` pairs.
- `TYPE STR` works without the trailing space.
- RMaker writes resources through the Resource Manager (AddResource with
  attributes | resChanged, then WriteResource).

## Driving RMaker in macemu

RMaker ignores documents handed to it by the Finder unless the message is the
Consulair Transfer menu's ($80 + n), and then its Path Manager has no source volume, so
build.py runs it as a user would: a Command-O key-down event (File > Compile...),
Standard File (`sf_queue`) answering `MacAPL.r`. RMaker reads the source in 8 KB blocks,
finds the output folder through its Path Manager (`PATH` 185: for RSRC files `*S:Rels:`,
`*S::Rels:`, `*S`, ...: the source folder, since there is no Rels folder), writes
MacAPL.rsrc and returns to its event loop; the run ends when macemu sees it idle.
An error alert (RMaker's STR/DITL 20..36, e.g. "Bad type or item declaration.") fails
the build with the source text RMaker had echoed.

macemu needed, all of them generic Mac behaviour, nothing RMaker-specific:

- `NewHandle` returns nil and memFullErr when the request does not fit (RMaker asks for
  8 MB at start-up to empty the heap), instead of stopping the run;
- applications start in supervisor mode, as on a 68000 Mac (RMaker sets flags with
  `ORI #4,SR`);
- the OS trap dispatcher's `TST.W D0` on return, so that `_Open` / `BEQ` sees the result;
- `OpenWD` fails with nsvErr for an unknown volume (the Path Manager probes $8000);
- `IUMagIDString` (Pack 6 selector 12);
- the Resource Manager never leaves resChanged set in a file (WriteResource clears it,
  as Inside Macintosh I-112 has it);
- `s16` masks to 16 bits, so a negative resource ID popped as a signed word (SIZE -1)
  stays -1.

Checked afterwards: `consulair.py compare-segment Reconstructed/consulair/CODE03.c 3`
is IDENTICAL, `link/link.py` links identically, `build_app.py` gives 137 of 137 of
MacAPL's resources, `run_compare.py` gives identical session text.

## ALRT 326, "Save changes?"

MacAPL calls `Alert(326)` (`kAlertSaveChanges`) on Close of a changed workspace, but
its file has only the alert's items: DITL 327, Yes, No, Cancel and 'Save "^0" before
closing?', with ^0 the workspace's name. The "MacAPL Key" file supplied the ALRT.
`SaveChanges.r` is the RMaker source of a reconstruction: DITL 327, a rectangle that
holds its items, stages `4444` like MacAPL's other alerts (Yes the default).
CloseWorkspace saves on item 1, keeps the window on 3 and closes without saving on 2.
`save_changes.py` reads the source for the key file (`tools/make_key.py`) and the saver
build (`consulair/link/build_app.py --saver`); run on its own, it compiles the source
with RMaker and checks that the bytes match:

```
python3 Reconstructed/resources/save_changes.py
```
