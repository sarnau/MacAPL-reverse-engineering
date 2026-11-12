/* CODE 7 - printing: the page frame, text output to the printer port, and
 * the File menu's Print Text and Print Objects.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * PrintEnd, PrintStartPage, PrintEndPage and PrintNewLine return the Print
 * Manager's PrintErr (or 0); only PrintChar uses the result.
 */
#include "MacAPL.h"

/* gPrintFlags bits (a bit field in the source; see CODE 11 CmdPageFormat) */
enum {
    pfPageNumbers = 0x8000,
    pfValues      = 0x4000,
    pfShapes      = 0x2000,
    pfDate        = 0x1000,
    pfNewPage     = 0x0800,
    pfWSName      = 0x0400
};

#define ListCells   ((Handle)(*gDlgList)->cells)   /* the list's cell data */
#define PrPort  ((TPPrPort)gPrintPortOrVRFlag)  /* the printing port, while printing */

static TokenByte sCRSixBlanks[7] = { tokCR, ' ', ' ', ' ', ' ', ' ', ' ' };  /* $70E02 */

/* Line height of the port's font. ($70000) */
short FontLineHeight(void)
{
    FontInfo info;

    GetFontInfo(&info);
    return info.ascent + info.descent + info.leading;
}

/* Widest character of the port's font. ($7001E) */
short FontCharWidth(void)
{
    FontInfo info;

    GetFontInfo(&info);
    return info.widMax;
}

/* 120-dpi printer units to points. Unreferenced. ($70034) */
long PrinterToPoints(short x)
{
    return (long)x * 72 / 120;
}

/* Start a print job: job dialog, open the document and the first page, and
   show the "Printing" dialog (DLOG 340). Returns 0, 1 when the job dialog
   was cancelled, or the Print Manager error. ($70054) */
long PrintBegin(void)
{
    OSErr err;

    gPrintPortOrVRFlag = NULL;
    PrOpen();
    if (PrintErr != noErr) {
        err = PrintErr;
        PrClose();
        Alert(kAlertNoPrinter, NULL);               /* no printer */
        return err;
    }
    if (!PrJobDialog(gPrintRec)) {
        PrClose();
        return 1;
    }
    if (PrintErr != noErr) {
        err = PrintErr;
        PrClose();
        Alert(kAlertNoPrinter, NULL);
        return err;
    }
    gPrintPortOrVRFlag = (GrafPtr)PrOpenDoc(gPrintRec, NULL, NULL);
    if (PrintErr != noErr) {
        err = PrintErr;
        PrCloseDoc(PrPort);
        PrClose();
        Alert(kAlertNoPrinter, NULL);
        gPrintPortOrVRFlag = NULL;
        return err;
    }
    SetPort(gPrintPortOrVRFlag);
    TextFont(242);                      /* APL */
    TextSize(12);
    gPrintTime = Time;
    gPrintColumn = 0;
    gPrintLine = 0;
    gPageNo = 0;
    PrintStartPage();
    if (PrintErr != noErr)
        return PrintErr;
    gPrintProgressDlg = GetNewDialog(kDialogPrinting, NULL, (WindowPtr)-1);
    DrawDialog(gPrintProgressDlg);
    return 0;
}

/* Finish the job: last page, close the document, spool. ($70168) */
long PrintEnd(void)
{
    TPrStatus status;

    PrintEndPage();
    PrCloseDoc(PrPort);
    if ((*gPrintRec)->prJob.bJDocLoop != 0)     /* spooled: print the spool file */
        PrPicFile(gPrintRec, NULL, NULL, NULL, &status);
    gPrintPortOrVRFlag = NULL;
    PrClose();
    DisposeDialog(gPrintProgressDlg);
    return PrintErr;
}

/* Open a page and draw its header: the listing title, "Page n" at the
   right, and a rule. On an error the job is closed. ($701B6) */
long PrintStartPage(void)
{
    Str255 pageNumStr;
    short err;

    PrOpenPage(PrPort, NULL);
    if (PrintErr != noErr) {
        err = PrintErr;
        PrClosePage(PrPort);
        PrCloseDoc(PrPort);
        PrClose();
        return err;
    }
    SetPort(gPrintPortOrVRFlag);
    TextFont(242);
    TextSize(12);
    gPrintCharsPerLine = (short)(gPrintPortOrVRFlag->portRect.right - gPrintPortOrVRFlag->portRect.left)
                         / FontCharWidth();
    gLinesPerPage = (short)(gPrintPortOrVRFlag->portRect.bottom - gPrintPortOrVRFlag->portRect.top)
                    / (short)(FontLineHeight() + 2);
    gLinesPerPage -= 4;                 /* header and footer */
    gPageNo++;
    gPrintLine = 1;
    gPrintColumn = 1;

    MoveTo(0, FontLineHeight());
    HLock((Handle)gListingHeader);
    DrawString(*gListingHeader);
    HUnlock((Handle)gListingHeader);
    if (gPrintFlags & pfPageNumbers) {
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

/* Draw the page footer (a rule, the date and the workspace name, as
   chosen in Page Format) and close the page. ($702FA) */
long PrintEndPage(void)
{
    Str255 dateStr;
    short err;

    MoveTo(0, gPrintPortOrVRFlag->portRect.bottom - 10);
    Move(0, -(FontLineHeight() + 4));
    Line(gPrintPortOrVRFlag->portRect.right, 0);
    if (gPrintFlags & pfDate) {
        MoveTo(gPrintPortOrVRFlag->portRect.right - FontCharWidth() * 20,
               gPrintPortOrVRFlag->portRect.bottom - 10);
        FormatDateTime(gPrintTime, dateStr);
        DrawString(dateStr);
    }
    if (gPrintFlags & pfWSName) {
        MoveTo(0, gPrintPortOrVRFlag->portRect.bottom - 10);
        DrawText((Ptr)&CurTask.wsName[1], 0, (signed char)CurTask.wsName[0]);
    }
    PrClosePage(PrPort);
    if (PrintErr != noErr) {
        err = PrintErr;
        PrCloseDoc(PrPort);
        PrClose();
        return err;
    }
    return PrintErr;
}

/* Next printed line, or the next page when this one is full. ($703F2) */
long PrintNewLine(void)
{
    if (++gPrintLine - 1 > gLinesPerPage) {
        PrintEndPage();
        if (PrintErr != noErr)
            return PrintErr;
        PrintStartPage();
        return PrintErr;
    }
    Move(-gPrintPortOrVRFlag->pnLoc.h, 0);
    Move(0, 14);
    gPrintColumn = 0;
    return 0;
}

/* Print one character (output mode 7). ($7044E) */
long PrintChar(unsigned char c)
{
    if (c == tokCR)
        return PrintNewLine();
    DrawChar(c);
    if (++gPrintColumn - 1 > gPrintCharsPerLine)
        /* BUG (new): returns the address of PrintNewLine instead of calling it
           ($70488), so a long line is never wrapped; the non-zero result
           stops PrintBuffer, so Print Text ends at the first over-long line */
        return (long)PrintNewLine;
    return 0;
}

/* Print count bytes of buf from offset; stops at the first non-zero
   PrintChar result (taken as a short: err is a short, so of PrintChar's
   bogus address only the low word is tested). ($70494) */
long PrintBuffer(char *buf, long offset, long count)
{
    unsigned char *cursor;
    short err;

    cursor = (unsigned char *)buf + offset;
    while (count-- != 0) {
        if ((err = PrintChar(*cursor++)) != 0)
            return err;
    }
    return 0;
}

/* Print a bitmap value (rank-2 tPictureBits) at the pen position, starting
   a new page when it doesn't fit. ($704EC) */
long PrintPicture(APLValueHandle value)
{
    long lines;
    BitMap *map;
    Rect dstRect;

    lines = (unsigned long)VShape(*value)[0] / (unsigned short)FontLineHeight() + 1;  /* signed: the test is a bge */
    if (gPrintLine + lines > gLinesPerPage) {
        PrintEndPage();
        if (PrintErr != noErr)
            return PrintErr;
        PrintStartPage();
        if (PrintErr != noErr)
            return PrintErr;
    }
    HLock((Handle)value);
    /* BUG (new): CmdPrintObjects sends tPict values here too; their data is
       the PicHandle, which the baseAddr store overwrites, and the "bounds" are
       read past the end of the $1C-byte value ($70582) */
    map = (BitMap *)VData(*value);
    map->baseAddr = (Ptr)map + 0xE;     /* the bits follow the BitMap */
    dstRect = map->bounds;
    OffsetRect(&dstRect, 8,
               gPrintPortOrVRFlag->portBits.bounds.top + gPrintPortOrVRFlag->pnLoc.v);
    CopyBits(map, &gPrintPortOrVRFlag->portBits, &map->bounds, &dstRect, srcCopy, NULL);
    HUnlock((Handle)value);
    while (lines-- != 0)
        PrintNewLine();
    return 0;
}

/* File > Print Text: the selection (or all) of the front window's text.
   Does nothing while the Monkey runs. ($705FE) */
long CmdPrintText(void)
{
    Handle hText;
    long selStart, selLen;

    if (MonkeyLives >= 0)
        return 0;
    switch (((WindowPeek)FrontWindow())->windowKind) {
    case kMacAPLSession:
        gScrollTE = gTasks[GetWRefCon(FrontWindow())].te;
        break;
    case kMacAPLClipboard:
        gScrollTE = gClipTE;
        break;
    case kMacAPLReference:
        gScrollTE = gRefTE;
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        gScrollTE = gEdits[GetWRefCon(FrontWindow())].te;
        break;
    default:                            /* also the SI window */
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
    if ((short)PrintBegin() != 0)
        return 0;
    HLock(hText);
    PrintBuffer(*hText, selStart, selLen);
    HUnlock(hText);
    PrintEnd();
    return 0;
}

/* File > Print Objects: choose objects of the front workspace in DLOG 339
   and print their names, shapes and values (as chosen in Page Format) by
   sending the task's output to the printer (output mode 7). ($70756) */
long CmdPrintObjects(void)
{
    DialogPtr dlg;
    short itemType, itemHit;
    Handle item;
    ControlHandle okButton;
    Rect itemRect, bounds;
    Cell cell;
    Str255 objName;
    StringHandle emptyMsg;
    long objCount;
    long savedOutputMode;               /* deliberately uninitialized: see the BUG below */
    Handle savedCapture;
    APLValueHandle value;
    unsigned long dim;
    long err;
    short cellOffset, cellLen;

    if (((WindowPeek)FrontWindow())->windowKind != kMacAPLSession) {
        SysBeep(1);
        return 1;
    }
    gCurTask = GetWRefCon(FrontWindow());
    GetWTitle(CurTask.window, objName);
    ParamText(objName, (ConstStringPtr)"\p", (ConstStringPtr)"\p", (ConstStringPtr)"\p");
    SetWatchCursor();
    dlg = GetNewDialog(kDialogPrintObjects, NULL, (WindowPtr)-1);
    GetDialogItem(dlg, 1, &itemType, (Handle *)&okButton, &itemRect);
    HiliteControl(okButton, 255);       /* OK is dimmed until something is selected */
    SetPort(dlg);

    /* A one-column list in item 3, with a vertical scroll bar */
    GetDialogItem(dlg, 3, &itemType, &item, &itemRect);
    itemRect.right -= 15;
    SetRect(&bounds, 0, 0, 1, 0);
    cell.v = 16;                        /* cell size */
    cell.h = 200;
    gDlgList = LNew(&itemRect, &bounds, cell, 0, dlg, true, false, false, true);
    (*gDlgList)->selFlags |= lExtendDrag | lNoExtend | lUseSense;
    GetDialogItem(dlg, 3, &itemType, &item, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    GetDialogItem(dlg, 1, &itemType, &item, &itemRect);     /* outline the default button */
    InsetRect(&itemRect, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDialogItem(dlg, 3, &itemType, &item, &itemRect);

    SetWatchCursor();
    LDelRow(0, 0, gDlgList);                /* all rows */
    LSetDrawingMode(false, gDlgList);       /* LDoDraw */
    objCount = FillObjectList(gDlgList, 0);
    UnloadSeg((void *)FillObjectList);
    LSetDrawingMode(true, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(((WindowPeek)dlg)->updateRgn, gDlgList);
    if (objCount == 0) {
        bounds = itemRect;
        InsetRect(&bounds, 4, 4);
        emptyMsg = GetString(340);
        HLock((Handle)emptyMsg);
        /* BUG (new): the length passed is the string's master pointer, not
           its length byte ($70986) */
        TETextBox((Ptr)(*emptyMsg + 1), (long)*emptyMsg, &bounds, 0);
        HUnlock((Handle)emptyMsg);
        HPurge((Handle)emptyMsg);
    }
    InitCursor();

    /* The filter is ListDialogFilter, reached through a small asm glue
       ($70CCC) that moves the Pascal arguments into registers */
    do {
        ModalDialog((ModalFilterUPP)(void *)ListDialogFilter, &itemHit);
        switch (itemHit) {
        case 1:                         /* Print */
            break;
        case 2:                         /* Cancel */
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return 0;
        default:
            itemHit = 0;
            break;
        }
    } while (itemHit == 0);
    HideWindow(dlg);

    err = 0;
    if ((err = PrintBegin()) != 0)
        /* BUG: this skips saving outputMode and captureHandle, and the exit
           restores them from uninitialized locals */
        goto done;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 7;             /* the printer */
    CurTask.captureHandle = (Handle)gPrintPortOrVRFlag;

    /* Walk the selected cells */
    cell.v = 0;
    cell.h = 0;
    if (!LGetSelect(false, &cell, gDlgList))
        LGetSelect(true, &cell, gDlgList);
    for (;;) {
        LGetCellDataLocation(&cellOffset, &cellLen, cell, gDlgList);   /* LFind */
        HLock(ListCells);
        err = LookupName(NULL, *ListCells + cellOffset + 1, (short)(cellLen - 1),
                         &value, NULL, NULL);
        if (err != errNone) {
            HUnlock(ListCells);
            break;
        }
        if ((*value)->sysId != sidNone)
            CallSystemName(value, 0);
        /* A function's ∇ header is printed by DisplayValue itself */
        if ((*value)->type != tFunction) {
            PutChars(sCRSixBlanks, 7);
            if (gPrintFlags & pfShapes) {
                SessionPutChar(tokRho);
                PutChars((TokenByte *)*ListCells + cellOffset, cellLen);
                SessionPutChar(tokCR);
                for (dim = 0; dim < (*value)->rank; dim++) {
                    NumToString(VShape(*value)[dim], objName);
                    PutChars(&objName[1], (signed char)objName[0]);
                    SessionPutChar(tokSpace);
                }
                PutChars(sCRSixBlanks, 7);
            }
            PutChars((TokenByte *)*ListCells + cellOffset, cellLen);
        }
        HUnlock(ListCells);
        SessionPutChar(tokCR);
        if (gPrintFlags & pfValues) {
            switch ((*value)->type) {
            case tPict:
            case tPictureBits:
                err = PrintPicture(value);
                break;
            default:
                err = PushValue(value);
                err = DisplayValueLine();
                err = PopValue(&value);
                break;
            }
        }
        if (!LNextCell(false, true, &cell, gDlgList))
            break;
        if (!LGetSelect(true, &cell, gDlgList))
            break;
        if (gPrintFlags & pfNewPage) {
            PrintEndPage();
            PrintStartPage();
        }
    }
    PrintEnd();

done:
    LDispose(gDlgList);
    DisposeDialog(dlg);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    return err;
}

/* ModalDialog filter for the object lists (Print Objects and others): a
   click in the list goes to LClick and dims OK while nothing is selected;
   Return and Enter press OK (or beep with no selection); Tab gives item 40,
   which the dialog loops ignore. ($70CE4) */
long ListDialogFilter(DialogPtr dialog, EventRecord *event, short *itemHit)
{
    Point where;
    short itemType;
    Handle item;
    Rect itemRect;

    switch (event->what) {
    case mouseDown:
        where = event->where;
        GlobalToLocal(&where);
        GetDialogItem(dialog, 3, &itemType, &item, &itemRect);
        if (PtInRect(where, &itemRect)) {
            LClick(where, event->modifiers, gDlgList);
            GetDialogItem(dialog, 1, &itemType, &item, &itemRect);
            HiliteControl((ControlHandle)item, ListHasSelection(gDlgList) ? 0 : -1);
        }
        break;
    case keyDown:
        switch (event->message & 0xFF) {
        case 3:                         /* Enter */
        case 13:                        /* Return */
            if (!ListHasSelection(gDlgList)) {
                SysBeep(1);
                *itemHit = 0;
            } else
                *itemHit = 1;
            return -1;
        case 9:                         /* Tab */
            *itemHit = 40;
            return -1;
        }
        break;
    }
    return 0;
}
