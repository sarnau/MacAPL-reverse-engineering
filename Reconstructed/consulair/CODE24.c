/* CODE 24 (the APL Reference window: open, close, one-key find) in the form Consulair
 * Mac C 5.02 compiles into MacAPL's exact bytes: all 1520 bytes of the segment (four
 * functions and the "\p" literal), the compiler's bytes identical and the 198 bytes in
 * 91 fields the linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE24.c 24
 *
 * Same behaviour as src/CODE24_reference.c. What the exact form showed:
 *  - the File Manager calls are Consulair's pbDefs.h macros, PBGetFInfo(&pb, 0) etc.,
 *    i.e. pbCall(&pb, async, trap word) through the jump table (D0, D1, D2);
 *  - SFGetFile is the library glue, which takes the ADDRESS of the Point (&where);
 *  - OpenReferenceWindow has far fewer variables than src/: one long (A6-$72) is the
 *    pointer to the vRefNum after the name in STR 338, the one-entry type list
 *    (len = 'TEXT'; SFGetFile(.., &len, ..)) and the length; one handle (A6-$76) is the
 *    STR 338 handle and then the text handle (no 'text', no 'p', no SFTypeList);
 *  - its frame has an unused long declared first (A6-$C), then viewRect, destRect,
 *    pb, err (short), len, refPath, reply, where, waitDlg;
 *  - the ask-for-the-file loop is a label and a goto (if (err) { ... goto again; }),
 *    and the two late failures (SetFPos, Read) are "if (err) goto done;" (the jmp's),
 *    not nested ifs; the vRefNum store is *(short *)(*refPath + (len - 2));
 *  - ChangedResource is spelled ChangedResData (Consulair's built-in name);
 *  - ReferenceFindKey has no 'ch': the parameter key is an unsigned char that is
 *    overwritten with gKeyMap[key] and whose address goes to PtrAndHand (its low byte,
 *    A6-$9); the case bodies are in the source order 13, 3, 8, default (default ends
 *    with break); locals findRect, size, nLines, line; the empty-string test is a
 *    separate statement (size = GetHandleSize(..); if (!size)), the one in case 8 an
 *    embedded assignment; the scroll target is line * lineHeight (that operand order
 *    puts lineHeight in D0 for LMULS);
 *  - no locals are register variables; MemEqual has no locals.
 */
#include "MacAPL.h"

long OpenReferenceWindow()
{
    long unused;
    Rect viewRect;
    Rect destRect;
    ParamBlockRec pb;
    short err;
    long len;
    Handle refPath;
    SFReply reply;
    Point where;
    DialogPtr waitDlg;

    if (gRefWindow) {
        SelectWindow(gRefWindow);
        return 0;
    }
    refPath = (Handle)GetString(338);
    if (!refPath)
        return 3;
again:
    HLock(refPath);
    pb.ioNamePtr = (StringPtr)*refPath;
    len = (char)(**refPath + 1);
    len += (long)*refPath;
    len += len & 1;
    pb.ioVRefNum = *(short *)len;
    pb.ParamUnion.ioParam.ioVersNum = 0;
    pb.ParamUnion.fileParam.ioFDirIndex = 0;
    if (gEvent.modifiers & 0x800) {
        gEvent.modifiers &= ~0x800;
        err = 1;
    } else
        err = PBGetFInfo(&pb, 0);
    if (err) {
        where.v = 80;
        where.h = 80;
        len = 'TEXT';
        waitDlg = (DialogPtr)GetNewDialog(kDialogNoReference, 0, -1);
        DrawDialog(waitDlg);
        SFGetFile(&where, 0, 0, 1, &len, 0, &reply);
        DisposeDialog(waitDlg);
        if (!reply.good)
            return 0;
        pb.ioNamePtr = (StringPtr)reply.fName;
        pb.ioVRefNum = reply.vRefNum;
        len = (char)(reply.fName[0] + ((reply.fName[0] & 1) ? 3 : 4));
        HUnlock(refPath);
        SetHandleSize(refPath, len);
        HLock(refPath);
        BlockMove(reply.fName, *refPath, len);
        *(short *)(*refPath + (len - 2)) = reply.vRefNum;
        ChangedResData(refPath);
        WriteResource(refPath);
        goto again;
    }
    HUnlock(refPath);
    len = pb.ParamUnion.fileParam.ioFlLgLen;
    if (len > 32000)
        len = 32000;
    refPath = (Handle)NewHandle(len);
    if (!refPath)
        return 3;
    pb.ParamUnion.ioParam.ioPermssn = 1;
    pb.ParamUnion.ioParam.ioMisc = 0;
    err = PBOpen(&pb, 0);
    if (err)
        return err;
    pb.ParamUnion.ioParam.ioPosMode = 1;
    pb.ParamUnion.ioParam.ioPosOffset = 0;
    err = PBSetFPos(&pb, 0);
    if (err)
        goto done;
    gRefWindow = (WindowPtr)GetNewWindow(327, 0, -1);
    ((WindowPeek)gRefWindow)->windowKind = 131;
    SetPort(gRefWindow);
    TextFont(242);
    viewRect = gRefWindow->portRect;
    viewRect.left = viewRect.right - 15;
    viewRect.right += 1;
    viewRect.bottom -= 14;
    viewRect.top -= 1;
    gRefScroll = (ControlHandle)NewControl(gRefWindow, &viewRect, "\p", -1, 0, 0, 576, 16, 0L);
    viewRect = gRefWindow->portRect;
    viewRect.right -= 16;
    viewRect.bottom -= 16;
    destRect = viewRect;
    destRect.left += 4;
    gRefTE = (TEHandle)TENew(&destRect, &viewRect);
    (*gRefTE)->crOnly = -1;
    HLock(refPath);
    pb.ParamUnion.ioParam.ioBuffer = *refPath;
    pb.ParamUnion.ioParam.ioReqCount = len;
    err = PBRead(&pb, 0);
    HUnlock(refPath);
    if (err)
        goto done;
    DisposHandle((*gRefTE)->hText);
    (*gRefTE)->hText = refPath;
    (*gRefTE)->teLength = len;
    TECalText(gRefTE);
    len = (*gRefTE)->lineHeight * ((*gRefTE)->nLines - 1);
    SetCtlMax(gRefScroll, len);
    err = 0;
done:
    PBClose(&pb, 0);
    return err;
}

void CloseReferenceWindow()
{
    DisposeControl(gRefScroll);
    TEDispose(gRefTE);
    DisposeWindow(gRefWindow);
    gRefWindow = 0;
}

long ReferenceFindKey(key)
unsigned char key;
{
    Rect findRect;
    long size;
    long nLines;
    long line;

    if (!gRefFindStr) {
        gRefFindStr = (Handle)NewHandle(0);
        gRefFindPos = 0;
    }
    line = gRefFindPos;
    key = gKeyMap[key];
    switch (key) {
    case 13:
        SetHandleSize(gRefFindStr, 0);
        break;
    case 3:
        break;
    case 8:
        if ((size = GetHandleSize(gRefFindStr)) != 0)
            SetHandleSize(gRefFindStr, size - 1);
        line = 0;
        break;
    default:
        SetHandleSize(gRefFindStr, 0);
        PtrAndHand(&key, gRefFindStr, 1);
        line = 0;
        break;
    }
    SetPort(gRefWindow);
    findRect = gRefWindow->portRect;
    findRect.top = findRect.bottom - 14;
    findRect.right -= 16;
    InvalRect(&findRect);
    size = GetHandleSize(gRefFindStr);
    if (!size)
        return 0;
    HLock(gRefTE);
    HLock((*gRefTE)->hText);
    HLock(gRefFindStr);
    nLines = (*gRefTE)->nLines;
    for (line = 0; line < nLines; line++)
        if (**gRefFindStr == (*(*gRefTE)->hText)[(*gRefTE)->lineStarts[line]])
            break;
    HUnlock(gRefTE);
    HUnlock((*gRefTE)->hText);
    HUnlock(gRefFindStr);
    if (nLines == line) {
        SysBeep(1);
        line = 0;
    }
    size = line * (*gRefTE)->lineHeight;
    line = GetCtlValue(gRefScroll);
    if ((nLines = line - size) != 0) {
        TEScroll(0, nLines, gRefTE);
        TECalText(gRefTE);
        SetCtlValue(gRefScroll, size);
    }
    return -1;
}

long MemEqual(str0, str1, n2)
char *str0;
char *str1;
long n2;
{
    while (n2--)
        if (*str0++ != *str1++)
            return 0;
    return -1;
}
