# C2_prims: CODE 26–32, 34–42 (APL primitive kernels)

Tags: **[V]** = verified (I read the C and/or the listing at the address given). **[I]** = inferred (likely, but not fully traced).

## 1. Overview

None of these segments is a "large structural" routine in the style of ⍉ or ⌽. They hold three kinds of code:

1. **Scalar dyadic element kernels** (CODE 27, 29, 30, 31, 32, 34, 35, 36). Dispatcher JT99 (CODE 8 $0000) picks one by the primitive's character code. Driver JT97 (CODE 8 $0680) calls it with D0 pointing to a 0x34-byte "kernel parameter block" (layout in §3). Each kernel is a three-level switch on result type, left type and right type. Each (type, type) pair has its own strided loop. The types are int32 (2), extended float (3) and bit-boolean (0xD/0xE).
   - CODE 27: `+` (JT300)
   - CODE 29: `○` (JT303)
   - CODE 30: `÷` (JT304)
   - CODE 31: `×` (JT305)
   - CODE 32: `-` (JT306)
   - CODE 34: `≥` (JT309)
   - CODE 35: `>` (JT310)
   - CODE 36: `<` (JT311)
   - Not in this group: CODE 33 holds `=`/`≠` (JT307/JT308). The kernels for `⌈ ⌊ ⍟ | ! * ≤ ∧ ∨ ⍲ ⍱` are JT196–JT219, also elsewhere. **[V]** (CODE 8 $0000, JT99 table.)
2. **Operators** (CODE 26): the inner product `f.g` (JT299) and the outer product `∘.g` (JT298). JT96 (CODE 8 $0BA2) dispatches to them. **[V]**
3. **Mixed (structural) functions**, dispatched by JT93 (CODE 8 $0520) on the APL font byte. JT93 handles a character when bit 0x40 is clear in the class table at A5-$44E.
   - CODE 28: `↑` (JT301, byte 0xB4) and `↓` (JT302, 0xAC)
   - CODE 38: `∊` (JT314, 0xAB)
   - CODE 39: `/` compress (JT316, 0x2F) and `\` expand (JT315, 0x5C)
   - CODE 40: `,` (JT318, 0x2C) and `⍪` (JT317, 0xF8), both through one routine
   - CODE 41: dyadic `⍳` index-of (JT319, byte 0xE9)
   - CODE 42: dyadic `⍴` (JT321, 0xA8)
   - **[V]** for all of the above.
   - Monadic routines reached through JT95 (CODE 8 $0362): CODE 37 holds `⍒` (JT312, 0xED) and `⍋` (JT313, 0xEE). CODE 42 also holds monadic `⍴` (JT320, A5+$A22 for byte 0xA8). **[V]**

There are **no nested arrays**: no enclose/disclose, and no ⍷, ⌹, ⍎ or ⍕ in this group. Array type 6 is an array of handles. Several routines refuse it with **error 17**: ↑ ($28:$03DA), ∊ ($38:$07B0) and JT178 "convert to byte" (CODE 16). So an enclosed/nested type seems to exist in the data model but is disabled in this version. **[I]**

Implementation style:
- Everything works through handles: HLock, compute pointers, loop, HUnlock.
- Results are built with JT78 (allocate array), pushed with JT68, and the arguments are popped with JT72.
- Boolean bit arrays are QuickDraw BitMaps. Several routines use QuickDraw directly: EraseRect for the take fill, CopyBits for boolean matrix catenation, DrawPicture to convert a PICT to bits.
- Long loops over bits call JT28 (SetCursor to the watch cursor) first.

Ghidra function sizes in `profile.tsv` are badly truncated (for example JT301 is "192" but really runs $0000–$072B), while the `.c` files contain the full bodies. CODE 29 really is 5096 bytes. Its circle-function body FUN_001d0800 runs $0800–$13E8, not 56 bytes.

## 2. Per segment

### CODE 26: operators `f.g` and `∘.g`
The operator context is a long at A5-$1252, read as bytes:
- +2 (0x7FEDB0): right operand g
- +3 (0x7FEDB1): left operand f
- 0x7FEDB2: the operator character

JT96 calls JT298 when the operator character is '.' and f = 0xC6 (∘), and JT299 otherwise. **[V]** (CODE 8 $0BA2, CODE 26 $0084–$00A8.)

**JT298 `∘.g` (outer product), $05E4. [V]**
1. Selects the kernel g with JT99.
2. Allocates the result: rank = ρρA + ρρB, dims = (⍴A),(⍴B), count = (×/⍴A)×(×/⍴B).
3. Calls the g kernel once per element of A. Left step = 0 (that A element is repeated). Right is the whole of B, step 1. The result index advances by ×/⍴B each time.
4. Errors from the kernel free the result.

**JT299 `f.g` (inner product), $0000. [V]**
- **Both ranks ≤1:** calls `JT97(g)` (the scalar driver, which forms A g B and pushes it). It then masks A5-$1252 down to f (`andi.l #$ff,-$1252(a5)` at $00A0) and calls JT296 (reduce, CODE 25). That is f/A g B.
- **Otherwise, two error-17 checks:**
  - $00C6: either rank is 0 (scalar with a matrix).
  - $00E2: either rank > 2.
  - So inner products of rank-3 or higher arrays, or of a scalar with a matrix, are "Not available".
- **Then the length check:** if the last axis of A ≠ the first axis of B, it returns 9 (LENGTH ERROR).
- **The main loop:**
  - JT99 runs once for g (result type tg). It then runs twice for f, so that the type of f(acc, tg) reaches a fixpoint.
  - The result has dims (¯1↓⍴A),(1↓⍴B). A one-element temporary holds g's result.
  - The loop is i × j × k. For each k, the g kernel computes temp ← A[i;k] g B[k;j]. When k = 0, JT297 copies temp into the result cell (converting its type). For later k, the f kernel computes cell ← cell f temp.
  - **Confirmed [V]:** this accumulates left to right, ((t0 f t1) f t2)…. f's parameter block has `dst = leftData =` the result cell and `rightData =` the g temporary ($0522), so the cell is f's left argument. APL reduces right to left, so `1 2 3-.×1 1 1` gives ¯4 instead of 2, and `÷.×` is wrong too. With an inner length of 0 the k loop never runs and the result cells are never written ($04E8).

### CODE 27: `+` (JT300). [V]
Result type 2 (int) when neither argument is float, 3 otherwise (from JT99). The int+int path is `*r = *l + *r` with **no overflow check** ($001E…). Mixed paths:
- bool: fetched with JT79
- int → extended: _L2X
- the addition itself: SANE FOADD

### CODE 28: `↑` take (JT301 $0000) and `↓` drop (JT302 $072C)
**JT301, take. [V]**
1. The left argument (stack item 0) must have rank ≤1 (else 8). If the right argument has more than one element, the left length must equal its rank (else 8).
2. The left is coerced to int (JT168).
3. Result dims = |left|. The result is filled by type:

   | Type | Fill |
   |---|---|
   | char | blank |
   | int | 0 |
   | float | the 0.0 constant at $0C44 |
   | type 4 | 0 |
   | bit-boolean | EraseRect on the result BitMap |
   | **type 6** | **error 17** ($03DA) |
   | anything else | 12 |

4. The start offset is the sum over axes of stride×(dim+take) for negative takes. A negative offset means overtake (the destination is skipped); a positive one skips source.
5. Copying is row by row: BlockMove for byte-sized types, JT79/JT85 bit copy for bit-booleans.

**[I] possible bug:** only the last axis's over/under-take is applied between rows ($05FC loop), so overtake on a middle axis of a rank-3 array would misplace rows.

**JT302, drop. [V]**
- The left must have rank ≤1, and its length must equal the right's rank (else 8). There is no scalar extension of the left.
- Result dim = max(0, rdim − |l|).
- **Bug, confirmed [V]:** at $0A08–$0A34 the start offset is Σ stride×(l<=0 ? l : 0) (`ble` at $0A16). The counts are not negated anywhere earlier, so the offset is negative for negative drops and 0 for positive ones. The per-row source skip at $0A9A–$0AC2 is resultDim[r-2]×elsize, not |l[last]|×elsize. So `2↓1 2 3 4 5` gives `1 2 3`, `¯2↓1 2 3 4 5` starts copying two elements before the data, and only `0↓` is right. Not run.

### CODE 29: dyadic `○` (JT303 $0000, FUN_001d0800 $0800). [V]
- The JT303 type matrix converts each pair to (selector:long, x:extended). An extended left argument goes through _X2L.
- FUN_001d0800(resultptr, sel, x):
  1. Calls JT20(-33, 1). **[I]** This sets the SANE environment or halt mask.
  2. Adds 7 to sel and does a range check: outside −7…7 returns DOMAIN (12) ($139C–$13A4).
  3. Jumps through a 15-entry switch table at $13B0.
- The cases match the standard circle functions. Seen in Ghidra:
  - 0: √(1−x²)
  - 1: sin (JT40)
  - 2: cos (JT8)
  - 3: tan (JT32)
  - 4: √(1+x²)
  - 5, 6: sinh/cosh via JT26 (**[I]** exp)
  - The negative selectors use other CODE 1 math helpers JT3, JT21, JT30, JT36, JT37.
- Constants 0.5 and 0.25 are at $13D4/$13DE.

### CODE 30: `÷` (JT304). [V]
- The result is always float.
- Paths that exist: int÷int, int÷float, float÷{int, float, bool} and bool÷{float, bool} (bool÷bool uses LDIVS).
- **Missing:** int÷bool and bool÷int return DOMAIN ERROR. See the dispatch at $03CC (left int: right must be 2/3) and $0534 (left bool: right 3/D/E only). For example `2÷(1=1)` gives a DOMAIN ERROR.
- The kernel has no explicit divide-by-zero check. It relies on SANE (FODIV); for bool÷bool it relies on LDIVS. **[I]** for the user-visible result.

### CODE 31: `×` (JT305). [V]
- JT99 forces result type 3 (float) for ×. So int×int is done in extended float, and the result-type-2 branch ($001E) is dead template code.
- **Bug, confirmed [V]:** inside the float-result branch, the bool×bool path ($072C) has a word-wise fast path (`*r = *a & *b` over the BitMap words, $07F6 `and.w`). It runs when the left BitMap covers the whole count and all offsets are 0 and steps are 1. It writes bitmap words into a 10-byte-per-element float buffer.

### CODE 32: `-` (JT306). [V]
Same template as `+`. Computes left − right (item 0 − item 1). Int−int has no overflow check.

### CODE 34 / 35 / 36: `≥` (JT309), `>` (JT310), `<` (JT311): type-specialised copies of one template. [V]
These three are essentially one source with a different comparison operator. Sizes are 1628/1626/1620; the listings are 703/703/702 lines.
- **Result:** must be bit-boolean (else 12). Bits are set with JT85.
- **⎕CT:** each loads the task's ⎕CT (task record +$142, 10 bytes) at $0018.
- **Mixed int/float:** absolute (not relative) tolerance:
  - `≥`: FOSUB of ⎕CT
  - `>`: FOADD of ⎕CT
  - `<`: FOADD of ⎕CT
  - then FOCPX (SANE compare)
- **bool/bool:** a whole-bitmap fast path, then a per-bit loop under the watch cursor:
  - ≥ `~(r & ~l)` (CODE 34 $…, C line 325)
  - > `l & ~r`
  - < `r & ~l`
- **Bug, [V]:** the char/char branch ($0088–$00C0 in each) compares **one element only, with no loop**.
  - CODE 34 (`≥`) and CODE 35 (`>`) use `seq` (equality) instead of the real comparison.
  - CODE 36 uses `scs` (unsigned <).
  - The `=` kernel in CODE 33 has the same branch with a loop ($009C). So the char branch was copied from the `=` template and left unfinished. Effects: `'b'>'a'` gives 0, and in `'ab'<'bc'` only the first bit is written.

### CODE 37: `⍒` (JT312 $0000) and `⍋` (JT313 $0360). [V]
- The argument must be a vector (rank ≠1 gives 8).
- Algorithm:
  1. Builds the index vector 0…n−1 (int).
  2. Sorts it with **bubble sort**, repeating passes until nothing swaps. It is stable, since it swaps only on strict inequality.
  3. Adds ⎕IO (task +$13E) to every index.
- Comparisons by type:
  - char: unsigned byte
  - int: int32
  - float: SANE compare
  - type 4: signed byte
  - bit-booleans and anything else: DOMAIN ERROR. For example `⍋1 0 1=1 1 0` fails.
- The only difference between the two is the operand order of the comparison.

### CODE 38: dyadic `∊` (JT314). [V]
- The result has the left's shape, type 4 (one byte per element, 0/1).
- Linear search of the whole right argument for each left element, with early exit.
- Type pairs supported: char/char and {int, float, byte}×{int, float, byte}. Floats are compared exactly (FOCMP with no ⎕CT).
- Bit-boolean and char/number pairs return 12.
- **Left type 6 returns error 17** ($07B0).

### CODE 39: `/` compress (JT316 $0000) and `\` expand (JT315 $04AC). [V]
**Compress:**
- The left must have rank ≤1, and the right rank 0 gives 8.
- The left goes through JT178 (to bytes). That rejects ints other than 0/1 (DOMAIN), so **there is no replicate**.
- A 1-element left is extended. Otherwise its length must equal the last dim (else 9).
- Result last dim = +/mask. Elements are copied one at a time with BlockMove; the mask pointer wraps every row.
- Bit-boolean data is converted to bytes and back (JT174/JT181).

**Expand:**
- The mask must have rank ≤1, and its sum must equal the right's last dim (else 9).
- Fill is 0, blank, or 0.0 (the constant at $08FE). **Bug [V]:** the float zero is stored at A6−$54 ($07A6) but the fill is copied from A6−$58 ($0832), so a float fill is 4 uninitialized bytes and 6 zero bytes: `1 0 1\1.5 2.5` has a garbage middle element.
- Data must be type 1–4. Bit-booleans give 12.

`$08F0` is an orphan stub, `link; moveq #$11,d0; unlk; rts`, with no references: a dead "not available" entry. **[V]** (no JT entry, no caller.)

### CODE 40: `,` (JT318 → FUN_00280024(−1)) and `⍪` (JT317 → FUN_00280024(0)). [V]
- The axis is fixed: last for `,`, first for `⍪`. There is no `[k]` axis support here.
- **Type unification:**
  - char only with char (else 12)
  - int+float → float (JT176)
  - int+byte → int (JT168)
  - bool+int: first try converting the int to bool (JT174); if that fails with 12, convert the bool to int
  - byte+bool → byte
  - bool+bool → FUN_00280c5c, then a byte fallback
- **Shapes:**
  - a scalar with an array: the axis length goes up by 1
  - ranks equal, or differing by 1: if they differ, **the lower-rank argument must be a vector, else error 17** ($09B4, $0A26). So vector-to-matrix catenation works, but matrix-to-rank-3 is "Not available".
  - non-axis dims must match (else 9)
- **Copy:** per leading cell, BlockMove the left chunk, then the right chunk.

**FUN_00280c5c** catenates bool+bool **matrices** with QuickDraw:
- It opens a port, then CopyBits the left and an OffsetRect'd right into a new BitMap.
- It returns 17 at $105C if either argument is not rank 2. That 17 is internal: the caller treats any non-zero value as "fall back to byte conversion". So it is never shown to the user.

### CODE 41: dyadic `⍳` index-of (JT319, font byte 0xE9). [V]
- The left must have rank ≤1.
- The result is int with the right's shape.
- Linear search for each right element. The result is ⎕IO + position, or ⎕IO + n when the element is not found.
- Types: char/char and {int, float, byte} pairs. Floats are compared exactly (FOCMP selector 8). Other pairs give 12.

### CODE 42: dyadic `⍴` (JT321 $0000) and monadic `⍴` (JT320 $0472). [V]
**JT321, reshape:**
- The shape argument must have rank ≤1. Shape types:
  - int: negative gives 12
  - byte or bit-boolean: allowed
  - **float: error 17** ($02A2). So `(6÷2)⍴1` is "Not available", because ÷ always yields float.
- A bit-boolean right argument is first converted to bytes, then converted back after the copy (JT174, or JT181 for rank 2).
- The result data is sized with JT88. It is filled by repeated BlockMove chunks of min(count, ×/shape) elements.
- **Bugs, [V]:**
  - The loop `while (remaining>0) {BlockMove(chunk); remaining -= chunk}` ($03AC–$03D2) has **no guard for an empty right argument**. With chunk = 0 it loops forever, so `3⍴⍳0` hangs.
  - **[I]** The last pass copies a whole chunk even when fewer elements remain. It can write past the result data unless JT88 left slack (JT88 keeps the handle when it already fits, with about $60 bytes of slack logic).

**JT320, monadic ⍴:**
- Creates an int vector of length = rank and copies the dims in.
- The code writes the rank into dims[0] and the dims from +$14. **[I]** JT78 is called with the rank as count.

## 3. Data structures

**Array block** (handle → block). Evidence: JT78 (CODE 5 $0334), JT63, JT81.
| Off | Size | Meaning |
|---|---|---|
| +0 | long | total block size = 0x10 + 4·rank + data |
| +4 | byte | flags. 0x80 = temporary or unnamed (JT86 disposes it on pop). 0x40 = owns sub-arrays (types 8, 9). 0x10 = name contains byte 0xEF. |
| +8 | long | handle to the name string (0 if none) |
| +C | byte | type |
| +D | byte | rank |
| +E | word | 0 |
| +10 | 4·rank | dims |
| +10+4r | … | data |

**Element size table** at A5-$45E (0x7FFBA2), indexed by type: `00 01 04 0A 01 01 04 08 04 04 04 0C 04 01 01 00`. Type meanings:

| Type | Meaning | Evidence |
|---|---|---|
| 1 | char (1 byte) | |
| 2 | int32 | |
| 3 | SANE extended (10 bytes) | |
| 4 | byte (0/1 booleans from ∊, or small ints; signed) | |
| 5 | function text | JT81 scans it for '%' references |
| 6 | **array of handles** (sub-arrays disposed per element) | refused with 17 by ↑ ∊ JT178. **[I]** nested/enclosed, disabled |
| 7, 8, 9, 10, 11 | system objects | JT78 makes sub-arrays. Type 9 has three sub-arrays with names `$Wsy`, `$WSI`, `$Wos` |
| 12 | PICT handle | JT63 counts by the picture frame area; JT174 runs DrawPicture into bits |
| 13 | bit-boolean (QuickDraw BitMap) | |
| 14 | bit-boolean shown as a bitmap/picture | JT181 converts rank-2 results to 14 |

**Bit-boolean layout** (types 13/14). Evidence: JT78 case 0xD; JT79/JT85; CODE 28 $0436 sets the baseAddr.
- +10+4r: BitMap.baseAddr. It is set at use time to point at +1E+4r.
- +14+4r: rowBytes = ((cols+15)/16)·2.
- +16/+18: bounds.top and bounds.left = 0.
- +1A: bottom = rows = count/cols.
- +1C: right = cols = the last dim, passed in A5-$1234. JT78 returns 9 if cols > 0x7FFF.
- +1E+4r: the bits.
- Bit i is at row i/cols, column i%cols.

**Scalar-kernel parameter block** (0x34 bytes, pointer in D0; built in JT97, CODE 8 $0A80):
| Off | Field |
|---|---|
| +00 | result type |
| +04 | result data |
| +08 | result index |
| +0C | result step |
| +10 | left type |
| +14 | left data |
| +18 | left index |
| +1C | left step (0 = scalar extension) |
| +20 | right type |
| +24 | right data |
| +28 | right index |
| +2C | right step |
| +30 | count |

The index is an element index, so pointers are data + index·elsize; bit-booleans use JT79/JT85 with the index. JT298/JT299 build two or three of these blocks to chain kernels.

**Interpreter stack:** `JT64(&h, n)` fetches item n counted from the top. **Item 0 is the left argument and item 1 the right.** **[V]** In `-`, the result is item0 − item1 (CODE 32 C line 73; JT97 places item 0 at +14). The result is pushed with JT68; each argument is popped and freed with JT72.

**Task record** (base A5-$ED0 + i·$19A):
| Offset | Meaning | Evidence |
|---|---|---|
| +$000 | handle → (+$1C → stack handle) | JT64/JT68 |
| +$13E | ⎕IO (long) | CODE 37, CODE 41 |
| +$142 | ⎕CT (extended, 10 bytes) | CODE 34/35/36 $0018 |
| +$17E | stack depth counter (word) | JT68/JT82 |

## 4. Globals

| A5 offset | Proposed name | Meaning | Evidence |
|---|---|---|---|
| -$1252 (long; bytes at 0x7FEDB0, 0x7FEDB1) | gOperandFns | byte +2 = right operand g, byte +3 = left operand f | CODE 26 $0084/$00A0; JT96 |
| -$124E (0x7FEDB2) | gOperatorChar | operator: '.', '/', '\' | JT96, JT98 |
| -$1234 (0x7FEDCC) | gNewArrayCols | last-axis length used by JT78 for BitMap width; also scratch | every JT78 caller |
| -$45E (0x7FFBA2) | gTypeElemSize[16] | element size per type | memory dump |
| -$44E (0x7FFBB2) | gAplCharClass[256] (words) | bit 0x40 = scalar dyadic function (`! * + - < = > ? \| ~ ≤ ≥ ≠ ⌈ ÷ ⌊ ⍟ ∨ ∧ ○ × ⍱ ⍲`) | JT93 and a memory dump |
| -$ED0 / -$ED2 | (known) task array / current task | used for ⎕IO, ⎕CT | |

## 5. Proposed function names

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $1A0000 | JT299 | OpInnerProduct | high | f.g |
| $1A05E4 | JT298 | OpOuterProduct | high | ∘.g |
| $1B0000 | JT300 | ScalarKernelAdd | high | + |
| $1C0000 | JT301 | PrimDyadicTake | high | ↑ |
| $1C072C | JT302 | PrimDyadicDrop | high | ↓ |
| $1D0000 | JT303 | ScalarKernelCircle | high | ○ type driver |
| $1D0800 | FUN_001d0800 | CircleFunctionEval | high | sel○x switch |
| $1E0000 | JT304 | ScalarKernelDivide | high | ÷ |
| $1F0000 | JT305 | ScalarKernelMultiply | high | × |
| $200000 | JT306 | ScalarKernelSubtract | high | - |
| $220000 | JT309 | ScalarKernelGreaterEq | high | ≥ |
| $230000 | JT310 | ScalarKernelGreater | high | > |
| $240000 | JT311 | ScalarKernelLess | high | < |
| $250000 | JT312 | PrimGradeDown | high | ⍒ |
| $250360 | JT313 | PrimGradeUp | high | ⍋ |
| $260000 | JT314 | PrimMembership | high | dyadic ∊ |
| $270000 | JT316 | PrimCompress | high | / |
| $2704AC | JT315 | PrimExpand | high | \ |
| $2708F0 | FUN_002708f0 | StubNotAvailable | medium | dead, returns 17 |
| $280000 | JT318 | PrimCatenate | high | , |
| $280012 | JT317 | PrimCatenateFirst | high | ⍪ |
| $280024 | FUN_00280024 | CatenateAlongAxis | high | worker (axis −1 = last) |
| $280C5C | FUN_00280c5c | CatenateBitMatrices | high | CopyBits path |
| $290000 | JT319 | PrimIndexOf | high | dyadic ⍳ |
| $2A0000 | JT321 | PrimReshape | high | dyadic ⍴ |
| $2A0472 | JT320 | PrimShape | high | monadic ⍴ |

Helpers outside the group, as I used them:
- CODE 8: JT93 DispatchMixedDyadic, JT95 DispatchMonadic, JT96 DispatchDotOperator, JT97 ApplyScalarDyadic, JT98 DispatchReduceScan, JT99 SelectScalarKernel.
- CODE 5: JT63 ArrayElementCount, JT64 GetStackItem, JT68 PushResult, JT72 PopAndFreeArg, JT78 NewArray(&h, name, type, rank, count), JT79 GetBit, JT81 DisposeArray, JT82 PopStack, JT85 SetBit, JT86 DisposeIfTemp, JT88 ResizeArrayData.
- CODE 16: JT168 CoerceToInt, JT174 CoerceToBits, JT176 CoerceToFloat, JT178 CoerceToBytes, JT181 CoerceToBitmap14.
- CODE 1: JT28 ShowWatchCursor.
- CODE 25: JT296 Reduce, JT295 Scan, JT297 CopyScalarConvert **[I]**.

## 6. Free-version restrictions and other notable findings

**Code 17 sites in this group:**
| Site | Condition | User-visible? |
|---|---|---|
| CODE 26 $00C6 | inner product, one argument is a scalar and the other has rank ≥2 | yes |
| CODE 26 $00E2 | inner product, either rank > 2 | yes |
| CODE 28 $03DA | ↑ on a type-6 (handle/nested) array | yes |
| CODE 38 $07B0 | ∊ with a type-6 left argument | yes |
| CODE 39 $08F8 | orphan stub returning 17 | no (unreachable) |
| CODE 40 $09B4, $0A26 | `,`/`⍪` where ranks differ by 1 and the lower rank is not a vector | yes |
| CODE 40 $105C | bitmap catenation fast path, not rank 2 | no (internal fallback) |
| CODE 42 $02A2 | ⍴ with a float shape argument | yes |

JT178 (CODE 16) also returns 17 for type 6. That affects the compress/expand left argument. All of these codes are plain `moveq #$11` / `move.l #$11` constants. I found no serial or copy-protection logic in these segments.

**Other findings:**
- `+` and `-` on ints overflow silently, with no promotion to float. `×` and `÷` always compute in float. [V]
- `÷` lacks the int/bool and bool/int pairs, so they give DOMAIN ERROR. [V]
- `×` bool·bool fast path writes bitmap words into a float result. [V, as code-reading]
- `≥` `>` `<` on characters compare only the first element, and `≥` `>` test equality. [V]
- `↓` drops from the wrong end, and `¯n↓` reads before the data (see §2). [V]
- `f.g` folds left to right (see CODE 26). [V]
- `↑` over-take of bitmaps opens a GrafPort at A6−$100…−$95, below its `link -$94` frame, so the QuickDraw calls at $03BA–$03D0 push onto the port while it is in use. [V]
- `\` fills floats with garbage (see Expand). [V]
- More leaks and unchecked errors in these segments (compress, rotate, ⍳, grade, index) are listed in `ANALYSIS.md` §9 under "More from the locals pass".
- `↑` multi-axis overtake looks wrong. [I]
- `⍴` with an empty right argument loops forever, and the final chunk can overrun. [V / I]
- Tolerant comparison is absolute (x ± ⎕CT), not relative. ∊ and dyadic ⍳ ignore ⎕CT completely. [V]
- Grade is O(n²) bubble sort and rejects bit-booleans. [V]
- Compress has no replicate. Catenate has no axis argument. [V]
- Dyadic `?` and `~` have the scalar class bit set, but JT99 has no entry for them, so it returns 6 (SYNTAX ERROR). This suggests deal and without are absent. [I: I did not check whether another path catches them first.]

## 7. Open questions
- Which parameter block goes in D0 for each kernel call in JT299 (the accumulation order)?
- Is the drop offset really inverted? This needs a run or emulation.
- How much slack JT88 leaves, to judge the reshape overrun.
- Byte 0xE9 is not in `aplmap.py`. From its behaviour it is dyadic ⍳ (and JT95 maps it to JT192, probably monadic ⍳). It is not clear why 0x5E is also listed as ⍳ in `aplmap.py`.
- ~~Type 6 vs type 10~~: 6 is a nested array of handles, 10 the value stack; 9 is the workspace root, not a window.
- The precise mapping of the negative circle selectors to the CODE 1 helpers JT3, JT21, JT30, JT36, JT37.
