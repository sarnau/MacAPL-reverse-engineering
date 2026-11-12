/* CODE 6 - closing windows: the front window, a workspace, an edit window.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* File > Close, the go-away box, and Quit. gErrorJustReported is set when a
   close was cancelled. ($60000) */
APLError CloseFrontWindow(void)
{
    WindowPtr w;
    long kind;
    APLValueHandle bitmap;
    APLError err;

    gErrorJustReported = 0;
    w = FrontWindow();
    if (w == gClipWindow) {
        HideClipboard();
        return errNone;
    }
    kind = ((WindowPeek)w)->windowKind;
    if (kind < 0) {                     /* a desk accessory */
        CloseDeskAcc(kind);
        return errNone;
    }
    switch (kind) {
    case kMacAPLSession:
        gCurTask = GetWRefCon(w);
        CloseWorkspace(gCurTask);
        if (gErrorJustReported)
            return errNone;
        break;
    case kMacAPLStateIndicator:
        HideSIWindow();
        break;
    case kMacAPLReference:
        CloseReferenceWindow();
        UnloadSeg((void *)CloseReferenceWindow);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        /* BUG: gCurTask is not set from the window's owner, so CloseEditWindow
           commits into whichever task the scheduler ran last */
        err = CloseEditWindow(GetWRefCon(w));
        break;
    case kMacAPLPicture:
        CloseWindow(gPictWindow);       /* the record is gPictWindowRec */
        gPictWindow = NULL;
        if (gPictBitmap != NULL && ((*gPictBitmap)->flags & vfTemporary)) {
            bitmap = gPictBitmap;
            gPictBitmap = NULL;
            if ((err = DisposeValue(bitmap)) != errNone)
                return err;
        }
        break;
    default:                            /* also a clipboard window that isn't gClipWindow */
        HideWindow(w);
        return errNone;
    }
    return errNone;
}

/* Close workspace task: its editor and SI window, ask to save a changed
   workspace (only with the key file), then free everything. ($60134) */
APLError CloseWorkspace(long task)
{
    TaskRecord *t;
    Str255 title;
    APLError err;

    if (gTasks[task].window == NULL)
        return errNone;
    if (gTasks[task].editWindowIndex >= 0)
        err = CloseEditWindow(gTasks[task].editWindowIndex);   /* result unused */
    if (gTasks[task].siWindow != NULL)
        HideSIWindow();

    if (!gNoKeyFile && (gTasks[task].flags & TF_MODIFIED)) {
        GetWTitle(gTasks[task].window, title);
        ParamText(title, (ConstStringPtr)"\p", (ConstStringPtr)"\p", (ConstStringPtr)"\p");
        InitCursor();
        switch (Alert(kAlertSaveChanges, NULL)) {     /* "Save changes?" (ALRT 326 is in the key file) */
        case 1:                         /* Yes */
            JT334();
            if (gErrorJustReported)
                return errNone;
            break;
        case 3:                         /* Cancel */
            gErrorJustReported = 0xFF;
            return errNone;
        }
    }

    SetWatchCursor();
    if ((err = DisposeValue((APLValueHandle)gTasks[task].wsRoot)) != errNone)
        return err;
    t = &gTasks[task];
    TEDispose(t->te);
    DisposeControl(t->hScroll);
    DisposeControl(t->vScroll);
    CloseWindow(t->window);             /* the record is t->windowRecord */
    DisposeHandle(t->inputLine);
    t->inputLine = NULL;
    t->window = NULL;
    t->wsRoot = NULL;
    gOpenWSCount--;
    DisableItem(gMenus[3], 0);          /* the whole Commands menu */
    DrawMenuBar();
    return errNone;
}

/* Commit gEdits[editIndex] and close it. The task must be waiting on an
   editor: ecWaitVarEditor (the item's handle is the variable) or
   ecWaitFnEditor (the text is compiled into a function). Setting the item's
   b byte tells InterpStep to pop the wait item. ($6036E) */
APLError CloseEditWindow(long editIndex)
{
    TERec *te;
    long ownerTask;
    ExecItem item;
    APLValueHandle text;
    long errLine;
    APLError err;
    Str255 message, lineStr;

    HLock((Handle)gEdits[editIndex].te);
    te = *gEdits[editIndex].te;
    ownerTask = gEdits[editIndex].ownerTask;

    /* BUG: the exec stack is that of gCurTask, not of ownerTask; with two
       workspaces open the commit can go to the wrong one */
    if ((err = PeekExec(&item, 0)) != errNone)
        return err;
    if (!(item.code == ecWaitVarEditor || item.code == ecWaitFnEditor)) {
        HUnlock((Handle)gEdits[editIndex].te);
        return errNotInThisVersion;
    }

    if (item.code == ecWaitVarEditor) {
        /* The character vector being edited gets the text back */
        text = item.handle;
        if ((err = SetValueCount(text, te->teLength)) != errNone) {
            HUnlock((Handle)gEdits[editIndex].te);
            return err;
        }
        /* BUG: a character scalar (which quad-EDIT can open) is committed as
           a vector: the text goes to +$10, which for rank 0 is the data, and
           the length to +$10, over the first 4 characters; the value stays rank 0 */
        BlockMove(*te->hText, VData(*text), te->teLength);
        VShape(*text)[0] = (unsigned short)te->teLength;
        err = PushValue(text);
    } else {
        /* A function: compile the text; item.handle becomes the function */
        if ((err = NewValue(&text, NULL, tChar, 1, te->teLength)) != errNone) {
            HUnlock((Handle)gEdits[editIndex].te);
            return err;
        }
        BlockMove(*te->hText, VData(*text), te->teLength);
        VShape(*text)[0] = (unsigned short)te->teLength;
        err = CompileFunctionText(text, (APLFunctionHandle *)&item.handle, &errLine, NULL);
        if (err != errNone) {
            /* Select the line in error and say why; the window stays open */
            TESetSelect(te->lineStarts[errLine], te->lineStarts[errLine + 1],
                        gEdits[editIndex].te);
            HUnlock((Handle)gEdits[editIndex].te);
            DisposeValue(text);
            if (err < 0 || err > errNetError)
                err = errUnexpected;
            GetIndString(message, 339, err);
            NumToString(errLine, lineStr);
            ParamText(message, lineStr, (ConstStringPtr)"\p", (ConstStringPtr)"\p");
            Alert(kAlertCantDefine, NULL);           /* "Can't define the function - ^0. Change line ^1" */
            return err;
        }
        if ((err = DisposeValue(text)) != errNone) {
            HUnlock((Handle)gEdits[editIndex].te);
            return err;
        }
        /* BUG: defined through the dynamic scope (context 0), so a local of a
           pending function of that name is replaced instead of the global;
           DefineName's result is overwritten by PokeExec's below, so a failed
           define closes the window, leaks the function and loses the edit */
        err = DefineName(NULL, item.handle, NULL, NULL);
    }

    item.b = 0xFF;
    err = PokeExec(&item, 0);
    CloseWindow(gEdits[editIndex].window);  /* the record is in gEdits */
    HUnlock((Handle)gEdits[editIndex].te);
    TEDispose(gEdits[editIndex].te);
    gEdits[editIndex].value = NULL;
    gTasks[ownerTask].editWindowIndex = -1;
    return errNone;
}
