/* Globals.h - an extern for every A5 global of MacAPL (Globals.c defines them, in this
 * order, as one module), with the type MacAPL's code uses it with. Needs MacAPL.h's
 * types (MacAPL.h includes this file).
 *
 * Where the Consulair files declared a global differently, the type here is one that
 * every file tried compiles to the same bytes with (noted); pointer types must also
 * match how a file assigns and compares the global, since Consulair stops on an
 * "Incompatible Pointer Assignment" (a cast in the file then says what it stores).
 * Globals.c itself does not include this file: it defines each global as an untyped
 * block of the size its A5 offset leaves it (see link/make_globals.py).
 */
#ifndef GlobalsLoaded
#define GlobalsLoaded

extern char gCopyright[54];                  /* A5-$12BC the copyright notice the A5 world starts with; not referenced */
extern short gNoKeyFile;                     /* A5-$1286 −1 if "MacAPL Key" is missing (runtime/free mode) */
extern EventRecord gEvent;                   /* A5-$1284 EventRecord (what, then message −$1282, when −$127E, where −$127A, ... */
extern EventRecord gPrevEvent;               /* A5-$1274 copy of the previous event */
extern WindowPtr gEventWindow;               /* A5-$1264 Window from `FindWindow`/update; also the current task window in JT130 */
extern ControlHandle gHitControl;            /* A5-$1260 FindControl result */
extern short gHitPart;                       /* A5-$125C FindControl/TrackControl part code */
extern ExecItem gCurItem;                    /* A5-$1258 Current control-stack frame (12 bytes: −$1258 h, −$1254 code, ... */
extern APLValueHandle gTmpValue;             /* A5-$1248 Scratch value handle (JT64 peek) */
extern TEHandle gScrollTE;                   /* A5-$1244 TE the scroll procs act on */
extern char gErrorJustReported;              /* A5-$1240 $FF after ReportAPLError (CODE 11 compiles the same as unsigned char) */
extern ListHandle gDlgList;                  /* A5-$123E list in the current object-list dialog */
extern DialogPtr gPrintProgressDlg;          /* A5-$123A DLOG 340 */
extern short gArgCount;                      /* A5-$1236 valence of the call being set up: 0, 1 or 2 */
extern long gScalarExtent;                   /* A5-$1234 also the picture width (cols) in QuadCLIPBOARD_Get */
extern short gInBackground;                  /* A5-$1230 Suspend/resume (MultiFinder/Switcher) */
extern THPrint gPrintRec;                    /* A5-$122E `NewHandle(120)`, a THPrint */
extern GrafPtr gPrintPortOrVRFlag;           /* A5-$122A the TPPrPort while printing, 1 while quad-VR formats */
extern short gPageNo;                        /* A5-$1226 print position */
extern short gPrintLine;                     /* A5-$1224 line on the current printed page: 1 at a new page, +1 per line, 0 ... */
extern short gPrintColumn;                   /* A5-$1222 column on the current printed line; PrintChar wraps at ... */
extern short gLinesPerPage;                  /* A5-$1220 */
extern short gPrintCharsPerLine;             /* A5-$121E printer port width / FontCharWidth (PrintStartPage) */
extern unsigned long gPrintTime;             /* A5-$121C Time at the start of the job */
extern StringHandle gListingHeader;          /* A5-$1218 STR 336 "MacAPL Listing" (detached) */
extern struct PrintFlags gPrintFlags;        /* A5-$1214 Option bits (bits 2, 4–7 set, bit 3 clear) */
extern Rect gDragRect;                       /* A5-$1212 screen bounds, top + 38 */
extern Rect gZoomRect;                       /* A5-$120A full-screen rect for zoom */
extern Rect gGrowLimits;                     /* A5-$1202 min 72x144, max from the screen */
extern MenuHandle gMenus[4];                 /* A5-$11FA MENU 317 Apple, 318 File, 319 Edit, 320 Commands */
extern long gMenuChoice;                     /* A5-$11EA MenuSelect/MenuKey result */
extern unsigned char gDAMenuState;           /* A5-$11E2 Commands menu disabled while a DA is in front */
extern PScrapStuff gScrapInfo;               /* A5-$11E0 InfoScrap */
extern PicHandle gPrivScrap;                 /* A5-$11DA clipboard PICT read with GetScrap('PICT') */
extern short gClipboardState;                /* A5-$11D6 Cleared at init; 2 = clipboard shown? */
extern char gClipFlag;                       /* A5-$11D4 cleared by RelayoutWindow for the clipboard window, never read */
extern WindowPtr gClipWindow;                /* A5-$11CA Clipboard window */
extern ControlHandle gClipHScroll;           /* A5-$11BE */
extern ControlHandle gClipVScroll;           /* A5-$11BA clipboard window vertical scroll bar */
extern TEHandle gClipTE;                     /* A5-$11B6 clipboard window text */
extern long gNetKind;                        /* A5-$11B2 0 none, 1 AppleTalk (2..4 serial, unsupported) */
extern short gUnused11AE;                    /* A5-$11AE initialised to 1200 (a baud rate?); not referenced */
extern NamesTableEntry gNBPEntry;            /* A5-$F48 NBP names-table entry registered as <name>:MacAPL@* */
extern short gUnusedBaudRates[6];            /* A5-$EDE serial baud rates; not referenced. Overlaps the last two bytes of ... */
extern short gCurTask;                       /* A5-$ED2 Current task index 0..3 (word) */
extern struct TaskRecord gTasks[4];          /* A5-$ED0 Task records (0x19A each) */
extern long gOpenWSCount;                    /* A5-$868 ⎕UL value */
extern short gCurEdit;                       /* A5-$864 Current edit-window index (word) */
extern struct EditRecord gEdits[4];          /* A5-$862 edit-window records */
extern WindowPtr gRefWindow;                 /* A5-$516 APL Reference window */
extern ControlHandle gRefScroll;             /* A5-$512 APL Reference window scroll bar */
extern TEHandle gRefTE;                      /* A5-$50E APL Reference window text */
extern Handle gRefFindStr;                   /* A5-$50A Find string, position */
extern long gRefFindPos;                     /* A5-$506 APL Reference window: position of the last find */
extern WindowPtr gPictWindow;                /* A5-$502 picture window (WIND 328, kind kMacAPLPicture), 0 = not open; ... */
extern WindowRecord gPictWindowRec;          /* A5-$4FE picture window storage; its port.portRect is the update rect */
extern APLValueHandle gPictBitmap;           /* A5-$462 Bitmap for the kind-134 window */
extern char gElemSize[16];                   /* A5-$45E element size by type; plain char (ValueCount divides by it signed) */
extern unsigned short gCharClass[256];       /* A5-$44E CharClass bits per APL-font byte (CODE 22 compiles the same as short) */
extern unsigned char gKeyMap[256];           /* A5-$24E typed byte -> APL-font byte (e.g. ^ -> $E9 iota) */
extern unsigned char gScratchByte;           /* A5-$14A current token byte in InterpStep; also the scheduler's task-try ... */
extern unsigned long gMasterCount;           /* A5-$144 MoreMasters counter in main; in InterpStep 1 = 'the line ended ... */
extern long gLastError;                      /* A5-$140 Error code carried to the next step */
extern long gTmpErr;                         /* A5-$13C Scratch error code */
extern long gScanCount;                      /* A5-$138 name length / locals count while scanning */
extern unsigned long gCurCharClass;          /* A5-$134 gCharClass[current char], zero-extended */
extern long gFrameDepth;                     /* A5-$130 depth of the exec item being worked on (0 = top) */
extern APLValueHandle gTmpHandle;            /* A5-$12C looked-up name / constant / function being entered */
extern APLValueHandle gCallFn;               /* A5-$128 function being entered (the ecCallPending item's handle) */
extern APLValueHandle gLeftArg;              /* A5-$124 second value popped at function entry (actually the right operand, ... */
extern APLValueHandle gRightArg;             /* A5-$120 first value popped at function entry (the top: actually the left ... */
extern APLValueHandle gLocalsList;           /* A5-$11C locals list of the function being entered or left */
extern ExecItem gErrFrame;                   /* A5-$118 12-byte frame for the error report (−$114 code, −$112 pos) */
extern unsigned char *gScanPtr;              /* A5-$10C InterpStep's cursor into the tokenized line (scans right to left) */
extern LocalEntry *gLocalsIter;              /* A5-$108 iterator over gLocalsList entries */

#endif
