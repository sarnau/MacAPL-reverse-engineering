/* CODE 14 - the State Indicator window, the Edit Object, Copy Objects and
 * object-list (lock / expunge / hide) dialogs, and opening an editor.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The three ModalDialog filters below are C functions; in the binary each
 * sits behind a seven-instruction Pascal glue that pops the return address
 * and the three arguments into D0-D2, calls the filter and stores its result
 * as the Boolean (EditObjectDlgFilterGlue $E08AA, an unnamed one at $E154C
 * for CopyObjectsDlgFilter, and ObjectListDlgFilterGlue, which really starts
 * at $E1D0A). The filters return long (-1 or 0).
 *
 * CmdEditObject, CmdCopyObjects and ObjectListCommand are long functions in
 * the original, but their early exits are bare 'return;' (D0 is whatever was
 * last there), CmdEditObject returns CallSystemName's error on one path, and
 * no caller reads the result; here they are void.
 */
#include "MacAPL.h"

static unsigned char kEmptyP[] = "";        /* empty Pascal string */
static TokenByte kFnPrefix[] = "\xA9";      /* del before a function's name in a list */
static TokenByte kVarPrefix[] = " ";        /* blank before a variable's name (object lists) */
static TokenByte kCopyVarPrefix[] = "  ";   /* two blanks (Copy Objects) */

#define FILTER(f) ((ModalFilterUPP)(void (*)(void))(f))

/* Commands > Show SI: open the State Indicator window of the current task,
   or bring it to the front. ($E0000) */
void ShowSIWindow(void)
{
    WindowPtr w;
    StringHandle str;

    w = CurTask.siWindow;
    if (w != NULL) {
        SelectWindow(w);
        return;
    }
    w = GetNewWindow(326, NULL, (WindowPtr)-1);
    CurTask.siWindow = w;
    ((WindowPeek)w)->windowKind = kMacAPLStateIndicator;
    SetWRefCon(w, gCurTask);
    CurTask.siSpeedControl = GetNewControl(321, w);
    SetPort(w);
    TextFont(242);                          /* the APL font */
    str = GetString(329);                   /* "Hide SI" */
    HLock((Handle)str);
    SetMenuItemText(gMenus[3], 1, *str);
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);
}

/* Draw the state indicator (quad-SI's text) of the window's task, then wait
   as long as the Speed control says. ($E00D0) */
void UpdateSIWindow(WindowPtr siWindow)
{
    GrafPtr savedPort;
    long savedTask;
    APLValueHandle siText;
    Ptr text;
    Rect textRect;
    long finalTicks;
    APLError err;

    GetPort(&savedPort);
    SetPort(siWindow);
    savedTask = gCurTask;
    gCurTask = GetWRefCon(siWindow);
    /* BUG: NewValue's result is not tested before the handle is written through */
    err = NewValue(&siText, NULL, tChar, 1, 0);
    (void)err;
    VShape(*siText)[0] = 0;
    QuadSI_Get(siText);
    HLock((Handle)siText);
    text = VData(*siText);
    textRect = siWindow->portRect;
    textRect.top += 16;                     /* below the Speed control */
    TETextBox(text, VShape(*siText)[0], &textRect, teJustLeft);
    DisposeValue(siText);
    Delay(GetControlValue(CurTask.siSpeedControl), &finalTicks);   /* the _Delay trap itself */
    SetPort(savedPort);
    gCurTask = savedTask;
}

/* Commands > Hide SI: close the SI window of the front session (or SI)
   window's task. ($E01B6) */
void HideSIWindow(void)
{
    WindowPtr front, siWindow;
    long task;
    StringHandle str;

    front = FrontWindow();
    switch (((WindowPeek)front)->windowKind) {
    case kMacAPLSession:
    case kMacAPLStateIndicator:
        break;
    default:
        SysBeep(1);
        return;
    }
    task = GetWRefCon(front);
    siWindow = gTasks[task].siWindow;
    if (siWindow == NULL)
        return;
    DisposeWindow(siWindow);
    gTasks[task].siWindow = NULL;
    str = GetString(328);                   /* "Show SI" */
    HLock((Handle)str);
    SetMenuItemText(gMenus[3], 1, *str);
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);
}

/* Edit > Lock Objects... ($E0278) */
void CmdLockObjects(void)
{
    ObjectListCommand(4);
}

/* Edit > Erase Objects... ($E028A) */
void CmdExpungeObjects(void)
{
    ObjectListCommand(3);
}

/* Edit > Hide Objects... ($E029C) */
void CmdHideObjects(void)
{
    ObjectListCommand(5);
}

/* Edit > Edit Object...: DLOG 331 lists the functions (radio 7) or the
   character variables (radio 8) of the front session's workspace; the name
   is the selected cell or edit text 3. A new name is defined as an empty
   object and opened in an editor. ($E02AE) */
void CmdEditObject(void)
{
    WindowPtr front;
    DialogPtr dlg;
    short itemHit, itemType;
    ControlHandle radioFunctions, radioVariables, okButton;
    long showFunctions;
    long err;                   /* also the item handle of GetDialogItem(5) */
    long objCount;
    APLValueHandle obj;
    Rect itemRect, dataBounds;
    Point cell;
    Str255 objName;
    StringHandle str;
    Handle textItem;

    front = FrontWindow();
    if (((WindowPeek)front)->windowKind != kMacAPLSession) {
        SysBeep(1);
        return;
    }
    /* BUG: tests the current task's editor before gCurTask is set from the
       front window, so with two workspaces it checks the wrong one */
    if (CurTask.editWindowIndex >= 0) {
        SysBeep(1);
        return;
    }
    gCurTask = GetWRefCon(front);
    SetWatchCursor();
    GetWTitle(CurTask.window, objName);
    ParamText(objName, kEmptyP, kEmptyP, kEmptyP);
    InitCursor();
    dlg = GetNewDialog(kDialogEditObject, NULL, (WindowPtr)-1);
    GetDialogItem(dlg, 7, &itemType, (Handle *)&radioFunctions, &itemRect);
    GetDialogItem(dlg, 8, &itemType, (Handle *)&radioVariables, &itemRect);
    GetDialogItem(dlg, 1, &itemType, (Handle *)&okButton, &itemRect);
    SetControlValue(radioFunctions, 1);
    showFunctions = -1;
    HiliteControl(okButton, 255);
    SetPort(dlg);

    /* the list in user item 5, one column of 200x16 cells */
    GetDialogItem(dlg, 5, &itemType, (Handle *)&err, &itemRect);
    itemRect.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&itemRect, &dataBounds, cell, 0, dlg, true, false, false, true);
    (*gDlgList)->selFlags |= lOnlyOne;
    GetDialogItem(dlg, 5, &itemType, (Handle *)&err, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    GetDialogItem(dlg, 1, &itemType, (Handle *)&err, &itemRect);
    InsetRect(&itemRect, -4, -4);           /* the default button's outline */
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDialogItem(dlg, 5, &itemType, (Handle *)&err, &itemRect);

refill:
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LSetDrawingMode(false, gDlgList);
    objCount = FillObjectList(gDlgList, showFunctions ? 1 : 2);
    LSetDrawingMode(true, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(((WindowPeek)dlg)->contRgn, gDlgList);
    LSetSelect(true, cell, gDlgList);       /* cell is still 0,0 */
    if (objCount == 0) {
        str = GetString(340);               /* "(empty list)" */
        HLock((Handle)str);
        MoveTo(itemRect.left + 4, itemRect.top + 16);
        DrawString(*str);
        HUnlock((Handle)str);
        HPurge((Handle)str);
    }
    InitCursor();

    for (;;) {
        /* BUG: err is not cleared after the alert, and the radio toggles go
           back to refill, so each toggle shows the last error again; the
           first time it holds item 5's handle */
        if (err != 0) {
            if (err < 0 || err > 36)
                err = errUnexpected;
            GetIndString(objName, 339, err);
            ParamText(objName, kEmptyP, kEmptyP, kEmptyP);
            Alert(kAlertCantEdit, NULL);
        }

        do {
            ModalDialog(FILTER(EditObjectDlgFilter), &itemHit);
            switch (itemHit) {
            case 1:
            case 5:
                break;
            case 2:
                LDispose(gDlgList);
                DisposeDialog(dlg);
                return;
            case 7:
                if (!showFunctions) {
                    showFunctions = -1;
                    SetControlValue(radioFunctions, 1);
                    SetControlValue(radioVariables, 0);
                    goto refill;
                }
                itemHit = 0;
                break;
            case 8:
                if (showFunctions) {
                    showFunctions = 0;
                    SetControlValue(radioFunctions, 0);
                    SetControlValue(radioVariables, 1);
                    goto refill;
                }
                itemHit = 0;
                break;
            case 40:                        /* Tab, from the filter */
                if (showFunctions) {
                    showFunctions = 0;
                    SetControlValue(radioFunctions, 0);
                    SetControlValue(radioVariables, 1);
                } else {
                    showFunctions = -1;
                    SetControlValue(radioFunctions, 1);
                    SetControlValue(radioVariables, 0);
                }
                goto refill;
            }
        } while (itemHit == 0);

        /* OK (or any other item): the selected name, else the typed one */
        cell.v = 0;
        cell.h = 0;
        if (LGetSelect(true, &cell, gDlgList)) {
            itemType = 255;
            LGetCell((Ptr)objName + 1, &itemType, cell, gDlgList);
            objName[0] = itemType;
        } else {
            GetDialogItem(dlg, 3, &itemType, &textItem, &itemRect);
            GetDialogItemText(textItem, objName);
        }
        itemType = GetControlValue(radioFunctions);
        /* BUG: the length byte is sign-extended: a name over 127 characters
           gets a negative length (Symbol name error) */
        err = LookupName(NULL, (char *)objName + 1, (signed char)objName[0], &obj, NULL, NULL);
        if (err == errValue) {
            if (!IsValidAPLName(objName + 1, (signed char)objName[0])) {
                err = errSymbolName;
                continue;
            }
            PtoCStr((char *)objName);
            /* BUG: NewValue's error is overwritten by DefineName, which then
               defines whatever is in obj; the empty object is defined before
               anything is edited */
            err = NewValue(&obj, (char *)objName, itemType ? tFunction : tChar, 1, 0);
            err = DefineName(NULL, obj, NULL, NULL);
        }
        if (err != errNone) {
            /* BUG: ReportAPLError unwinds the task's stacks for a dialog error */
            LDispose(gDlgList);
            DisposeDialog(dlg);
            ReportAPLError(err, NULL, 0);
            return;
        }

        switch ((*obj)->type) {
        case tChar:
            if ((*obj)->rank != 1) {
                err = errRank;
                continue;
            }
            break;
        case tFunction:
            if ((*obj)->flags & vfLocked) {
                err = errLockedObject;
                continue;
            }
            break;
        default:
            err = errDomain;
            continue;
        }
        if ((*obj)->sysId != sidNone) {
            /* BUG: a failing get hook returns with the dialog still on screen
               and gDlgList not disposed */
            if ((err = CallSystemName(obj, 0)) != errNone)
                return;
        }
        HiliteMenu(0);
        if ((err = OpenEditWindow(obj)) != errNone)
            continue;
        LDispose(gDlgList);
        DisposeDialog(dlg);
        return;
    }
}

/* Filter of the Edit Object dialog: a click in the list clears the typed
   name; Return/Enter is OK if a name is selected or typed (else a beep), Tab
   toggles the radios (item 40), other keys deselect the list. OK is enabled
   while there is a name. ($E08C2) */
long EditObjectDlgFilter(DialogPtr dlg, EventRecord *event, short *itemHit)
{
    short itemType;             /* also the double-click flag and the hilite */
    ControlHandle item;
    Rect itemRect;
    Point where;
    /* BUG: GetDialogItemText writes a Str255 here; a name over 53
       characters overwrites the frame */
    unsigned char itemText[54];

    switch (event->what) {
    case mouseDown:
        where = event->where;
        GlobalToLocal(&where);
        GetDialogItem(dlg, 5, &itemType, (Handle *)&item, &itemRect);
        if (PtInRect(where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);
            /* the search starts at the cell in item's slot (item 5's handle) */
            if (LGetSelect(true, (Cell *)&item, gDlgList)) {
                GetDialogItem(dlg, 3, &itemRect.top, (Handle *)&item, &itemRect);
                SetDialogItemText((Handle)item, kEmptyP);
            }
            if (itemType)
                return -1;                  /* double-click */
        }
        break;

    case keyDown:
        switch (event->message & 0xFF) {
        case 3:                             /* Enter */
        case 13:                            /* Return */
            if (ListHasSelection(gDlgList)) {
                *itemHit = 1;
                return -1;
            }
            GetDialogItem(dlg, 3, &itemRect.top, (Handle *)&item, &itemRect);
            GetDialogItemText((Handle)item, itemText);
            itemType = itemText[0] ? 0 : -1;
            GetDialogItem(dlg, 1, &itemRect.top, (Handle *)&item, &itemRect);
            HiliteControl(item, itemType);
            if (itemType == 0) {
                *itemHit = 1;
                return -1;
            }
            SysBeep(1);
            *itemHit = 0;
            return -1;
        case 9:                             /* Tab */
            *itemHit = 40;
            return -1;
        default:
            /* typing a name: deselect the list */
            where.v = 0;
            where.h = 0;
            if (LGetSelect(true, &where, gDlgList))
                LSetSelect(false, where, gDlgList);
            break;
        }
        break;
    }

    if (ListHasSelection(gDlgList))
        itemType = 0;
    else {
        GetDialogItem(dlg, 3, &itemRect.top, (Handle *)&item, &itemRect);
        GetDialogItemText((Handle)item, itemText);
        itemType = itemText[0] ? 0 : -1;
    }
    GetDialogItem(dlg, 1, &itemRect.top, (Handle *)&item, &itemRect);
    HiliteControl(item, itemType);
    return 0;
}

/* Open an editor window on obj (Edit Object, quad-EDIT): a character
   scalar or vector, or a function that is not on the task's exec stack.
   The text is the object's display, captured into the TextEdit record; an
   ecWaitFnEditor / ecWaitVarEditor item waits for the editor to close.
   ($E0AF0) */
APLError OpenEditWindow(APLValueHandle obj)
{
    APLValue *v;
    struct ExecItem item;
    long depth;
    WindowPtr w;
    Rect viewRect, destRect;
    Handle h;
    long savedOutputMode;
    Str255 title;

    v = *obj;
    if (v->type == tChar) {
        /* BUG: a scalar is accepted, but CloseEditWindow commits every
           variable as a vector */
        if (v->rank > 1)
            return errRank;
    } else if (v->type == tFunction) {
        /* a function suspended or pending anywhere on the stack can't be edited */
        for (depth = 0; PeekExec(&item, depth++) == errNone; )
            if (item.handle != NULL
                && ((unsigned long)item.handle & 0xFFFFFF) == ((unsigned long)obj & 0xFFFFFF))
                return errSuspendedFunctions;
    } else
        return errDomain;

    for (gCurEdit = 0; ; gCurEdit++) {
        if (gCurEdit == 4)
            return errTooManyEditWindows;
        if (gEdits[gCurEdit].value == NULL)
            break;
    }
    gEdits[gCurEdit].value = (Handle)obj;
    CurTask.editWindowIndex = gCurEdit;
    gEdits[gCurEdit].ownerTask = gCurTask;

    /* BUG: GetNewWindow, TENew and NewControl results are not tested */
    w = GetNewWindow(324, &gEdits[gCurEdit].windowRecord, (WindowPtr)-1);
    gEdits[gCurEdit].window = w;
    if ((*obj)->type == tFunction)
        ((WindowPeek)w)->windowKind = kMacAPLFunctionEditor;
    else
        ((WindowPeek)w)->windowKind = kMacAPLVariableEditor;
    SetWRefCon(w, gCurEdit);
    if (gCurEdit != 0) {
        /* stagger the windows by 8, 20 per slot */
        viewRect = w->portRect;
        LocalToGlobal((Point *)&viewRect.top);
        viewRect.top += gCurEdit * 20;
        viewRect.left += gCurEdit << 3;
        MoveWindow(w, viewRect.left, viewRect.top, false);
    }
    SetPort(w);
    TextFont(242);
    TextSize(12);

    /* the text, with a 32-pixel gutter for a function's line numbers */
    viewRect = w->portRect;
    viewRect.right -= 15;
    viewRect.bottom -= 15;
    viewRect.left += (*obj)->type == tFunction ? 32 : 0;
    destRect = viewRect;
    destRect.left += 4;
    gEdits[gCurEdit].te = TENew(&destRect, &viewRect);
    (*gEdits[gCurEdit].te)->crOnly = -1;    /* no word wrap */

    viewRect = w->portRect;
    viewRect.left = viewRect.right - 15;
    viewRect.right += 1;
    viewRect.bottom -= 14;
    viewRect.top -= 1;
    gEdits[gCurEdit].vScroll = NewControl(w, &viewRect, kEmptyP, true, 0, 0, 1800,
                                          scrollBarProc, 0);
    viewRect = w->portRect;
    viewRect.top = viewRect.bottom - 15;
    viewRect.left -= 1;
    viewRect.bottom += 1;
    viewRect.right -= 14;
    gEdits[gCurEdit].hScroll = NewControl(w, &viewRect, kEmptyP, true, 0, 0,
                                          destRect.right - 7, scrollBarProc, 0);
    gEdits[gCurEdit].flags &= ~0x40;        /* not zoomed */

    h = (*obj)->name;
    if (h != NULL) {
        title[0] = GetHandleSize(h);
        HLock(h);
        /* BUG: the length is sign-extended: a name of 128 bytes or more gives
           BlockMove a negative count */
        BlockMove(*h, title + 1, (signed char)title[0]);
        HUnlock(h);
        SetWTitle(w, title);
    }

    /* Fill the editor: display the object into the TE's text handle */
    savedOutputMode = CurTask.outputMode;
    h = CurTask.captureHandle;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (*gEdits[gCurEdit].te)->hText;
    /* BUG: the errors of PushValue, DisplayValue (a WS FULL leaves partial
       text) and PopValue are ignored */
    PushValue(obj);
    DisplayValue();
    PopValue(&obj);
    /* BUG: teLength is a 16-bit copy of the handle size */
    (*gEdits[gCurEdit].te)->teLength = GetHandleSize(CurTask.captureHandle);
    TECalText(gEdits[gCurEdit].te);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = h;
    if ((*obj)->type == tFunction && (unsigned long)VShape(*obj)[0] < 3)
        TESetSelect(32000, 32000, gEdits[gCurEdit].te);    /* new function: caret at the end */

    /* item.pos is left as it was */
    item.handle = obj;
    item.code = (*obj)->type == tFunction ? ecWaitFnEditor : ecWaitVarEditor;
    item.b = 0;
    item.a = 0;
    PushExec(&item);                        /* not tested */
    return errNone;
}

/* Edit > Copy Objects...: pick a workspace file, then objects from a list
   (DLOG 345, checkbox 3 "skip existing names"). ($E0FBA) */
void CmdCopyObjects(void)
{
    WindowPtr front;
    DialogPtr dlg;
    SFReply reply;
    Point where;
    SFTypeList typeList;
    short itemHit, itemType;
    ControlHandle checkBox, okButton;
    long skipExisting;
    Handle itemH;
    Rect box, dataBounds;
    Point cell;
    SymbolTableHandle symtab;
    struct SymEntry *entry;
    APLValue *v;
    long count, i;
    Str255 name;
    StringHandle msg;

    front = FrontWindow();
    if (((WindowPeek)front)->windowKind != kMacAPLSession) {
        SysBeep(1);
        return;
    }
    InitCursor();
    where.h = 60;
    where.v = 80;
    typeList[0] = 'APLw';
    dlg = GetNewDialog(kDialogCopyFrom, NULL, (WindowPtr)-1);   /* the prompt above SFGetFile */
    DrawDialog(dlg);
    SFGetFile(where, NULL, NULL, 1, typeList, NULL, &reply);
    DisposeDialog(dlg);
    if (!reply.good)
        return;

    SetWatchCursor();
    GetWTitle(CurTask.window, name);
    ParamText(reply.fName, name, kEmptyP, kEmptyP);
    InitCursor();
    dlg = GetNewDialog(kDialogCopyObjects, NULL, (WindowPtr)-1);
    GetDialogItem(dlg, 3, &itemType, (Handle *)&checkBox, &box);
    GetDialogItem(dlg, 1, &itemType, (Handle *)&okButton, &box);
    skipExisting = GetControlValue(checkBox) ? -1 : 0;
    SetPort(dlg);
    GetDialogItem(dlg, 4, &itemType, &itemH, &box);
    box.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&box, &dataBounds, cell, 0, dlg, true, false, false, true);
    (*gDlgList)->selFlags |= lExtendDrag | lNoExtend | lUseSense;
    GetDialogItem(dlg, 1, &itemType, &itemH, &box);
    InsetRect(&box, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&box, 16, 16);
    PenNormal();
    GetDialogItem(dlg, 4, &itemType, &itemH, &box);
    InsetRect(&box, -1, -1);
    FrameRect(&box);
    HiliteControl(okButton, 255);
    GetDialogItem(dlg, 4, &itemType, &itemH, &box);
    GetDialogItem(dlg, 4, &itemType, &itemH, &box);

refill:
    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LSetDrawingMode(false, gDlgList);
    /* BUG: the list comes from the current workspace, not the chosen file,
       so "skip existing names" hides every entry */
    symtab = (*CurTask.wsRoot)->symbols;
    count = ValueCount((APLValueHandle)symtab);
    HLock((Handle)symtab);
    entry = VData(&(*symtab)->hdr);
    cell.v = 0;
    cell.h = 0;
    for (i = 0; i < count; i++, entry++) {
        v = *entry->value;
        if (v->flags & vfHidden)
            continue;
        if (v->flags2 & vf2NoValue)
            continue;
        if (v->type == tFunction && v->sysId != sidNone)
            continue;
        if (skipExisting) {
            HLock(v->name);
            if (LookupName(NULL, *v->name, GetHandleSize(v->name), NULL, NULL, NULL) == errNone) {
                HUnlock(v->name);
                continue;
            }
            HUnlock(v->name);
        }
        HLock((Handle)entry->value);
        LAddRow(1, cell.v, gDlgList);
        HLock(v->name);
        if (v->type == tFunction)
            LAddToCell((Ptr)kFnPrefix, 1, cell, gDlgList);
        else
            LAddToCell((Ptr)kCopyVarPrefix, 2, cell, gDlgList);
        LAddToCell(*v->name, GetHandleSize(v->name), cell, gDlgList);
        HUnlock(v->name);
        cell.v++;
        HUnlock((Handle)entry->value);
    }
    HUnlock((Handle)symtab);
    LSetDrawingMode(true, gDlgList);
    InvalRect(&box);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(((WindowPeek)dlg)->contRgn, gDlgList);
    /* BUG: tests cell.v after it was cleared for LDraw, so "(empty list)" is
       drawn over the list every time */
    if (cell.v == 0) {
        msg = GetString(340);
        HLock((Handle)msg);
        MoveTo(box.left + 4, box.top + 16);
        DrawString(*msg);
        HUnlock((Handle)msg);
        HPurge((Handle)msg);
    }
    InitCursor();

    for (;;) {
        ModalDialog(FILTER(CopyObjectsDlgFilter), &itemHit);
        switch (itemHit) {
        case 2:
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return;
        case 3:
            if (GetControlValue(checkBox) == 0) {
                skipExisting = -1;
                SetControlValue(checkBox, 1);
            } else {
                skipExisting = 0;
                SetControlValue(checkBox, 0);
            }
            goto refill;
        case 40:                            /* Tab, from the filter */
            if (skipExisting) {
                skipExisting = 0;
                SetControlValue(checkBox, 0);
            } else {
                skipExisting = -1;
                SetControlValue(checkBox, 1);
            }
            goto refill;
        }
        if (itemHit == 0)
            continue;

        /* BUG: OK reads the selection with a data length of 0 and the
           checkbox, then copies nothing */
        cell.v = 0;
        cell.h = 0;
        name[0] = 0;
        if (LGetSelect(true, &cell, gDlgList)) {
            itemType = 0;
            LGetCell((Ptr)name + 1, &itemType, cell, gDlgList);
            name[0] = itemType;
        }
        itemType = GetControlValue(checkBox);
        LDispose(gDlgList);
        DisposeDialog(dlg);
        return;
    }
}

/* Filter of the Copy Objects dialog (list in item 4): a click in the list
   enables OK while something is selected; Return/Enter is OK when something
   is selected (else a beep), Tab toggles the checkbox (item 40), other keys
   beep. ($E1564) */
long CopyObjectsDlgFilter(DialogPtr dlg, EventRecord *event, short *itemHit)
{
    short itemType;
    Handle item;
    Rect itemRect;
    Point where;

    switch (event->what) {
    case mouseDown:
        where = event->where;
        GlobalToLocal(&where);
        GetDialogItem(dlg, 4, &itemType, &item, &itemRect);
        if (PtInRect(where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);  /* double-click ignored */
            GetDialogItem(dlg, 1, &itemType, &item, &itemRect);
            HiliteControl((ControlHandle)item, ListHasSelection(gDlgList) ? 0 : -1);
        }
        break;
    case keyDown:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (ListHasSelection(gDlgList))
                *itemHit = 1;
            else {
                SysBeep(1);
                *itemHit = 0;
            }
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        default:
            SysBeep(1);
            break;
        }
        break;
    }
    return 0;
}

/* Fill list with the objects of the current workspace that pass the filter
   kind: 0 all but the permanent ones (hidden ones only if system names), 1
   unlocked functions, 2 unlocked character scalars and vectors, 3 for erase,
   4 for lock, 5 for hide (no system names, no hidden objects). Kinds 0, 3,
   4 and 5 put a del or a blank before the name. Returns the number of rows.
   ($E1686) */
long FillObjectList(ListHandle list, long kind)
{
    SymbolTableHandle symtab;
    struct SymEntry *entry;
    APLValue *v;
    long count, i;
    long showPrefix;
    Point cell;

    LDelRow(0, 0, list);
    symtab = (*CurTask.wsRoot)->symbols;
    count = ValueCount((APLValueHandle)symtab);
    HLock((Handle)symtab);
    entry = VData(&(*symtab)->hdr);
    cell.v = 0;
    cell.h = 0;
    for (i = 0; i < count; i++, entry++) {
        v = *entry->value;
        if (v->flags2 & vf2NoValue)
            continue;
        switch (kind) {
        case 0:
            if (v->sysId == sidNone && (v->flags & vfHidden))
                continue;
            if (v->flags2 & vf2Permanent)
                continue;
            showPrefix = -1;
            break;
        case 1:
            if ((v->flags & vfHidden) || v->type != tFunction || v->sysId != sidNone
                || (v->flags & vfLocked))
                continue;
            showPrefix = 0;
            break;
        case 2:
            if ((v->flags & vfHidden) || v->type != tChar || v->rank > 1
                || (v->flags & vfLocked))
                continue;
            showPrefix = 0;
            break;
        case 3:
            if ((v->flags & vfHidden) || (v->flags & vfSystem) || v->sysId != sidNone)
                continue;
            showPrefix = -1;
            break;
        case 4:
            if ((v->flags & vfHidden) || (v->flags & vfLocked) || v->sysId != sidNone)
                continue;
            showPrefix = -1;
            break;
        case 5:
            if ((v->flags & vfHidden) || v->sysId != sidNone)
                continue;
            showPrefix = -1;
            break;
        default:
            /* BUG: returns with the symbol table still locked */
            return 0;
        }

        HLock((Handle)entry->value);
        LAddRow(1, cell.v, list);
        if (showPrefix) {
            if (v->type == tFunction)
                LAddToCell((Ptr)kFnPrefix, 1, cell, list);
            else
                LAddToCell((Ptr)kVarPrefix, 1, cell, list);
        }
        HLock(v->name);
        LAddToCell(*v->name, GetHandleSize(v->name), cell, list);
        HUnlock(v->name);
        cell.v++;
        HUnlock((Handle)entry->value);
    }
    HUnlock((Handle)symtab);
    return cell.v;
}

/* Edit > Erase (3) / Lock (4) / Hide (5) Objects...: DLOG 347 lists the
   objects (prompt STR# 340 n0); OK applies the command to every selected
   one. ($E1994) */
void ObjectListCommand(long n0)
{
    long command = n0;
    WindowPtr front;
    DialogPtr dlg;
    short itemHit;              /* also the cell's data offset */
    short itemType;             /* also the cell's data length */
    ControlHandle okButton;
    long err;                   /* also an item handle; never read */
    APLValueHandle value;
    Rect itemRect, dataBounds;
    Point cell;
    long objCount;
    Str255 prompt, title;
    StringHandle msg;

    front = FrontWindow();
    if (((WindowPeek)front)->windowKind != kMacAPLSession) {
        SysBeep(1);
        return;
    }
    SetWatchCursor();
    GetIndString(prompt, 340, command);
    GetWTitle(front, title);
    ParamText(prompt, title, kEmptyP, kEmptyP);
    dlg = GetNewDialog(kDialogObjectList, NULL, (WindowPtr)-1);
    GetDialogItem(dlg, 1, &itemType, (Handle *)&okButton, &itemRect);
    SetPort(dlg);
    GetDialogItem(dlg, 3, &itemType, (Handle *)&err, &itemRect);
    itemRect.right -= 15;
    SetRect(&dataBounds, 0, 0, 1, 0);
    cell.h = 200;
    cell.v = 16;
    gDlgList = LNew(&itemRect, &dataBounds, cell, 0, dlg, true, false, false, true);
    (*gDlgList)->selFlags |= lExtendDrag | lNoExtend | lUseSense;
    GetDialogItem(dlg, 1, &itemType, (Handle *)&err, &itemRect);
    InsetRect(&itemRect, -4, -4);
    PenSize(3, 3);
    FrameRoundRect(&itemRect, 16, 16);
    PenNormal();
    GetDialogItem(dlg, 3, &itemType, (Handle *)&err, &itemRect);
    InsetRect(&itemRect, -1, -1);
    FrameRect(&itemRect);
    HiliteControl(okButton, 255);
    GetDialogItem(dlg, 3, &itemType, (Handle *)&err, &itemRect);

    SetWatchCursor();
    LDelRow(0, 0, gDlgList);
    LSetDrawingMode(false, gDlgList);
    objCount = FillObjectList(gDlgList, command);
    LSetDrawingMode(true, gDlgList);
    InvalRect(&itemRect);
    cell.v = 0;
    cell.h = 0;
    LDraw(cell, gDlgList);
    LUpdate(((WindowPeek)dlg)->contRgn, gDlgList);
    if (objCount == 0) {
        msg = GetString(340);
        HLock((Handle)msg);
        MoveTo(itemRect.left + 4, itemRect.top + 16);
        DrawString(*msg);
        HUnlock((Handle)msg);
        HPurge((Handle)msg);
    }
    InitCursor();

    /* BUG: any item but 0 and 2 counts as OK */
    do {
        ModalDialog(FILTER(ObjectListDlgFilter), &itemHit);
        if (itemHit == 2) {
            LDispose(gDlgList);
            DisposeDialog(dlg);
            return;
        }
    } while (itemHit == 0);

    cell.v = 0;
    cell.h = 0;
    while (LGetSelect(true, &cell, gDlgList)) {
        /* the name follows the one-byte prefix */
        LGetCellDataLocation(&itemHit, &itemType, cell, gDlgList);     /* LFind */
        HLock((Handle)(*gDlgList)->cells);
        /* BUG: the error is ignored; a failed lookup acts on a stale handle */
        err = LookupName(NULL, (char *)*(*gDlgList)->cells + itemHit + 1, (short)(itemType - 1),
                         &value, NULL, NULL);
        HUnlock((Handle)(*gDlgList)->cells);
        switch (command) {
        case 3:
            if ((err = RemoveName(NULL, value, 0)) == errNone)
                err = DisposeValue(value);
            break;
        case 4:
            (*value)->flags |= vfLocked;
            /* BUG: no break, so locking an object also hides it */
            /* FALLTHROUGH */
        case 5:
            (*value)->flags |= vfHidden;
            break;
        }
        if (!LNextCell(true, true, &cell, gDlgList))
            break;
    }
    LDispose(gDlgList);
    DisposeDialog(dlg);
}

/* Filter of the object-list dialogs (list in item 3); as
   CopyObjectsDlgFilter. ($E1D22) */
long ObjectListDlgFilter(DialogPtr dlg, EventRecord *event, short *itemHit)
{
    short itemType;
    Handle item;
    Rect itemRect;
    Point where;

    switch (event->what) {
    case mouseDown:
        where = event->where;
        GlobalToLocal(&where);
        GetDialogItem(dlg, 3, &itemType, &item, &itemRect);
        if (PtInRect(where, &itemRect)) {
            itemType = LClick(where, event->modifiers, gDlgList);  /* double-click ignored */
            GetDialogItem(dlg, 1, &itemType, &item, &itemRect);
            HiliteControl((ControlHandle)item, ListHasSelection(gDlgList) ? 0 : -1);
        }
        break;
    case keyDown:
        switch (event->message & 0xFF) {
        case 3:
        case 13:
            if (ListHasSelection(gDlgList))
                *itemHit = 1;
            else {
                SysBeep(1);
                *itemHit = 0;
            }
            return -1;
        case 9:
            *itemHit = 40;
            return -1;
        default:
            SysBeep(1);
            break;
        }
        break;
    }
    return 0;
}
