# D_system: CODE 43, 44, 45, 46

Notation: [V] = verified (I read the code or the bytes), [I] = inferred (likely from the evidence, not fully traced).
Addresses: `$nXXXX` = CODE n offset XXXX; Ghidra address = n<<16 + XXXX (CODE 43 = 0x2b0000).

## 1. Overview

These four segments hold the "system" side of the interpreter, apart from the system-function bodies themselves (those are in CODE 22/23):

- **CODE 43** has one routine, `JT322` ($430000, 0x18EE bytes), plus the system-name string table at $4318EE. `JT322` is **File > New** (`CODE 4 $0146` calls it from the File-menu switch). It finds a free task slot (at most 4), creates the workspace window ("Untitled"), and creates all 48 system names (⎕XLOAD … ⍞) as named values in the new workspace's symbol table. Each one gets a type, rank, shape, flag bits and a 16-bit **system-handler code** at value+0x0E. It also seeds the defaults (⎕IO 1, ⎕PP 10, ⎕PW 75, ⎕RL 16807, ⎕CT ≈1E¯13, ⎕TT 60, ⎕SF '⎕:'+CR+6 blanks, ⎕NLT 'ENGLISH', ⎕AV ⍳256 bytes, ⎕PICT 22 256 0 0 0 2) and prints "CLEAR WS". The handler code is dispatched by `JT94` (CODE 8 $0C06): `switch(code + isAssign)` jumps to the handler, which is in CODE 22, 23, 44 or 46.
- **CODE 44** is the **workspace loader**: File > Open (`JT326`), ⎕LOAD/⎕XLOAD (`JT324`/`JT323` → `FUN_002c0c5a`), and the core reader `JT325`. A workspace file has type 'APLw'. It holds a 26-byte header (version word = 6) followed by a recursive, pointer-relocating dump of the handle graph. **There is no writer in any present segment.** Save/Save As go to JT334/JT333 in CODE 47, which is absent from this copy.
- **CODE 45** is the **value display / pretty-printer**. `JT329` displays the value on top of the stack and switches on the value type: char, int, float, boolean, function line, nested, symbol table ("[Symbol table]" … "[End of table]"), function (∇ listing), bit-packed boolean, and picture (opens or updates the shared picture window). `JT327` = display + CR. `JT328` = untokenises and prints a function line. It also has a SANE-based float formatter (`FUN_002d00dc`).
- **CODE 46** is the **AppleTalk network layer**, used only by ⎕PORTS. It opens .MPP and .ATP, opens an ATP socket, and registers an NBP name "<Chooser name>:MacAPL@*". For ⎕PORTS it runs an NBP lookup "=:MacAPL@=" and returns the names it finds. Serial (modem/printer port) networking returns error 17. **⎕SVO/⎕SVC/⎕SVQ/⎕SVR are not implemented at all: each handler is `return 17`** (CODE 22 $263E/$264E/$265E/$266E).

## 2. Per segment

### CODE 43: JT322 NewWorkspace [V]
1. Scan task slots: `-$ED2(a5)` = index. A slot is free if `task[i]+0` (the root handle) == 0. With 4 slots in use it returns 19 ("Can't open another workspace") ($430016).
2. `JT28` (watch cursor), then `GetString(331)` "Untitled" → `JT74(task, name)` (CODE 5: GetNewWindow, TENew, SetWTitle). This creates the workspace window and TE.
3. For each name: `JT78(&h, name, type, rank, count)` creates a value (and binds the name if one is given). Then the code fills value fields: +0x0E handler code, +4/+5 flag bits, +0x10 shape/scalar value. `JT84(0,h,0,0)` then enters the value into the symbol table. Any nonzero error returns at once (the shared exit is $4318E6).
4. At the end: `SelectWindow` + `ShowWindow(task+4)`, then `GetString(330)` "CLEAR WS" → `TEInsert` into `task+0xA4`.

The full table follows. Columns: name string offset, JT78 (type, rank, count), handler code at +0x0E, read handler, assign handler (code+1), flags at +4/+5, default value. Read/assign come from the `JT94` switch at CODE 8 $0C06. [V]

| name @off | type,rank,n | code | read → | assign → | +4 bits / +5 | default / note |
|---|---|---|---|---|---|---|
| ⎕XLOAD $18EE | 8,1,0 | 0x24 | JT323 (C44) | - | 02 04 08 10 20 / 01 | monadic fn w/ result |
| ⎕WA $18F5 | 2,0,1 | 0x0D | JT260 | JT276 | 08 10 20 / 01 | |
| ⎕VR $18F9 | 8,1,0 | 0x30 | JT226 (C22) | - | 02 04 08 10 20 / 01 | |
| ⎕VERSION $18FD | 2,1,3 | 0x31 | JT272 | JT285 (no-op) | 08 10 20 | reads 'APLi' 0 → **2 11 31415** |
| ⎕UL $1906 | 2,0,1 | 0x0B | JT268 | JT283 | 08 10 20 | |
| ⎕TT $190A | 2,0,1 | 0 | (none) | - | 08 10 20 | 60; also stored at task+0x15E |
| ⎕TS $190E | 2,1,7 | 0x03 | JT271 | JT286 | 08 10 20 | |
| ⎕TRACE $1912 | 8,1,0 | 0x3A | JT228 | - | 01 02 08 10 20 / 01 | dyadic |
| ⎕SVR $1919 | 8,1,0 | 0x41 | JT240 = **return 17** | - | 02 04 08 10 20 / 01 | |
| ⎕SVQ $191E | 8,1,0 | 0x42 | JT239 = **return 17** | - | same | |
| ⎕SVO $1923 | 8,1,0 | 0x3F | JT236 = **return 17** | - | 01 02 04 … | dyadic |
| ⎕SVC $1928 | 8,1,0 | 0x40 | JT233 = **return 17** | - | 01 02 04 … | dyadic |
| ⎕STOP $192D | 8,1,0 | 0x39 | JT227 | - | 01 02 08 10 20 / 01 | dyadic |
| ⎕SI $1933 | 1,1,0 | 0x0F | JT259 | JT275 | 08 10 20 | |
| ⎕SF $1937 | 1,1,9 | 0x2D | JT254 | JT273 | 08 10 | '⎕:'CR + 6 blanks (string at $193B); handle kept at task+0x16A |
| ⎕RL $1945 | 2,0,1 | 0x2B | JT261 | JT277 | 08 10 | 16807; extended copy at task+0x154 (bytes $19E4 = 400D 834E 0…) |
| ⎕RESET $1949 | 8,1,0 | 0x38 | JT235 | - | 08 10 20 / 01 | niladic, no result |
| ⎕PW $1950 | 2,0,1 | 0x27 | JT269 | JT284 | 08 10 | 75, task+0x150 |
| ⎕PR $1954 | 1,1,0 | 0x25 | JT265 | JT281 | 08 10 | '' |
| ⎕PP $1958 | 2,0,1 | 0x09 | JT263 | JT279 | 08 10 | 10, task+0x14C |
| ⎕PORTS $195C | 1,2,0 | 0x45 | JT332 (C46) | JT331 (C46, returns 0) | 08 10 | char matrix |
| ⎕PICT $1963 | 2,1,6 | 0x43 | JT266 (returns 0) | JT280 | 08 10 | 22 256 0 0 0 2 → task+0x16E..0x178 |
| ⎕NLT $1969 | 1,1,len | 0 | (none) | - | 08 10 20 | STR 333 "ENGLISH" |
| ⎕NL $196E | 8,1,0 | 0x3E | JT245 | - | 02 04 … / 01 | |
| ⎕NC $1972 | 8,1,0 | 0x2F | JT242 | - | 02 04 08 10 20 40 / 01 | |
| ⎕MAC $1976 | 8,1,0 | 0x35 | JT230 | (0x36 → JT94 default **17**) | 02 04 … / 01 | |
| ⎕LX $197B | 1,1,0 | 0x19 | JT262 | JT278 | 08 10 | |
| ⎕LOCK $197F | 8,1,0 | 0x3B | JT237 | - | 02 04 … / 01 | |
| ⎕LOAD $1985 | 8,1,0 | 0x23 | JT324 (C44) | - | 02 04 … / 01 | |
| ⎕LC $198B | 2,1,0 | 0x21 | JT246 | JT258 | 08 10 20 | |
| ⎕IO $198F | 2,0,1 | 0x01 | JT249 | JT267 | 08 10 | 1, task+0x13E |
| ⎕HIDE $1993 | 8,1,0 | 0x3C | JT241 | - | 02 04 … / 01 | |
| ⎕FX $1999 | 8,1,0 | 0x20 | JT244 | - | 02 04 … / 01 | |
| ⎕EX $199D | 8,1,0 | 0x3D | JT243 | - | 02 04 … / 01 | |
| ⎕EN $19A1 | 2,0,1 | 0x1B | JT289 | JT255 | 08 10 20 | |
| ⎕ELX $19A5 | 1,1,0 | 0x17 | JT252 | JT287 | 08 10 | |
| ⎕EDIT $19AA | 8,1,0 | 0x33 | JT229 | - | 01 02 04 08 10 20 40 / 01 | dyadic |
| ⎕DUMP $19B0 | 8,1,0 | 0x34 | JT231 (always **23**) | - | 02 08 10 20 / 01 | monadic, no result |
| ⎕DM $19B6 | 1,1,0 | 0x07 | JT288 | JT251 | 08 10 20 | |
| ⎕DL $19BA | 8,1,0 | 0x37 | JT234 | - | 02 04 … / 01 | |
| ⎕DEF $19BE | 8,1,0 | **0x30** (= ⎕VR) | JT226 | - | 02 04 08 10 20 40 / 01 | undocumented alias of ⎕VR |
| ⎕CT $19C3 | 3,0,1 | 0x05 | JT291 | JT257 | 08 10 | ext at $19EE (3FD0 FFC0 0000 C99D 6631 ≈ 1E¯13) → task+0x142 |
| ⎕CR $19C7 | 8,1,0 | 0x1F | JT238 | - | 02 04 … / 01 | |
| ⎕CLIPBOARD $19CB | 1,1,0 | 0x29 | JT248 | JT264 | 08 10 | |
| ⎕AV $19D6 | 1,1,256 | 0 | (none) | - | 08 10 20 | bytes 0..255 |
| ⎕ALX $19DA | 1,1,0 | 0x15 | JT247 | JT274 | 08 10 | |
| ⎕ $19DF (`C2 00`) | 1,1,0 | 0x11 | JT290 | JT253 | 08 10 / 01 | |
| ⍞ $19E1 (`B2 00`) | 1,1,0 | 0x13 | JT282 | JT256 | 08 10 / 01 | |

The handler codes left unused by the table (0x1D/0x1E → JT250/JT270, 0x22, 0x26, 0x28, 0x2A, 0x2C, 0x2E, 0x32, 0x44, 0x46) are the "assign" halves of the variables, or spares. In `JT94`, code 0 → return 0 (a plain value with no handler). Code 0x36 and anything above 0x46 → 17. [V]

**The name → implementation mapping**: no runtime lookup goes through the string table. `JT322` copies each name into an ordinary symbol, and the handler code at value+0x0E links the symbol to its implementation through the `JT94` switch. When the evaluator touches a value whose +0x0E is nonzero, it calls `JT94(h, 0)` to read and `JT94(h, 1)` to assign (callers: `FUN_00010ab2` at CODE 1, e.g. line 2571/3008 of CODE_1.c). [V for JT94; I for the exact read/assign convention]

### CODE 44: workspace load
- `JT326` ($440000) **File > Open**: `SFGetFile(where=(0x50,0x3C), typeList={'APLw'})`. If a file was chosen it calls `JT325(&reply, -1)`. [V]
- `JT324` ($440C32) = ⎕LOAD → `FUN_002c0c5a(-1)`. `JT323` ($440C46) = ⎕XLOAD → `FUN_002c0c5a(0)`. [V]
- `FUN_002c0c5a` ($440C5A) **QuadLoad(runLX)**: the argument comes from `JT64`. If the argument is empty, it runs SFGetFile. The result is 1 if a file was chosen and loaded, 0 if the dialog was cancelled. Otherwise the argument must be type 1 (char) (else 12), rank 1 (else 8) and length < 64 (else 9). It builds a reply record with vRefNum 0 and fName as a Pascal string, calls `JT325`, returns the scalar 1, and restores the current-task index. [V]
- `JT325` ($440484) **LoadWorkspaceFile(SFReply*, runLX)**: [V]
  1. Finds a free task slot (19 if none). Sets the watch cursor.
  2. `PBGetFInfo` (pbCall trap $A00C), `PBOpen` ($A000, read permission), `PBSetFPos` ($A044, fsFromStart, 0). OS error mapping: -35/-43 → 2 (Workspace not found); any other negative → 30 (disk I/O error).
  3. `JT74(task, "Untitled")` creates the window. `PBRead` ($A002) of 26 bytes reads the header. **header word 0 must equal 6**, else 24. The other 24 header bytes are not examined.
  4. `FUN_002c0158(pb, &task->root)` reads the object graph. Then `PBClose` ($A001).
  5. `SetWTitle(task+4, fName)` and copies the name. Clears task+0x198 flag bits 0x40/0x10/0x04/0x20. Sets task+0xAC = task+0xA8 = 1. Select/Show window.
  6. Looks up saved system variables by name (`JT65(0, name, len)`, name strings at $440E52) and caches them in the task record: ⎕PW→+0x150, ⎕RL→`_L2X`→extended (+0x154), ⎕IO→+0x13E, ⎕CT→+0x142..0x14B (10 bytes), ⎕PP→+0x14C, ⎕SF handle→+0x16A, ⎕PICT[0..5]→+0x16E..+0x178.
  7. Prints `STR 332 "SAVED"`, a blank, the file mod date (`ioFlMdDat` from GetFInfo → `JT131`, date-to-string), and CR.
  8. If runLX and ⎕LX is non-empty: `JT170` (tokenise), then builds a 12-byte execution item {handle, code 0xFFFE, length} in A5-$1258.., pushes it with `JT83`, and stores the text start/end pointers in task+0x194/+0x190 and the item in task+0x182..0x18D. It then sets task+0x198 |= 4 (the LX is pending). [V for the stores; I for the semantics]
- `FUN_002c005e` ($44005E) **ReadRecord(pb, idOut, hOut)**: reads 4 bytes (the old handle value, into *idOut or a dummy), then 4 bytes (size), then `NewHandle(size)` and reads `size` bytes into it. NewHandle failure → 3 (WS full). [V]
- `FUN_002c0158` ($440158) **ReadValueTree(pb, hSlot)**: ReadRecord into *hSlot, then lock. [V]
  - If value+8 (name handle) is nonzero, the next record must carry id == that old pointer, else 24. The name is a raw char handle and is relinked.
  - It then switches on the type byte at +0x0C:
    - **5** (function line): scan the bytes; each `'%'` is followed by a 4-byte handle that is loaded recursively and relinked in place (flag bit 7 at +4 is cleared).
    - **7** (symbol table): `count` entries of **8 bytes** each; the first longword of each entry is a value handle, loaded recursively.
    - **8** (function, only if +0x0E == 0, i.e. not a system function): body[0] (+0x14) is loaded recursively (the local symbol table, see JT65). body[1] is the header, a raw record. body[2..n-1] are loaded recursively (the lines); bit 7 of +4 is cleared on each.
    - **9**: three handles at +0x14/+0x18/+0x1C.
    - **0x0C** (QuickDraw picture): body[0] is a raw record (the PicHandle).
    - Types 1/2/3/4/6/13/14 are read flat. **Type 6 (nested) children are not recursed**, so either they are stored inline or this is a latent bug. [V for the code; I that this is an omission]

### CODE 45: display
- `JT329` ($4504AA) **DisplayTopValue**: `JT64` gets the value. A5-$125C = 0xFFFF ("needs trailing CR"). The last dimension is the row length and the next-to-last is the plane height. The element size comes from the table A5-$45E. It switches on the type; every inner loop calls `JT1()` (event poll) and checks the attention flag A5-$1240 → returns 13. [V]
  - **1** char: rows are printed with `JT80`; CR between rows, an extra CR between planes.
  - **2** int: first finds the widest number (LDIVS by 10), then right-justifies each with `JT112` (int→string); `-` becomes 0xAA (APL high minus).
  - **3** float: elements are 10-byte SANE extended values. Each is formatted with `FUN_002d00dc(&p, x, 'E', -1, ⎕PP-1, 0, 0)` and padded to the widest. `-` becomes 0xAA.
  - **4** boolean byte array: prints " 1"/" 0" ($451639+…).
  - **0x0D** packed bits: tested with `JT79`, printed as " 1"/" 0".
  - **5** function line: `JT328(data, n, 0)`.
  - **6** nested: each element handle is pushed (`JT68`), displayed recursively with `JT329`, then released (`JT82`).
  - **7** symbol table: `FUN_002d155e` prints "[Symbol table]\r", one name per entry (the name handle at value+8 of each entry's value), then "[End of table]".
  - **8** function (∇ form): if A5-$122A (line-number/∇ mode, set by ⎕VR) is set, prints "    ∇" ($451643).
    - Header handle (body[1]) is a run of Pascal strings: [result][left][right][rest].
    - Flag bit +4&4 → result name + '←' (0xD2). Bit &1 → left-arg name + ' '. Then the function name (the +8 handle). Bit &2 → ' ' + right-arg name. Then the rest of the header (locals).
    - Then each line handle body[2..]: CR, optional "[n]" padded to width 3, then `JT328`. Ends with "\r    ∇" ($45164D).
  - **0x0C / 0x0E** picture: creates the picture window on first use.
    - `GetNewWindow(328, storage=A5-$4FE, behind=-1)`, then windowKind := 0x86 (A5-$492), then `MoveWindow` to ⎕PICT[1],⎕PICT[0] (task+0x170/+0x16E).
    - If the same value is already shown: `InvalRect`. Otherwise `SetWindowPic(win, PicHandle)` for 0x0C, or nil for 0x0E (the bitmap is drawn by the update handler, [I]).
    - `SizeWindow` to ⎕PICT[3]×⎕PICT[2] (task+0x174/+0x172), or the picture's own size if 0, with a minimum of 16. The title is the value's name. Show + InvalRect.
    - A5-$462 holds the currently shown value. A5-$125C := 0 (no CR after a picture).
  - Anything else (0, 9, 10, 11, 15) → **return 17**. [V]
- `JT327` ($45129E) **DisplayValueLine**: `JT329` then CR if A5-$125C != 0. Called by the main loop (`FUN_00010ab2`), by ⎕← (`JT253`) and by others. [V]
- `JT328` ($4512D0) **PrintFunctionLine(text, len, countMode)**: walks the tokenised line text. [V for structure; I for token meanings]
  - Bytes 0x40, 0x26, 0x83 and 0x84 are swallowed (markers).
  - A doubled `&&`/`%%` emits a literal char.
  - 0xC7 is followed by a byte that is emitted.
  - `'%'`+4-byte handle is an embedded constant: char constants get quotes; the others are rendered through `JT329` with output redirected into a temporary handle (task+0xAC := 6, task+0xD0 := handle), then copied out.
  - It returns the printed width when countMode > 0.
- `FUN_002d00dc` ($4500DC) **FormatExtended**: `Pack4` op 0x0B (FX2DEC) with a decform. It handles NaN → "NAN(n)", INF, "?", fixed vs exponential form (switches to fixed if the exponent is in [-3, digits]), trailing-zero trimming, and an exponent like `E+05`. Returns the sign char ('-', '+', ' ' or 0). [V]
- `FUN_002d0000` ($450000) **UIntToRadix(buf, n, radix)**: recursive digit emitter (0-9A-Z). [V]
- `FUN_002d00c2` ($4500C2) **StrNCopyPad**: copies up to n bytes, then pads with NUL (strncpy semantics). [V]
- `FUN_002d00b4` ($4500B4) **SANE_FX2DEC** wrapper. [V]

### CODE 46: network (AppleTalk/NBP)
- `FUN_002e00fa` ($4600FA) **NetOpen(kind)**: kind 0 is treated as 1. If kind is already open → 0. Otherwise it closes the current net first.
  - **kind 1 = AppleTalk**: check the printer port.
    - If `PortBUse` ($291) has bit 7 set (free), `SPConfig` ($1FB) low nibble must be 0 or 1. Otherwise `PortBUse` must be 1 (AppleTalk).
    - If not → 34 ("Network not available").
    - `PBOpen(".MPP")`, `PBOpen(".ATP")`, then `FUN_002e0076` opens an ATP socket into the NTE address byte (A5-$F41).
    - Builds the NBP entity in an NTE at A5-$F48: object = `STR -16096` (the Chooser user name), or `STR 341 "Anonymous"` if that is empty; type = `STR 342 "MacAPL"`; zone = "*".
    - `RegisterName` (interval 2, count 8, verify). Any failure → 36.
  - **kinds 2, 3, 4 (modem port, printer port, presumably the third serial option) → 17.**
  - Other kinds → 12. [V]
  - The current kind is in A5-$11B2.
- `JT330` ($46034C) **NetClose**: `RemoveName(entity)`, `CloseATPSkt(socket)`, kind := 0. Called at Quit before `ExitToShell` (CODE 11 $04EC). [V]
- `FUN_002e0000` ($460000) **NBP_RegisterName(interval, count, ntePtr)**: _Control on refnum -10 (.MPP), csCode 253. [V call; csCode name from Inside Mac]
- `FUN_002e0044` ($460044) **NBP_RemoveName(entityPtr)**: .MPP csCode 252. [V]
- `FUN_002e0076` ($460076) **ATP_OpenSocket(&socket)**: refnum -11 (.ATP), csCode 254, socket 0 → dynamic. [V]
- `FUN_002e00c8` ($4600C8) **ATP_CloseSocket(socket)**: .ATP csCode 250. [V]
- `JT332` ($46038E) **QuadPORTS_Read**: `NetOpen(0)`, `NewPtr` buffer, then `LookupName` (.MPP csCode 251) for `"=:MacAPL@="` with interval 5, count 3, buffer 0x400, max 222.
  - For each tuple it appends the object name, then `'@'`+zone if the zone is not "*", with CR ($460554) between entries (`JT62` = append to char vector). `JT171` then converts the result, presumably a CR-separated vector → matrix [I].
  - Lookup failure → 36. [V]
- `JT331` ($46052C) **QuadPORTS_Assign**: `return 0` (assignment is silently ignored). [V]

## 3. Data structures

### Value block (handle contents) [V unless noted]
| off | size | meaning |
|---|---|---|
| +0x00 | 4 | total block size = 0x10 + rank*4 + data (JT78 $50334; JT248 rewrites it after SetHandleSize) |
| +0x04 | 1 | flags. 0x80 = mark/temporary, cleared after load [I: GC mark]. 0x20 = locked/read-only (set on every read-only system variable and on all functions; ⎕VR refuses if set). 0x01 = has left arg (dyadic). 0x02 = has right arg. 0x04 = has result (bits 0x01/0x02/0x04 drive the ∇ header display). 0x08, 0x10 = set on every system name [I: "system/permanent"]. 0x40 = set on ⎕NC/⎕EDIT/⎕DEF only [?] |
| +0x05 | 1 | flags2. 0x01 on all system functions, ⎕WA, ⎕ and ⍞ [?: "evaluate on reference"]. 0x02 tested by ⎕VR [I: hidden] |
| +0x08 | 4 | name handle (raw chars, length = GetHandleSize) or 0 for anonymous values |
| +0x0C | 1 | type: 1 char, 2 int32, 3 extended (10 B), 4 bool byte, 5 function line (tokenised text), 6 nested (4-B handles), 7 symbol table (8-B entries), 8 function, 9 (3 handles, unknown), 0x0C QuickDraw picture (body = PicHandle), 0x0D packed-bit bool, 0x0E bitmap picture |
| +0x0D | 1 | rank |
| +0x0E | 2 | system handler code (see the table above); 0 for user objects |
| +0x10 | 4*rank | dimensions (for rank 0 the scalar value sits at +0x10) |
| +0x10+4r | … | data |

The element-size table at A5-$45E, indexed by type, holds `00 01 04 0A 01 01 04 08 04 04 04 0C 04 01 01 00` [V, A5World]. `JT63` (count) special-cases 0x0C (picFrame w×h) and 0x0D/0x0E (bounds w×h) [V].

**Bitmap picture (type 0x0E, rank 2)**, from `JT248`: dims [rows, cols]. The body is a QuickDraw BitMap: baseAddr → body+0x0E, rowBytes = ((cols+15)/16)*2, bounds (0,0,rows,cols). The bits follow at body+0x0E. Total data = rowBytes*rows + 14 (`JT78` $50334: for types 0x0D/0x0E the width comes from global A5-$1234). [V]

**Function (type 8, rank 1)**: [V for loader/display; I for element 0]
- body[0] (+0x14) = local symbol table (`JT65` searches it before the global one).
- body[1] (+0x18) = header handle: Pascal strings result/left/(name in +8)/right, then the raw locals text.
- body[2..n-1] = line values (type 5).

**Symbol table (type 7)**: count at +0x10. 8-byte entries from +0x14; the first longword is a value handle and the second is unknown [I: hash/link]. `JT64` takes the operand stack from root+0x1C, so the root's second slot is the execution stack [I].

### Workspace file 'APLw' [V reader; the writer is missing]
```
header : 26 bytes, word[0] = 6 (format version); the rest is unchecked here
object : u32 oldHandle ; u32 size ; size bytes = raw value block
         followed (depth first) by its children:
           name (if +8 != 0) -> record whose oldHandle must == stored +8 (else error 24)
           type 5 : one object per '%'+handle in the text
           type 7 : one object per entry
           type 8 : body[0] object, body[1] raw record, body[2..] objects
           type 9 : three objects ; type 0x0C : raw PicHandle record
```
Pointers are fixed up by position (the stored old handle is only a consistency check). The root object goes into task+0.

### Task record (0x19A bytes, base A5-$ED0, index A5-$ED2) [V offsets; the meanings are from the code that uses them]
| off | meaning |
|---|---|
| +0x000 | root object handle (0 = slot free) |
| +0x004 | workspace WindowPtr |
| +0x0A4 | TEHandle of the session window |
| +0x0A8 | set to 1 on load [?] |
| +0x0AC | output mode (1 normal; 6 = capture into handle at +0xD0) |
| +0x0D0 | capture-output handle |
| +0x13E | ⎕IO (long) |
| +0x142 | ⎕CT (SANE extended, 10 B) |
| +0x14C | ⎕PP (long) |
| +0x150 | ⎕PW (long) |
| +0x154 | ⎕RL (extended) |
| +0x15E | ⎕TT (60) |
| +0x16A | ⎕SF value handle |
| +0x16E..+0x178 | ⎕PICT: top, left, height, width, ?, ? (6 words; the last two default 0, 2) [I: the last two are movie parameters] |
| +0x182..+0x18D | pending ⎕LX execution item (12 B) |
| +0x190 / +0x194 | ⎕LX text end / start pointer |
| +0x198 | state flags (bit 0x04 = LX pending; 0x80/0x40/0x20/0x10 cleared on load) |

### NBP names-table entry (A5-$F48)
- +0 qLink, +4 net (word), +6 node, +7 socket (from ATP), +0x0A entity name (object, type, zone as consecutive Pascal strings).
- [V for the stores; I for the field names. The 2 bytes at +8/+9 are presumably the enumerator/pad.]

## 4. Globals

| A5 offset | proposed name | meaning | evidence |
|---|---|---|---|
| -$ED2 | gCurTask | current task index (0..3) | JT322/JT325 slot scan |
| -$ED0 | gTasks[4] | task records, 0x19A each | ditto |
| -$125C | gDisplayNeedsCR | CR still owed after a display | JT329/JT327 |
| -$1258..-$124D | gExecItem | 12-byte execution item {handle, code, len…} | JT325 LX setup |
| -$1240 | gAttention | user interrupt flag → error 13 | JT329 loops |
| -$1234 | gBitmapWidth | column count passed to JT78 for 0x0D/0x0E | JT78, JT248 |
| -$122A | gShowLineNumbers | ∇/[n] display mode (⎕VR) | JT329 case 8, JT226 |
| -$11DA | gScrapPict | PICT handle from GetScrap | JT248 |
| -$11D6 | gClipState | 0 = unread, 1 = text, 2 = PICT | JT248 |
| -$11B2 | gNetKind | 0 none, 1 AppleTalk (2..4 serial, unsupported) | CODE 46 |
| -$F48 | gNBPEntry | NamesTableEntry for RegisterName | FUN_002e00fa |
| -$F44 | gNBPNet | NTE address: net/node | ditto |
| -$F41 | gATPSocket | ATP socket number | FUN_002e0076 |
| -$F3E | gNBPEntityName | entity name (object, type, zone) | FUN_002e0044 |
| -$502 | gPictWindow | picture WindowPtr | JT329, JT280 |
| -$4FE | gPictWindowRec | window storage (WindowRecord) | GetNewWindow storage arg |
| -$4EE | gPictWindowPortRect | portRect within it (InvalRect) | JT329 |
| -$492 | (gPictWindowRec.windowKind) | set to 0x86 | JT329 |
| -$462 | gPictShownValue | value currently in the picture window | JT329 |
| -$45E | gTypeElemSize[16] | bytes per element by type | JT63, JT78, JT329 |
| -$1286 | gRuntimeVersion [I] | if set, Save/Save As → error 31 | CODE 4 $0190/$01B6 |

## 5. Proposed function names

| address | current | proposed | conf. | purpose |
|---|---|---|---|---|
| $2b0000 | JT322 | NewWorkspace | high | File>New: allocate task, window, create all ⎕ names |
| $2c0000 | JT326 | MenuOpenWorkspace | high | SFGetFile 'APLw' → LoadWorkspaceFile(run LX) |
| $2c005e | FUN_002c005e | WS_ReadRecord | high | read {id, size, data} into new handle |
| $2c0158 | FUN_002c0158 | WS_ReadValueTree | high | recursive object loader with relink |
| $2c0484 | JT325 | LoadWorkspaceFile | high | open file, check version 6, load graph, restore ⎕vars, run ⎕LX |
| $2c0c32 | JT324 | Quad_LOAD | high | ⎕LOAD handler |
| $2c0c46 | JT323 | Quad_XLOAD | high | ⎕XLOAD handler |
| $2c0c5a | FUN_002c0c5a | QuadLoadCommon | high | argument checks / dialog, calls LoadWorkspaceFile |
| $2d0000 | FUN_002d0000 | UIntToRadixStr | high | recursive digit output |
| $2d00b4 | FUN_002d00b4 | SANE_X2Dec | high | Pack4 FX2DEC wrapper |
| $2d00c2 | FUN_002d00c2 | StrNCopyPad | high | strncpy-like |
| $2d00dc | FUN_002d00dc | FormatExtended | high | extended → decimal text (fixed/E) |
| $2d04aa | JT329 | DisplayValue | high | type-dispatched output of the top value |
| $2d129e | JT327 | DisplayValueLine | high | DisplayValue + newline |
| $2d12d0 | JT328 | PrintFunctionLine | medium | untokenise/print a function line |
| $2d155e | FUN_002d155e | DumpSymbolTable | high | "[Symbol table]" … "[End of table]" |
| $2e0000 | FUN_002e0000 | NBP_RegisterName | high | .MPP csCode 253 |
| $2e0044 | FUN_002e0044 | NBP_RemoveName | high | .MPP csCode 252 |
| $2e0076 | FUN_002e0076 | ATP_OpenSocket | high | .ATP csCode 254 |
| $2e00c8 | FUN_002e00c8 | ATP_CloseSocket | high | .ATP csCode 250 |
| $2e00fa | FUN_002e00fa | NetOpen | high | select/open network kind; AppleTalk only |
| $2e034c | JT330 | NetClose | high | unregister and close socket |
| $2e038e | JT332 | Quad_PORTS_Read | high | NBP lookup of "=:MacAPL@=" |
| $2e052c | JT331 | Quad_PORTS_Assign | high | no-op |
| $80c06 (CODE 8) | JT94 | SysHandlerDispatch | high | switch(code+isAssign) over the ⎕ handlers |
| $161068 (CODE 22) | JT230 | Quad_MAC | high | meant to JSR into the argument's data; uses unset A4 |
| $160f62 (CODE 22) | JT231 | Quad_DUMP_Disabled | high | always returns 23 |
| $16263e/$16264e/$16265e/$16266e | JT236/233/240/239 | Quad_SVO/SVC/SVR/SVQ_Stub | high | return 17 |
| $161f62 (CODE 22) | JT226 | Quad_VR | high | ⎕VR/⎕DEF via captured DisplayValue |
| $170aac (CODE 23) | JT272 | Quad_VERSION_Read | high | from 'APLi' 0 |
| $170b36 (CODE 23) | JT248 | Quad_CLIPBOARD_Read | high | PICT→bitmap value, else TE scrap text |
| $171040 / $171050 (CODE 23) | JT266 / JT280 | Quad_PICT_Read / Quad_PICT_Assign | high | read no-op / 6-int vector → task+0x16E, move/resize window |

## 6. Free-version restrictions and notable findings

**Code-17 sites**
- My segments:
  - CODE 46 $0150: serial-port networking (kinds 2/3/4).
  - CODE 45 `JT329` switch default: display of types 0/9/10/11/15.
- Related, outside my segments:
  - CODE 8 $0E6A, `JT94` default: includes **assigning to ⎕MAC (code 0x36)**.
  - CODE 22 $2648/$2658/$2668/$2678: **all four shared-variable functions** ⎕SVO/⎕SVC/⎕SVR/⎕SVQ are `moveq #$11,d0; rts`.
  - Other `moveq #$11` hits in CODE 22 ($0D6E, $0ED2, $1984, $1AA2, $1BC0, inside ⎕NC/⎕EDIT/⎕LOCK/⎕HIDE/⎕EX) are untraced.
- **The shared-variable feature is entirely absent.** The network layer only registers the user on AppleTalk and lists peers for ⎕PORTS. The NetSet/NetMsg DLOG/DITL 350/351 (AppleTalk / modem / printer port, 300…19200 baud, Send/Lookup) are never referenced by an ID constant in any present segment [V: grep for $15E/$15F]. That code presumably lived in CODE 47 [I].

**Workspace saving**
- Physically absent. File menu items 4/5 (Save, Save As) go to `JT334`/`JT333` (CODE 4 $01A4/$01CA), and closing a dirty workspace with "Save" calls `JT334` (CODE 6 $022E). All of these target CODE 47, which is missing.
- The guard is A5-$1286 → error 31 (runtime version). It is not error 17.
- So selecting Save would hit the Segment Loader with a missing resource, a likely system error 15, unless the menu items are kept disabled. CODE 2 $00CC.. does `DisableItem` on items 3/4/5 of the menu at A5-$11F6 [I: the File menu].
- **⎕SAVE, ⎕COPY and ⎕PCOPY are listed in the built-in Reference.txt (lines ~897–925) but are not in the system-name table**, so they do not exist in this build (they would be value errors). Conversely ⎕DEF, ⎕DUMP, ⎕PICT and ⎕SVx exist but are partly undocumented.

**⎕MAC** (`JT230`, CODE 22 $1068) [V]
- **There is no validation at all.** There is no type, rank or length check, and no check for a trailing RTS.
- It was meant to lock the argument and jump to its first data byte. In fact it peeks the argument into a stack slot (A6−$40) and locks that, but computes the address from register A4, which it never loads: `A0 = *A4 + $10 + (byte)(rank(A4)·4)` (`$1610A8`–`$1610C4`). Then `movem.l d1-d7/a0-a6,-(sp)` / `jsr (a0)` / `movem.l (sp)+,…`, and D0 becomes a new int scalar. The source must have used a `register` variable it never assigned. [V, found during the reconstruction]
- So `⎕MAC` jumps through whatever A4 holds on entry, not to its argument, and almost certainly crashes. Had it worked, any value type would do: a char vector gives raw bytes, an int vector 4-byte words.
- The code runs with the interpreter's A5, so it can call traps and the jump table freely. It can also corrupt anything.

**⎕DUMP** (`JT231`) [V]
- It looks up its argument: a char name via `JT65`, or the int 1, which selects the root's first symbol-table slot. **Every path then returns 23** ("Symbol name error").
- The real dump call is dead code after the `moveq #$17` (`jsr JT72` at $1058).
- The "[Symbol table]" printer (`FUN_002d155e`, type-7 display) is therefore reachable only if a type-7 value is ever displayed by other means. It is effectively a disabled debug feature [I].

**Other findings**
- **⎕VERSION** = 2 11 31415, read at run time from resource 'APLi' 0 after its copyright Pascal string. The serial number 31415 looks generic [V bytes; I that it is generic].
- **⎕DEF is an exact alias of ⎕VR** (same code 0x30 → `JT226`) [V].
- **⎕PICT** is window geometry for the shared picture window (top, left, height, width, plus two words), not picture data. **⎕CLIPBOARD** read converts a PICT scrap into a type-0x0E bitmap matrix by `DrawPicture` into an offscreen BitMap built inside the value [V].
- **Loader bugs** [V]:
  - On a bad version word (≠6) or any read error after `PBOpen`, `JT325` returns without `PBClose`. The file stays open.
  - The new window/task slot from `JT74` is not torn down (the leak is inferred, because callers were not checked for cleanup).
  - The `JT74` error code is overwritten unchecked (CODE 44 $05E2).
  - Type-6 (nested) children are not recursed in `WS_ReadValueTree`. Rechecked: it has no tNested case at all, so a nested array's elements keep the saving session's handle values (dangling). It also ignores the first `WS_ReadRecord`'s error and the token-constant recursion's errors. Every error after `_Open` goes to the common exit at $2C0508 without `_Close`.
- **`⎕NC`, `⎕NL`, `⎕STOP`/`⎕TRACE`, `⎕SI`, `⎕PORTS`** (found while naming locals; see `ANALYSIS.md` §9):
  - ⎕NC returns only 0/2/3.
  - ⎕NL leaks its result on errors.
  - ⎕STOP and ⎕TRACE unlock the wrong handle.
  - ⎕SI uses an uninitialized line number for a call with no line item before it.
  - ⎕PORTS leaks its 1 KB buffer on a network error.
- No copy protection or serial check was seen in these segments.

## 7. Open questions
- Meaning of value flag bits +4 0x08/0x10/0x40 and +5 0x01/0x02. (Types 9 and 11 are settled: the workspace root and the 12-byte control stack.)
- Whether the root object (task+0) is type 7 or type 8. JT64 uses root+0x1C as the operand stack, and JT65 falls back to `*(root+0x14)`.
- The remaining 24 bytes of the 26-byte file header (written by the missing saver).
- ⎕PICT words 5/6 (defaults 0, 2): possibly the movie frame delay.
- What `JT171` does to the ⎕PORTS string (CR-split into a matrix?).
- Whether Save/Save As are always disabled in the free build. Where A5-$1286 is set.
- The exact token semantics in `JT328` (0x40, 0x26, 0x83, 0x84, 0xC7).
