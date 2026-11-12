# MacAPL 2.11: code analysis

MacAPL 2.11 (Leptonic Systems Co., written by Michael C. O'Connor, January
1987) is an APL interpreter for the 68000 Macintosh, built with Consulair
Mac C 5.x. This document covers how it works, based on the 46 CODE segments
in this copy.

It summarizes six detailed reports in [analysis/](analysis/). Those reports
have the address-level evidence and mark each claim as verified [V] or
inferred [I]. Claims marked **✔︎ rechecked** below were checked a second time
against the disassembly while this summary was written.

Addresses are Ghidra addresses: `$nnXXXX` is CODE nn at segment offset
`XXXX`, with the segment number in **hex** (CODE 38 = `$26xxxx`).
A5 globals are written `A5-$XXXX`. The names used here are the ones now
applied in the Ghidra project ([ghidra/README.md](ghidra/README.md)).

| Report | Segments |
|---|---|
| [1-core-interpreter](analysis/1-core-interpreter.md) | CODE 1, 3, 8, 10, 15, 24 |
| [2-values-parser-structural](analysis/2-values-parser-structural.md) | CODE 16, 17, 20, 21, 22, 23 |
| [3-scalar-math](analysis/3-scalar-math.md) | CODE 18, 19, 25, 33 |
| [4-primitive-segments](analysis/4-primitive-segments.md) | CODE 26–32, 34–42 |
| [5-system-workspace-network](analysis/5-system-workspace-network.md) | CODE 43–46 |
| [6-user-interface](analysis/6-user-interface.md) | CODE 2, 4–7, 9, 11–14 |

---

## 1. In brief

- **Not a recursive evaluator.** MacAPL is a re-entrant stack machine: `main` calls `InterpStep` forever, and each call does one small step. It handles one Mac event, picks the next of up to **4 open workspaces** in round-robin order, and runs one step of that workspace. Several workspaces really do compute at the same time, each in its own window.
- **Execution reads the tokenized text directly.** Each line is run right to left over its tokenized text. Pending primitives, operators, parentheses and brackets are frames on a per-workspace *control stack*. Values go on a separate *value stack* of handles.
- **Every APL value is a Memory Manager handle** with a 16-byte header. There is no private heap and no garbage collector; temporaries are freed explicitly. Booleans are stored as **QuickDraw BitMaps**, which lets bitmaps act as "picture variables" in the language.
- **Arithmetic uses SANE** (80-bit extended floats). Comparison tolerance is **absolute** (`|a−b| < ⎕CT`) ✔︎ rechecked. Integer overflow is never promoted to float.
- **The free version is limited in two ways:**
  - **Saving is missing.** Save and Save As call code in a CODE 47 that this copy doesn't have, and they are enabled only when a resource file called **"MacAPL Key"** can be opened ✔︎ rechecked.
  - **Many features are stubs** that return error 17, "Not available in this version": the shared variables `⎕SVO ⎕SVC ⎕SVQ ⎕SVR` ✔︎ rechecked, `⊥ ⊤ ⌹`, non-integer `!`, higher-rank `⍉ ⊖`, and more.
- **`⎕MAC` was meant to run the bytes of its argument as 68000 code, but jumps through an unset register.** It computes the code address from A4, which it never loads, so it runs whatever A4 points to (see §6) ✔︎ asm (reconstruction).
- **AppleTalk is real.** CODE 46 registers `<Chooser name>:MacAPL@*` with NBP. The shared-variable layer that would use it is stubbed out.

---

## 2. Segment map

| Seg | Role | Key routines |
|---|---|---|
| 1 | Consulair runtime and SANE glue (`$10000–$10A02`), `main`, **the interpreter loop**, event handling, keyboard | `InterpStep` `$10AB2`, JT1 event handler |
| 2 | Menu enabling, scrap export | JT45 `AdjustMenus` |
| 3 | Window update dispatch by window kind; TextEdit caret and scrolling; trimming the session log (cut by 8000 characters once it passes 20000) | |
| 4 | Menu dispatcher; window activate/zoom/grow; **error reporting** (builds ⎕EN/⎕DM, runs ⎕ELX/⎕ALX) | JT57 `MenuCommand`, JT54 |
| 5 | Value runtime: allocate and free values, element access; control and value stacks; symbol table; session output with ⎕PW wrapping; workspace window creation | JT78, JT83/76/66/75, JT68/82/64/72, JT65, JT69, JT74 |
| 6 | File ▸ Close (workspace or edit window) | JT89 |
| 7 | Printing (Print Text, Print Objects, page layout) | |
| 8 | **Primitive dispatch**: monadic (JT95), dyadic (JT93/JT97), scalar-dyadic engine (JT99), operators (JT96 `.`, JT98 `/ \`), the 70-entry system-name switch (JT94) | |
| 9 | Library glue: strings, SFGetFile/SFPutFile, TE scrap, date and time, List Manager | |
| 10 | Application startup | JT130 `InitApplication` |
| 11 | Page Setup, Page Format, Quit, date/time formatting | |
| 12 | Apple PrLink printing glue | |
| 13 | Edit menu, APL Clipboard window | |
| 14 | Commands menu: live State Indicator window, Edit Object, Copy/Lock/Hide/Expunge object lists, waiting on the editor | |
| 15 | Line input, one character per call, so input never blocks the other workspaces | |
| 16 | Type conversion and copying, **tokenizer** | JT170 |
| 17 | `⌽ ⊖ ⍉ , ⍳ ⍕ ⍎ ⌻`, plus an unreachable dyadic `?` (deal) | |
| 18 | Dyadic `! ⍟ ⌈ ⌊ | *` | |
| 19 | Monadic `× ⌈ ! ⌊ - * ? + ○ | ÷ ⍟` | |
| 20 | Boolean `∧ ∨ ⍲ ⍱ ≤`, `~` | |
| 21 | Indexing, assignment, branch | |
| 22 | System functions (`⎕MAC`, `⎕DL`, `⎕FX`/function compile, the `⎕SV*` stubs, …) | JT230, JT232 |
| 23 | Read and assign hooks for 46 system variables | |
| 24 | The "APL Reference" window (loads the text file, single-key find) | |
| 25 | Reduce `/` and scan `\` | JT296/JT295 |
| 26 | Inner product `f.g` and outer product `∘.g` | JT299/JT298 |
| 27, 30, 31, 32 | `+ ÷ × -` element kernels | |
| 28 | `↑ ↓` | |
| 29 | Dyadic `○` | |
| 33 | `= ≠` | |
| 34, 35, 36 | `≥ > <`: copies of one template | |
| 37 | `⍋ ⍒` (stable bubble sort) | |
| 38 | Dyadic `∊` | |
| 39 | Compress `/`, expand `\` (no replicate) | |
| 40 | `, ⍪`: one routine; boolean matrices are joined with `CopyBits` | |
| 41 | Dyadic `⍳` | |
| 42 | Monadic and dyadic `⍴` | |
| 43 | File ▸ New: creates the workspace and its **48 system names** from the table at `$2B18EE` | JT322 |
| 44 | Workspace **loader** (File ▸ Open, `⎕LOAD`, `⎕XLOAD`) | JT325 |
| 45 | Value display (every type, including pictures and the symbol table) | JT329 |
| 46 | AppleTalk: .MPP/.ATP, an ATP socket, NBP register and lookup (`⎕PORTS`) | |
| *47* | *Missing:* Save (JT334) and Save As (JT333) | |
| 255 | Initial values of the A5 globals (unpacked by `__GetGlobals`) | |

Segments 26–42 each hold a single primitive. Program size was managed
with `UnloadSeg`, which is called after almost every cross-segment call.

---

## 3. Execution model

### 3.1 Scheduler: `InterpStep` (`$10AB2`)

Each call does the following:

1. **Event.** It calls JT1, which handles one event: menus, keys, update, activate, the network.
2. **Next workspace.** It moves the current-task index `gCurTask` (A5-$ED2) forward, round robin over the 4 task records `gTasks` at A5-$ED0. Each record is `$19A` bytes; a slot is active when its root handle at +0 is non-zero.
3. **One frame.** It peeks the top frame of that task's control stack into `gCurItem` (A5-$1258) and runs a `switch` on the frame's 16-bit code.

**Waiting never blocks.** Keyboard input, the `⎕`/`⍞` prompts, the editor
and `⎕DL` are all frames that return without popping until their condition
is met. For example, `⎕DL` waits until `Ticks ≥ pos`.

**Errors are return codes, not exceptions.** Every routine returns a code in
D0 (the 1-based index into the messages in STR# 339). `InterpStep` stores the
code in `gLastError`. On the next step, JT54 does the following:

- unwinds the control stack to the nearest function line and marks that line suspended (`pos = −1`);
- builds `⎕EN` and `⎕DM` by redirecting output into a handle;
- prints `name[line]` and the line with a caret;
- pushes `⎕ALX` (after an interrupt) or `⎕ELX` as a new latent-line frame.

**Interrupts work the same way.** Commands ▸ Interrupt Execution (Cmd-.)
simply returns error 13 ("Attention Signaled"), so an interrupt is an error
that arrives between two steps. Consulair's `CatchSignal`/`Signal` is set up
in `START` but plays almost no part in APL errors.

### 3.2 Control-stack frames (12 bytes)

| Off | Size | Field |
|---|---|---|
| +0 | L | Handle: a tokenized line, a function, or 0 |
| +4 | W | Code |
| +6 | L | `pos`: the byte position in the line, counting down. −1 means suspended. Some frame codes reuse it, e.g. for the ⎕DL deadline or for operator characters. |
| +$A | B | A: a primitive character, a saved depth, or the "branch taken" flag |
| +$B | B | B: a saved outer depth, or the number of lines |

| Code | Meaning |
|---|---|
| n ≥ 1 | Executing line n of a function. `→` sets the code to the target line and A to 1. |
| 0 | Function call pending |
| −1 | Immediate line (typed at the keyboard) |
| −2 | Latent line (⎕ELX or ⎕ALX) |
| −5 | `⎕` input being evaluated |
| −6 | `⎕` input requested |
| −7 | `⍎` |
| `FFEB` | `⍞` input |
| `FFEA` / `FFE9` | Waiting for the function / variable editor |
| `FFE2` | Pending dyadic primitive (`[` means indexing) |
| `FFE1` | Pending monadic primitive, or `←` |
| `FFD8` | Pending `/` or `\` operator |
| `FFD7` | Pending `.` product |
| `FFCE` / `FFCD` / `FFCC` | `)` / `]` / `;` markers |
| `FFC4` | `⎕DL` timer |

The stack routines are in CODE 5.

- **Control stack:**
  - JT83 pushes.
  - JT76 pops; it returns error 21, "Internal Confusion (stack)", when the stack is empty.
  - JT66 peeks at depth k.
  - JT75 overwrites at depth k.
  - Each of these also refreshes the State Indicator window, which therefore works as a live execution monitor. A "Speed" slider in that window slows execution down.
- **Value stack** (4-byte handles):
  - JT68 pushes.
  - JT82 pops.
  - JT64 peeks.
  - JT72 pops and frees.

### 3.3 Tokenized lines (type 5) and functions (type 8)

**Tokenizing.** The tokenizer JT170 (CODE 16) first runs input through the
keyboard map at A5-$24E (for example, the `^` key becomes `$E9`, ⍳), then
classifies each byte with the 256-word class table at A5-$44E. It produces
a byte string:

- APL bytes are kept as they are.
- Names become `&name&`.
- Numeric constants are parsed once and stored as `%` + a 4-byte handle + `%`.
- Comments are kept, wrapped as `⍝text⍝`.
- Parentheses and brackets are checked for balance.

**Defined functions.** JT232 compiles a function, both for `⎕FX` and for the
editor. The result is a type-8 vector:

- element 0 is the local symbol table (type 7);
- element 1 is the header;
- elements 2… are the tokenized lines.

Labels become locked integer variables in the local table.

---

## 4. Values

### 4.1 Header (every value is a handle)

| Off | Size | Meaning |
|---|---|---|
| +0 | L | Logical size (`$10 + 4·rank + data`) |
| +4 | B | Flags: `$80` temporary, `$40` has children, `$20` locked, `$10` hidden, `$08` local/system; bits 0–2 say whether a function has a left argument, a right argument and a result |
| +5 | B | Flags: on a function line, `$08` means ⎕STOP and `$20` means ⎕TRACE |
| +8 | L | Name handle (C string), or 0 for a temporary |
| +$C | B | Type |
| +$D | B | Rank |
| +$E | W | System-name id (0 = ordinary object). JT94 dispatches on it. |
| +$10 | 4·rank | Shape; the data follows |

### 4.2 Types

The table of element sizes per type is at A5-$45E.

| Type | Size | Meaning |
|---|---|---|
| 1 | 1 | Character (APL font bytes) |
| 2 | 4 | 32-bit integer |
| 3 | 10 | SANE extended float |
| 4 | 1 | Boolean, one byte per element |
| 5 | 1 | Tokenized line |
| 6 | 4 | Array of handles: index lists and the `;` list. A nested type that is mostly disabled; `⊂ ⊃ ∪` have no handlers. |
| 7 | 8 | Symbol table |
| 8 | 4 | Defined function |
| 9 | 4 | Workspace root: `[$Wsy` symbol table, `$WSI` control stack, `$Wos` value stack`]` |
| 10 | 4 | Value stack |
| 11 | 12 | Control stack |
| 12 | 4 | QuickDraw PICT (PicHandle) |
| 13 | 1 | Packed boolean, laid out as a **QuickDraw BitMap** (baseAddr, rowBytes, bounds, then the bits) |
| 14 | 1 | Like type 13, but a "picture variable" shown in the picture window |

Because booleans are BitMaps, QuickDraw can operate on them directly:
`,` and `⍪` join boolean matrices with `CopyBits`, `⌻` and `⎕CLIPBOARD`
turn pictures into bit arrays, and the picture window draws a boolean
matrix as an image.

### 4.3 Workspace file ('APLw', reader only)

The file starts with a 26-byte header whose first word must be 6; otherwise
the loader returns error 24. The object graph follows, written depth first
as `{old handle, size, raw value block}` records, with each object's
children (name, tokenized-line constants, symbol-table entries, function
lines) after it. Pointers are fixed up by position.

After loading, the loader puts ⎕PW, ⎕RL, ⎕IO, ⎕CT, ⎕PP, ⎕SF and ⎕PICT back
into the task record, prints `SAVED <date>`, and runs `⎕LX`. The writer
would be in CODE 47.

---

## 5. Primitives and numerics

**Dispatch** is in CODE 8, keyed on APL-font bytes:

- JT95 handles monadic primitives.
- JT93 and JT97 handle dyadic structural primitives.
- JT99 is the dyadic scalar engine. It builds a `$34`-byte operand descriptor (type, base, index and stride for the result and for each argument, plus a count at +$30) and calls a per-primitive kernel that loops over the type combinations.
- **Result types are fixed by the primitive:** `!` always gives an integer; `× * ⍟` always give a float; the rest give an integer unless an argument is a float.

**Numerics:**

- **Tolerance:** `⎕CT` is an *absolute* tolerance. `=` tests `x+⎕CT > y ∧ x−⎕CT < y` (CODE 33 `$2101E6–$21024A`) ✔︎ rechecked. `∊`, `⍳`, residue, max/min and `!` ignore ⎕CT.
- **Overflow:** integer `+` and `-` wrap silently; there is no overflow-to-float promotion anywhere.
- **Random numbers:** `?` and `⎕RL` use SANE `RandomX`, the Park–Miller generator (16807 mod 2³¹−1), with an extended-precision seed at task+$154. The default seed is ⎕RL = 16807.
- **Defaults** (set in CODE 43): ⎕IO 1, ⎕PP 10, ⎕PW 75, ⎕CT ≈ 1E¯13, ⎕TT 60, ⎕SF `'⎕:'`, ⎕NLT `'ENGLISH'`, ⎕PICT `22 256 0 0 0 2`.

**Algorithms:**

- Scan re-reduces every prefix, so it costs O(n²).
- `⍋` and `⍒` are a stable bubble sort.
- Reduce and scan work only along the last axis.
- `⌿ ⍀ ¨` used as operators give SYNTAX ERROR.

---

## 6. System names

CODE 43 turns each of the 48 names into an ordinary symbol whose header
carries a handler code at +$E. JT94 (CODE 8) dispatches `code + isAssign`
to a read or assign handler in CODE 22, 23, 44 or 46. Report 5 has the full
table of name → type, rank, flags, handlers and default.

Notable entries:

- **`⎕MAC`** (JT230, `$161068`) ✔︎ rechecked:
  - It peeks the argument into a stack slot (A6−$40) and locks that handle, but computes the code address from `(A4)`, the data offset from `(A4)+$D`, and `JSR`s there (`$1610A8`–`$1610D2`), saving D1–D7 and A0–A6 around the call. A4 is a register variable the function never loads. The source evidently used a `register` variable it never assigned. So `⎕MAC` jumps to an address derived from whatever A4 holds on entry, not to its argument; it almost certainly crashes. The result is D0 as an integer scalar.
  - There is no validation.
  - Assigning to `⎕MAC` returns error 17.
- **`⎕SVO ⎕SVC ⎕SVQ ⎕SVR`** (JT236/JT233/JT240/JT239, `$16263E–$16267C`) are each `moveq #17,d0; rts` ✔︎ rechecked. The AppleTalk layer in CODE 46 is live, but the shared-variable protocol on top of it is not there. The NetSet and NetMsg dialogs are not referenced by any code in this copy.
- **`⎕PORTS`** does an NBP lookup of `=:MacAPL@=` (the other MacAPL users on the network). Networking over the modem and printer ports returns 17.
- **`⎕VERSION`** reads resource `APLi` 0 and gives `2 11 31415`. The About box shows the same numbers as "version 2.11 serial 31415". Nothing computes or checks the serial.
- **`⎕DEF`** has the same handler code as `⎕VR`, so it is an undocumented alias.
- **`⎕DUMP`** always returns error 23, so the "[Symbol table]" dumper in CODE 45 cannot be reached.
- **`⎕PICT`** holds the picture window's geometry. **`⎕CLIPBOARD`** reads a PICT from the scrap and draws it into a bit array; assigning text to it always gives DOMAIN ERROR.
- **Listed but not implemented:** `⎕SAVE`, `⎕COPY` and `⎕PCOPY` are in the built-in Reference text but not in the name table.

---

## 7. User interface

- **Window kinds** (`windowKind`):

  | Kind | Window | WIND |
  |---|---|---|
  | $80 | Session | 323 |
  | $81 | Clipboard | 325 |
  | $82 | State Indicator | 326 |
  | $83 | Reference | 327 |
  | $84 | Function editor | 324 |
  | $85 | Character-vector editor | 324 |
  | $86 | Picture | 328 |

  Every text window uses TextEdit with font 242 (APL).
- **Menus:** JT57 maps MENU 317–320 to their handlers; report 6 has the complete table. Interrupt Execution returns error 13. Print Text and Quit do nothing while The Monkey is running.
- **State Indicator window:** redrawn on every control-stack push or pop, with a speed slider that slows execution.
- **Editing:** typing into a session window beeps while that workspace has an edit window open. Lock also sets the hide flag (`$E1CB2`).

---

## 8. Restrictions in the free version

**"MacAPL Key"** ✔︎ rechecked:

- At startup, CODE 10 `$A005E` calls `OpenResFile("MacAPL Key")`. If the call fails, it sets `gNoKeyFile` (A5-$1286) to −1.
- With the flag set:
  - Save and Save As are disabled (CODE 10, then JT45).
  - The menu dispatcher returns error **31**, "Not available in the runtime version" (CODE 4 `$40190` and `$401B6`).
  - Closing a workspace never asks whether to save.
- With the key file present, Save and Save As call JT334 and JT333 in **CODE 47**, and the "Save before closing?" prompt uses **ALRT 326**. Neither is in this application. The key file is almost certainly a resource file that adds both through the resource chain (inferred).
- There is no serial-number check and no other copy protection.

**Error 17, "Not available in this version":**

| Area | Where |
|---|---|
| `⎕SVO ⎕SVC ⎕SVQ ⎕SVR` | CODE 22 |
| `⊥ ⊤ ⌹` | CODE 17 and 22 (report 2) |
| `!` of a non-integer (no gamma function) | CODE 19 `$130B60` |
| Inner product with a scalar and a matrix, or with rank > 2 | CODE 26 `$1A00C6`, `$1A00E2` |
| `↑` of a type-6 array; `∊` with a type-6 left argument | CODE 28 `$1C03DA`; CODE 38 `$2607B0` |
| `,` of arrays whose ranks differ by one, unless the smaller one is a vector | CODE 40 `$2809B4`, `$280A26` |
| `⍴` with a float shape, e.g. `(6÷2)⍴1` | CODE 42 `$2A02A2` |
| `⍉` with rank > 2, `A⍉B` with rank ≥ 3; `⊖` on anything but a vector or a picture; `A⊖B` with a left argument of rank ≥ 2 | CODE 17 |
| Matrix arguments to `⎕NC ⎕EDIT ⎕LOCK ⎕HIDE ⎕EX` | CODE 22 and 23 |
| Assigning to `⎕MAC`; modem or printer-port networking; display of types 0, 9, 10, 11 and 15 | CODE 22, 46, 45 |
| System index 54, or an index outside 1–70 | CODE 8 JT94 |

Several of these are probably limits of this version of the interpreter
rather than deliberate cuts: mostly rank > 2 and nested arrays. The
`⎕SV*` stubs and the missing gamma function look like deliberate cuts,
given that the manual documents them.

---


**The file format** that the loader reads is in [workspace-format.md](workspace-format.md).

**A replacement CODE 47.** The reconstruction has a new CODE 47 written for this project ([`Reconstructed/src/CODE47_save.c`](../../Reconstructed/src/CODE47_save.c), see [`notes/CODE47.md`](../../Reconstructed/notes/CODE47.md)), and `make key` builds a "MacAPL Key" file that contains it. Its entry points are at the offsets the jump table expects (`$0000` Save, `$0010` Save As), and it writes the format `LoadWorkspaceFile` reads. It is written to the loader's code, case by case, so that it can't write anything the loader would misread. On an emulated 68000, MacAPL's own code builds a workspace (`NewWorkspace`, `CompileFunctionText`), CODE 47 saves it, and MacAPL's own `LoadWorkspaceFile` loads it back equal. It is not the lost original.
## 9. Bugs found

| Bug | Where | Status |
|---|---|---|
| `≥` and `>` on characters test *equality*, and only of the first element (the `=` loop was lost when the template was copied; `<` correctly uses `scs`) | CODE 34/35 `$2200A6`/`$2300A6` | ✔︎ rechecked |
| `≤` on characters: same problem. `ScalarLessEq`'s char–char case does `cmp.b` + `seq` on the first element only and jumps to the end, so `'ab'≤'ac'` tests `a=a` once. | CODE 20 `ScalarLessEq`, `seq` at `$140C38` | ✔︎ rechecked |
| **Monadic `!` rejects `!0` and rounds non-integers.** `MonFactorial` gives DOMAIN ERROR for any element below 1, so `!0` fails (APL: 1). Its argument goes through `ObjToInteger`, whose loose float test rounds `!2.7` to `!3` = 6. Other non-integers and every negative float give NOT IN THIS VERSION, since there's no gamma function. The values themselves are right: an exact 32-bit product up to 12!, then 12! × n × (n−1) × … × 13 in SANE. The DOMAIN ERROR exit skips the `HUnlock`s, leaving the argument locked. (`A!B` overflowing above 12 is the separate `DyBinomialInt` row.) | CODE 19 `MonFactorial` `$130B24`, test at `$130C7A` | ✔︎ rechecked |
| **Monadic `÷` on boolean, picture or bit arrays returns all 1.0.** `MonReciprocal` handles integers (`_L2X`, then FODIV of 1.0 by the element) and floats (FODIV) correctly, storing all 10 bytes of each result. For tByteBool, tPict, tBits and tPictureBits it writes the constant 1.0 (`$131DA4`) into every element without reading the argument, so `÷0 1 0` gives `1 1 1` instead of DOMAIN ERROR. There is no zero check for integers or floats either: `÷0` gives +INF (see the `÷0` row below). | CODE 19 `MonReciprocal` `$13172C`, constant loop `$1318C4` | ✔︎ rechecked |
| **`A*B` with an integer exponent uses only its low 16 bits.** `DyPower` calls `XpwrI` (SANE FOXPWRI) for integer and boolean exponents, and the glue passes the address of the 4-byte exponent's low word, which SANE reads as a signed 16-bit INTEGER. So `2*65536` gives 1, `2*40000` gives 0 (it computes `2*¯25536`), and `1.0001*70000` gives about 1.56 instead of about 1100. Float exponents go through `XpwrY` correctly. As elsewhere there are no domain checks: `¯8*÷3` gives NaN and `0*¯1` INF instead of DOMAIN ERROR. | CODE 18 `DyPower` `$1233BE`, `XpwrI` `$10976` | ✔︎ rechecked |
| `÷0` and `⍟` of non-positive numbers return ∞ or NaN instead of DOMAIN ERROR. Neither `ScalarKernelDivide` nor `MonReciprocal` tests for zero before FODIV, and `MonNaturalLog` calls `LnX` on every element (int, float, boolean) with no sign test, so `⍟0` gives −∞ and `⍟¯1` NaN. | CODE 30 `ScalarKernelDivide`; CODE 19 `MonReciprocal` `$13172C`, `MonNaturalLog` `LnX` at `$13061C`/`$1306C0` | ✔︎ rechecked |
| **`÷` with an integer and a boolean gives DOMAIN ERROR; `×`'s boolean fast path writes bitmap words into a float result.** `ScalarKernelDivide` accepts int÷int and int÷float only (else `errDomain` at `$1E0192`), and bits÷float or bits÷bits only (else `$1E052A`); float÷bits works. So `5÷(V=V)` and `(V=V)÷5` fail. In `ScalarKernelMultiply`'s float-result branch, two bit arrays of the same size (all indices 0, steps 1) take a fast path copied from the bit-result code: it advances the destination past a 14-byte BitMap header and ANDs the raw bitmap words into the float array (`and.w` at `$1F07F6`). So `(A=B)×(C=D)` gives garbage floats in the first elements and leaves the rest of the result unset. | CODE 30 `ScalarKernelDivide`; CODE 31 `ScalarKernelMultiply` `$1F07C4`–`$1F0808` | ✔︎ rechecked |
| `3⍴⍳0` (reshape of an empty array) loops forever (confirmed by the later `S⍴R` empty-argument row, loop at `$2A03AC`) | CODE 42 `PrimReshape` | ✔︎ rechecked |
| `A⊖B` rotates along the last axis. `PrimDyadicRotateFirst` checks only that **A** (depth 0) has rank ≤ 1, else NOT IN THIS VERSION, and then calls `PrimDyadicRotate`, the `⌽` code. So on a matrix `1⊖M` rotates each row instead of the columns; on a vector it is right. | CODE 17 `PrimDyadicRotateFirst` `$11083E` | ✔︎ rechecked |
| Assigning text to `⎕CLIPBOARD` always gives DOMAIN ERROR. The text case has no `break`: after copying the text into the TextEdit scrap it falls into `default: return errDomain`, and the `jmp` that should end the case (`$170FE2`) can't be reached. The variable is never emptied and the clipboard window never redrawn. | CODE 23 `$170FC6`–`$170FE2` | ✔︎ rechecked |
| Assigning to a locked object is silently ignored instead of raising error 25 (`errLockedObject`); confirmed by the later `AssignName` row (`$15082C`) | CODE 21 | ✔︎ rechecked |
| **The workspace loader never closes the file on error, and doesn't load children of nested arrays.** In `LoadWorkspaceFile`, every failure after `_Open` (SetFPos, the header Read, a version other than 6, `WS_ReadValueTree`) branches to the common exit at `$2C0508` and returns without `_Close`. The `NewWorkspaceTask` result is overwritten by the next Read without being checked, and a failed load leaves the half-built workspace in its slot. `WS_ReadValueTree` recurses into tTokens constants, symbol tables, functions, workspaces and pictures, but has no `tNested` case, so a nested array's element handles come back as the saving session's raw handle values (dangling). It also ignores the error of the first `WS_ReadRecord` and locks the handle anyway, and ignores errors from the token-constant recursion. (The saver is in the missing CODE 47, so the file format's nested case is unknown.) | CODE 44 `LoadWorkspaceFile` `$2C0484`, `WS_ReadValueTree` `$2C0158` | ✔︎ rechecked (code); not run |
| Ranges that differ from the manual: ⎕PP accepts 4–19 (manual 3–19; `$17024C`/`$170262`); ⎕PW accepts 0–120 (manual 12–255; `$17092A`/`$170938`); ⎕NC never returns 1 for labels. `SysNC` returns only 0 (`LookupName` gives VALUE ERROR), 3 (tFunction) or 2 (anything else, so labels, which are locked integer variables, give 2). An invalid name also gives 0, and when `LookupName` fails otherwise, `SysNC` returns the error without disposing its result value (a leak). | CODE 23 `QuadPP_Set`/`QuadPW_Set`; CODE 22 `SysNC` `$160D2E` | ✔︎ rechecked |
| `DefineName` ignores `SetValueCount`'s result when it grows a symbol table. If the workspace is full, it shifts entries with `BlockMove` past the end of the handle, and it has already incremented `count`. | CODE 5 `$51F76`–`$51FBC` | ✔︎ rechecked |
| When `DefineName` rebinds a name that has no value, it copies the old object's **lock** bit into four `flags2` bits (`$A01`–`$D01`, which include ⎕STOP and ⎕TRACE): the same `btst #5,4(a0)` four times, which looks like a copy-paste bug. | CODE 5 `$51E98`–`$51F14` | ✔︎ rechecked |
| `PopExec` decides whether to refresh the State Indicator by reading `elem->code` through a pointer into the control stack after it has been shrunk; it should use the popped copy. It works only because shrinking a handle never moves it. | CODE 5 `$5167E` | ✔︎ rechecked |
| `DefineName` builds the key from the raw name, while `SymTabSearch` upper-cases `⎕` names. A `⎕` name containing lower-case letters would be filed under a key that no lookup finds (latent; system names are created in upper case). | CODE 5 | ✔︎ rechecked |
| Edit Object passes the name's Pascal length byte sign-extended (`ext.w`/`ext.l`) to `LookupName` and `IsValidAPLName`. A name longer than 127 characters gets a negative length and is reported as error 23 (Symbol name error). | CODE 14 `$E0750` | ✔︎ rechecked |
| The assign hooks of `⎕IO`, `⎕PP`, `⎕PW`, `⎕RL` (and the unnamed id `$1D`) convert a copy of the handle with `ObjToInteger`, then range-check and store the number from the **original**, unconverted value. A non-integer value, such as `⎕PW←80.0` or a boolean like `⎕IO←1=1`, is read as raw bytes (the float's first word, or the bitmap's base address) and usually gives DOMAIN ERROR. | CODE 23, e.g. `$170920` (⎕PW) | ✔︎ rechecked |
| Reading `⎕CLIPBOARD` checks neither `SetHandleSize` call (text or picture). When memory is short, it then copies the scrap or draws the picture past the end of the value's handle. | CODE 23 `$170BB8`, `$170C90` | ✔︎ rechecked |
| Reading a picture from `⎕CLIPBOARD` allocates `rows × cols` bytes for the bit image instead of `rows × rowBytes` (it computes `rowBytes` and stores it in the BitMap), about 8 times what is needed. Large pictures can fail for lack of memory. | CODE 23 `$170C76`–`$170C90` | ✔︎ rechecked |
| The `⎕CLIPBOARD` picture bitmap is never erased before `DrawPicture`; nothing calls `EraseRect` or clears the grown handle. Pixels that the picture doesn't paint keep whatever bytes were in memory (inferred from the code; not tested on a Mac). | CODE 23 `$170C90`–`$170D60` | ✔︎ rechecked |
| Assigning a rank-2 integer, float or byte-boolean matrix to `⎕CLIPBOARD` is a **use-after-free**. The value is converted with `ObjToPackedBool` and recorded as a picture; the converted copy is then disposed (`$170F0E`), and the shared tail calls `SetValueCount` on it and writes through it (`$17101C`–`$171030`). The original value is never emptied. | CODE 23 `$170F02`–`$171030` | ✔︎ rechecked |
| Assigning a character scalar (rank 0) to `⎕CLIPBOARD` takes the text length from offset `+$10` (`$170F54`), where a scalar keeps the character itself in the high byte, so the "length" is at least $01000000 for any non-NUL character. `NewHandle` then fails and it returns WS FULL (`$170F6C`), but the old `TEScrpHandle` has already been freed (`$170F4C`) and is left dangling. `TEScrpLength` gets only the low word (`$170F78`), so text of 32768–65535 characters gives a negative scrap length and longer text wraps. | CODE 23 `$170F30`–`$170FA8` | ✔︎ rechecked |
| `⎕PICT` assignment has no range checks:<br>• each element is read as its low word (`$1710EC`–`$171174`), so 70000 wraps;<br>• negative sizes go straight to `SizeWindow` (`$171202`, called when both are non-zero);<br>• elements 5 and 6 are stored (+$176/+$178) but never read.<br>Resizing leaves the current GrafPort set to the picture window (`$171208`). Reading `⎕PICT` does nothing (`QuadPICT_Get` `$171040` returns at once), so after the user drags the picture window `⎕PICT` still holds the old position. `DisplayValue` takes each dimension from `⎕PICT` if non-zero, else from the picture (at least 16, `$2D115C`–`$2D11C6`), and moves the window to the `⎕PICT` position only when it creates the window (`$2D106E`–`$2D10C4`), so a dragged window stays put until it is closed or `⎕PICT` is assigned again. | CODE 23 `$171050`, `$171040`; CODE 45 | ✔︎ rechecked |
| When `DisplayValue` sizes integer matrix columns, it takes `abs(x)` *before* testing the sign, so the `¯` of a negative number is not counted (only ¯2147483648 gets the extra column), while the padding does count it. Columns whose widest number is negative misalign by one, e.g. `2 2⍴¯100 1 2 3`. | CODE 45 `$2D083A`–`$2D0866` | ✔︎ rechecked |
| `DisplayValue` prints the elements of a nested array back to back, with no blank between them, so `(1 2)(3 4)` shows as `1 23 4`. Boolean arrays print with a leading blank (` 1 0 1`). Higher-rank arrays get only one blank line between planes, whatever the rank. | CODE 45 `DisplayValue` | ✔︎ rechecked |
| Floats in scientific notation get an explicit `+` and a zero-padded 2-digit exponent (`E+05`, `E-05`). `DisplayValue` only turns `-` into `¯`, so large numbers show as `1.234E+15` and small ones as `1E¯05`, not APL's usual `1.234E15` / `1E¯5`. Fixed notation is used only for exponents −3…⎕PP−1, so `0.0001` shows as `1E¯04`. A negative zero would print as `¯0`, since the sign comes from SANE's decimal record. | CODE 45 `FormatExtended` `$2D00DC` | ✔︎ rechecked |
| When a function line is printed (`∇` display, `⎕CR`/`⎕VR`, error reports), `PrintFunctionLine` restores blanks only where a token delimiter (`&` or `%`) is *directly* followed by `&` or `%`. A constant's closing `%` is skipped together with its handle and never tested, and the `@` alignment pad that the tokenizer puts before a constant (on even length) hides the delimiter. So `1 F 2` likely prints as `1F 2`, and `A F 2` as `A F2` or `A F 2` depending on where the constant falls; the merged text means something else if re-entered. | CODE 45 `$2D1316`–`$2D1376`, CODE 16 `TokenizeLine` | ✔︎ rechecked (mechanism); output inferred |
| `PrintFunctionLine` prints character constants between quotes but does not double an embedded `'`. It prints numeric constants through `DisplayValue`, i.e. with `⎕PP` digits (and `E+nn`), so function text loses precision. The error-caret column skips `&`/`@` bytes without counting them, so it likely drifts right after names. | CODE 45 `PrintFunctionLine` | ✔︎ rechecked |
| `TokenizeLine` stores a string with a doubled quote wrongly. It counts `''` as one character but then `BlockMove`s that many raw source bytes, so `'IT''S'` is stored as `IT''` (the doubled quote is kept and the last character lost). | CODE 16 `$1010D6`–`$101104` | ✔︎ rechecked |
| `TokenizeLine` checks bracket balance only as `parens + brackets == 0`, and never the order, so `(1]`, `[1)` and `)(` are all accepted. | CODE 16 `$10122A`–`$101234` | ✔︎ rechecked |
| More `TokenizeLine` problems:<br>• a comment ends at the next `⍝`, after which the rest of the line is tokenized as code again;<br>• the number scan treats blanks and `E`/`e` as part of the number, so `2 EXP 3` hands `2 E` to `ParseNumericLiteral`;<br>• `¨` is rejected as an illegal character;<br>• a label is read with the blanks removed (`A B:` becomes `AB:`);<br>• string constant handles are stored masked with `$7FFFFF`, numeric ones in full. | CODE 16 `TokenizeLine` | ✔︎ rechecked |
| `ReportAPLError` keeps the caret indent (function name length + 4 + line-number digits) in the length byte of its `Str255` buffer and reads it back sign-extended. With a name of about 124 characters or more the indent is negative and the blank loop (`while (--n != -1)`) runs about 2³² times, so the error report hangs. A total of exactly 256 wraps to 0 and prints 6 blanks instead. The caret is only drawn for columns 0–99. | CODE 4 `ReportAPLError` ($40F8E) | ✔︎ rechecked |
| `ReportAPLError` doesn't check the `⎕DM` lookup and calls `SetHandleSize(⎕DM, 20)` without checking the result. It also never resets `⎕DM`'s type or rank, so a `⎕DM` that isn't a character vector is overwritten as if it were one. | CODE 4 `$40FDA`–`$41010` | ✔︎ rechecked |
| `ReportAPLError` sets `⎕DM`'s length to the captured bytes minus one (`$41408`; shape `$4141E`), assuming the text ends in CR. For `errStopPoint` the message and caret are skipped (`$4125C`, `$412F6`–`$41304`), so the text ends in `] ` and the trailing blank of `NAME[n] ` is cut. For a task that isn't a workspace the message goes to an alert (`$41252` → `ShowErrorAlert`) and nothing is captured; whether `⎕DM` then gets length −1 depends on the unchecked `⎕DM` lookup (see the row above), which for such a task probably fails. | CODE 4 `ReportAPLError` | ✔︎ rechecked; non-workspace case uncertain |
| When the top function item is `ecCallPending` (an error after the call, before line 1 runs), `ReportAPLError` takes that item's handle (`$41118`) as the line to show. Normally the item below is the caller's line item, so `PeekExec(1)`/`PopExec` (`$41188`–`$411B2`) drop the pending item and the caller's line is shown, which is right. Only when the item below is also `ecCallPending`, or `PeekExec`/`PokeExec` fails (`$411F8`), are the function value's bytes passed to `PrintFunctionLine` (with no name). | CODE 4 `$410C6`–`$411F8` | ✔︎ rechecked (code); effect inferred |
| More `ReportAPLError` details:<br>• if `⎕ELX`/`⎕ALX` doesn't tokenize, the syntax error is dropped and `⎕DM` is displayed instead;<br>• when the `⎕ALX` lookup fails, it doesn't fall back to `⎕ELX`;<br>• the `line`/`pos` arguments (InterpStep's `gErrFrame`) are never used;<br>• `TECurrentColumn` reads the byte before the text when the session text is empty. | CODE 4 `ReportAPLError`, CODE 5 `TECurrentColumn` | ✔︎ rechecked |
| **Dyadic user functions get their arguments swapped.** Lines are scanned right to left, so for `A F B` the value `B` is pushed first and `A` ends up on top; dyadic primitives read the top as the left operand (e.g. `↑` takes its counts from depth 0). On entry `InterpStep` pops the top into `gRightArg` and binds it to the header name flagged `vfFnRightArg` (the right argument, as `CompileFunctionText` sets it), and binds the second value to the left-argument name. So inside `Z←A F B`, `A` holds the right operand and `B` the left one. (`gLeftArg = gRightArg` before the second pop is dead.) | CODE 1 `$11530`–`$11604` | ✔︎ rechecked (code); not run |
| A function call keeps its number of lines in the item's byte `b` (`count − 2`), and the end-of-line test compares it sign-extended (`ext.w`, `code ≤ b`). A function with 128–255 lines therefore returns after its first line, and one with 256 or more lines wraps modulo 256. | CODE 1 `$121D4`–`$121E4` (set at `$11852`) | ✔︎ rechecked |
| Locals live in the function object (`APLFunction.locals`), not per call. Entry overwrites the argument variables in place, and the return empties every local that isn't a label. So recursion doesn't work: an inner call overwrites the outer call's arguments, and on return the outer call's locals have no value. | CODE 1 `$11516`–`$1160A`, `$12270`–`$1237C` | ✔︎ rechecked |
| With a stop set on line 1 (`⎕STOP`), entry raises `errStopPoint` before it pops and binds the arguments. ReportAPLError then disposes the values, so the suspended function runs with its header names unbound (or holding the previous call's values) when it's resumed. | CODE 1 `$114C8`–`$1150A` | ✔︎ rechecked |
| More `InterpStep` details:<br>• errors from `PopValue` and `ObjCopyIntoVar` at entry (`$1153A`/`$1155E`, `$115D8`/`$11600`) are overwritten by the next call, so only the last one counts;<br>• an immediate line that fails is popped by `ReportAPLError` without `DisposeValue` (`$410F8`; a normal line end disposes at `$1215A`), which leaks its tokenized line and constants;<br>• an empty `⎕` input line turns the new (empty) token handle into a char vector that's never stored back (`$10F18`–`$10F48`), so it leaks;<br>• `ecDelay` compares the deadline with `Ticks` **unsigned** (`cmp.l`/`bcs` at `$11622`–`$1162A`), so a deadline that wraps past $FFFFFFFF ends at once. | CODE 1 `InterpStep` | ✔︎ rechecked |
| `CompileFunctionText` skips blanks without checking the row width of a matrix argument (`⎕FX`): the skip loops (`$160132`, `$160212`, `$1608C0`) test only the blank class and decrement the 'characters left in this row' counter, which can go negative. An all-blank row therefore collects every following row into one line (up to a CR or the end); the line end then lands at the next row anyway (`$160A2A`), so the following rows are compiled a second time as their own lines. The header's trailing-blank skip (`$160212`) has no width check, so an indented line 1 is parsed as more header names (typically a SYNTAX error) whether or not the header row ends in a blank. Body lines skip only leading blanks. CR-separated text from the editor isn't affected. | CODE 22 `CompileFunctionText` | ✔︎ rechecked |
| `CompileFunctionText` keeps only the last three header names: with a fourth name the first one is silently dropped, so `A B F C` defines `B F C`, a function named `F` with left argument `B`. | CODE 22 `CompileFunctionText` | ✔︎ rechecked |
| On any error `CompileFunctionText` leaves the new function value (with its locals and the lines so far) undisposed, and when `TokenizeLine` fails it also leaks that line's character vector. Every failed `⎕FX` or editor close leaks memory. | CODE 22 `$160B1C` | ✔︎ rechecked |
| More `CompileFunctionText` details:<br>• after a local name, the next character is skipped whatever it is, so `;A+B` declares `A` and `B`;<br>• header name lengths are stored in a byte;<br>• a label is only recognized when `:` directly follows its name (`L1 :` is passed to the tokenizer, which rejects it);<br>• the error line is 0 for the header and 1-based otherwise, ignoring `⎕IO`. (The editor uses it as a `lineStarts` index; that's correct, because `OpenEditWindow` sets `crOnly = −1`, so editor lines never wrap.);<br>• the fourth argument is only ever cleared.<br>• (asm recheck) a local name ends where the blank skip stops (`$1602F6`/`$160302`), so `;A ;B` defines a local named `A ` with the blank, and `;A B` names `A ` and swallows `B`. | CODE 22 `CompileFunctionText`, CODE 6 `CloseEditWindow` | ✔︎ rechecked |
| `⎕FX` replaces whatever already has the name, with no checks: `DefineName` disposes the old object. This includes a variable, a locked function, and a function that is running or suspended. In the last case the exec stack still holds handles to its disposed lines, so continuing that function (or `⎕FX` of the function that's executing it) uses freed memory. `⎕` is a name-start character, so a header like `⎕IO` is accepted too and replaces the system variable's object. | CODE 22 `SysFX` `$160BFC`, CODE 5 `DefineName` | ✔︎ rechecked (code); effect inferred |
| On a definition error `⎕FX` returns the failing line as a number: 0 for the header and *k* for line *k*, regardless of `⎕IO`. With the default `⎕IO←1` (set in `NewWorkspace`) the row index is one too low, and a header error returns 0, which isn't a valid row. | CODE 22 `SysFX` | ✔︎ rechecked |
| `⎕FX` only accepts a character matrix: a CR-separated vector, which `CompileFunctionText` can compile and the editor uses, is rejected with RANK ERROR. | CODE 22 `SysFX` | ✔︎ rechecked |
| When `DefineName` replaces an object that has no value, the new value inherits the old one's attribute bits. The last four copies (bit fields `$A`–`$D` = `flags2` `$20` trace, `$10`, `$08` stop, `$04`) all test the old object's `vfLocked` bit (`btst #5,4(a0)`) instead of the matching `flags2` bits. The new object gets trace, stop and both unknown bits set if the old one was locked and cleared otherwise, whatever its own settings were. | CODE 5 `$51E90`–`$51F14` | ✔︎ rechecked |
| `DefineName` increments the table's count *before* growing it and ignores the `SetValueCount` result. If growing fails, the count is one too high and `BlockMove` shifts entries past the end of the handle. | CODE 5 `$51F5E`–`$51FBC` | ✔︎ rechecked |
| `DefineName` disposes the old object without checking it: a locked or running function, a variable, or a system name is replaced (see `⎕FX` above). It also doesn't check whether the old object is the value being defined, in which case it would store a freed handle. A name that isn't found anywhere goes into the last table searched, which for context 0 or a function is the global table. | CODE 5 `$51F4C` | ✔︎ rechecked |
| **The left argument of a dyadic user function is evaluated in the callee's scope.** `InterpStep` pushes the `ecCallPending` item for `F` as soon as it reaches the name, before the left argument (to the left of `F`) has been evaluated. `LookupName` treats every `ecCallPending` item as an active scope; function values always have `vfHasChildren`, so the test never excludes one. So while `A` in `A F B` is evaluated, `F`'s header names, locals and labels shadow the caller's names. With header `Z←A F B`, `A F B` likely gives VALUE ERROR, since `F`'s local `A` has no value. A left argument that names one of `F`'s labels gets the label's line number. | CODE 5 `LookupName` `$51B56`, CODE 1 `$11910` (push), CODE 5 `NewValue` (flag) | ✔︎ rechecked (code); effect inferred |
| `LookupName` would return other `SymTabSearch` errors at once without setting `*found`, `*table` or `*index` (`$51B98`–`$51BB0`), but `SymTabSearch` only ever returns 0 or VALUE ERROR, so that path is dead. It does call `ElementPtr` for index −1 when the exec stack is empty (`$51B00`–`$51B12`) and doesn't check the result; the loop then ends (`$51B22`) before the pointer is used. | CODE 5 `LookupName` | ✔︎ rechecked |
| `SymTabSearch` upper-cases a `⎕` name it searches for (key and bytes 4..) but compares it with the stored name as is, and `DefineName` stores the key from the raw bytes. A `⎕` name stored in lower case (e.g. a function header `⎕foo`, since `⎕` is a name-start character) can never be found again, and redefining it inserts another entry. It also writes `*found = 0` before its own NULL check. Searches are linear. | CODE 5 `SymTabSearch` `$51804` | ✔︎ rechecked |
| (Extends the earlier locked-assignment row: labels and system functions too.) `AssignName` returns success and does nothing when the target is locked. It tests `vfLocked` before the function check, so assigning to a label (`L1←5`), a locked function, or a system function (`⎕CR←5`, `⎕FX←M`; NewWorkspace creates these as locked `tFunction` objects) is silently ignored instead of giving SYNTAX ERROR. The value stays on the stack as the result. | CODE 21 `AssignName` `$15082C` | ✔︎ rechecked |
| `ObjCopyIntoVar` (used by every assignment and by function entry) calls `SetHandleSize(dst, size)` without checking it, then `BlockMove`s `size` bytes into it. If the variable can't grow, the copy overruns the heap block. `AssignName` also sets `TF_MODIFIED` even when the copy fails. | CODE 16 `ObjCopyIntoVar` `$100170` | ✔︎ rechecked |
| `ObjCopyIntoVar` copies a value with a plain `BlockMove`, which is a shallow copy (`ObjDeepCopy` exists but isn't used). After `B←A` with nested `A`, both variables point at the same element handles. Erasing or redefining one (`DefineName` → `DisposeValue` → `DisposeIfTemp` on each element) leaves the other with freed elements. Overwriting a nested variable also never frees its old elements, so they leak. | CODE 16 `ObjCopyIntoVar` `$100298`–`$1002BA` | ✔︎ rechecked (code); effect inferred |
| Likely consequence: **assigning a nested array frees its elements at once.** Nested values come from `CollectIndexList`, which folds `;` lists at `(`, `[` or the line start. The list is nameless and so temporary (`NewValue` sets `vfTemporary` for every nameless value), and each element is the popped value as it is. With computed elements, `A←((1 2);(3 4))` shallow-copies the list into `A` and leaves the temporary list on the stack as the result. At the end of the line `InterpStep` discards it with `PopAndDispose`, and `DisposeIfTemp` → `DisposeValue` frees the temporary elements, which `A` still points at. With variable elements, `L←(B;C)` stores the objects `B` and `C` themselves, so `L` changes when `B` is reassigned and dangles when `B` is erased. | CODE 5 `DisposeIfTemp` `$50EA2`, `NewValue` `$504EE`, CODE 1 `CollectIndexList` `$1245E`, CODE 16 `ObjCopyIntoVar` | ✔︎ rechecked (mechanism); effect inferred |
| `BuildIndexList` (dyadic `;`, JT225) is unreachable. `CallDyadicPrim` is only called for `ecPendingDyadic` items, which carry a primitive character or `[`, never `;`, because the line scanner turns `;` into a marker first. Its latent problems: an unchecked `SetValueCount`; a nested right operand (from parentheses or a function result) is flattened into the list; and the stored elements stay temporary while `ObjDeepCopy` makes nested children non-temporary, so ownership is inconsistent. Renamed `BuildIndexList_Dead`. | CODE 21 `$151882` | ✔︎ rechecked |
| `CollectIndexList` loses errors from inside a `;` list. When a segment holds more than one value (e.g. `(A B;C)`) it sets `errSyntax` and breaks out of the loop, but the code after the loop still handles the last segment, and its `PopValue` overwrites the error with `errNone`. The result is a list holding only the segments to the right; the extra values stay on the value stack below it, uncounted by `valueDepth`. A failed `AppendData` (WS FULL) in the loop is lost the same way. | CODE 1 `$1250C` (error) → `$125B0` (overwrite) | ✔︎ rechecked |
| `CollectIndexList` never frees the half-built list or the values it already popped when it returns an error.<br>Errors inside the loop (SYNTAX at `$1250C`, AppendData/PopExec errors) jump to the normal exit `$12574`; if the last segment holds a value, its PopValue (`$125B0`) overwrites the error and the list is pushed anyway. | CODE 1 `CollectIndexList` | ✔︎ rechecked |
| **Errors and prompts throw away the values of suspended lines.** `ReportAPLError` starts with `do PopAndDispose() while ok`, and `InterpStep` does the same before every new input prompt. Both empty the task's whole value stack, not just the failing expression's values. A suspended function line that still had operands pending (e.g. the value of `G Y` in `Z←(F X)+G Y` when `F` fails) loses them. Resuming it (`→⎕LC`) then likely computes with missing operands or gives SYNTAX/VALUE ERROR. ReportAPLError's later loop, which keeps values up to the call's saved depth, has nothing left to keep. | CODE 4 `$40F9E`, CODE 1 `$10C0C` | ✔︎ rechecked (code); effect inferred |
| `PopValue` decrements `valueDepth` on every pop. `valueDepth` only counts the current segment (`(`, `[` and `;` save the outer count in their markers), so these pop-everything loops can drive it negative. `ReportAPLError` resets it to 0 only when the exec stack ends up empty. While a function is suspended after an error inside parentheses with values outside (`Z←(2÷0)+3`), the counter likely stays at −1. Each immediate result then brings it back to 0, so it isn't displayed (and is cleared by the next prompt). | CODE 5 `PopValue` `$51362`, CODE 4 `ReportAPLError` | ✔︎ rechecked (code); effect inferred |
| **Memory-allocation failures are never detected when values grow.** After `_SetHandleSize`, `SetValueCount` ignores D0 and tests the low-memory word `$0A60`. That's `ResErr` (the Resource Manager's last result, ToolEqu `ResErr EQU $A60`); the Memory Manager reports in `MemErr` (`$220`), which the program never reads. A failed grow therefore returns `errNone`, and the caller writes past the end of the block instead of getting WS FULL. The same check is in `AppendData`, the `ObjTo…InPlace` conversions (`ByteBoolToInt`, `ByteBoolToFloat`, `IntToFloat`, `PackedBoolToInt`, `PackedBoolToFloat`) and `TextToCharMatrix`. Every `PushValue` and every growing assignment depends on it. (A stale non-zero `ResErr` would instead make a successful grow report WS FULL.) | CODE 5 `$51202`, `$5125C`; CODE 16 `$101782`, `$101866`, `$10195A`, `$101AEC`, `$10210C`, `$102244` | ✔︎ rechecked |
| **`S⍴R` writes past its result whenever the count isn't a multiple of `≢R`.** The fill loop copies `n = min(×/S, ≢R)` elements per pass and subtracts `n` from the remaining total, but never shortens the last pass. So `5⍴1 2 3` copies 6 elements into a 5-element block, and `7⍴⍳4` copies 8. | CODE 42 `PrimReshape` `$2A03AC`–`$2A03D2` | ✔︎ rechecked |
| (Confirms the earlier `3⍴⍳0` row with the loop at $2A03AC.) **`S⍴R` with an empty `R` and a non-empty shape never ends**: `n = 0`, so the remaining total never decreases, and the loop doesn't poll events. `3⍴''` or `2 2⍴⍳0` hangs MacAPL (APL would fill with the prototype). | CODE 42 `PrimReshape` `$2A03AC` | ✔︎ rechecked |
| More `PrimReshape` problems:<br>• it reads `S`'s data through a pointer taken *before* `NewValue` allocates the result, so heap compaction during that `NewHandle` leaves it stale;<br>• the element count `×/S` is multiplied with `LMULU` and only a negative product is rejected, so `65536 65536⍴0` silently gives an empty result and other overflows give a huge count, which `SetValueCount` (ResErr bug) may not refuse;<br>• for a nested `R` the element handles are copied as they are: repeated elements share one handle, and all are shared with `R`, which is popped and disposed straight after, so the result's elements are freed (and later freed again);<br>• a float shape gives NOT IN THIS VERSION even for `2.0`;<br>• a byte-boolean `R` comes back as packed bits. | CODE 42 `PrimReshape` | ✔︎ rechecked |
| `ObjToPackedBool` draws a picture (`tPict` → bits) with `OpenPort` on a local `GrafPort`, `SetPortBits`, `DrawPicture`, `ClosePort`, and never saves or restores the current port. Afterwards `thePort` points at the closed port in a stack frame that has just been popped, so the next QuickDraw call works on freed stack memory. The bitmap's bits (fresh `NewHandle`, not cleared) aren't erased before drawing, so the picture's background is whatever was in memory. | CODE 16 `ObjToPackedBool` `$10200E`–`$102036` | ✔︎ rechecked |
| More `ObjToPackedBool` problems:<br>• `tPictureBits` is converted by changing the type byte of the value itself, not a copy; a caller passing a variable changes the variable;<br>• for an unsupported type it returns DOMAIN ERROR but still stores the new empty bitmap in `*value` (`ObjToByteBool` does the same, also for nested → NOT IN THIS VERSION), so the caller loses its handle to the original and the new value leaks;<br>• a boolean matrix with 0 columns sets `gScalarExtent = 0`, and `NewValue` then divides by zero (see the NewValue row).<br>(asm recheck: the divide by zero is in NewValue's bitmap header fix-up, an unconditional `LDIVU` count/`gScalarExtent` at `$50694`–`$5069C`.) | CODE 16 `ObjToPackedBool` | ✔︎ rechecked |
| **Float booleans are accepted far too loosely.** `ObjToByteBool` and `ObjToPackedBool` test a float `x` with `r = rint(x)`, `0 ≤ r ≤ 1` and `trunc(x + (1 − ⎕CT)) = r`. That accepts every `x` in (0.5, 1+⎕CT) as 1 and every `x` in (−0.5, ⎕CT) as 0, instead of only values within `⎕CT` of 0 or 1. So boolean functions given `0.7` or `¯0.3` (e.g. `~0.7`, compress, or reshaping a boolean) quietly treat them as 1 or 0 instead of giving DOMAIN ERROR. | CODE 16 `ObjToByteBool` `$100938`–`$100A1C`, `ObjToPackedBool` `$101EC0`–`$101F98` | ✔︎ rechecked |
| **`ObjToInteger` rejects every negative float and rounds positive ones.** It accepts a float when `trunc(x + (1 − ⎕CT)) = rint(x)` (the same test as the boolean conversions). For `x ≥ 0` that accepts anything in (n − 0.5, n + ⎕CT) as n, so `2.7↑V` takes 3. For a negative `x`, truncation toward zero makes the left side one more than `rint(x)`, so even `¯2.0` gives DOMAIN ERROR. Any integer argument that arrives as a float fails when negative: take/drop/rotate counts, `⎕IO`/`⎕PP`/`⎕PW` assignments, `(¯6÷2)↑V`, … | CODE 16 `ObjToInteger` `$100526`–`$1005E8` | ✔︎ rechecked |
| `CallDyadicPrim` has no handler for 11 characters whose class says "dyadic function", so the parser accepts them dyadically and the call returns SYNTAX ERROR instead of NOT IN THIS VERSION. These are $B1, `⊂` $BD, $C0, `∪` $C3, `⊃` $C5, $C8, $D6, $E4, $E7, `⍒` $ED and `⍋` $EE. $C0/$C8 have exactly the class of `/` and `\` ($0420), so they're probably `⌿`/`⍀`: `A⌿B` and `A⍀B` (first-axis compress/expand) don't work, though `+⌿` does. Dyadic grade (collating sequence) isn't supported either. | CODE 8 `CallDyadicPrim` `$805EA` | ✔︎ rechecked (dispatch); glyphs inferred |
| **`array f scalar` builds its boolean result with the wrong width.** For the bit width of a packed-bit result (`gScalarExtent`, which `NewValue` and `SetBit`/`GetBit` use), `ScalarDyadic` reads `shape[rank−1]` of the right operand at the left operand's rank when only the right one is a scalar ($8085C uses −$48(A6) = right; it should be −$44 = left). For a vector on the left that's the scalar's own data. Every comparison and logical function (`= ≠ < ≤ ≥ > ∨ ∧ ⍱ ⍲`, and `⌈ ⌊ |` on booleans) with an array on the left and a scalar on the right is affected. The likely effects, following the code, depend on the scalar:<br>• `V=0`: width 0, so `SetBit` maps every element to bit 0 (`LDIVU` by 0 returns $7FFFFFFF, row offset 0) and all elements read back as the last comparison;<br>• `V=k` with `k` > `≢V` or negative: no pixel bytes are allocated (rows = 0), so `SetBit` writes past the block;<br>• a float or character scalar (`V>0.5`, `V=' '`): the width comes from its data bytes and is over $7FFF, so `NewValue` returns LENGTH ERROR;<br>• `0<k≤≢V`: a different but self-consistent layout;<br>• a matrix on the left reads past the scalar's block.<br>`scalar f array` and `array f array` are correct. | CODE 8 `ScalarDyadic` `$80826`–`$8086C`, `NewValue`, `SetBit` | ✔︎ rechecked (code); effects inferred, not run |
| `ScalarDyadic` locks both operands before checking types, ranks and shapes, and the DOMAIN/RANK/LENGTH returns don't unlock them. Each such error leaves two handles locked (heap fragmentation), including variables, which stay locked from then on. | CODE 8 `ScalarDyadic` `$806CC` (locks), first early return `$806FE` | ✔︎ rechecked |
| Dyadic `?` (deal) gives SYNTAX ERROR. `?` is classed as a scalar dyadic, so `CallDyadicPrim` sends it to `ScalarDyadic`, but `SelectScalarKernel` has no kernel for it (it returns 6). `PrimDyadicDeal_Dead` exists but nothing calls it. Dyadic `~` gets the same treatment. | CODE 8 `SelectScalarKernel` `$80000` | ✔︎ rechecked |
| Disk-inserted events are ignored: `DoOneEvent` sends `diskEvt` to `DoDiskEvent` (JT51), which is empty, so there's no `DIBadMount`. An unreadable or uninitialized disk is not offered for formatting and stays in the drive without a message. `driverEvt` goes to the empty `DoDriverEvent` (JT49). | CODE 3 `$30270`, `$30272`; CODE 1 `DoOneEvent` | ✔︎ rechecked |
| `RectMinusScrollBars(w, r)` is meant to set `*r` to the window's port rectangle minus the scroll bars. Instead it stores `&w->portRect` into its own `r` argument slot and subtracts 15 from that rectangle's bottom and right, so it shrinks the window's real `portRect` and never writes `*r`. Latent: its only caller, `NewWindowTE`, is unreferenced. | CODE 4 `$40EAC`–`$40ED2` | ✔︎ rechecked |
| One A5 global (A5−$122A, `gPrintPortOrVRFlag`) is both the printer port during printing (`PrintBegin` `$700D4`, cleared `$7019E`) and the `⎕VR` "number the lines" flag (`SysVR` `$162100`–`$162182`); `DisplayValue` numbers function lines whenever it's non-zero (`$2D0D20`). The uses do overlap: Print Objects displays functions while the port is set, so printed functions get the ∇ header and `[n]` numbers, which is probably intended. The PrLink glue that all `Pr…` calls share saves D4/A3/A4 into a 12-byte area inside CODE 12 (`$C00EC`, `gPrPicFileSavedRegs`), which isn't reentrant (it would matter only for a nested Pr call, e.g. from an idle proc). | CODE 7, CODE 22 `SysVR`, CODE 45 `DisplayValue`; CODE 12 `$C009A`–`$C00EC` | ✔︎ rechecked; not a bug in practice |
| **`=` uses `⎕CT` as an absolute tolerance with a strict `<`.** `DyEqual` treats floats `a`, `b` as equal when `|a−b| < ⎕CT`, and an int `x` and float `y` when `y−⎕CT < x < y+⎕CT`. APL's tolerance is relative (`|a−b| ≤ ⎕CT × max(|a|,|b|)`) and inclusive. Effects:<br>• with `⎕CT←0` a float is never equal to itself (`1.5=1.5` gives 0, `2=2.0` gives 0);<br>• with the default ≈1.42E¯14, tiny values all compare equal (`1E¯15=2E¯15` gives 1);<br>• large values get no tolerance (`3E9=1E10×0.3` can be 0 after rounding). | CODE 33 `DyEqual` `$2104D2`–`$2104FC` (float), `$2101E6`–`$21024C` (int-float) | ✔︎ rechecked |
| **`<` says equal floats are less.** `ScalarKernelLess` adds `⎕CT` to the right operand for int<float and float<float (`a < b + ⎕CT`), where a tolerant `<` needs `a < b − ⎕CT` (as its float<int case does, `a + ⎕CT < b`). So `1.5<1.5`, `X<X` for any float `X`, and `2<2.0` give 1, and values up to `⎕CT` above `b` count as less. Character arguments are compared as unsigned bytes instead of giving DOMAIN ERROR; comparisons with packed bits are exact. | CODE 36 `ScalarKernelLess` `$2401B0`–`$2401C8` (int<float), `$2403E8`–`$2403F6` (float<float) | ✔︎ rechecked |
| (Extends the earlier `≥`/`>`/`≤` character rows.) **Every inequality gets equal mixed int/float values wrong, and `≤ ≥ > ≠` compare characters for equality.** All six comparison kernels use one 10-case template (char, int–int, int–float, int–bits, float–int, float–float, float–bits, bits–int, bits–float, bits–bits), and the `⎕CT` term is put on the wrong side in some cases:<br>• `<`: int<float and float<float (`2<2.0`, `1.5<1.5` → 1; see above);<br>• `≤`: float≤int (`2.0≤2` → 0);<br>• `≥`: float≥int (`2.0≥2` → 0);<br>• `>`: int>float (`2>2.0` → 1).<br>The char–char case of `≤ ≥ > ≠` is a copied `seq` (test for equal), so `'a'≤'b'` is `'a'='b'` and `'a'≠'b'` gives 0; only `<` compares characters. Comparisons against packed bits are exact. `=`/`≠` are consistent with each other (absolute, strict). | CODE 20 `ScalarLessEq` `$140B90`, CODE 34 `ScalarKernelGreaterEq` `$220000`, CODE 35 `ScalarKernelGreater` `$230000`, CODE 33 `DyNotEqual` `$210922` | ✔︎ rechecked |
| **Integer `+` and `-` wrap silently.** `SelectScalarKernel` gives int+int and int−int an integer result, and the kernels use a plain `add.l`/`sub.l` with no overflow test, so `2147483647+1` gives `¯2147483648` (APL would switch to floating point). `×` is always float, so it doesn't overflow. | CODE 27 `ScalarKernelAdd` `$1B0098`, CODE 32 `ScalarKernelSubtract` `$200098` | ✔︎ rechecked |
| (Extends the earlier `÷0` row: also integer and boolean `÷`.) **`÷` doesn't check for zero.** Integer and float division go straight to SANE `FODIV`, so `1÷0` gives `INF` and `0÷0` `NAN` (SANE's default results) instead of DOMAIN ERROR and 1. Boolean `÷` boolean uses `LDIVS`, whose zero divisor returns 2147483647, so `1÷0` and `0÷0` on booleans give 2147483647. | CODE 30 `ScalarKernelDivide` (`FODIV`), `$1E04EC` (`LDIVS`) | ✔︎ rechecked |
| **Correction: `0|B` gives `B`, as it should; boolean `A|B` is wrong instead.** An earlier row said integer residue gives 0 for a zero divisor. In fact every residue case tests A first and returns B when A is 0 (int: `$122540`; also `$122B32`, `$12277A`), so `0|5` is 5. But for two booleans `SelectScalarKernel` picks a bit result, and that case stores `B`'s bit without reading A (`$1232E8`), so `1|1` gives 1 instead of 0. | CODE 18 `DyResidue` | ✔︎ asm (reconstruction) |
| (Same as the earlier `A!B` overflow row, now traced to `IntFactorial`.) **`A!B` is wrong for `B > 12`.** Binomial computes `B! ÷ (A! × (B−A)!)` with the 32-bit `IntFactorial` and integer `LMULS`/`LDIVS`, and 13! already overflows 32 bits. So `5!20` (15504) and every other binomial with a top over 12 give garbage. | CODE 18 `DyBinomialInt` `$12015A`, `IntFactorial` | ✔︎ rechecked |
| **`A○B`: the odd functions lose their sign, `asin` is wrong for \|x\| ≥ 0.5, and there are no domain checks.** The functions are built on SANE extended with careful forms (`asin` and `acos` through `AtanX`, the hyperbolics through `Exp1X`/`Ln1X`), but the reconstruction found two errors. For ¯7, ¯5, 5 and 7 the result of `CopySignX` (at A6−$44) is thrown away and the unsigned value (A6−$1C) is stored (`$1D0902`–`$1D0918`; also `$1D0BC0`, `$1D119A`, `$1D1372`), so `5○¯1` gives 1.175 instead of ¯1.175. For `¯1○x` with \|x\| ≥ 0.5 the term under the root comes out as (1−\|x\|)² instead of 1−x², so `¯1○0.5` gives 0.785 (π÷4) instead of 0.524 (`$1D0D6E`–`$1D0E10`). But only an unknown selector gives DOMAIN ERROR: arguments outside a function's domain (`¯1○2`, `¯6○0.5`, `¯7○2`, `0○2`) return NaN, the same pattern as `÷` and `⍟`. A float left argument is converted with `_X2L`, which rounds to nearest without checking that it's an integer, so `1.7○X` computes `2○X` (cosine). | CODE 29 `ScalarKernelCircle` `$1D0000`, `CircleFunctionEval` `$1D0800` | ✔︎ rechecked; sign: asm (reconstruction); asin: reconstruction |
| (Extends the earlier `÷0`/`⍟` row to dyadic `⍟`.) **`A⍟B` never gives DOMAIN ERROR.** `DyLogarithm` computes `ln B ÷ ln A` for every type pair, which is the right formula, but with no checks. A or B ≤ 0 gives NaN or `¯INF` (`¯2⍟8`, `2⍟¯8`, `2⍟0`); a base of 1 divides by `ln 1 = 0`, so `1⍟5` gives INF and `1⍟1` NAN. APL gives DOMAIN ERROR for these. | CODE 18 `DyLogarithm` `$120A2C`, FODIV at `$120F52` | ✔︎ rechecked |
| **Indexing checks the wrong bound, so `V[1+⍴V]` and `M[5;1]` read, and `V[1+⍴V]←X` writes, past the data.** `PrimIndex` and `AssignIndexed` accept an index when `0 ≤ i−⎕IO ≤ ValueCount(A)` and subtract 1 from the bound only when `⎕IO=0`. Two errors result:<br>• the bound is the whole array's element count, not the length of that axis, so any row or column index up to the total passes (for a 2×3 `M`, `M[5;1]` is accepted);<br>• with the default `⎕IO←1` it's also off by one, so `V[4]` on a 3-element `V` is accepted.<br>Reads return the bytes after the data; indexed assignment overwrites them, which corrupts the heap. INDEX ERROR only appears beyond the total count. | CODE 21 `PrimIndex` `$150000`, `AssignIndexed` `$150A56` | ✔︎ rechecked (code); effect inferred |
| `PrimIndex` leaks the integer copy of every index value that isn't already an integer. The copy is locked and used, but at the end only the original handle is unlocked, and the copy is never freed. | CODE 21 `PrimIndex` | ✔︎ rechecked |
| `⍳` and `∊` compare floats exactly (`FOCMP`, no `⎕CT`) while `=` uses `⎕CT`. So `(0.1+0.2)=0.3` is 1 but `0.3⍳0.1+0.2` gives 2 (not found) and `(0.1+0.2)∊0.3` is 0. | CODE 41 `PrimIndexOf` `$290000`, CODE 38 `PrimMembership` `$260000` | ✔︎ rechecked |
| **`⍪` scrambles matrices** (and `s⍪M` with a scalar, which goes through the same row loop). `CatenateAlongAxis` copies, for each of *(product of all non-axis dimensions)* rows, `axisLen × elemSize` bytes of `L` and then of `R`. That's only the right layout for the last axis (`,`). `⍪` (`PrimCatenateFirst`, axis 0) on rank-2+ operands needs whole blocks of `axisLen × (product of later dimensions)` elements, repeated `product of earlier dimensions` times. For two 2×3 matrices the result is 4×3 but holds `a00 a01 b00 b01 a02 a10 …`. | CODE 40 `CatenateAlongAxis` (copy loop), `PrimCatenateFirst` `$280012` | ✔︎ rechecked (code); effect inferred |
| `M⍪V` (matrix with vector) compares the non-axis dimensions index by index (`$2808FC`–`$28091C`), so for axis 0 it reads `V`'s `shape[1]`, which is really `V`'s first data element. The result is LENGTH ERROR or a wrong shape depending on the data. Operand ranks differing by more than one give RANK ERROR (`$280854`); a smaller operand that isn't a vector gives NOT IN THIS VERSION (`$2809B4`/`$280A26`). | CODE 40 `CatenateAlongAxis` | ✔︎ rechecked |
| **Catenating a packed boolean with a non-boolean float can change values.** With packed bits on the left, `CatenateAlongAxis` first tries `ObjToPackedBool` on the other operand and only widens to float when that fails. Because of the loose float test, any float in (0.5, 1+⎕CT) passes as 1 and any in (−0.5, ⎕CT) as 0. So `(1 0=1 1),0.7` gives `1 0 1` instead of `1 0 0.7`. (Ints that aren't 0/1 are rejected correctly and widen.) | CODE 40 `$2802CE`–`$280344` | ✔︎ rechecked |
| **Catenating two packed-bit matrices creates a value of a random type.** `CatenateBitMatrices` sets its result-type variable only when one operand is picture bits (`move.l #$E` at $280CA2). For two plain `tBits` matrices, `NewValue` gets whatever was left in that stack slot ($280D18, $280EBA). That garbage then picks the size from `gElemSize[type]` (out of the 16-entry table for values ≥ 16), and the BitMap layout only applies to the two bit types, so `CopyBits` writes into a block of the wrong size and the result has a wrong type. Boolean results such as comparisons are packed bits, so `(M=1),(M=2)` or `(M=1)⍪(M=2)` on matrices goes through this path. | CODE 40 `CatenateBitMatrices` `$280C9E`–`$280CA2` | ✔︎ rechecked |
| `CatenateBitMatrices` (like `ObjToPackedBool`) calls `OpenPort` on a local `GrafPort` and `ClosePort` without saving or restoring the current port, so `thePort` is left pointing into a dead stack frame. The result's row padding bits (beyond the width, up to the 16-bit row boundary) aren't cleared. | CODE 40 `CatenateBitMatrices` | ✔︎ rechecked |
| **`ObjToFloatInPlace` changes the caller's object.** For an int or byte-boolean value it converts that very handle to `tFloat` (`IntToFloatInPlace`/`ByteBoolToFloatInPlace`). Catenate (`CatenateAlongAxis`) and indexed assignment (the source in `AssignIndexed`) peek their operands and pass them straight in, and names push the variable object itself. So `A,0.5` turns the integer variable `A` into a float variable, and a literal in a function line becomes a float constant for good. Combined with the `ObjToInteger` row: after `A←¯2` and `A,0.5`, `A↑V` gives DOMAIN ERROR. | CODE 16 `ObjToFloatInPlace` `$1006BC`, CODE 40 `CatenateAlongAxis`, CODE 21 `AssignIndexed` | ✔︎ rechecked (code); effect inferred |
| `IntToFloatInPlace` and `ByteBoolToFloatInPlace` compute the new size from `GetHandleSize` plus the growth (`$101934`, `$101844`), not from the size field. Any slack the handle has is kept and then counted in `size`. `AppendData` leaves 16 bytes, and `SetValueCount` doesn't shrink the handle at all for reductions of up to 96 bytes (`$511E2`), so up to about 111 stale bytes, i.e. possibly several extra elements, are counted; later `SetValueCount`/`AppendData` see them and appended data lands after the garbage. They also test `ResErr` instead of `MemErr` (see the allocation row). | CODE 16 `$10191A`, `$10182A` | ✔︎ rechecked (code); effect inferred |
| `NewValue` computes the header as `$10 + (byte)(rank << 2)`, the same 8-bit arithmetic every data access uses, and then zeroes `rank` shape longs. A rank of 64 or more wraps the header size, so the zeroing loop writes past the new block. `PrimReshape` creates its result with `NewValue(type, (byte)ValueCount(shape), 0)` and no limit, so a shape vector of 64+ elements overruns the heap block, and one of 256+ wraps the rank itself. | CODE 5 `NewValue` `$50334`, CODE 42 `PrimReshape` `$2A0000` | ✔︎ rechecked (code); effect inferred |
| `NewValue` takes the width of a bitmap value (`tBits`, `tPictureBits`) from the global `gScalarExtent`, which callers have to set beforehand (AssignName, the conversions, the clipboard code and the operators do; `PrimReshape` doesn't, so it uses a leftover value). A width of 0 divides by zero (`count / width`, even for count 0), and the row count is truncated to 16 bits in the BitMap bounds. | CODE 5 `NewValue` | ✔︎ rechecked |
| `NewValue` leaks on its error paths: when the name handle, a function's locals table or a workspace child can't be allocated, it returns without freeing the block (and what it built so far). It also doesn't clear the data (`NewHandle`, not `NewHandleClear`), so a value is garbage until the caller fills it. | CODE 5 `NewValue` `$506F2` | ✔︎ rechecked |
| More `SetValueCount` details:<br>• the current count is the size field divided by `gElemSize[type]`, which is 0 for `tNone` (and for the unused type 15), so a call on such a value divides by zero (`AppendData` divides the same way);<br>• `count × elemSize` isn't checked for overflow and a negative count is accepted, so a huge count from, say, reshape can wrap to a small or negative size — and with the `ResErr` bug even a failing grow goes unnoticed;<br>• it updates only the size field; callers must set the shape themselves. | CODE 5 `SetValueCount` `$51126`, `gElemSize` A5-$45E | ✔︎ rechecked |
| More `AppendData` details (besides the `ResErr` check above):<br>• only a rank-1 value gets its count updated, and by `length / elemSize` with truncation, so appending a 4-byte handle to a float vector adds 0 elements;<br>• it always `HUnlock`s the target, which would drop a caller's own lock (Mac handle locks aren't counted). No current caller holds one, and every caller that passes a pointer into a handle (`*h`) locks that handle first. | CODE 5 `AppendData` `$5121C` | ✔︎ rechecked |
| `CloseEditWindow` commits into the exec stack of `gCurTask`, not of the window's `ownerTask`. `CloseFrontWindow` sets `gCurTask` from the refCon for workspace windows but not for edit windows (kinds $84/$85), so `gCurTask` is whichever task the scheduler ran last. With two workspaces open, closing an editor either fails with NOT IN THIS VERSION (the window stays open) or, when the other task is also waiting on an editor, writes this window's text into the other workspace's variable, or defines the function there. | CODE 6 `CloseEditWindow` `$6036E`, `CloseFrontWindow` `$60000` | ✔︎ rechecked |
| `CloseEditWindow` defines an edited function with `DefineName(0, fn)`, i.e. through the dynamic scope, while `⎕FX` uses the global table. If the name is a local of a pending or suspended function, the editor replaces that local instead of the global function. It also ignores `DefineName`'s and `PushValue`'s results (both are overwritten by `PokeExec`'s), so after a failed define the window closes, the new function leaks and the edit is lost without a message. | CODE 6 `CloseEditWindow` | ✔︎ rechecked |
| `CmdEditObject` tests `gTasks[gCurTask].editWindowIndex < 0` (one editor per workspace) *before* setting `gCurTask` to the front session window's task. With two workspaces open it tests the wrong one: Edit Object either beeps for a workspace that has no editor, or opens a second editor for one that already has one. The new editor's index overwrites `editWindowIndex`, and the first editor is no longer tracked. | CODE 14 `$E02D8`–`$E02EA` (test), set after `$E02F6` | ✔︎ rechecked |
| More `CmdEditObject` problems:<br>• when a system variable's get hook fails, it returns with the modal dialog still on screen and `gDlgList` not disposed (`$E0872`);<br>• the error code lives in the same slot (A6−$132) as `GetDialogItem`'s item handle and isn't cleared after its alert; the radio toggles jump back below that call (`$E049C`), so each toggle shows the last error again (`$E055C`–`$E05B8`);<br>• for a new name, `NewValue`'s error (`$E07A6`) is overwritten by `DefineName` (`$E07B8`), which then defines whatever `LookupName` left in the slot (NULL, or the valueless shadow object); the empty variable or function (count 0, no locals) is defined before anything is edited;<br>• lookup and define errors go to `ReportAPLError(err, 0, 0)` (`$E07DA`), which unwinds the task's exec and value stacks because of a dialog error. | CODE 14 `CmdEditObject` | ✔︎ rechecked |
| `OpenEditWindow` accepts a character **scalar** (rank < 2), which `⎕EDIT` (`SysEDIT`) can pass, but `CloseEditWindow` commits every variable as a vector. It copies the text to `+$10`, which for rank 0 is the data, then stores the length in `+$10` (`shape[0]` for a vector). The first 4 characters are overwritten by the length, and the value stays rank 0 with a longer size. | CODE 14 `OpenEditWindow` `$E0B14` (rank test), CODE 6 `CloseEditWindow` | ✔︎ rechecked |
| `OpenEditWindow` ignores errors while filling the editor: `DisplayValue` captures into the TE text handle via `PtrAndHand`, and a WS FULL partway leaves the editor with partial text. Committing then replaces the variable or function with the truncated text without a warning. `teLength` is set from the handle size as a 16-bit value, so text over 32767 bytes gives TextEdit a wrong (possibly negative) length. `PushValue`/`PopValue`/`PushExec` results are ignored too, as are `GetNewWindow`/`NewControl` NULLs. | CODE 14 `OpenEditWindow` | ✔︎ rechecked (code); effect inferred |
| `OpenEditWindow` copies the object's name into the window title with its length sign-extended (`(short)(char)len`), so a name of 128 bytes or more gives `BlockMove` a negative count. | CODE 14 `OpenEditWindow` | ✔︎ rechecked |
| `⎕EDIT` (`title ⎕EDIT text`) pops both arguments with `PopAndDispose` right after `OpenEditWindow`, but the editor keeps the text's handle. A computed (temporary) text, e.g. `'T' ⎕EDIT 3↑'abcd'`, is freed at once, and closing the editor writes into the freed block. A literal text is a constant of the tokenized line, so editing it changes the literal inside the line or function from then on. | CODE 22 `SysEDIT` `$160E66` | ✔︎ rechecked (code); effect inferred |
| **A named left argument of `⎕EDIT` makes `LookupName` read past the end of a block.** NewWorkspace makes the `⎕EDIT` object a count-0 function (`$14` bytes, no locals table, `$2B12A4`–`$2B12B0`) and then sets `vfHasChildren` (`$2B12D2`) and the left-argument bit (`$2B12F0`). Lines run right to left, so the `ecCallPending` item for `⎕EDIT` is on the exec stack while its left argument is evaluated. `LookupName` treats it as a scope and takes the 4 bytes at `+$14` (`$51B66`), past the block, as a symbol-table handle for `SymTabSearch`. `⎕NC` (`$2B0D3A`) and `⎕DEF` (`$2B14BA`) get the same flag but have no left argument; `⎕VR` doesn't get it. | CODE 43 `NewWorkspace`, CODE 5 `LookupName` `$51B56` | ✔︎ rechecked (code); effect inferred |
| More `⎕EDIT` details: the title argument's type isn't checked (its data bytes are used as text) and its length is taken mod 256; the object is declared with a result (`vfFnResult`) but nothing is pushed; the two `PopAndDispose` results are ignored. | CODE 22 `SysEDIT` | ✔︎ rechecked |
| **`⎕DEF` runs `⎕VR`.** NewWorkspace creates `⎕DEF` with `sysId = sidVR` and the same flags as `⎕VR` (plus `vfHasChildren`); the block looks copied from `⎕VR`. There is no `sidDEF`, so `⎕DEF X` returns the visual representation instead of defining anything. | CODE 43 `NewWorkspace` (⎕DEF block) | ✔︎ rechecked |
| *Latent:* **File > New with all 4 workspaces open** would return `errTooManyWorkspaces` with `gCurTask` left at 4 (`$2B000C`), and `DoMenuCommand` doesn't check the result: it calls `ShowWindow(gTasks[gCurTask].window)` at once (`$4014E`–`$40160`). `gTasks[4].window` is A5−$864, i.e. `gCurEdit` and the first word of `gEdits[0]`. But it can't be reached from the menu: `AdjustMenus`, which runs before every `MenuSelect`/`MenuKey`, disables File items 1 and 2 when `gOpenWSCount ≥ 4` (`$2017C`–`$2019A`). | CODE 43 `NewWorkspace`, CODE 4 `DoMenuCommand`, CODE 2 `AdjustMenus` | ✔︎ rechecked; unreachable |
| `NewWorkspace` returns at the first error while defining its 48 system names (`jmp $2B18E6`, no cleanup). The slot keeps its `wsRoot` and window with only part of the system names. (The STR 331 resource is unlocked and released right after `NewWorkspaceTask` succeeds, `$2B0098`/`$2B00A2`; it stays locked only when `NewWorkspaceTask` itself fails, `$2B008E`.) | CODE 43 `NewWorkspace` | ✔︎ rechecked |
| Odd defaults in `NewWorkspace`: `⎕CT` starts at ≈ 1.42×10⁻¹⁴ (SANE extended `3FD0 FFC00000C99D6631`, neither 1E¯13 nor 1E¯14). `⎕TT` (60), `⎕AV` and `⎕NLT` are plain locked variables without a `sysId`, so assigning them is silently ignored and `⎕TT` never reflects `gTasks.quadTT`. `⎕NC`, `⎕EDIT` and `⎕DEF` get `vfHasChildren` without having a locals table (see the `⎕EDIT` row). | CODE 43 `NewWorkspace`, `$2B19EE` | ✔︎ rechecked |
| `NewWorkspaceTask` passes the window title, a Pascal string from STR 331, to `NewValue` as the value's (C-string) name. `NewValue` measures it with `CStrLen`, so the workspace value's name gets the length byte plus the text plus whatever follows the 1+len-byte resource up to the next zero byte. It also copies a fixed 64 bytes from the title into `wsName`, reading past a short STR resource. | CODE 5 `NewWorkspaceTask` `$50700` | ✔︎ rechecked |
| `NewWorkspaceTask` doesn't check `NewHandle($A6)` (input queue) or `NewHandle($110)` (output buffer) and clears bytes 4–$F of each through the result. A failed allocation zeroes low-memory 4–$F, which holds 68000 exception vectors. `GetNewWindow`, `TENew` and `NewControl` aren't checked either, and when the input line (`$Wst`) can't be created it returns with `wsRoot` and the window already set (see the NewWorkspace half-built row). | CODE 5 `NewWorkspaceTask` | ✔︎ rechecked |
| `ObjCopyIntoVar(src, 0)`, used for a function's result at return, doesn't check `NewHandle` for NULL. It also takes the new copy's `sysId` and its `vfLocked`/`vfHidden` bits from the uninitialized new block (they're saved as 'dst' bits and restored after the copy). The result temporary can therefore carry a random system-name id or lock bit. | CODE 16 `$1001A2`–`$1001F8` | ✔︎ rechecked |
| `ObjCopyIntoVar` keeps the target's name, `sysId` and arg/result/temporary/hidden/locked bits, but takes `vfSystem` and all of `flags2` from the source. So `A←⎕IO` gives `A` the system flag, and binding an argument clears the `vfSystem` that `CompileFunctionText` set on the header name. | CODE 16 `ObjCopyIntoVar` | ✔︎ rechecked |
| At function entry the popped arguments are copied into the header variables, but the popped values are never disposed. Every call with a computed argument leaks that temporary's block, and its children are now shared with the local. | CODE 1 `$11530`–`$11604` | ✔︎ rechecked |
| `DisposeValue` on a tokenized line treats every `%` byte as a constant marker and disposes the 4 bytes after it as a handle. A `%` inside a comment (`⍝ 50% done`) therefore frees a garbage handle; at an odd position the 68000 would even take an address error on the long read. It also counts a constant as 5 bytes but advances 6 (`$50C1E`–`$50C34`), so for each constant the scan reads one byte past the end of the line. | CODE 5 `DisposeValue` `$50C0E` | ✔︎ rechecked |
| `DisposeValue` frees a function's locals table with a plain `DisposeHandle` instead of `DisposeValue`. The variable objects in it (header names, locals, labels, with their names and any values) are never freed. Every erase or redefinition of a function (`⎕FX`, the editor, `DefineName`) leaks them. | CODE 5 `$50D30` | ✔︎ rechecked |
| `DisposeValue` has no case for the exec stack (`tExecStack`), so disposing a workspace frees the stack block but not the tokenized immediate lines its items own. | CODE 5 `DisposeValue` | ✔︎ rechecked |
| More `AssignName` details:<br>• for a system variable it runs the get handler before the set handler (harmless: get handlers refresh the value in place and push nothing);<br>• assigning to the picture variable calls `SetPort(picture window)` and never restores the port. | CODE 21 `AssignName` | ✔︎ rechecked |
| `PutChars` ignores the errors `PutChar` returns and always reports `errNone`; a negative `len` (e.g. a sign-extended Pascal length ≥ 128) makes it loop about 2³² times. All current callers pass lengths below 128, except the indent case above. | CODE 5 `$50300` | ✔︎ rechecked |
| `ReadLineChar` tests for CR a second time after the CR case has already been handled (dead code), and appends a character after an unchecked `SetValueCount`; if growing the line fails, it writes past the end of the handle. | CODE 15 `$F0018` | ✔︎ rechecked |
| Dyadic deal `A?B` is fully written (`$110000`) but nothing calls it: no references to it, and no jump-table entry (`jmp $110000`) in the A5 world | CODE 17 `PrimDyadicDeal_Dead` | ✔︎ rechecked |
| **`X=Y` is always 0 (and `X≠Y` always 1) when X is a float and Y an integer.** `DyEqual`'s float-left/int-right case tests `x+⎕CT < y` (`scs` at `$2103D4`) and then requires `x−⎕CT > y` (`ble` at `$210422`); both can't hold. The int-left/float-right case does it the right way round (`sgt` `$2101FE`, `bcc` `$21024C`). `DyNotEqual` has the same reversed pair (`$210CFE`/`$210D4C`) and then inverts. So `(6÷2)=3` and `1.0=1` give 0, while `3=6÷2` gives 1. | CODE 33 `DyEqual` `$2103AE`–`$210422`, `DyNotEqual` `$210CD8`–`$210D4C` | ✔︎ rechecked (code); not run |
| `=` and `≠` between a float and a boolean bitmap compare exactly (FOCMP + `seq`), ignoring `⎕CT`, unlike float/int and float/float. | CODE 33 `$210592`, `$2106F4` | ✔︎ rechecked |
| **`⌈` is one too high for negative whole-number floats.** For x < 0, `MonCeiling` computes `TruncX(x + ⎕CT)` (FOTTI truncates toward zero), so `⌈¯2.0` gives ¯1 and `⌈¯1.0` gives 0; any float within ⎕CT of a negative integer is affected. Positive x use `TruncX(x + 1 − ⎕CT)`, which is right, and `MonFloor` is right on both sides. | CODE 19 `MonCeiling` `$1303AA`–`$1303FE` | ✔︎ rechecked (code); not run |
| **`?B` frees its argument while it is still on the value stack.** `MonRoll` sets `work ← value`, then `ObjToInteger(&work)` and `ObjDeepCopy(&work)`, which leaves temporaries uncopied. On a negative element it calls `DisposeValue(work)` (`$131A60`), while `work` is still locked and, for a temporary argument such as `?¯1+0`, still the handle on the value stack, which is later disposed again. On success it ends with `PopValue(&value)` + `PushValue(work)` (`$131AD0`), so when `ObjToInteger` made a copy, the original temporary is never freed. | CODE 19 `MonRoll` `$13198C` | ✔︎ rechecked (code) |
| `A!B`'s integer test has no tolerance: the tolerance is `_X2L(⎕CT)` (`$12005C`), which rounds to 0, then is added to and subtracted from the rounded value (`$1201A6`, `$1201C8`, `$12039C`). Only exact integers pass. | CODE 18 `DyBinomialInt` | ✔︎ rechecked |
| **`~` on packed booleans complements too little.** `PrimMonadicNot` NOTs `rowBytes × rows ÷ 4` longs (`asr.l #2` at `$143A9A`/`$143B00`), but `rowBytes` is 2 × ⌈width ÷ 16⌉, and NewValue doesn't clear the block. A one-row bitmap up to 16 wide (rowBytes 2) gets no long complemented at all, so `~(1 2 3=1 5 3)` returns uncleared memory. When rowBytes × rows is 2 mod 4, the last word is left uncomplemented. When `ObjToPackedBool` fails on a picture, the exit at `$143A50` → `$143B4A` skips `DisposeValue(result)` (leak) and returns DOMAIN ERROR instead of the real error. On byte booleans, any non-zero byte gives 0 with no domain check. | CODE 20 `PrimMonadicNot` `$1436F2` | ✔︎ rechecked (code); not run |
| **`×`'s bit fast path depends on an uninitialized variable.** Its entry test checks that the left index, the right index and A6−$24 are all 0, but A6−$24 is read only there (`$1F0764`) and never written, so whether the (already wrong, see above) fast path runs depends on stack garbage. The fast paths of `×` and `=` check only the left bitmap's size (`$1F0740`, `$210754`). | CODE 31 `ScalarKernelMultiply`; CODE 33 | ✔︎ rechecked |
| **`f.g` accumulates left to right.** `OpInnerProduct` keeps the result element as `f`'s left argument (`fArgs.dst = fArgs.leftData`) and passes each new `g` product as its right argument (`$1A0522`), so it computes `((p₀ f p₁) f p₂)…` instead of APL's `p₀ f (p₁ f (p₂…))`. `1 2 3-.×1 1 1` gives ¯4 (APL: 2); `÷.×` is also wrong. With an inner length of 0 the result elements are never written (`$1A04E8`). Reduction `/` folds right to left correctly. | CODE 26 `OpInnerProduct` | ✔︎ rechecked (code); not run |
| **Reduction of an empty array gives the wrong shape.** With a count of 0, `OpReduce` forces rank 1 and 0 rows, but copies shape[0] from the argument (`$1903C2`). `+/⍳0` gives an empty vector instead of 0, and `+/3 0⍴0` gives a vector whose header says 3 elements with no data behind it. | CODE 25 `OpReduce` | ✔︎ rechecked |
| **`A↓B` drops from the wrong end.** The start offset adds `count × stride` only for counts ≤ 0 (`ble` at `$1C0A16`; the counts aren't negated earlier). So `2↓1 2 3 4 5` gives `1 2 3` (APL: `3 4 5`), and `¯2↓1 2 3 4 5` starts copying two elements *before* the data, so its first elements are header bytes. The between-rows skip (`$1C0AB0`) uses the result's shape[rank−2] instead of the difference of the last-axis lengths, so matrices are scrambled too. Only `0↓` is right. | CODE 28 `PrimDyadicDrop` `$1C0A08`–`$1C0A34` | ✔︎ rechecked (code); not run |
| **Correction: `A↑B`'s GrafPort is inside its frame.** An earlier row said the port at A6−$100…−$95 lay below SP. The over-take block first does `adda.w #-$6C,SP` (`$1C039E`), which reserves exactly those 108 bytes, and gives them back after `ClosePort` (`$1C03D2`): the port is a block-local variable. What remains is the bug `ObjToPackedBool` and `CatenateBitMatrices` share: the current port is never saved or restored, so `thePort` is left pointing at the closed port in released stack. | CODE 28 `PrimDyadicTake` `$1C039E`–`$1C03D2` | ✔︎ asm (reconstruction) |
| **`⌽` of a scalar writes past the value.** `PrimReverse` and `PrimReverseFirst` have no rank-0 case: the "last axis length" comes from shape slot 0 (`$110DFC`), which for a scalar is the data. So `⌽5` reverses 5 elements in a 1-element block, corrupting the heap. When `ObjToPackedBool`/`ObjToPictureBitmap` fails they branch to `PrimDyadicRotate`'s exit (`$11081E`), which returns the original type number (4/12/13/14) as the error and leaks the copy. | CODE 17 `PrimReverse` `$110CB8`, `PrimReverseFirst` `$110F80` | ✔︎ rechecked (code); not run |
| **`A\B` with a float `B` fills with garbage.** The fill element is copied from A6−$58 (`$270832`), 10 bytes for floats, but the zero extended was stored at A6−$54 (`$2707A6`), so each fill is 4 uninitialized bytes followed by 6 zero bytes. `1 0 1\1.5 2.5` has a garbage middle element. | CODE 39 `PrimExpand` | ✔︎ rechecked |
| More from the locals pass (asm; each rechecked):<br>• `PrimCompress` applies `DisposeIfTemp` to the new packed/picture result instead of the old value (`$27043C`/`$270460`) and then pushes it, so the result is freed while still in use, or the old value leaks. A bits right argument's byte-boolean copy is never freed (`$2700B0`).<br>• `PrimDyadicRotate` with a bits/pict right argument re-pops the original left argument over its integer copy (`$1103E4`/`$110420`): float rotation counts are read as integers, and the copy leaks. Its `ObjDeepCopy` error is never checked (`$110492`), and the LENGTH ERROR exits leak the copy.<br>• `PrimDyadicTake` reads the right argument's shape[j] without a rank-0 guard (`$1C0470`).<br>• `ParseNumericLiteral` copies a numeric token into a 30-byte buffer with no length check (`$10148E`), and dereferences the NewValue result without checking its error (`$101386`).<br>• Leaks on error paths: `PrimIndexOf` (`$290818`), `PrimIndex` (`$150540`→`$150700`; a NewValue failure at `$150430` also leaves everything locked), `AssignIndexed` (`$15187A`; elements written before a bad index stay changed), `PrimGradeUp`/`PrimGradeDown` leave the argument locked (`$250250`), `SysNL` (`$16237A`, `$1623C2`, `$162408`), `QuadPORTS_Get` (a 1 KB `NewPtr`, never checked, at `$2E0410`), `SysSTOP`/`SysTRACE` (the integer copy, `$1614C8`).<br>(asm recheck: every bullet confirmed; also `SysSTOP`'s `$1614E8` and `SysTRACE`'s `$1617F4`/`$161814` leak the integer copy, `PrimDyadicRotate` overwrites its error with DisposeValue's D0 at `$110832`, and `PrimMonadicTranspose`'s conversion failure at `$1117D4` also exits through `PrimDyadicRotate`'s epilogue.) | CODE 17, 21, 25, 28, 37, 39, 41, 16, 22, 46 | ✔︎ rechecked |
| **`⎕STOP`/`⎕TRACE` unlock the wrong handle.** They lock the name at A6−$14 (`$16145C`) but unlock A6−$10 (`$1614A2`), so the name stays locked. A VALUE ERROR from `LookupName` takes the normal exit (`$1614A8`), which pops both arguments, pushes the result and still returns the error. **They also write their result through the handle itself:** the data pointer is computed from the handle without dereferencing it (`$161404`, `$1614F4`; `SysTRACE` `$161730`, `$161820`), so the result's own data is never set and the matched-line flags overwrite neighbouring master pointers. With an empty left argument the exit compares with an uninitialized slot and normally disposes A while it is still on the stack (`$1615E0`, `$16190C`). The name isn't checked to be a function. | CODE 22 `SysSTOP` `$1612EC`, `SysTRACE` `$161618` | ✔︎ rechecked (lock); exit: agent pass; handle: asm (reconstruction) |
| **`→N` checks the ⎕STOP bit of line N−1, and reads past the function for large N.** A function's elements are [0] local table, [1] header, [k+1] line k. `SysSTOP` sets the bit on element k+1 (`(k+2)×4+$10`, `$16156E`), and the normal line advance in `InterpStep` tests element `code+1` (`$12214`–`$1225A`), but `PrimBranch` tests element N (`(N+1)×4+$10`, `$151BAA`–`$151BC0`). So after `→N` a stop set on line N is missed (that line runs), and a stop on line N−1 stops before line N. The advance test runs only when the line wasn't entered by a branch (`gCurItem.a ≠ 1`, `$121B2`), so nothing else catches it. N isn't range-checked first: `→0` reads the local table's flags (harmless), but any N above the line count + 1, such as the common exit `→100`, or a negative N, takes a long from beyond the element array, dereferences it as a handle and tests a bit there. An odd garbage pointer gives an address error (system bomb); otherwise the branch randomly raises STOP POINT (error 32) instead of leaving the function. | CODE 21 `PrimBranch` `$151A24`; CODE 1 `InterpStep` | ✔︎ asm; effect inferred |
| `⎕SI` uses an uninitialized line number and position for a call item that has no line item before it (`$1703F8`), and overwrites every `AppendData` error but the last unchecked. | CODE 23 `QuadSI_Get` | ✔︎ rechecked |
| **Edit > Copy Objects… copies nothing.** `CmdCopyObjects` asks for a workspace file, but fills the list from the *current* workspace's symbol table. So "skip existing names" hides every entry, because each one is found by `LookupName`. It draws STR 340 "(empty list)" over the list every time. On OK it reads the selection with a data length of 0, reads the checkbox, and returns without copying anything. | CODE 14 `CmdCopyObjects` `$E0FBA` | ✔︎ rechecked |
| `QuadQuad_Set` (`⎕←X`): Ghidra's default structuring failed on it ("Could not finish collapsing block structure"); a RETURN flow override on the `bra` to the shared epilogue at `$1705A4` (`MacAPLOpenQuestions`) fixes that, and the C matches the asm: it pushes X, calls `DisplayValueLine`, pops X back and returns the display error. No bug. | CODE 23 `$17055A` | ✔︎ rechecked |
| **Assigning a number into a packed-boolean variable reads its bits from the stack.** `PackedBoolToIntInPlace` and `PackedBoolToFloatInPlace` (called only by `AssignIndexed`) copy the value's 16-byte BitMap header to a stack local (`$1020CA`) and pass that copy to `GetBit`. `GetBit` ignores `baseAddr` and reads at `bitmap + 14 + row × rowBytes` (`$51054`–`$51058`). So bits 0–15 come from the copied first data word, but every later bit comes from the converter's own locals and saved registers. `B←V=V` then `B[20]←5` turns `B`'s other elements into garbage. | CODE 16 `$102088`, `$1021B6`; CODE 5 `GetBit` | ✔︎ rechecked (code); not run |
| **The ⎕EDIT name dialog has a 54-byte text buffer.** `EditObjectDlgFilter` reads the name item with `GetDialogItemText` into A6−$5C (`$0E0910`, `$0E0AB0`), the lowest 54 bytes of its frame. `GetDialogItemText` writes a whole Str255, so a typed name over 53 characters overwrites the other locals and the saved argument registers, and one of about 90 reaches the saved A6 and the return address. | CODE 14 `EditObjectDlgFilter` `$E08C2` | ✔︎ rechecked |
| **`⍉` of a vector returns an n×1 matrix.** `PrimMonadicTranspose` always makes a rank-2 result; for rank 1 it sets the shape to (n, 1) and copies the data. APL's `⍉V` is `V`. | CODE 17 `PrimMonadicTranspose` `$1114F8` | ✔︎ rechecked |
| **`⍕` leaves output redirected into a freed handle when display fails.** `PrimMonadicFormat` sets `outputMode` 6 and `captureHandle` to its text value and calls `DisplayValue`. On an error (an interrupt, for example) it disposes the text but doesn't restore either field (`$110910`→`$110914`), so later output is appended to the freed handle. | CODE 17 `PrimMonadicFormat` `$110880` | ✔︎ rechecked (code); effect inferred |
| `,` of a picture builds a `tPict` result that holds bitmap data. `PrimRavel` reads the type (`$110B1C`) before converting the picture with `ObjToPictureBitmap`, so `NewValue` gets the old type and the bitmap header fix-up is skipped. Raveling a bit matrix copies its rows with their rowBytes padding and then treats the data as one row, which is wrong unless the column count is a multiple of 16 (decompiled code). | CODE 17 `PrimRavel` `$110AE4` | ✔︎ rechecked |
| More from the second locals pass (each rechecked in the asm):<br>• `CmdPrintObjects`: when PrintBegin fails, `jmp $70C8E` skips saving `outputMode`/`captureHandle`, and the exit then restores them from uninitialized slots (A6−$166, A6−$1A).<br>• `UpdateSIWindow` doesn't test NewValue's result and writes through the handle (`$E00D0`).<br>• `FillObjectList`: a filter kind above 5 returns with the symbol table locked (`bhi $E18B2`).<br>• `NewWindowTE` (unreferenced) discards TENew's result.<br>• `ObjectListCommand` ignores `LookupName`'s error, so expunge/lock/hide act on a stale handle. Its dialog loop treats any item but 0 and 2 as OK.<br>• `ActivateWindow` activates `gEdits[gCurEdit]` for any editor window without setting `gCurEdit` from the window.<br>• `OpenReferenceWindow` leaks its text handle when the open fails, and leaves an empty reference window when the read fails.<br>• `TextToCharMatrix` shrinks the handle before it has read the end of its source.<br>• `PrimBranch` (`→`) takes B with PopValue and never frees it or its integer copy, and doesn't range-check the line number before reading that line's stop bit.<br>• `NetOpen` probably builds the NBP entity name one byte late (A5−$F3E = entry + 10; Inside Macintosh puts the tuple at + 9).<br>• Consulair library: the float→integer clamp signals "invalid" through SANE SetEnvironment (`Pack4` opword 1, `$10332`) instead of SetException, resetting rounding and halts; harmless with SANE's default environment.<br>• (asm recheck) `ObjectListCommand`'s "lock" case (`$E1CB2`) falls through into "hide" (`$E1CBE`), so locking an object also hides it. | CODE 7, 14, 4, 24, 16, 21, 46, 1 | ✔︎ rechecked |
| **Converting floats to packed bits corrupts low memory.** In `ObjToPackedBool`'s float case, `SetBit(bitmap, i, r)` passes `r` as an `extended`. Without prototypes, Consulair then pushes all three arguments on the stack, but `SetBit` takes them in D0–D2 (`$5109A`). It uses the bit index left in D0 as the BitMap pointer and stale D1/D2 for the rest. So each float converted to bits sets or clears a bit near address 0, and the result's bits are never set. The other `SetBit` calls pass their arguments in registers; `CopyScalarConvert` (next row) has a different fault, a missing argument. Floats reach it whenever a float array is used where bits are needed. | CODE 16 `ObjToPackedBool` `$101FBC`–`$101FE2` | ✔︎ asm (reconstruction); effect inferred |
| `CopyScalarConvert`'s float-to-bits case calls `SetBit(dst, x > ⎕CT)` without the bit index, so the 0/1 value is passed as the index and D2's stale contents as the value (`$190C04`–`$190C14`). It also steps the source by `rightStep` instead of `leftStep` (`$190CB6`), which is harmless because every caller passes a count of 1. `OpScan` doesn't check the copy of each row's first element: a DOMAIN ERROR is overwritten, or in the last row the result leaks (`$190318`). | CODE 25 | reconstruction |
| **Print Text stops at the first line wider than the page.** On a column overflow `PrintChar` does `return PrintNewLine;` (no parentheses: `pea PrintNewLine; move.l (sp)+,d0`) instead of calling it. The line isn't wrapped, and the non-zero result stops `PrintBuffer`. | CODE 7 `PrintChar` `$70488` | ✔︎ asm (reconstruction) |
| **Typing in an edit window can report an error.** `DoKeyDown`'s editor paths end with a bare `return`, so D0 still holds the window's edit index (the 32-bit multiply leaves D0 alone), and `DoOneEvent` hands it on as an error code. Typing in edit window 1, 2 or 3 reports error 1, 2 or 3. The session-window beep path similarly returns 1 unless `SysBeep` changes D0. | CODE 1 `DoKeyDown` `$134C2`, `$13504`, `$13422` | ✔︎ asm (reconstruction); effect inferred |
| **Pasting more than the type-ahead queue holds writes past it.** `CharQueueAppend` tests for a full queue and compacts it using the read and write positions the wrong way round, so a queue that fills before it has been read to the end is neither grown nor compacted, and the byte is written past the end of the handle (`$13570`). It also unlocks `*h` instead of `h`, so the following `SetHandleSize(h, size + 100)` runs on a locked handle, unchecked (`$1361C`). | CODE 1 `CharQueueAppend` | reconstruction |
| **`2.0!5.0` gives 7.** In `DyBinomialInt`'s float–float case the binomial is stored and then overwritten with A+B rounded (`$120592`). | CODE 18 `DyBinomialInt` | reconstruction |
| **`(,1)/V` copies all of V into an empty result.** `PrimCompress` reads the mask's first byte at +$10, which is the data only for a scalar; for a one-element vector it is the length's high byte (0). The result is allocated empty, but the copy loop still copies every element of B past its end (`$270118`). | CODE 39 `PrimCompress` | reconstruction |
| **The workspace loader can't restore three kinds of objects, and restores three ⎕ values wrong or not at all.**<br>• **Header-only functions:** `WS_ReadValueTree` reads a function's header only when it has at least one line (`$2C02A6`). A function defined with only its header line, by the editor or by ⎕FX, comes back with the saving session's header handle. The display uses that handle, and `DisposeValue` frees it.<br>• **The empty function from Edit Object:** the dialog defines a new function with count 0 before anything is edited (CODE 14). Its block ends at +$14, but for any user function the loader reads the locals into +$14 (`$2C025E`), past the block. `ElementPtr` then fails, the loader doesn't test the error, and it reads the header record into the value's size field.<br>• **A `%` in a comment:** `TokenizeLine` copies comments as they are. The loader's token scan takes every `%` for a constant marker (`$2C03D2`), reads a value there, and writes its handle into the comment, or past the end of the line.<br>• **⎕ values:** after a load, ⎕PW, ⎕RL, ⎕IO, ⎕CT, ⎕PP and ⎕PICT are copied into the task record from their variables, but the session runs on the task record. ⎕RL's variable is updated only when ⎕RL is read, not when `?` advances the seed (`$2C0814`). ⎕PICT is read raw (`$2C09A0`), although `QuadPICT_Set` converts a copy. ⎕TT isn't restored at all.<br>The replacement CODE 47 refuses the first and third, leaves the second out, and writes the ⎕ variables from the task record. | CODE 44 `$2C0158`, `$2C0484`; CODE 14, 16 | asm; run on an emulated 68000 |
| **Every workspace load leaks a workspace.** `LoadWorkspaceFile` replaces the workspace value that `NewWorkspaceTask` just made in `wsRoot` without freeing it (`$2C0658`). When a name is given, `QuadLoadCommon` leaves `reply.version` uninitialized, and its low byte goes to the File Manager as `ioVersNum` (`$2C0DC0`). | CODE 44 | reconstruction |
| `⎕RL←,5` sets the seed to 1: `QuadRL_Set` reads the long at +$10, which is the element only for a scalar; for a one-element vector it is shape[0] (`$170A14`). | CODE 23 `QuadRL_Set` | reconstruction |
| In a float matrix display the high minus is printed before the column padding, so `¯` stands at the column's left edge, apart from its digits (`$2D0BD8`–`$2D0C2C`). Vectors are unaffected. | CODE 45 `DisplayValue` | reconstruction |
| `A⍉B` pops and disposes A before reading its elements, so a temporary integer A is read after it is freed (`$1118FE`). | CODE 17 `PrimDyadicTranspose` | reconstruction |
| More from the reconstruction (each found in the asm):<br>• **Values:** `NewValue` leaves a bitmap's rowBytes as stale stack data when count is 0 (`$506A8`). `ElementPtr` sums the header in 8 bits as `(byte)(4·rank + $10)`, so it wraps at rank 60, earlier than the data accessors (`$50FD6`). `ObjDeepCopy` returns an uninitialized error for an empty nested value (`$100122`). `ByteBoolToIntInPlace` also sizes from `GetHandleSize` (`$101764`). `AssignIndexed`'s `gScalarExtent > $7FFFFFFF` test is signed and never true, so `N[I;J]` on bitmaps makes a result of width −1 (`$151262`).<br>• **Scalar functions:** `ScalarDyadic` checks only the left operand's type, so a nested, function or workspace right operand reaches the kernel (`$8070E`). `ScalarKernelMultiply`'s integer-result case adds bits instead of multiplying (`$1F01C6`; unreachable). `MonMagnitude` leaves B locked when `NewValue` fails (`$1300A6`, `$130136`). `PrimMonadicNot` locks a picture argument and never unlocks it (`$14371E`).<br>• **Structural:** `PrimMonadicTranspose` leaks a picture's packed copy (`$111542`), returns a bit vector as a byte-boolean matrix (`$111704`), and on failure disposes B while it is still on the stack (`$1117D4`). `BitmapFlipVertical` leaks its copy when `NewPtr` fails (`$111334`). `NewWorkspace` clears `⎕PORTS`' shape[0] twice and never sets shape[1] (`$2B0A84`; latent).<br>• **System functions:** the `PeekValue` error isn't checked in `SysNC`, `SysLOCK`, `SysHIDE` and `SysEX` (`$160D44`, `$16195A`, `$161A78`, `$161B96`), nor `NewValue`'s for a local name in `CompileFunctionText` (`$160318`). `NLCollectFromSymtab` drops `AppendData` errors (`$162638`). `⎕DL` leaves a non-numeric argument locked (`$161242`).<br>• **User interface:** `DoMouseDown` sends a click in an editor's text to `gEdits[gCurEdit]` without setting `gCurEdit` from the window (`$12DBC`). `ExportScrap` locks `gPrivScrap` for good (`$20068`). `TEShowCaret` keeps a TERec pointer across `TEScroll` (CODE 3). `DrawFnLineNumbers` reads the byte before an empty text (`$40E04`). `PrintPicture` is also called for `tPict` values, overwrites their PicHandle and reads past the value (`$70582`). `CmdPrintObjects` passes a master pointer to `TETextBox` as the length (`$70986`). `CmdPageFormat` sign-extends the header length, so a header of 127 characters or more isn't stored (`$B0432`). `EditUndo` uses `gCurTask`'s exec stack instead of the window owner's (`$D0038`). `EditObjectDlgFilter` starts `LGetSelect` at a stale cell (`$E0A24`). `OpenEditWindow` pushes the editor-wait item with `pos` uninitialized (`$E0F84`). `OpenReferenceWindow` leaves STR 338 locked on cancel (`$180116`) and leaks its text handle when Open, SetFPos or Read fails (`$1801FC`, `$180228`, `$18032C`).<br>• **Start-up:** for each document opened from the Finder, `InitApplication` passes D1, never loaded, as `LoadWorkspaceFile`'s run-`⎕LX` flag (`$A02A4`). It is never 0 there, so `⎕LX` always runs. The `SFReply` it builds sets only `vRefNum` and `fName`.<br>• **More structural and scalar:** `A↓B` on packed bits doesn't skip between rows at all (CODE 28). `ScalarDyadic` converts a `tPict` operand with `ObjToPackedBool`, like a byte boolean (`$808D2`, `$8090E`; perhaps intended).<br>• **Dead code:** `BuildIndexList_Dead` keeps pointers into the list across `ObjDeepCopy` allocations (`$151980`, `$1519DA`). | CODE 1–5, 7, 8, 10, 11, 13, 14, 16–22, 24, 25, 28, 31, 43 | reconstruction |
| **PACK 0, the List Manager MacAPL carries for the 64K ROM (Apple's code, not Leptonic's), has its own bugs** (found while reconstructing it as [`PACK0_listmgr.c`](../../Reconstructed/src/PACK0_listmgr.c)):<br>• `LLastClick` ends with a plain `rts`, which skips the exit stub at `$2C` that puts the package's saved handle state back, so PACK 0 stays locked after every call (`$EE`).<br>• `LClick` reads past the end of `cellArray` for a click below or right of the last cell (`$360`). A plain click on one cell of a multiple selection keeps the others selected (`$43A`; perhaps intended). The range selection passes D1, not the loop's row, to `LSetSelect`, which is only right if the ROM's `PtInRect` leaves the point's v coordinate there (`$5A0`).<br>• `LNew` doubles with `lsl.w`, so a list of 32K cells or more gets a wrong size (`$872`). It doesn't check `NewHandleClear` (`$87E`), and when the cells handle can't be made it returns NIL and leaks the record and the scroll bars (`$956`). Resizing the record uses word arithmetic and doesn't check `SetHandleSize` (`$AD4`).<br>• `LRect` with a negative column leaves `right` unset (`$C72`). `LActivate` does nothing at all, not even update `lActive`, while drawing is off (`$16A`). With `lNoNilHilite` an empty cell can't be deselected (`$EFE`).<br>• `LSearch` doesn't check `GetResource('PACK', 6)`, so without the package it reads and later writes address 0 (`$114A`). The `beq` after a `movea.l` that should skip a NIL definition procedure tests stale flags, so the LDEF can stay locked (`$6F6`). Pointers into unlocked control records are used across calls that can move memory (`$1BE`, `$E5E`). | PACK 0 | `LLastClick`: ✔︎ asm (reconstruction); others: reconstruction |

"Report n" means the bug is described with addresses in that report but was
not traced a second time here.
"Agent pass (asm)" means a sub-agent found it in the asm while naming locals,
and it was not traced a second time.
"Reconstruction" means it was found while rebuilding the C source
([`Reconstructed/`](../../Reconstructed/README.md)), from the asm, and was not traced a
second time; "asm (reconstruction)" means it was then rechecked in the asm.

---

## 10. Changes to the Ghidra project during this analysis

- **Calling convention:** a `__consulair` calling convention (arguments in D0–D6, result in D0, only A5/A6/SP preserved) was added as a program spec extension and applied to all 539 compiled routines. The decompiler now shows real parameters.
- **Names:** 323 routines and 68 globals were renamed from the reports' proposals (high and medium confidence only). The source report and confidence are in each function comment. Examples: `InterpStep`, `InitApplication`, `MenuCommand`, `TokenizeLine`, `NewValue`, the `Prim…` kernels.
- **Fake functions removed:** Ghidra's "Shared Return Calls" analyzer had turned 159 branches into shared epilogues and switch tails into fake tail calls. Those overrides were cleared, the 72 fake functions they created were deleted, function bodies were rebuilt, and the analyzer was turned off.
- **Byte `$E9`:** the core-loop report found that the interpreter's `⍳` is byte `$E9`. The font draws the same glyph at both `$5E` and `$E9`, so the document conversion was right; `Converted/tools/aplmap.py` now maps `$E9` too.
- **Task struct:** `TaskRecord` (`$19A` bytes) is applied as `gTasks[4]` at `$7FF130`, and `ExecItem` (12 bytes) is applied to `gCurItem` and the four control-stack routines. The full field list is in `Converted/tools/ghidra/MacAPLTaskStruct.java`. The decompiler shows the fields, e.g. `gTasks[gCurTask].execDepth` and `.quadCT`.
- **Toolbox types:** the classic Toolbox types are in `/MacOS`, checked against m68k gcc. The trap stubs have real Pascal or register prototypes, and the Toolbox globals and low-memory globals are typed. The decompiler now shows calls such as `_FindWindow(gEvent.where, &gEventWindow)` and `switch (gEventWindow->windowKind) { case kMacAPLSession: … }`.
- **Rebuild:** these steps are in `Converted/tools/ghidra_load.py`, together with the scripts in `Converted/tools/ghidra/`. The analysis names are applied separately with `MacAPLNames.java` from `ghidra/analysis_names.json`.

---

## 11. Open questions

- **What the key file contains.** It is probably a resource file with CODE 47 and ALRT 326. A copy of a registered MacAPL would settle this.
- **The byte at `Key1Trans+2`.** `ClearKey1TransFlag` clears it at start-up, on activate and on every event; `SetKey1TransFlag` sets it to $FF on quit. Low-memory `$29E` is `Key1Trans`, the keyboard translator. The write targets whatever translator is installed: ROM (ignored) or the System file's RAM translator, whose code it would patch. Nothing in the release installs a translator (`PACK` 0 is the List Manager, and `Layout` is Apple's Finder layout utility), so the byte is presumably a flag of a separately supplied APL keyboard translator. Settling this needs a System file of the period.
- **Who posts event 9.** Event code 9 is unused by the Event Manager, and `DoOneEvent` turns it into Attention (error 13) (jump table at `$1286C`). Nothing in MacAPL calls `PostEvent`, so it is an interrupt hook for some outside program; the real `networkEvt` (10) is ignored.

Settled:
- Value types 4 and 9–11 are tByteBool, the workspace root, the value stack and the control stack (§4.2; the converters `ObjToWorkspace`, `ObjToValueStack` and `ObjToExecStack` are identity-only and unreferenced).
- Task flags (+$198): `$01` and `$02` are never tested or set anywhere; `$08` is only cleared by `NewWorkspaceTask` (`$50A9E`) and never read. Both are vestigial.
- The ⎕STOP line check (JT224) is off by one; see §9.
- Dyadic `;` (JT225) is unreachable; see §9 (`BuildIndexList_Dead`).
- Low-memory `$282` (`SwitcherGlobals`) is used only by `SetSwitcherBackground` (`$10A26`), which nothing calls.
- `f.g` accumulates left to right, and `↓`'s start offset is wrong; see §9.
