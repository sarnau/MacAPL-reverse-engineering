# MacAPL 2.11 reverse engineering

A reverse-engineering study of **MacAPL 2.11** (Leptonic Systems Co., 1987), an APL interpreter for the 68000 Macintosh, written in Consulair Mac C 5.x.

The repository holds:
- the original release;
- every resource extracted from it;
- an annotated disassembly;
- a fully typed and commented Ghidra project, with the scripts that rebuild it;
- a written analysis of how the interpreter works and of 169 bugs found along the way;
- C source for the whole interpreter, reconstructed from the binary.

## Start here

| If you want… | Read |
|---|---|
| The headline bugs, grouped by impact | [`Extracted/MacAPL/bug-summary.html`](Extracted/MacAPL/bug-summary.html) (open it in a browser) |
| All findings, with addresses and reasoning | [`Extracted/MacAPL/ANALYSIS.md`](Extracted/MacAPL/ANALYSIS.md) |
| How the interpreter works, area by area | [`Extracted/MacAPL/analysis/`](Extracted/MacAPL/analysis/) — core interpreter, values and parser, scalar math, primitives, system/workspace/network, user interface |
| What is in the Ghidra project and how it was typed | [`Extracted/MacAPL/ghidra/README.md`](Extracted/MacAPL/ghidra/README.md) |
| C source reconstructed from the binary, one file per segment | [`Reconstructed/`](Reconstructed/README.md) |
| The workspace file format (`'APLw'`), from the loading code | [`Extracted/MacAPL/workspace-format.md`](Extracted/MacAPL/workspace-format.md) |
| A new CODE 47 (Save / Save As) and a "MacAPL Key" file to enable it | [`Reconstructed/notes/CODE47.md`](Reconstructed/notes/CODE47.md) |
| The resources (menus, dialogs, strings, fonts, icons) | [`Extracted/MacAPL/INDEX.md`](Extracted/MacAPL/INDEX.md); as Rez source in [`Extracted/MacAPL/rez/`](Extracted/MacAPL/rez/MacAPL.r) |
| The original manual and reference card, as text | [`Converted/`](Converted/README.md) |

## Repository layout

```
MacAPL.sit                 the original StuffIt archive
MacAPL/                    its contents: the application, the APL font, the summary and reference documents
MacAPL.gpr, MacAPL.rep/    the Ghidra project (program "MacAPL")
Converted/
  MacAPL Summary.md, Reference.txt, images/   the documents converted to Unicode/Markdown
  tools/                   Python tools: resource decoder, Rez decompiler (derez.py), workspace file dumper (aplw_dump.py), 68000 disassembler, Consulair runtime matcher,
                           Ghidra preparation and loader (ghidra_load.py)
  tools/ghidra/            the Ghidra Java scripts that build and type the program, in load order
Reconstructed/             C source rebuilt from the binary (include/, src/, check/, tools/), and the new CODE 47 with its "MacAPL Key" file (make key)
Extracted/MacAPL/
  MacAPL.rsrc, raw/, decoded.json, images/    the resource fork, each resource, structured decodes, icons and fonts
  rez/                     every resource but the code (CODE, LDEF, PACK) as Rez source (.r), which recompiles to the identical resources
  disasm/                  annotated disassembly of every CODE segment
  ghidra/                  Ghidra inputs (symbols, segments, A5 world), the decompiled C (decomp/), README
  analysis/                the per-area analysis notes
  ANALYSIS.md              the findings table
  workspace-format.md      the workspace file format, as the loader reads it
  bug-summary.html         the bug report page
```

## The Ghidra project

Open `MacAPL.gpr` in Ghidra. The program `MacAPL` holds all 46 CODE segments, plus LDEF 0 and PACK 0. Its layout:

| Range | Contents |
|---|---|
| `$n0000` | CODE resource *n* |
| `$7FED44`–`$800A97` | the A5 world (globals, jump table), with A5 fixed at `$800000` |
| `$E00000`, `$E10000` | the code resources LDEF 0 and PACK 0 |
| `$F00000` | synthetic stubs, one per A-line trap |
| `$0`–`$2FFF` | low memory |

Every function and global has a name and a type. The project models two calling conventions:
- **Consulair Mac C:** arguments in D0–D6 and then the stack, result in D0, only A5/A6/SP preserved.
- **Toolbox and OS traps.**

The main data structures are defined as types: the task (workspace) record, APL values, functions, symbol tables, the execution stack and the scalar-kernel argument block.

To rebuild the program from scratch:
1. Run [Ghidra](https://ghidra-sre.org/) with the GhidraMCP HTTP plugin (port 8089).
2. Run `Converted/tools/ghidra_prep.py` and `Converted/tools/mac_toolbox_types.py`.
3. Run `Converted/tools/ghidra_load.py`.

The loader imports the segments and runs the scripts in `Converted/tools/ghidra/` in order. The Ghidra README describes each pass.

## What was found

169 findings in the 68000 code, all checked instruction by instruction; 13 were found while reconstructing the C source and then traced a second time (one of them for Apple's List Manager, PACK 0). A few examples:

- **Wrong results without an error.**
  - Dyadic user functions get their arguments swapped.
  - `2<2.0`, `1.5<1.5` and `2>2.0` give 1, `(6÷2)=3` gives 0, and `≤ ≥ > ≠` compare characters for equality.
  - `⎕CT` is used as an absolute tolerance, and `⍳`/`∊` ignore it.
  - Negative floats can't be used as integers.
  - `2147483647+1` wraps, `1÷0` gives INF, `5!20` is wrong, `2.0!5.0` gives 7, and `5○¯1` loses its sign.
  - `⍪` scrambles matrices, `2↓1 2 3 4 5` gives `1 2 3`, `⌈¯2.0` gives ¯1, and `f.g` folds left to right (`1 2 3-.×1 1 1` is ¯4).
- **Memory corruption and hangs.**
  - Allocation failures are never detected (the code tests `ResErr` instead of `MemErr`).
  - Indexing checks the wrong bound (`V[1+⍴V]←X` writes past the data).
  - `5⍴1 2 3` overruns its result, and `3⍴''` hangs.
  - `V=0` builds a broken bitmap.
  - Assigning a nested value frees its elements.
  - `⌽5` writes past its value, converting floats to bits writes into low memory, and `(,1)/V` copies past its result.
- **The interpreter.** Functions of 128+ lines return after line 1, recursion doesn't work, errors discard the operands of suspended lines, and `→N` tests line N−1's stop bit and reads past the function when N is large (`→100`).
- **The user interface.** Print Text stops at the first over-long line (`return PrintNewLine;` without the call), and typing in a second edit window can report an error.

None of this has been run in an emulator yet. Entries marked *inferred* have their mechanism confirmed in the code, but the visible effect has not been observed.

## Background

- MacAPL was built with Consulair Mac C 5.x; the C runtime in the binary matches that compiler's library byte for byte.
- Free/runtime mode depends on a "MacAPL Key" file.
- The interpreter scans each tokenized line right to left with an explicit execution stack.
- Values are relocatable handles with a 16-byte header.
- Packed booleans are stored as QuickDraw BitMaps.

## Copyright

MacAPL 2.11 and its documentation are © 1987 Leptonic Systems Co. The original files are included only for study. This repository is private and not for redistribution. The analysis, tools and Ghidra scripts were written for this project.
