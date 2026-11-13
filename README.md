# MacAPL 2.11 reverse engineering

A reverse-engineering study of **MacAPL 2.11** (Leptonic Systems Co., 1987), an APL interpreter for the 68000 Macintosh, written in Consulair Mac C 5.x.

The repository holds:
- the original release;
- every resource extracted from it;
- an annotated disassembly;
- a fully typed and commented Ghidra project, with the scripts that rebuild it;
- a written analysis of how the interpreter works and of 173 bugs found along the way;
- C source for the whole interpreter, reconstructed from the binary;
- that source in the exact form Leptonic compiled: built with the original Consulair compiler and linker, it gives back MacAPL's code byte for byte.

## MacAPL running

The MacAPL below was **rebuilt from the reconstructed source** with Consulair Mac C 5.02 and Consulair Linker 5.01, and runs on an emulated Mac Plus (Mini vMac, System 3.2). The original 1987 application gives pixel-identical screens. The screenshots are made by [`Converted/tools/minivmac/macapl_shots.py`](Converted/tools/minivmac/macapl_shots.py).

<p>
<img src="docs/screenshots/session@2x.png" width="512" alt="A MacAPL session: ⍳10, a 3×4 matrix, +/A, ○1, ⌽'HELLO, WORLD' and a Length Error with its caret">
</p>

*A session: `⍳10`, `A←3 4⍴⍳12`, `+/A`, `○1`, `⌽'HELLO, WORLD'`, and a LENGTH ERROR with its caret.*

| | |
|---|---|
| <img src="docs/screenshots/function-editor@2x.png" width="400" alt="The function editor showing AVG"> | <img src="docs/screenshots/commands-menu@2x.png" width="400" alt="The Commands menu"> |
| The function editor: `∇ Z←AVG X`, `Z←(+/X)÷⍴X`, called twice in the session behind it | The Commands menu; Copy Objects is dimmed, as it always is |
| <img src="docs/screenshots/reference@2x.png" width="400" alt="The APL Reference window"> | <img src="docs/screenshots/about@2x.png" width="400" alt="The About MacAPL box"> |
| The APL Reference window, found by typing `⍴` | About MacAPL: version 2.11, serial 31415 |
| <img src="docs/screenshots/edit-object@2x.png" width="400" alt="The Edit Object dialog"> | <img src="docs/screenshots/startup@2x.png" width="400" alt="MacAPL just started"> |
| Commands > Edit Object…, listing the defined function AVG | Just started: a clear workspace |

## Start here

| If you want… | Read |
|---|---|
| The headline bugs, grouped by impact | [`Extracted/MacAPL/bug-summary.html`](Extracted/MacAPL/bug-summary.html) (open it in a browser) |
| All findings, with addresses and reasoning | [`Extracted/MacAPL/ANALYSIS.md`](Extracted/MacAPL/ANALYSIS.md) |
| How the interpreter works, area by area | [`Extracted/MacAPL/analysis/`](Extracted/MacAPL/analysis/) — core interpreter, values and parser, scalar math, primitives, system/workspace/network, user interface |
| What is in the Ghidra project and how it was typed | [`Extracted/MacAPL/ghidra/README.md`](Extracted/MacAPL/ghidra/README.md) |
| C source reconstructed from the binary, one file per segment | [`Reconstructed/`](Reconstructed/README.md) |
| The same source in Leptonic's exact form, compiled with Consulair Mac C to MacAPL's bytes | [`Reconstructed/consulair/`](Reconstructed/consulair/README.md) |
| Linking it with Consulair's linker into a byte-identical MacAPL, and running it | [`Reconstructed/consulair/link/`](Reconstructed/consulair/link/README.md) |
| The resources built from RMaker source | [`Reconstructed/resources/`](Reconstructed/resources/README.md) |
| The workspace file format (`'APLw'`), from the loading code | [`Extracted/MacAPL/workspace-format.md`](Extracted/MacAPL/workspace-format.md) |
| A new CODE 47 (Save / Save As) and a "MacAPL Key" file to enable it, or built in (`BUILTIN_SAVER`) | [`Reconstructed/notes/CODE47.md`](Reconstructed/notes/CODE47.md), [`Reconstructed/consulair/link/`](Reconstructed/consulair/link/README.md) |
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
  tools/macemu/            a headless 68000 Mac (Unicorn + Python Toolbox) that runs Consulair's compiler,
                           linker and RMaker, and MacAPL itself (run_macapl.py: type APL, answer dialogs, print)
  tools/minivmac/          a scripted Mini vMac build and the screenshot generator
Reconstructed/             C source rebuilt from the binary (include/, src/, check/, tools/), and the new CODE 47 with its "MacAPL Key" file (make key)
  consulair/               the same source in Consulair Mac C's exact form; lib/ (CODE 9 and 12), link/ (the whole application)
  resources/               the resources as RMaker source
docs/screenshots/          MacAPL running in Mini vMac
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

173 findings in the 68000 code, all checked instruction by instruction; 13 were found while reconstructing the C source and then traced a second time (one of them for Apple's List Manager, PACK 0). Several were confirmed, or found, by running MacAPL in the emulators. A few examples:

- **Wrong results without an error.**
  - Dyadic user functions get their arguments swapped.
  - `2<2.0`, `1.5<1.5` and `2>2.0` give 1, `(6÷2)=3` gives 0, and `≤ ≥ > ≠` compare characters for equality.
  - `⎕CT` is used as an absolute tolerance, and `⍳`/`∊` ignore it.
  - Negative floats can't be used as integers.
  - `2147483647+1` wraps, `2÷0.0` gives INF and `1÷0` (two booleans) 2147483647, `5!20` is wrong, `2.0!5.0` gives 7, and `5○¯1` loses its sign.
  - `*1`, `⍟1` and `1×2` give DOMAIN ERROR: booleans are refused there, and `1.7○X` computes `1○X`.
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

Entries marked *run* were reproduced by running MacAPL; entries marked *inferred* have their mechanism confirmed in the code, but the visible effect has not been observed.

## Rebuilt from source

The reconstructed source compiles and links, with the original tools, back into MacAPL:

- **Code:** all 44 application segments compile with Consulair Mac C 5.02 to MacAPL's exact bytes, from one shared set of headers and one globals file in A5 order. Linked with Consulair Linker 5.01, together with the Standard Library runtime, the CODE 9 glue and Apple's PrLink in CODE 12, every CODE resource (0–46 and 255) is byte-identical. Leptonic's function names are lost, and the linker orders the jump table by a hash of the names, so the source names are mapped to fitted link names.
- **Resources:** RMaker source rebuilds 59 of the 89 other resources byte for byte. The remaining 30 differ only in bytes RMaker's built-in formats can't write, which MacAPL never reads.
- **Running:** the rebuilt application gives the original's results on arithmetic, errors, dialogs, the editor, printing and Page Format, both headless (`macemu`) and on an emulated Mac Plus (Mini vMac).
- **Saving:** the release lacks CODE 47, the saver of a registered copy. A new one, built in with `BUILTIN_SAVER` or delivered as a "MacAPL Key" file with the "Save changes?" alert the original key file supplied, writes workspaces the original MacAPL opens.

## Background

- MacAPL was built with Consulair Mac C 5.02 and Consulair Linker 5.01; the runtime in CODE 1 is that compiler's Standard Library without its Standard File modules.
- Free/runtime mode depends on a "MacAPL Key" file, which supplied CODE 47 (Save, Save As) and ALRT 326 ("Save changes?").
- The interpreter scans each tokenized line right to left with an explicit execution stack.
- Values are relocatable handles with a 16-byte header.
- Packed booleans are stored as QuickDraw BitMaps.

## Copyright

MacAPL 2.11 and its documentation are © 1987 Leptonic Systems Co. The original files are included only for study. This repository is private and not for redistribution. The analysis, tools and Ghidra scripts were written for this project.
