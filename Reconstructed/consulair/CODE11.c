/* CODE 11 (the date stamp, ListHasSelection, Page Setup, Page Format, Quit) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 1274 bytes of the
 * segment, 1124 decided by the compiler and identical, 150 filled in by the linker
 * (66 fields: A5 offsets, jump-table calls, label displacements), consistent.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE11.c 11
 *
 * Same behaviour as src/CODE11_filecmds.c. What the exact form showed:
 *  - FormatDateTime returns a long and ends with 'return 0' (the clr.l D0 before its
 *    unlk; src/ has it void); its time string is char timeStr[80], not a Str255, and
 *    is declared before tail (A6-$60, then tail at A6-$64);
 *  - the end of the date is written dst + 1 + dst[0]: Consulair then loads dst before
 *    the length byte (A0, then A1 for the byte); dst + dst[0] + 1 reads the byte first;
 *  - IUDateString, IUTimeString, LGetSelect, PrOpen, PrClose, PrStlDialog and TEToScrap
 *    are library glue (C calls, arguments in D0, D1, D2), not traps; 'true' for
 *    LGetSelect is -1 (moveq #-1);
 *  - ListHasSelection's cell is a plain long cleared with cell = 0;
 *  - CmdPageSetup tests if (PrintErr) on the low-memory word $944 directly;
 *  - CmdPageFormat: gPrintFlags is the bit-field struct of CODE 10, copied whole into a
 *    2-byte struct local (move.w), read as fields (btst/sne/neg.b), and each check box
 *    is flipped with flag = flag ? 0 : 1 (btst/beq, clr.b or move.b #1, then the
 *    runtime's _SETBITS with D7 = offset<<8 | width): '!flag' compiles differently;
 *  - its case bodies are in the source order 1, 2, 7, 5, 6, 3, 4, 8, default (the jump
 *    table is in item order); case 2 returns (so the one epilogue sits there), the
 *    others break, and default has no break;
 *  - its frame has holes: 10 bytes between itemType and header, 20 between itemRect and
 *    the control handles, 4 between headerItem and wsNameBox, 28 above newFlags; they
 *    are kept here as unused locals (the original's names for them are unknown); the
 *    handles are declared pageNum, date, newPage, shape, values, headerItem;
 *  - the Dialog Manager calls use the old names GetDItem, SetIText, SelIText, GetIText,
 *    SetCtlValue, but DisposeDialog (DisposDialog is not built in);
 *  - the header length is (char)(header[0] + 1): the byte add, then ext.w/ext.l, i.e.
 *    the sign-extension "bug" is a cast in the source;
 *  - CmdQuit: prevFront is a long, not a WindowPtr (move.l #-1; a pointer cast gives
 *    lea -1.w); the loop is while (FrontWindow()) { if ((long)FrontWindow() ==
 *    prevFront) break; ... }; the clipboard switch's last case has no break, and the function
 *    has no final return (it falls off after ExitToShell, a bra.w to the epilogue).
 * The declarations below are only what CODE 11 needs, with the binary's offsets.
 */
typedef char **Handle;
typedef Handle StringHandle;
typedef Handle ControlHandle;
typedef char *DialogPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
struct PrintFlags {
    unsigned pageNumbers : 1;
    unsigned values : 1;
    unsigned shapes : 1;
    unsigned date : 1;
    unsigned newPage : 1;
    unsigned wsName : 1;
};
extern Handle gPrintRec;
extern StringHandle gListingHeader;
extern struct PrintFlags gPrintFlags;
extern unsigned char gErrorJustReported;
extern Handle gPrivScrap;
extern short gClipboardState;
extern void CloseFrontWindow();
extern void SetWatchCursor();
extern void NetClose();
extern void SetKey1TransFlag();
extern short TEToScrap();
extern short LGetSelect();
#define PrintErr (*(short *)0x944)
#define MonkeyLives (*(short *)0x100)

long FormatDateTime(secs, dst)
unsigned long secs;
unsigned char *dst;
{
    char timeStr[80];
    unsigned char *tail;

    IUDateString(secs, 1, dst);
    tail = dst + 1 + dst[0];
    *tail++ = ' ';
    dst[0]++;
    IUTimeString(secs, 0, timeStr);
    BlockMove(timeStr + 1, tail, (long)timeStr[0]);
    dst[0] += timeStr[0];
    return 0;
}

long ListHasSelection(list)
Handle list;
{
    long cell;

    cell = 0;
    if (LGetSelect(0, &cell, list))
        return -1;
    if (LGetSelect(-1, &cell, list))
        return -1;
    return 0;
}

long CmdPageSetup()
{
    InitCursor();
    PrOpen();
    if (PrintErr)
        Alert(348, 0L);
    else
        PrStlDialog(gPrintRec);
    PrClose();
    return PrintErr;
}

long CmdPageFormat()
{
    DialogPtr dlg;
    short itemHit, itemType;
    char unused1[10];
    char header[256];
    Rect itemRect;
    char unused2[20];
    ControlHandle pageNumBox, dateBox, newPageBox, shapeBox, valuesBox;
    Handle headerItem;
    long unused3;
    ControlHandle wsNameBox;
    char unused4[28];
    struct PrintFlags newFlags;

    dlg = (DialogPtr)GetNewDialog(342, 0L, -1L);
    GetDItem(dlg, 3, &itemType, &shapeBox, &itemRect);
    GetDItem(dlg, 4, &itemType, &valuesBox, &itemRect);
    GetDItem(dlg, 5, &itemType, &pageNumBox, &itemRect);
    GetDItem(dlg, 6, &itemType, &dateBox, &itemRect);
    GetDItem(dlg, 7, &itemType, &newPageBox, &itemRect);
    GetDItem(dlg, 8, &itemType, &wsNameBox, &itemRect);
    GetDItem(dlg, 9, &itemType, &headerItem, &itemRect);
    newFlags = gPrintFlags;
    SetCtlValue(pageNumBox, newFlags.pageNumbers);
    SetCtlValue(dateBox, newFlags.date);
    SetCtlValue(shapeBox, newFlags.shapes);
    SetCtlValue(valuesBox, newFlags.values);
    SetCtlValue(newPageBox, newFlags.newPage);
    SetCtlValue(wsNameBox, newFlags.wsName);
    HLock(gListingHeader);
    SetIText(headerItem, *gListingHeader);
    HUnlock(gListingHeader);
    SelIText(dlg, 9, 0, 9999);
    InitCursor();
    do {
        ModalDialog(0L, &itemHit);
        switch (itemHit) {
        case 1:
            break;
        case 2:
            DisposeDialog(dlg);
            return 0;
        case 7:
            newFlags.newPage = newFlags.newPage ? 0 : 1;
            SetCtlValue(newPageBox, newFlags.newPage);
            itemHit = 0;
            break;
        case 5:
            newFlags.pageNumbers = newFlags.pageNumbers ? 0 : 1;
            SetCtlValue(pageNumBox, newFlags.pageNumbers);
            itemHit = 0;
            break;
        case 6:
            newFlags.date = newFlags.date ? 0 : 1;
            SetCtlValue(dateBox, newFlags.date);
            itemHit = 0;
            break;
        case 3:
            newFlags.shapes = newFlags.shapes ? 0 : 1;
            SetCtlValue(shapeBox, newFlags.shapes);
            itemHit = 0;
            break;
        case 4:
            newFlags.values = newFlags.values ? 0 : 1;
            SetCtlValue(valuesBox, newFlags.values);
            itemHit = 0;
            break;
        case 8:
            newFlags.wsName = newFlags.wsName ? 0 : 1;
            SetCtlValue(wsNameBox, newFlags.wsName);
            itemHit = 0;
            break;
        default:
            itemHit = 0;
        }
    } while (itemHit == 0);
    GetIText(headerItem, header);
    DisposeDialog(dlg);
    if (itemHit == 2)
        return 0;
    gPrintFlags = newFlags;
    PtrToXHand(header, gListingHeader, (long)(char)(header[0] + 1));
    return 0;
}

long CmdQuit()
{
    long prevFront;

    if (MonkeyLives >= 0)
        return 0;
    prevFront = -1;
    while (FrontWindow()) {
        if ((long)FrontWindow() == prevFront)
            break;
        prevFront = (long)FrontWindow();
        CloseFrontWindow();
        if (gErrorJustReported)
            return 0;
    }
    SetWatchCursor();
    switch (gClipboardState) {
    case 1:
        ZeroScrap();
        TEToScrap();
        break;
    case 2:
        ZeroScrap();
        HLock(gPrivScrap);
        PutScrap(GetHandleSize(gPrivScrap), 'PICT', *gPrivScrap);
    }
    NetClose();
    SetKey1TransFlag();
    ExitToShell();
}
