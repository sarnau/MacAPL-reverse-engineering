# Linking MacAPL with the Consulair Linker

The files in `consulair/` compile to MacAPL's bytes one segment at a time. This folder
links them into an application with **Consulair Linker/Librarian 5.01**, running headless
in `macemu` like the compiler, and compares the result with MacAPL resource by resource.

```
python3 Reconstructed/consulair/lib/build.py               # CODE 9 and CODE 12 first
python3 Reconstructed/consulair/link/link.py --compile     # compile everything, link, compare
python3 Reconstructed/consulair/link/link.py               # link and compare existing objects
python3 Reconstructed/consulair/link/build_app.py          # the whole application, checked
python3 Reconstructed/consulair/link/run_compare.py        # run original and rebuilt, compare
python3 Reconstructed/consulair/link/link.py --saver       # the saver built in (BUILTIN_SAVER)
python3 Reconstructed/consulair/link/build_app.py --saver
python3 Reconstructed/consulair/link/run_compare.py --save # save, then load in the original
python3 Reconstructed/consulair/link/symbols.py OBJDIR     # names that disagree between objects
python3 Reconstructed/consulair/link/jtpredict.py X.Link   # the jump table a link will get
```

## The link file

```
/Start Quickstart
                            (a blank line ends the start options)
Standard Library            CODE 1 $0000-$0A04: the runtime (START ... Dec2X);
                            Standard Library 5.0 without STDFILE.REL
Globals                     A5-$12BC .. A5-$104, and CODE 255
CODE01                      CODE 1 from $0A04
/Segment
CODE02
...
/Segment                    (segments 9 and 12: Glue and PrLink)
CODE47
/End
```

## What the linker does (established by experiment and from its code)

- **Segments** are numbered in the order of `/Segment` directives. Each CODE resource
  starts with its first jump-table offset and its entry count.
- **Modules nothing refers to are left out**, even when listed. All of MacAPL's code is
  referenced.
- **Globals:** a module's globals get ascending A5 offsets in definition order; each
  module's block lies below the one linked before it. The library's globals (its `QD`
  pointer, then the QuickDraw globals) occupy A5-$104 up to A5. CODE 255 holds one 8-byte
  record per non-zero initialised char, short or long (tag 0, 1, 3; 3-byte A5 offset;
  value), in link order. Its header is `FF81 0100` and the size below A5 minus $100.
- **Jump table:** one global symbol table of 125 buckets with chained lists; a symbol is
  pushed onto the front of its chain. The hash, over the name's bytes as stored:
  `h = rol32(h + c, 1)` for each byte, then `h mod 125`. Consulair upper-cases C names.
  Symbols are inserted in link-file order: files, then modules, then ascending symbol id
  (the compiler numbers ids in order of first mention). A library inserts all of its
  modules. Entry 0 is the start symbol. Then, segment by segment, the writer walks buckets
  0–124 and emits every flagged symbol of that segment. A symbol is flagged when a module
  of another segment mentions it, so within a segment the order is that of the bucket
  numbers. Details and the code addresses are in `jtpredict.py`.
- **Consequence:** the jump table's order follows from the *names*. The library entries
  in CODE 1 carry their real names, and MacAPL's table has them in exact bucket order. So
  do the eleven entries of CODE 12 (Apple's PrLink names) and the 23 plain Toolbox names
  of CODE 9's glue. The seven Print glue routines of CODE 9 land in their slots only as
  `C_PrOpenDoc`, `C_PrJobDialog`, ... (C_ + PrLink's name): no other prefix or suffix
  among ~1,800 tried fits all seven, so those are the original names.
- **Link names.** Leptonic's own names are lost. `fit_names.py` keeps a source name when
  its hash already lands between its neighbours (71 do) and otherwise gives it a link name,
  the source name plus the shortest suffix that does (183, e.g. `DoOneEvent_AU`).
  `include/LinkNames.h` `#define`s them, first thing in `MacAPL.h`, so the source keeps its
  readable names. The suffixes fit the hash; they say nothing about Leptonic's names.

## Results

`link.py` links the 44 application objects, `Globals`, CODE 9's glue and CODE 12's
PrLink (`../lib/`), and Standard Library without its Standard File modules (see below).
There are no link errors, and **every CODE resource in MacAPL's file is byte-identical**:
CODE 0 (header and all 335 jump-table entries, in order), CODE 1–46 and CODE 255.

- `Globals.c` reproduces the A5 world: offsets, sizes and every initial-value record.
- CODE 0 gets the same entries as MacAPL, dead ones included (see below).
- Without `LinkNames.h`, only 78 of the 335 slots line up; everything else is already
  identical, and `compare_link.py` compares jump-table references through their targets.

## The application

`build_app.py` takes the linked CODE resources and every other resource from MacAPL's file
(menus, dialogs, windows, fonts, strings, icons: data, not compiled; they are not rebuilt
from source). All 137 of MacAPL's resources come out identical, plus the new CODE 47,
which MacAPL's file lacks (`consulair/CODE47.c`, a new saver in the Consulair dialect; it
writes the same files as `src/CODE47_save.c`). The file gets MacAPL's type `APPL`, creator
`APLi` and bundle bit.

`run_compare.py` runs both applications headless in `macemu` (`run_macapl.py` types the
lines through MacAPL's own keyboard map and reads the session window's text). On its
standard 22 lines, from `1+2` to errors, `⍴`, `+/`, `⍋`, `○` and `⊥` ("Not available in
this version"), the rebuilt MacAPL's session text is identical to the original's. With
byte-identical code that is expected; it shows the assembled file runs. Menus are driven
through their Command keys and Standard File through `--sf` answers; see the saver
section below for the save test.

`run_compare.py --dialogs` drives the parts of MacAPL that need dialogs, on both
applications, and compares everything they show and do: the session, every dialog and
alert (texts after `ParamText`, controls, edit texts, the item hit, the object list after
each click), the pages printed and the files written. `macemu` has a Dialog Manager for
this (real DialogRecords from DLOG/DITL; `ModalDialog` answers from a queue and calls
MacAPL's filterProcs, which the object lists need for `LClick`) and a fake printer (the
`.Print` driver, STR −8192, a printer resource file whose PDEFs trap back into the
emulator; the text drawn into the printing port is kept per page). `run_macapl.py`
takes the answers as `--dialog item:N`, `text:N:TEXT`, `key:K`, `list:CELL,...`,
`alert:N`, `print:ok|cancel`, and menu clicks as `menu:ID:ITEM` inputs; see its
docstring. The tests:

| Test | What it does |
|---|---|
| about | Apple > About MacAPL (ALRT 314 with the APLi version numbers) |
| editor | Edit Object… on a new name, the function typed into the editor, ⌘L defines it, then it runs; the same dialog on that function; a bad name (ALRT 344); a syntax error (ALRT 349) and Undo (ALRT 328); a character vector edited |
| expunge, lock, hide | the object-list dialog (DLOG 347) with one or two objects selected |
| copy | Copy Objects… (disabled in the menu, so clicked with `menu!:`): SFGetFile, DLOG 345 |
| print text, print objects | to the fake printer: header, page number, rules, date and workspace name |
| page setup and format | PrStlDialog; DLOG 342 (check boxes, the heading); Print Objects with the new format; a cancelled job |
| close, quit | ⌘L and ⌘Q on a changed workspace without the key file: no question |
| save | Close of a changed workspace: without a key file, in the saver build (Yes, No, Cancel), and in the original with the key file |

All of them are identical for the original and the rebuilt MacAPL.

The `save` cases first showed that **"Save changes?" couldn't appear**. CODE 6 calls
`Alert(326)`, but MacAPL has no ALRT 326, only its items (DITL 327); in `macemu` the
call then returns −1 and CloseWorkspace closes without saving. So the key file supplied
the alert, as ANALYSIS.md had guessed. The saver build (`build_app.py --saver`) and
our key file (`make key`) now carry a reconstructed ALRT 326 (`kAlertSaveChanges`),
built from RMaker source, `resources/SaveChanges.r`: rect (80,130)–(196,380), DITL 327,
Yes the default. With it, Yes saves through CODE 47 (Save As, since the
workspace has no file yet), and the original opens the file. No and Cancel save
nothing. The saver build and the original with the key file write the same file.

## The saver built in: `BUILTIN_SAVER`

MacAPL looks for CODE 47 in a "MacAPL Key" file. At start-up CODE 10 calls
`OpenResFile("\pMacAPL Key")` and sets `gNoKeyFile`. Without the file, Save and Save
As... are disabled, ⌘S/⌘A report error 31, and closing a changed workspace asks no
question. Everything else tests `gNoKeyFile`.

With `#define BUILTIN_SAVER`, CODE 10 sets `gNoKeyFile = 0` and never opens the key
file, and the saver is in the application itself. `consulair.compile_c` takes defines
(`CONSULAIR_DEFINES=BUILTIN_SAVER` on the command line).
- `link.py --saver` compiles CODE 10 with the define (40 bytes shorter) into its own
  folder and links into `build/consulair-link-saver/`.
- `build_app.py --saver` writes `build/MacAPL-saver/`: MacAPL's resources, CODE 47
  (`consulair/CODE47.c`) and the ALRT 326 the key file supplied (see above). Every other
  CODE resource, CODE 0 included, is MacAPL's.
- Without the define, CODE 10 is MacAPL's, and `build_app.py` writes MacAPL's file
  exactly: 137 of 137 resources and no CODE 47, as MacAPL shipped.

`run_compare.py --save` exercises it:
1. The saver build saves a workspace (⌘A, Standard File answered by the emulator).
2. The *original* MacAPL opens it (⌘O) and shows the same values as the saver build.
3. The original, without a key file, saves nothing.

Getting there needed one emulator fix. The runtime's `pbCall` (CODE 1 $02C0) writes the
trap word it executes 14 bytes on, inside the same translated block. A 68000 has no
cache, but Unicorn ran the stale block, so a `PBCreate` never happened. `macemu` now
restarts after such a write.

## What linking showed about the source

- **The link checks what a segment compare can't: which label a jump takes.** In CODE 4,
  DoMenuCommand's About box and Reference window branches, and the 'File' items 4 and 5
  after `err = 31`, end in `break;` (their jumps go to the end of the switch, not past an
  `else`). In CODE 16, ObjDeepCopy leaves its element loop with a `goto` past the switch.
  `consulair.py` now checks this per segment too: a label's offset is in the object's
  symbol table, so every PC-relative field must land on its own label. All other
  segments passed that check unchanged.
- **Standard Library without STDFILE.REL.** MacAPL's SFGetFile and SFPutFile are CODE 9's
  glue. Standard Library 5.0 has its own SFGETFILE/SFPUTFILE modules (its last object
  file, STDFILE.REL), and a second definition is a fatal link error. So the library
  Leptonic linked had no Standard File modules (IMLib.Doc: Standard File moved into the
  Standard Library with 5.0). `link.py` removes those five modules, and CODE 1's runtime
  then has MacAPL's exact layout.
- **CODE 9's glue was one module.** It keeps all 44 routines, though only 30 are called
  from another segment; with `#Options M` (a module per function) the linker drops the
  uncalled ones.
- **The Print glue names.** CODE 7 and CODE 11 call the CODE 9 glue (`PrOpenDocGlue`,
  ...), which calls PrLink's `PrOpenDoc` ... in CODE 12. PrOpen and PrClose go to CODE 12
  directly.

- **Names that must agree across files**, now fixed: CODE 8 called `PrimDecode_NA`,
  `PrimEncode_NA`, `PrimDomino_NA`, which CODE 17 defines without the suffix. CODE 10
  used `gQD` for the library's `QD` pointer. CODE 19's `trunc` is sanelib's `tint` (the
  library has no `TRUNC`).
- **CODE 26 multiplies signed:** all four of its multiplies call LMULS through the jump
  table, so `resultCount` is a `long`, not `unsigned long` (`src/` fixed as well).
- **`PutChar` was not Leptonic's name:** Standard Library's stdio defines `PUTCHAR`, and
  the linker rejects a second definition. It is `SessionPutChar` here.
- **A dead entry for ReturnZero.** MacAPL's table has an entry for ReturnZero (CODE 2
  $0020) that no instruction in MacAPL uses. The linker makes an entry only when a module
  of another segment refers to the symbol; a forward reference within a segment doesn't
  make one (tested). That points to the missing CODE 47. The same is true of SFPutFile
  (the saver's Save As dialog). `consulair/CODE47.c`, a new saver in the Consulair
  dialect, refers to both and has MacAPL's two CODE 47 entries at $0 (JT334, Save) and
  $10 (JT333, Save As...). It writes the same files as `src/CODE47_save.c`.

## Files

| File | |
|---|---|
| `link.py` | builds the link volume (`Reconstructed/build/consulair-link/`), writes `MacAPL.Link`, runs the linker (pressing Return at an error message), compares |
| `compare_link.py` | resource-by-resource comparison, jump-table references mapped through the table |
| `symbols.py` | each object's externals and what they resolve to in MacAPL's bytes; lists names that disagree |
| `make_globals.py` | writes `consulair/Globals.c` from `src/globals.c` |
| `jtpredict.py`, `jthash.py`, `relsyms.py` | the linker's symbol table and jump-table order, reproduced and checked against nine test links |
| `fit_names.py` | writes `include/LinkNames.h`: link names that give MacAPL's jump-table order |
| `build_app.py` | the rebuilt application: linked CODE plus MacAPL's other resources, as a resource fork, MacBinary and (on macOS) a real file; checks every resource against the original |
| `run_compare.py` | runs the original and the rebuilt MacAPL headless (`macemu/run_macapl.py`) on the same APL lines and compares the session text |
| `STUB09.c`, `STUB12.c` | the earlier stand-ins for CODE 9 and CODE 12 (`link.py --stubs`) |
