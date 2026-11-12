/* Globals.c - MacAPL's A5 globals in A5 order, one Consulair module (generated
 * by link/make_globals.py from src/globals.c). Each uninitialised global is a
 * block of the size the next offset leaves it; its type in src/ is in the comment.
 * The initialised ones keep their element type: CODE 255 has one record per
 * non-zero element, its kind (byte, word) the element's. */

/* A5-$12BC char gCopyright[54]: the copyright notice the A5 world starts with; not referenced */
char gCopyright[54] = "MacAPL 1987 Leptonic Systems Co. All rights reserved";
/* A5-$1286 short gNoKeyFile: −1 if "MacAPL Key" is missing (runtime/free mode) [A_core] */
short gNoKeyFile = -1;
/* A5-$1284 EventRecord gEvent: EventRecord (what, then message −$1282, when −$127E, where −$127A, modifiers −$1276) [A_core] */
char gEvent[16];
/* A5-$1274 EventRecord gPrevEvent: copy of the previous event */
char gPrevEvent[16];
/* A5-$1264 WindowPtr gEventWindow: Window from `FindWindow`/update; also the current task window in JT130 [A_core] */
char gEventWindow[4];
/* A5-$1260 ControlHandle gHitControl: FindControl result */
char gHitControl[4];
/* A5-$125C short gHitPart: FindControl/TrackControl part code; also 'display needs a final CR' for DisplayValue/DisplayValueLine */
char gHitPart[4];
/* A5-$1258 struct ExecItem gCurItem: Current control-stack frame (12 bytes: −$1258 h, −$1254 code, −$1252 pos, −$124E A, −$124D B) [A_core] */
char gCurItem[16];
/* A5-$1248 APLValueHandle gTmpValue: Scratch value handle (JT64 peek) [A_core] */
char gTmpValue[4];
/* A5-$1244 TEHandle gScrollTE: TE the scroll procs act on */
char gScrollTE[4];
/* A5-$1240 unsigned char gErrorJustReported: $FF after ReportAPLError */
char gErrorJustReported[2];
/* A5-$123E ListHandle gDlgList: list in the current object-list dialog */
char gDlgList[4];
/* A5-$123A DialogPtr gPrintProgressDlg: DLOG 340 */
char gPrintProgressDlg[4];
/* A5-$1236 short gArgCount: valence of the call being set up: 0, 1 or 2 */
char gArgCount[2];
/* A5-$1234 long gScalarExtent: also the picture width (cols) in QuadCLIPBOARD_Get */
char gScalarExtent[4];
/* A5-$1230 short gInBackground: Suspend/resume (MultiFinder/Switcher) [A_core] */
char gInBackground[2];
/* A5-$122E THPrint gPrintRec: `NewHandle(120)`, a THPrint [I] [A_core] */
char gPrintRec[4];
/* A5-$122A GrafPtr gPrintPortOrVRFlag: dual use: the TPPrPort while printing (PrintBegin..), 1 while quad-VR formats; DisplayValue numbers function lines whenever it is non-zero (so printed functions come out numbered) */
char gPrintPortOrVRFlag[4];
/* A5-$1226 short gPageNo: print position [E_ui] */
char gPageNo[2];
/* A5-$1224 short gPrintLine: line on the current printed page: 1 at a new page, +1 per line, 0 at PrintBegin */
char gPrintLine[2];
/* A5-$1222 short gPrintColumn: column on the current printed line; PrintChar wraps at gPrintCharsPerLine */
char gPrintColumn[2];
/* A5-$1220 short gLinesPerPage: [E_ui] */
char gLinesPerPage[2];
/* A5-$121E short gPrintCharsPerLine: printer port width / FontCharWidth (PrintStartPage) */
char gPrintCharsPerLine[2];
/* A5-$121C unsigned long gPrintTime: Time at the start of the job [E_ui] */
char gPrintTime[4];
/* A5-$1218 StringHandle gListingHeader: STR 336 "MacAPL Listing" (detached) [A_core] */
char gListingHeader[4];
/* A5-$1214 unsigned short gPrintFlags: Option bits (bits 2, 4–7 set, bit 3 clear) [I] [A_core] */
char gPrintFlags[2];
/* A5-$1212 Rect gDragRect: screen bounds, top + 38 */
char gDragRect[8];
/* A5-$120A Rect gZoomRect: full-screen rect for zoom */
char gZoomRect[8];
/* A5-$1202 Rect gGrowLimits: min 72x144, max from the screen */
char gGrowLimits[8];
/* A5-$11FA MenuHandle gMenus[4]: MENU 317 Apple, 318 File, 319 Edit, 320 Commands */
char gMenus[16];
/* A5-$11EA long gMenuChoice: MenuSelect/MenuKey result [A_core] */
char gMenuChoice[8];
/* A5-$11E2 unsigned char gDAMenuState: Commands menu disabled while a DA is in front [A_core] */
char gDAMenuState[2];
/* A5-$11E0 PScrapStuff gScrapInfo: InfoScrap */
char gScrapInfo[6];
/* A5-$11DA PicHandle gPrivScrap: clipboard PICT read with GetScrap('PICT') */
char gPrivScrap[4];
/* A5-$11D6 ClipboardState gClipboardState: Cleared at init; 2 = clipboard shown? [I] [A_core] */
char gClipboardState[2];
/* A5-$11D4 unsigned char gClipFlag: cleared by RelayoutWindow for the clipboard window, never read */
char gClipFlag[10];
/* A5-$11CA WindowPtr gClipWindow: Clipboard window [A_core] */
char gClipWindow[12];
/* A5-$11BE ControlHandle gClipHScroll: [E_ui] */
char gClipHScroll[4];
/* A5-$11BA ControlHandle gClipVScroll: clipboard window vertical scroll bar */
char gClipVScroll[4];
/* A5-$11B6 TEHandle gClipTE: clipboard window text */
char gClipTE[4];
/* A5-$11B2 long gNetKind: 0 none, 1 AppleTalk (2..4 serial, unsupported) [D_system] */
char gNetKind[4];
/* A5-$11AE short gUnused11AE: initialised to 1200 (a baud rate?); not referenced */
short gUnused11AE = 1200;
/* A5-$11AC: 612 bytes no instruction refers to */
char gUnused11AC[612];
/* A5-$F48 NamesTableEntry gNBPEntry: NBP names-table entry registered as <name>:MacAPL@* */
char gNBPEntry[106];
/* A5-$EDE short gUnusedBaudRates[6]: serial baud rates; not referenced. Overlaps the last two bytes of gNBPEntry as Ghidra types it, so that entry is really at most 106 bytes */
short gUnusedBaudRates[6] = { 300, 1200, 2400, 4800, 9600, 19200 };
/* A5-$ED2 short gCurTask: Current task index 0..3 (word) [A_core] */
char gCurTask[2];
/* A5-$ED0 struct TaskRecord gTasks[4]: Task records (0x19A each) [A_core] */
char gTasks[1640];
/* A5-$868 long gOpenWSCount: ⎕UL value [B_objects] */
char gOpenWSCount[4];
/* A5-$864 short gCurEdit: Current edit-window index (word) [A_core] */
char gCurEdit[2];
/* A5-$862 struct EditRecord gEdits[4]: edit-window records */
char gEdits[844];
/* A5-$516 WindowPtr gRefWindow: APL Reference window */
char gRefWindow[4];
/* A5-$512 ControlHandle gRefScroll: APL Reference window scroll bar */
char gRefScroll[4];
/* A5-$50E TEHandle gRefTE: APL Reference window text */
char gRefTE[4];
/* A5-$50A Handle gRefFindStr: Find string, position [A_core] */
char gRefFindStr[4];
/* A5-$506 long gRefFindPos: APL Reference window: position of the last find */
char gRefFindPos[4];
/* A5-$502 WindowPtr gPictWindow: picture window (WIND 328, kind kMacAPLPicture), 0 = not open; placed by quad-PICT */
char gPictWindow[4];
/* A5-$4FE WindowRecord gPictWindowRec: picture window storage; its port.portRect is the update rect */
char gPictWindowRec[156];
/* A5-$462 APLValueHandle gPictBitmap: Bitmap for the kind-134 window [A_core] */
char gPictBitmap[4];
/* A5-$45E char gElemSize[16]: bytes per element by APLType (plain char, read sign-extended): none 0, char 1, int 4, float 10, bytebool 1, tokens 1, nested 4, symtab 8, function 4, workspace 4, valuestack 4, execstack 12, pict 4, bits 1 (bytes), picturebits 1, [15] 0 */
char gElemSize[16] = { 0x00, 0x01, 0x04, 0x0A, 0x01, 0x01, 0x04, 0x08, 0x04, 0x04, 0x04, 0x0C, 0x04, 0x01, 0x01, 0x00, };
/* A5-$44E CharClass gCharClass[256]: CharClass of each APL-font byte */
short gCharClass[256] = { 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0088, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0088, 0x0070, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x4000, 0x4000, 0xB070, 0xB070, 0x0030, 0x3070, 0x080C, 0x0420, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x000E, 0x0000, 0x0020, 0x3060, 0xB060, 0x3060, 0x0070, 0x0000, 0x0003, 0x0003, 0x0003, 0x0003, 0x000B, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x4000, 0x0420, 0x4000, 0x0000, 0x0003, 0x0000, 0x0003, 0x0003, 0x0003, 0x0003, 0x000B, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0000, 0x3070, 0x0000, 0x0070, 0x0000, 0x0000, 0x0003, 0x0000, 0x4000, 0x4000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x3070, 0x0000, 0x3070, 0xB070, 0x0000, 0xB070, 0x0030, 0x0000, 0x000C, 0x0030, 0x0030, 0x3070, 0x0000, 0x0000, 0x0000, 0x0030, 0x0001, 0x0010, 0x0020, 0x0000, 0xB070, 0x0000, 0x0070, 0x0000, 0x0020, 0xB070, 0xB070, 0x0030, 0x0000, 0x3070, 0x0420, 0x0400, 0x0001, 0x0030, 0x0000, 0x0030, 0x1000, 0x0000, 0x0420, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xB070, 0x0000, 0x0010, 0x0030, 0x0010, 0x0030, 0x0030, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xB070, 0xB070, 0x0000, 0x0020, 0x0000, 0x0003, 0x0030, 0x0000, 0x0030, 0x0000, 0x0000, 0x0000, 0x0030, 0x0030, 0x0003, 0x0000, 0x0000, 0x0010, 0x0000, 0x0000, 0x0000, 0x0020, 0x0030, 0x0030, 0x0000, 0x0003, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, };
/* A5-$24E unsigned char gKeyMap[256]: typed byte -> APL-font byte (e.g. ^ -> $E9 iota) */
unsigned char gKeyMap[256] = { 0x00, 0x01, 0x02, 0x0D, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x0C, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0xE9, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0xC7, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0x7E, 0xA1, 0xA2, 0x3C, 0xA4, 0xA5, 0x3E, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0x3D, 0xB1, 0xB2, 0xB3, 0xB4, 0x7C, 0xB6, 0xB7, 0xB8, 0x2A, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0x5F, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0x20, 0xCB, 0xCC, 0xCD, 0xCE, 0x3F, 0xD0, 0x2D, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3, 0xAB, 0xE5, 0xE6, 0xAC, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0xB2, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0x27, 0xFC, 0xFD, 0xFE, 0xFF, };
/* A5-$14E: 4 bytes no instruction refers to */
char gUnused14E[4];
/* A5-$14A TokenByte gScratchByte: current token byte in InterpStep; also the scheduler's task-try counter */
char gScratchByte[6];
/* A5-$144 unsigned long gMasterCount: MoreMasters counter in main; in InterpStep 1 = 'the line ended without a branch: advance' (A != 1) */
char gMasterCount[4];
/* A5-$140 APLError gLastError: Error code carried to the next step [A_core] */
char gLastError[4];
/* A5-$13C APLError gTmpErr: Scratch error code [A_core] */
char gTmpErr[4];
/* A5-$138 long gScanCount: name length / locals count while scanning */
char gScanCount[4];
/* A5-$134 unsigned long gCurCharClass: gCharClass[current char], zero-extended */
char gCurCharClass[4];
/* A5-$130 long gFrameDepth: depth of the exec item being worked on (0 = top) */
char gFrameDepth[4];
/* A5-$12C APLValueHandle gTmpHandle: looked-up name / constant / function being entered */
char gTmpHandle[4];
/* A5-$128 APLFunctionHandle gCallFn: function being entered (the ecCallPending item's handle) */
char gCallFn[4];
/* A5-$124 APLValueHandle gLeftArg: second value popped at function entry (actually the right operand, see ANALYSIS.md) */
char gLeftArg[4];
/* A5-$120 APLValueHandle gRightArg: first value popped at function entry (the top: actually the left operand); at return the current local */
char gRightArg[4];
/* A5-$11C LocalsListHandle gLocalsList: locals list of the function being entered or left */
char gLocalsList[4];
/* A5-$118 struct ExecItem gErrFrame: 12-byte frame for the error report (−$114 code, −$112 pos) [A_core] */
char gErrFrame[12];
/* A5-$10C TokenByte *gScanPtr: InterpStep's cursor into the tokenized line (scans right to left) */
char gScanPtr[4];
/* A5-$108 struct LocalEntry *gLocalsIter: iterator over gLocalsList entries */
char gLocalsIter[4];
