/* CODE 11 - File menu helpers: date stamp, Page Setup, Page Format and Quit.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Low-memory globals (SysEqu); MacAPLGlobals.h only lists them */

/* gPrintFlags: the Page Format options. A bit field in the source (the
   binary sets them with the compiler's bit-field helper, counting from the
   top bit); written here as masks. */
enum {
    pfPageNumbers = 0x8000,     /* item 5 */
    pfValues      = 0x4000,     /* item 4 */
    pfShapes      = 0x2000,     /* item 3 */
    pfDate        = 0x1000,     /* item 6 */
    pfNewPage     = 0x0800,     /* item 7 */
    pfWSName      = 0x0400      /* item 8 */
};

/* dst := the long date, a blank and the time (no seconds) of secs. Always
   returns 0; the callers ignore it. ($B0000) */
long FormatDateTime(unsigned long secs, unsigned char *dst)
{
    unsigned char *tail;
    unsigned char timeStr[80];      /* 80 bytes in the frame, not a Str255 */

    IUDateString(secs, longDate, dst);
    tail = dst + dst[0] + 1;
    *tail++ = ' ';
    dst[0]++;
    IUTimeString(secs, false, timeStr);
    BlockMove(timeStr + 1, tail, (signed char)timeStr[0]);
    dst[0] += timeStr[0];
    return 0;
}

/* -1 when any cell of list is selected, else 0. ($B007A) */
long ListHasSelection(ListHandle list)
{
    Cell cell;

    *(long *)&cell = 0;
    if (LGetSelect(false, &cell, list))     /* is cell (0,0) selected? */
        return -1;
    if (LGetSelect(true, &cell, list))      /* any selected cell after it */
        return -1;
    return 0;
}

/* File > Page Setup: the Print Manager's style dialog. ($B00C2) */
long CmdPageSetup(void)
{
    InitCursor();
    PrOpen();
    if (PrintErr != noErr)
        Alert(kAlertNoPrinter, NULL);               /* no printer */
    else
        PrStlDialog(gPrintRec);
    PrClose();
    return PrintErr;
}

/* File > Page Format: DLOG 342, the listing options and header. ($B00FE) */
long CmdPageFormat(void)
{
    DialogPtr dlg;
    short itemHit, itemType;
    Rect itemRect;
    ControlHandle shapeBox, valuesBox, pageNumBox, dateBox, newPageBox, wsNameBox;
    Handle headerItem;
    Str255 header;
    unsigned short newFlags;

    dlg = GetNewDialog(kDialogPageFormat, NULL, (WindowPtr)-1);
    GetDialogItem(dlg, 3, &itemType, (Handle *)&shapeBox, &itemRect);
    GetDialogItem(dlg, 4, &itemType, (Handle *)&valuesBox, &itemRect);
    GetDialogItem(dlg, 5, &itemType, (Handle *)&pageNumBox, &itemRect);
    GetDialogItem(dlg, 6, &itemType, (Handle *)&dateBox, &itemRect);
    GetDialogItem(dlg, 7, &itemType, (Handle *)&newPageBox, &itemRect);
    GetDialogItem(dlg, 8, &itemType, (Handle *)&wsNameBox, &itemRect);
    GetDialogItem(dlg, 9, &itemType, &headerItem, &itemRect);
    newFlags = gPrintFlags;
    SetControlValue(pageNumBox, (newFlags & pfPageNumbers) != 0);
    SetControlValue(dateBox, (newFlags & pfDate) != 0);
    SetControlValue(shapeBox, (newFlags & pfShapes) != 0);
    SetControlValue(valuesBox, (newFlags & pfValues) != 0);
    SetControlValue(newPageBox, (newFlags & pfNewPage) != 0);
    SetControlValue(wsNameBox, (newFlags & pfWSName) != 0);
    HLock((Handle)gListingHeader);
    SetDialogItemText(headerItem, *gListingHeader);
    HUnlock((Handle)gListingHeader);
    SelectDialogItemText(dlg, 9, 0, 9999);
    InitCursor();

    /* Each check box flips its option (flag := !flag) */
    do {
        ModalDialog(NULL, &itemHit);
        switch (itemHit) {
        case 1:                         /* OK */
            break;
        case 2:                         /* Cancel */
            DisposeDialog(dlg);
            return 0;
        case 3:
            newFlags ^= pfShapes;
            SetControlValue(shapeBox, (newFlags & pfShapes) != 0);
            itemHit = 0;
            break;
        case 4:
            newFlags ^= pfValues;
            SetControlValue(valuesBox, (newFlags & pfValues) != 0);
            itemHit = 0;
            break;
        case 5:
            newFlags ^= pfPageNumbers;
            SetControlValue(pageNumBox, (newFlags & pfPageNumbers) != 0);
            itemHit = 0;
            break;
        case 6:
            newFlags ^= pfDate;
            SetControlValue(dateBox, (newFlags & pfDate) != 0);
            itemHit = 0;
            break;
        case 7:
            newFlags ^= pfNewPage;
            SetControlValue(newPageBox, (newFlags & pfNewPage) != 0);
            itemHit = 0;
            break;
        case 8:
            newFlags ^= pfWSName;
            SetControlValue(wsNameBox, (newFlags & pfWSName) != 0);
            itemHit = 0;
            break;
        default:
            itemHit = 0;
            break;
        }
    } while (itemHit == 0);

    GetDialogItemText(headerItem, header);
    DisposeDialog(dlg);
    if (itemHit == 2)                   /* dead: Cancel returned above */
        return 0;
    gPrintFlags = newFlags;
    /* BUG (new): the length byte + 1 is computed in 8 bits and then sign-extended
       ($B0432), so a header of 127-254 characters gives PtrToXHand a negative size
       and isn't stored, and one of 255 empties the header; the result is unchecked */
    PtrToXHand(header, (Handle)gListingHeader, (signed char)(header[0] + 1));
    return 0;
}

/* File > Quit: close every window, then save the clipboard to the desk scrap
   and leave. Does nothing while the Monkey runs. ($B0444) */
long CmdQuit(void)
{
    WindowPtr prevFront;

    if (MonkeyLives >= 0)
        return 0;
    /* Stop when no window is left or the front one refused to close */
    prevFront = (WindowPtr)-1;
    while (FrontWindow() != NULL && FrontWindow() != prevFront) {
        prevFront = FrontWindow();
        CloseFrontWindow();
        if (gErrorJustReported)
            return 0;
    }
    SetWatchCursor();
    switch (gClipboardState) {
    case csText:
        ZeroScrap();
        TEToScrap();
        break;
    case csPicture:
        ZeroScrap();
        HLock((Handle)gPrivScrap);
        PutScrap(GetHandleSize((Handle)gPrivScrap), 'PICT', (Ptr)*gPrivScrap);
        break;
    }
    NetClose();
    SetKey1TransFlag();
    ExitToShell();
    return 0;   /* not reached */
}
