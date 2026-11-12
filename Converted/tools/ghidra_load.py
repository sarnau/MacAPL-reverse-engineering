"""Load MacAPL into a running Ghidra (GhidraMCP HTTP plugin, default port 8089).

usage: python3 ghidra_load.py [port]

Expects the ghidra_prep.py output in Extracted/MacAPL/ghidra/ (symbols.json, CODE_nnn.bin,
A5World.bin), the mac_toolbox_types.py output in Extracted/MacAPL/ghidra/mactypes/, and an
open Ghidra project. Creates program "MacAPL" (raw 68000, compiler spec align2_int32 = 16-bit
aligned, 4-byte int, as for Consulair Mac C), then
runs the scripts in tools/ghidra/ in this order:
  MacAPLSetup     memory map, A5 world, names, comments
  MacAPLTraps     A-line traps -> JSR (A0) + call override to a named stub
  MacAPLSwitches  Consulair switch tables
  MacAPLSeeds     functions at Consulair prologues
  MacAPLThunks    jump-table slots -> thunks; JSR/JMP n(A5) call sites -> direct calls (also decoded from the bytes)
  MacAPLUnsplit   undo "Shared Return Calls" tail-call splits, remove fragments inside other routines
  MacAPLConvention  Consulair calling convention (D0-D6 in, D0 out) as a spec extension; re-asserts A5
  MacAPLMacTypes  Toolbox types into /MacOS (from mac_toolbox_types.py output), trap prototypes
  MacAPLTaskStruct  TaskRecord[4] at A5-$ED0, ExecItem gCurItem, exec-stack prototypes
  MacAPLApplyMacTypes  EditRecord[4], Toolbox globals, qd, low-memory globals
  MacAPLExecTypes  APLValue/Workspace/ExecStack types, ExecCode/APLError enums, LMUL/LDIV registers, Exec prototypes
  MacAPLRuntime   value-routine and runtime-helper prototypes, SANE wrappers, APLError on the routines
                  in ghidra/error_routines.json (from find_error_returns.py over an earlier decompile export)
  MacAPLSymTab    SymbolTable/SymEntry/FunctionValue/HandleVector, SymTabSearch/LookupName/DefineName/RemoveName
  MacAPLCharClass CharClass enum on gCharClass[256], gKeyMap, IsValidAPLName prototype
  MacAPLSysNames  SysNameId enum, SysHandler, CallSystemName and its 69 handlers, gSysNameTable
  MacAPLConvert   ObjTo<Type> conversion family: APLError ObjToX(APLValueHandle *value), in/out
  MacAPLValueViews APLScalar/APLVector data views on the CODE 23 system-variable hooks
  MacAPLDisplay   DisplayValue locals, PrintFunctionLine / DumpSymbolTable prototypes
  MacAPLFormat    FormatExtended prototype and locals, UIntToRadixStr / StrNCopy / SANE_X2Dec
  MacAPLText      PutChars, ReadLineChar/GetInputChar/InputAvailable, output string constants, Str255 buffers
  MacAPLErrorReport  ReportAPLError prototype, locals and quad-name strings; ShowErrorAlert, TECurrentColumn
  MacAPLInterp    InterpStep comment, APLFunction / LocalsList / ExecPos types, interpreter A5 globals, callee prototypes
  MacAPLCompile   CompileFunctionText and SysFX (quad-FX): prototype, locals and comments
  MacAPLAssign    AssignName, ObjCopyIntoVar, DisposeValue / DisposeIfTemp: prototypes, locals and comments
  MacAPLEditor    CloseEditWindow, CmdEditObject, OpenEditWindow, SysEDIT: prototypes, locals and comments
  MacAPLWorkspace NewWorkspace comment (system names and defaults), quad-CT constant; NewWorkspaceTask typed
  MacAPLLeftovers names for the last FUN_/JTnnn functions, thunks, A5 globals and code constants
  MacAPLTypePass  return types from how callers use D0 (void/int/short/char/APLError), param_N named by type
  MacAPLDeclFix   declaration audit: parameters from the Consulair prologue, NetOpen, trap prototypes (last signature pass)
  MacAPLLocals*   stack locals named and typed: Math (CODE 18/19), Bool (CODE 20), Kernels (scalar dyadic kernels),
                  Struct (conversions, structural primitives), Misc (system names, operators, UI)
  MacAPLBugComments comments for the 41 routines whose bugs the locals pass found (set in full)
  MacAPLLocals2*  the remaining stack locals: Runtime (C/SANE glue), UI, Values (value stack, conversions,
                  primitives), System (system names, workspaces, network)
  MacAPLRuntimeComments comments for the last uncommented routines (C start-up, SANE glue, LAddColumnGlue)
  MacAPLOpenQuestions comments for the settled open questions (→N stop bit, event 9, task flags, Key1Trans)
                  and the flow override that lets QuadQuad_Set decompile
  MacAPLReconFixes  types corrected while reconstructing the C source (Reconstructed/): 31 prototypes,
                  CircleFunctionEval's stack arguments, ScalarKernelArgs.dstStep, the zoom fields, APLFunction.locals,
                  three glue-function starts
  MacAPLPackLdef  LDEF 0 ($E00000) and PACK 0 ($E10000) as two more blocks, named after the reconstructed C
  MacAPLPrims     primitives and conversions analysed one by one (PrimReshape, ObjToPackedBool, ObjToByteBool, ObjToInteger, ObjToFloatInPlace, CatenateAlongAxis, CatenateBitMatrices, PrimCatenate/PrimCatenateFirst, CallDyadicPrim, ScalarDyadic/SelectScalarKernel, DyEqual, ScalarKernelLess, circle, DyLogarithm, DyPower, MonFactorial, MonReciprocal, QuadQuad_Set)
with auto-analysis in between ("Non-Returning Functions - Discovered" and
"Shared Return Calls" are turned off).
"""
import sys, os, json, urllib.request

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 8089
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
DATA = os.path.join(ROOT, 'Extracted', 'MacAPL', 'ghidra')

def call(ep, body=None, q=''):
    url = f'http://127.0.0.1:{PORT}/{ep}{q}'
    req = urllib.request.Request(url, data=None if body is None else json.dumps(body).encode(),
                                 headers={'Content-Type': 'application/json'})
    return json.loads(urllib.request.urlopen(req, timeout=900).read().decode())

def script(name):
    o = call('run_script_inline', {'code': open(os.path.join(HERE, 'ghidra', name + '.java')).read()})
    out = o.get('console_output', '')
    res = out.split('--- SCRIPT OUTPUT ---')[-1].split('=== SCRIPT')[0].strip()
    print(f'{name}: {res}')
    if not o.get('success', True) or 'error' in out.lower().split('--- script output ---')[0]:
        sys.exit(out)

PROG = '?program=MacAPL'
img = os.path.join(DATA, 'MacAPL')
if not os.path.exists(img):
    open(img, 'wb').write(open(os.path.join(DATA, 'CODE_001.bin'), 'rb').read())
print(call('import_file', {'file_path': img, 'language': '68000:BE:32:default',
                          'compiler_spec': 'align2_int32', 'auto_analyze': False}))
call('configure_analyzer', {'name': 'Non-Returning Functions - Discovered', 'enabled': False}, PROG)
call('configure_analyzer', {'name': 'Shared Return Calls', 'enabled': False}, PROG)
script('MacAPLSetup')
script('MacAPLTraps')
for _ in range(3):
    call('run_analysis', {}, PROG)
    script('MacAPLSwitches'); script('MacAPLTraps'); script('MacAPLSeeds'); script('MacAPLTraps')
call('run_analysis', {}, PROG)
script('MacAPLTraps')
script('MacAPLThunks')
script('MacAPLUnsplit')
script('MacAPLConvention')
script('MacAPLMacTypes')
script('MacAPLTaskStruct')
script('MacAPLApplyMacTypes')
script('MacAPLExecTypes')
script('MacAPLRuntime')
script('MacAPLSymTab')
script('MacAPLCharClass')
script('MacAPLSysNames')
script('MacAPLDisplay')
script('MacAPLConvert')
script('MacAPLValueViews')
script('MacAPLFormat')
script('MacAPLText')
script('MacAPLErrorReport')
script('MacAPLInterp')
script('MacAPLCompile')
script('MacAPLAssign')
script('MacAPLEditor')
script('MacAPLWorkspace')
script('MacAPLPrims')
script('MacAPLLeftovers')
script('MacAPLTypePass')
script('MacAPLDeclFix')
for g in ('Math', 'Bool', 'Kernels', 'Struct', 'Misc'):
    script('MacAPLLocals' + g)
script('MacAPLBugComments')
for g in ('Runtime', 'UI', 'Values', 'System'):
    script('MacAPLLocals2' + g)
script('MacAPLRuntimeComments')
script('MacAPLOpenQuestions')
script('MacAPLReconFixes')
script('MacAPLPackLdef')
print(call('save_program', None, PROG))
