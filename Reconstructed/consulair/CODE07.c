/* CODE 7 (printing: page frame, printer output, Print Text, Print Objects and the
 * object-list dialog filter) in the form Consulair Mac C 5.02 compiles into MacAPL's
 * exact bytes: all 3594 bytes of the segment (thirteen functions, the filter glue and
 * three literals), the compiler's bytes identical and the 601 bytes in 257 fields the
 * linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE07.c 7
 *
 * Same behaviour as src/CODE07_print.c, bugs included. What the exact form showed:
 *  - the filter glue at $0CCC is an inline '#asm' block at the end of CmdPrintObjects,
 *    after its 'return err;' and followed by a bare 'return;' (the second bra.w to the
 *    epilogue at $0CE0); its label ListFilterGlue is what ModalDialog gets (pea d16(PC));
 *  - PrintEnd, PrintStartPage, PrintEndPage, PrintNewLine, PrintChar, PrintBuffer,
 *    PrintPicture and ListDialogFilter return long (ext.l / moveq #-1), not short;
 *    FontLineHeight and FontCharWidth return short;
 *  - the line and column tests are post-increments, gPrintLine++ > gLinesPerPage and
 *    gPrintColumn++ > gPrintCharsPerLine (addq, load, subq); PrintPicture's test is
 *    gPrintLine + lines > gLinesPerPage with lines a signed long (the bge);
 *  - CmdPrintObjects' object loop is not a for(;;): it is a label and a backward goto
 *    inside two nested ifs, if (LNextCell(..)) if (LGetSelect(..)) { ..; goto nextObject; }
 *    (both beq.w straight past the loop; 'if (!x) break;' gives bne/jmp), and the
 *    LookupName failure is 'goto finish;' (the jmp to PrintEnd);
 *  - CmdPrintObjects reuses variables: one long is GetDItem's item handle and err
 *    (A6-$132), and LFind writes the cell's offset and length into itemHit and itemType
 *    (no cellOffset/cellLen); its frame has holes (a short at A6-$12, a long at A6-$136,
 *    24 bytes at A6-$152, 8 at A6-$162, 12 below objCount), kept as unused locals;
 *    cell.h is set before cell.v for the cell size; the values switch's default has no
 *    break;
 *  - the CR and six blanks are a string literal ("\r      ", lea d16(PC)), not static
 *    data, and ParamText's three empty strings are the C literal "" (one NUL byte);
 *  - ListDialogFilter: the keyDown case comes first in the source; PtInRect is given
 *    &where (Consulair pushes the Point it points to); 'where' is a long; the OK
 *    button's hilite is ListHasSelection(..) ? (char)0 : (char)255 (move.b/ext.w);
 *  - CmdPrintText's err is a short tested in the assignment, if (err = PrintBegin());
 *    the case bodies are in the source order 128, 132/133, 129, 131, default;
 *  - Consulair's names: TextBox (not TETextBox), GetDItem, LDoDraw, LFind; PrOpenDoc and
 *    LNew are glue returning pointers (in A0); PrintChar's c is an unsigned char
 *    compared with 13; its 'return (long)PrintNewLine;' is the address (pea d16(PC)).
 * The declarations below are only what CODE 7 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef Handle ControlHandle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Point { short v, h; } Point;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct FontInfo { short ascent, descent, widMax, leading; } FontInfo;
typedef struct GrafPort {
    short device;                       /* +$00 */
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    char pad0[0x30 - 0x18];
    Point pnLoc;                        /* +$30 */
} GrafPort, *GrafPtr;
typedef struct WindowRecord {
    char pad0[0x6C];
    short windowKind;                   /* +$6C */
    char pad1[0x7A - 0x6E];
    Handle updateRgn;                   /* +$7A */
} WindowRecord, *WindowPeek;
typedef char *DialogPtr;
typedef char *WindowPtr;
typedef struct EventRecord {
    short what;                         /* +$0 */
    long message;                       /* +$2 */
    long when;                          /* +$6 */
    long where;                         /* +$A, a Point */
    short modifiers;                    /* +$E */
} EventRecord;
typedef struct TERec {
    char pad0[0x20];
    short selStart;                     /* +$20 */
    short selEnd;                       /* +$22 */
    char pad1[0x3C - 0x24];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
} TERec, *TEPtr, **TEHandle;
typedef struct TPrint {
    char pad0[0x44];
    char bJDocLoop;                     /* +$44 (prJob) */
} TPrint, *TPPrint, **THPrint;
typedef struct ListRec {
    char pad0[0x24];
    char selFlags;                      /* +$24 */
    char pad1[0x50 - 0x25];
    Handle cells;                       /* +$50 */
} ListRec, *ListPtr, **ListHandle;
typedef struct TPrStatus { char data[26]; } TPrStatus;
typedef struct APLValue {
    long size;
    char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long shape[1];             /* +$10 */
} APLValue, **APLValueHandle;
struct TaskRecord {
    char pad0[0x4];
    WindowPtr window;                   /* +$4 */
    char pad1[0xA4 - 0x8];
    TEHandle te;                        /* +$A4 */
    char pad2[0xAC - 0xA8];
    long outputMode;                    /* +$AC */
    char pad3[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad4[0xDE - 0xD4];
    char wsName[64];                    /* +$DE */
    char pad5[0x19A - 0x11E];
};
struct EditRecord {
    char pad0[0xB4];
    TEHandle te;                        /* +$B4 */
    char pad1[0xD2 - 0xB8];
};
struct PrintFlags {
    unsigned pageNumbers : 1;
    unsigned values : 1;
    unsigned shapes : 1;
    unsigned date : 1;
    unsigned newPage : 1;
    unsigned wsName : 1;
};
extern TEHandle gScrollTE;
extern ListHandle gDlgList;
extern DialogPtr gPrintProgressDlg;
extern THPrint gPrintRec;
extern GrafPtr gPrintPortOrVRFlag;
extern short gPageNo;
extern short gPrintLine;
extern short gPrintColumn;
extern short gLinesPerPage;
extern short gPrintCharsPerLine;
extern unsigned long gPrintTime;
extern StringHandle gListingHeader;
extern struct PrintFlags gPrintFlags;
extern TEHandle gClipTE;
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern struct EditRecord gEdits[4];
extern TEHandle gRefTE;
extern long PrJobDialog();
extern GrafPtr PrOpenDoc();
extern ListHandle LNew();
extern short LGetSelect();
extern short LNextCell();
extern long ListHasSelection();
extern long FillObjectList();
extern void SetWatchCursor();
extern long FormatDateTime();
extern long LookupName();
extern long CallSystemName();
extern long PutChars();
extern long PutChar();
extern long PushValue();
extern long PopValue();
extern long DisplayValueLine();
extern short ListFilterGlue();
long PrintStartPage();
long PrintEndPage();
long PrintNewLine();
long PrintEnd();
long PrintBuffer();
long PrintPicture();
long ListDialogFilter();
#define PrintErr (*(short *)0x944)
#define MonkeyLives (*(short *)0x100)
#define Time (*(unsigned long *)0x20C)
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

short FontLineHeight()
{
    FontInfo info;

    GetFontInfo(&info);
    return info.ascent + info.descent + info.leading;
}

short FontCharWidth()
{
    FontInfo info;

    GetFontInfo(&info);
    return info.widMax;
}

long PrinterToPoints(x)
short x;
{
    return x * 72 / 120;
}

long PrintBegin()
{
    short err;

    gPrintPortOrVRFlag = 0;
    PrOpen();
    if (PrintErr) {
        err = PrintErr;
        PrClose();
        Alert(348, 0L);
        return err;
    }
    if (!PrJobDialog(gPrintRec)) {
        PrClose();
        return 1;
    }
    if (PrintErr) {
        err = PrintErr;
        PrClose();
        Alert(348, 0L);
        return err;
    }
    gPrintPortOrVRFlag = PrOpenDoc(gPrintRec, 0L, 0L);
    if (PrintErr) {
        err = PrintErr;
        PrCloseDoc(gPrintPortOrVRFlag);
        PrClose();
        Alert(348, 0L);
        gPrintPortOrVRFlag = 0;
        return err;
    }
    SetPort(gPrintPortOrVRFlag);
    TextFont(242);
    TextSize(12);
    gPrintTime = Time;
    gPrintColumn = 0;
    gPrintLine = 0;
    gPageNo = 0;
    PrintStartPage();
    if (PrintErr)
        return PrintErr;
    gPrintProgressDlg = (DialogPtr)GetNewDialog(340, 0L, -1L);
    DrawDialog(gPrintProgressDlg);
    return 0;
}

long PrintEnd()
{
    TPrStatus status;

    PrintEndPage();
    PrCloseDoc(gPrintPortOrVRFlag);
    if ((*gPrintRec)->bJDocLoop)
        PrPicFile(gPrintRec, 0L, 0L, 0L, &status);
    gPrintPortOrVRFlag = 0;
    PrClose();
    DisposeDialog(gPrintProgressDlg);
    return PrintErr;
}

long PrintStartPage()
{
    char pageNumStr[256];
    short err;

    PrOpenPage(gPrintPortOrVRFlag, 0L);
    if (PrintErr) {
        err = PrintErr;
        PrClosePage(gPrintPortOrVRFlag);
        PrCloseDoc(gPrintPortOrVRFlag);
        PrClose();
        return err;
    }
    SetPort(gPrintPortOrVRFlag);
    TextFont(242);
    TextSize(12);
    gPrintCharsPerLine = (gPrintPortOrVRFlag->portRect.right - gPrintPortOrVRFlag->portRect.left)
                         / FontCharWidth();
    gLinesPerPage = (gPrintPortOrVRFlag->portRect.bottom - gPrintPortOrVRFlag->portRect.top)
                    / (FontLineHeight() + 2);
    gLinesPerPage -= 4;
    gPageNo++;
    gPrintLine = 1;
    gPrintColumn = 1;
    MoveTo(0, FontLineHeight());
    HLock(gListingHeader);
    DrawString(*gListingHeader);
    HUnlock(gListingHeader);
    if (gPrintFlags.pageNumbers) {
        MoveTo(gPrintPortOrVRFlag->portRect.right - (FontCharWidth() << 3), 0);
        Move(0, FontLineHeight());
        DrawText("Page", 0, 4);
        Move(FontCharWidth(), 0);
        NumToString(gPageNo, pageNumStr);
        DrawString(pageNumStr);
    }
    MoveTo(0, 0);
    Move(0, FontLineHeight() + 4);
    Line(gPrintPortOrVRFlag->portRect.right, 0);
    MoveTo(0, (FontLineHeight() << 1) + 4);
    return 0;
}

long PrintEndPage()
{
    char dateStr[256];
    short err;

    MoveTo(0, gPrintPortOrVRFlag->portRect.bottom - 10);
    Move(0, -(FontLineHeight() + 4));
    Line(gPrintPortOrVRFlag->portRect.right, 0);
    if (gPrintFlags.date) {
        MoveTo(gPrintPortOrVRFlag->portRect.right - FontCharWidth() * 20,
               gPrintPortOrVRFlag->portRect.bottom - 10);
        FormatDateTime(gPrintTime, dateStr);
        DrawString(dateStr);
    }
    if (gPrintFlags.wsName) {
        MoveTo(0, gPrintPortOrVRFlag->portRect.bottom - 10);
        DrawText(&CurTask.wsName[1], 0, CurTask.wsName[0]);
    }
    PrClosePage(gPrintPortOrVRFlag);
    if (PrintErr) {
        err = PrintErr;
        PrCloseDoc(gPrintPortOrVRFlag);
        PrClose();
        return err;
    }
    return PrintErr;
}

long PrintNewLine()
{
    if (gPrintLine++ > gLinesPerPage) {
        PrintEndPage();
        if (PrintErr)
            return PrintErr;
        PrintStartPage();
        return PrintErr;
    }
    Move(-gPrintPortOrVRFlag->pnLoc.h, 0);
    Move(0, 14);
    gPrintColumn = 0;
    return 0;
}

long PrintChar(c)
unsigned char c;
{
    if (c == 13)
        return PrintNewLine();
    DrawChar(c);
    if (gPrintColumn++ > gPrintCharsPerLine)
        return (long)PrintNewLine;
    return 0;
}

long PrintBuffer(buf, offset, count)
char *buf;
long offset, count;
{
    unsigned char *cursor;
    short err;

    cursor = (unsigned char *)buf + offset;
    while (count--) {
        err = PrintChar(*cursor++);
        if (err)
            return err;
    }
    return 0;
}

long PrintPicture(value)
APLValueHandle value;
{
    long unused;
    long lines;
    Rect dstRect;
    BitMap *map;

    lines = (*value)->shape[0] / (unsigned short)FontLineHeight() + 1;
    if (gPrintLine + lines > gLinesPerPage) {
        PrintEndPage();
        if (PrintErr)
            return PrintErr;
        PrintStartPage();
        if (PrintErr)
            return PrintErr;
    }
    HLock(value);
    map = (BitMap *)VData(*value);
    map->baseAddr = (Ptr)map + 14;
    dstRect = map->bounds;
    OffsetRect(&dstRect, 8,
               gPrintPortOrVRFlag->portBits.bounds.top + gPrintPortOrVRFlag->pnLoc.v);
    CopyBits(map, &gPrintPortOrVRFlag->portBits, &map->bounds, &dstRect, 0, 0L);
    HUnlock(value);
    while (lines--)
        PrintNewLine();
    return 0;
}

long CmdPrintText()
{
    long selStart, selLen;
    Handle hText;
    short err;

    if (MonkeyLives >= 0)
        return 0;
    switch (((WindowPeek)FrontWindow())->windowKind) {
    case 128:
        gScrollTE = gTasks[GetWRefCon(FrontWindow())].te;
        break;
    case 132:
    case 133:
        gScrollTE = gEdits[GetWRefCon(FrontWindow())].te;
        break;
    case 129:
        gScrollTE = gClipTE;
        break;
    case 131:
        gScrollTE = gRefTE;
        break;
    default:
        SysBeep(1);
        return 0;
    }
    hText = (*gScrollTE)->hText;
    if ((*gScrollTE)->selStart == (*gScrollTE)->selEnd) {
        selStart = 0;
        selLen = (*gScrollTE)->teLength;
    } else {
        selStart = (*gScrollTE)->selStart;
        selLen = (*gScrollTE)->selEnd - selStart;
    }
    if (err = PrintBegin())
        return 0;
    HLock(hText);
    err = PrintBuffer(*hText, selStart, selLen);
    HUnlock(hText);
    PrintEnd();
    return 0;
}

long CmdPrintObjects()
{
    DialogPtr dlg;
    short itemHit;
    short itemType;
    short unused1;
    StringHandle emptyMsg;
    Handle savedCapture;
    char objName[256];
    Rect itemRect;
    Rect bounds;
    APLValueHandle value;
    long err;
    long unused2;
    unsigned long dim;
    char unused3[24];
    ControlHandle okButton;
    Point cell;
    char unused4[8];
    long savedOutputMode;
    long objCount;
    char unused5[12];

    if (((WindowPeek)FrontWindow())->windowKind != 128) {
        SysBeep(1);
        return 1;
    }
    gCurTask = GetWRefCon(FrontWindow());
    GetWTitle(CurTask.window, objName);
    ParamText(objName, "", "", "");
    SetWatchCursor();
    dlg = (DialogPtr)GetNewDialog(339, 0L, -1L);
    GetDItem(dlg, 1, &itemType, &okButton, &itemRect);
    HiliteControl(okButton, 255);
    SetPort(dlg);
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    itemRect.right -= 15;
    SetRect(&bounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&itemRect, &bounds, cell, 0L, dlg, -1, 0, 0, -1);
    (*gDlgList)->selFlags |= 0x54;
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    GetDItem(dlg, 1, &itemType, &err, &itemRect);
    InsetRect(&itemRect, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDItem(dlg, 3, &itemType, &err, &itemRect);
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LDoDraw(0, gDlgList);
    objCount = FillObjectList(gDlgList, 0L);
    UnloadSeg(FillObjectList);
    LDoDraw(-1, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(((WindowPeek)dlg)->updateRgn, gDlgList);
    if (!objCount) {
        bounds = itemRect;
        InsetRect(&bounds, 4, 4);
        emptyMsg = (StringHandle)GetString(340);
        HLock(emptyMsg);
        TextBox(*emptyMsg + 1, *emptyMsg, &bounds, 0);
        HUnlock(emptyMsg);
        HPurge(emptyMsg);
    }
    InitCursor();
    do {
        ModalDialog(ListFilterGlue, &itemHit);
        switch (itemHit) {
        case 1:
            break;
        case 2:
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return 0;
        default:
            itemHit = 0;
        }
    } while (itemHit == 0);
    HideWindow(dlg);
    err = 0;
    if (err = PrintBegin())
        goto done;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 7;
    CurTask.captureHandle = (Handle)gPrintPortOrVRFlag;
    cell.v = 0;
    cell.h = 0;
    if (!LGetSelect(0, &cell, gDlgList))
        LGetSelect(-1, &cell, gDlgList);
nextObject:
        LFind(&itemHit, &itemType, cell, gDlgList);
        HLock((*gDlgList)->cells);
        err = LookupName(0L, *(*gDlgList)->cells + itemHit + 1, itemType - 1, &value, 0L, 0L);
        if (err) {
            HUnlock((*gDlgList)->cells);
            goto finish;
        }
        if ((*value)->sysId)
            CallSystemName(value, 0L);
        if ((*value)->type != 8) {
            PutChars("\r      ", 7L);
            if (gPrintFlags.shapes) {
                PutChar(168L);
                PutChars(*(*gDlgList)->cells + itemHit, (long)itemType);
                PutChar(13L);
                for (dim = 0; dim < (*value)->rank; dim++) {
                    NumToString((*value)->shape[dim], objName);
                    PutChars(&objName[1], (long)objName[0]);
                    PutChar(32L);
                }
                PutChars("\r      ", 7L);
            }
            PutChars(*(*gDlgList)->cells + itemHit, (long)itemType);
        }
        HUnlock((*gDlgList)->cells);
        PutChar(13L);
        if (gPrintFlags.values) {
            switch ((*value)->type) {
            case 12:
            case 14:
                err = PrintPicture(value);
                break;
            default:
                err = PushValue(value);
                err = DisplayValueLine();
                err = PopValue(&value);
            }
        }
        if (LNextCell(0, -1, &cell, gDlgList))
            if (LGetSelect(-1, &cell, gDlgList)) {
                if (gPrintFlags.newPage) {
                    PrintEndPage();
                    PrintStartPage();
                }
                goto nextObject;
            }
finish:
    PrintEnd();
done:
    LDispose(gDlgList);
    DisposeDialog(dlg);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    return err;
#asm
ListFilterGlue
	MOVE.L	(A7)+,A4
	MOVE.L	(A7)+,D2
	MOVE.L	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A4,-(A7)
	JSR	ListDialogFilter
	MOVE.W	D0,4(A7)
	RTS
#endasm
    return;
}

long ListDialogFilter(dialog, event, itemHit)
DialogPtr dialog;
EventRecord *event;
short *itemHit;
{
    short itemType;
    Handle item;
    Rect itemRect;
    long where;

    switch (event->what) {
    case 3:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (!ListHasSelection(gDlgList)) {
                SysBeep(1);
                *itemHit = 0;
            } else
                *itemHit = 1;
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        }
        break;
    case 1:
        where = event->where;
        GlobalToLocal(&where);
        GetDItem(dialog, 3, &itemType, &item, &itemRect);
        if (PtInRect(&where, &itemRect)) {
            LClick(where, event->modifiers, gDlgList);
            GetDItem(dialog, 1, &itemType, &item, &itemRect);
            HiliteControl(item, ListHasSelection(gDlgList) ? (char)0 : (char)255);
        }
        break;
    }
    return 0;
}
