# C1_math: CODE 18, 19, 25, 33 (scalar arithmetic, comparison, reduce/scan)

Notation:
- **[V]** means verified: I read the code.
- **[I]** means inferred: likely, but not fully traced.

Addresses are `CODE n $offset` (segment offsets as in `disasm/CODE_0nn.s`). Ghidra addresses are `$n0000 + offset`.

## 1. Overview

These four segments hold the element kernels of the APL scalar functions. They do not parse, format or allocate. The dispatch is in CODE 8, which is not in this group but is required to understand it, so it is summarized here.

**Dyadic dispatch: CODE 8 JT99 ($0000)** [V]
- JT99 takes the APL-font byte of the function and selects a kernel via `lea JTn(a5)`. It stores the kernel pointer into the caller's slot and computes the **result type** from the two argument types.
- Kernels use one calling convention: D0 points to a 0x34-byte "scalar-op descriptor" (layout in §3). The kernel loops `count` times over strided operands. Each operand is a long index into its data, never a pointer. The kernel returns an error code (0 or 12 = Domain Error).

**Monadic dispatch: CODE 8 JT95 ($0362)** [V]
- JT95 maps the function byte to a monadic routine and calls it directly.
- Monadic routines pop their argument array (CODE 5 JT64), allocate the result (JT78), loop, free the argument (JT72) and push the result (JT68).

**Operators: CODE 8 JT98 ($0B4C)** [V]
- JT98 dispatches on the operator byte at A5-$124E:
  - `/` goes to CODE 25 JT296 (reduce).
  - `\` goes to CODE 25 JT295 (scan).
  - Anything else returns error 6.
- JT96 ($0BA2) handles `.`: the outer product (∘.f → CODE 26 JT298) and the inner product (CODE 26 JT299).

**Arithmetic model** [V]
- All floating-point work is SANE 80-bit extended (10 bytes), through `_Pack4` (FP68K) and `_Pack5` (Elems68K).
- The CODE 1 wrapper JTs used here are:

| JT | CODE 1 offset | SANE op | Meaning |
|---|---|---|---|
| JT2 | $077C | FP68K $14 | FORTI, round to integer |
| JT11 | $0784 | FP68K $16 | FOTTI, truncate to integer |
| JT26 | $0794 | FP68K $0F | FOABS |
| JT35 | $075C | FP68K $12 | FOSQRT |
| JT24 | $08DA | Elems $00 | FOLNX, ln |
| JT21 | $0904 | Elems $08 | FOEXPX |
| JT40 / JT8 / JT32 / JT3 | | Elems $18 / $1A / $1C / $1E | sin / cos / tan / atan |
| JT7 | $0976 | Elems $8010 | FOXPWRI, x^integer |
| JT31 | $0958 | Elems $8012 | FOXPWRY, x^y |
| JT38 | $0944 | Elems $20 | **FORANDX**, the SANE random-number generator |
| JT13 | $09CE | constant | +INF |
| JT33 | $09E0 | constant | π (`4000 C90F DAA2 2168 C235`) |

**Integer arithmetic** [V]
- Integer kernels use 32-bit `LMULS` and `LDIVS`/`LMODS` from CODE 1. One routine at $016E returns the quotient in D1 and the remainder in D0.
- **No integer-overflow detection exists in any kernel of this group.**
  - The result type is chosen statically by CODE 8 from the argument types. For example, `!` is always int and `*` is always float; for `+ - ⌈ ⌊ |`, the result is int unless either argument is float.
  - These kernels never promote int to float on overflow.
  - Whether `+ - ×` in CODE 27/31/32 do so is outside this group, but note that × is forced to float by the dispatcher (see the table below).

**Out of scope here** [V]
- Formatting (⍕, ⎕PP) and number parsing are not in these segments. ⍕ is CODE 17 JT190; ⎕PP is handled elsewhere.
- Dyadic ○ is CODE 29 JT303, not in this group. Only monadic ○ (π×) is here.
- Deal (A?B) is CODE 17 (it uses FORANDX at CODE 17 $0206).

### Dyadic dispatch table (CODE 8 JT99, switch at $02B0) [V]

| APL byte | Fn | Kernel | Segment | Result type set by JT99 |
|---|---|---|---|---|
| $21 | A!B binomial | JT200 | **CODE 18** $003E | 2 (int), always |
| $2A | A*B power | JT201 | **CODE 18** $33BE | 3 (float) |
| $2B | + | JT300 | CODE 27 | int, or float if either arg is float |
| $2D | − | JT306 | CODE 32 | int, or float if either arg is float |
| $3C | < | JT311 | CODE 36 | bool (0xD), or 0xE if either arg is a picture |
| $3D | = | JT307 | **CODE 33** $0000 | bool / picture |
| $3E | > | JT310 | CODE 35 | bool |
| $7C | A\|B residue | JT199 | **CODE 18** $24AE | bool, int or float (see below) |
| $A2 | ≤ | JT216 | CODE 20 | bool |
| $A4 | ≥ | JT309 | CODE 34 | bool |
| $A5 | ≠ | JT308 | **CODE 33** $0922 | bool |
| $A7 | ⌈ max | JT196 | **CODE 18** $1436 | 0xE / 0xD / 3 / 2 |
| $AD | ÷ | JT304 | CODE 30 | 3 |
| $B6 | ⌊ min | JT197 | **CODE 18** $1C72 | 0xE / 0xD / 3 / 2 |
| $B8 | A⍟B log | JT198 | **CODE 18** $0A2C | 3 |
| $BB / $BC | ∨ / ∧ | JT219 / JT217 | CODE 20 | bool |
| $BF | A○B | JT303 | CODE 29 | 3 |
| $D0 | × | JT305 | CODE 31 | **3 (float), always** |
| $E1 / $E2 | ⍱ / ⍲ | JT218 / JT214 | CODE 20 | bool |

Result-type rules in JT99 [V]:
- For `⌈ ⌊ |` (loc_0106):
  - If one arg is type 0xE and the other is 0xD (or both are 0xE), the result is 0xE.
  - If both are 0xD, the result is 0xD.
  - If either is 3, the result is 3.
  - Otherwise the result is 2.
- Before the comparison, JT99 maps 0xE to 0xD for its local tests ($0014–$0044).
- loc_0346 finally looks up an element size from the byte table at A5-$45E, indexed by result type.

### Monadic dispatch table (CODE 8 JT95, switch at $044E): entries in this group [V]

| APL byte | Fn | Routine | Address |
|---|---|---|---|
| $21 | !B factorial | JT204 | CODE 19 $0B24 |
| $2A | *B exp | JT207 | CODE 19 $0814 |
| $2B | +B identity / picture→boolean | JT209 | CODE 19 $1050 |
| $2D | −B negate | JT206 | CODE 19 $10E0 |
| $3F | ?B roll | JT208 | CODE 19 $198C |
| $7C | \|B magnitude | JT211 | CODE 19 $0000 |
| $A7 | ⌈B ceiling | JT203 | CODE 19 $0250 |
| $AD | ÷B reciprocal | JT212 | CODE 19 $172C |
| $B6 | ⌊B floor | JT205 | CODE 19 $0D9A |
| $B8 | ⍟B ln | JT213 | CODE 19 $0504 |
| $BF | ○B π times | JT210 | CODE 19 $1450 |
| $D0 | ×B signum | JT202 | CODE 19 $1AEC |

Other JT95 entries, outside this group [V]: `,` JT187, `~` JT215, `⍴` JT320, `⌹` JT182, `⍎` JT183, `⊖` JT189, `⍉` JT194, `⍕` JT190, and others.

## 2. Per segment

### CODE 18: dyadic `! * | ⌈ ⌊ ⍟` kernels (6 JT entries, 14770 bytes)

All kernels share one shape [V]:
- Load `count = desc+$30`.
- `switch(desc+0)` on the result type, then `switch(desc+$10)` on the left type, then `switch(desc+$20)` on the right type. The leaf is a typed loop.
- Each leaf loop advances its pointers by `stride*elemsize` (4 for int, 10 for float).
- For boolean or picture operands, the leaf keeps a running *bit index* and reads with CODE 5 JT79 (`BitTst`). Boolean results are written with CODE 5 JT85.
- Any type combination that is not handled returns 12 (Domain Error).

Many tiny `FUN_` objects (`FUN_0012030c`, `FUN_00120338`, `FUN_001209ea`, …) are **switch-case tails that Ghidra split off**. They are not real functions (§5).

- **sub_0000 / `FUN_00120000`** [V]: integer factorial, `r=1; while(n>1) r*=n--;` using LMULS. It returns 1 for n ≤ 1, including negative n.

- **JT200 ($003E), dyadic `A!B` binomial, integer only** [V]
  - Only result type 2 is accepted (loc_0A1A). Any other result type gives Domain Error.
  - The kernel computes `IntFact(B) / (IntFact(B−A) * IntFact(A))` with 32-bit LMULS and LDIVS.
  - For float operands, it first rounds with `_X2L` and range-tests against `n ± k`, where **k = `_X2L(⎕CT)`** (task+$142, loaded at $0048–$0060). k is therefore 0, so the test is an exact integer test; a non-integer gives Domain Error.
  - **Bugs** [V, from code; not run]:
    - No overflow check. 13! already exceeds 2³¹, so `A!B` is wrong for B ≥ 13. For example, `13!13` computes 13!/(0!·13!) with wrapped 32-bit values.
    - Gamma and beta are not implemented for non-integers.
    - Negative or A>B cases depend on IntFact(n≤1)=1 and integer division. For example, `5!3` = 6/(1·120) = 0, which is correct only by accident.

- **JT198 ($0A2C), dyadic `A⍟B` logarithm** [V]
  - Converts both arguments to extended (`_L2X`, or reads float or bit). Then `res = ln(B) / ln(A)`, using JT24 twice and then FODIV.
  - There is no domain check. Negative or zero arguments and A=1 produce SANE NaN or ∞ silently [I: SANE default, no halts].
  - Result is always float.

- **JT196 ($1436) ⌈ maximum / JT197 ($1C72) ⌊ minimum** [V structure]
  - The two are identical apart from the comparison sense: int/int uses `cmp`; float uses FOCPX.
  - For boolean or picture result types (0xD/0xE, switches at $1C0A/$1C2A), the kernel combines bits with JT79 and JT85. Maximum acts as OR and minimum as AND [I].
  - No ⎕CT is used. These kernels never access task+$142.

- **JT199 ($24AE), `A|B` residue** [V]
  - **Int/int**:
    - If A=0, the result is B.
    - Otherwise `r = B rem A` (LMODS, so it takes the sign of B). If r is non-zero and has the wrong sign for A, then `r += A`. The result has the sign of A, which is standard APL.
  - **Float**:
    - If A=0, the result is B.
    - Otherwise `r = FOREM(B, A)`. This is the IEEE remainder, rounded to nearest, so |r| ≤ |A|/2.
    - Then if A > 0 and r < 0, or A < 0 and r > 0 (comparing against the constant 0.0 at CODE 18 $39A8), `r += A`.
  - **No comparison tolerance is applied** [V: no task+$142 access]. As a result, `1|0.3×10` can return ≈1 rather than 0 for inexact values [I].
  - A boolean A, read with JT79, is handled with the int formulas.

- **JT201 ($33BE), `A*B` power** [V]
  - Result is always float.
  - If the right argument is int, the kernel calls JT7 = Elems **FOXPWRI**. JT7 reads the exponent at `$10(a7)`, but the caller pushed a 32-bit long (`move.l (a0),-(a7)` at $346A). FOXPWRI therefore receives only the **low 16 bits** of the exponent [V for the stack layout; effect I].
    - **Bug:** integer exponents with |B| ≥ 32768 are taken modulo 2¹⁶ as a signed 16-bit value. For example, `2*65536` gives `2*0` = 1.
  - If the right argument is float, the kernel uses JT31 = **FOXPWRY**.
  - A boolean right argument is read with JT79.

### CODE 19: monadic scalar functions (12 JT entries, 7598 bytes)

Common prologue [V]:
- `JT64(&h,0)` pops the argument handle, then the handle is locked (HLock).
- `JT63(h)` gives the element count. Type, rank and data are read from the header.
- `JT78(&res, 0, resType, rank, count)` allocates the result. The shape longs are then copied over, and the routine ends with `JT72` (drop the argument) and `JT68` (push the result).

Per-function behavior:

- **JT211 \|B magnitude** [V]
  - int: `x<0 ? -x : x`, with no −2³¹ check.
  - float: JT26 FOABS.
  - Types 4, $C, $D, $E: the argument is returned unchanged.
  - Any other type gives Domain Error.

- **JT203 ⌈B ceiling** (uses ⎕CT) [V]
  - Pre-computes `1−⎕CT`.
  - For float x:
    - If x ≥ 0: `FOTTI(x + (1−⎕CT))`.
    - If x < 0: `FOTTI(x + ⎕CT)`.
  - The value is stored as int with `_X2L` and no range check. Large values such as `⌈1E20` overflow silently [I].
  - Types 2, 4, $C, $D, $E: the argument is returned unchanged.

- **JT205 ⌊B floor** (uses ⎕CT) [V]
  - If x ≥ 0: `FOTTI(x + ⎕CT)`.
  - If x < 0: `FOTTI(x − (1−⎕CT))`.
  - Result is int. Other behavior is the same as ⌈.
  - The tolerance is **absolute** (not relative to |x|).

- **JT204 !B factorial** [V]
  - First calls CODE 16 JT168, which converts the argument to integer. **If JT168 returns 12 (non-integer), JT204 returns 17, "Not available in this version of MacAPL".** The gamma function is not present, although the manual promises it.
  - B < 1 gives Domain Error. **`!0` is therefore a Domain Error** (it should be 1) [V].
  - B ≤ 12: integer product, converted to extended.
  - B > 12: start from the extended constant 479001600 (12!) at CODE 19 $1D90, then FOMUL by 13…B.
  - Result is always float.

- **JT206 −B negate** [V]
  - int: `0−x`, with no overflow check.
  - float: `0.0 − x` (constant 0.0 at $1D9A, FOSUB).
  - Other types are handled separately [V for int and float].

- **JT207 *B exp** [V]
  - Converts int, float or type 4 (via `_C2X`) to extended, then applies JT21 FOEXPX.
  - Result is float.
  - Types: 2, 3, 4, otherwise Domain Error.

- **JT213 ⍟B ln** [V]
  - Same structure, using JT24 FOLNX. There is no domain check, so `⍟0` gives −∞ and `⍟¯1` gives NaN [I].

- **JT210 ○B π times** [V]
  - float, int, or type 4: multiplied by JT33 π.
  - Types $D/$E: each bit is read with JT79 and gives π or 0.0.

- **JT212 ÷B reciprocal** [V]
  - int and float: `1.0/x` (constant 1.0 at $1DA4, FODIV). There is no zero check, so ÷0 is +∞ [I].
  - **Bug** [V]: for types 4, $C, $D and $E (case loc_18C4), every element is set to 1.0 regardless of its value. For example, `÷(1 2=1 3)` gives `1 1` instead of `1 ∞`.

- **JT202 ×B signum** [V]
  - int: 1, 0 or −1 (`ble`/`bne`).
  - float: `_X2B` test for zero, then FOCPX against 0.
  - Result is int.
  - Types 4, $C, $D, $E: the argument is returned unchanged.

- **JT209 +B identity** [V]
  - For types 4, $C and $E, calls CODE 16 JT174, which converts to a plain array. This is the documented "+picture → boolean matrix".
  - Other types are returned unchanged.

- **JT208 ?B roll** [V]
  - JT168 converts to integer, then CODE 16 JT180 runs (probably makes a private copy).
  - For each element n:
    - n < 0: Domain Error.
    - n = 0: the element is left as 0.
    - Otherwise: `r = _X2L(FORANDX(&task.seed))` and `elem = ((r−1) mod n) + ⎕IO`.
  - ⎕IO is read as a long at task+$13E. The seed is the extended value at **task+$154**.
  - **Generator:** SANE `RandomX` is the Lehmer / Park–Miller generator `seed ← (7⁵·seed) mod (2³¹−1)`, with constant 16807 [I: documented SANE behavior].
  - ⎕RL reads this seed back through CODE 23 JT261 ($0982), as `_X2L(task+$154)`. Deal (A?B) in CODE 17 $01EC uses the same `RandomX(task+$154)` and `((r−1) mod n)+base` formula [V].
  - Small modulo bias, plus correlation, because `(r−1) mod n` is used [I].

- Small helpers [V]:
  - `FUN_00131750`, `FUN_001317a0`, `FUN_001318f6`, `FUN_00131902`, `FUN_0013190e` and `FUN_00131932` are case tails of JT212.
  - The constant pool at $1D90–$1DAD holds 12! (extended), 0.0 and 1.0.

### CODE 25: reduce and scan (3 JT entries, 3294 bytes)

- **JT296 ($035E) `f/B` reduce along the last axis** [V structure]
  - Pops B and computes the axis length `n = shape[rank−1]` and the number of vectors `count/n`.
    - Scalar B: 1 vector of length 0 with rank 0.
    - Empty B: special-cased.
  - Calls **CODE 8 JT99** with the function byte from A5-$1252. This returns the dyadic kernel pointer (-$8A(a6)) and the result type in a local scalar-op descriptor (-$86).
  - Allocates the result with rank−1.
  - For each vector:
    - Copy the last element into the accumulator with JT297 (type-converting copy).
    - Then call the kernel n−1 times, walking right to left: `acc ← B[i] f acc`. Each call sets the descriptor's left index to i and the right and result operands to the accumulator slot.
  - The kernel's segment is unloaded at the end.
  - No identity elements were found for empty reductions; they need confirmation [I].

- **JT295 ($0000) `f\B` scan** [V structure / I complexity]
  - Same setup. The result has the same shape. A5-$1234 is set to the axis length (or 1).
  - For every prefix length k, the code re-folds the prefix right to left by calling the kernel k−1 times, after a JT297 copy for k=1. The algorithm is **O(n²)** in kernel calls. That is semantically correct for non-associative functions such as `-\`.

- **JT297 ($065C) CopyScalarConvert** [V]
  - Copies one element from the descriptor's left operand to its result slot, converting from the left type to the result type:
    - int to int, byte to int, float to float, bit to int, int to float.
    - **float to int** is allowed only if `|x − _X2L(x)| ≤ ⎕CT` (absolute ⎕CT from task+$142). Otherwise it is a Domain Error.
    - to boolean: the value must be 0 or 1.
  - Uses `_NEGX`, FOSUB, FOCPX and JT85.
  - `FUN_001907c2`…`FUN_00190ca6` are its switch-case tails.

### CODE 33: `=` and `≠` (2 JT entries, 4698 bytes)

- **JT307 ($0000) A=B** [V]
  - The result must be 0xD or 0xE, otherwise Domain Error.
  - Copies ⎕CT (task+$142..$14B, extended) to -$36(a6).
  - Cases by left and right type:
    - **char (1) vs char:** byte compare. **char vs anything else:** Domain Error, as documented.
    - **int vs int:** exact `cmp.l`.
    - **int vs float:** `(B+⎕CT) > A && (B−⎕CT) < A` (FOADD/FOSUB, then FOCPX).
    - **float vs float:** `|A−B| < ⎕CT` (FOSUB, JT26 FOABS, FOCPX `scs`).
    - **numeric vs bit:** exact FOCMP of `_L2X(bit)` against the value.
    - **bit vs bit, fast path:** used if all indices are 0, all strides are 1 and `bounds.bottom*bounds.right == count` (fields `$A`/`$C` of the bitmap header). It then XNORs 16-bit words directly (`eor.w`/`not.w`, $07AA–$0822).
    - **bit vs bit, slow path:** shows the watch cursor (CODE 1 JT28 = `SetCursor(*GetCursor(watchCursor))`) and compares bit by bit with JT79 and JT85.
  - **⎕CT is an absolute tolerance** (|a−b| < ⎕CT), not the relative tolerance (|a−b| ≤ ⎕CT×max(|a|,|b|)) used by IBM APL2 and the ISO standard [V]. Large numbers that differ only in the last bit compare unequal, and tiny distinct numbers compare equal.

- **JT308 ($0922) A≠B** [V structure]
  - Mirror of JT307 with the same case tree and the same tolerance arithmetic. It uses `sne` instead of `seq` and inverted carry tests.
  - The fast bitmap path uses `eor.w` without `not.w` ($1146).

- `FUN_0021031a`, `FUN_00210324`, `FUN_002105de`, `FUN_002105e8`, `FUN_002108ca`, `FUN_002108d4`, `FUN_002108fc`, `FUN_00210900`, `FUN_0021090a` and `FUN_0021091c` are case tails of JT307. The `FUN_00210c44`…`FUN_00211254` group are the same for JT308.

## 3. Data structures

**Scalar-op descriptor** (passed in D0 to every dyadic kernel; built by CODE 8 around $0A40–$0AC0 and by CODE 25 at -$86/-$8A) [V]:

| Off | Field |
|---|---|
| +$00 | result type (2 int, 3 float, $D bool, $E picture) |
| +$04 | result data base (for bool or picture: pointer to the bitmap header) |
| +$08 | result element index (bit index for bool) |
| +$0C | result stride, in elements |
| +$10 | left type |
| +$14 | left data base |
| +$18 | left element index |
| +$1C | left stride (0 for a scalar extension) |
| +$20 | right type |
| +$24 | right data base |
| +$28 | right element index |
| +$2C | right stride |
| +$30 | element count |

**Array header** (in a Handle; all routines in CODE 19 and 25) [V]:

| Off | Field |
|---|---|
| +$0C | byte: element type |
| +$0D | byte: rank |
| +$10 | `rank` longs: shape |
| +$10+4·rank | data |

**Element types** [V for the codes that appear; I for meanings]:

| Code | Meaning | Element size (A5-$45E table) |
|---|---|---|
| 1 | character | 1 byte |
| 2 | 32-bit integer | 4 |
| 3 | SANE extended float | 10 |
| 4 | 1-byte integer. Converted with `_C2X`; treated as non-negative by \| and ×, so probably unsigned [I]. | 1 |
| $C | unknown compact numeric form. Normalized by JT174 like 4 and $E; ×, \|, ⌈ and ⌊ return it unchanged. | 4 |
| $D | boolean | 1 (bit-packed) |
| $E | picture variable: boolean with picture display, as the manual says | 1 (bit-packed) |

Full size table: `00 01 04 0A 01 01 04 08 04 04 04 0C 04 01 01 00` for types 0–15 (types 5–11 are not seen here).

**Boolean / picture data** is a QuickDraw **BitMap** record followed by the bits [V, from CODE 5 JT79 $101C and the JT307 fast path]:
- +0 baseAddr
- +4 rowBytes (word)
- +6 bounds: top, left, bottom (+$A), right (+$C)
- +$E the bit rows

JT79(bm, i) reads bit `i mod right` of row `i div right` with `_BitTst`. JT85(bm, i, v) writes that bit.

**Task record fields** (task = A5-$ED0 + idx·$19A, idx at A5-$ED2) [V]:

| Off | Size | Meaning | Evidence |
|---|---|---|---|
| +$13E | long | ⎕IO | added to roll results (CODE 19 $1A3A) |
| +$142 | 10 | ⎕CT, extended | read by ⌈ ⌊ = ≠ and JT297; `X2L` of it in JT200 |
| +$154 | 10 | ⎕RL seed, extended (FORANDX state) | CODE 19 $1A88, CODE 17 $01FE, CODE 23 JT261 |

## 4. Globals

| A5 offset | Proposed name | Meaning | Evidence |
|---|---|---|---|
| -$ED0 | `gTasks` | task array base | `lea -$ed0(a5)` in every ⎕CT/⎕IO/⎕RL access |
| -$ED2 | `gCurTask` | current task index (word) | `muls #$19a` |
| -$1252 | `gOperandFn` | function byte for an operator (the f in f/, f\, f.g) | CODE 25 $00F4 passes it to JT99; CODE 8 JT96 tests it for $C6 (∘) |
| -$124E | `gOperatorChar` | operator byte (`/ \ .`) | CODE 8 JT98 / JT96 |
| -$1234 | `gScanAxisLen` | axis length (or 1) stored by scan | CODE 25 $0114 / $012E [I purpose] |
| -$45E | `gTypeElemSize[16]` | byte table: element size per type | CODE 8 loc_0346; values from A5World |
| -$44E | `gCharClass[256]` (words) | char property table; bit $40 checked in JT93 | CODE 8 $0532 (not mine) |

## 5. Proposed function names

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| $120000 | FUN_00120000 | `IntFactorial` | high | 32-bit n!, returns 1 for n≤1 |
| $12003E | JT200 | `DyBinomialInt` | high | A!B, integer only |
| $120A2C | JT198 | `DyLogarithm` | high | A⍟B = ln B / ln A |
| $121436 | JT196 | `DyMaximum` | high | A⌈B |
| $121C72 | JT197 | `DyMinimum` | high | A⌊B |
| $1224AE | JT199 | `DyResidue` | high | A\|B |
| $1233BE | JT201 | `DyPower` | high | A*B (FOXPWRI / FOXPWRY) |
| $1201C2, $12030C, $120316, $120338, $1203B8, $1204BE, $120702, $12070C, $1209B0, $1209BA, $1209E0, $1209EA, $120A0C, $120A10, $120A1A, $120A26 | FUN_… | (none: switch-case tails of JT200) | high | Ghidra mis-splits; merge into JT200 |
| $122AC4, $122ACE, $122FFA, $123004, $123212, $12325E, $123268, $123278, $123282, $12338C, $123396, $1233B8 | FUN_… | (none: case tails of JT199) | high | merge into JT199 |
| $130000 | JT211 | `MonMagnitude` | high | \|B |
| $130250 | JT203 | `MonCeiling` | high | ⌈B with ⎕CT |
| $130504 | JT213 | `MonNaturalLog` | high | ⍟B |
| $130814 | JT207 | `MonExponential` | high | *B |
| $130B24 | JT204 | `MonFactorial` | high | !B (integer only; code 17 for non-integers) |
| $130D9A | JT205 | `MonFloor` | high | ⌊B with ⎕CT |
| $131050 | JT209 | `MonConjugateIdentity` | high | +B (picture → boolean) |
| $1310E0 | JT206 | `MonNegate` | high | −B |
| $131450 | JT210 | `MonPiTimes` | high | ○B |
| $13172C | JT212 | `MonReciprocal` | high | ÷B |
| $13198C | JT208 | `MonRoll` | high | ?B with SANE RandomX |
| $131AEC | JT202 | `MonSignum` | high | ×B |
| $131750, $1317A0, $1318F6, $131902, $13190E, $131932 | FUN_… | (none: case tails of JT212) | high | merge |
| $190000 | JT295 | `OpScan` | high | f\B |
| $19035E | JT296 | `OpReduce` | high | f/B |
| $19065C | JT297 | `CopyScalarConvert` | medium | copy one element with type conversion and ⎕CT integer check |
| $1907C2 … $190CA6 (`FUN_001907c2`, `907ec`, `907f4`, `90818`, `9096a`, `90974`, `90c42`, `90c4c`, `90c74`, `90c7e`, `90ca6`) | FUN_… | (none: case tails of JT297) | high | merge |
| $210000 | JT307 | `DyEqual` | high | A=B, absolute ⎕CT |
| $210922 | JT308 | `DyNotEqual` | high | A≠B |
| $21031A … $21091C, $210C44 … $211254 | FUN_… | (none: case tails of JT307 / JT308) | high | merge |

Related routines outside the group, identified on the way:

| Address | Current | Proposed | Conf. | Purpose |
|---|---|---|---|---|
| CODE 8 $0000 | JT99 | `DyadicScalarDispatch` | high | dyadic dispatch |
| CODE 8 $0362 | JT95 | `MonadicDispatch` | high | monadic dispatch |
| CODE 8 $0B4C | JT98 | `ReduceScanDispatch` | high | operator dispatch for `/` and `\` |
| CODE 8 $0BA2 | JT96 | `ProductDispatch` | high | operator dispatch for `.` |
| CODE 5 $101C | JT79 | `BitArrayGet` | high | read one bit of a boolean array |
| CODE 5 $1096 | JT85 | `BitArraySet` | high | write one bit of a boolean array |
| CODE 5 | JT64 | `PopArg` | medium | pop the argument handle |
| CODE 5 | JT63 | `ElemCount` | medium | element count of an array |
| CODE 5 | JT78 | `AllocArray` | medium | allocate an array |
| CODE 5 | JT72 | `DropArg` | medium | drop the argument |
| CODE 5 | JT68 | `PushResult` | medium | push the result |
| CODE 5 | JT81 | `FreeArray` | medium | free an array |
| CODE 16 | JT168 | `ToIntegerArray` | medium | convert an array to integer |
| CODE 16 | JT174 | `NormalizeArray` | medium | convert compact types to plain arrays |
| CODE 1 $3310 | JT28 | `ShowWatchCursor` | high | set the watch cursor |
| CODE 1 $0944 | JT38 | `SANE_RandomX` | high | Elems $20 |
| CODE 1 $09E0 | JT33 | `SANE_Pi` | high | π constant |
| CODE 1 $09CE | JT13 | `SANE_Inf` | high | +∞ constant |
| CODE 23 $0982 | JT261 | `QuadRL_Get` | medium | read ⎕RL |

## 6. Free-version restrictions and notable findings

- **Code 17 site:** CODE 19 JT204 $0B60–$0B6C. If CODE 16 JT168 reports a non-integer (12), `!B` returns **17**, "Not available in this version of MacAPL". The gamma function for non-integers, promised in Reference.txt line 161 ("else Gamma function of B"), is missing. No other code-17 sites are in these four segments. There are no serial or copy-protection checks here.
- **⎕CT semantics:** an absolute tolerance everywhere it is used: `=`, `≠`, ⌈, ⌊, float→int coercion in JT297. It is not used by `|` (residue), ⌈/⌊ dyadic, or binomial.
- **Binomial bug:** JT200 uses `X2L(⎕CT)`, which is 0, as its integer tolerance (probably a coding slip). It has no 32-bit overflow guard, so `A!B` is wrong for B ≥ 13. It has no non-integer support.
- **`!0` bug:** gives Domain Error (B<1 is rejected).
- **`÷` on boolean, picture, byte or type-$C arrays** gives all 1.0 (CODE 19 loc_18C4).
- **Power exponent truncated:** in `A*B` with an integer B, the exponent is cut to 16 bits by FOXPWRI (stack layout at CODE 18 $3466 / CODE 1 $097E).
- **No integer overflow checks:** none in negate, magnitude, ceiling or floor (float→int via `_X2L` without range test), or the binomial. The dispatcher forces × to float and !, ⌈, ⌊ (monadic) to int.
- **No domain errors from ⍟ or ÷0:** SANE returns NaN or ∞ (formatting of those is elsewhere).
- **Random numbers:** SANE `RandomX` (Park–Miller 16807 / 2³¹−1) on an extended seed in the task record (+$154). ⎕RL is that seed. Roll is `((r−1) mod n)+⎕IO`. `?0` leaves 0 (no error).
- **Watch cursor:** the slow path of boolean `=`/`≠` sets the watch cursor (JT28).
- **Fast boolean comparison:** `=`/`≠` on whole bitmaps compare 16 bits at a time.
- **Found while naming locals (rechecked in the asm unless marked):**
  - **`float = int` is always 0.** With a float on the left and an int on the right, `DyEqual` tests `x+⎕CT < y` (`scs`, $2103D4) and then requires `x−⎕CT > y` (`ble`, $210422), which can't both hold. `(6÷2)=3` and `1.0=1` give 0, while `3=6÷2` gives 1. `DyNotEqual` has the same reversed pair and inverts it, so it always gives 1. Float against bitmap compares exactly (FOCMP + `seq`).
  - **`⌈` of a negative whole-number float is one too high:** for x < 0 `MonCeiling` computes `TruncX(x + ⎕CT)` ($1303AA), and FOTTI truncates toward zero, so `⌈¯2.0` = ¯1. `⌊` is right.
  - **`?B` frees its argument while it is on the value stack:** a negative element makes `MonRoll` dispose its working handle ($131A60), which for a temporary argument is the stack value, locked. The success exit never frees the original when `ObjToInteger` made a copy.
  - **`~` on short bit vectors:** `PrimMonadicNot` complements `rowBytes×rows÷4` longs, which is 0 for a one-row bitmap up to 16 wide, so `~(1 2 3=1 5 3)` returns uncleared memory.
  - **`×`'s bit fast path** tests A6−$24, which is never written ($1F0764).
  - **`⍟`** calls `LnX` with no sign test on every element ($13061C).
  - **Reduce of an empty array** (open question 4): the $03C2 branch forces rank 1 and 0 rows but copies shape[0] from the argument, so `+/⍳0` gives an empty vector (not 0), and `+/3 0⍴0` gives a vector whose header says 3 elements with no data. There is no identity-element table. [decompiled code]

## 7. Open questions

1. What are element types 4 and $C exactly (unsigned byte? index or arithmetic-progression vector?) Where are they created? Look at CODE 16 JT174 and JT168.
2. What are the initial ⎕CT and ⎕RL values written into task+$142 and task+$154? This is in init (CODE 14 / CODE 44, outside this group). The manual says ⎕RL is 0–65535, but the internal seed is a 31-bit extended value.
3. Do CODE 27/31/32 (`+ − ×` kernels) promote int to float on overflow? (× is forced to float by JT99, which suggests that + and − do not overflow-check either.)
4. ~~Reduce of an empty vector~~ settled: no identity elements; the $03C2 branch gives an empty or malformed result (see §6).
5. The exact max/min boolean leaf ops (OR/AND) were inferred from the structure and not traced instruction by instruction.
6. What is the purpose of A5-$1234 (set by scan)? It is possibly read by kernels or the formatter.
