/* CODE 3 - window updates, the empty disk and driver event handlers, and
 * keeping a TextEdit caret in view.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Update event: redraw the window by its kind. ($30000) */
void DoUpdate(void)
{
    long refCon, len;
    Rect iconRect;
    BitMap *pictBits;

    gEventWindow = (WindowPtr)gEvent.message;
    SetPort((GrafPtr)gEvent.message);
    BeginUpdate(gEventWindow);
    refCon = GetWRefCon(gEventWindow);
    switch (((WindowPeek)gEventWindow)->windowKind) {
    case kMacAPLSession:
        TEUpdate(&gEventWindow->portRect, gTasks[refCon].te);
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;

    case kMacAPLClipboard:
        UpdateClipboardWindow();
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;

    case kMacAPLStateIndicator:
        /* the two icons of the header, a rule under them, then the stack */
        SetRect(&iconRect, 2, 4, 34, 36);
        PlotIcon(&iconRect, GetIcon(131));
        OffsetRect(&iconRect, 120, 0);
        PlotIcon(&iconRect, GetIcon(130));
        MoveTo(0, 14);
        Line(600, 0);
        UpdateSIWindow(gEventWindow);
        UnloadSeg((void *)UpdateSIWindow);
        DrawControls(gEventWindow);
        break;

    case kMacAPLReference:
        /* the text, and "Find: " with the search string at the bottom */
        EraseRect(&gEventWindow->portRect);
        TEUpdate(&gEventWindow->portRect, gRefTE);
        DrawGrowIcon(gEventWindow);
        MoveTo(4, gEventWindow->portRect.bottom - 3);
        TextFont(0);                            /* Chicago */
        DrawString(*GetString(339));
        TextFont(242);                          /* the APL font */
        if (gRefFindStr != NULL && (len = GetHandleSize(gRefFindStr)) != 0) {
            HLock(gRefFindStr);
            DrawText(*gRefFindStr, 0, len);
            HUnlock(gRefFindStr);
        }
        DrawControls(gEventWindow);
        break;

    case kMacAPLFunctionEditor:
        DrawFnLineNumbers(gEdits[refCon].te);
        /* fall through */
    case kMacAPLVariableEditor:
        TEUpdate(&gEventWindow->portRect, gEdits[refCon].te);
        DrawGrowIcon(gEventWindow);
        DrawControls(gEventWindow);
        break;

    case kMacAPLPicture:
        /* the bit matrix's own BitMap; its baseAddr is set again because
           the value may have moved */
        HLock((Handle)gPictBitmap);
        pictBits = (BitMap *)VData(*gPictBitmap);
        pictBits->baseAddr = (Ptr)pictBits + 0xE;      /* APLBitMatrix.bits */
        CopyBits(pictBits, &gEventWindow->portBits, &pictBits->bounds,
                 &gEventWindow->portRect, srcCopy, NULL);
        HUnlock((Handle)gPictBitmap);
        break;
    }
    DrawControls(gEventWindow);
    EndUpdate(gEventWindow);
}

/* diskEvt (DoOneEvent).
   BUG: empty, so an unreadable disk is not offered to DIBadMount. ($30270) */
void DoDiskEvent(void)
{
}

/* driverEvt (DoOneEvent): ignored. ($30272) */
void DoDriverEvent(void)
{
}

/* After output into a session or edit window: cap the session log, then
   scroll the end of the text into view and keep the scroll bars in step.
   The caret is taken to be at the end of the text, 6 pixels a character.
   ($30274) */
void TEShowCaret(TEHandle tE0)
{
    TEPtr t;
    short textLen, nLines, caretH, caretV;
    long refCon, delta, hDelta;
    ControlHandle vBar, hBar;
    Rect view;

    /* BUG (new): t (= *tE0) is kept across the TEScroll calls below, which
       can move memory; the later reads of lineHeight and destRect may then
       read a stale record */
    t = *tE0;
    textLen = t->teLength;
    if (textLen > 20000) {
        /* the session log is capped: drop the first 8000 characters */
        TESetSelect(0, 8000, tE0);
        textLen -= 8000;
        TEDelete(tE0);
        TESetSelect(32000, 32000, tE0);
        t = *tE0;
    }
    nLines = t->nLines;
    caretV = nLines * t->lineHeight;
    caretH = textLen - t->lineStarts[nLines - 1];
    caretH = caretH * 6;

    switch (((WindowPeek)t->inPort)->windowKind) {
    case kMacAPLSession:
        refCon = GetWRefCon((WindowPtr)t->inPort);
        vBar = gTasks[refCon].vScroll;
        caretV -= GetControlValue(vBar);
        hBar = gTasks[refCon].hScroll;
        caretH -= GetControlValue(hBar);
        break;
    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        refCon = GetWRefCon((WindowPtr)t->inPort);
        vBar = gEdits[refCon].vScroll;
        caretV -= GetControlValue(vBar);
        hBar = gEdits[refCon].hScroll;
        caretH -= GetControlValue(hBar);
        break;
    default:
        return;
    }

    /* the window less the scroll bars */
    view = t->inPort->portRect;
    view.right -= 20;
    view.bottom -= 16;

    /* Vertically: below the view, scroll up and grow the bar's maximum when
       needed; above it, scroll down a line further */
    delta = (short)(caretV - view.bottom);
    if (delta > 0) {
        TEScroll(0, -delta, tE0);
        delta += GetControlValue(vBar);
        if (GetControlMaximum(vBar) < delta)
            SetControlMaximum(vBar, delta);
        SetControlValue(vBar, delta);
    } else {
        delta = (short)(caretV - view.top);
        if (delta < 0) {
            delta -= t->lineHeight;
            TEScroll(0, -delta, tE0);
            SetControlValue(vBar, GetControlValue(vBar) + delta);
        }
    }

    /* Horizontally: near or past the right edge (but left of the end of the
       destination rectangle), scroll left by the overshoot plus 36 pixels;
       left of the view, scroll back to the start */
    hDelta = (short)(caretH - view.right);
    if (hDelta > -4) {
        if ((short)(t->destRect.right + GetControlValue(hBar)) > caretH) {
            hDelta += 36;
            TEScroll(-hDelta, 0, tE0);
            hDelta += GetControlValue(hBar);
            if (GetControlMaximum(hBar) >= hDelta)
                SetControlValue(hBar, hDelta);
        }
    } else {
        hDelta = (short)(caretH - view.left);
        if (hDelta < 0) {
            TEScroll(GetControlValue(hBar), 0, tE0);
            SetControlValue(hBar, 0);
        }
    }
}
