/* MacAPL.h - what every Consulair source file of MacAPL includes: the Consulair
 * Toolbox headers (with the corrections MacAPL's code needs, see README.md), the
 * low-memory globals, MacAPL's own records, then Globals.h and Protos.h.
 *
 * Layouts are the binary's ("+$n" is a field's offset); names follow
 * Reconstructed/include/MacAPLTypes.h where the Consulair files agree with it.
 * Field types are what the compiled code shows: char vs unsigned char and short vs
 * long change the code, so a type here is the one every converted file compiles to
 * MacAPL's bytes with.
 */
#ifndef MacAPLLoaded
#define MacAPLLoaded

/* first: the link names that give MacAPL's jump-table order (link/fit_names.py) */
#include "LinkNames.h"

/* ALRT resources: the alerts MacAPL shows (Alert/CautionAlert ids). Tagged, and here
   near the top: Consulair defines none of an enum's constants, without a word, when the
   enum is untagged, or when it comes after the Toolbox headers below (cause not found) */
enum AlertID {
    kAlertAbout = 314,              /* About MacAPL: version, serial, licence (DITL 315) */
    kAlertSaveChanges = 326,        /* "Save ... before closing?": in the key file, not in MacAPL */
    kAlertDiscardEdits = 328,       /* Undo: close the editor without applying the changes */
    kAlertMessage = 337,            /* a message in ^0 (ShowErrorAlert) */
    kAlertCantEdit = 344,           /* "Can't edit this object - ^0" */
    kAlertNoPrinter = 348,          /* "Can't start printing": no printer driver file */
    kAlertCantDefine = 349,         /* "Can't define the function - ^0. Change line ^1" */
    kAlertBadUserName = 352         /* network name blank or too long; unused */
};

/* DLOG resources: MacAPL's dialogs (GetNewDialog ids) */
enum DialogID {
    kDialogEditObject = 331,        /* Edit Object...: choose or name an object */
    kDialogPrintObjects = 339,      /* Print Objects...: choose the objects */
    kDialogPrinting = 340,          /* "Printing in progress" (Pause, Continue, Cancel) */
    kDialogPageFormat = 342,        /* Page Format: listing options and heading */
    kDialogNoReference = 343,       /* "Can't locate the reference file" */
    kDialogCopyObjects = 345,       /* Copy Objects...: choose the objects to copy */
    kDialogCopyFrom = 346,          /* the prompt shown over Standard File for Copy Objects */
    kDialogObjectList = 347,        /* Erase, Lock or Hide Objects...: "Select the objects to ^0" */
    kDialogNetworkSetup = 350,      /* AppleTalk or serial port, user name; unused */
    kDialogNetworkMessage = 351     /* send a message to network users; unused */
};


/* ---- Macdefs.h, replaced --------------------------------------------------------
 * Consulair's Macdefs.h makes Rect two Points and reaches the sides through macros:
 *   #define top topLeft.v   #define left topLeft.h   (bottom, right likewise)
 * Those macros rewrite every identifier top/left/bottom/right, and MacAPL's code is
 * full of locals called left and right (the APL arguments) and of fields called top
 * and left (QuadPictSpec). So this header defines what Macdefs.h defines, with Rect's
 * four sides as plain fields (same layout, same code), and sets MacdefsLoaded so that
 * the other Consulair headers don't include Macdefs.h. */
#define MacdefsLoaded
typedef char *Ptr;
typedef char **Handle;
typedef long (*ProcPtr)();
typedef struct { char count; char s[255]; } Str255;
typedef struct Point { short v, h; } Point;
typedef struct Rect { short top, left, bottom, right; } Rect;

/* ---- the Consulair Toolbox headers ---------------------------------------------- */
#include "Quickdraw.h"
#include "Window.h"
#include "TextEdit.h"
#include "Events.h"
#include "Menu.h"
#include "Control.h"
#include "Dialog.h"
#include "Memory.h"
#include "Resource.h"
#include "Packages.h"
#include "Font.h"
#include "MiscMgr.h"
#include "SANE.H"
#include "PBDefs.h"
#include "HFSdefs.h"

/* Dialog.h turns the old spelling DisposDialog into the trap DisposeDialog; MacAPL's
 * DisposDialog is the library's C routine (a jsr, not the trap), so the old spelling
 * must stay itself. */
#undef DisposDialog

/* Packages.h's SFReply ends in Namelength, Name[63]; MacAPL's code (and Corrections.h)
 * calls the name fName. MacAPL passes reply.fName to BlockMove, so it is the whole
 * 64-byte Pascal string. */
#undef SFReply
typedef struct SFReply {
    char good, copy;                    /* +$0 */
    long fType;                         /* +$2 */
    short vRefNum, version;             /* +$6 */
    char fName[64];                     /* +$A */
} SFReply;

/* ListMan.h declares LGetSelect, LClick, LNextCell, LSearch as char; MacAPL's code tests
 * their results as words (tst.w; char would be tst.b: CODE 11 differs with char), so
 * the header's declarations are renamed away and these are declared short. */
#define LGetSelect LGetSelect_char
#define LClick LClick_char
#define LNextCell LNextCell_char
#include "ListMan.h"
#undef LGetSelect
#undef LClick
#undef LNextCell
extern short LGetSelect();
extern short LClick();
extern short LNextCell();

/* Events.h's EventRecord has a signed when; IsDoubleClick (CODE 1) compares the
 * times unsigned (bls; CODE 1 differs with long), and the other files compile the same
 * either way. */
#undef EventRecord
typedef struct EventRecord {
    short what;                         /* +$0 */
    long message;                       /* +$2 */
    unsigned long when;                 /* +$6 */
    Point where;                        /* +$A */
    short modifiers;                    /* +$E */
} EventRecord;

/* MiscMgr.h's ScrapStuff is a macro for struct __SC */
typedef ScrapStuff *PScrapStuff;

/* Print.h declares the Print Manager as pascal externals (arguments on the stack).
 * MacAPL calls the Print Manager through the library as C (arguments in D0, D1, ...):
 * PrOpen and PrClose by those names, the others through the library's ...Glue entry
 * points. So Print.h's declarations are renamed away and only its records are used
 * (for PrOpen/PrClose, which take no arguments, the pascal form happens to compile the
 * same). Print.h also uses an undefined TPStr80. */
#define TPStr80 TStr80 *
#define PrOpen PrOpen_pascal
#define PrClose PrClose_pascal
#define PrintDefault PrintDefault_pascal
#define PrValidate PrValidate_pascal
#define PrStlDialog PrStlDialog_pascal
#define PrJobDialog PrJobDialog_pascal
#define PrJobMerge PrJobMerge_pascal
#define PrOpenDoc PrOpenDoc_pascal
#define PrOpenPage PrOpenPage_pascal
#define PrClosePage PrClosePage_pascal
#define PrCloseDoc PrCloseDoc_pascal
#define PrPicFile PrPicFile_pascal
#define PrError PrError_pascal
#define PrSetError PrSetError_pascal
#define PrDrvrOpen PrDrvrOpen_pascal
#define PrDrvrClose PrDrvrClose_pascal
#define PrCtlCall PrCtlCall_pascal
#define PrDrvrDCE PrDrvrDCE_pascal
#define PrDrvrVers PrDrvrVers_pascal
#include "Print.h"
#undef PrOpen
#undef PrClose
#undef PrintDefault
#undef PrValidate
#undef PrStlDialog
#undef PrJobDialog
#undef PrJobMerge
#undef PrOpenDoc
#undef PrOpenPage
#undef PrClosePage
#undef PrCloseDoc
#undef PrPicFile
#undef PrError
#undef PrSetError
#undef PrDrvrOpen
#undef PrDrvrClose
#undef PrCtlCall
#undef PrDrvrDCE
#undef PrDrvrVers
extern long C_PrJobDialog();
extern GrafPtr C_PrOpenDoc();

/* other Toolbox and library glue MacAPL calls as C functions with a non-int result */
extern short TEToScrap();
extern short TEFromScrap();
extern void CtoPStr();
extern void PtoCStr();
extern void StringToNum();
extern void str2dec();
extern void Signal();

/* Toolbox records the Consulair headers don't have */
typedef Handle StringHandle;
typedef struct DateTimeRec {
    short year, month, day, hour, minute, second, dayOfWeek;
} DateTimeRec;
typedef struct AppFile {                /* a Finder entry in AppParmHandle */
    short vRefNum;                      /* +$0 */
    long fType;                         /* +$2 */
    short versNum;                      /* +$6 */
    unsigned char fName[256];           /* +$8 */
} AppFile;
typedef struct AddrBlock { short aNet; unsigned char aNode, aSocket; } AddrBlock;
typedef struct NamesTableEntry {        /* NBP names-table entry */
    Ptr qNext;                          /* +$0 */
    AddrBlock nteAddress;               /* +$4 */
    char nteData[100];                  /* +$8 entity name: object, type, zone */
} NamesTableEntry;
typedef struct NetPB {                  /* .MPP / .ATP control call (CODE 46) */
    Ptr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    Ptr ioCompletion;
    short ioResult;                     /* +$10 */
    char *ioNamePtr;
    short ioVRefNum;
    short ioRefNum;                     /* +$18 */
    short csCode;                       /* +$1A */
    union {
        struct { char interval, count; Ptr ntQElPtr; char verifyFlag; } reg;
        struct { char unused[2]; Ptr entityPtr; } rem;
        struct { unsigned char atpSocket; char unused; AddrBlock addrBlock; } skt;
        struct { char interval, count; Ptr entityPtr; Ptr retBuffPtr; short retBuffSize;
                 short maxToGet; short numGotten; } look;
        char filler[20];
    } u;                                /* +$1C */
} NetPB;

/* ---- low-memory globals ---------------------------------------------------------- */
#define MonkeyLives (*(short *)0x100)
#define ApplLimit (*(long *)0x130)
#define Ticks (*(unsigned long *)0x16A)
#define SPConfig (*(unsigned char *)0x1FB)
#define Time (*(unsigned long *)0x20C)
#define SwitcherGlobals (*(struct SwitcherInfo **)0x282)
#define ROM85 (*(short *)0x28E)
#define PortBUse (*(char *)0x291)
#define Key1Trans (*(long *)0x29E)
#define DoubleTime (*(long *)0x2F0)
#define Lo3Bytes (*(long *)0x31A)
#define PrintErr (*(short *)0x944)
#define ResErr (*(short *)0xA60)
#define TEScrpLength (*(short *)0xAB0)
#define TEScrpHandle (*(Handle *)0xAB4)
#define AppParmHandle (*(Handle *)0xAEC)

/* ---- MacAPL's records -------------------------------------------------------------- */

/* The header of every value (a Memory Manager handle). The flag bytes at +$4 and +$5
 * are bit fields, laid out from the most significant bit (btst/bset in the code);
 * their 32-bit unit ends at +$8. NewValue clears the whole flag long with
 * ((long *)p)[1] = 0. The shape follows at +$10, the data at VData(p). shape is
 * unsigned: CODE 14 and CODE 17 differ with a signed shape (LMULU, bcs/bhi), and every
 * other file tried compiles the same either way, except CODE 23, which reads a scalar's
 * element at +$10 as a signed shape[0] (use APLScalar's v.i there). */
typedef struct APLValue {
    long size;                          /* +$0 $10 + 4*rank + data bytes */
    unsigned temporary : 1;             /* +$4 bit 7 (vfTemporary) */
    unsigned hasChildren : 1;           /*     bit 6 */
    unsigned locked : 1;                /*     bit 5 */
    unsigned hidden : 1;                /*     bit 4 */
    unsigned system : 1;                /*     bit 3 */
    unsigned fnResult : 1;              /*     bit 2 */
    unsigned fnRightArg : 1;            /*     bit 1 */
    unsigned fnLeftArg : 1;             /*     bit 0 */
    unsigned f2bit7 : 1;                /* +$5 bit 7 */
    unsigned f2bit6 : 1;                /*     bit 6 */
    unsigned trace : 1;                 /*     bit 5 (vf2Trace) */
    unsigned f2bit4 : 1;                /*     bit 4 */
    unsigned stop : 1;                  /*     bit 3 (vf2Stop) */
    unsigned f2bit2 : 1;                /*     bit 2 */
    unsigned noValue : 1;               /*     bit 1 (vf2NoValue) */
    unsigned permanent : 1;             /*     bit 0 (vf2Permanent) */
    Handle name;                        /* +$8 C-string name handle, 0 for a temporary */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E system-name id (0 = ordinary) */
    unsigned long shape[1];             /* +$10 shape[rank] */
} APLValue, **APLValueHandle;

/* The first data byte. MacAPL computes the offset with byte arithmetic, $10 + (byte)
 * (rank << 2). VData gives a char *; UVData the same address as an unsigned char *,
 * which compiles differently where the result is used as one (CODE 45: casting VData's
 * char * instead adds a movea through A0). */
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))
#define UVData(p) ((unsigned char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

/* Composite values: the 16-byte header, then their own fields. */
typedef struct APLVector {              /* rank-1 value */
    char hdr[0x10];
    unsigned long len;                  /* +$10 shape[0] */
    long i[1];                          /* +$14 elements */
} APLVector, **APLVectorHandle;
typedef struct APLScalar {              /* rank-0 value */
    char hdr[0x10];
    union { long i; extended x; char c; } v;    /* +$10 the element */
} APLScalar, **APLScalarHandle;
typedef struct APLPictValue {           /* tPict: rank 2, then the PicHandle */
    char hdr[0x10];
    long rows, cols;                    /* +$10 */
    PicHandle pic;                      /* +$18 */
} APLPictValue;
typedef struct SymEntry {               /* symbol-table entry, sorted by key */
    APLValueHandle value;               /* +$0 */
    unsigned long key;                  /* +$4 first 4 name bytes, big-endian */
} SymEntry;
typedef struct SymbolTable {            /* tSymbolTable: $Wsy, function locals */
    char hdr[0x10];
    long count;                         /* +$10 */
    SymEntry entries[1];                /* +$14 */
} SymbolTable, **SymbolTableHandle;
typedef struct LocalEntry {             /* one local of a function */
    APLValueHandle var;                 /* +$0 */
    long unknown4;                      /* +$4 */
} LocalEntry;
typedef struct APLFunction {            /* tFunction: count = lines + 2 */
    char hdr[0x10];
    long count;                         /* +$10 */
    APLValueHandle locals;              /* +$14 items[0], the local symbol table */
    Handle header;                      /* +$18 items[1], header names */
    APLValueHandle lines[1];            /* +$1C items[2..]: lines[k-1] is line k */
} APLFunction, **APLFunctionHandle;
/* The same record seen as an array from +$18 indexed by line number (lines[n] is line n,
 * lines[0] the header slot): InterpStep (CODE 1) reads line n at +$18 + 4*n, and with
 * APLFunction's lines[n - 1] (at +$1C) the compiler keeps the subtraction. */
typedef struct APLFunctionLines {
    char hdr[0x18];
    APLValueHandle lines[1];            /* +$18 lines[n] is line n */
} APLFunctionLines, **APLFunctionLinesHandle;
typedef struct Workspace {              /* tWorkspace root: [symbols, exec, values] */
    char hdr[0x10];
    long count;                         /* +$10 3 */
    APLValueHandle symbols;             /* +$14 $Wsy */
    APLValueHandle execStack;           /* +$18 $WSI */
    APLValueHandle valueStack;          /* +$1C $Wos */
} Workspace, **WorkspaceHandle;

/* A control-stack frame (12 bytes; struct assignment copies three longs). */
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 tokenized line, function, or 0 */
    short code;                         /* +$4 ExecCode */
    long pos;                           /* +$6 byte position, counting down (or operands) */
    char a;                             /* +$A primitive/operator char, saved depth, flag:
                                         * signed (CODE 4 and 21 differ with unsigned char;
                                         * the other files compile the same either way) */
    char b;                             /* +$B */
} ExecItem;
typedef struct ValueStack {             /* $Wos: tValueStack */
    char hdr[0x10];
    unsigned long count;                /* +$10 unsigned: the pops test count <= 0 as bhi */
    APLValueHandle items[1];            /* +$14 */
} ValueStack;
typedef struct ExecStack {              /* $WSI: tExecStack */
    char hdr[0x10];
    unsigned long count;                /* +$10 */
    ExecItem items[1];                  /* +$14 */
} ExecStack;

/* Type-ahead and output queues (TaskRecord.inputQueue, .outputBuffer). data is plain
 * char: GetInputChar returns data[...] as a long through ext.w/ext.l. */
typedef struct CharQueue {
    long unused0;
    long count;                         /* +$4 characters not yet read */
    long writePos;                      /* +$8 */
    long readPos;                       /* +$C */
    char data[1];                       /* +$10 */
} CharQueue;

/* quad-PICT: picture window placement */
typedef struct QuadPictSpec {
    short top, left, height, width;     /* +$0 */
    short unused4, unused5;             /* +$8 stored, never read */
} QuadPictSpec;

/* An open workspace; gTasks[4], the current one CurTask. Bit fields at +$198 from
 * the most significant bit (a trailing bit-field unit takes 2 bytes, so the record
 * stays $19A bytes). */
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 tWorkspace value; 0 = slot free */
    WindowPtr window;                   /* +$4 session window (= &windowRecord) */
    WindowRecord windowRecord;          /* +$8 */
    TEHandle te;                        /* +$A4 */
    long inputMode;                     /* +$A8 1 = accepting keyboard/paste input */
    long outputMode;                    /* +$AC 1 window, 6 capture, 7 printer */
    Handle inputQueue;                  /* +$B0 CharQueue */
    Handle outputBuffer;                /* +$B4 CharQueue */
    APLValueHandle inputLine;           /* +$B8 "$Wst" line being typed */
    char pad_BC[0xD0 - 0xBC];
    Handle captureHandle;               /* +$D0 output target for outputMode 6 */
    SFReply fileInfo;                   /* +$D4 the workspace file; fName is its name */
    Point zoomPos;                      /* +$11E saved user state for zoom */
    long zoomWidth;                     /* +$122 */
    long zoomHeight;                    /* +$126 */
    long editWindowIndex;               /* +$12A -1 = none */
    WindowPtr siWindow;                 /* +$12E State Indicator window */
    ControlHandle siSpeedControl;       /* +$132 */
    ControlHandle hScroll;              /* +$136 */
    ControlHandle vScroll;              /* +$13A */
    long quadIO;                        /* +$13E */
    extended quadCT;                    /* +$142 */
    long quadPP;                        /* +$14C */
    long quadPW;                        /* +$150 */
    extended quadRL;                    /* +$154 */
    long quadTT;                        /* +$15E */
    char pad_162[0x16A - 0x162];
    APLValueHandle quadSF;              /* +$16A */
    QuadPictSpec quadPICT;              /* +$16E */
    char pad_17A[0x17E - 0x17A];
    short valueDepth;                   /* +$17E */
    short execDepth;                    /* +$180 */
    ExecItem latentItem;                /* +$182 */
    short reserved18E;                  /* +$18E */
    char *lineEnd;                      /* +$190 last byte of the line being executed */
    char *lineCur;                      /* +$194 current byte */
    unsigned noResultDisplay : 1;       /* +$198 bit 7 (TF_NO_RESULT_DISPLAY) */
    unsigned modified : 1;              /*       bit 6 */
    unsigned zoomed : 1;                /*       bit 5 */
    unsigned init : 1;                  /*       bit 4 */
    unsigned flag3 : 1;                 /*       bit 3 (only ever cleared) */
    unsigned linePending : 1;           /*       bit 2 */
};
#define CurTask (gTasks[gCurTask])

/* An edit window (function or variable editor); gEdits[4], $D2 bytes. */
struct EditRecord {
    APLValueHandle value;               /* +$0 object being edited; 0 = free */
    char pad_4[0x14 - 0x4];
    WindowPtr window;                   /* +$14 = &windowRecord */
    WindowRecord windowRecord;          /* +$18 */
    TEHandle te;                        /* +$B4 */
    Point zoomPos;                      /* +$B8 */
    long zoomWidth;                     /* +$BC */
    long zoomHeight;                    /* +$C0 */
    long ownerTask;                     /* +$C4 index into gTasks */
    ControlHandle hScroll;              /* +$C8 */
    ControlHandle vScroll;              /* +$CC */
    unsigned modified : 1;              /* +$D0 bit 7 */
    unsigned zoomed : 1;                /*       bit 6 */
};

/* the Print dialog's options (gPrintFlags), from the most significant bit */
struct PrintFlags {
    unsigned pageNumbers : 1;
    unsigned values : 1;
    unsigned shapes : 1;
    unsigned date : 1;
    unsigned newPage : 1;
    unsigned wsName : 1;
};

/* the record at *$282 (SetSwitcherBackground) */
struct SwitcherInfo {
    char pad0[0x24];
    Handle appInfo;                     /* +$24 */
};

/* Leptonic's own decimal record for the FOB2D glue X2Dec (CODE 45): 24 bytes, the sign
 * a word tested as & 0xFF00, the digit count a signed char, 19 digits. SANE's decimal
 * (SaneTypes.h: 26 bytes, char sign, unsigned char length, 20 digits) is the one
 * str2dec/dec2num use (CODE 16). */
typedef struct XDecimal {
    short sgn;                          /* +$0 the sign in the high byte */
    short exp;                          /* +$2 */
    struct { char length, text[19]; } sig;      /* +$4 */
} XDecimal;

/* the scalar-function kernels' argument block (ScalarDyadic, SelectScalarKernel) */
typedef struct ScalarKernelArgs {
    long resultType;                    /* +$00 */
    char *dst;                          /* +$04 */
    long dstIndex;                      /* +$08 */
    long dstStep;                       /* +$0C */
    long leftType;                      /* +$10 */
    char *leftData;                     /* +$14 */
    long leftIndex;                     /* +$18 */
    long leftStep;                      /* +$1C */
    long rightType;                     /* +$20 */
    char *rightData;                    /* +$24 */
    long rightIndex;                    /* +$28 */
    long rightStep;                     /* +$2C */
    long count;                         /* +$30 */
} ScalarKernelArgs;

/* one axis of an indexing (CODE 21) */
typedef struct AxisDesc {
    long *data;
    long count;
    long pos;
    APLValueHandle index;
    long stride;
} AxisDesc;

/* CompileFunctionText's header-parsing state (CODE 22): five one-bit fields from the
 * most significant bit, cleared from bit 3 up */
struct HeaderState {
    unsigned hasResult : 1;             /* bit 7 */
    unsigned bit6 : 1;
    unsigned bit5 : 1;
    unsigned bit4 : 1;
    unsigned locals : 1;                /* bit 3 */
};

#include "Globals.h"
#include "Protos.h"

#endif
