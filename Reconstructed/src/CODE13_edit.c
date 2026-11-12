/* CODE 13 - the Edit menu and the APL Clipboard window.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Edit > Undo in an editor: after a caution alert, throw the edit away and
   close the window without committing. ($D0000)
   The caller ignores the result. */
APLError EditUndo(void)
{
    WindowPeek front;

    front = (WindowPeek)FrontWindow();
    switch (front->windowKind) {
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        InitCursor();
        if (CautionAlert(kAlertDiscardEdits, NULL) == 1)
            return 1;                   /* a bare return: D0 still holds the alert's item */
        /* BUG (new): like CloseEditWindow, this looks at and pops the exec
           stack of gCurTask, not of the window's owner task ($D0038) */
        PeekExec(&gCurItem, 0);
        if (!(gCurItem.code == ecWaitFnEditor || gCurItem.code == ecWaitVarEditor))
            return errInternalStack;
        gCurEdit = (short)GetWRefCon(FrontWindow());
        PopExec(&gCurItem);
        CloseWindow(gEdits[gCurEdit].window);
        HUnlock((Handle)gEdits[gCurEdit].te);
        TEDispose(gEdits[gCurEdit].te);
        gEdits[gCurEdit].value = NULL;
        CurTask.editWindowIndex = -1;
        break;
    default:
        SysBeep(1);
        break;
    }
    return errNone;
}

/* Edit > Cut. The refCon of a MacAPL window is its task or edit index. ($D00FE) */
APLError EditCut(void)
{
    long index;

    gEventWindow = FrontWindow();
    index = GetWRefCon(gEventWindow);
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case kMacAPLSession:
        TECut(gTasks[index].te);
        break;
    case kMacAPLFunctionEditor:
        TECut(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    case kMacAPLVariableEditor:
        TECut(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    default:
        return errNotInThisVersion;
    }
    /* TextEdit's scrap now holds the clipboard; drop the private picture */
    gClipboardState = csText;
    SetHandleSize((Handle)gPrivScrap, 0);
    UnloadScrap();
    UpdateClipboardWindow();
    return errNone;
}

/* Edit > Copy. ($D020C) */
void EditCopy(void)
{
    long index;

    gEventWindow = FrontWindow();
    index = GetWRefCon(gEventWindow);
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case kMacAPLSession:
        TECopy(gTasks[index].te);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        TECopy(gEdits[index].te);
        break;
    default:
        Signal(errNotInThisVersion);    /* does not return */
    }
    gClipboardState = csText;
    SetHandleSize((Handle)gPrivScrap, 0);
    UnloadScrap();
    UpdateClipboardWindow();
}

/* Edit > Paste. Into a session window the text is typed: it goes into the
   task's type-ahead queue. A picture can't be pasted. ($D02A8)
   Only the picture path sets a result; the others end with a bare return
   (D0 is whatever was left in it; written as errNone). The caller ignores
   the result. */
APLError EditPaste(void)
{
    WindowPeek front;
    long index;
    short remaining;
    char *src;
    Handle queue;

    switch (gClipboardState) {
    case csUnknown:
        TEFromScrap();
        UnloadScrap();
        gClipboardState = csText;
        break;
    case csPicture:
        return errNotInThisVersion;
    }
    front = (WindowPeek)FrontWindow();
    index = GetWRefCon((WindowPtr)front);
    switch (front->windowKind) {
    case kMacAPLSession:
        if (gTasks[index].inputMode != 1) {
            SysBeep(1);
            return errNone;
        }
        remaining = TEScrpLength;
        HLock(TEScrpHandle);
        src = *TEScrpHandle;
        queue = gTasks[index].inputQueue;
        while (remaining-- != 0)
            CharQueueAppend(queue, *src++);
        HUnlock(TEScrpHandle);
        break;
    case kMacAPLFunctionEditor:
        TEPaste(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    case kMacAPLVariableEditor:
        TEPaste(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    default:
        SysBeep(1);
        break;
    }
    return errNone;
}

/* Edit > Clear (editors only). ($D043A) */
void EditClear(void)
{
    WindowPeek front;
    long index;

    front = (WindowPeek)FrontWindow();
    index = GetWRefCon((WindowPtr)front);
    switch (front->windowKind) {
    case kMacAPLFunctionEditor:
        TEDelete(gEdits[index].te);
        DrawFnLineNumbers(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    case kMacAPLVariableEditor:
        TEDelete(gEdits[index].te);
        gEdits[index].flags |= kEditModified;
        break;
    default:
        SysBeep(1);
        break;
    }
}

/* Edit > Show Clipboard: WIND 325 with two scroll bars and a TextEdit
   record, in the APL font. ($D0510) */
void ShowClipboard(void)
{
    StringHandle itemText;
    Rect r, dest;

    if (gClipWindow != NULL)
        return;
    itemText = GetString(322);          /* "Hide Clipboard" */
    HLock((Handle)itemText);
    SetMenuItemText(gMenus[2], 8, *itemText);
    HUnlock((Handle)itemText);
    ReleaseResource((Handle)itemText);

    gClipWindow = GetNewWindow(325, NULL, (WindowPtr)-1);
    ((WindowPeek)gClipWindow)->windowKind = kMacAPLClipboard;
    SetPort(gClipWindow);
    TextFont(242);                      /* APL */

    r = gClipWindow->portRect;
    r.left = r.right - 15;
    r.right += 1;
    r.bottom -= 14;
    r.top -= 1;
    gClipVScroll = NewControl(gClipWindow, &r, (ConstStringPtr)"\p", true, 0, 0, 792,
                              scrollBarProc, 0);
    r = gClipWindow->portRect;
    r.top = r.bottom - 15;
    r.left -= 1;
    r.right -= 14;
    r.bottom += 1;
    gClipHScroll = NewControl(gClipWindow, &r, (ConstStringPtr)"\p", true, 0, 0, 1008,
                              scrollBarProc, 0);

    r = gClipWindow->portRect;
    r.bottom -= 16;
    r.right -= 16;
    dest = r;
    dest.left += 4;
    gClipTE = TENew(&dest, &r);
    (*gClipTE)->crOnly = -1;            /* no word wrap */
    UpdateClipboardWindow();
}

/* Edit > Hide Clipboard (also closing the window). ($D0676) */
void HideClipboard(void)
{
    StringHandle itemText;

    itemText = GetString(321);          /* "Show Clipboard" */
    HLock((Handle)itemText);
    SetMenuItemText(gMenus[2], 8, *itemText);
    HUnlock((Handle)itemText);
    ReleaseResource((Handle)itemText);
    DisposeControl(gClipHScroll);
    DisposeControl(gClipVScroll);
    TEDispose(gClipTE);
    DisposeWindow(gClipWindow);
    gClipWindow = NULL;
}

/* Redraw the clipboard window: the private PICT if the desk scrap has one,
   else TextEdit's scrap. ($D06CE) */
void UpdateClipboardWindow(void)
{
    Rect r;
    long offset;

    if (gClipWindow == NULL)
        return;
    SetPort(gClipWindow);
    r = gClipWindow->portRect;
    r.bottom -= 16;
    r.right -= 16;
    EraseRect(&r);
    switch (gClipboardState) {
    case csUnknown:
        if (GetScrap((Handle)gPrivScrap, 'PICT', &offset) < 0) {
            TEFromScrap();
            UnloadScrap();
            gClipboardState = csText;
            break;
        }
        UnloadScrap();
        gClipboardState = csPicture;
        /* fall through */
    case csPicture:
        r = (*gPrivScrap)->picFrame;
        OffsetRect(&r, -GetControlValue(gClipHScroll), -GetControlValue(gClipVScroll));
        DrawPicture(gPrivScrap, &r);
        DrawControls(gClipWindow);
        return;
    }
    HLock(TEScrpHandle);
    TESetText(*TEScrpHandle, TEScrpLength, gClipTE);
    HUnlock(TEScrpHandle);
    TECalText(gClipTE);
    TEUpdate(&r, gClipTE);
}
