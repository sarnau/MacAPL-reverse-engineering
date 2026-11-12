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
 * The declarations below are only what CODE 24 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef Handle ControlHandle;
typedef char *DialogPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct Point { short v, h; } Point;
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
    char pad0[0x18];
    short lineHeight;                   /* +$18 */
    char pad1[0x3C - 0x1A];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
    char pad2[0x48 - 0x42];
    short crOnly;                       /* +$48 */
    char pad3[0x5E - 0x4A];
    short nLines;                       /* +$5E */
    short lineStarts[16001];            /* +$60 */
} TERec, *TEPtr, **TEHandle;
typedef struct SFReply {
    char good, copy;
    long fType;
    short vRefNum, version;
    unsigned char fName[64];
} SFReply;
typedef struct ParamBlockRec {
    char pad0[0x12];
    char *ioNamePtr;                    /* +$12 */
    short ioVRefNum;                    /* +$16 */
    short ioRefNum;                     /* +$18 */
    char ioVersNum;                     /* +$1A */
    char ioPermssn;                     /* +$1B */
    union { Ptr misc; short dirIndex; } u1;   /* +$1C */
    Ptr ioBuffer;                       /* +$20 */
    long ioReqCount;                    /* +$24 */
    long ioActCount;                    /* +$28 */
    short ioPosMode;                    /* +$2C */
    long ioPosOffset;                   /* +$2E */
    char pad1[0x36 - 0x32];
    long ioFlLgLen;                     /* +$36 */
    char pad2[0x50 - 0x3A];
} ParamBlockRec;
#define ioMisc u1.misc
#define ioFDirIndex u1.dirIndex
typedef struct EventRecord { short what; long message; long when; Point where; short modifiers; } EventRecord;
extern EventRecord gEvent;
extern WindowPtr gRefWindow;
extern ControlHandle gRefScroll;
extern TEHandle gRefTE;
extern Handle gRefFindStr;
extern long gRefFindPos;
extern unsigned char gKeyMap[256];
extern short pbCall();
#define PBClose(pb, a)		pbCall(pb, a, 0xA001)
#define PBGetFInfo(pb, a)	pbCall(pb, a, 0xA00C)
#define PBOpen(pb, a)		pbCall(pb, a, 0xA000)
#define PBRead(pb, a)		pbCall(pb, a, 0xA002)
#define PBSetFPos(pb, a)	pbCall(pb, a, 0xA044)
extern SFGetFile();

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
    pb.ioNamePtr = *refPath;
    len = (char)(**refPath + 1);
    len += (long)*refPath;
    len += len & 1;
    pb.ioVRefNum = *(short *)len;
    pb.ioVersNum = 0;
    pb.ioFDirIndex = 0;
    if (gEvent.modifiers & 0x800) {
        gEvent.modifiers &= ~0x800;
        err = 1;
    } else
        err = PBGetFInfo(&pb, 0);
    if (err) {
        where.v = 80;
        where.h = 80;
        len = 'TEXT';
        waitDlg = (DialogPtr)GetNewDialog(343, 0, -1);
        DrawDialog(waitDlg);
        SFGetFile(&where, 0, 0, 1, &len, 0, &reply);
        DisposeDialog(waitDlg);
        if (!reply.good)
            return 0;
        pb.ioNamePtr = (char *)reply.fName;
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
    len = pb.ioFlLgLen;
    if (len > 32000)
        len = 32000;
    refPath = (Handle)NewHandle(len);
    if (!refPath)
        return 3;
    pb.ioPermssn = 1;
    pb.ioMisc = 0;
    err = PBOpen(&pb, 0);
    if (err)
        return err;
    pb.ioPosMode = 1;
    pb.ioPosOffset = 0;
    err = PBSetFPos(&pb, 0);
    if (err)
        goto done;
    gRefWindow = (WindowPtr)GetNewWindow(327, 0, -1);
    gRefWindow->windowKind = 131;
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
    pb.ioBuffer = *refPath;
    pb.ioReqCount = len;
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
