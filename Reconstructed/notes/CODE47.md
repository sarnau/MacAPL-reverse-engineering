# CODE 47 and a "MacAPL Key" file

MacAPL 2.11 can't save workspaces as released. File ▸ Save and Save As… call two jump-table entries, JT334 and JT333, that point into a CODE 47 the release doesn't have. At start-up MacAPL opens a resource file called **"MacAPL Key"**, which a registered copy supplied, and the Segment Loader finds CODE 47 in it. Without the file, Save and Save As report "Not available in the runtime version". See [`Extracted/MacAPL/ANALYSIS.md`](../../Extracted/MacAPL/ANALYSIS.md) §8.

The reconstruction has a **new** CODE 47, written for this project, in [`src/CODE47_save.c`](../src/CODE47_save.c), and `make key` builds it into a key file. The source uses MacAPL's globals and headers like every other segment. It is not the lost original. It is written to fit MacAPL's binary exactly, so that MacAPL's own loader (CODE 44) reads its files back.

## Using it

`make key` writes the key file into `Reconstructed/`. Put **`MacAPL Key`** in the same folder as the MacAPL application, then start MacAPL. Save and Save As are then enabled, and so is "Save changes?" when a modified workspace is closed.

- `MacAPL Key.bin` is the file as MacBinary II, for copying into an emulator (for example, Mini vMac's `ImportFl`) or onto a classic Mac.
- `MacAPL Key.rsrc` is the bare resource fork.
- `MacAPL Key` itself has its resources in the macOS resource fork. `make key` creates it; git doesn't store resource forks, so it isn't in the repository.

## What it does

| Entry | Offset | Called by | Does |
|---|---|---|---|
| JT334 | `$0000` | File ▸ Save; Yes in "Save changes?" | Saves to the workspace's file. A workspace never saved or loaded (file volume 0) goes to Save As. |
| JT333 | `$0010` | File ▸ Save As… | Asks for a name with `SFPutFile`, saves, then makes that file the workspace's: copies the reply into the task record, renames the window. |

**The file** is exactly what `LoadWorkspaceFile` and `WS_ReadValueTree` read, as described in [`workspace-format.md`](../../Extracted/MacAPL/workspace-format.md):
- type `'APLw'`, creator `'APLi'` (MacAPL's signature);
- a 26-byte header whose first word is 6;
- then the object graph, depth first, as `{handle, size, block}` records. Each value is followed by its name and then its children, in the reader's order: the constants of a tokenized line, the entries of a symbol table, a function's locals, header and lines, the workspace's three parts, and a picture's PicHandle.

The loader is the specification: every rule below comes from its code (`WS_ReadValueTree` `$2C0158`, `LoadWorkspaceFile` `$2C0484`), and each one is tested.
- **The writer finds each child where the loader puts it back:**
  - a function's locals at +$14;
  - its header and lines as elements 1, 2, … (`ElementPtr`);
  - symbol-table entries every 8 bytes from the data;
  - a workspace's three parts at +$14, +$18 and +$1C;
  - a picture's PicHandle at the data.
- **⎕PW, ⎕RL, ⎕IO, ⎕CT, ⎕PP and ⎕PICT are written from the task record.** After loading, the loader copies these six variables into the task record from fixed offsets: the long at +$10, ⎕CT's 10 bytes at +$10, and ⎕PICT's six low words from +$16. The task record is what the session runs on, and the variable can be stale:
  - `?` advances the seed in the task record only;
  - `⎕PICT←` with floats stores the floats in the variable but converts a copy for the task;
  - an indexed assignment runs only the get hook.
- **The empty function that the Edit Object dialog defines for a new name is left out.** The dialog defines it with count 0 before anything is typed, so it is there whenever a new function's editor is open. The loader would read its locals past the end of its 20-byte block. It holds nothing, so leaving it out loses nothing.

**Errors** come back as MacAPL error codes: DISK FULL, DISK LOCKED, FILE LOCKED, or DISK I/O ERROR for the rest. A failed or cancelled save also sets `gErrorJustReported` (A5−$1240). `CloseWorkspace` and Quit test that flag rather than the result, so the workspace isn't closed and nothing is lost.

**Limits, forced by the reader:**
- **The control stack and the value stack are saved empty,** as `NewValue` makes them. The loader leaves the task's `execDepth` and `valueDepth` at the 0 that `NewWorkspaceTask` sets, and it doesn't follow the handles in the stacks. So a saved workspace loads with no suspended functions, as a fresh workspace has.
- **What the loader can't restore is refused** with NOT IN THIS VERSION, before the file is touched:
  - **a nested array.** The loader has no case for it, so the elements would come back as dangling handles.
  - **a function whose definition is only its header line** (count 2). The loader reads the header only when there is at least one line, but the display and `DisposeValue` use it. The loaded function would hold a stale handle, and erasing it would free that handle.
  - **a `%` in a comment of a function line.** The tokenizer copies comments as they are, and the loader takes every `%` for a constant marker. It would read a value there and write its handle into the comment, or past the end of the line.
  - **a missing handle** wherever the loader reads one.
- **⎕TT needs nothing.** The task record's ⎕TT field is set to 60 by `NewWorkspace` and never read (the test watches it). The ⎕TT variable is locked, always 60, and saved and loaded like any variable.

## How it's built

`make key`, in `Reconstructed/`, uses Retro68 (`~/Retro68-build/toolchain`).

- **Compile.** `src/CODE47_save.c` is compiled for the 68000 with `-mpcrel`, with A5 kept out of the register allocator, and with no static writable data.
- **Globals.** The segment is built on its own, so it can't link against `globals.c`. `MACAPL_A5_GLOBALS` makes `MacAPLGlobals.h` define each global as its offset from A5 (for example, `gCurTask` becomes `-$ED2(a5)`), so the source writes `CurTask` and `gErrorJustReported` as usual.
- **Layout.** `MACAPL_LAYOUT_CHECK` is set, so that `extended` is the 10-byte SANE type and the shared headers in `../Reconstructed/include/` give every record the binary's layout. `TaskRecord` is asserted to be `$19A` bytes. A 12-byte `extended` would shift every task after the first.
- **Entry points.** `src/CODE47_entry.s` puts a `bra.w` at `$0000` and another at `$0010`.
- **Link.** `tools/code47.ld` links everything into one block, twice, at different base addresses. The two images must be identical, which proves the code is position independent.
- **Wrap.** `tools/make_key.py` wraps the code as resource `'CODE'` 47, purgeable like MacAPL's own segments. Its header is `$0A68 0002`: the offset of JT333 in the jump table (8 × 333) and the two entries. It then writes the three forms of the key file.

MacAPL calls the entry points the Consulair way: no arguments, result in D0, only A5, A6 and SP preserved. The gcc code returns its result in D0 and preserves more registers than Consulair requires. Through `MACAPL_A5_GLOBALS` it reaches MacAPL's globals at the A5 offsets the rest of MacAPL uses: `gTasks` at −$ED0, `gCurTask` at −$ED2, `gErrorJustReported` at −$1240.

## How it's tested

`make test-key` runs `check/test_code47.py` (it needs the `unicorn` module), which runs everything on an emulated 68000:
- MacAPL's 46 CODE segments are loaded at `$10000 × n`.
- The A5 world, with the loaded jump table from the Ghidra project, is at A5 = `$800000`.
- The new CODE 47 is at `$2F0000`, where MacAPL's jump table already points.
- The Toolbox and File Manager traps are emulated in Python.

The heap emulation:
- handles can grow, move and be freed;
- freeing a handle twice is recorded as an error.

The File Manager reads and writes at the position the parameter block asks for, and returns the new mark as the real File Manager does.

**First, a workspace built by the test.** It has variables of several types, a system variable, a picture, a packed-bit array, a system function, and a defined function with locals, a header, and a constant inside one of its lines. Then it checks:

1. **Save to the workspace's file.** Called through `jsr $A92(A5)`, as File ▸ Save does. It must write an `'APLw'` file and clear the modified flag. **MacAPL's own `WS_ReadValueTree` then reads the file back,** and the object graph must equal the saved one, apart from the emptied control stack.
2. **Save As.** Called through `jsr $A8A(A5)`, with an emulated Standard File reply. The reply must end up in the task record, and the window must be renamed.
3. **A cancelled Save As.** Nothing is written, and `gErrorJustReported` is set.
4. **A nested array.** The save is refused with error 17, and no file is made.

**Then a workspace made by MacAPL's own code.**
- **Building it:**
  - `NewWorkspace` makes the workspace, with all its system names.
  - `NewValue` and `DefineName` add two variables.
  - `CompileFunctionText` compiles a function with a result, an argument, a local, a label, a string constant that has a `%` in it, and a comment.
  - The test defines the empty function that the Edit Object dialog leaves.
  - In the task record, it advances ⎕RL and sets ⎕PICT apart from the variables.
- **Saving and loading:** JT334 saves the workspace, and **MacAPL's own `LoadWorkspaceFile`** loads it into the next task slot, header check and all.
- **Checks:**
  - The empty function is left out. Every other global comes back equal, and MacAPL's own `LookupName` finds each one.
  - The six ⎕ values in the new task record equal the saved task's, including the current ⎕RL seed.
  - Both stacks are empty and keep their names.
  - The loaded graph shares no handle with the saved one.
  - Saving and loading the loaded workspace again gives an identical graph.
  - MacAPL's own `DisposeValue` frees both workspaces without freeing any handle twice.
- **Refusals:** a header-only function and a `%` in a comment are each refused before a file is made.

**The loader's own faults.** The test writes three more files straight from the format, without CODE 47, and loads them with the real `LoadWorkspaceFile`:
- a header-only function loads, but its header slot keeps the saving session's handle;
- after a `%` in a comment, four comment bytes are replaced by a handle;
- the empty function makes the load fail with error 30.

**A negative control:** the same tests run against the previous writer find all of its faults:
- it crashes on the empty function;
- ⎕RL and ⎕PICT reload wrong;
- it saves a header-only function;
- it crashes on a `%` in a comment.

All of the tests pass. They don't replace a run on a real or emulated Mac: the file system, Standard File, TextEdit and the menus are emulated here, and so are the few SANE conversions MacAPL uses.
