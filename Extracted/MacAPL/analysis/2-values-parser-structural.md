# B_objects: CODE 16, 17, 20, 21, 22, 23

Notation: `[V]` = verified (I read the code, C and/or disassembly). `[I]` = inferred (strong evidence, not fully traced).
Addresses: `$nXXXX` = CODE n offset XXXX. "item k" = the k-th entry from the top of the operand stack (`JT64(&h,k)`); for dyadic primitives item 0 is the **left** argument and item 1 the right one [V: JT185, JT188, JT223].

Tools used: decompiler output (with indirect `(**(code**)(unaff_A5+0xNNN))` calls resolved to `@JTk` by a script, k = (NNN-0x22)/8), the capstone listings, A5World.bin (initial globals) and raw resources.

---

## 1. Overview

These six segments make up the **value/object layer** and a large part of the **primitive and system-function library**:

* **CODE 16:** object type conversion between the numeric representations (integer, extended float, byte-boolean, packed-bit boolean/picture bitmaps, PICT). It also holds the deep copy (JT180), copy-into-variable (JT179), the **line tokenizer** JT170 (APL text → "type 5" token string), numeric-literal parsing, CR-separated text → character matrix (JT171), and the name-validity test.
* **CODE 17:** structural ("mixed") primitives: ⌽ ⊖ ⍉ (monadic and dyadic), monadic `,` ⍳ ⍕ ⍎ ⌻, plus the stubs for ⌹ ⊥ ⊤ that return error 17. It also holds a dead, unreferenced implementation of dyadic `?` (Deal).
* **CODE 20:** boolean scalar dyadics ∧ ∨ ⍲ ⍱ ≤ and monadic `~`. They operate element-wise and write packed result bits with `JT85` (BitSet/BitClr).
* **CODE 21:** indexing `A[I]` (JT223), the `;` index-list builder (JT225), indexed assignment `N[I]←V` (JT221), plain assignment `N←V` (JT222), branch `→` (JT224) and naked branch (JT220).
* **CODE 22:** system functions: ⎕FX and its function compiler JT232, ⎕CR, ⎕VR/⎕DEF, ⎕NC, ⎕NL, ⎕EX, ⎕LOCK, ⎕HIDE, ⎕STOP, ⎕TRACE, ⎕DL, ⎕RESET, ⎕MAC, ⎕EDIT, ⎕DUMP. ⎕SVO/⎕SVC/⎕SVR/⎕SVQ are stubs returning 17.
* **CODE 23:** the 46 get/set hooks for the system variables (⎕IO, ⎕CT, ⎕PP, ⎕PW, ⎕RL, ⎕TS, ⎕SI, ⎕LC, ⎕CLIPBOARD, ⎕PICT, ⎕VERSION …), dispatched by JT94.

**How values work.** Every APL value is a relocatable Memory-Manager **handle** with a 16-byte header, then a shape vector, then data (§3.1). There is no private heap and no garbage collector:

* Code calls `_HLock`/`_HUnlock` around every pointer use.
* Ownership is tracked with a "temporary" bit (flags bit 7). `JT86` frees an object only if it is temporary. `JT81` frees one recursively (name handle, nested children, constants embedded in token strings, and so on).
* `JT180` copies a named (non-temporary) object before it is modified, which is copy-on-write in effect.
* Out-of-memory is detected through `MemErr` (low-memory `$0A60`) after `SetHandleSize`/`NewHandle` and reported as error 3 (WS FULL).

**Booleans and pictures.** There are three boolean storages:

* **Type 4:** one byte per element.
* **Type 13:** packed bits, laid out as a QuickDraw `BitMap`.
* **Type 14:** the same packed bits, flagged as a "picture variable" (shown in the picture window).

Type 12 holds a raw QuickDraw PICT handle. It is rendered into a type-13 bitmap on demand with `OpenPort/SetPortBits/DrawPicture` (JT174). This is how the manual's "picture variables are boolean matrices" feature is implemented [V]. Integer literals made only of 0s and 1s are converted to packed type 13 at tokenize time [V: FUN_00101278 → JT174].

**Tokenizer.** The tokenizer here (JT170) does **not** produce 12-byte items. It turns a character vector into a **type-5 byte string**:

* It normalizes alternate key codes and drops blanks.
* Names are wrapped as `&name&`.
* Each numeric or string constant is replaced by `%` + 4-byte handle + `%`, padded with `@` so the handle is word-aligned.
* Comments are wrapped in `⍝…⍝` (0xC7).
* Primitive characters are kept as single bytes.

Function lines are stored in this form. The 12-byte items are **state-indicator/execution-stack entries** (handle + code word + long + 2 bytes), pushed by `JT83` and read by `JT66` (§3.5).

---

## 2. Per segment

### CODE 16: conversion, copy, tokenizer

| Routine | Behaviour |
|---|---|
| **JT180 $0000** DeepCopy(&h) [V] | Returns at once if the object is already temporary (flags&0x80). Otherwise it does `NewHandle` + `BlockMove` of the whole object, clears +8 (name), sets 0x80, and for type 6 (nested) recursively copies every element handle. Types 7–12 → **17** (`$0126`). |
| **JT179 $0170** CopyValueIntoVariable(src,dst/NULL) [V] | dst=NULL → new handle (temporary, flags bits 0,1,2 cleared). Otherwise `SetHandleSize(dst)`. It saves dst's +8 name, +0xE system-id and the flag bits 0,1,2,4,5,7 (bit-field helpers `_SETBITS` = JT23), `BlockMove`s src over dst, then restores them. Stores the result in A5-$1248. Used by assignment JT222 and CODE 1. |
| FUN_0010036c $036C [V] | `type==1 ? 0 : 17`. Unreferenced. |
| **JT168 $039E** ToInteger(&h) [V] | Makes a type-2 copy. From type 3 it requires |x| ≤ 2147483647 and `trunc(x + 1 − ⎕CT) = rint(x)` (⎕CT at task+$142), then converts `rint(x)` with `_X2L`. That test rounds positive floats from n−0.5 up to n and rejects every negative float (see ANALYSIS.md). From type 4 it sign-extends bytes. From 13/14 it reads bits with JT79. Anything else → 12 (DOMAIN). |
| **JT176 $06BC** ToFloatInPlace(&h) [V] | Converts to type 3 in place: 2 → JT172; 4 → JT173; 13/14 → JT178 then JT173; else 12. |
| **JT178 $0754** ToByteBool(&h) [V] | Makes a type-4 copy. From int it requires 0/1. From float it requires values within ⎕CT of 0/1. From 13/14 it reads bits. From **type 6 → 17** (`$0A58`). Else 12. |
| **JT170 $0AB0** TokenizeLine(&h) [V] | Char vector (rank ≤1; else 8 RANK) → type-5 token string. Type 5 input is returned unchanged; any other type → 12. Details in §3.4. Errors: 5 (`:` not after a leading name), 6 (unbalanced `()`/`[]`, or an unterminated quote), 22 (illegal character). |
| FUN_00101278 $1278 ParseNumericLiteral(p,len) [V] | Counts blank-separated numbers. The vector is float if any number contains `.`, `e` or `E`, or has more than 8 digits; otherwise it is integer. Allocates type 2 or 3 (rank 0 for a single number), maps 0xAA (¯) → `-`, converts via str2dec/dec2num (JT14/JT102 resp. JT4/JT17) and pushes the result (JT68). For an integer vector it tries JT174 (packed boolean) and keeps that result if every element is 0/1. |
| FUN_0010156e…0010169a [V] | `type==k ? 0 : 17` for k = 6,7,8,9,10,11,12. Unreferenced (no caller, not in the jump table). |
| **JT175 $16CC** IsValidName(p,len) [V] | Returns −1 if the first char has class bit 1 (name start) and all following chars have class bit 2 (name char). Otherwise 0. Called from CODE 14 (editor). |
| **JT167 $174A** ByteBoolToIntInPlace [V] | Type 4 → 2 in place, back-to-front so it can grow the same handle. |
| **JT173 $182A** ByteBoolToFloatInPlace [V] | 4 → 3 in place (`_C2X`). |
| **JT172 $191A** IntToFloatInPlace [V] | 2 → 3 in place (`_L2X`). |
| **JT171 $1A10** TextToCharMatrix(h) [V] | Splits a char vector at CR (0x0D) and pads the rows with blanks into a rank-2 matrix (rows = number of lines, cols = longest line). Used by ⍕, ⎕CR, ⎕NL. |
| **JT181 $1C26** ToPictureBitmap(&h) [V] | JT174, then retag the type as 14. |
| **JT174 $1C70** ToPackedBool(&h) [V] | 13 → no-op; 14 → retag as 13. Otherwise it creates a type-13 copy (columns = last dimension, set in A5-$1234 before calling JT78) and sets bits with JT85. Sources: int 0/1, float 0/1 within ⎕CT, byte-bool, or **PICT (type 12): OpenPort → SetPortBits(bitmap) → DrawPicture → ClosePort**. Else 12. |
| **JT177 $2088** PackedBoolToIntInPlace [V] | 13/14 → 2 in place (bits via JT79). |
| **JT169 $21B6** PackedBoolToFloatInPlace [V] | 13/14 → 3 in place. |

### CODE 17: structural primitives

Dispatch is verified in CODE 8: dyadic mixed functions go through JT93 (`$80520`), monadic ones through JT95 (`$80362`). Characters use the APL-font codes in `Converted/tools/aplmap.py`.

| Routine | Primitive | Behaviour |
|---|---|---|
| FUN_00110000 $0000 | dyadic `?` (Deal) **dead** [V] | Two integer scalars A≤B, B≥⎕IO. Uses ⎕RL (task+$154, through JT38/`_X2L`) and rejects duplicates. **Not reachable:** no jump-table entry and no in-segment caller. JT99 (the scalar dyadic dispatch in CODE 8) has no `?` case and returns 6, so `A?B` gives SYNTAX ERROR [I: the result as the user sees it]. |
| JT191 $02EE | `A⊥B` | returns **17** |
| JT195 $02FC | `A⊤B` | returns **17** |
| FUN_0011030a/$0318 | – | return 17. Unreferenced. |
| **JT185 $0326** | `A⌽B` rotate (last axis) [V] | A rank ≤1 (else 8) is converted to int. A is a scalar, or has length = product of all but the last dimension (else 9). Each row is rotated with a NewPtr temp and 3 BlockMoves. Boolean/picture sources are unpacked to byte-bool first and repacked afterwards. |
| **JT184 $083E** | `A⊖B` [V] | If rank(A) ≥2 → **17**; otherwise it **calls JT185, the last-axis rotate**. |
| **JT190 $0880** | `⍕B` [V] | Sets task output mode (task+$AC) to 6, which captures to a char-vector handle at task+$D0. Calls the formatter JT329, restores the mode, then JT171 → char matrix. |
| **JT192 $098E** | `⍳B` [V] | One element (else 12). Makes an integer vector ⎕IO…⎕IO+B−1. |
| JT182 $0AD6 | `⌹B` | returns **17** |
| **JT187 $0AE4** | `,B` ravel [V] | PICT → bitmap first. The result is rank 1. For a bitmap result it rebuilds the BitMap rect (1×N) and checks that rowBytes ≤ $7FFF (else 9). |
| **JT186 $0CB8** | `⌽B` reverse [V] | Reverses within each row (last axis), with boolean repacking. **Bug:** no rank-0 case: a scalar's data is read as its last-axis length ($0DFC), so `⌽5` swaps 5 elements in a 1-element block. A failed bitmap conversion exits through JT185's tail ($081E) with the type number as the error. |
| **JT189 $0F80** | `⊖B` [V] | A rank-2 bitmap uses FUN_0011127c (row swap = vertical flip; the manual's `FLIPOWL←⊖OWL`). Otherwise rank ≥2 → **17**. A vector is reversed. A scalar has the same problem as `⌽5` ($10EA). |
| FUN_0011127c $127C | bitmap flip [V] | Swaps BitMap rows using a temporary row buffer. |
| **JT183 $13C6** | `⍎B` [V] | Tokenizes with JT170. Stores begin/end pointers of the token string in task+$194/$190. Pushes an SI item with code **0xFFF9 (−7)** = "execute frame". |
| **JT194 $14F8** | `⍉B` [V] | Rank 0 → unchanged; rank 1 → N×1 matrix; rank 2 → transpose; **rank >2 → 17**. |
| **JT188 $1848** | `A⍉B` [V] | A must be a vector (8) with length = rank(B) (9). Rank(B) ≥3 → **17**. A=(⎕IO,⎕IO+1) → identity; A=(⎕IO+1,⎕IO) → JT194; anything else → 12. |
| **JT193 $19E8** | `⌻B` [V] | Boolean → picture variable (type 14): 13 is retagged; others go through JT181. PICT/type 14 are left unchanged. This matches the manual. |

### CODE 20: boolean scalar dyadics (kernels called from JT99 via `$80200–$80266`)

All of them take a 13-word descriptor `p[]` [V]:

* `p[0]` result type, which must be 13 or 14 (else 12).
* `p[1]`/`p[2]`/`p[3]`: result bitmap, bit index and stride.
* `p[4..7]`: left argument type, base, index and stride; `p[8..11]`: the same for the right argument.
* `p[12]`: element count.

Results are written with JT85. Inputs may be int, float (tested against 0/1 using ⎕CT, task+$142), byte-bool or bitmap; other values give 12.

| Routine | Char | Function |
|---|---|---|
| JT217 $0000 | ∧ (0xBC) | and [V] |
| JT216 $0B90 | ≤ (0xA2) | less-or-equal, tolerant for floats [V] |
| JT214 $13AE | ⍲ (0xE2) | nand [V] |
| JT218 $1F88 | ⍱ (0xE1) | nor [V] |
| JT219 $2B62 | ∨ (0xBB) | or [V] |
| JT215 $36F2 | ~ monadic | not [V]: makes a 13 (or 14 if the source was 12/14) bitmap. Bitmaps are complemented a long word at a time. |

### CODE 21: indexing and assignment

| Routine | Behaviour |
|---|---|
| **JT223 $0000** `A[I]` [V] | Item 0 = the array (bool/picture is unpacked to byte-bool first); item 1 = the index. The index is a type-6 rank-1 list built by `;` (length must be rank(A), else 8; a null element means an elided axis), or a single index for a vector. Every index is converted to int and checked against ⎕IO and the dimension (error 7). It builds a 20-byte per-axis descriptor array in a NewPtr block and copies elements with BlockMove. The result is repacked to type 13, or to 14 when the source was a picture and the result is rank 2. |
| **JT222 $0774** `name←V` [V] | Args: name pointer and length. A one-char name ⍞ (0xB2) goes to JT329 output; ⎕ (0xC2) goes to JT327. Lookup uses JT65 (10 = not found). If found: a **locked object (0x20) is silently ignored (returns 0)**; a function (type 8) → 6; a system id → JT94 hook. Assigning to the variable shown in the picture window (A5-$462) invalidates that window, or closes it if the new value is not a bitmap. If not found: the name length must be 1..255 (else **23**); it creates a type-0 object (JT78) and inserts it into the symbol table (JT84). Finally JT179 copies the value in and task flag +$198 |= 0x40 is set. |
| **JT221 $0A56** `name[I]←V` [V] | ⎕/⍞ → 7. It looks the name up and runs the JT94 hook. It unifies the value and target types using the CODE 16 converters (int↔float↔byte-bool↔bitmap; else 12). It checks the index like JT223 and that the value is a scalar or has a matching count (9). It writes with BlockMove, or with JT79/JT85 for bitmaps. It then refreshes the picture window if this variable is the one displayed, and calls the system-variable hook. |
| **JT225 $1882** `;` [V] | Builds or extends the index list. If item 1 is already a temporary type-6 vector, a deep copy of item 0 is appended to it. Otherwise a new 2-element type-6 vector (item 0, item 1) is created. |
| **JT224 $1A24** `→B` [V] | An empty B is a no-op. Otherwise it takes the first integer as the target line, writes it into the current SI item (A5-$1258, code word at A5-$1254) and sets task flag 0x80 (branch). If the target line object has +5 bit 3 set (⎕STOP), it returns **32** (⎕STOP point reached). **Bug:** it reads element N, which is line N−1, and doesn't range-check N. |
| **JT220 $1BDA** naked `→` [V] | Called from CODE 1 when the line is just `→`. It unwinds SI items and operand-stack entries back to the last suspended function frame. |
| FUN_00151cf4 / FUN_00151d02 | return 17. Unreferenced. |

### CODE 22: system functions (all reached through JT94, the system-id dispatch)

| Routine | Function | Behaviour |
|---|---|---|
| **JT232 $0000** CompileFunction(text, &fn, &errLine, &x) [V] | – | Accepts a char matrix (row width = cols) or a CR-separated vector. Details in §3.3. Errors: 6 (bad header), 3 (memory), or a JT170 error for a body line. Sets task flag 0x40. Also called from the editor (CODE 6 `$057E`). |
| **JT244 $0B66** | ⎕FX | Arg must be a char matrix (8 if rank ≠2, 12 if not char). JT232, then JT84 inserts the function into the global symbol table. Returns the name as a char vector. On error 4/5/6/22 it returns the **integer number of the failing line**. |
| JT242 $0D2E | ⎕NC | Returns 0 (undefined), 3 (type 8) or 2 (anything else). It **never returns 1 for labels**, though the manual says it should. Rank ≥2 → **17**. |
| JT229 $0E66 | `A ⎕EDIT B` | B (text) must be char of rank <2, else **17**. Calls the editor JT159, then `SetWTitle(FrontWindow, A)`. |
| JT231 $0F62 | ⎕DUMP (undocumented) | Resolves a name, or `1` = the global symbol table, and then **always returns 23**. The rest is dead code (`$1058`). |
| JT230 $1068 | ⎕MAC | Meant to JSR to the argument's first data byte, but takes the address from the never-loaded register A4, so it jumps to an arbitrary place; returns D0 as an integer scalar [V]. |
| JT234 $1146 | ⎕DL | Seconds (int/float/bool) ×60 + `Ticks` (`$016A`). Pushes an SI item with code **0xFFC4 (−60)** holding the wake-up tick, which the scheduler waits on. |
| JT235 $12AA | ⎕RESET | Pops the whole operand stack and SI stack; task flag +$198 &= ~4. |
| JT227 $12EC | `A ⎕STOP B` | B = function name. A locked function → **25**. Sets or clears line flag +5 bit 3 for each line in A. Returns a byte-bool vector of the lines that matched. **Bug:** it locks the name (A6−$14, $145C) but unlocks A6−$10 ($14A2), so the name stays locked; a VALUE ERROR still pops and pushes. |
| JT228 $1618 | `A ⎕TRACE B` | Same, using line flag +5 bit 5. |
| JT237 $1944 | ⎕LOCK | Sets +4 bit 5 (0x20). Returns a 1/0 byte-bool. Rank ≥2 → **17**. |
| JT241 $1A62 | ⎕HIDE | Sets +4 bit 4 (0x10). Returns 1/0. Rank ≥2 → **17**. |
| JT243 $1B80 | ⎕EX | Refuses objects with flag 0x08 (local/system) or a system id. Removes the object from the symbol table (JT77 via A5+$28A), then frees it (JT81). Rank ≥2 → **17**. |
| JT238 $1CFC | ⎕CR | The object must be type 8, not locked, not local (+5 bit 1) and not a system object. Output is captured (mode 6) through JT329, then JT171 → matrix. An invalid name gives a 0×0 matrix. |
| JT226 $1F62 | ⎕VR (**and ⎕DEF**) | Same as ⎕CR, but with A5-$122A = 1 (line-numbered listing) and the result stays a vector. |
| JT245 $21C4 | ⎕NL | B values must be 1..3 (else 12). It scans the local symbol tables of SI frames whose object has 0x40 set, then the global table (FUN_00162438). It skips hidden (0x10) and local (+5 bit 1) names. Classes: label = type 2 with flag 0x08 and no system id; variable = types 1–4; function = type 8. Result goes through JT171 to a matrix. |
| JT236/233/240/239 $263E–$266E | ⎕SVO/⎕SVC/⎕SVR/⎕SVQ | **Always 17** (no shared variables). |

### CODE 23: system-variable hooks (46 functions, all leaves called only by JT94)

The value of a system variable lives in its own named object. The "ref" hook updates or produces that value before it is read. The "assign" hook validates the new value and mirrors it into the task record. A hook that "returns 0" accepts the operation without doing anything; for read-only variables the object's lock flag does the work instead.

System ids come from CODE 43 (`move.w #id,$e(a4)` after each `JT78` with the name string at `$18EE…`). Odd id = reference, id+1 = assignment.

| id | Variable | Ref hook | Assign hook |
|---|---|---|---|
| 1/2 | ⎕IO | JT249 $0000 no-op | JT267 $0010: integer scalar 0..1 → task+$13E |
| 3/4 | ⎕TS | JT271 $00B2: `SecondsToDate(Time)` → 7 ints | JT286 no-op |
| 5/6 | ⎕CT | JT291 no-op | JT257 $012A: float scalar, range-checked against constants (0 and 1) → task+$142 (extended) |
| 7/8 | ⎕DM | JT288 no-op | JT251 no-op |
| 9/A | ⎕PP | JT263 no-op | JT279 $0206: **4..19** → task+$14C |
| B/C | ⎕UL | JT268 $02AC: ← A5-$868 (open workspace count) | JT283 no-op |
| D/E | ⎕WA | JT260 $02D8: ← `_FreeMem` | JT276 no-op |
| F/10 | ⎕SI | JT259 $0304: text from the SI items. Code −0x15 → "⍞", −7 → "⍎", −6 → "⎕", function frame → `name [line]` plus " *" when suspended, then CR | JT275 no-op |
| 11/12 | ⎕ | JT290 $04EA: pushes SI code 0xFFFA (evaluated-input request) | JT253 $055A: push, JT327 display, pop (decompile failed; read from the disassembly) |
| 13/14 | ⍞ | JT282 $05A6: pushes SI code 0xFFEB (character-input request) | JT256 $0602: JT329 output |
| 15/16 | ⎕ALX | JT247 no-op | JT274: must be a char vector |
| 17/18 | ⎕ELX | JT252 no-op | JT287: must be a char vector |
| 19/1A | ⎕LX | JT262 no-op | JT278: must be a char vector |
| 1B/1C | ⎕EN | JT289 no-op | JT255 no-op |
| 1D/1E | *(no name uses this id)* | JT250 no-op | JT270 $0748: integer 0..120 is validated but **not stored** (orphan; probably a removed page-length variable [I]) |
| 21/22 | ⎕LC | JT246 $07CE: line numbers of SI items with code >0 | JT258 no-op |
| 25/26 | ⎕PR | JT265 no-op | JT281: must be a char scalar |
| 27/28 | ⎕PW | JT269 no-op | JT284 $08E0: **0..120** → task+$150 |
| 29/2A | ⎕CLIPBOARD | JT248 $0B36: `GetScrap('PICT')`. A picture is drawn into a type-14 bitmap; otherwise the TE scrap (`$0AB4`/`$0AB0`) becomes a char vector | JT264 $0D8E: char → TE scrap (**always returns 12**, see §6); numeric/boolean matrix → bitmap → `OpenPicture/CopyBits` → PICT; type 12 is copied; then JT149 |
| 2B/2C | ⎕RL | JT261 $0982: task+$154 (extended) → long | JT277 $09CA: one integer → extended at task+$154 |
| 2D/2E | ⎕SF | JT254 no-op | JT273: must be a char vector |
| 31/32 | ⎕VERSION | JT272 $0AAC: `GetResource('APLi',0)` → 3 longs after its Pascal string | JT285 no-op |
| 43/44 | ⎕PICT | JT266 no-op | JT280 $1050: a 6-element integer vector → task+$16E..$178. Moves/sizes the picture window (A5-$502) |

Function-valued system names (type 8) dispatched by JT94 to other segments: ⎕CR 1F→JT238, ⎕FX 20→JT244, ⎕LOAD 23→JT324, ⎕XLOAD 24→JT323, ⎕NC 2F→JT242, ⎕VR/⎕DEF 30→JT226, ⎕EDIT 33→JT229, ⎕DUMP 34→JT231, ⎕MAC 35→JT230, id 36 → default (**17**), ⎕DL 37, ⎕RESET 38, ⎕STOP 39, ⎕TRACE 3A, ⎕LOCK 3B, ⎕HIDE 3C, ⎕EX 3D, ⎕NL 3E, ⎕SVO 3F, ⎕SVC 40, ⎕SVR 41, ⎕SVQ 42, ⎕PORTS 45/46→JT332/JT331.

⎕TT, ⎕NLT and ⎕AV get no system id: they are plain locked constants.

---

## 3. Data structures

### 3.1 Object (APL value) header [V: JT78 `$50334`, JT63 `$50ECC`, all segments]

```
+00 long   logical size in bytes = 0x10 + 4*rank + data bytes (the handle may be larger; JT88 grows it with 0x60 slack)
+04 byte   flags  bit7 0x80 TEMP (unnamed, owned by the stack; JT86 frees only these)
                  bit6 0x40 has sub-objects (function with a local symbol table, workspace)
                  bit5 0x20 LOCKED (⎕LOCK; labels; read-only system variables) - assignment silently ignored, ⎕STOP/⎕TRACE → 25
                  bit4 0x10 HIDDEN (⎕HIDE; set automatically when the name contains 0xEF ∆̲; system names)
                  bit3 0x08 local/system, "not expungeable" (labels, header locals, all system names) [I for the exact meaning]
                  bit2 0x04 function: has result   bit1 0x02 function: has right argument   bit0 0x01 function: has left argument
+05 byte   flags2 bit0 permanent system object; bit1 header local/argument name;
                  on function line objects: bit3 0x08 ⎕STOP, bit5 0x20 ⎕TRACE
+06 word   0
+08 long   handle to the name (C string), or 0 for a temporary
+0C byte   type (table below)
+0D byte   rank
+0E word   system-variable/function id (0 = ordinary object) → JT94 hook
+10 long[rank]  shape
+10+4*rank      data
```

Element size table at **A5-$45E** (16 bytes, indexed by type): `0,1,4,10,1,1,4,8,4,4,4,12,4,1,1,0` [V: A5World].

| Type | Size | Meaning | Evidence |
|---|---|---|---|
| 0 | 0 | undefined / empty slot (new name before its value is copied in) | JT222 |
| 1 | 1 | character | JT170, ⎕SF etc. |
| 2 | 4 | 32-bit integer | JT168 |
| 3 | 10 | SANE extended float | JT172/JT173, `_X2L` |
| 4 | 1 | boolean, one byte per element | JT178 (0/1 check) |
| 5 | 1 | tokenized code string (§3.4) | JT170; JT81 frees embedded `%h%` constants |
| 6 | 4 | nested array of element handles | JT180 recursion, JT225 index list |
| 7 | 8 | symbol table: 8-byte entries, object handle at +0 | JT78 type 9/8; FUN_00162438 walks with a stride of 8 |
| 8 | 4 | function. Count 0 = system function; otherwise [0] = local symbol table (type 7), [1] = header data, [1+k] = line k (type 5) | JT78, JT232, JT227 |
| 9 | 4 | workspace/task context, shape 3: [0] symbol table "$Wsy" (7), [1] SI stack "$WSI" (11), [2] operand stack "$Wos" (10) | JT78 `$50xxx` strings at `$52106` |
| 10 | 4 | operand stack (handles) | JT68/JT82 via task +$1C |
| 11 | 12 | SI/execution stack of 12-byte items | JT83/JT66 via task +$18 |
| 12 | 4 | QuickDraw PICT (data = PicHandle, rank 2; count = frame area) | JT63, JT174 DrawPicture |
| 13 | 1 | packed boolean, QuickDraw BitMap | JT174, JT79/JT85 |
| 14 | 1 | same as 13, but a "picture variable" (shown in the picture window) | JT193 ⌻, JT248 |

**Packed bitmap data (types 13/14)** [V: JT78 `case 0xd/0xe`, JT79, JT85, JT174] starts at `data = +0x10+4*rank`:

```
data+0  baseAddr (patched to data+0x0E, masked with Lo3Bytes $031A, just before QuickDraw use)
data+4  rowBytes = ((cols+15)/16)*2 & 0x7FFF   (cols > 0x7FFF → error 9)
data+6  bounds.top=0, +8 left=0, +A bottom=rows, +C right=cols
data+E  bits, row-major, MSB first (_BitTst/_BitSet/_BitClr)
```

The column count for a new bitmap is passed to JT78 in the global **A5-$1234**. Element count is `bottom*right` (JT63).

### 3.2 Symbol table and names [V/I]

* The global symbol table is element [0] of the task's type-9 object (`**task + 0x14`). Function-local tables are element [0] of the function object.
* JT65 looks a name up (returns 10 VALUE ERROR when it is absent). JT84 inserts and JT77 removes (all in CODE 5, not traced further).
* Labels are type-2 scalar objects holding the line number, flagged LOCKED|0x08 and inserted into the function's local table (JT232 `$0B…`).

### 3.3 Defined function (from JT232) [V]

* The header is scanned with the character-class table: names, `←` (0xD2) and `;`. Header names: result (sets +4 bit2), left argument (bit0), function name (stored in +8 via `PtrToHand`), right argument (bit1).
* Each local and argument is created as a type-1 placeholder named object, flagged +5 bit1 and +4 bit3, and inserted into the local table.
* Element [1] is a handle built with `PtrAndHand` that holds the header name references [I].
* Each body line is scanned for `name:` labels, then tokenized with JT170. The resulting handle is appended with JT62, which increments shape[0].
* Line k is element k+1 (JT227 uses `(k+2)*4 + 0x10`), so shape[0] = lines + 2.

### 3.4 Token string (type 5), produced by JT170 [V]

* Input bytes first pass through the translation table **A5-$24E**, which maps alternate keys (0x5E→⍳ 0xE9, 0xA0→`~`, 0x82→⍝ 0xC7, …).
* Classes come from the 256-word table **A5-$44E**:
  * 0x01 name start, 0x02 name char, 0x04/0x08 numeric start/char;
  * 0x80 blank, 0x10/0x20/0x40 function classes (0x40 = scalar function), 0x4000 brackets/parentheses, 0x1000 ∘.
* Output rules:
  * A leading `name:` is copied through as a label. A later `:` → error 5.
  * Names → `&` name `&`.
  * Numbers → optional `@` pad, then `%` + 4-byte handle (from FUN_00101278) + `%`.
  * Quoted strings (with `''` escapes) → `@`?`%` + handle&$7FFFFF + `%`. The `@` pad is emitted when the current length is even, so the handle ends up word-aligned after the 0x14-byte header.
  * Comments → 0xC7 text 0xC7.
  * Other symbols → copied as one byte.
  * Blanks are dropped.
  * Bracket and parenthesis depth must balance (else 6). A character not in any class → 22.
* The executor in CODE 1 walks this string byte by byte. Its current item lives in A5-$1258.

### 3.5 12-byte SI/execution item [V: JT83/JT76/JT66, JT290, JT234, JT224, JT259]

```
+0 long  handle (function object, token string, or value)
+4 word  code: >0 = line number of a function frame; 0 = function frame header;
         -6 (FFFA) ⎕ input, -7 (FFF9) ⍎ frame, -0x15 (FFEB) ⍞ input, -0x16/-0x17/-0x1E (seen in CODE 1),
         -60 (FFC4) ⎕DL delay
+6 long  aux (⎕DL: wake tick; frame: a long that is negative when the function is suspended (⎕SI shows *))
+A byte  operand-stack depth at entry (JT220 pops back to it)   +B byte  flag
```

JT83/JT76 call JT158 on task+$12E when code > −10 [V]. That is probably a ⎕SI/⎕LC display refresh [I].

### 3.6 Task record (0x19A bytes, base A5-$ED0 + i·0x19A) [V offsets / I meaning]

| Off | Meaning |
|---|---|
| +000 | handle to the type-9 workspace object (+$14 symbol table, +$18 SI stack, +$1C operand stack) |
| +0AC | output mode (6 = capture to the char vector at +0D0) [V: JT190/JT238] |
| +0D0 | capture handle |
| +12E | handle passed to JT158 by the SI push/pop |
| +13E | ⎕IO (long) |
| +142 | ⎕CT (extended) |
| +14C | ⎕PP |
| +150 | ⎕PW |
| +154 | ⎕RL (extended) |
| +16E..+179 | ⎕PICT: 6 words (window top, left, height, width, 2 more) |
| +17E | operand stack depth (word) |
| +17F | byte saved into the ⍎ item |
| +180 | SI depth (word) |
| +182 | 12-byte pending item (⍎) |
| +190 | end of the token string being executed |
| +194 | current pointer into the token string |
| +198 | flags: 0x80 branch pending (→), 0x40 set by assignment/⎕FX (workspace changed [I]), 0x04 cleared by ⎕RESET/⎕ input/naked → [I] |

---

## 4. Globals

| A5 off | Proposed name | Meaning | Evidence |
|---|---|---|---|
| -$1258 | gCurItem | current 12-byte execution item (handle) | JT290, JT224, CODE 1 |
| -$1254 | gCurItemCode | its code word / line | JT224 |
| -$1252 | gCurItemAux | its long field | JT224/JT220 |
| -$124E | gCurItemDepth | its depth byte | JT220 |
| -$1248 | gLastAssigned | result handle of JT179 | JT179 |
| -$1234 | gNewBitmapCols | column count for a new bitmap (JT78) / temporary count | JT78, JT174, JT187, JT215 |
| -$122A | gPrintPortOrVRFlag (also the printer port) | 1 while ⎕VR is formatting | JT226 |
| -$11DA | gClipPict | PICT handle from/for the clipboard | JT248/JT264 |
| -$11D6 | gClipKind | 0 unknown, 1 text, 2 picture | JT248/JT264 |
| -$ED2 | gCurTask | current task index | all |
| -$ED0 | gTasks[4] | task records, 0x19A each | all |
| -$868 | gOpenWSCount | ⎕UL value | JT268 |
| -$502 | gPictWindow | picture WindowPtr | JT222, JT280, JT81 |
| -$4EE | gPictInvalRect | rect invalidated on update | JT222/JT221 |
| -$462 | gPictShownObj | object shown in the picture window | JT222, JT221, JT81 |
| -$45E | gTypeElemSize[16] | element size per type | JT63, JT78 |
| -$44E | gCharClass[256] (words) | character-class bits | JT170, JT232, JT175 |
| -$24E | gCharXlate[256] | input key normalisation | JT170 |

---

## 5. Proposed function names

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $100000 | JT180 | ObjDeepCopy | high | copy non-temporary object, recursive for nested; 7–12 → 17 |
| $100170 | JT179 | ObjCopyIntoVar | high | copy value into a (new) variable handle, keeping name/id/flags |
| $10036C | FUN_0010036c | RequireTypeChar | medium | unreferenced: type 1 ? 0 : 17 |
| $10039E | JT168 | ObjToInteger | high | convert to type-2 copy |
| $1006BC | JT176 | ObjToFloatInPlace | high | convert to type 3 |
| $100754 | JT178 | ObjToByteBool | high | convert to type-4 copy |
| $100AB0 | JT170 | TokenizeLine | high | char vector → type-5 token string |
| $101278 | FUN_00101278 | ParseNumericLiteral | high | number vector literal → int/float/bool, push |
| $10156E–$10169A | FUN_… | RequireType6…RequireType12 | medium | unreferenced type-check stubs → 17 |
| $1016CC | JT175 | IsValidAPLName | high | name syntax test |
| $10174A | JT167 | ByteBoolToIntInPlace | high | |
| $10182A | JT173 | ByteBoolToFloatInPlace | high | |
| $10191A | JT172 | IntToFloatInPlace | high | |
| $101A10 | JT171 | TextToCharMatrix | high | split at CR, pad into a matrix |
| $101C26 | JT181 | ObjToPictureBitmap | high | → type 14 |
| $101C70 | JT174 | ObjToPackedBool | high | → type 13 (also renders PICT) |
| $102088 | JT177 | PackedBoolToIntInPlace | high | |
| $1021B6 | JT169 | PackedBoolToFloatInPlace | high | |
| $110000 | FUN_00110000 | PrimDyadicDeal_Dead | high | unreachable A?B |
| $1102EE | JT191 | PrimDecode_NA | high | ⊥ → 17 |
| $1102FC | JT195 | PrimEncode_NA | high | ⊤ → 17 |
| $11030A/$110318 | FUN_… | StubNotAvailable1/2 | medium | → 17, unreferenced |
| $110326 | JT185 | PrimDyadicRotate | high | A⌽B |
| $11083E | JT184 | PrimDyadicRotateFirst | high | A⊖B (forwards to last-axis rotate) |
| $110880 | JT190 | PrimMonadicFormat | high | ⍕B |
| $11098E | JT192 | PrimMonadicIota | high | ⍳B |
| $110AD6 | JT182 | PrimDomino_NA | high | ⌹ → 17 |
| $110AE4 | JT187 | PrimRavel | high | ,B |
| $110CB8 | JT186 | PrimReverse | high | ⌽B |
| $110F80 | JT189 | PrimReverseFirst | high | ⊖B |
| $11127C | FUN_0011127c | BitmapFlipVertical | high | row swap |
| $1113C6 | JT183 | PrimExecute | high | ⍎B |
| $1114F8 | JT194 | PrimMonadicTranspose | high | ⍉B |
| $111848 | JT188 | PrimDyadicTranspose | high | A⍉B |
| $1119E8 | JT193 | PrimToPicture | high | ⌻B |
| $140000 | JT217 | ScalarAnd | high | ∧ kernel |
| $140B90 | JT216 | ScalarLessEq | high | ≤ kernel |
| $1413AE | JT214 | ScalarNand | high | ⍲ |
| $141F88 | JT218 | ScalarNor | high | ⍱ |
| $142B62 | JT219 | ScalarOr | high | ∨ |
| $1436F2 | JT215 | PrimMonadicNot | high | ~B |
| $150000 | JT223 | PrimIndex | high | A[I] |
| $150774 | JT222 | AssignName | high | N←V |
| $150A56 | JT221 | AssignIndexed | high | N[I]←V |
| $151882 | JT225 | BuildIndexList_Dead | high | dyadic `;`; unreachable (the line scanner treats `;` as a marker; CollectIndexList builds lists) |
| $151A24 | JT224 | PrimBranch | high | →B |
| $151BDA | JT220 | NakedBranchUnwind | medium | bare → |
| $151CF4/$151D02 | FUN_… | StubNotAvailable3/4 | medium | → 17, unreferenced |
| $160000 | JT232 | CompileFunctionText | high | ⎕FX/editor compiler |
| $160B66 | JT244 | SysFX | high | ⎕FX |
| $160D2E | JT242 | SysNC | high | ⎕NC |
| $160E66 | JT229 | SysEdit | high | ⎕EDIT |
| $160F62 | JT231 | SysDump_Stub | medium | ⎕DUMP → 23 |
| $161068 | JT230 | SysMac | high | ⎕MAC |
| $161146 | JT234 | SysDL | high | ⎕DL |
| $1612AA | JT235 | SysReset | high | ⎕RESET |
| $1612EC | JT227 | SysStop | high | ⎕STOP |
| $161618 | JT228 | SysTrace | high | ⎕TRACE |
| $161944 | JT237 | SysLock | high | ⎕LOCK |
| $161A62 | JT241 | SysHide | high | ⎕HIDE |
| $161B80 | JT243 | SysEX | high | ⎕EX |
| $161CFC | JT238 | SysCR | high | ⎕CR |
| $161F62 | JT226 | SysVR | high | ⎕VR (also ⎕DEF) |
| $1621C4 | JT245 | SysNL | high | ⎕NL |
| $162438 | FUN_00162438 | NLCollectFromSymtab | high | ⎕NL helper |
| $16263E | JT236 | SysSVO_NA | high | → 17 |
| $16264E | JT233 | SysSVC_NA | high | → 17 |
| $16265E | JT240 | SysSVR_NA | high | → 17 |
| $16266E | JT239 | SysSVQ_NA | high | → 17 |
| CODE 23 | JT249/267, 271/286, 291/257, 288/251, 263/279, 268/283, 260/276, 259/275, 290/253, 282/256, 247/274, 252/287, 262/278, 289/255, 250/270, 246/258, 265/281, 269/284, 261/277, 254/273, 272/285, 248/264, 266/280 | SV_<Name>_Ref / SV_<Name>_Set (e.g. SV_IO_Ref, SV_IO_Set, SV_TS_Ref, SV_Clipboard_Set, SV_PICT_Set, SV_Unused1D_Set) | high | one pair per row of the §2 CODE 23 table |

---

## 6. Free-version restrictions and notable findings

**Error 17 sites** [V, offsets of `moveq #$11,d0`]:

* **CODE 16:**
  * `$0126` JT180: copying types 7–12.
  * `$0A58` JT178: nested → byte-bool.
  * `$039A`, `$159C`–`$16C8`: unreferenced RequireType stubs.
* **CODE 17:**
  * `$02F6` ⊥, `$0304` ⊤, `$0ADE` ⌹.
  * `$0876` A⊖B with rank(A) ≥2.
  * `$107E` ⊖B on a non-bitmap of rank ≥2.
  * `$15D4` ⍉B with rank >2.
  * `$18D6` A⍉B with rank ≥3.
  * `$0312`/`$0320`: unreferenced stubs.
* **CODE 21:** `$1CFC`/`$1D0A`, unreferenced stubs.
* **CODE 22:**
  * `$0D6E` ⎕NC, `$0ED2` ⎕EDIT, `$1984` ⎕LOCK, `$1AA2` ⎕HIDE, `$1BC0` ⎕EX: matrix (rank ≥2) arguments.
  * `$2648/$2658/$2668/$2678` ⎕SVO/⎕SVC/⎕SVR/⎕SVQ: always (shared variables are absent).
* **CODE 8 JT94 default (outside my segments):** system id 0x36 or ids >0x46.
* **CODE 20 and CODE 23:** none.

**Other findings:**

* **Dead Deal [V]:** `A?B` is fully implemented at `$110000` but unreferenced. JT99 has no `?` case, so it ends in error 6 [I: user-visible result]. The manual documents Deal.
* **⎕VERSION [V]:** `APLi` resource 0 holds `MacAPL ©1987 Leptonic Systems Co.` followed by longs 2, 11, **31415**, so ⎕VERSION = `2 11 31415`. The "serial number" is the digits of π, a generic value. No serial check or copy protection appears in these segments.
* **⎕MAC [V]:** meant to call the argument bytes directly, but the address comes from register A4, which is never loaded (`$1610A8`), so it jumps to an arbitrary address. See ANALYSIS.md.
* **⎕DUMP [V]:** undocumented. It resolves its argument, then always returns 23; the dump body was removed.
* **⎕DEF [V]:** shares system id 0x30 with ⎕VR (CODE 43 `$01C2` and `$14B4`), so it behaves exactly like ⎕VR.
* **⎕CLIPBOARD←'text' [V]:** after setting `TEScrpHandle`/`TEScrpLength` it always returns 12 (`$0FDC`). This is probably a bug: assigning text to the clipboard would report DOMAIN ERROR.
* **A⊖B [V]:** checks only that A has rank ≤1, then calls the last-axis rotate JT185, so `1⊖M` rotates each row instead of the columns (rechecked: $083E).
* **≤ on characters [V]:** JT216's type-1 branch computes `==` for a single element with no loop, which looks like a copy-paste bug.
* **Deviations from the manual [V]:**
  * ⎕PP accepts 4..19 (the manual says 3..19).
  * ⎕PW accepts 0..120 (the manual says 12..255).
  * ⎕RL has no range check.
  * ⎕NC never returns 1 for labels: it returns only 0 (VALUE ERROR from the lookup, or an invalid name), 3 (function) or 2 (anything else), and leaks its result on other lookup errors.
  * Assigning to a locked object is silently ignored, not error 25.
* **Orphan system id 0x1D/0x1E:** JT250/JT270 validate 0..120 but nothing uses the id.
* **Picture support:** PICT/bitmap integration (types 12/13/14, the picture window and repainting after indexed assignment) runs through the conversion layer in CODE 16 and the assignment code in CODE 21.

---

## 7. Open questions

1. The exact layout of function element [1] (header names), and the second long of the 8-byte symbol-table entry (hash, link or value?). Needs CODE 5 JT65/JT84/JT77.
2. The meaning of object flag 0x08: it is set on locals, labels and system names. Is it "not saved / not expungeable"?
3. ~~JT224 tests element `[N]` where JT227 uses `[N+1]`~~: an off-by-one. InterpStep's own stop test (element `code+1`, `$1225A`) is skipped for branched-to lines, so `→N` checks line N−1's stop bit, and N is not range-checked first (ANALYSIS.md §9).
4. Task flags +$198: 0x40 is `TF_MODIFIED`, 0x04 `TF_LINE_PENDING`; 0x01 and 0x02 are never used, and 0x08 is only cleared (`NewWorkspaceTask` `$50A9E`).
5. SI codes −0x16, −0x17, −0x1E (used in CODE 1) and the scheduler's handling of 0xFFC4.
6. Whether a user-visible path leads to type 12 objects (workspace load?), since clipboard reads produce type 14.
7. The ⎕CT range constants at `$17124A`: the lower bound is 0, but whether the test is `0≤ct<1` was not fully decoded from the SANE compare sequence.
