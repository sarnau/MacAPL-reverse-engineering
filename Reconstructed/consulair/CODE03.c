/* CODE 3 (window updates, the empty disk and driver handlers, TEShowCaret) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 1480 bytes of the
 * segment, 1297 decided by the compiler and identical, 183 filled in by the linker
 * (A5 offsets of the globals, jump-table calls, label displacements), consistent.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE03.c 3
 *
 * Same behaviour as src/CODE03_update.c. What the exact form showed:
 *  - the Control Manager calls are spelled with the old Inside Macintosh names
 *    GetCtlValue, GetCtlMax, SetCtlValue, SetCtlMax (the long names are not built-in
 *    traps in Consulair: they compile to C calls);
 *  - DoUpdate's cases are in the source order 128, 132 (falling into 133), 133, 129,
 *    131, 130, 134, and the last case (134) ends with a break;
 *  - DoUpdate has one long local for the refCon and the find string's length;
 *  - the find-string test is two nested ifs, not '&&' (which gives a short branch);
 *  - DrawString takes *GetString(339) through a cast to a pointer handle;
 *  - TEShowCaret: t is a register variable (A4); the refCon and the vertical delta
 *    are one long local; the locals are declared shorts, Rect view, longs, controls,
 *    with a fifth, unused short between nLines and caretH (the 2-byte hole at A6-$12);
 *    the default case is 'return', so the one epilogue sits in the middle of the
 *    function and the end branches back to it.
 * The declarations below are only what CODE 3 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct WindowRecord {
    short device;                       /* +$00 */
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    char pad0[0x6C - 0x18];
    short windowKind;                   /* +$6C */
    char pad1[0x9C - 0x6E];
} WindowRecord, *WindowPeek, *WindowPtr;
typedef struct TERec {
    Rect destRect;                      /* +$00 */
    char pad0[0x18 - 0x08];
    short lineHeight;                   /* +$18 */
    char pad1[0x3C - 0x1A];
    short teLength;                     /* +$3C */
    char pad2[0x52 - 0x3E];
    WindowPtr inPort;                   /* +$52 */
    char pad3[0x5E - 0x56];
    short nLines;                       /* +$5E */
    short lineStarts[16001];            /* +$60 */
} TERec, *TEPtr, **TEHandle;
typedef Handle ControlHandle;
typedef struct EventRecord { short what; long message; } EventRecord;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
} APLValue, **APLValueHandle;
struct TaskRecord {
    char pad0[0xA4];
    TEHandle te;                        /* +$A4 */
    char pad1[0x136 - 0xA8];
    ControlHandle hScroll;              /* +$136 */
    ControlHandle vScroll;              /* +$13A */
    char pad2[0x19A - 0x13E];
};
struct EditRecord {
    char pad0[0xB4];
    TEHandle te;                        /* +$B4 */
    char pad1[0xC8 - 0xB8];
    ControlHandle hScroll;              /* +$C8 */
    ControlHandle vScroll;              /* +$CC */
    char pad2[0xD2 - 0xD0];
};
extern EventRecord gEvent;
extern WindowPtr gEventWindow;
extern struct TaskRecord gTasks[4];
extern struct EditRecord gEdits[4];
extern TEHandle gRefTE;
extern Handle gRefFindStr;
extern APLValueHandle gPictBitmap;
extern void UpdateClipboardWindow();
extern void UpdateSIWindow();
extern void DrawFnLineNumbers();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

void DoUpdate()
{
    long refCon;
    Rect iconRect;
    BitMap *pictBits;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort(gEvent.message);
    BeginUpdate(gEventWindow);
    refCon = GetWRefCon(gEventWindow);
    switch (gEventWindow->windowKind) {
    case 128:
        TEUpdate(&gEventWindow->portRect, gTasks[refCon].te);
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;
    case 132:
        DrawFnLineNumbers(gEdits[refCon].te);
    case 133:
        TEUpdate(&gEventWindow->portRect, gEdits[refCon].te);
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;
    case 129:
        UpdateClipboardWindow();
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;
    case 131:
        EraseRect(&gEventWindow->portRect);
        TEUpdate(&gEventWindow->portRect, gRefTE);
        DrawGrowIcon(gEventWindow);
        MoveTo(4, gEventWindow->portRect.bottom - 3);
        TextFont(0);
        DrawString(*(Ptr *)GetString(339));
        TextFont(242);
        if (gRefFindStr != 0)
            if ((refCon = GetHandleSize(gRefFindStr)) != 0) {
                HLock(gRefFindStr);
                DrawText(*gRefFindStr, 0, (short)refCon);
                HUnlock(gRefFindStr);
            }
        DrawControls(gEventWindow);
        break;
    case 130:
        SetRect(&iconRect, 2, 4, 34, 36);
        PlotIcon(&iconRect, GetIcon(131));
        OffsetRect(&iconRect, 120, 0);
        PlotIcon(&iconRect, GetIcon(130));
        MoveTo(0, 14);
        Line(600, 0);
        UpdateSIWindow(gEventWindow);
        UnloadSeg(UpdateSIWindow);
        DrawControls(gEventWindow);
        break;
    case 134:
        HLock(gPictBitmap);
        pictBits = (BitMap *)VData(*gPictBitmap);
        pictBits->baseAddr = (Ptr)pictBits + 0xE;
        CopyBits(pictBits, &gEventWindow->portBits, &pictBits->bounds,
                 &gEventWindow->portRect, 0, 0L);
        HUnlock(gPictBitmap);
        break;
    }
    DrawControls(gEventWindow);
    EndUpdate(gEventWindow);
}

void DoDiskEvent()
{
}

void DoDriverEvent()
{
}

void TEShowCaret(tE0)
TEHandle tE0;
{
    register TEPtr t;
    short textLen, nLines, unused, caretH, caretV;
    Rect view;
    long delta, hDelta;
    ControlHandle vBar, hBar;

    t = *tE0;
    textLen = t->teLength;
    if (textLen > 20000) {
        TESetSelect(0L, 8000L, tE0);
        textLen -= 8000;
        TEDelete(tE0);
        TESetSelect(32000L, 32000L, tE0);
        t = *tE0;
    }
    nLines = t->nLines;
    caretV = nLines * t->lineHeight;
    caretH = textLen - t->lineStarts[nLines - 1];
    caretH = caretH * 6;

    switch (t->inPort->windowKind) {
    case 128:
        delta = GetWRefCon(t->inPort);
        vBar = gTasks[delta].vScroll;
        caretV -= GetCtlValue(vBar);
        hBar = gTasks[delta].hScroll;
        caretH -= GetCtlValue(hBar);
        break;
    case 132:
    case 133:
        delta = GetWRefCon(t->inPort);
        vBar = gEdits[delta].vScroll;
        caretV -= GetCtlValue(vBar);
        hBar = gEdits[delta].hScroll;
        caretH -= GetCtlValue(hBar);
        break;
    default:
        return;
    }

    view = t->inPort->portRect;
    view.right -= 20;
    view.bottom -= 16;

    delta = (short)(caretV - view.bottom);
    if (delta > 0) {
        TEScroll(0, (short)-delta, tE0);
        delta += GetCtlValue(vBar);
        if (GetCtlMax(vBar) < delta)
            SetCtlMax(vBar, (short)delta);
        SetCtlValue(vBar, (short)delta);
    } else {
        delta = (short)(caretV - view.top);
        if (delta < 0) {
            delta -= t->lineHeight;
            TEScroll(0, (short)-delta, tE0);
            SetCtlValue(vBar, (short)(GetCtlValue(vBar) + delta));
        }
    }

    hDelta = (short)(caretH - view.right);
    if (hDelta > -4) {
        if ((short)(t->destRect.right + GetCtlValue(hBar)) > caretH) {
            hDelta += 36;
            TEScroll((short)-hDelta, 0, tE0);
            hDelta += GetCtlValue(hBar);
            if (GetCtlMax(hBar) >= hDelta)
                SetCtlValue(hBar, (short)hDelta);
        }
    } else {
        hDelta = (short)(caretH - view.left);
        if (hDelta < 0) {
            TEScroll(GetCtlValue(hBar), 0, tE0);
            SetCtlValue(hBar, 0);
        }
    }
}
