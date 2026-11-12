/* CODE 24 - the "APL Reference" window: a read-only TextEdit view of the
 * Reference text file, with a one-key find.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Bring the Reference window to the front, or open it. STR 338 holds the
   file's name followed, at the next even offset, by its vRefNum. When the
   file isn't there (or Option is held down) the user picks it with
   SFGetFile, and the choice is written back into STR 338 of the
   application file. ($180000) */
APLError OpenReferenceWindow(void)
{
    StringHandle refPath;
    Handle text;
    DialogPtr waitDlg;
    Point where;
    SFReply reply;
    SFTypeList typeList;
    long len;
    char *p;
    OSErr err;
    ParamBlockRec pb;
    Rect destRect, viewRect;

    if (gRefWindow != NULL) {
        SelectWindow(gRefWindow);
        return errNone;
    }
    if ((refPath = GetString(338)) == NULL)
        return errWSFull;
    for (;;) {
        HLock((Handle)refPath);
        pb.ioParam.ioNamePtr = *refPath;
        p = (char *)*refPath + (signed char)(**refPath + 1);
        p += (long)p & 1;
        pb.ioParam.ioVRefNum = *(short *)p;
        pb.ioParam.ioVersNum = 0;
        pb.fileParam.ioFDirIndex = 0;
        if (gEvent.modifiers & optionKey) {
            gEvent.modifiers &= ~optionKey;     /* Option: ask for the file again */
            err = 1;
        } else
            err = PBGetFInfoSync(&pb);
        if (err == noErr)
            break;

        where.v = 80;
        where.h = 80;
        typeList[0] = 'TEXT';
        waitDlg = GetNewDialog(kDialogNoReference, NULL, (WindowPtr)-1);   /* "RfMsg" */
        DrawDialog(waitDlg);
        SFGetFile(where, NULL, NULL, 1, typeList, NULL, &reply);
        DisposeDialog(waitDlg);
        if (!reply.good)
            /* BUG (new): returns with STR 338 still locked ($180116) */
            return errNone;
        pb.ioParam.ioNamePtr = reply.fName;
        pb.ioParam.ioVRefNum = reply.vRefNum;
        /* the name, padded to an even length, then the vRefNum word */
        len = (signed char)(reply.fName[0] + ((reply.fName[0] & 1) ? 3 : 4));
        HUnlock((Handle)refPath);
        SetHandleSize((Handle)refPath, len);
        HLock((Handle)refPath);
        BlockMove(reply.fName, *refPath, len);
        *(short *)((char *)*refPath + len - 2) = reply.vRefNum;
        ChangedResource((Handle)refPath);
        WriteResource((Handle)refPath);
    }

    HUnlock((Handle)refPath);
    len = pb.fileParam.ioFlLgLen;
    if (len > 32000)
        len = 32000;                    /* TextEdit's limit */
    if ((text = NewHandle(len)) == NULL)
        return errWSFull;
    pb.ioParam.ioPermssn = fsRdPerm;
    pb.ioParam.ioMisc = NULL;
    if ((err = PBOpenSync(&pb)) != noErr)
        return err;                     /* BUG (new): the text handle leaks ($1801FC) */
    pb.ioParam.ioPosMode = fsFromStart;
    pb.ioParam.ioPosOffset = 0;
    /* BUG (new): when SetFPos or Read fails the text handle leaks, and after a
       failed Read the window stays open with an empty TE ($180228, $18032C) */
    if ((err = PBSetFPosSync(&pb)) == noErr) {
        gRefWindow = GetNewWindow(327, NULL, (WindowPtr)-1);
        ((WindowPeek)gRefWindow)->windowKind = kMacAPLReference;
        SetPort(gRefWindow);
        TextFont(242);                  /* the APL font */

        /* the vertical scroll bar along the right edge */
        viewRect = gRefWindow->portRect;
        viewRect.left = viewRect.right - 15;
        viewRect.right += 1;
        viewRect.bottom -= 14;
        viewRect.top -= 1;
        gRefScroll = NewControl(gRefWindow, &viewRect, (ConstStringPtr)"\p", true, 0, 0, 576, scrollBarProc, 0);

        viewRect = gRefWindow->portRect;
        viewRect.right -= 16;
        viewRect.bottom -= 16;
        destRect = viewRect;
        destRect.left += 4;
        gRefTE = TENew(&destRect, &viewRect);
        (*gRefTE)->crOnly = -1;         /* no word wrap */

        HLock(text);
        pb.ioParam.ioBuffer = *text;
        pb.ioParam.ioReqCount = len;
        err = PBReadSync(&pb);
        HUnlock(text);
        if (err == noErr) {
            DisposeHandle((*gRefTE)->hText);
            (*gRefTE)->hText = text;
            (*gRefTE)->teLength = len;
            TECalText(gRefTE);
            len = (short)((*gRefTE)->lineHeight * ((*gRefTE)->nLines - 1));
            SetControlMaximum(gRefScroll, len);
            err = noErr;
        }
    }
    PBCloseSync(&pb);
    return err;
}

/* ($1803A0) */
void CloseReferenceWindow(void)
{
    DisposeControl(gRefScroll);
    TEDispose(gRefTE);
    DisposeWindow(gRefWindow);
    gRefWindow = NULL;
}

/* A key typed into the Reference window: Return clears the find string,
   Backspace shortens it, Enter leaves it, any other key replaces it. Then
   scroll to the first line that starts with the string's first character,
   or beep and go to the top. Returns 0 for an empty find string, else -1;
   the callers ignore it. key is an unsigned char (the low byte of its slot);
   the original has no ch, it overwrites key with gKeyMap[key]. ($1803C2) */
long ReferenceFindKey(unsigned char key)
{
    unsigned char ch;
    long line, nLines, size;
    Rect findRect;

    if (gRefFindStr == NULL) {
        gRefFindStr = NewHandle(0);
        gRefFindPos = 0;
    }
    line = gRefFindPos;             /* overwritten before it is used */
    ch = gKeyMap[key];
    switch (ch) {
    case 3:                         /* Enter */
        break;
    case tokBackspace:
        size = GetHandleSize(gRefFindStr);
        if (size != 0)
            SetHandleSize(gRefFindStr, size - 1);
        line = 0;
        break;
    case tokCR:
        SetHandleSize(gRefFindStr, 0);
        break;
    default:
        SetHandleSize(gRefFindStr, 0);
        PtrAndHand(&ch, gRefFindStr, 1);
        line = 0;
        break;
    }

    /* redraw the strip at the bottom of the window */
    SetPort(gRefWindow);
    findRect = gRefWindow->portRect;
    findRect.top = findRect.bottom - 14;
    findRect.right -= 16;
    InvalRect(&findRect);

    if ((size = GetHandleSize(gRefFindStr)) == 0)
        return 0;
    HLock((Handle)gRefTE);
    HLock((*gRefTE)->hText);
    HLock(gRefFindStr);
    nLines = (*gRefTE)->nLines;
    for (line = 0; line < nLines; line++)
        if (**gRefFindStr == (*(*gRefTE)->hText)[(*gRefTE)->lineStarts[line]])
            break;
    HUnlock((Handle)gRefTE);
    HUnlock((*gRefTE)->hText);
    HUnlock(gRefFindStr);
    if (nLines == line) {
        SysBeep(1);
        line = 0;
    }
    size = (*gRefTE)->lineHeight * line;            /* target scroll position */
    line = GetControlValue(gRefScroll);
    nLines = line - size;                           /* scroll by this much */
    if (nLines != 0) {
        TEScroll(0, nLines, gRefTE);
        TECalText(gRefTE);
        SetControlValue(gRefScroll, size);
    }
    return -1;
}

/* -1 when the n bytes at a and b are equal, else 0. Not called. ($1805AC) */
long MemEqual(char *str0, char *str1, long n2)
{
    while (n2-- != 0)
        if (*str0++ != *str1++)
            return 0;
    return -1;
}
