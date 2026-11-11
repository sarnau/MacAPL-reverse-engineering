# Group A_core: CODE 1, 3, 8, 10, 15, 24

Legend: **[V]** = verified (I read the code at the cited address). **[I]** = inferred (likely from evidence, not fully traced).
Addresses: `$1xxxx` = CODE 1 offset xxxx (e.g. `$10AB2`). Listings were read in `disasm/CODE_nnn.s`; "loc_XXXX" are labels in those listings.

---

## 1. Overview

CODE 1 holds the Consulair runtime ($10000–$104A0), the Consulair SANE glue ($10486–$10A02), `main`, and the core of the interpreter.

**The interpreter is a stack machine with explicit, re-entrant state.** It is not a recursive evaluator. `main` ($10A66) calls `FUN_00010ab2` forever, and each call does at most one micro-step:

1. It polls one Mac event (JT1).
2. It picks the next active task, round robin.
3. It peeks the top frame of that task's *control stack* and runs a `switch` on the frame's 16-bit code.

A "task" is an open workspace. Up to 4 can be open, each with its own window and its own stacks, and they really do run interleaved. Tasks never block:

- Keyboard input is read one character per step (CODE 15).
- `⎕DL` is a timer frame that is checked against `Ticks`.
- Editing, `⎕` and `⍞` input are frames that "wait" by returning without popping.

**Lines are executed right to left, directly over the tokenized line text.** The tokenized text is APL-font bytes, plus markers inserted by the tokenizer JT170 (CODE 16):

- `&name&` is a name.
- `%hhhh%` is a 4-byte handle to a constant.

Parentheses, brackets, `;`, pending primitives and operators are pushed as marker frames on the control stack. Values go on a separate *value stack* of handles. A dyadic primitive therefore waits as a frame until its left argument has been evaluated.

**Errors are not handled with CatchSignal.** Every routine returns an error code. The scheduler stores the code in a global, and on the next step calls JT54 (CODE 4), which:

- unwinds the control stack to the nearest function line, marks that line suspended (`pos = -1`), and builds `⎕EN`/`⎕DM`;
- prints `name[line]` plus the line with a caret;
- runs `⎕ALX` (on interrupts) or `⎕ELX` as a new latent-expression frame.

Cmd-. is the Commands menu item "Interrupt Execution". The menu handler returns error 13, so an interrupt is just an error, injected between two micro-steps.

**The other segments:**

| Segment | Role |
|---|---|
| CODE 3 | Window update dispatch, plus caret/scroll maintenance for TextEdit (it also trims the session log). |
| CODE 8 | Primitive dispatch: monadic, dyadic, scalar-dyadic engine, operators, products, and a 70-entry system-function table. |
| CODE 10 | Application initialization (JT130). |
| CODE 15 | Echoing line input, one character per call. |
| CODE 24 | The "APL Reference" window: loads a text file, single-key "find". |

**"MacAPL Key" is a resource file.** JT130 opens it with `OpenResFile` and never closes it. If it is missing, Save and Save As… are disabled and those commands return error 31. With the file present, the commands call JT333/JT334 in the missing CODE 47. The key file almost certainly supplies that CODE 47 through the resource chain [I].

---

## 2. Per segment

### CODE 1

#### `main` ($10A66) [V]
- `ApplLimit($130) -= $3000`, to reserve 12 KB more stack.
- Calls `MoreMasters` about 15 times, using the global at A5-$144 as the counter: 64 to 1000, step 64.
- Calls JT130 and then `UnloadSeg`.
- Clears `gLastError` (A5-$140) and `gCurItem.handle` (A5-$1258).
- Loops forever on `FUN_00010ab2`.

#### `FUN_00010ab2` = `InterpStep` ($10AB2–$12388) [V]

One scheduler step. The current frame is copied into the global `gCurItem` (A5-$1258, 12 bytes). The listings call it `-$1258(a5)`.

**1. Pending error** ($0AC8). If `gLastError` (A5-$140) ≠ 0:
- Scan the control stack from the top (index in A5-$130) for the first frame with code > −10.
- Call `JT54(err, frame.handle, frame.pos)` to report the error and unwind.

**2. Events and task choice** ($0B3E). Clear A5-$1240, then:
- Call `JT1()` (event handler). A non-zero return goes to `gLastError` and the step returns ($0B42).
- Advance `gCurTask` (A5-$ED2) mod 4, at most 5 tries. A slot is active when `task+0 ≠ 0`. With no active task, it goes back to JT1, so an idle program stays in the event loop ($0B5A–$0B90).

**3. Fetch the frame.** `JT66(&gCurItem, 0)` peeks the top of the control stack.

**4. Idle or suspended?** ($0BA8). The task is idle if the stack is empty (JT66 returns 21) or if the top frame is a suspended function line (code > 0 and pos < 0). Then it reads a new immediate line:
- If task flag bit 2 is clear:
  - pop and free every value (loop on JT72);
  - print the 6-space prompt (JT166);
  - set bit 2;
  - reset `task+$B8` to an empty char vector.
- `JT165(task+$B8)` reads one key. If the line is not finished, return.
- Tokenize the line with `JT170`. On error, push the frame with pos = 0 and return. If the returned handle is unchanged, the error is 1.
- Otherwise build a frame `{h=tokenized line, code=-1, pos=len, A=valueDepth}`:
  - `task+$194` = start of the text;
  - `task+$190` = end of the text;
  - push with JT83;
  - clear flag bit 7;
  - save the frame at `task+$182`.

  This code is at $0D20; JT54 has a copy of it.

**5. Dispatch on the frame code** ($1644). The code meanings are in section 3.3.

| Code | Handler | What it does |
|---|---|---|
| 0xFFC4 | $1622 | If `Ticks ≥ pos`, pop. |
| 0xFFCC / FFCD / FFCE | $1322 | Find the enclosing line frame and continue scanning it. |
| 0xFFD7 | $1096 | If value depth < 1: SYNTAX. If ≥ 2: pop and call JT96 (product). Otherwise continue scanning the line. |
| 0xFFD8 | $1360 | Needs depth ≥ 1. Pop, call JT98 (reduce or scan), clear bit 7. |
| 0xFFE1 | $1148 | Pending monadic primitive, or `←`. See below. |
| 0xFFE2 | $0FD6 | Depth ≥ 2: pop and call `JT93(char)`. Depth 1: continue scanning. Depth 0: SYNTAX. |
| 0xFFE9 / FFEA | $0E06 | Pop when byte B ≠ 0 (the edit finished). Otherwise wait. |
| 0xFFEB | $0FB2 | `JT165(h)` reads one key into the `⍞` buffer. Pop when the line is complete. |
| 0xFFFA | $0E24 | `⎕` input. See below. |
| 0 | $13C4 | Function entry. See below. |
| default | $1698 | Line scanner. See below. |

**Pending monadic primitive or assignment (0xFFE1, $1148).** It needs value depth ≥ 1.
- For `←` (char 0xD2):
  - set flag bit 7 (suppress display);
  - look at the char to the left of the arrow;
  - if it is `]`, keep scanning, so that `A[i]←` is handled at `[` (JT221);
  - if it is `&name&`, call `JT222(name, len)` to assign;
  - otherwise SYNTAX.
- For any other char: pop, clear bit 7, call `JT95(char)` (the monadic primitive).

**`⎕` input (0xFFFA, $0E24).**
- The first time, print the `⎕:` prompt held in `task+$16A` (JT80) and set bit 2.
- Then `JT165` gathers the line and `JT170` tokenizes it.
- An empty line clears bit 2 and re-prompts.
- Otherwise the frame code becomes 0xFFFB and the line is set up as at $0D20. If the top value is `⎕` itself (`+$E == 17`), it is popped.

**Function entry (code 0, $13C4).**
- Check the valence against the value depth. Depth 0 with a left argument is SYNTAX ($13EA).
- A system function (`obj+$E ≠ 0`) is called through `JT94(h, 0)` and its frame is popped.
- Otherwise:
  - change the frame into line 1: `code=1`, `h=(*fn)+$1C`, `pos=len`, `A=0`;
  - push it;
  - return error 32 (`⎕STOP`) if the line's stop bit (+5 bit 3) is set;
  - pop the arguments into A5-$120 (`gRightArg`, the first pop = the top of the stack) and A5-$124 (`gLeftArg`) with JT82. The top is the *left* operand, so the two are swapped (see the bug table in ANALYSIS.md);
  - walk the local list `(*fn)+$14`, 8-byte entries. Each entry's symbol has `+4` bit 1 for the right-argument name and bit 0 for the left-argument name. Those get `JT179(value, sym)`.

**Line scanner (default, $1698).** Codes > 0, plus −1, −2, −5 and −7.
- `pos == 0` means the line start was reached ($1FCC).
- `pos < 0` means suspended: return.
- Otherwise `pc = text + pos - 1` (A5-$10C), and the char is in A5-$14A. The step then switches on that char ($1F6E):

| Char | Handler | Action |
|---|---|---|
| `%` 0x25 | $1744 | `pc -= 4`. Read the 4-byte handle and `JT68` (push the constant). `pos -= 6`. |
| `&` 0x26 | $1782 | Scan back to the matching `&` and look up the name (`JT65`). |
| `(` 0x28, 0x83 | $1A00 | Run `CollectIndexList`. The top frame must be FFCE, else SYNTAX. Pop it. Depth must be exactly 1 (0 gives VALUE 10, more than 1 gives SYNTAX 6). Then `depth += marker.B` restores the outer depth. |
| `)` 0x29, 0x84 | $191C | Push FFCE with `B = depth`. Set depth = 0. |
| `:` 0x3A | $16F2 | A label: treat as the start of the line. |
| `;` 0x3B | $198E | Push FFCC with `B = depth`. Set depth = 0. |
| `@` 0x40 | $16F6 | Skip one byte (filler) [I]. |
| `[` 0x5B | $1B3A | Collect the index list. Require FFCD. If the frame below is FFE1 `←`, this is indexed assignment: `JT221(name)`. Otherwise turn the marker into FFE2 with char `[`, so indexing works as a dyadic primitive (JT223). |
| `]` 0x5D | $1AC8 | Push FFCD with `B = depth`. Set depth = 0. |
| `⍝` 0xC7 | $1710 | Skip back to the previous 0xC7 [I]. |
| default | $1D56 | See below. |

The name case (`&`, $1782) goes on as follows:
- If the object is a function (type byte 8), build a frame `{h=fn, code=0, A=valueDepth, B=count-2}`.
  - `argc` = 0 when the function has no right argument (`+4` bit 1 clear). Otherwise `argc` = 2 if `HasLeftOperand` says so, else 1.
  - Valence is checked against `+4` bit 0. A mismatch is SYNTAX.
- If the object is a system name (`+$E ≠ 0`), call `JT94(h, 0)`.
- Otherwise push the value with `JT68(h)`.

The default case ($1D56) handles a primitive symbol, using the flags table A5-$44E:
- If the line is a lone `→` (line length 1), call JT220 (clear one SI level).
- A char with flag 0x2000 that has `.` to its left is skipped. The `.` consumes it.
- A char with flag 0x800 (`.`) whose left char has flag 0x1000 and whose right char has flag 0x2000: push FFD7 with `A = '.'` and `pos = right<<8 | left`.
- A char with flag 0x400 (`/ \ ⌿ ⍀ ¨`) whose left char has flag 0x1000: push FFD8 with `A = op` and `pos = left function char`.
- Otherwise push FFE2 if `HasLeftOperand(pc)`, else FFE1, with `A = char` and `B = 0xFF`.

**End of a line** ($1FCC). It first calls `CollectIndexList`, then:
- A code-0xFFF9 frame (`⍎`) is popped.
- A code-0xFFFB frame (`⎕` line) needs depth ≥ 1, else VALUE ERROR. It pops two frames.
- Otherwise:
  - with flag bit 7 set, the value is discarded (JT72);
  - otherwise, if depth ≠ 0, the value is displayed (`JT327`, CODE 45) and popped.
- An immediate line (`-1`) with values left over is SYNTAX.
- Codes −1 and −2 ($2122): clear bit 2, pop the frame, and free the tokenized line (JT81).
- Function lines ($2196):
  - if `A ≠ 1` (no branch was taken), `code++`;
  - if `1 ≤ code ≤ B` (B = number of lines), load line `code` from `(*fn)+$18+4*code` and continue. Error 32 is raised when that line has a stop bit and the step advanced.
  - Otherwise the function returns:
    1. pop the line frame and the function frame;
    2. walk the local list. A result-variable symbol (`+4` bit 2) gets `JT179` and its value is pushed;
    3. locals without `+4` bit 5 are truncated with `JT88(entry, 0)`, and their entry gets `+5` bit 1 set. This is how shadowed names are restored or erased [I].

#### Helpers in CODE 1

- **`sub_238A` = `HasLeftOperand(char *pc)`** [V]. It looks at the char to the left of `pc`:
  - `←` → 0
  - `%` → 1
  - `)` → 2
  - `]` → 3
  - `&name&` that is not a function → 4
  - `&name&` that is a function with `+4` bit 2 (returns a result) → 5
  - anything else → 0

  Non-zero means "dyadic".
- **`sub_245E` = `CollectIndexList()`** [V]. While the top frame is FFCC:
  - pop it;
  - on the first pass, create a type-6 rank-1 list (`JT78(&L, 0, 6, 1, 0)`);
  - for each segment, append a null handle (depth 0, elided index) or the popped value (depth 1); depth > 1 is SYNTAX;
  - restore the depth from the marker's B byte.

  Finally it appends the last segment and pushes the list (JT68).
- **`JT1` = `DoOneEvent`** ($12624) [V]. It calls `JT55`, saves the current task and the current edit index (A5-$864), and calls `SystemTask`.
  - **Cursor and idle by front window kind** (`+$6C`):
    - 128: `TEIdle(task.TE)`
    - 132/133: `TEIdle(edit.TE)`
    - a desk accessory: disable the Commands menu and call `JT47`
    - otherwise: I-beam cursor (`GetCursor(1)`) inside the content area, arrow outside
  - Then `GetNextEvent(everyEvent)` into A5-$1284. The event jump table is at $286C:

    | Event | Handler |
    |---|---|
    | 1 mouseDown | `sub_28A4` |
    | 3 keyDown | `sub_332A` |
    | 5 autoKey | `sub_332A`, ignored while Cmd is held |
    | 6 update | JT48 |
    | 7 disk | JT51 (no-op) |
    | 8 activate | JT53 or JT56 |
    | 9 network | returns 13 ("Attention Signaled") [V; why is unclear] |
    | 11 driver | JT49 (no-op) |
    | 15 app4 (suspend/resume) | message bit 0: resume. It clears the background flag A5-$1230 (and with bit 1 set, clears A5-$11D6 and calls JT149). On suspend it sets the flag (and with bit 1 set, calls JT47). |

  - It restores the task and edit indices, copies the event into "previous event" (A5-$1274, for double-click), and returns the error code.
- **`sub_28A4` = `DoMouseDown`** [V]. The `FindWindow` dispatch is at $2EEC:
  - menu bar: `JT45` (adjust menus), `MenuSelect`, then `JT57` dispatches the menu command and returns an error code;
  - system window: `SystemClick`;
  - content area: see below;
  - drag: a double-click calls `JT52`, otherwise `DragWindow` within A5-$1212;
  - grow: `GrowWindow`, then `JT59` resizes;
  - go-away box: `TrackGoAway`, then `JT89` closes;
  - zoom in/out: `ZoomWindow`, then `JT59`.

  Content clicks dispatch on the window kind at $2EC2:
  - kind 128 sets the current task from the refcon;
  - controls are tracked with the scroll action procs;
  - text clicks call `TEClick`, extending with Shift.
- **Scroll action procs** [V]. They have Pascal glue at $305A, $31B8 and $32DA. Each one checks the control's min/max, calls `TEScroll` and `SetControlValue`, and calls `JT149` when the window is the clipboard window (A5-$11CA).

  | Proc | Direction | Line | Page |
  |---|---|---|---|
  | `sub_2F10` | horizontal | 7 px | 140 px |
  | `sub_3070` | vertical | 12 px | 120 px |
  | `sub_31CE` | value | 1 | 10 |

  `sub_31CE` is used for the "Speed" control in the SI window.
- **`sub_32F0` = `IsDoubleClick`** [V]: `event.when − prev.when ≤ DoubleTime($2F0)`.
- **`sub_332A` = `DoKeyDown`** [V].
  - With Cmd held: `JT45`, `MenuKey`, `JT57`. This is the Cmd-. path, which returns 13.
  - Otherwise it maps the key through the table A5-$24E, then acts by window kind:
    - 128: accepted only if `task+$A8 == 1` and `task+$12A < 0`, otherwise beep. It is queued with `JT12(task+$B0, c)`.
    - 131: JT294 (Reference find).
    - 132: `TEKey`; on CR or BS also `JT60`; sets dirty `+$D0` bit 7.
    - 133: `TEKey`; sets dirty.
    - otherwise: beep.
- **`JT12` = `CharQueueAppend(h, c)`** [V]. It appends a byte to a 16-byte-header char queue:
  - `+4` count, `+8` write position, `+$C` read position, data at `+$10`;
  - it compacts the buffer and grows it in steps of 100 bytes.

  It is used both for the type-ahead queue (`task+$B0`) and for the output buffer (`task+$B4`, via JT69).
- **`JT28` = `SetWatchCursor`** [V]: `SetCursor(*GetCursor(4))`.
- **`JT43` = `SetKey1TransFlag`** [V] writes `$FF` to the byte at `Key1Trans+2` (low-memory `$29E` = `Key1Trans`, the keyboard translator procedure, per the Consulair SysEqu). `ClearKey1TransFlag` (JT55) writes 0 there. What the byte means is unknown; it is probably a flag in an installed APL keyboard translator, and a ROM translator would ignore the write [I]. **`JT9` = `QuitApp`** [V] calls JT43, then `ExitToShell`. JT9 is passed to `InitDialogs` as the resume procedure, so "Resume" after a system error quits.
- **`$10A04`** (no callers) [V]: beeps when `Ticks & 63 == 0`. A debugging leftover.
- **`$10A26`** (no callers) [V]: sets the background flag (A5-$1230) and stores D0 at `(*(*$282+$24))+6`. Now named `SetSwitcherBackground(int inBackground)`. Low-memory `$282` isn't in the 1986 SysEqu, and SwitcherTPtr is `$286` (per the annotated Copy II Mac disassembly). It is named `SwitcherGlobals` (a `SwitcherInfo *`, where only `+$24 appInfo` is known), so this looks like an unused Switcher hook [I]. Next to it, `$10A04` `BeepEvery64Seconds` (no callers) beeps when `Time` is a multiple of 64.
- **SANE glue** ($1075C–$109F2) [V]: wrappers around `_Pack4`/`_Pack5` that put the operation in D7. The names are in section 5.

### CODE 3: window updates

- **`JT48` = `DoUpdate`** [V]. `BeginUpdate`, then dispatch on the window kind ($252 table):

  | Kind | Window | Update action |
  |---|---|---|
  | 128 | workspace | `TEUpdate(task.TE)`, grow icon, controls |
  | 129 | clipboard | `JT149` |
  | 130 | SI | plots ICON 0x83 and 0x82, draws a line, calls `JT158` to redraw the SI |
  | 131 | Reference | erases, `TEUpdate`, draws STR 339 "Find: " in Chicago, then the search string in the APL font |
  | 132 | edit | `JT60`, then `TEUpdate` |
  | 133 | edit | `TEUpdate` |
  | 134 | picture | `CopyBits` from the bitmap handle in A5-$462 |

- **`JT49`, `JT51`**: just `rts` (driver and disk events are ignored) [V].
- **`JT50` = `TEShowCaret(hTE)`** [V].
  - If the TE text is longer than 20000 characters, it deletes the first 8000 and puts the caret at the end. **The session log is capped this way.**
  - It then scrolls the caret line or column into view and updates the scrollbars:
    - task windows (kind 128): `+$13A` vertical, `+$136` horizontal;
    - edit windows (kinds 132/133): `+$CC` vertical, `+$C8` horizontal.

### CODE 8: primitive dispatch

All dispatchers load `lea JTn(a5),a4` and `jsr (a4)`. Unknown symbols return DOMAIN (12) or SYNTAX (6).

**`JT95` = `CallMonadicPrim(c)`** [V]:

| Symbol | Routine |
|---|---|
| `!` | JT204 |
| `*` | JT207 |
| `+` | JT209 |
| `,` | JT187 |
| `-` | JT206 |
| `?` | JT208 |
| `|` | JT211 |
| `~` | JT215 |
| `⌈` | JT203 |
| `⍴` | JT320 |
| `÷` | JT212 |
| `⌹` | JT182 |
| `⍎` | JT183 |
| `⌊` | JT205 |
| `⍟` | JT213 |
| `○` | JT210 |
| `×` | JT202 |
| `⊖` | JT189 |
| `→` | JT224 (branch) |
| `⍉` | JT194 |
| `⍕` | JT190 |
| 0xE9 (`⍳`, see section 6) | JT192 |
| `⍒` | JT312 |
| `⍋` | JT313 |
| `⌻` | JT193 |
| `⌽` | JT186 |
| anything else | 12 (DOMAIN) |

**`JT93` = `CallDyadicPrim(c)`** [V]. If the char has flag 0x40 it calls JT97 (the scalar engine). Otherwise:

| Symbol | Routine |
|---|---|
| `,` | JT318 |
| `/` | JT316 |
| `\` | JT315 |
| `⍪` | JT317 |
| `⍴` | JT321 |
| `∊` | JT314 |
| `↑` | JT301 |
| `↓` | JT302 |
| `⊥` | JT191 |
| `⍉` | JT188 |
| 0xE9 | JT319 |
| `⊤` | JT195 |
| `⌽` | JT185 |
| `⊖` | JT184 |
| `[` | JT223 (indexing) |
| `;` | JT225 (builds a type-6 list) |
| anything else | 6 (SYNTAX) |

**`JT97` = `ScalarDyadic(c)`** [V].
- It peeks values 0 and 1 (the left argument is on top).
- Types 6, 8 and 9 give DOMAIN. Char (type 1) only combines with char.
- Ranks must match (RANK 8) and the dimensions must match (LENGTH 9). A scalar extends.
- Types 4 and 12 are converted to 13 with `JT174`.
- `JT99` chooses the kernel and the result type, `JT78` allocates the result, and the kernel is called through a pointer.
- Finally both arguments are popped and the result is pushed.

**`JT99` = `SelectScalarKernel`** [V]. It maps a char to a kernel (a JT address) and a result type:
- 2 = integer, 3 = extended float, 13/14 = boolean;
- integer `+ - ×` return float if either argument is float;
- comparisons and `∧ ∨ ⍱ ⍲` return type 13, or 14 if either argument is 14.

**Operators and system functions** [V]:
- **`JT98` = `CallMonadicOperator`**: `/` calls JT296 (reduce, CODE 25) and `\` calls JT295 (scan). Anything else is SYNTAX, so `⌿ ⍀ ¨` are not implemented as operators.
- **`JT96` = `CallProduct`**: a left operand `∘` calls JT298 (outer product), otherwise JT299 (inner product).
- **`JT94` = `CallSystemName(h, mode)`**: it uses `idx = obj.+$E + mode`, which is 1..70. Section 3.6 has the table.

### CODE 10: initialization

**`JT130` = `InitApplication`** [V]:
1. `MaxApplZone` on ROM85 ≥ 0, otherwise `NewHandle($7FFFFFFF)` to compact. Watch cursor.
2. `InitMenus`, `TEInit`, `InitDialogs(JT9)`, then `JT55`.
3. `InfoScrap`. If the scrap is larger than 250 bytes, `UnloadScrap`.
4. `NewHandle(0)` into A5-$11DA, and `InitPack`.
5. **`OpenResFile("MacAPL Key")`** (Pascal string at CODE 10 $3C4). The result is stored as A5-$1286: `-1` if the file is missing, `0` if it is present.
6. Load MENUs 317–320 and insert them. **If the key file is missing, disable File items 4 (Save) and 5 (Save As…).**
7. `AppendResMenu(apple, 'DRVR')`. This is the only "DRVR" reference: it is the desk-accessory menu, not a driver.
8. `DrawMenuBar`, then `NewHandle(120)`. 120 bytes is `sizeof(TPrint)`, so this is the print record (A5-$122E) [I].
9. Set print or format option bits in A5-$1214.
10. `GetString(336 "MacAPL Listing")`, detached, into A5-$1218.
11. Set Edit item 8 to STR 321 ("Show Clipboard") and Commands item 1 to STR 328 ("Show State Indicator").
12. Compute the drag rectangle (A5-$1212, screen bounds with top + 38) and the grow limits (A5-$1202, minimum 72×144).
13. Clear `task[i]+0` for i = 0..3 and `edit[i]+$14` for i = 0..3. Clear A5-$126E.
14. **Finder documents** (`AppParmHandle $AEC`): every file of type `'APLw'` is loaded with `JT325` (CODE 44). After each success, the file entry is cleared, and the task window is shown and selected. If the Finder message is print, it calls `JT92` and `JT89`. After the loop, a print message calls `JT132`.
15. If no workspace was loaded, it calls `JT322` (CODE 43, new clear workspace). A non-zero result calls `ExitToShell`. Then the current task's window (`task+4`) is shown and selected.

### CODE 15: line input

- **`JT166` = `PrintInputPrompt`** [V]: `JT80("      ", 6)`, the 6-space APL prompt.
- **`JT165` = `ReadLineChar(hLine)`** [V].
  - It returns 0 when no key is ready (`JT73`).
  - `JT87` gets a key.
  - BS on an empty line beeps. Otherwise BS shrinks the line by one (`JT88`) and echoes.
  - CR echoes and returns −1 (line complete).
  - Any other key echoes (`JT69`) and is appended (`JT88` and `JT70`).

  One character is handled per call, so input never blocks the other tasks.

### CODE 24: APL Reference window

- **`JT292` = `OpenReferenceWindow`** [V].
  - If the window is already open (A5-$516), it is selected.
  - Otherwise STR 338 ("Reference") is used as the file name, with the vRefNum in its trailing word.
  - If `GetFileInfo` fails, or the user holds **Option**, it shows DLOG 343 "RfMsg" and `SFGetFile('TEXT')`. The chosen name and vRefNum are written back into the application's STR 338 (`ChangedResource` and `WriteResource`), which modifies the application file.
  - It opens the file and reads up to 32000 bytes into a new TE, in WIND 327 (kind 131), with a vertical scroll control (A5-$512) and a TE (A5-$50E).
- **`JT293` = `CloseReferenceWindow`** [V]: disposes the control, the TE and the window.
- **`JT294` = `ReferenceFindKey(c)`** [V].
  - It maps the key through A5-$24E.
  - CR clears the search string (A5-$50A), BS shortens it, and any other key replaces it with that single character.
  - It scrolls to the first TE line whose first character equals that character, and beeps if there is none.
- **`FUN_001805ac`**: `memeq(a, b, n)`, returns −1 if equal. Not called from this segment [V].

---

## 3. Data structures

### 3.1 Task (workspace) record

0x19A bytes, 4 records at A5-$ED0. The current index is the word at A5-$ED2.

| Off | Size | Meaning | Evidence |
|---|---|---|---|
| +$000 | L | Workspace root handle; slot active if ≠ 0. `(*h)+$18` = control-stack handle, `(*h)+$1C` = value-stack handle, `(*h)+$C` type byte (JT54 checks for 9). | JT130 $01F4; CODE 5 JT66/JT68/JT83; JT54 |
| +$004 | L | Session WindowPtr | JT130 $0306 |
| +$0A4 | L | Session TEHandle | JT1 $26AE; CODE 3 $0054; JT67 |
| +$0A8 | L | Input source kind (1 = keyboard queue) | JT73/JT87; `sub_332A` $33EA |
| +$0AC | L | Output destination kind. JT54 sets 6 temporarily to capture `⎕DM`. | JT69; JT54 |
| +$0B0 | L | Keyboard type-ahead queue handle (`JT12` format) | `sub_332A` $344A; JT87 |
| +$0B4 | L | Output buffer handle (flushed into the TE by JT67) | JT69 $020E; JT67 |
| +$0B8 | L | Line being typed (char vector, type 1) | $0C44–$0C84 |
| +$0D0 | L | Output capture handle (`⎕DM` during error report) | JT54 |
| +$11E–$128 | | Used by CODE 4 (window or format state) [I] | offset scan |
| +$12A | L | Attached edit-window index, −1 = none. Keyboard input to the session is refused when ≥ 0, and "Edit Object…" is enabled when −1. [I] | `sub_332A` $3408; CODE 2 $01EA |
| +$12E | L | SI window ptr. Non-zero means `JT158` refreshes the SI when frames with code > −10 change. | JT83/JT75/JT76; CODE 3 |
| +$132 | L | (CODE 4 and 14) unknown | |
| +$136 | L | Horizontal scrollbar ControlHandle | JT1 $2AE8 (scroll proc `sub_2F10`) |
| +$13A | L | Vertical scrollbar ControlHandle | CODE 3 $0340 |
| +$13E, +$142, +$14C, +$154, +$15E, +$16E–$178 | | System-variable slots used across CODE 16–45 (other groups) [I] | offset scan |
| +$150 | L | `⎕PW` (print width): JT69 wraps when column ≥ `+$150` | JT69 $0292 |
| +$16A | L | Handle to the `⎕` input prompt text (printed by FFFA) | $0E50 |
| +$17E | W | Value-stack depth of the current (sub)expression. It is cleared at `(` `[` `;` and restored from the marker's B byte. | many in CODE 1; JT68 |
| +$17F | B | Low byte of `+$17E` (stored into frame byte A) | $0DA6, $1840 |
| +$180 | W | Control-stack depth (`+$181` = low byte) | JT83/JT76 |
| +$182 | 12 | Copy of the current immediate-line frame | $0DDC; JT54 |
| +$18E | W | (CODE 5) unknown | |
| +$190 | L | Pointer to the last byte of the current line text | $0D94 |
| +$194 | L | Pointer to the first byte of the current line text | $0D6A |
| +$198 | B | Flags: bit 2 = input prompt active / line being read; bit 6 = workspace modified (asked about on close); bit 7 = suppress display of the expression result (assignment, branch) | $0C2A, $1C2E, $2084; CODE 6 $01D6 |

The control stack and the value stack are ordinary APL arrays:
- **Control stack**: type 11, element size 12. `+$10` = count, items from `+$14`.
- **Value stack**: element size 4 (handles). The exact type byte was not checked.

### 3.2 Control-stack frame ("item"), 12 bytes [V]

The layout comes from JT83, JT75, JT66 and `gCurItem` (A5-$1258).

| Off | Size | Field |
|---|---|---|
| +0 | L | handle: tokenized line, function, or 0 |
| +4 | W | code (see 3.3) |
| +6 | L | pos: current 1-based byte position in the line, counting down. −1 means suspended. Some codes reuse it (product char pair, operator char, Ticks deadline). |
| +$A | B | A: primitive or operator char, or saved value depth, or the "branch taken" flag in line frames |
| +$B | B | B: saved outer value depth (markers), or number of lines (function and line frames), or the "done" flag (edit waits) |

Frames with code > −10 count as "executable / SI-visible". That decides whether the SI window is refreshed, and it is the condition the error scan and "continue scanning" look for.

### 3.3 Frame codes [V unless marked]

| Code | Hex | Meaning | Pushed by |
|---|---|---|---|
| n ≥ 1 | | Function line n executing (`h` = line, `B` = number of lines, `A=1` after `→`) | $14BE, $2196; JT224 |
| 0 | 0000 | Function call pending (`h` = fn, `pos` = argc 0/1/2, `A` = depth, `B` = count−2) | $182E |
| −1 | FFFF | Immediate-execution line (keyboard) | $0CB0 |
| −2 | FFFE | Latent line: `⎕ELX`/`⎕ALX` after an error. Probably also `⎕LX` [I]. | CODE 4 $1566 (JT54) |
| −5 | FFFB | `⎕`-input line being evaluated | $0FA8 |
| −6 | FFFA | `⎕` evaluated-input request | CODE 23 $04F4 (`⎕` get, sys id 17) |
| −7 | FFF9 | `⍎` execute line | CODE 17 $1412 (JT183) |
| −21 | FFEB | `⍞` character-input request | CODE 23 $05B0 (sys id 19) |
| −22 | FFEA | Wait for the function editor (B ≠ 0 = done) | CODE 14 $0F98 |
| −23 | FFE9 | Wait for the variable editor | CODE 14 $0F9C |
| −30 | FFE2 | Pending dyadic primitive (`A` = char; `[` = indexing) | $1F4C, $1D30 |
| −31 | FFE1 | Pending monadic primitive, or `←` | $1F4C |
| −40 | FFD8 | Pending monadic operator `/` or `\` (`A` = op, `pos` = function char) | $1F04 |
| −41 | FFD7 | Pending `.` product (`pos` = right<<8 \| left) | $1E66 |
| −50 | FFCE | `)` marker (B = saved depth) | $193C |
| −51 | FFCD | `]` marker | $1AE8 |
| −52 | FFCC | `;` marker | $19AE |
| −60 | FFC4 | `⎕DL` wait until `Ticks ≥ pos` | CODE 22 $1286 (inside JT234 `SysDL`; corrected) |

Stack primitives in CODE 5. The control stack is per task, at `(*task.ws)+$18` [V]:
- `JT83(item*)` push;
- `JT76(item*)` pop (error 21 when empty);
- `JT66(item*, k)` peek at depth k;
- `JT75(item*, k)` overwrite at depth k.

All four update `task+$180` and refresh the SI.

The value stack is at `(*ws)+$1C`:
- `JT68(h)` push;
- `JT82(&h)` pop;
- `JT64(&h, k)` peek;
- `JT72()` pop and free.

All of them update `task+$17E`.

### 3.4 Tokenized line text (type-5 array produced by JT170) [V for the markers the executor uses]

- APL-font bytes are kept as they are.
- A name is `&name&`.
- A constant is `%` + a 4-byte handle + `%`.
- A `name:` label prefix is kept.
- Tokenizing stops at `⍝` (0xC7), so comments are dropped. JT170 checks that parentheses and brackets balance.
- 0x83 and 0x84 are alternative `(` and `)` (the tokenizer probably emits them, e.g. for strands) [I].

### 3.5 APL object header (any value handle) [V for the fields listed]

| Off | Size | Meaning |
|---|---|---|
| +0 | L | Byte size of the data. JT70 checks the bound against it. |
| +4 | B | Flags. Functions: bit 0 = has left argument, bit 1 = has right argument, bit 2 = has result. Symbols in local lists: bit 0 = left-argument name, bit 1 = right-argument name, bit 2 = result name, bit 5 = keep (do not erase on exit). Line objects: bit 7 is cleared before execution. In JT54, bit 5 = locked, so the line is not suspended [I]. |
| +5 | B | Flags: bit 3 = `⎕STOP` set on this line (gives error 32); bit 1 is set on erased locals |
| +8 | L | Function name handle (used by JT54 for `name[n]`) [I] |
| +$C | B | Type (table below) |
| +$D | B | Rank |
| +$E | W | System-name id (≠ 0 means a built-in `⎕` name, dispatched by JT94) |
| +$10 | 4·rank | Dimensions. Data starts at `+$10 + 4*rank`. |

**Element size by type**, from the table at A5-$45E (read from A5World):

| Type | Size (bytes) |
|---|---|
| 0 | 0 |
| 1 | 1 |
| 2 | 4 |
| 3 | 10 |
| 4 | 1 |
| 5 | 1 |
| 6 | 4 |
| 7 | 8 |
| 8 | 4 |
| 9 | 4 |
| 10 | 4 |
| 11 | 12 |
| 12 | 4 |
| 13 | 1 |
| 14 | 1 |

What the types are:
- 1 = character [V]: input lines are type 1, and char only combines with char in JT97.
- 2 = integer and 3 = extended float [V, from JT99 result types].
- 5 = tokenized line [V, JT170].
- 6 = list of handles [V]: index lists and the `;` list.
- 8 = function [V]: element 0 = locals-list handle (8-byte entries); element 1 = header, a plain handle `[len]result [len]left [len]right` followed by the `;locals` text (built by `CompileFunctionText`); elements 2.. = tokenized lines 1..n.
- 11 = control stack [V].
- 13/14 = boolean [V, comparison results].
- 4 and 12 are converted to 13 before scalar functions [V]. What they are is not known.
- 7 = locals list (8-byte entries) [I].
- 9 = workspace root [I].
- JT63 counts elements specially for types 5 and 10. Type 10 uses a picture frame rectangle, so type 10 is probably a PicHandle [I].

### 3.6 Character-class table A5-$44E (256 words) [V]

Values were read from A5World.

| Flag | Meaning | Examples |
|---|---|---|
| 0x0001 | name start | letters, `_`, `∆`, `⎕`, `⍞` |
| 0x0002 | name continuation | letters, digits |
| 0x0004 | number start | digits, `¯`, `.` |
| 0x0008 | number continuation | digits, `E`/`e`, `.`, blank |
| 0x0010 | monadic function | |
| 0x0020 | dyadic function | |
| 0x0040 | scalar dyadic (goes through JT97) | |
| 0x0080 | blank | |
| 0x0400 | monadic operator | `/ \ ⌿ ⍀ ¨` |
| 0x0800 | dyadic operator | `.` |
| 0x1000 | allowed as the left operand of an operator | `∘`, scalar functions |
| 0x2000 | allowed as the right operand of `.` | |
| 0x4000 | bracket | `( ) [ ]` and 0x83, 0x84 |
| 0x8000 | marks `+ × ⌈ ⌊ = ≠ ∨ ∧ ⍱ ⍲ *` | meaning unknown (identity element?) [I] |

Some symbols have the dyadic class bit (0x20) but no entry in `CallDyadicPrim`, which then returns SYNTAX (6) for the dyadic use: 0xB1, `⊂` 0xBD, 0xC0, `∪` 0xC3, `⊃` 0xC5, 0xC8, 0xD6, 0xE4, 0xE7, `⍒` 0xED, `⍋` 0xEE [V]. 0xC0 and 0xC8 have the same class as `/` and `\` (0x420), so they are probably `⌿` and `⍀`: they work as operators but not as first-axis compress/expand. (The monadic use of the 0x30 symbols is up to `CallMonadicPrim`.)

The keyboard map A5-$24E is mostly the identity. The exceptions [V]:

| Key | APL code |
|---|---|
| `^` | 0xE9 |
| 0x82 | 0xC7 `⍝` |
| 0xFB | `'` |
| 0xA3 | `<` |
| 0xA6 | `>` |
| 0xB0 | `=` |
| 0xB5 | `|` |
| 0xB9 | `*` |
| 0xC4 | `_` |
| 0xCF | `?` |
| 0xD1 | `-` |
| 0xE4 | `∊` |
| 0xE7 | `↓` |
| 0xF1 | `⍞` |
| 0x03 (Enter) | CR |

### 3.7 `JT94` system-name dispatch (index = id + mode; mode 0 = get/call, 1 = set) [V]

Index 54 and anything out of range return **17**. Matching ids to names is left to the CODE 22/23 group.

| Idx | Routine | Idx | Routine | Idx | Routine | Idx | Routine | Idx | Routine |
|---|---|---|---|---|---|---|---|---|---|
| 1 | JT249 | 2 | JT267 | 3 | JT271 | 4 | JT286 | 5 | JT291 |
| 6 | JT257 | 7 | JT288 | 8 | JT251 | 9 | JT263 | 10 | JT279 |
| 11 | JT268 | 12 | JT283 | 13 | JT260 | 14 | JT276 | 15 | JT259 |
| 16 | JT275 | 17 | JT290 (`⎕` get) | 18 | JT253 (`⎕` set) [I] | 19 | JT282 (`⍞` get) | 20 | JT256 (`⍞` set) [I] |
| 21 | JT247 | 22 | JT274 | 23 | JT252 | 24 | JT287 | 25 | JT262 |
| 26 | JT278 | 27 | JT289 | 28 | JT255 | 29 | JT250 | 30 | JT270 |
| 31 | JT238 (`⎕CR`, CODE 22; corrected, ⎕DL is JT234) | 32 | JT244 | 33 | JT246 | 34 | JT258 | 35 | JT324 (CODE 44) |
| 36 | JT323 (CODE 44) | 37 | JT265 | 38 | JT281 | 39 | JT269 | 40 | JT284 |
| 41 | JT248 | 42 | JT264 | 43 | JT261 | 44 | JT277 | 45 | JT254 |
| 46 | JT273 | 47 | JT242 | 48 | JT226 | 49 | JT272 | 50 | JT285 |
| 51 | JT229 | 52 | JT231 | 53 | JT230 | 54 | **17** | 55 | JT234 |
| 56 | JT235 | 57 | JT227 | 58 | JT228 | 59 | JT237 | 60 | JT241 |
| 61 | JT243 | 62 | JT245 | 63 | JT236 | 64 | JT233 | 65 | JT240 |
| 66 | JT239 | 67 | JT266 | 68 | JT280 | 69 | JT332 (CODE 46) | 70 | JT331 (CODE 46) |

### 3.8 Edit-window record (0xD2 bytes ×4 at A5-$862; current index word at A5-$864) [V]

| Off | Meaning |
|---|---|
| +$14 | Cleared at init (in-use field / window) [I] |
| +$B4 | TEHandle |
| +$C8 | Horizontal scrollbar |
| +$CC | Vertical scrollbar |
| +$D0 | Bit 7 = modified |

### 3.9 Window kinds (`windowKind`, +$6C) [V for dispatch, I for names]

| Kind | Window |
|---|---|
| 128 | workspace session (refcon = task index) |
| 129 | APL Clipboard (TE A5-$11B6, scroll A5-$11BE, window A5-$11CA) |
| 130 | State Indicator (icons, "Speed" control) |
| 131 | APL Reference |
| 132 | function edit (refcon = edit index) |
| 133 | variable/text edit |
| 134 | picture (A5-$462 bitmap) |

---

## 4. Globals

DAT name = `DAT_007f` + hex(0x10000 − offset).

| A5 off | Proposed name | Meaning | Evidence |
|---|---|---|---|
| −$1286 | gNoKeyFile | −1 if "MacAPL Key" is missing (runtime/free mode) | JT130 $0066–$007E; CODE 2 $01C0; CODE 4 $0190/$01B6; CODE 6 $01BC |
| −$1284 | gEvent | EventRecord (what, then message −$1282, when −$127E, where −$127A, modifiers −$1276) | JT1 $275A |
| −$1274 | gPrevEvent | Copy of the last event (16 bytes); −$126E = previous `when` | JT1 $2EFC; `sub_32F0` |
| −$1264 | gEventWindow | Window from `FindWindow`/update; also the current task window in JT130 | `sub_28A4`; JT48 |
| −$1260 | gHitControl | `FindControl` result | $2A5A |
| −$125C | gHitPart | Control part code | $2A62 |
| −$1258 | gCurItem | Current control-stack frame (12 bytes: −$1258 h, −$1254 code, −$1252 pos, −$124E A, −$124D B) | InterpStep throughout |
| −$1248 | gTmpValue | Scratch value handle (JT64 peek) | $0F66 |
| −$1244 | gScrollTE | TE that the scroll procs act on | $2A96; `sub_2F10` |
| −$1240 | gErrorJustReported | Cleared each step, set to `$FF` by JT54 | $0B3E; JT54 |
| −$1236 | gArgCount | argc for the function call being built | $186C–$18A2 |
| −$1234 | gScalarExtent | Count for scalar extension (JT97) | CODE 8 $081E |
| −$1230 | gInBackground | Suspend/resume (MultiFinder/Switcher) | JT1 $282C/$2848; $10A26 |
| −$122E | gPrintRec | `NewHandle(120)`, a THPrint [I] | JT130 $0104 |
| −$1218 | gListingHeader | STR 336 "MacAPL Listing" (detached) | JT130 $0136 |
| −$1214 | gPrintFlags | Option bits (bits 2, 4–7 set, bit 3 clear) [I] | JT130 $0108 |
| −$1212 | gDragRect | Screen bounds, top + 38 | JT130 $01A8; DragWindow |
| −$1202 | gGrowLimits | Minimum 72×144, maximum from the screen | JT130 $01C6; GrowWindow |
| −$11FA / −$11F6 / −$11F2 / −$11EE | gAppleMenu / gFileMenu / gEditMenu / gCmdMenu | MenuHandles 317–320 | JT130 $0088–$00CA |
| −$11EA | gMenuChoice | MenuSelect/MenuKey result | `sub_28A4`, `sub_332A` |
| −$11E2 | gDAMenuState | Commands menu disabled while a DA is in front | JT1 $266C |
| −$11E0 | gScrapInfo | InfoScrap pointer | JT130 $0036 |
| −$11DA | gPrivScrap | `NewHandle(0)` at init [I] | JT130 $0056 |
| −$11D6 | gClipboardState | Cleared at init; 2 = clipboard shown? [I] | JT130 $004E; JT1 $2C54 |
| −$11CA / −$11BE / −$11B6 | gClipWindow / gClipVScroll / gClipTE | Clipboard window | JT1 $2BCC, $2C10, $304C |
| −$ED2 | gCurTask | Current task index 0..3 (word) | everywhere |
| −$ED0 | gTasks[4] | Task records (0x19A each) | everywhere |
| −$864 | gCurEdit | Current edit-window index (word) | JT1 $2CB2 |
| −$862 | gEdits[4] | Edit-window records (0xD2 each) | JT130 $0220 |
| −$516 / −$512 / −$50E | gRefWindow / gRefScroll / gRefTE | Reference window | CODE 24 |
| −$50A / −$506 | gRefFindStr / gRefFindPos | Find string, position | JT294 |
| −$502 | gDragOnlyWindow | Window whose content click is a drag (About or picture?) [I] | JT1 $2A12 |
| −$462 | gPictBitmap | Bitmap for the kind-134 window | CODE 3 $01CA |
| −$45E | gElemSize[16] | Element size per type | CODE 5 JT70 $0FE8 |
| −$44E | gCharClass[256] | Character-class words (section 3.6) | $1DA2; CODE 8 $0532 |
| −$24E | gKeyMap[256] | Keyboard → APL-font translation | `sub_332A` $33A2; JT294 |
| −$144 | gMasterCount / gAdvanceLine | `MoreMasters` counter in main; "advance line" flag in InterpStep | main $0A76; $21C4 |
| −$140 | gLastError | Error code carried to the next step | $0AC8, $0B46 |
| −$13C | gTmpErr | Scratch error code | $0B06 |
| −$138 | gScanCount | Scan counter (name length, locals count) | $1782, $22A6 |
| −$134 | gCurCharClass | Class word of the current char | $1DB8 |
| −$130 | gFrameDepth | Depth k of the frame being executed | everywhere |
| −$12C / −$128 | gTmpHandle / gCallFn | Function handle being called | $17CC, $14C8 |
| −$124 / −$120 | gLeftArg / gRightArg | Popped arguments at function entry | $1530–$155E |
| −$11C | gLocalsList | Locals-list handle | $1568, $2292 |
| −$118 | gErrFrame | 12-byte frame for the error report (−$114 code, −$112 pos) | $0AF8–$0B30 |
| −$14A | gScratchByte | Task try counter, current char | $0B6C, $16E6 |
| −$10C | gScanPtr | Byte pointer into the line text | $16DE |
| −$108 | gLocalsIter | Iterator over 8-byte local entries | $1598 |

---

## 5. Proposed function names

### Application code

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $10A04 | FUN_00010a04 | BeepEvery64Seconds | med | Unreferenced: beep when Time (seconds) % 64 == 0 |
| $10A26 | FUN_00010a26 | SetSwitcherBackground | low | Unreferenced: set background flag, poke Switcher table |
| $10AB2 | FUN_00010ab2 | InterpStep | high | Scheduler plus one micro-step of the current task |
| $1238A | FUN_0001238a | HasLeftOperand | high | Classify the token left of `pc` (dyadic or monadic) |
| $1245E | FUN_0001245e | CollectIndexList | high | Fold `;` markers into a type-6 index list |
| $12624 | JT1 | DoOneEvent | high | Cursor/idle, GetNextEvent, dispatch; returns an error (13 = interrupt) |
| $128A4 | FUN_000128a4 | DoMouseDown | high | FindWindow dispatch |
| $12F10 | FUN_00012f10 | HScrollAction | high | TrackControl action proc, horizontal |
| $13070 | FUN_00013070 | VScrollAction | high | TrackControl action proc, vertical |
| $131CE | FUN_000131ce | SpeedScrollAction | med | Action proc, step 1 or 10 (SI speed) |
| $132F0 | FUN_000132f0 | IsDoubleClick | high | when − prev.when ≤ DoubleTime |
| $13310 | JT28 | SetWatchCursor | high | SetCursor(GetCursor(4)) |
| $1332A | FUN_0001332a | DoKeyDown | high | MenuKey, or keymap and route by window kind |
| $1354A | JT12 | CharQueueAppend | high | Append a byte to a type-ahead or output queue |
| $13672 | JT9 | QuitApp | high | JT43, then ExitToShell (also the resume proc) |
| $13684 | JT43 | SetKey1TransFlag | medium | Writes $FF to Key1Trans+2 |
| $30000 | JT48 | DoUpdate | high | Update-event dispatch by window kind |
| $30270 | JT51 | DoDiskEvent | med | No-op |
| $30272 | JT49 | DoDriverEvent | med | No-op |
| $30274 | JT50 | TEShowCaret | high | Trim log above 20000 chars, scroll to caret, update bars |
| $80000 | JT99 | SelectScalarKernel | high | Kernel and result type for a scalar dyadic |
| $80362 | JT95 | CallMonadicPrim | high | Monadic primitive dispatch |
| $80520 | JT93 | CallDyadicPrim | high | Dyadic primitive dispatch |
| $80680 | JT97 | ScalarDyadic | high | Conformance, conversion, allocation, kernel call |
| $80B4C | JT98 | CallMonadicOperator | high | `/` reduce, `\` scan |
| $80BA2 | JT96 | CallProduct | high | Outer (`∘.`) or inner product |
| $80C06 | JT94 | CallSystemName | high | ⎕-name dispatch, 70 entries, else 17 |
| $A0000 | JT130 | InitApplication | high | Toolbox, menus, key file, Finder docs |
| $F0000 | JT166 | PrintInputPrompt | high | Print 6 spaces |
| $F0018 | JT165 | ReadLineChar | high | Non-blocking echoing line input |
| $180000 | JT292 | OpenReferenceWindow | high | Load the Reference text file |
| $1803A0 | JT293 | CloseReferenceWindow | high | Dispose the window |
| $1803C2 | JT294 | ReferenceFindKey | high | Single-char find in the Reference |
| $1805AC | FUN_001805ac | MemEqual | med | Compare n bytes |

### Consulair SANE glue

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $1075C | JT35 | SqrtX | high | Pack4 $12 (FOSQRT) |
| $1077C | JT2 | RintX | high | Pack4 $14 (FORTI) |
| $10784 | JT11 | TruncX | high | Pack4 $16 (FOTTI) |
| $10794 | JT26 | AbsX | med | Pack4 $0F |
| $10808 | JT30 | SanePack4_11 | low | Pack4 $11 |
| $10882 | JT20 | ScalbX | high | Pack4 $2018 (FOSCALB.int) |
| $108DA | JT24 | LnX | high | Pack5 0 |
| $108EC | JT37 | Ln1X | high | Pack5 4 |
| $10904 | JT21 | ExpX | high | Pack5 8 |
| $1090C | JT36 | Exp1X | high | Pack5 $C |
| $10924 | JT40 | SinX | high | Pack5 $18 |
| $1092C | JT8 | CosX | high | Pack5 $1A |
| $10934 | JT32 | TanX | high | Pack5 $1C |
| $1093C | JT3 | AtanX | high | Pack5 $1E |
| $10944 | JT38 | RandomX | high | Pack5 $20 (FORANDX) |
| $10958 | JT31 | XpwrY | high | Pack5 $8012 |
| $10976 | JT7 | XpwrI | high | Pack5 $8010 |
| $109CE | JT13 | InfX | med | Returns the +∞ extended constant |
| $109E0 | JT33 | PiX | high | Returns the π extended constant |
| $109F2 | JT17 | Dec2X | med | Pack4 $9 |

The unnamed internal SANE entries are:

| Address | Proposed | Operation |
|---|---|---|
| $1078C | LogbX | Pack4 $1A |
| $1079C, $107D6, $107DE, $107E6 | ClassifyS/D/X/C | FOCLASS |
| $107EE | SignBit | FOCLASS sign |
| $1089C | RelationX | FOCMP |
| $108BA | RemX | FOREM |
| $108F4 | Log2X | Pack5 2 |
| $108FC | Log21X | Pack5 6 |
| $10914 | Exp2X | Pack5 $A |
| $1091C | Exp21X | Pack5 $E |
| $10986 | CompoundX | Pack5 $C014 |
| $109A2 | AnnuityX | Pack5 $C016 |
| $109AA | NanX | |

---

## 6. Free-version restrictions and other notable findings

**The "MacAPL Key" unlock** [V for the mechanism]:
- JT130 `OpenResFile("MacAPL Key")`. If it is missing, `gNoKeyFile = -1` and File/Save (4) and Save As… (5) are disabled (CODE 10 $00D6–$00F0). CODE 2 $01C0 re-enables them only when the key is present.
- CODE 4 $0190/$01B6: with no key, Save and Save As return **31** ("Not available in the runtime version"). With the key, they call JT334 and JT333, which point into the absent **CODE 47**.
- CODE 6 $01BC: the "save changes?" prompt on close appears only when the key is present and the workspace is dirty (task flag bit 6).
- The key file is never closed. The Segment Loader's `GetResource('CODE', 47)` would find CODE 47 in it [I, strongly suggested]. So the "key" is really the missing save code, delivered as a resource file. I found no serial-number arithmetic and no other copy protection in my segments.

**Code 17 sites in my segments** [V]: `JT94` returns 17 for system index 54 and for any index outside 1..70 (CODE 8 $0E6A). CODE 21 also has stub functions that return 17 (`FUN_00151cf4`, `FUN_00151d02`), which belong to another group.

**Interrupts (Cmd-.)** [V]:
- Commands item 2 "Interrupt Execution" (key `.`) makes JT57 return 13 (CODE 4 $03F0). JT1 passes it through. InterpStep stores it, and the next step calls JT54, which unwinds, prints "Attention Signaled" and runs `⎕ALX` (or `⎕ELX`).
- Interrupts are polled once per micro-step, so even a tight APL loop can be interrupted.
- Event code **9** also returns 13 (jump table at `$1286C`). Code 9 is unused by the Event Manager; the real `networkEvt` is 10, and MacAPL ignores it. Nothing in MacAPL calls `PostEvent`, so event 9 is an interrupt hook for an outside program [V code].

**Multitasking** [V]: up to 4 workspaces execute concurrently, round robin, one micro-step each. Input, `⎕DL` and edit waits all cooperate (see section 1).

**Session log cap** [V]: the TE is trimmed by 8000 characters whenever it grows past 20000 (JT50).

**The application modifies itself** [V]: the Reference file location is written back into the application's STR 338 (CODE 24 $018A). Holding Option while opening the Reference forces a new file choice.

**Symbols with no implementation** [V]:
- `⊂ ∪ ⊃`, 0xE4, 0xE7, dyadic `⍒ ⍋` and first-axis `⌿ ⍀` (0xC0/0xC8) have the dyadic class bit but no `CallDyadicPrim` handler, so their dyadic use gives SYNTAX ERROR.
- `⌿ ⍀ ¨` as operators give SYNTAX ERROR. Only `/ \` and `.` are real operators.
- `∘` only works in `∘.f`.

**Display and branching semantics** [V]:
- Expression results are displayed at the end of a line unless flag bit 7 is set (by `←` and `→`).
- `→` sets the line frame's code to the target and byte A to 1. The rest of the line to the left of `→` still runs.
- `→` in immediate mode resumes the suspended function.
- A lone `→` clears one SI level (JT220).
- `⎕STOP` is enforced as error 32 when a line with the stop bit is entered.

**Font discrepancy** [V]: the keyboard maps `^` to 0xE9. 0xE9 has class 0x30 and handlers JT192 (monadic) and JT319 (dyadic), while 0x5E has no class at all. So the interpreter's iota is **0xE9**, not 0x5E as `Converted/tools/aplmap.py` says [I that 0xE9 is ⍳; its glyph should be checked in FONT 31000].

**Dead code** [V]: `$10A04` and `$10A26` are never referenced. CODE 3 JT49 and JT51 are empty.

---

## 7. Open questions

1. Is 0xE9 really `⍳` (glyph check)? What are 0xE4 and 0xE7?
2. The `⍝` case at $1710 skips back to a matching 0xC7, yet JT170 stops tokenizing at 0xC7. Which path produces an embedded pair? Similarly, the `@` (0x40) filler: who emits it?
3. ~~Dyadic `;` (JT225)~~: unreachable; `CallDyadicPrim` never sees `;` (ANALYSIS.md §9, `BuildIndexList_Dead`).
4. ~~Why does `networkEvt` raise Attention?~~ It doesn't: event code 9 (unused by the system) does, and `networkEvt` (10) is ignored.
5. ~~Low-memory `$29E` and `$282`~~: `$29E` is `Key1Trans`; what byte +2 means is still open. `$282` (`SwitcherGlobals`) is read only by `SetSwitcherBackground` (`$10A26`), which has no callers.
6. ~~Types 4, 7, 9, 10, 12 and 14~~: confirmed (tByteBool, symbol table, workspace root, value stack, PICT, picture bits; see the `APLType` enum).
7. The `JT94` index → `⎕`-name mapping. Only 17–20 (`⎕`/`⍞`) and 31 (`⎕DL`) are tied down here.
8. What is the end-of-line switch for codes FFCD, FFCE, FFD7 and FFE2 ($2176) defending against? It looks unreachable, because the tokenizer checks bracket balance.
9. Frame byte A for code −1 frames: JT54 sets it to 0. InterpStep sets it to the value depth. Is it used?
