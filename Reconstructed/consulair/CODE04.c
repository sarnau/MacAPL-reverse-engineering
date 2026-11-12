/* CODE 4 (menu commands, window layout and zoom, the function editor's line numbers,
 * error reports, window activation) in the form Consulair Mac C 5.02 compiles into
 * MacAPL's exact bytes: all 6960 bytes of the segment (sixteen functions and the nine
 * string literals after the code), the compiler's bytes identical and the 1354 bytes the
 * linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE04.c 4
 *
 * (consulair.py itself stops on this object with "unknown .Rel tag 12": a jump-table entry
 * for a missing case that points at the switch's end, a forward label, is encoded
 * 03 id 12 <table offset, 4 bytes> 83 51, e.g. 03 00 97 12 00 00 02 50 83 51 for the File
 * menu's table at $0250. Five entries are like that; the comparison was made with the
 * tool's parser plus that tag.)
 *
 * Same behaviour as src/CODE04_menus.c, bugs included. What the exact form showed:
 *  - DoMenuCommand: locals menuId, item, err and an unused short (A6-$16); the About box's
 *    locals (three char[32], info, infoText, numbers) are block-locals of the if body
 *    (adda.w #-$6C,SP) and daName a block-local of the last else; the version numbers
 *    follow the string at infoText + 1 + infoText[0] (pointer first); the early
 *    'return err' holds the one epilogue; GetItem (the old name), "" for ParamText (one
 *    NUL byte, not "\p"); the clipboard-state switch's last case has no break, the
 *    other switches' last cases have one;
 *  - RelayoutWindow uses two index variables (taskIndex, editIndex) and has an unused
 *    long between r and dh; its last case (the reference window) has no break;
 *  - ToggleZoom has no record pointers: every field goes through gTasks[taskIndex] /
 *    gEdits[editIndex]; each loop is 'if (!x.wsRoot) continue; if (x.window ==
 *    gEventWindow) { ..; return -1; }'; the scroll amounts reuse width and height; the
 *    frame has an unused long, the unused portRect copy and 16 unused bytes;
 *  - contradicting src/ and MacAPLTypes.h: the long at +$122 of the task record (+$BC of
 *    the edit record), there called zoomHeight, holds the width (right - left) and is
 *    SizeWindow's width; +$126 (+$C0) is the height. src/ swaps both the names and the
 *    uses, so its behaviour is the same;
 *  - DrawFnLineNumbers: numStr is char[8]; the closing del is drawn inside the loop,
 *    'if (nLines <= lineNo) { Move(16, 0); DrawChar(0xA9); break; }'; locals lineNo,
 *    lineHeight, nLines, x, y, numStr, box, tp;
 *  - NewWindowTE declares destRect before viewRect, then an unused long;
 *  - ReportAPLError: the exec-stack walk is a label and 'if (gCurItem.code < 0) { status
 *    = PopExec(..); goto nextItem; }' (bge.w past it, bra.w back), not a for(;;) with
 *    break; a redundant 'goto report;' stands right before 'report:'; there is no fn
 *    local (fnName = (*gCurItem.handle)->name); gCurItem.a is a signed char; the quad-ALX
 *    fallback is two nested ifs, not an && chain; the caret indent is tested in the
 *    assignment, if (lineNo = lineText[0]); a TokenizeLine failure sets
 *    gErrorJustReported and returns (the epilogue sits there); the quad names and the
 *    bracket, blank and caret texts are string literals in the code, not static data;
 *  - ShowErrorAlert: msgP is char[256], declared before savedPort;
 *  - ClearKey1TransFlag is *(char *)(Key1Trans + 2) = 0 on the long at $29E;
 *  - DeactivateWindow's state-indicator case falls into 'default: break;' (the
 *    dispatch's default goes to that break);
 *  - CStrLen is while (*str++) len++; ToUpperASCII's test is c >= 'a' && c <= 'z';
 *  - flags are bit fields: the task record's +$198 is noResultDisplay (bit 7), modified,
 *    zoomed (bit 5), two unused, linePending (bit 2); the edit record's +$D0 is modified,
 *    zoomed (bit 6); the value header's locked flag is the third field at +4;
 *  - no locals are register variables; GetCtlValue, SetItem are the old trap names.
 * The declarations below are only what CODE 4 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef Handle ControlHandle;
typedef Handle MenuHandle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Point { short v, h; } Point;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct WindowRecord {
    short device;                       /* +$00 */
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    char pad0[0x6C - 0x18];
    short windowKind;                   /* +$6C */
    char pad1[0x9C - 0x6E];
} WindowRecord, *WindowPeek, *WindowPtr, *GrafPtr;
typedef struct TERec {
    Rect destRect;                      /* +$00 */
    Rect viewRect;                      /* +$08 */
    Rect selRect;                       /* +$10 */
    short lineHeight;                   /* +$18 */
    char pad0[0x3C - 0x1A];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
    char pad1[0x52 - 0x42];
    GrafPtr inPort;                     /* +$52 */
    char pad2[0x5E - 0x56];
    short nLines;                       /* +$5E */
} TERec, *TEPtr, **TEHandle;
typedef struct EventRecord { short what; long message; } EventRecord;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned flag6 : 1;
    unsigned locked : 1;                /* bit 5 */
    char **name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    long len;                           /* +$10 */
} APLValue, **APLValueHandle;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    char a;                             /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad0[0xA4 - 0x8];
    TEHandle te;                        /* +$A4 */
    char pad1[0xAC - 0xA8];
    long outputMode;                    /* +$AC */
    char pad2[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad3[0x11E - 0xD4];
    Point zoomPos;                      /* +$11E */
    long zoomWidth;                     /* +$122 */
    long zoomHeight;                    /* +$126 */
    char pad4[0x12E - 0x12A];
    WindowPtr siWindow;                 /* +$12E */
    ControlHandle siSpeedControl;       /* +$132 */
    ControlHandle hScroll;              /* +$136 */
    ControlHandle vScroll;              /* +$13A */
    char pad5[0x17E - 0x13E];
    short valueDepth;                   /* +$17E */
    char pad6[0x182 - 0x180];
    ExecItem latentItem;                /* +$182 */
    char pad7[0x190 - 0x18E];
    char *lineEnd;                      /* +$190 */
    char *lineCur;                      /* +$194 */
    unsigned noResultDisplay : 1;       /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 */
    unsigned zoomed : 1;                /* bit 5 */
    unsigned flag4 : 1;
    unsigned flag3 : 1;
    unsigned linePending : 1;           /* bit 2 */
};
struct EditRecord {
    Handle value;                       /* +$0 */
    char pad0[0x14 - 0x4];
    WindowPtr window;                   /* +$14 */
    char pad1[0xB4 - 0x18];
    TEHandle te;                        /* +$B4 */
    Point zoomPos;                      /* +$B8 */
    long zoomWidth;                     /* +$BC */
    long zoomHeight;                    /* +$C0 */
    char pad2[0xC8 - 0xC4];
    ControlHandle hScroll;              /* +$C8 */
    ControlHandle vScroll;              /* +$CC */
    unsigned modified : 1;              /* +$D0, bit 7 */
    unsigned zoomed : 1;                /* bit 6 */
};
extern MenuHandle gMenus[4];
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern struct EditRecord gEdits[4];
extern short gCurEdit;
extern short gNoKeyFile;
extern WindowPtr gEventWindow;
extern EventRecord gEvent;
extern WindowPtr gClipWindow;
extern Handle gPrivScrap;
extern short gClipboardState;
extern char gClipFlag;
extern ControlHandle gClipHScroll;
extern ControlHandle gClipVScroll;
extern TEHandle gClipTE;
extern ControlHandle gRefScroll;
extern TEHandle gRefTE;
extern Rect gZoomRect;
extern ExecItem gCurItem;
extern char gErrorJustReported;
extern void OpenReferenceWindow();
extern long NewWorkspace();
extern long MenuOpenWorkspace();
extern long CloseFrontWindow();
extern long JT333();
extern long JT334();
extern long CmdPageSetup();
extern long CmdPageFormat();
extern long CmdPrintText();
extern long CmdPrintObjects();
extern long CmdQuit();
extern void HideClipboard();
extern void ShowClipboard();
extern void UpdateClipboardWindow();
extern short TEToScrap();
extern long EditUndo();
extern long EditCut();
extern void EditCopy();
extern long EditPaste();
extern void EditClear();
extern void HideSIWindow();
extern void ShowSIWindow();
extern void CmdEditObject();
extern void CmdCopyObjects();
extern void CmdLockObjects();
extern void CmdHideObjects();
extern void CmdExpungeObjects();
extern long PopAndDispose();
extern long LookupName();
extern long PeekExec();
extern long PokeExec();
extern long PopExec();
extern long PushExec();
extern long PutChars();
extern long PutChar();
extern long ValueCount();
extern long PrintFunctionLine();
extern void FlushSessionOutput();
extern long TECurrentColumn();
extern long PushValue();
extern long PopValue();
extern void DisplayValueLine();
extern long TokenizeLine();
extern void PtoCStr();
void PlaceVScrollBar();
void PlaceHScrollBar();
void ResizeTE();
void ShowErrorAlert();
void ClearKey1TransFlag();
long CStrLen();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))
#define Key1Trans (*(long *)0x29E)

long DoMenuCommand(menuChoice)
long menuChoice;
{
    short menuId, item;
    long err;
    short unused;

    err = 0;
    menuId = HiWord(menuChoice);
    if (!menuChoice)
        return err;
    InitCursor();
    item = menuChoice;
    switch (menuId) {
    case 317:                           /* Apple */
        if (item == 1) {
            char num1[32], num2[32], num3[32];
            Handle info;
            unsigned char *infoText;
            long *numbers;

            info = (Handle)GetResource('APLi', 0);
            if (!info) {
                SysBeep(1);
                break;
            }
            HLock(info);
            infoText = (unsigned char *)*info;
            numbers = (long *)(infoText + 1 + infoText[0]);
            NumToString(numbers[0], num1);
            NumToString(numbers[1], num2);
            NumToString(numbers[2], num3);
            HUnlock(info);
            ReleaseResource(info);
            ParamText(num1, num2, num3, "");
            Alert(314, 0L);
        } else if (item == 2) {
            OpenReferenceWindow();
            UnloadSeg(OpenReferenceWindow);
        } else {
            char daName[256];

            GetItem(gMenus[0], item, daName);
            OpenDeskAcc(daName);
        }
        break;

    case 318:                           /* File */
        switch (item) {
        case 1:
            err = NewWorkspace();
            ShowWindow(CurTask.window);
            UnloadSeg(NewWorkspace);
            break;
        case 2:
            err = MenuOpenWorkspace();
            UnloadSeg(MenuOpenWorkspace);
            break;
        case 3:
            err = CloseFrontWindow();
            UnloadSeg(CloseFrontWindow);
            break;
        case 4:
            if (gNoKeyFile)
                err = 31;
            else {
                err = JT334();
                UnloadSeg(JT334);
            }
            break;
        case 5:
            if (gNoKeyFile)
                err = 31;
            else {
                err = JT333();
                UnloadSeg(JT333);
            }
            break;
        case 7:
            err = CmdPageSetup();
            UnloadSeg(CmdPageSetup);
            break;
        case 8:
            err = CmdPageFormat();
            UnloadSeg(CmdPageFormat);
            break;
        case 9:
            err = CmdPrintText();
            UnloadSeg(CmdPrintText);
            break;
        case 10:
            err = CmdPrintObjects();
            UnloadSeg(CmdPrintObjects);
            break;
        case 12:
            err = CmdQuit();
            UnloadSeg(CmdQuit);
            break;
        }
        break;

    case 319:                           /* Edit */
        if (item == 8) {
            if (gClipWindow) {
                HideClipboard();
                UnloadSeg(HideClipboard);
            } else {
                ShowClipboard();
                UnloadSeg(ShowClipboard);
            }
        } else if (item == 10) {
            if (gEventWindow = (WindowPtr)FrontWindow())
                SendBehind(gEventWindow, 0L);
        } else {
            if (((WindowPeek)FrontWindow())->windowKind < 0) {
                switch (gClipboardState) {
                case 1:
                    ZeroScrap();
                    TEToScrap();
                    gClipboardState = 0;
                    break;
                case 2:
                    HLock(gPrivScrap);
                    ZeroScrap();
                    PutScrap(GetHandleSize(gPrivScrap), 'PICT', *gPrivScrap);
                    gClipboardState = 0;
                }
                if (SystemEdit(item - 1)) {
                    UpdateClipboardWindow();
                    break;
                }
            }
            switch (item) {
            case 1:
                EditUndo();
                UnloadSeg(EditUndo);
                break;
            case 3:
                EditCut();
                UnloadSeg(EditCut);
                break;
            case 4:
                EditCopy();
                UnloadSeg(EditCopy);
                break;
            case 5:
                EditPaste();
                UnloadSeg(EditPaste);
                break;
            case 6:
                EditClear();
                UnloadSeg(EditClear);
                break;
            }
        }
        break;

    case 320:                           /* Commands */
        switch (item) {
        case 1:
            if (CurTask.siWindow) {
                HideSIWindow();
                UnloadSeg(HideSIWindow);
            } else {
                ShowSIWindow();
                UnloadSeg(ShowSIWindow);
            }
            break;
        case 2:
            err = 13;
            break;
        case 4:
            CmdEditObject();
            UnloadSeg(CmdEditObject);
            break;
        case 5:
            CmdCopyObjects();
            UnloadSeg(CmdCopyObjects);
            break;
        case 6:
            CmdLockObjects();
            UnloadSeg(CmdLockObjects);
            break;
        case 7:
            CmdHideObjects();
            UnloadSeg(CmdHideObjects);
            break;
        case 8:
            CmdExpungeObjects();
            UnloadSeg(CmdExpungeObjects);
            break;
        }
        break;
    }
    HiliteMenu(0);
    return err;
}

void RelayoutWindow(w, size)
WindowPtr w;
long size;
{
    short taskIndex, editIndex;
    Rect r;
    long unused;
    long dh, dv;

    SetPort(w);
    r = w->portRect;
    EraseRect(&r);
    InvalRect(&r);
    if (size)
        SizeWindow(w, LoWord(size), HiWord(size), -1);
    r = w->portRect;
    switch (((WindowPeek)w)->windowKind) {
    case 128:
        taskIndex = GetWRefCon(w);
        gTasks[taskIndex].zoomed = 0;
        PlaceVScrollBar(w, gTasks[taskIndex].vScroll);
        PlaceHScrollBar(w, gTasks[taskIndex].hScroll);
        ResizeTE(w, gTasks[taskIndex].te);
        dh = -GetCtlValue(gTasks[taskIndex].hScroll);
        dv = -GetCtlValue(gTasks[taskIndex].vScroll);
        if (dh || dv)
            TEScroll(dh, dv, gTasks[taskIndex].te);
        break;
    case 132:
    case 133:
        editIndex = GetWRefCon(w);
        gEdits[editIndex].zoomed = 0;
        PlaceVScrollBar(w, gEdits[editIndex].vScroll);
        PlaceHScrollBar(w, gEdits[editIndex].hScroll);
        ResizeTE(w, gEdits[editIndex].te);
        dh = -GetCtlValue(gEdits[editIndex].hScroll);
        dv = -GetCtlValue(gEdits[editIndex].vScroll);
        if (dh || dv)
            TEScroll(dh, dv, gEdits[editIndex].te);
        break;
    case 129:
        gClipFlag = 0;
        PlaceVScrollBar(w, gClipVScroll);
        PlaceHScrollBar(w, gClipHScroll);
        ResizeTE(w, gClipTE);
        dh = -GetCtlValue(gClipHScroll);
        dv = -GetCtlValue(gClipVScroll);
        if (dh || dv)
            TEScroll(dh, dv, gClipTE);
        break;
    case 131:
        PlaceVScrollBar(w, gRefScroll);
        ResizeTE(w, gRefTE);
        dv = -GetCtlValue(gRefScroll);
        if (dv)
            TEScroll(0, dv, gRefTE);
    }
    DrawGrowIcon(w);
}

void PlaceVScrollBar(window, control)
WindowPtr window;
ControlHandle control;
{
    Rect r;

    r = window->portRect;
    HideControl(control);
    MoveControl(control, r.right - 15, r.top - 1);
    SizeControl(control, 16, r.bottom - r.top - 13);
    ShowControl(control);
}

void PlaceHScrollBar(window, control)
WindowPtr window;
ControlHandle control;
{
    Rect r;

    BlockMove(&window->portRect, &r, 8L);
    HideControl(control);
    MoveControl(control, r.left - 1, r.bottom - 15);
    SizeControl(control, r.right - r.left - 13, 16);
    ShowControl(control);
}

long ToggleZoom()
{
    short taskIndex, editIndex;
    long width, height;
    long unused1;
    Rect r;
    long unused2, unused3, unused4, unused5;

    SetPort(gEventWindow);
    for (taskIndex = 0; taskIndex < 4; taskIndex++) {
        if (!gTasks[taskIndex].wsRoot)
            continue;
        if (gTasks[taskIndex].window == gEventWindow) {
            ShowHide(gEventWindow, 0);
            r = gEventWindow->portRect;
            if (gTasks[taskIndex].zoomed) {
                MoveWindow(gEventWindow, gTasks[taskIndex].zoomPos.h, gTasks[taskIndex].zoomPos.v, 0);
                SizeWindow(gEventWindow, gTasks[taskIndex].zoomWidth, gTasks[taskIndex].zoomHeight, -1);
                gTasks[taskIndex].zoomed = 0;
            } else {
                gTasks[taskIndex].zoomPos.h = gEventWindow->portRect.left;
                gTasks[taskIndex].zoomPos.v = gEventWindow->portRect.top;
                LocalToGlobal(&gTasks[taskIndex].zoomPos);
                gTasks[taskIndex].zoomWidth = gEventWindow->portRect.right - gEventWindow->portRect.left;
                gTasks[taskIndex].zoomHeight = gEventWindow->portRect.bottom - gEventWindow->portRect.top;
                width = gZoomRect.right - gZoomRect.left;
                height = gZoomRect.bottom - gZoomRect.top;
                MoveWindow(gEventWindow, gZoomRect.left, gZoomRect.top, 0);
                SizeWindow(gEventWindow, width, height, -1);
                gTasks[taskIndex].zoomed = 1;
            }
            PlaceHScrollBar(gEventWindow, gTasks[taskIndex].hScroll);
            PlaceVScrollBar(gEventWindow, gTasks[taskIndex].vScroll);
            ResizeTE(gEventWindow, gTasks[taskIndex].te);
            width = -GetCtlValue(gTasks[taskIndex].hScroll);
            height = -GetCtlValue(gTasks[taskIndex].vScroll);
            if (width || height)
                TEScroll(width, height, gTasks[taskIndex].te);
            ShowHide(gEventWindow, -1);
            return -1;
        }
    }
    for (editIndex = 0; editIndex < 4; editIndex++) {
        if (!gEdits[editIndex].value)
            continue;
        if (gEdits[editIndex].window == gEventWindow) {
            ShowHide(gEventWindow, 0);
            r = gEventWindow->portRect;
            if (gEdits[editIndex].zoomed) {
                MoveWindow(gEventWindow, gEdits[editIndex].zoomPos.h, gEdits[editIndex].zoomPos.v, 0);
                SizeWindow(gEventWindow, gEdits[editIndex].zoomWidth, gEdits[editIndex].zoomHeight, -1);
                gEdits[editIndex].zoomed = 0;
            } else {
                gEdits[editIndex].zoomPos.h = gEventWindow->portRect.left;
                gEdits[editIndex].zoomPos.v = gEventWindow->portRect.top;
                LocalToGlobal(&gEdits[editIndex].zoomPos);
                gEdits[editIndex].zoomWidth = gEventWindow->portRect.right - gEventWindow->portRect.left;
                gEdits[editIndex].zoomHeight = gEventWindow->portRect.bottom - gEventWindow->portRect.top;
                width = gZoomRect.right - gZoomRect.left;
                height = gZoomRect.bottom - gZoomRect.top;
                MoveWindow(gEventWindow, gZoomRect.left, gZoomRect.top, 0);
                SizeWindow(gEventWindow, width, height, -1);
                gEdits[editIndex].zoomed = 1;
            }
            PlaceHScrollBar(gEventWindow, gEdits[editIndex].hScroll);
            PlaceVScrollBar(gEventWindow, gEdits[editIndex].vScroll);
            ResizeTE(gEventWindow, gEdits[editIndex].te);
            width = -GetCtlValue(gEdits[editIndex].hScroll);
            height = -GetCtlValue(gEdits[editIndex].vScroll);
            if (width || height)
                TEScroll(width, height, gEdits[editIndex].te);
            ShowHide(gEventWindow, -1);
            return -1;
        }
    }
    return 0;
}

void DrawFnLineNumbers(te)
TEHandle te;
{
    long lineNo;
    long lineHeight;
    short nLines;
    short x;
    short y;
    char numStr[8];
    Rect box;
    TEPtr tp;

    box = (*te)->inPort->portRect;
    box.right = box.left + 32;
    box.bottom -= 15;
    EraseRect(&box);
    ValidRect(&box);
    tp = *te;
    box = tp->destRect;
    nLines = tp->nLines;
    if ((*tp->hText)[tp->teLength - 1] == 13)
        nLines++;
    lineHeight = tp->lineHeight;
    lineNo = 0;
    x = 4;
    y = box.top - 2;
    for (;;) {
        y += lineHeight;
        MoveTo(x, y);
        if (nLines <= lineNo) {
            Move(16, 0);
            DrawChar(0xA9);
            break;
        }
        if (!lineNo) {
            Move(16, 0);
            DrawChar(0xA9);
        } else {
            DrawChar('[');
            NumToString(lineNo, numStr);
            DrawString(numStr);
            DrawChar(']');
        }
        lineNo++;
    }
}

void RectMinusScrollBars(w, r)
WindowPtr w;
Rect *r;
{
    r = &w->portRect;
    r->right -= 15;
    r->bottom -= 15;
}

void NewWindowTE(window)
WindowPtr window;
{
    Rect destRect, viewRect;
    long unused;

    RectMinusScrollBars(window, &viewRect);
    RectMinusScrollBars(window, &destRect);
    destRect.left += 4;
    TENew(&destRect, &viewRect);
}

void ResizeTE(window, te)
WindowPtr window;
TEHandle te;
{
    Rect r;

    r = window->portRect;
    r.right -= 15;
    r.bottom -= 15;
    (*te)->viewRect = r;
    if (((WindowPeek)window)->windowKind == 132) {
        (*te)->viewRect.left += 32;
        r.left += 32;
    }
    r.left += 4;
    (*te)->destRect = r;
    TECalText(te);
}

void ReportAPLError(err, line, pos)
long err;
APLValueHandle line;
long pos;
{
    char lineText[256];
    long status;
    long lineNo;
    long savedOutputMode;
    Handle fnName;
    Handle savedCapture;
    APLValueHandle quadVar;
    APLValueHandle latentExpr;

    HiliteMenu(0);
    InitCursor();
    while (PopAndDispose() == 0)
        ;
    status = LookupName(0L, "\302EN", 3L, &quadVar, 0L, 0L);
    if (status == 0)
        (*quadVar)->len = err;
    status = LookupName(0L, "\302DM", 3L, &quadVar, 0L, 0L);
    SetHandleSize(quadVar, 0x14L);
    (*quadVar)->size = 0x14;
    (*quadVar)->len = 0;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (Handle)quadVar;
restart:
    fnName = 0;
    pos = 0;
    line = 0;
    lineNo = -1;
nextItem:
    status = PeekExec(&gCurItem, 0L);
    if (status) {
        while (PopAndDispose() == 0)
            ;
        CurTask.valueDepth = 0;
        goto report;
    }
    if (gCurItem.code == -1) {
        lineNo = -1;
        line = gCurItem.handle;
        pos = gCurItem.pos;
    }
    if (gCurItem.code == -6) {
        lineNo = -1;
        line = 0;
        pos = 0;
        goto report;
    }
    if (gCurItem.code < 0) {
        status = PopExec(&gCurItem);
        goto nextItem;
    }
    if (!line) {
        pos = gCurItem.pos;
        line = gCurItem.handle;
        if ((*line)->locked) {
            PopExec(&gCurItem);
            if (!(*line)->sysId)
                err = 12;
            goto restart;
        }
        lineNo = gCurItem.code;
    }
    gCurItem.pos = -1;
    status = PokeExec(&gCurItem, 0L);
    if (status)
        goto report;
    status = PeekExec(&gCurItem, 1L);
    if (status)
        goto report;
    if (gCurItem.code) {
        status = PopExec(&gCurItem);
        goto restart;
    }
    fnName = (*gCurItem.handle)->name;
    while (gCurItem.a < CurTask.valueDepth) {
        status = PopAndDispose();
        if (status)
            break;
    }
    goto report;
report:
    if (err < 1 || err > 36)
        err = 1;
    GetIndString(lineText, 339L, err);
    PtoCStr(lineText);
    if ((*CurTask.wsRoot)->type == 9) {
        if (err != 32) {
            PutChars(lineText, CStrLen(lineText));
            PutChar(13L);
        }
        if (lineNo > 0) {
            HLock(fnName);
            PutChars(*fnName, GetHandleSize(fnName));
            HUnlock(fnName);
            PutChars(" [", 2L);
            NumToString(lineNo, lineText);
            PutChars(lineText + 1, (long)lineText[0]);
            PutChars("] ", 2L);
            lineText[0] += GetHandleSize(fnName) + 4;
        } else
            lineText[0] = 0;
        if (line && err != 32) {
            if (!lineText[0])
                PutChars("      ", 6L);
            HLock(line);
            pos = PrintFunctionLine(VData(*line), ValueCount(line), pos);
            HUnlock(line);
            PutChar(13L);
            if (pos >= 0 && pos < 100) {
                if (lineNo = lineText[0]) {
                    while (lineNo--)
                        PutChar(32L);
                } else
                    PutChars("      ", 6L);
                while (pos--)
                    PutChar(32L);
                PutChars("\274\r", 2L);
            }
        }
        CurTask.linePending = 0;
    } else
        ShowErrorAlert(lineText);
    (*quadVar)->size = GetHandleSize(quadVar) - 1;
    (*quadVar)->len = GetHandleSize(quadVar) - 0x15;
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    if (err == 13) {
        status = LookupName(0L, "\302ALX", 4L, &latentExpr, 0L, 0L);
        if (status == 0)
            if (ValueCount(latentExpr) == 0)
                status = LookupName(0L, "\302ELX", 4L, &latentExpr, 0L, 0L);
    } else
        status = LookupName(0L, "\302ELX", 4L, &latentExpr, 0L, 0L);
    if (status != 0 || ValueCount(latentExpr) == 0) {
        FlushSessionOutput();
        if (TECurrentColumn(CurTask.te))
            PutChar(13L);
        PushValue(quadVar);
        DisplayValueLine();
        PopValue(&quadVar);
    } else {
        status = TokenizeLine(&latentExpr);
        if (status) {
            PushValue(quadVar);
            DisplayValueLine();
            PopValue(&quadVar);
            gErrorJustReported = -1;
            return;
        }
        gCurItem.code = -2;
        gCurItem.handle = latentExpr;
        (*latentExpr)->temporary = 0;
        HLock(latentExpr);
        gCurItem.pos = (*latentExpr)->len;
        CurTask.lineCur = VData(*latentExpr);
        CurTask.lineEnd = CurTask.lineCur + gCurItem.pos - 1;
        gCurItem.a = 0;
        status = PushExec(&gCurItem);
        CurTask.noResultDisplay = 0;
        CurTask.latentItem = gCurItem;
        CurTask.linePending = 1;
    }
    gErrorJustReported = -1;
}

void ShowErrorAlert(message)
char *message;
{
    char msgP[256];
    GrafPtr savedPort;

    GetPort(&savedPort);
    InitCursor();
    msgP[0] = CStrLen(message);
    BlockMove(message, msgP + 1, (long)msgP[0]);
    ParamText(msgP, "", "", "");
    Alert(337, 0L);
    SetPort(savedPort);
}

void ClearKey1TransFlag()
{
    *(char *)(Key1Trans + 2) = 0;
}

void ActivateWindow()
{
    TEHandle te;
    ControlHandle hScroll, vScroll;
    short strId;
    StringHandle itemText;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort(gEventWindow);
    ClearKey1TransFlag();
    vScroll = 0;
    hScroll = 0;
    te = 0;
    switch (gEventWindow->windowKind) {
    case 2:
        break;
    case 128:
        gCurTask = GetWRefCon(gEventWindow);
        hScroll = CurTask.hScroll;
        vScroll = CurTask.vScroll;
        te = CurTask.te;
        EnableItem(gMenus[3], 0);
        strId = CurTask.siWindow ? 329 : 328;
        itemText = (StringHandle)GetString(strId);
        HLock(itemText);
        SetItem(gMenus[3], 1, *itemText);
        HUnlock(itemText);
        ReleaseResource(itemText);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case 132:
    case 133:
        hScroll = gEdits[gCurEdit].hScroll;
        vScroll = gEdits[gCurEdit].vScroll;
        te = gEdits[gCurEdit].te;
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case 129:
        hScroll = gClipHScroll;
        vScroll = gClipVScroll;
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case 130:
        hScroll = gTasks[GetWRefCon(gEventWindow)].siSpeedControl;
        EnableItem(gMenus[3], 0);
        itemText = (StringHandle)GetString(329);
        HLock(itemText);
        SetItem(gMenus[3], 1, *itemText);
        HUnlock(itemText);
        ReleaseResource(itemText);
        DrawMenuBar();
        break;
    case 131:
        vScroll = gRefScroll;
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    default:
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        break;
    }
    if (te)
        TEActivate(te);
    if (vScroll)
        HiliteControl(vScroll, 0);
    if (hScroll)
        HiliteControl(hScroll, 0);
}

void DeactivateWindow()
{
    TEHandle te;
    ControlHandle hScroll, vScroll;
    Rect r;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort(gEventWindow);
    vScroll = 0;
    hScroll = 0;
    te = 0;
    switch (gEventWindow->windowKind) {
    case 2:
        break;
    case 128:
        gCurTask = GetWRefCon(gEventWindow);
        hScroll = CurTask.hScroll;
        vScroll = CurTask.vScroll;
        te = CurTask.te;
        DrawGrowIcon(gEventWindow);
        break;
    case 132:
    case 133:
        hScroll = gEdits[gCurEdit].hScroll;
        vScroll = gEdits[gCurEdit].vScroll;
        te = gEdits[gCurEdit].te;
        DrawGrowIcon(gEventWindow);
        break;
    case 129:
        hScroll = gClipHScroll;
        vScroll = gClipVScroll;
        DrawGrowIcon(gEventWindow);
        break;
    case 131:
        vScroll = gRefScroll;
        DrawGrowIcon(gEventWindow);
        r = gEventWindow->portRect;
        r.top = r.bottom - 16;
        r.right -= 16;
        EraseRect(&r);
        ValidRect(&r);
        break;
    case 130:
        hScroll = gTasks[GetWRefCon(gEventWindow)].siSpeedControl;
    default:
        break;
    }
    if (te)
        TEDeactivate(te);
    if (vScroll)
        HiliteControl(vScroll, 255);
    if (hScroll)
        HiliteControl(hScroll, 255);
}

long CStrLen(str)
char *str;
{
    long len;

    len = 0;
    while (*str++)
        len++;
    return len;
}

char ToUpperASCII(c)
char c;
{
    if (c >= 'a' && c <= 'z')
        c -= 0x20;
    return c;
}
