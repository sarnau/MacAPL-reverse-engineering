# Linking MacAPL with the Consulair Linker

The files in `consulair/` compile to MacAPL's bytes one segment at a time. This folder
links them into an application with **Consulair Linker/Librarian 5.01**, running headless
in `macemu` like the compiler, and compares the result with MacAPL resource by resource.

```
python3 Reconstructed/consulair/lib/build.py               # CODE 9 and CODE 12 first
python3 Reconstructed/consulair/link/link.py --compile     # compile everything, link, compare
python3 Reconstructed/consulair/link/link.py               # link and compare existing objects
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
- **Consequence:** the jump table's order follows from the *names*. MacAPL's original
  names are unknown, so `compare_link.py` compares jump-table references through what they
  point at (segment and offset), not by number. The library entries in CODE 1 carry their
  real names, and MacAPL's table has them in exact bucket order. So do the eleven Print
  Manager entries of CODE 12 (Apple's names). Leptonic's own names therefore fall into
  fixed bucket windows; for example, the first CODE 1 entry's name hashes to bucket 0 or 1.

## Results

`link.py` links the 44 application objects, `Globals`, CODE 9's glue and CODE 12's
PrLink (`../lib/`), and Standard Library without its Standard File modules (see below).
There are no link errors, and:

- **CODE 255 is byte-identical.** `Globals.c` reproduces MacAPL's A5 world: offsets,
  sizes and every initial-value record.
- **CODE 0's header is identical** (aboveA5 $0A98, belowA5 $12BC, jtLen $0A78, jtOff $20).
  **Its 335 entries are the same set** as MacAPL's: the same functions get entries, dead
  ones included.
- **Every segment, CODE 1–46, is identical through the jump table.** CODE 9 and CODE 12
  are byte-identical. In the others, the only differing bytes are jump-table offsets of
  entries for the same target: 2,466 of 196,140 bytes. 78 of the 335 slots already hold
  the same entry. The rest is the order the linker's name hash gives our names, not
  Leptonic's.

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
  (the saver's Save dialog). The stand-in `CODE47.c` refers to both, and keeps MacAPL's
  two CODE 47 entries at $0 and $10.

## Files

| File | |
|---|---|
| `link.py` | builds the link volume (`Reconstructed/build/consulair-link/`), writes `MacAPL.Link`, runs the linker (pressing Return at an error message), compares |
| `compare_link.py` | resource-by-resource comparison, jump-table references mapped through the table |
| `symbols.py` | each object's externals and what they resolve to in MacAPL's bytes; lists names that disagree |
| `make_globals.py` | writes `consulair/Globals.c` from `src/globals.c` |
| `jtpredict.py`, `jthash.py`, `relsyms.py` | the linker's symbol table and jump-table order, reproduced and checked against nine test links |
| `STUB09.c`, `STUB12.c` | the earlier stand-ins for CODE 9 and CODE 12 (`link.py --stubs`) |
| `CODE47.c` | stand-in for the missing CODE 47 |
