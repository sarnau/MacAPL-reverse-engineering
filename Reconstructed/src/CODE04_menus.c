/* CODE 4 - the menu dispatcher, window layout and zoom, the function
 * editor's line-number gutter, error reports, and window activation.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Names and texts of ReportAPLError, in the APL font ($C2 is quad) */
static char sQuadEN[] = "\xC2" "EN";        /* $41B0D */
static char sQuadDM[] = "\xC2" "DM";        /* $41B11 */
static char sQuadALX[] = "\xC2" "ALX";      /* $41B25 */
static char sQuadELX[] = "\xC2" "ELX";      /* $41B2A */
static TokenByte sErrLBracket[2] = { ' ', '[' };            /* $41B15 */
static TokenByte sErrRBracket[2] = { ']', ' ' };            /* $41B18 */
static TokenByte sSixBlanks[6] = { ' ', ' ', ' ', ' ', ' ', ' ' };  /* $41B1B */
static TokenByte sCaretCR[2] = { 0xBC, tokCR };             /* $41B22: the caret, then CR */

/* A menu choice (MenuSelect/MenuKey result). Unloads the segment of each
   command after it ran. ($40000) */
APLError DoMenuCommand(LONGINT menuChoice)
{
    APLError err;
    short menuId, item;
    Handle info;
    unsigned char *infoText;
    long *numbers;
    Str255 daName;
    unsigned char num1[32], num2[32], num3[32];

    err = errNone;
    menuId = HiWord(menuChoice);
    if (menuChoice == 0)
        return err;
    InitCursor();
    item = (short)menuChoice;
    switch (menuId) {
    case 317:                           /* Apple */
        if (item == 1) {
            /* About: the version numbers that follow the string in 'APLi' 0 */
            info = GetResource('APLi', 0);
            if (info == NULL) {
                SysBeep(1);
                break;
            }
            HLock(info);
            infoText = (unsigned char *)*info;
            numbers = (long *)(infoText + infoText[0] + 1);
            NumToString(numbers[0], num1);
            NumToString(numbers[1], num2);
            NumToString(numbers[2], num3);
            HUnlock(info);
            ReleaseResource(info);
            ParamText(num1, num2, num3, (ConstStringPtr)"\p");
            Alert(kAlertAbout, NULL);
        } else if (item == 2) {
            OpenReferenceWindow();
            UnloadSeg((void *)OpenReferenceWindow);
        } else {
            GetMenuItemText(gMenus[0], item, daName);
            OpenDeskAcc(daName);
        }
        break;

    case 318:                           /* File */
        switch (item) {
        case 1:                         /* New */
            /* BUG: the result isn't checked; with no free task gCurTask is 4
               and gTasks[4].window is gCurEdit (unreachable: AdjustMenus
               disables New with 4 workspaces open) */
            err = NewWorkspace();
            ShowWindow(CurTask.window);
            UnloadSeg((void *)NewWorkspace);
            break;
        case 2:                         /* Open */
            err = MenuOpenWorkspace();
            UnloadSeg((void *)MenuOpenWorkspace);
            break;
        case 3:                         /* Close */
            err = CloseFrontWindow();
            UnloadSeg((void *)CloseFrontWindow);
            break;
        case 4:                         /* Save */
            if (gNoKeyFile)
                err = errNotInRuntime;
            else {
                err = JT334();
                UnloadSeg((void *)JT334);
            }
            break;
        case 5:                         /* Save As */
            if (gNoKeyFile)
                err = errNotInRuntime;
            else {
                err = JT333();
                UnloadSeg((void *)JT333);
            }
            break;
        case 7:
            err = CmdPageSetup();
            UnloadSeg((void *)CmdPageSetup);
            break;
        case 8:
            err = CmdPageFormat();
            UnloadSeg((void *)CmdPageFormat);
            break;
        case 9:
            err = CmdPrintText();
            UnloadSeg((void *)CmdPrintText);
            break;
        case 10:
            err = CmdPrintObjects();
            UnloadSeg((void *)CmdPrintObjects);
            break;
        case 12:
            err = CmdQuit();
            UnloadSeg((void *)CmdQuit);
            break;
        }
        break;

    case 319:                           /* Edit */
        if (item == 8) {                /* Show/Hide Clipboard */
            if (gClipWindow != NULL) {
                HideClipboard();
                UnloadSeg((void *)HideClipboard);
            } else {
                ShowClipboard();
                UnloadSeg((void *)ShowClipboard);
            }
        } else if (item == 10) {        /* send the front window to the back */
            if ((gEventWindow = FrontWindow()) != NULL)
                SendBehind(gEventWindow, NULL);
        } else {
            if (((WindowPeek)FrontWindow())->windowKind < 0) {
                /* A desk accessory: hand it our clipboard through the desk scrap */
                switch (gClipboardState) {
                case csText:
                    ZeroScrap();
                    TEToScrap();
                    gClipboardState = csUnknown;
                    break;
                case csPicture:
                    HLock((Handle)gPrivScrap);
                    ZeroScrap();
                    PutScrap(GetHandleSize((Handle)gPrivScrap), 'PICT', (Ptr)*gPrivScrap);
                    gClipboardState = csUnknown;
                    break;
                }
                if (SystemEdit(item - 1)) {
                    UpdateClipboardWindow();
                    break;
                }
            }
            switch (item) {
            case 1:
                EditUndo();
                UnloadSeg((void *)EditUndo);
                break;
            case 3:
                EditCut();
                UnloadSeg((void *)EditCut);
                break;
            case 4:
                EditCopy();
                UnloadSeg((void *)EditCopy);
                break;
            case 5:
                EditPaste();
                UnloadSeg((void *)EditPaste);
                break;
            case 6:
                EditClear();
                UnloadSeg((void *)EditClear);
                break;
            }
        }
        break;

    case 320:                           /* Commands */
        switch (item) {
        case 1:                         /* Show/Hide State Indicator */
            if (CurTask.siWindow != NULL) {
                HideSIWindow();
                UnloadSeg((void *)HideSIWindow);
            } else {
                ShowSIWindow();
                UnloadSeg((void *)ShowSIWindow);
            }
            break;
        case 2:                         /* Interrupt Execution */
            err = errAttention;
            break;
        case 4:
            CmdEditObject();
            UnloadSeg((void *)CmdEditObject);
            break;
        case 5:
            CmdCopyObjects();
            UnloadSeg((void *)CmdCopyObjects);
            break;
        case 6:
            CmdLockObjects();
            UnloadSeg((void *)CmdLockObjects);
            break;
        case 7:
            CmdHideObjects();
            UnloadSeg((void *)CmdHideObjects);
            break;
        case 8:
            CmdExpungeObjects();
            UnloadSeg((void *)CmdExpungeObjects);
            break;
        }
        break;
    }
    HiliteMenu(0);
    return err;
}

/* Redraw a window after it was grown (size = the GrowWindow result, 0 =
   size unchanged): its scroll bars and TextEdit rectangles. ($4049A) */
void RelayoutWindow(WindowPtr w, long size)
{
    Rect r;
    short index;
    long dh, dv;

    SetPort(w);
    r = w->portRect;
    EraseRect(&r);
    InvalRect(&r);
    if (size != 0)
        SizeWindow(w, LoWord(size), HiWord(size), true);
    r = w->portRect;
    switch (((WindowPeek)w)->windowKind) {
    case kMacAPLSession:
        index = GetWRefCon(w);
        gTasks[index].flags &= ~TF_ZOOMED;      /* a grown window is no longer zoomed */
        PlaceVScrollBar(w, gTasks[index].vScroll);
        PlaceHScrollBar(w, gTasks[index].hScroll);
        ResizeTE(w, gTasks[index].te);
        /* ResizeTE put the text back at the origin: scroll to the bars' place */
        dh = -GetControlValue(gTasks[index].hScroll);
        dv = -GetControlValue(gTasks[index].vScroll);
        if (dh != 0 || dv != 0)
            TEScroll(dh, dv, gTasks[index].te);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        index = GetWRefCon(w);
        gEdits[index].flags &= ~kEditZoomed;
        PlaceVScrollBar(w, gEdits[index].vScroll);
        PlaceHScrollBar(w, gEdits[index].hScroll);
        ResizeTE(w, gEdits[index].te);
        dh = -GetControlValue(gEdits[index].hScroll);
        dv = -GetControlValue(gEdits[index].vScroll);
        if (dh != 0 || dv != 0)
            TEScroll(dh, dv, gEdits[index].te);
        break;
    case kMacAPLClipboard:
        gClipFlag = 0;
        PlaceVScrollBar(w, gClipVScroll);
        PlaceHScrollBar(w, gClipHScroll);
        ResizeTE(w, gClipTE);
        dh = -GetControlValue(gClipHScroll);
        dv = -GetControlValue(gClipVScroll);
        if (dh != 0 || dv != 0)
            TEScroll(dh, dv, gClipTE);
        break;
    case kMacAPLReference:
        PlaceVScrollBar(w, gRefScroll);
        ResizeTE(w, gRefTE);
        dv = -GetControlValue(gRefScroll);
        if (dv != 0)
            TEScroll(0, dv, gRefTE);
        break;
    }
    DrawGrowIcon(w);
}

/* Put the vertical scroll bar at the window's right edge. ($407A2) */
void PlaceVScrollBar(WindowPtr window, ControlHandle control)
{
    Rect r;

    r = window->portRect;
    HideControl(control);
    MoveControl(control, r.right - 15, r.top - 1);
    SizeControl(control, 16, r.bottom - r.top - 13);
    ShowControl(control);
}

/* Put the horizontal scroll bar at the window's bottom edge. ($407FC) */
void PlaceHScrollBar(WindowPtr window, ControlHandle control)
{
    Rect r;

    BlockMove(&window->portRect, &r, sizeof(Rect));
    HideControl(control);
    MoveControl(control, r.left - 1, r.bottom - 15);
    SizeControl(control, r.right - r.left - 13, 16);
    ShowControl(control);
}

/* Zoom box of a session or edit window (gEventWindow): toggle between the
   screen (gZoomRect) and the saved user rectangle (zoomWidth/zoomHeight).
   Returns -1, or 0 when the window is neither. ($40858) */
long ToggleZoom(void)
{
    long width, height, dh, dv;
    short taskIndex, editIndex;
    TaskRecord *t;
    EditRecord *e;

    SetPort(gEventWindow);
    for (taskIndex = 0; taskIndex < 4; taskIndex++) {
        if (gTasks[taskIndex].wsRoot == NULL || gTasks[taskIndex].window != gEventWindow)
            continue;
        t = &gTasks[taskIndex];
        ShowHide(gEventWindow, false);
        /* (the binary copies portRect to an unused local here) */
        if (t->flags & TF_ZOOMED) {
            MoveWindow(gEventWindow, t->zoomLeft, t->zoomTop, false);
            SizeWindow(gEventWindow, t->zoomWidth, t->zoomHeight, true);
            t->flags &= ~TF_ZOOMED;
        } else {
            t->zoomLeft = gEventWindow->portRect.left;
            t->zoomTop = gEventWindow->portRect.top;
            LocalToGlobal((Point *)&t->zoomTop);
            t->zoomWidth = (short)(gEventWindow->portRect.right - gEventWindow->portRect.left);
            t->zoomHeight = (short)(gEventWindow->portRect.bottom - gEventWindow->portRect.top);
            width = (short)(gZoomRect.right - gZoomRect.left);
            height = (short)(gZoomRect.bottom - gZoomRect.top);
            MoveWindow(gEventWindow, gZoomRect.left, gZoomRect.top, false);
            SizeWindow(gEventWindow, width, height, true);
            t->flags |= TF_ZOOMED;
        }
        PlaceHScrollBar(gEventWindow, t->hScroll);
        PlaceVScrollBar(gEventWindow, t->vScroll);
        ResizeTE(gEventWindow, t->te);
        dh = -GetControlValue(t->hScroll);
        dv = -GetControlValue(t->vScroll);
        if (dh != 0 || dv != 0)
            TEScroll(dh, dv, t->te);
        ShowHide(gEventWindow, true);
        return -1;
    }
    for (editIndex = 0; editIndex < 4; editIndex++) {
        if (gEdits[editIndex].value == NULL || gEdits[editIndex].window != gEventWindow)
            continue;
        e = &gEdits[editIndex];
        ShowHide(gEventWindow, false);
        /* (the binary copies portRect to an unused local here) */
        if (e->flags & kEditZoomed) {
            MoveWindow(gEventWindow, e->zoomLeft, e->zoomTop, false);
            SizeWindow(gEventWindow, e->zoomWidth, e->zoomHeight, true);
            e->flags &= ~kEditZoomed;
        } else {
            e->zoomLeft = gEventWindow->portRect.left;
            e->zoomTop = gEventWindow->portRect.top;
            LocalToGlobal((Point *)&e->zoomTop);
            e->zoomWidth = (short)(gEventWindow->portRect.right - gEventWindow->portRect.left);
            e->zoomHeight = (short)(gEventWindow->portRect.bottom - gEventWindow->portRect.top);
            width = (short)(gZoomRect.right - gZoomRect.left);
            height = (short)(gZoomRect.bottom - gZoomRect.top);
            MoveWindow(gEventWindow, gZoomRect.left, gZoomRect.top, false);
            SizeWindow(gEventWindow, width, height, true);
            e->flags |= kEditZoomed;
        }
        PlaceHScrollBar(gEventWindow, e->hScroll);
        PlaceVScrollBar(gEventWindow, e->vScroll);
        ResizeTE(gEventWindow, e->te);
        dh = -GetControlValue(e->hScroll);
        dv = -GetControlValue(e->vScroll);
        if (dh != 0 || dv != 0)
            TEScroll(dh, dv, e->te);
        ShowHide(gEventWindow, true);
        return -1;
    }
    return 0;
}

/* The function editor's left gutter: the header line gets a del, line n
   gets [n], and a closing del follows the last line. ($40D94) */
void DrawFnLineNumbers(TEHandle te)
{
    TEPtr tp;
    Rect box;
    Str255 numStr;
    short x, y, nLines;
    long lineHeight, lineNo;

    /* Clear the 32-pixel gutter of the window */
    box = (*te)->inPort->portRect;
    box.right = box.left + 32;
    box.bottom -= 15;
    EraseRect(&box);
    ValidRect(&box);

    tp = *te;
    box = tp->destRect;
    nLines = tp->nLines;
    /* BUG (new): with empty text this reads the byte before the text ($40E04) */
    if ((*tp->hText)[(short)(tp->teLength - 1)] == tokCR)
        nLines++;               /* the empty line after a final CR */
    lineHeight = tp->lineHeight;
    lineNo = 0;
    x = 4;
    y = box.top - 2;
    for (;;) {
        y += (short)lineHeight;
        MoveTo(x, y);
        if (lineNo >= nLines)
            break;
        if (lineNo == 0) {
            Move(16, 0);
            DrawChar(0xA9);     /* del */
        } else {
            DrawChar('[');
            NumToString(lineNo, numStr);
            DrawString(numStr);
            DrawChar(']');
        }
        lineNo++;
    }
    Move(16, 0);
    DrawChar(0xA9);
}

/* Meant to set *r to w's port rectangle minus the scroll bars. Only
   NewWindowTE (unreferenced) calls it. ($40EAC) */
void RectMinusScrollBars(WindowPtr w, Rect *r)
{
    /* BUG: stores &w->portRect into its own argument and shrinks that
       rectangle, so the window's portRect loses 15 pixels on the bottom and
       right and *r is never written */
    r = &w->portRect;
    r->right -= 15;
    r->bottom -= 15;
}

/* A TextEdit record filling the window minus the scroll bars.
   Unreferenced. ($40EDC) */
void NewWindowTE(WindowPtr window)
{
    Rect viewRect, destRect;           /* deliberately uninitialized */

    /* BUG: RectMinusScrollBars never writes the rectangles (see there), so
       TENew gets uninitialized ones; TENew's result is discarded */
    RectMinusScrollBars(window, &viewRect);
    RectMinusScrollBars(window, &destRect);
    destRect.left += 4;
    TENew(&destRect, &viewRect);
}

/* Fit te to the window: the port rectangle minus the scroll bars, minus the
   function editor's 32-pixel gutter, with a 4-pixel margin. ($40F18) */
void ResizeTE(WindowPtr window, TEHandle te)
{
    Rect r;

    r = window->portRect;
    r.right -= 15;
    r.bottom -= 15;
    (*te)->viewRect = r;
    if (((WindowPeek)window)->windowKind == kMacAPLFunctionEditor) {
        (*te)->viewRect.left += 32;
        r.left += 32;
    }
    r.left += 4;
    (*te)->destRect = r;
    TECalText(te);
}

/* Report err for the current task: suspend the failing function line, show
   the message, the line and a caret under the error into quad-DM and the
   session, then run quad-ELX (or quad-ALX after an interrupt). ($40F8E)
   The line and pos arguments are the slots of the line shown and its caret
   position; both are cleared before they are first read. */
void ReportAPLError(APLError err, APLValueHandle line, long pos)
{
    APLValueHandle quadVar, latentExpr;
    APLError status;
    long savedOutputMode;
    Handle savedCapture;
    Handle fnName;
    long lineNo;            /* the function line number, then the caret indent */
    APLValueHandle fn;
    Str255 lineText;

    HiliteMenu(0);
    InitCursor();
    /* BUG: empties the task's whole value stack, also the operands of
       suspended lines further down */
    while (PopAndDispose() == errNone)
        ;

    /* quad-EN := err; quad-DM := '' and capture the output into it */
    status = LookupName(NULL, sQuadEN, 3, &quadVar, NULL, NULL);
    if (status == errNone)
        ((APLScalar *)*quadVar)->v.i = err;
    /* BUG: the quad-DM lookup is unchecked, SetHandleSize's result too, and
       quad-DM's type and rank are taken to be a character vector's */
    status = LookupName(NULL, sQuadDM, 3, &quadVar, NULL, NULL);
    SetHandleSize((Handle)quadVar, 0x14);
    (*quadVar)->size = 0x14;
    VShape(*quadVar)[0] = 0;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 6;             /* capture */
    CurTask.captureHandle = (Handle)quadVar;

    /* Find the line to show on the exec stack */
restart:
    fnName = NULL;
    pos = 0;
    line = NULL;
    lineNo = -1;
    for (;;) {
        status = PeekExec(&gCurItem, 0);
        if (status != errNone) {        /* the exec stack is empty */
            while (PopAndDispose() == errNone)
                ;
            CurTask.valueDepth = 0;
            goto report;
        }
        if (gCurItem.code == ecImmediate) {
            lineNo = -1;
            line = gCurItem.handle;
            pos = gCurItem.pos.n;
        }
        if (gCurItem.code == ecQuadInput) {     /* no line is shown */
            lineNo = -1;
            line = NULL;
            pos = 0;
            goto report;
        }
        if (gCurItem.code >= ecCallPending)     /* a function item */
            break;
        status = PopExec(&gCurItem);    /* BUG: an immediate line popped here isn't disposed */
    }
    if (line == NULL) {
        pos = gCurItem.pos.n;
        line = gCurItem.handle;
        if ((*line)->flags & vfLocked) {
            /* A locked function isn't suspended: its caller is */
            PopExec(&gCurItem);
            if ((*line)->sysId == sidNone)
                err = errDomain;
            goto restart;
        }
        lineNo = gCurItem.code;
    }
    /* Suspend the top item */
    gCurItem.pos.n = -1;
    if ((status = PokeExec(&gCurItem, 0)) != errNone)
        goto report;
    if ((status = PeekExec(&gCurItem, 1)) != errNone)
        goto report;
    if (gCurItem.code != ecCallPending) {
        /* BUG: the top was itself ecCallPending (an error before line 1):
           drop it and show the caller's line; if that one is ecCallPending
           too, the function's own bytes are shown below */
        status = PopExec(&gCurItem);
        goto restart;
    }
    fn = gCurItem.handle;
    fnName = (*fn)->name;
    /* Drop the values above the call's saved depth */
    while ((signed char)gCurItem.a < CurTask.valueDepth) {
        if ((status = PopAndDispose()) != errNone)
            break;
    }

report:
    if (err < 1 || err > errNetError)
        err = errUnexpected;
    GetIndString(lineText, 339, err);
    PtoCStr((char *)lineText);
    if ((*CurTask.wsRoot)->hdr.type == tWorkspace) {
        /* BUG: for errStopPoint the message (and below, the line and caret)
           is skipped, so quad-DM ends in "] " and loses its blank below */
        if (err != errStopPoint) {
            PutChars(lineText, CStrLen((char *)lineText));
            SessionPutChar(tokCR);
        }
        if (lineNo > 0) {
            /* NAME [n] ; lineText[0] keeps the indent for the caret line */
            HLock(fnName);
            PutChars((TokenByte *)*fnName, GetHandleSize(fnName));
            HUnlock(fnName);
            PutChars(sErrLBracket, 2);
            NumToString(lineNo, lineText);
            PutChars(&lineText[1], (signed char)lineText[0]);
            PutChars(sErrRBracket, 2);
            lineText[0] += (unsigned char)(GetHandleSize(fnName) + 4);
        } else
            lineText[0] = 0;
        if (line != NULL && err != errStopPoint) {
            if (lineText[0] == 0)
                PutChars(sSixBlanks, 6);
            HLock((Handle)line);
            pos = PrintFunctionLine(VData(*line), ValueCount(line), pos);
            HUnlock((Handle)line);
            SessionPutChar(tokCR);
            if (pos >= 0 && pos < 100) {
                /* BUG: the indent is read back sign-extended: a name of about
                   124 characters makes it negative and this loop runs about
                   2^32 times; an indent of exactly 256 wrapped to 0 */
                lineNo = (signed char)lineText[0];
                if (lineNo != 0) {
                    while (lineNo-- != 0)
                        SessionPutChar(tokSpace);
                } else
                    PutChars(sSixBlanks, 6);
                while (pos-- != 0)
                    SessionPutChar(tokSpace);
                PutChars(sCaretCR, 2);
            }
        }
        CurTask.flags &= ~TF_LINE_PENDING;
    } else
        ShowErrorAlert((char *)lineText);

    /* BUG: quad-DM's length is the captured bytes minus one, as if the text
       always ended in CR */
    (*quadVar)->size = GetHandleSize((Handle)quadVar) - 1;
    VShape(*quadVar)[0] = GetHandleSize((Handle)quadVar) - 0x15;
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;

    /* The latent expression: quad-ALX after an interrupt (quad-ELX if it is
       empty), else quad-ELX */
    if (err == errAttention) {
        status = LookupName(NULL, sQuadALX, 4, &latentExpr, NULL, NULL);
        /* BUG: a failed quad-ALX lookup doesn't fall back to quad-ELX */
        if (status == errNone && ValueCount(latentExpr) == 0)
            status = LookupName(NULL, sQuadELX, 4, &latentExpr, NULL, NULL);
    } else
        status = LookupName(NULL, sQuadELX, 4, &latentExpr, NULL, NULL);

    if (status != errNone || ValueCount(latentExpr) == 0) {
        /* None: display quad-DM */
        FlushSessionOutput();
        if (TECurrentColumn(CurTask.te) != 0)
            SessionPutChar(tokCR);
        PushValue(quadVar);
        DisplayValueLine();
        PopValue(&quadVar);
    } else if ((status = TokenizeLine(&latentExpr)) != errNone) {
        /* BUG: the syntax error of the latent expression is dropped and
           quad-DM is displayed instead */
        PushValue(quadVar);
        DisplayValueLine();
        PopValue(&quadVar);
    } else {
        /* Run it: push it as an ecLatent item */
        gCurItem.code = ecLatent;
        gCurItem.handle = latentExpr;
        (*latentExpr)->flags &= ~vfTemporary;
        HLock((Handle)latentExpr);
        gCurItem.pos.n = VShape(*latentExpr)[0];
        CurTask.lineCur = VData(*latentExpr);
        CurTask.lineEnd = CurTask.lineCur + gCurItem.pos.n - 1;
        gCurItem.a = 0;
        status = PushExec(&gCurItem);
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        CurTask.latentItem = gCurItem;
        CurTask.flags |= TF_LINE_PENDING;
    }
    gErrorJustReported = 0xFF;
}

/* ALRT 337 with ^0 = the C string message. ($41654) */
void ShowErrorAlert(char *message)
{
    GrafPtr savedPort;
    Str255 msgP;

    GetPort(&savedPort);
    InitCursor();
    msgP[0] = CStrLen(message);
    BlockMove(message, &msgP[1], (signed char)msgP[0]);     /* length sign-extended */
    ParamText(msgP, (ConstStringPtr)"\p", (ConstStringPtr)"\p", (ConstStringPtr)"\p");
    Alert(kAlertMessage, NULL);
    SetPort(savedPort);
}

/* Clear byte 2 of the keyboard translator (Key1Trans); SetKey1TransFlag
   sets it again before quitting. ($416AC) */
void ClearKey1TransFlag(void)
{
    Key1Trans[2] = 0;
}

/* An activate event for gEvent's window: set gCurTask for a session window,
   enable the Commands menu only for session and SI windows, then activate
   the window's TextEdit record and scroll bars. ($416C2) */
void ActivateWindow(void)
{
    TEHandle te;
    ControlHandle hScroll, vScroll;
    short strId;
    StringHandle itemText;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort(gEventWindow);
    ClearKey1TransFlag();
    vScroll = NULL;
    hScroll = NULL;
    te = NULL;
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case dialogKind:
        break;
    case kMacAPLSession:
        gCurTask = GetWRefCon(gEventWindow);
        hScroll = CurTask.hScroll;
        vScroll = CurTask.vScroll;
        te = CurTask.te;
        EnableItem(gMenus[3], 0);
        strId = CurTask.siWindow != NULL ? 329 : 328;   /* Hide / Show State Indicator */
        itemText = GetString(strId);
        HLock((Handle)itemText);
        SetMenuItemText(gMenus[3], 1, *itemText);
        HUnlock((Handle)itemText);
        ReleaseResource((Handle)itemText);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        /* BUG: gCurEdit isn't set from the window, so the controls and text
           of whichever editor was current are activated */
        hScroll = gEdits[gCurEdit].hScroll;
        vScroll = gEdits[gCurEdit].vScroll;
        te = gEdits[gCurEdit].te;
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLClipboard:
        hScroll = gClipHScroll;
        vScroll = gClipVScroll;
        DisableItem(gMenus[3], 0);
        DrawMenuBar();
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLStateIndicator:
        hScroll = gTasks[GetWRefCon(gEventWindow)].siSpeedControl;
        EnableItem(gMenus[3], 0);
        itemText = GetString(329);
        HLock((Handle)itemText);
        SetMenuItemText(gMenus[3], 1, *itemText);
        HUnlock((Handle)itemText);
        ReleaseResource((Handle)itemText);
        DrawMenuBar();
        break;
    case kMacAPLReference:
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
    if (te != NULL)
        TEActivate(te);
    if (vScroll != NULL)
        HiliteControl(vScroll, 0);
    if (hScroll != NULL)
        HiliteControl(hScroll, 0);
}

/* A deactivate event for gEvent's window. ($41900) */
void DeactivateWindow(void)
{
    TEHandle te;
    ControlHandle hScroll, vScroll;
    Rect r;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort(gEventWindow);
    vScroll = NULL;
    hScroll = NULL;
    te = NULL;
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case dialogKind:
        break;
    case kMacAPLSession:
        gCurTask = GetWRefCon(gEventWindow);
        hScroll = CurTask.hScroll;
        vScroll = CurTask.vScroll;
        te = CurTask.te;
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        hScroll = gEdits[gCurEdit].hScroll;     /* the same gCurEdit as in ActivateWindow */
        vScroll = gEdits[gCurEdit].vScroll;
        te = gEdits[gCurEdit].te;
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLClipboard:
        hScroll = gClipHScroll;
        vScroll = gClipVScroll;
        DrawGrowIcon(gEventWindow);
        break;
    case kMacAPLReference:
        vScroll = gRefScroll;
        DrawGrowIcon(gEventWindow);
        /* The reference window has no horizontal bar: blank its strip */
        r = gEventWindow->portRect;
        r.top = r.bottom - 16;
        r.right -= 16;
        EraseRect(&r);
        ValidRect(&r);
        break;
    case kMacAPLStateIndicator:
        hScroll = gTasks[GetWRefCon(gEventWindow)].siSpeedControl;
        break;
    }
    if (te != NULL)
        TEDeactivate(te);
    if (vScroll != NULL)
        HiliteControl(vScroll, 255);
    if (hScroll != NULL)
        HiliteControl(hScroll, 255);
}

/* Length of a C string. ($41AAA) */
long CStrLen(char *str)
{
    long len;

    len = 0;
    while (*str++ != '\0')
        len++;
    return len;
}

/* a..z to upper case; anything else unchanged. ($41AD6) */
char ToUpperASCII(char c)
{
    if ((signed char)c >= 'a' && (signed char)c <= 'z')
        c -= 0x20;
    return c;
}
