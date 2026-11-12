# MacAPL 2.11 workspace files

This document describes the format of a saved MacAPL workspace, as MacAPL 2.11 reads it. It is taken **only from the loading code** in CODE 44:
- `LoadWorkspaceFile` (`$2C0484`);
- `WS_ReadValueTree` (`$2C0158`);
- `WS_ReadRecord` (`$2C005E`);
- the two CODE 5 routines they call: `ValueCount` (`$50ECC`) and `ElementPtr` (`$50FBE`).

The writer that MacAPL 2.11 shipped with is lost, so whatever it wrote beyond what the loader reads is unknown. Addresses are Ghidra addresses (see [ANALYSIS.md](ANALYSIS.md)). Every number in a file is big-endian, as everywhere on the 68000.

## The file

| | |
|---|---|
| Fork | the data fork only; the resource fork isn't opened |
| File type | `'APLw'`. File ▸ Open and `⎕LOAD ''` show only files of this type (`SFGetFile`). `⎕LOAD 'name'` opens a file of any type. The creator isn't checked. |
| Access | `PBOpen` with read permission (`fsRdPerm`) |
| Layout | a 26-byte header, then one **value tree**: the workspace |

The file is read from its start, in one sequential pass (`SetFPos` with `fsFromStart`, offset 0). Every later read keeps `fsFromStart`, which works because the File Manager returns the new mark in `ioPosOffset` after each read. Nothing is read after the value tree, so trailing bytes are ignored. The file's modification date (`ioFlMdDat` from `PBGetFInfo`) is printed after the load, as "Saved *date time*".

### The header

| Offset | Size | Contents |
|---|---|---|
| 0 | 2 | **format version: must be 6**, else the load fails with error 24, "File is in an improper internal format" |
| 2 | 24 | not read |

## Records

Everything after the header is a sequence of **records** (`WS_ReadRecord`):

| Offset | Size | Contents |
|---|---|---|
| 0 | 4 | **id**: the handle this block had in the saving session |
| 4 | 4 | **size** of the block, in bytes |
| 8 | size | the block |

The loader allocates a new handle of `size` bytes (`NewHandle`) and reads the block into it. If `NewHandle` fails, the load stops with error 3, "Workspace Full". There is no alignment or padding between records.

The ids are old handle values, and the loader uses only one of them: a name record's id must equal the name field of its value (see below). Every other id is read and dropped.

## Values

Most blocks are **values**. The loader relies on these fields of a value:

| Offset | Size | Field | Used by the loader for |
|---|---|---|---|
| +$0 | 4 | size | the element count (`ValueCount`) |
| +$4 | 1 | flags | bit 7 is cleared in some children (see below) |
| +$8 | 4 | name | 0 = no name; otherwise the old handle of the name |
| +$C | 1 | type | which children follow |
| +$D | 1 | rank | where the data starts |
| +$E | 2 | system id | functions only: non-zero = a system function |
| +$10 | 4 × rank | shape | only `⎕PICT` and `⎕LX` are read through it (see the end) |
| +$10 + 4·rank | … | data | |

- **Where the data starts:** at `$10 + (4·rank mod 256)`. Both the loader and `ElementPtr` compute 4·rank in 8 bits, so it wraps at rank 64 (`ElementPtr` adds the $10 in 8 bits as well, so it wraps from rank 60).
- **The element count:** `ValueCount` is `(size − $10 − 4·rank) / element size`, from MacAPL's element-size table `gElemSize` (A5−$45E). The loader needs it only for types 5, 7 and 8.

| Type | Element size | Children after the value |
|---|---|---|
| 0, 15 | 0 | none |
| 1 char, 2 integer, 3 float (10 bytes), 4 byte boolean | 1, 4, 10, 1 | none |
| **5 tokenized line** | 1 | its constants |
| 6 nested array | 4 | **none:** the element handles are kept as they are in the file |
| **7 symbol table** | 8 | one value tree per entry |
| **8 function** | 4 | its locals, header and lines (user functions only) |
| **9 workspace** | 4 | three value trees |
| 10 value stack, 11 control stack | 4, 12 | **none:** kept as they are |
| **12 picture** | 4 | its picture (a plain record) |
| 13, 14 bitmaps | 1 | none |

## The value tree

A **value tree** is read into a slot: a 4-byte place in an already-read block, or the task record's `wsRoot` for the top of the file. The parts come in this order (pre-order, depth first):

1. **The value's record.** Its id isn't used. The new handle goes into the slot.
2. **The name record, if the value's name field (+$8) is not 0.** Its id must equal the name field. If it doesn't, the load fails with error 24. The new handle replaces the name field. The block is the name's characters; the loader doesn't look at them.
3. **The children**, by type:

**Type 5, a tokenized line.** The loader scans the data byte by byte, for the element count's worth of bytes. Each byte `%` (`$25`) starts a constant, which occupies 6 bytes:

| Byte | Contents |
|---|---|
| 0 | `%` |
| 1–4 | a slot: one value tree is read here, and the new handle replaces these 4 bytes |
| 5 | skipped without being looked at (by convention a second `%`) |

The scan goes on after byte 5, and every other byte is skipped. The constant's value gets flag bit 7 cleared.
- **Any `%` byte starts a constant,** wherever it is, so `%` must not occur in a line for any other reason.
- **The slot must be at an even address,** because the new handle is stored there with a 32-bit move, which faults on the 68000 at an odd address. The block itself starts at an even address, so the slot must be at an even offset in the block: the `%` at an odd one.
- **The loader doesn't check the scan's end:** a `%` in the last 5 bytes makes it write past the data.

**Type 7, a symbol table.** The data is a list of 8-byte entries, as many as the element count. For each entry in order, one value tree is read into its first 4 bytes. The other 4 bytes are kept as they are.

**Type 8, a function.**
- **A system function** (system id at +$E not 0) has no children.
- **A user function:**
  1. A value tree goes into **+$14**, a fixed offset, whatever the rank: the **locals**. It gets flag bit 7 cleared.
  2. Let *n* = element count − 2. **If *n* is 0, nothing more is read.**
  3. Otherwise, a **plain record** goes into element 1: the **header**, at data + 4 (`ElementPtr`). It's a block that isn't a value, and its id is dropped.
  4. Then *n* value trees go into elements 2 … *n*+1: the **lines**. Each gets flag bit 7 cleared.
- **The data must start at +$14, that is, rank 1.** Otherwise the locals' slot isn't element 0.
- **The element count must be 0 or at least 2.** With 1, *n* is −1: `ElementPtr` fails for element 1, the loader doesn't test that, and it reads the header record over the start of the function's own block.
- **A function with count 0 and system id 0 can't be loaded:** its block ends at +$14, and the locals would be written past it.
- **With count 2 the header isn't read,** so the header slot keeps the saving session's handle.

**Type 9, a workspace.** Value trees go into three fixed offsets, whatever the rank:

| Slot | What LoadWorkspaceFile then uses it as |
|---|---|
| +$14 | the global symbol table, where the names below are looked up |
| +$18 | the control stack (type 11, read without children) |
| +$1C | the value stack (type 10, read without children) |

**Type 12, a picture.** One **plain record** is read into the first 4 bytes of the data: the picture (a `PicHandle`). Its id is dropped.

**Every other type** has no children. Handles inside those blocks are kept with the values they had in the saving session: a nested array's elements, the stacks' entries, a picture bitmap's `baseAddr`.

### Errors while reading the tree

- **Not detected:** the read of a value's own record, and the reads inside a constant.
- **Detected:** any other error stops the load. A File Manager error becomes error 30, "A disk I/O error has occurred". This includes a file that ends too early (`eofErr`).
- **What remains:** after a failure the file is left open, and the half-loaded workspace stays in its task slot.

## After the tree

The value tree replaces the task's workspace (`wsRoot`). The task's stack depths aren't changed, so they stay at the 0 set when the task was made (`NewWorkspaceTask`). Then `LoadWorkspaceFile` looks up these names (`LookupName`), and copies values from fixed offsets of each into the task record. **Each must exist,** or the load returns the lookup's error, with the workspace already in place:

| Name | Read from the variable | Into the task record |
|---|---|---|
| `⎕PW` | the long at +$10 | `quadPW` |
| `⎕RL` | the long at +$10, converted to a SANE extended | `quadRL` |
| `⎕IO` | the long at +$10 | `quadIO` |
| `⎕CT` | the 10-byte extended at +$10 | `quadCT` |
| `⎕PP` | the long at +$10 | `quadPP` |
| `⎕SF` | the handle itself | `quadSF` |
| `⎕PICT` | the words at +$16, +$1A, +$1E, +$22, +$26 and +$2A (the low words of six longs at +$14) | `quadPICT` top, left, height, width, and two unused words |

These offsets are those of an integer scalar (data at +$10) and of a 6-element integer vector (data at +$14). The loader takes them as they are, without checking type or rank.

In the APL font, `⎕` is the byte `$C2`. The names are looked up as 3 or 5 bytes: `⎕PW`, …, `⎕PICT`.

**`⎕LX`**, when the load runs it (File ▸ Open; `⎕LOAD`, but not `⎕XLOAD`):
- It must exist. If its element count is 0, nothing runs.
- Otherwise `TokenizeLine` turns it into a line, so it must be a character vector.
- The line runs as the latent expression.

The task's other settings aren't in the file. The loader leaves `⎕TT` alone, and resets the window title, the file information, and the input and output modes.

## An example

[`Converted/tools/aplw_dump.py`](../../Converted/tools/aplw_dump.py) was written from this document alone. It lists a file's tree and checks the loader's requirements:
- the version;
- the name ids;
- constants at odd offsets, not in a line's last 5 bytes;
- the function counts.

Here it is on a workspace that MacAPL's own `NewWorkspace` and `CompileFunctionText` built (on an emulated 68000), saved by the replacement CODE 47:

```
sample.aplw: 3397 bytes, version 6
workspace: workspace "\x08Untitled" shape (3,) count 3 (32 bytes at 34)
  symbols: symtab "$Wsy" shape (51,) count 51 (428 bytes at 91)
    entry 0: function "F" shape (4,) count 4 (48 bytes at 539)
      locals: symtab shape (4,) count 4 (68 bytes at 604)
        entry 0: char "A" scalar count 1 (17 bytes at 680)
        entry 1: int "L1" scalar count 1 (20 bytes at 714)
        entry 2: char "X" scalar count 1 (17 bytes at 752)
        entry 3: char "Z" scalar count 1 (17 bytes at 786)
      header: 7 bytes "\x01Z\x00\x01X;A"
      line 1: tokens shape (11,) count 11 (37 bytes at 835)
        constant at +5: char shape (3,) count 3 (23 bytes at 880)
      line 2: tokens shape (28,) count 28 (54 bytes at 911)
    entry 1: char "S" shape (5,) count 5 (25 bytes at 973)
    entry 2: int "V" shape (3,) count 3 (32 bytes at 1015)
    entry 3: char "⍞" shape (0,) count 0 sysid 19 (20 bytes at 1064)
    …
    entry 20: int "⎕IO" scalar count 1 sysid 1 (20 bytes at 2001)
    …
    entry 29: int "⎕PICT" shape (6,) count 6 sysid 67 (44 bytes at 2365)
    …
  control stack: execstack "$WSI" shape (0,) count 0 (20 bytes at 3325)
  value stack: valuestack "$Wos" shape (0,) count 0 (20 bytes at 3365)
123 records; the tree ends at 3397 of 3397 bytes
```

The workspace's name keeps its length byte (`\x08`) because `NewWorkspaceTask` passes the Pascal title string where a C string is expected; the loader reads the name as it is. Function `F` is `Z←F X;A`, `A←'a%b'`, `L1:Z←A ⍝ …`. Its first line holds the string constant at offset 5 (odd). The `%` inside `'a%b'` is part of the constant's own value, not of the line.

## Summary

```
file        = header tree
header      = version:2 (= 6)  unused:24
tree        = record(value) [record(name)] children
record      = id:4  size:4  block:size
children    = type 5:  tree for each "%" byte in the data (in place of the 4 bytes after it)
              type 7:  tree for each 8-byte entry (in place of its first 4 bytes)
              type 8:  system id = 0:  tree (+$14)  [record(header)  tree × (count − 2)]
              type 9:  tree (+$14)  tree (+$18)  tree (+$1C)
              type 12: record(picture)
              others:  nothing
```
