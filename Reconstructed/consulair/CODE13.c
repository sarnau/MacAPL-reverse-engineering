/* CODE 13 (the Edit menu and the APL Clipboard window) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 2008 bytes of the segment (eight functions and
 * the "\p" literal), 1650 decided by the compiler and identical, 358 filled in by the
 * linker (149 fields: A5 offsets, jump-table calls, label displacements), consistent.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE13.c 13
 *
 * Same behaviour as src/CODE13_edit.c. What the exact form showed:
 *  - EditUndo's stack-frame check is if (code != -22 && code != -23) return 21; (the &&
 *    chain: beq.b to the final beq.w); !(code == -22 || code == -23) compiles to
 *    seq/neg/ext/tst instead; its frame has an unused short after front (A6-$E);
 *  - the "alert answered 1" exit and EditPaste's "not in input mode" exit are bare
 *    'return;' (D0 left as it is), not return 1 / return errNone; EditPaste has no final
 *    return either (it falls off the end: bra.w to the one epilogue); EditUndo and
 *    EditCut end with return 0, EditCopy and EditClear are void;
 *  - EditCut and EditCopy fetch the window as one statement,
 *    index = GetWRefCon(gEventWindow = (WindowPtr)FrontWindow()) (both clr.l result
 *    slots pushed before the FrontWindow trap); EditPaste and EditClear store front
 *    first and pass it;
 *  - the "modified" flag at +$D0 of the edit record is a bit field (MSB) set with = 1
 *    (bset #7);
 *  - a case body's 'break' on the last case adds a second jmp: only EditPaste's default
 *    has one; the other last cases (defaults, the GetScrap case 2) have none;
 *  - EditPaste's clipboard-state switch has case 2 (return 17) before case 0 in the
 *    source, case 0 last without break; its frame is front, index, remaining, queue,
 *    an unused long (A6-$1A), src; the copy loop is while (remaining--);
 *  - TEFromScrap is library glue (a C call through the jump table, CODE 9), not a trap;
 *    the traps use the old names SetItem and GetCtlValue; 'true' is -1; the two "\p"
 *    arguments are one pooled literal;
 *  - ShowClipboard's text rectangle subtracts 16 from right before bottom (src/ has the
 *    other order); the null tests of gClipWindow (if (gClipWindow) / if (!gClipWindow))
 *    compile to move.l into D7;
 *  - no locals are register variables.
 */
#include "MacAPL.h"

long EditUndo()
{
    WindowPeek front;
    short unused;

    front = (WindowPeek)FrontWindow();
    switch (front->windowKind) {
    case 132:
    case 133:
        InitCursor();
        if (CautionAlert(kAlertDiscardEdits, 0L) == 1)
            return;
        PeekExec(&gCurItem, 0L);
        if (gCurItem.code != -22 && gCurItem.code != -23)
            return 21;
        gCurEdit = GetWRefCon(FrontWindow());
        PopExec(&gCurItem);
        CloseWindow(gEdits[gCurEdit].window);
        HUnlock(gEdits[gCurEdit].te);
        TEDispose(gEdits[gCurEdit].te);
        gEdits[gCurEdit].value = 0;
        gTasks[gCurTask].editWindowIndex = -1;
        break;
    default:
        SysBeep(1);
    }
    return 0;
}

long EditCut()
{
    long index;

    index = GetWRefCon(gEventWindow = (WindowPtr)FrontWindow());
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case 128:
        TECut(gTasks[index].te);
        break;
    case 132:
        TECut(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    case 133:
        TECut(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    default:
        return 17;
    }
    gClipboardState = 1;
    SetHandleSize(gPrivScrap, 0L);
    UnloadScrap();
    UpdateClipboardWindow();
    return 0;
}

void EditCopy()
{
    long index;

    index = GetWRefCon(gEventWindow = (WindowPtr)FrontWindow());
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case 128:
        TECopy(gTasks[index].te);
        break;
    case 132:
    case 133:
        TECopy(gEdits[index].te);
        break;
    default:
        Signal(17L);
    }
    gClipboardState = 1;
    SetHandleSize(gPrivScrap, 0L);
    UnloadScrap();
    UpdateClipboardWindow();
}

long EditPaste()
{
    WindowPeek front;
    long index;
    short remaining;
    Handle queue;
    long unused;
    char *src;

    switch (gClipboardState) {
    case 2:
        return 17;
    case 0:
        TEFromScrap();
        UnloadScrap();
        gClipboardState = 1;
    }
    front = (WindowPeek)FrontWindow();
    index = GetWRefCon(front);
    switch (front->windowKind) {
    case 128:
        if (gTasks[index].inputMode != 1) {
            SysBeep(1);
            return;
        }
        remaining = TEScrpLength;
        HLock(TEScrpHandle);
        src = *TEScrpHandle;
        queue = gTasks[index].inputQueue;
        while (remaining--)
            CharQueueAppend(queue, *src++);
        HUnlock(TEScrpHandle);
        break;
    case 132:
        TEPaste(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    case 133:
        TEPaste(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    default:
        SysBeep(1);
        break;
    }
}

void EditClear()
{
    WindowPeek front;
    long index;

    front = (WindowPeek)FrontWindow();
    index = GetWRefCon(front);
    switch (front->windowKind) {
    case 132:
        TEDelete(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    case 133:
        TEDelete(gEdits[index].te);
        gEdits[index].modified = 1;
        break;
    default:
        SysBeep(1);
    }
}

void ShowClipboard()
{
    StringHandle itemText;
    Rect r, dest;

    if (gClipWindow)
        return;
    itemText = (StringHandle)GetString(322);
    HLock(itemText);
    SetItem(gMenus[2], 8, *itemText);
    HUnlock(itemText);
    ReleaseResource(itemText);

    gClipWindow = (WindowPtr)GetNewWindow(325, 0L, -1L);
    ((WindowPeek)gClipWindow)->windowKind = 129;
    SetPort(gClipWindow);
    TextFont(242);

    r = gClipWindow->portRect;
    r.left = r.right - 15;
    r.right += 1;
    r.bottom -= 14;
    r.top -= 1;
    gClipVScroll = (ControlHandle)NewControl(gClipWindow, &r, "\p", -1, 0, 0, 792, 16, 0L);
    r = gClipWindow->portRect;
    r.top = r.bottom - 15;
    r.left -= 1;
    r.right -= 14;
    r.bottom += 1;
    gClipHScroll = (ControlHandle)NewControl(gClipWindow, &r, "\p", -1, 0, 0, 1008, 16, 0L);

    r = gClipWindow->portRect;
    r.right -= 16;
    r.bottom -= 16;
    dest = r;
    dest.left += 4;
    gClipTE = (TEHandle)TENew(&dest, &r);
    (*gClipTE)->crOnly = -1;
    UpdateClipboardWindow();
}

void HideClipboard()
{
    StringHandle itemText;

    itemText = (StringHandle)GetString(321);
    HLock(itemText);
    SetItem(gMenus[2], 8, *itemText);
    HUnlock(itemText);
    ReleaseResource(itemText);
    DisposeControl(gClipHScroll);
    DisposeControl(gClipVScroll);
    TEDispose(gClipTE);
    DisposeWindow(gClipWindow);
    gClipWindow = 0;
}

void UpdateClipboardWindow()
{
    Rect r;
    long offset;

    if (!gClipWindow)
        return;
    SetPort(gClipWindow);
    r = gClipWindow->portRect;
    r.bottom -= 16;
    r.right -= 16;
    EraseRect(&r);
    switch (gClipboardState) {
    case 0:
        if (GetScrap(gPrivScrap, 'PICT', &offset) < 0) {
            TEFromScrap();
            UnloadScrap();
            gClipboardState = 1;
            break;
        }
        UnloadScrap();
        gClipboardState = 2;
    case 2:
        r = (*gPrivScrap)->picFrame;
        OffsetRect(&r, -GetCtlValue(gClipHScroll), -GetCtlValue(gClipVScroll));
        DrawPicture(gPrivScrap, &r);
        DrawControls(gClipWindow);
        return;
    }
    HLock(TEScrpHandle);
    TESetText(*TEScrpHandle, (long)TEScrpLength, gClipTE);
    HUnlock(TEScrpHandle);
    TECalText(gClipTE);
    TEUpdate(&r, gClipTE);
}
