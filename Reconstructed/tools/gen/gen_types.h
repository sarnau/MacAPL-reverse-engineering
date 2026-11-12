typedef long TokenCode;  /* a TokenByte widened to 32 bits (register copies); same values */

enum {
    vfNone = 0,
    vfFnLeftArg = 1,
    vfFnRightArg = 2,
    vfFnResult = 4,
    vfSystem = 8,
    vfHidden = 16,
    vfLocked = 32,
    vfHasChildren = 64,
    vfTemporary = 128,
};
typedef UInt8 ValueFlags;

/* gCharClass bits per APL-font byte (scanned right to left by InterpStep) */
enum {
    ccNone = 0,  /* no class: quotes, comment, unused codes */
    ccNameStart = 1,  /* may start a name: letters _ delta, also quad and quote-quad (start only) */
    ccNameChar = 2,  /* may continue a name: letters, digits, _ delta */
    ccNumberStart = 4,  /* may start a number: digits, high minus, . */
    ccNumberChar = 8,  /* may continue a numeric vector: digits, E e, high minus, ., blank, tab */
    ccMonadic = 16,  /* has a monadic form (execute, assign, branch, to-picture, ambivalent functions) */
    ccDyadic = 32,  /* has a dyadic form (take, encode, decode, ;, ambivalent functions, / \) */
    ccScalar = 64,  /* scalar function */
    ccBlank = 128,  /* blank or tab */
    ccMonadicOperator = 1024,  /* / \ (and the first-axis forms), each: operator when the left neighbour is ccLeftOperand */
    ccProductOperator = 2048,  /* . (inner/outer product) */
    ccLeftOperand = 4096,  /* may be the function left of an operator (jot and the dyadic scalar functions) */
    ccRightOperand = 8192,  /* may be the function right of . (dyadic scalar functions) */
    ccBracket = 16384,  /* ( ) [ ] and the tokenizer's alternative parentheses $83/$84 */
    ccUnused8000 = 32768,  /* set for = * + /= max min or and times nor nand; never tested by the code */
};
typedef SInt16 CharClass;

enum {
    vf2None = 0,
    vf2Permanent = 1,
    vf2NoValue = 2,
    vf2Stop = 8,
    vf2Trace = 32,
};
typedef UInt8 ValueFlags2;

/* gClipboardState: what the desk scrap holds, as last seen */
enum {
    csUnknown = 0,  /* not examined since the scrap may have changed */
    csText = 1,  /* no PICT: text was imported with TEFromScrap */
    csPicture = 2,  /* a PICT is in gPrivScrap */
};
typedef SInt16 ClipboardState;

enum {
    TF_02 = 2,  /* never set or tested */
    TF_LINE_PENDING = 4,
    TF_08 = 8,  /* only cleared by NewWorkspaceTask ($50A9E); never set or read */
    TF_INIT = 16,
    TF_ZOOMED = 32,
    TF_MODIFIED = 64,
    TF_NO_RESULT_DISPLAY = 128,
};
typedef UInt8 TaskFlags;

/* Byte of a tokenized line: markers, plus the punctuation InterpStep dispatches on; other values are APL-font characters */
enum {
    tokBackspace = 8,  /* backspace (keyboard input / echo) */
    tokCR = 13,  /* carriage return (output) */
    tokSpace = 32,  /* blank (output; dropped by the tokenizer) */
    tokConst = 37,  /* % before and after a constant's 4-byte handle */
    tokName = 38,  /* & before and after a name */
    tokQuote = 39,  /* ' (input text only; strings become constants) */
    tokLParen = 40,  /* ( */
    tokRParen = 41,  /* ) */
    tokLabel = 58,  /* : after a leading label */
    tokSemicolon = 59,  /* ; (index separator) */
    tokPad = 64,  /* @ pad so a constant's handle is at an even offset */
    tokLBracket = 91,  /* [ */
    tokRBracket = 93,  /* ] */
    tokAltLParen = 131,  /* alternative ( (treated like tokLParen; not printed) */
    tokAltRParen = 132,  /* alternative ) (treated like tokRParen; not printed) */
    tokRho = 168,  /* rho (output: object sizes in listings) */
    tokHighMinus = 170,  /* high minus (output: negative numbers) */
    tokComment = 199,  /* lamp before and after a comment */
    tokAssign = 210,  /* left arrow */
    tokBranch = 212,  /* right arrow */
};
typedef UInt8 TokenByte;

enum {
    tNone = 0,
    tChar = 1,
    tInt = 2,
    tFloat = 3,
    tByteBool = 4,
    tTokens = 5,
    tNested = 6,
    tSymbolTable = 7,
    tFunction = 8,
    tWorkspace = 9,
    tValueStack = 10,
    tExecStack = 11,
    tPict = 12,
    tBits = 13,
    tPictureBits = 14,
};
typedef UInt8 APLType;

enum {
    ecDelay = -60,
    ecSemicolon = -52,
    ecRBracket = -51,
    ecRParen = -50,
    ecPendingProduct = -41,
    ecPendingReduceScan = -40,
    ecPendingMonadic = -31,
    ecPendingDyadic = -30,
    ecWaitVarEditor = -23,
    ecWaitFnEditor = -22,
    ecQuoteQuadInput = -21,
    ecSIVisibleLimit = -10,
    ecSIVisibleFirst = -9,
    ecExecute = -7,
    ecQuadInput = -6,
    ecQuadInputEval = -5,
    ecLatent = -2,
    ecImmediate = -1,
    ecCallPending = 0,
    ecFirstLine = 1,
};
typedef SInt16 ExecCode;

/* APLValue.sysId of a system name; CallSystemName dispatches on sysId + assign */
enum {
    sidNone = 0,  /* ordinary object */
    sidIO = 1,  /* ⎕IO: index origin (0 or 1) */
    sidIO_Set = 2,  /* assign to ⎕IO */
    sidTS = 3,  /* ⎕TS: time stamp */
    sidTS_Set = 4,  /* assign to ⎕TS */
    sidCT = 5,  /* ⎕CT: comparison tolerance (absolute) */
    sidCT_Set = 6,  /* assign to ⎕CT */
    sidDM = 7,  /* ⎕DM: diagnostic message */
    sidDM_Set = 8,  /* assign to ⎕DM */
    sidPP = 9,  /* ⎕PP: print precision */
    sidPP_Set = 10,  /* assign to ⎕PP */
    sidUL = 11,  /* ⎕UL: user load (open workspaces) */
    sidUL_Set = 12,  /* assign to ⎕UL */
    sidWA = 13,  /* ⎕WA: workspace available */
    sidWA_Set = 14,  /* assign to ⎕WA */
    sidSI = 15,  /* ⎕SI: state indicator */
    sidSI_Set = 16,  /* assign to ⎕SI */
    sidQuad = 17,  /* ⎕: evaluated input / output */
    sidQuad_Set = 18,  /* assign to ⎕ */
    sidQuoteQuad = 19,  /* ⍞: character input / output */
    sidQuoteQuad_Set = 20,  /* assign to ⍞ */
    sidALX = 21,  /* ⎕ALX: attention latent expression */
    sidALX_Set = 22,  /* assign to ⎕ALX */
    sidELX = 23,  /* ⎕ELX: error latent expression */
    sidELX_Set = 24,  /* assign to ⎕ELX */
    sidLX = 25,  /* ⎕LX: latent expression */
    sidLX_Set = 26,  /* assign to ⎕LX */
    sidEN = 27,  /* ⎕EN: error number */
    sidEN_Set = 28,  /* assign to ⎕EN */
    sidUnnamed1D = 29,  /* not in the name table: read does nothing, assign checks an integer 0..120 and discards it */
    sidUnnamed1D_Set = 30,  /* assign to Unnamed1D */
    sidCR = 31,  /* ⎕CR: canonical representation */
    sidFX = 32,  /* ⎕FX: fix (define) a function */
    sidLC = 33,  /* ⎕LC: line counter */
    sidLC_Set = 34,  /* assign to ⎕LC */
    sidLOAD = 35,  /* ⎕LOAD: load a workspace */
    sidXLOAD = 36,  /* ⎕XLOAD: load a workspace without running quad-LX */
    sidPR = 37,  /* ⎕PR: prompt replacement */
    sidPR_Set = 38,  /* assign to ⎕PR */
    sidPW = 39,  /* ⎕PW: print width */
    sidPW_Set = 40,  /* assign to ⎕PW */
    sidCLIPBOARD = 41,  /* ⎕CLIPBOARD: Mac clipboard (PICT -> bit array) */
    sidCLIPBOARD_Set = 42,  /* assign to ⎕CLIPBOARD */
    sidRL = 43,  /* ⎕RL: random link */
    sidRL_Set = 44,  /* assign to ⎕RL */
    sidSF = 45,  /* ⎕SF: quad-input prompt */
    sidSF_Set = 46,  /* assign to ⎕SF */
    sidNC = 47,  /* ⎕NC: name class */
    sidVR = 48,  /* ⎕VR: visual representation; also used by quad-DEF (same id) */
    sidVERSION = 49,  /* ⎕VERSION: 2 11 31415 from 'APLi' 0; assign is a no-op */
    sidVERSION_Set = 50,  /* assign to ⎕VERSION */
    sidEDIT = 51,  /* ⎕EDIT: open the editor */
    sidDUMP = 52,  /* ⎕DUMP: always errSymbolName */
    sidMAC = 53,  /* ⎕MAC: run 68000 code; id $36 (assign) is errNotInThisVersion */
    sidMAC_Set = 54,  /* assign to quad-MAC: errNotInThisVersion */
    sidDL = 55,  /* ⎕DL: delay (pushes an ecDelay frame) */
    sidRESET = 56,  /* ⎕RESET: clear the state indicator */
    sidSTOP = 57,  /* ⎕STOP: stop vector */
    sidTRACE = 58,  /* ⎕TRACE: trace vector */
    sidLOCK = 59,  /* ⎕LOCK: lock objects */
    sidHIDE = 60,  /* ⎕HIDE: hide objects */
    sidEX = 61,  /* ⎕EX: expunge objects */
    sidNL = 62,  /* ⎕NL: name list */
    sidSVO = 63,  /* ⎕SVO: shared variable offer: errNotInThisVersion */
    sidSVC = 64,  /* ⎕SVC: shared variable control: errNotInThisVersion */
    sidSVR = 65,  /* ⎕SVR: shared variable retract: errNotInThisVersion */
    sidSVQ = 66,  /* ⎕SVQ: shared variable query: errNotInThisVersion */
    sidPICT = 67,  /* ⎕PICT: picture window geometry; read does nothing */
    sidPICT_Set = 68,  /* assign to ⎕PICT */
    sidPORTS = 69,  /* ⎕PORTS: AppleTalk users (NBP lookup); assign does nothing */
    sidPORTS_Set = 70,  /* assign to ⎕PORTS */
};
typedef SInt16 SysNameId;

/* MacAPL error code: 1-based index into STR# 339; 0 = no error */
enum {
    errNone = 0,
    errUnexpected = 1,
    errWSNotFound = 2,
    errWSFull = 3,
    errDefn = 4,
    errLabel = 5,
    errSyntax = 6,
    errIndex = 7,
    errRank = 8,
    errLength = 9,
    errValue = 10,
    errRange = 11,
    errDomain = 12,
    errAttention = 13,
    errEndOfFile = 14,
    errFileNotFound = 15,
    errTimeout = 16,
    errNotInThisVersion = 17,
    errResumedAfterSysErr = 18,
    errTooManyWorkspaces = 19,
    errTooManyEditWindows = 20,
    errInternalStack = 21,
    errIllegalChar = 22,
    errSymbolName = 23,
    errBadFileFormat = 24,
    errLockedObject = 25,
    errSuspendedFunctions = 26,
    errDiskLocked = 27,
    errFileLocked = 28,
    errDiskFull = 29,
    errDiskIO = 30,
    errNotInRuntime = 31,
    errStopPoint = 32,
    errTracePoint = 33,
    errNetNotAvailable = 34,
    errNetLinkLimit = 35,
    errNetError = 36,
};
typedef long APLError;

typedef struct APLBitMatrix APLBitMatrix;
typedef struct TaskRecord TaskRecord;
typedef struct ValueStack ValueStack;
typedef struct ExecPosOperands ExecPosOperands;
typedef struct ExecPosWords ExecPosWords;
typedef struct UDivResult UDivResult;
typedef struct HandleVector HandleVector;
typedef union APLClipboardValue APLClipboardValue;
typedef struct DivResult DivResult;
typedef struct LocalsList LocalsList;
typedef struct SymEntry SymEntry;
typedef struct ExecStack ExecStack;
typedef struct ExecItem ExecItem;
typedef struct LocalEntry LocalEntry;
typedef struct EditRecord EditRecord;
typedef struct APLScalar APLScalar;
typedef struct QuadPictSpec QuadPictSpec;
typedef struct SwitcherInfo SwitcherInfo;
typedef struct APLVector APLVector;
typedef struct ScalarKernelArgs ScalarKernelArgs;
typedef union ExecPos ExecPos;
typedef struct APLFunction APLFunction;
typedef union ExecItemView ExecItemView;
typedef union APLScalarData APLScalarData;
typedef struct APLValue APLValue;
typedef struct FunctionValue FunctionValue;
typedef struct SymbolTable SymbolTable;
typedef struct APLPictValue APLPictValue;
typedef union APLVectorData APLVectorData;
typedef struct Workspace Workspace;

typedef struct APLVector **APLVectorHandle;
typedef struct APLScalar **APLScalarHandle;
typedef struct HandleVector **HandleVectorHandle;
typedef struct Workspace **WorkspaceHandle;
typedef struct ExecStack **ExecStackHandle;
typedef struct FunctionValue **FunctionHandle;
typedef struct APLBitMatrix **APLBitMatrixHandle;
typedef struct ValueStack **ValueStackHandle;
typedef struct APLFunction **APLFunctionHandle;
typedef struct APLValue **APLValueHandle;
typedef struct LocalsList **LocalsListHandle;
typedef union APLClipboardValue **APLClipboardValueHandle;
typedef struct SymbolTable **SymbolTableHandle;
typedef APLError (*SysHandlerPtr)(APLValueHandle value);
typedef APLError PrimHandler(void);
typedef APLError SysHandler(APLValueHandle value);
typedef APLError ScalarKernel(struct ScalarKernelArgs *args);

struct APLValue {  /* Header of every MacAPL value (a Memory Manager handle); shape follows at +$10, data at +$10+4*rank */
    long size;  /* +$0 logical size: $10 + 4*rank + data bytes */
    ValueFlags flags;  /* +$4 */
    ValueFlags2 flags2;  /* +$5 */
    short reserved;  /* +$6 */
    Handle name;  /* +$8 C-string name handle, 0 for a temporary */
    APLType type;  /* +$C */
    unsigned char rank;  /* +$D */
    SysNameId sysId;  /* +$E system-name id (0 = ordinary) */
};  /* $10 bytes */

struct APLBitMatrix {  /* Rank-2 tBits / tPictureBits value: header, rows, cols, a QuickDraw BitMap, then the bits ($26-byte prefix) */
    struct APLValue hdr;  /* +$0 */
    long rows;  /* +$10 shape[0] */
    long cols;  /* +$14 shape[1] */
    BitMap map;  /* +$18 baseAddr = &bits (re-set while locked), rowBytes = ((cols+15)/16)*2, bounds = 0,0,rows,cols */
    unsigned char bits[2];  /* +$26 first bytes of the bit image */
};  /* $28 bytes */

struct QuadPictSpec {  /* quad-PICT: picture window placement; elements 5 and 6 are stored but never read (defaults 0 and 2) */
    short top;  /* +$0 MoveWindow v (global) */
    short left;  /* +$2 MoveWindow h (global) */
    short height;  /* +$4 SizeWindow h; 0 = keep the size */
    short width;  /* +$6 SizeWindow w; 0 = keep the size */
    short unused4;  /* +$8 never read */
    short unused5;  /* +$A never read */
};  /* $C bytes */

struct ExecPosWords {
    short hi;  /* +$0 < 0: suspended line */
    short lo;  /* +$2 ecCallPending: argument count */
};  /* $4 bytes */

struct ExecPosOperands {
    short zero;  /* +$0 */
    TokenByte right;  /* +$2 product: function right of '.' */
    TokenByte left;  /* +$3 product / reduce-scan: function left of the operator */
};  /* $4 bytes */

union ExecPos {
    long n;  /* +$0 byte position in the line (counting down), Ticks deadline (ecDelay), ... */
    struct ExecPosWords w;  /* +$0 */
    struct ExecPosOperands op;  /* +$0 */
};  /* $4 bytes */

struct ExecItem {
    APLValueHandle handle;  /* +$0 tokenized line, function, or 0 */
    ExecCode code;  /* +$4 n>=1 function line n; 0 call pending; -1 immediate; -2 latent (ELX/ALX); -5/-6 quad input; -7 execute; FFEB quote-quad; FFEA/FFE9 editor wait; FFE2/FFE1 pending dyadic/monadic; FFD8 reduce/scan; FFD7 product; FFCE/FFCD/FFCC ) ] ; markers; FFC4 quad-DL timer */
    union ExecPos pos;  /* +$6 byte position in the line, counting down; -1 = suspended (reused by some codes) */
    unsigned char a;  /* +$A primitive/operator char, saved depth, or branch-taken flag */
    unsigned char b;  /* +$B saved outer depth or number of lines */
};  /* $C bytes */

struct TaskRecord {  /* MacAPL open-workspace task; gTasks[4] at A5-$ED0, current index gCurTask (A5-$ED2) */
    WorkspaceHandle wsRoot;  /* +$0 type-9 workspace value: [0] $Wsy symbol table, [1] $WSI exec stack, [2] $Wos value stack; 0 = slot free */
    WindowPtr window;  /* +$4 session window (= &windowRecord) */
    WindowRecord windowRecord;  /* +$8 storage passed to GetNewWindow; window == &windowRecord */
    TEHandle te;  /* +$A4 session TextEdit record */
    long inputMode;  /* +$A8 1 = accepting keyboard/paste input */
    long outputMode;  /* +$AC 1 session window, 6 capture into captureHandle, 7 printer */
    Handle inputQueue;  /* +$B0 type-ahead buffer (+4 count, +$C read pos, +$10 data) */
    Handle outputBuffer;  /* +$B4 pending output, flushed into te */
    Handle inputLine;  /* +$B8 "$Wst" char vector of the line being typed */
    unsigned char pad_BC[20];  /* +$BC not used by the code */
    Handle captureHandle;  /* +$D0 output target for outputMode 6 (builds quad-DM) */
    unsigned char fileInfoValid;  /* +$D4 $FF at creation [inferred] */
    unsigned char pad_D5[1];  /* +$D5 not used by the code */
    OSType fileType;  /* +$D6 'APLw' */
    short fileVRefNum;  /* +$DA [inferred] */
    short fileVersion;  /* +$DC [inferred] */
    Str63 wsName;  /* +$DE workspace name (Pascal string) */
    short zoomTop;  /* +$11E saved user state for zoom */
    short zoomLeft;  /* +$120 */
    long zoomHeight;  /* +$122 */
    long zoomWidth;  /* +$126 */
    long editWindowIndex;  /* +$12A edit window owned by this workspace, -1 = none */
    WindowPtr siWindow;  /* +$12E State Indicator window, 0 = closed */
    ControlHandle siSpeedControl;  /* +$132 SI 'Speed' slider (CNTL 321) */
    ControlHandle hScroll;  /* +$136 */
    ControlHandle vScroll;  /* +$13A */
    long quadIO;  /* +$13E */
    extended80 quadCT;  /* +$142 absolute comparison tolerance */
    long quadPP;  /* +$14C */
    long quadPW;  /* +$150 output wraps at this column */
    extended80 quadRL;  /* +$154 RandomX seed */
    long quadTT;  /* +$15E set to 60 by NewWorkspace ($2B0328); never read */
    unsigned char pad_162[8];  /* +$162 not used by the code */
    Handle quadSF;  /* +$16A quad-input prompt text */
    struct QuadPictSpec quadPICT;  /* +$16E quad-PICT: picture window top, left, height, width (+2 unused words) */
    unsigned char pad_17A[4];  /* +$17A not used by the code */
    short valueDepth;  /* +$17E value-stack depth of the current (sub)expression */
    short execDepth;  /* +$180 execution (control) stack depth */
    struct ExecItem latentItem;  /* +$182 saved item for the latent / immediate line */
    short reserved_18E;  /* +$18E written only by NewWorkspaceTask ($50B4E), cleared with valueDepth and execDepth; never read in 2.11 */
    unsigned char *lineEnd;  /* +$190 last byte of the line being executed */
    unsigned char *lineCur;  /* +$194 current/first byte of the line being executed */
    TaskFlags flags;  /* +$198 */
    unsigned char pad_199[1];
};  /* $19A bytes */

struct ValueStack {  /* $Wos operand stack: rank-1 value of type tValueStack */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 */
    APLValueHandle items[1];  /* +$14 items[count] */
};  /* $18 bytes */

struct UDivResult {  /* Consulair 32-bit divide result: quotient in D1, remainder in D0 (LDIVx / LMODx) */
    unsigned long quot;  /* +$0 D1 */
    unsigned long rem;  /* +$4 D0 */
};  /* $8 bytes */

struct HandleVector {  /* Rank-1 vector of handles: workspace [symbols, execStack, valueStack], function [locals, header, lines...] */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 */
    Handle items[3];  /* +$14 items[count] (declared with 3, the workspace size) */
};  /* $20 bytes */

union APLVectorData {
    long i[16];  /* +$0 tInt elements */
    short s[32];  /* +$0 low/high words of tInt elements */
    unsigned char c[64];  /* +$0 tChar / tByteBool elements */
    extended80 x[6];  /* +$0 tFloat elements */
    Handle h[16];  /* +$0 tNested element handles */
};  /* $40 bytes */

struct APLVector {  /* Rank-1 value: header, length at +$10, elements from +$14 (arrays declared with a fixed size) */
    struct APLValue hdr;  /* +$0 */
    long len;  /* +$10 shape[0] */
    union APLVectorData data;  /* +$14 elements */
};  /* $54 bytes */

struct APLPictValue {  /* tPict value: rank 2 (picture frame height, width), data = the PicHandle */
    struct APLValue hdr;  /* +$0 */
    long rows;  /* +$10 */
    long cols;  /* +$14 */
    PicHandle pic;  /* +$18 the QuickDraw picture */
};  /* $1C bytes */

union APLClipboardValue {  /* The quad-CLIPBOARD value: a picture bit matrix or a char vector */
    struct APLBitMatrix pict;  /* +$0 tPictureBits / tBits rank 2 */
    struct APLVector text;  /* +$0 tChar rank 1 */
    struct APLPictValue picture;  /* +$0 tPict */
};  /* $54 bytes */

struct DivResult {  /* Consulair 32-bit divide result: quotient in D1, remainder in D0 (LDIVx / LMODx) */
    long quot;  /* +$0 D1 */
    long rem;  /* +$4 D0 */
};  /* $8 bytes */

struct LocalEntry {  /* One local of a function: its own variable object. Flags on the variable: vfFnRightArg / vfFnLeftArg / vfFnResult mark the header names; vfLocked marks a label (its value survives the return) */
    APLValueHandle var;  /* +$0 the local's variable (name, value); LookupName finds it while the function is active */
    long unknown4;  /* +$4 never read by InterpStep */
};  /* $8 bytes */

struct LocalsList {  /* type-7 value: the locals of a function (header names, ;-locals, labels) */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 number of entries */
    struct LocalEntry entries[1];  /* +$14 entries[count] */
};  /* $1C bytes */

struct SymEntry {  /* Symbol-table entry; the table is sorted by key, then by the rest of the name */
    APLValueHandle value;  /* +$0 named object (its name handle is value->name) */
    unsigned long key;  /* +$4 first 4 name bytes, big-endian, zero-padded; upper-cased for quad names */
};  /* $8 bytes */

union ExecItemView {  /* ExecItem fields, or the three longs a struct assignment copies */
    struct ExecItem f;  /* +$0 fields */
    unsigned long raw[3];  /* +$0 longs at +0, +4, +8 */
};  /* $C bytes */

struct ExecStack {  /* $WSI control (execution) stack: rank-1 value of type tExecStack */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 shape[0] = number of frames */
    union ExecItemView items[1];  /* +$14 items[count]; top = items[count-1] */
};  /* $20 bytes */

struct EditRecord {  /* MacAPL edit window (function or character-vector editor); gEdits[4] at A5-$862, index gCurEdit */
    Handle value;  /* +$0 object being edited; 0 = free slot */
    unsigned char pad_4[16];  /* +$4 not used by the code */
    WindowPtr window;  /* +$14 = &windowRecord */
    WindowRecord windowRecord;  /* +$18 */
    TEHandle te;  /* +$B4 */
    short zoomTop;  /* +$B8 saved user state for zoom */
    short zoomLeft;  /* +$BA */
    long zoomHeight;  /* +$BC */
    long zoomWidth;  /* +$C0 */
    long ownerTask;  /* +$C4 index into gTasks */
    ControlHandle hScroll;  /* +$C8 */
    ControlHandle vScroll;  /* +$CC */
    unsigned char flags;  /* +$D0 $80 modified, $40 zoomed */
    unsigned char pad_D1[1];
};  /* $D2 bytes */

union APLScalarData {
    long i;  /* +$0 tInt */
    extended80 x;  /* +$0 tFloat */
    unsigned char c;  /* +$0 tChar / tByteBool */
};  /* $A bytes */

struct APLScalar {  /* Rank-0 value: header, then the element at +$10 */
    struct APLValue hdr;  /* +$0 */
    union APLScalarData v;  /* +$10 the element */
};  /* $1A bytes */

struct SwitcherInfo {  /* [inferred] record at *$282 as used by SetSwitcherBackground; only +$24 is known */
    unsigned char pad_0[36];  /* +$0 not used by the code */
    Handle appInfo;  /* +$24 *appInfo + 6 = long: application is in the background */
};  /* $28 bytes */

struct ScalarKernelArgs {  /* Built by ScalarDyadic, filled by SelectScalarKernel (resultType), read by the kernels (Dy*, ScalarKernel*) */
    long resultType;  /* +$0 APLType chosen by SelectScalarKernel */
    void *dst;  /* +$4 result data (a BitMap for tBits) */
    long dstIndex;  /* +$8 */
    long dstStep;  /* +$C set to 1 */
    long leftType;  /* +$10 */
    void *leftData;  /* +$14 */
    long leftIndex;  /* +$18 */
    long leftStep;  /* +$1C 0 = scalar (extended), 1 */
    long rightType;  /* +$20 */
    void *rightData;  /* +$24 */
    long rightIndex;  /* +$28 */
    long rightStep;  /* +$2C 0 = scalar (extended), 1 */
    long count;  /* +$30 number of result elements */
};  /* $34 bytes */

struct APLFunction {  /* type-8 value: count = number of lines + 2; lines are tokenized (type 5) */
    struct APLValue hdr;  /* +$0 name = the function's name; flags vfFnLeftArg/vfFnRightArg/vfFnResult = header shape */
    long count;  /* +$10 2 + number of lines */
    SymbolTableHandle locals;  /* +$14 items[0] */
    Handle header;  /* +$18 items[1]: plain handle, not a value: [len][result] [len][left arg] [len][right arg] (len 0 = none), then the locals as ";A;B" */
    APLValueHandle lines[1];  /* +$1C items[2..]: lines[n-1] = line n (InterpStep reads +$18 + 4*n) */
};  /* $20 bytes */

struct FunctionValue {  /* Defined function (tFunction): count = lines + 2 */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 */
    SymbolTableHandle locals;  /* +$14 [0] local symbol table */
    Handle header;  /* +$18 [1] header names */
    APLValueHandle lines[1];  /* +$1C [2..] tokenized lines (tTokens): lines[k-1] is line k */
};  /* $20 bytes */

struct SymbolTable {  /* $Wsy / function locals: rank-1 value of type tSymbolTable */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 number of entries */
    struct SymEntry entries[1];  /* +$14 entries[count] */
};  /* $1C bytes */

struct Workspace {  /* Workspace root object (type tWorkspace, shape 3) */
    struct APLValue hdr;  /* +$0 */
    long count;  /* +$10 3 */
    SymbolTableHandle symbols;  /* +$14 $Wsy global symbol table */
    ExecStackHandle execStack;  /* +$18 $WSI */
    ValueStackHandle valueStack;  /* +$1C $Wos */
};  /* $20 bytes */

