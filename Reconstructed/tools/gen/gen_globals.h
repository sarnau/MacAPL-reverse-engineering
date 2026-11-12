/* low memory $100 MonkeyLives : short - The Monkey is running if >= 0 */
/* low memory $108 MemTop : Ptr */
/* low memory $130 ApplLimit : Ptr - application heap limit */
/* low memory $16A Ticks : long - ticks since startup */
/* low memory $1FB SPConfig : unsigned char - serial port configuration */
/* low memory $20C Time : long - seconds since 1904 */
/* low memory $282 SwitcherGlobals : struct SwitcherInfo * - [inferred] Switcher's per-application info (not in the 1986 SysEqu; SwitcherTPtr is $286); see SetSwitcherBackground */
/* low memory $28E ROM85 : short - ROM version flag */
/* low memory $290 PortAUse : unsigned char - modem port use (AppleTalk) */
/* low memory $291 PortBUse : char - printer port use (AppleTalk); signed, the sign bit is tested */
/* low memory $29E Key1Trans : unsigned char * - keyboard translator procedure (SysEqu); MacAPL writes byte +2 of it */
/* low memory $2F0 DoubleTime : long - double-click interval */
/* low memory $31A Lo3Bytes : long - $00FFFFFF */
/* low memory $904 CurrentA5 : Ptr */
/* low memory $910 CurApName : unsigned char [32] - Str31 */
/* low memory $944 PrintErr : OSErr - Print Manager result (first word of PrintVars) */
/* low memory $946 PrintVarsRest : unsigned char [14] - rest of PrintVars ($944, 16 bytes) */
/* low memory $9D6 WindowList : WindowPtr */
/* low memory $A1C MenuList : Handle */
/* low memory $A60 ResErr : OSErr - Resource Manager result */
/* low memory $AB0 TEScrpLength : short - TextEdit scrap length (INTEGER) */
/* low memory $AB4 TEScrpHandle : Handle - TextEdit scrap */
/* low memory $AEC AppParmHandle : Handle - Finder startup information */
extern short gNoKeyFile;  /* A5-$1286 −1 if "MacAPL Key" is missing (runtime/free mode) [A_core] */
extern EventRecord gEvent;  /* A5-$1284 EventRecord (what, then message −$1282, when −$127E, where −$127A, modifiers −$1276) [A_core] */
extern EventRecord gPrevEvent;  /* A5-$1274 copy of the previous event */
extern WindowPtr gEventWindow;  /* A5-$1264 Window from `FindWindow`/update; also the current task window in JT130 [A_core] */
extern ControlHandle gHitControl;  /* A5-$1260 FindControl result */
extern short gHitPart;  /* A5-$125C FindControl/TrackControl part code; also 'display needs a final CR' for DisplayValue/DisplayValueLine */
extern struct ExecItem gCurItem;  /* A5-$1258 Current control-stack frame (12 bytes: −$1258 h, −$1254 code, −$1252 pos, −$124E A, −$124D B) [A_core] */
extern APLValueHandle gTmpValue;  /* A5-$1248 Scratch value handle (JT64 peek) [A_core] */
extern TEHandle gScrollTE;  /* A5-$1244 TE the scroll procs act on */
extern unsigned char gErrorJustReported;  /* A5-$1240 $FF after ReportAPLError */
extern ListHandle gDlgList;  /* A5-$123E list in the current object-list dialog */
extern DialogPtr gPrintProgressDlg;  /* A5-$123A DLOG 340 */
extern short gArgCount;  /* A5-$1236 valence of the call being set up: 0, 1 or 2 */
extern long gScalarExtent;  /* A5-$1234 also the picture width (cols) in QuadCLIPBOARD_Get */
extern short gInBackground;  /* A5-$1230 Suspend/resume (MultiFinder/Switcher) [A_core] */
extern THPrint gPrintRec;  /* A5-$122E `NewHandle(120)`, a THPrint [I] [A_core] */
extern GrafPtr gPrintPortOrVRFlag;  /* A5-$122A dual use: the TPPrPort while printing (PrintBegin..), 1 while quad-VR formats; DisplayValue numbers function lines whenever it is non-zero (so printed functions come out numbered) */
extern short gPageNo;  /* A5-$1226 print position [E_ui] */
extern short gPrintLine;  /* A5-$1224 line on the current printed page: 1 at a new page, +1 per line, 0 at PrintBegin */
extern short gPrintColumn;  /* A5-$1222 column on the current printed line; PrintChar wraps at gPrintCharsPerLine */
extern short gLinesPerPage;  /* A5-$1220  [E_ui] */
extern short gPrintCharsPerLine;  /* A5-$121E printer port width / FontCharWidth (PrintStartPage) */
extern unsigned long gPrintTime;  /* A5-$121C Time at the start of the job [E_ui] */
extern StringHandle gListingHeader;  /* A5-$1218 STR 336 "MacAPL Listing" (detached) [A_core] */
extern unsigned short gPrintFlags;  /* A5-$1214 Option bits (bits 2, 4–7 set, bit 3 clear) [I] [A_core] */
extern Rect gDragRect;  /* A5-$1212 screen bounds, top + 38 */
extern Rect gZoomRect;  /* A5-$120A full-screen rect for zoom */
extern Rect gGrowLimits;  /* A5-$1202 min 72x144, max from the screen */
extern MenuHandle gMenus[4];  /* A5-$11FA MENU 317 Apple, 318 File, 319 Edit, 320 Commands */
extern long gMenuChoice;  /* A5-$11EA MenuSelect/MenuKey result [A_core] */
extern unsigned char gDAMenuState;  /* A5-$11E2 Commands menu disabled while a DA is in front [A_core] */
extern PScrapStuff gScrapInfo;  /* A5-$11E0 InfoScrap */
extern PicHandle gPrivScrap;  /* A5-$11DA clipboard PICT read with GetScrap('PICT') */
extern ClipboardState gClipboardState;  /* A5-$11D6 Cleared at init; 2 = clipboard shown? [I] [A_core] */
extern unsigned char gClipFlag;  /* A5-$11D4 cleared by RelayoutWindow for the clipboard window, never read */
extern WindowPtr gClipWindow;  /* A5-$11CA Clipboard window [A_core] */
extern ControlHandle gClipHScroll;  /* A5-$11BE  [E_ui] */
extern ControlHandle gClipVScroll;  /* A5-$11BA clipboard window vertical scroll bar */
extern TEHandle gClipTE;  /* A5-$11B6 clipboard window text */
extern long gNetKind;  /* A5-$11B2 0 none, 1 AppleTalk (2..4 serial, unsupported) [D_system] */
extern NamesTableEntry gNBPEntry;  /* A5-$F48 NBP names-table entry registered as <name>:MacAPL@* */
extern short gCurTask;  /* A5-$ED2 Current task index 0..3 (word) [A_core] */
extern struct TaskRecord gTasks[4];  /* A5-$ED0 Task records (0x19A each) [A_core] */
extern long gOpenWSCount;  /* A5-$868 ⎕UL value [B_objects] */
extern short gCurEdit;  /* A5-$864 Current edit-window index (word) [A_core] */
extern struct EditRecord gEdits[4];  /* A5-$862 edit-window records */
extern WindowPtr gRefWindow;  /* A5-$516 APL Reference window */
extern ControlHandle gRefScroll;  /* A5-$512 APL Reference window scroll bar */
extern TEHandle gRefTE;  /* A5-$50E APL Reference window text */
extern Handle gRefFindStr;  /* A5-$50A Find string, position [A_core] */
extern long gRefFindPos;  /* A5-$506 APL Reference window: position of the last find */
extern WindowPtr gPictWindow;  /* A5-$502 picture window (WIND 328, kind kMacAPLPicture), 0 = not open; placed by quad-PICT */
extern WindowRecord gPictWindowRec;  /* A5-$4FE picture window storage; its port.portRect is the update rect */
extern APLValueHandle gPictBitmap;  /* A5-$462 Bitmap for the kind-134 window [A_core] */
extern char gElemSize[16];  /* A5-$45E bytes per element by APLType (plain char, read sign-extended): none 0, char 1, int 4, float 10, bytebool 1, tokens 1, nested 4, symtab 8, function 4, workspace 4, valuestack 4, execstack 12, pict 4, bits 1 (bytes), picturebits 1, [15] 0 */
extern CharClass gCharClass[256];  /* A5-$44E CharClass of each APL-font byte */
extern unsigned char gKeyMap[256];  /* A5-$24E typed byte -> APL-font byte (e.g. ^ -> $E9 iota) */
extern TokenByte gScratchByte;  /* A5-$14A current token byte in InterpStep; also the scheduler's task-try counter */
extern unsigned long gMasterCount;  /* A5-$144 MoreMasters counter in main; in InterpStep 1 = 'the line ended without a branch: advance' (A != 1) */
extern APLError gLastError;  /* A5-$140 Error code carried to the next step [A_core] */
extern APLError gTmpErr;  /* A5-$13C Scratch error code [A_core] */
extern long gScanCount;  /* A5-$138 name length / locals count while scanning */
extern unsigned long gCurCharClass;  /* A5-$134 gCharClass[current char], zero-extended */
extern long gFrameDepth;  /* A5-$130 depth of the exec item being worked on (0 = top) */
extern APLValueHandle gTmpHandle;  /* A5-$12C looked-up name / constant / function being entered */
extern APLFunctionHandle gCallFn;  /* A5-$128 function being entered (the ecCallPending item's handle) */
extern APLValueHandle gLeftArg;  /* A5-$124 second value popped at function entry (actually the right operand, see ANALYSIS.md) */
extern APLValueHandle gRightArg;  /* A5-$120 first value popped at function entry (the top: actually the left operand); at return the current local */
extern LocalsListHandle gLocalsList;  /* A5-$11C locals list of the function being entered or left */
extern struct ExecItem gErrFrame;  /* A5-$118 12-byte frame for the error report (−$114 code, −$112 pos) [A_core] */
extern TokenByte *gScanPtr;  /* A5-$10C InterpStep's cursor into the tokenized line (scans right to left) */
extern struct LocalEntry *gLocalsIter;  /* A5-$108 iterator over gLocalsList entries */
extern QDGlobals *gQD;  /* A5-$104 set to &qd in START */
extern QDGlobals qd;  /* A5-$CE QuickDraw globals; thePort = A5-4 (InitGraf(&qd.thePort)) */
