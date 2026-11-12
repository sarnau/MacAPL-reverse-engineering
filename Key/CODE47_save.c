/* CODE 47 - saving workspaces: File > Save and File > Save As...
 *
 * MacAPL 2.11 calls this segment through two jump-table entries, but the
 * segment itself is not in the release: it came in the "MacAPL Key" file of
 * a registered copy. This is a NEW implementation, not the lost original.
 * It is written to fit the binary exactly:
 *
 *  - Entry points: JT334 (Save) at segment offset $0000 and JT333 (Save As)
 *    at $0010; entry.s puts a branch at each. Both are called with no
 *    arguments and return an APLError in D0, which is all the Consulair
 *    convention asks of them (gcc also keeps D2-D7/A2-A6, more than needed).
 *  - Globals are reached through A5, at the offsets the rest of MacAPL uses:
 *    gTasks A5-$ED0, gCurTask A5-$ED2, gErrorJustReported A5-$1240.
 *  - The file is exactly what LoadWorkspaceFile/WS_ReadValueTree (CODE 44)
 *    read back: type 'APLw', a 26-byte header whose first word is 6, then the
 *    object graph depth first as {handle, size, block} records, the children
 *    in the order the reader expects them.
 *  - "Save changes?" (CloseWorkspace) ignores the result and tests
 *    gErrorJustReported instead, and so does Quit. So a failed or cancelled
 *    save sets it, and the workspace isn't closed.
 *
 * Choices the reader forces on the writer:
 *  - The control stack ($WSI) and the value stack ($Wos) are written empty.
 *    The reader doesn't recurse into them, so any handles they hold would come
 *    back dangling. A saved workspace therefore loads with no suspended
 *    functions.
 *  - Nested arrays (tNested) are refused with NOT IN THIS VERSION, before the
 *    file is touched: the reader has no tNested case, so their elements would
 *    be lost.
 *  - quad-RL is saved as its variable holds it (the last value assigned), as
 *    the reader reads it back from the variable.
 *
 * The code must be position independent: it is built with -mpcrel, has no
 * static data, and build.sh links it at two addresses to prove that.
 */
#include "MacAPLTypes.h"
#include "MacAPLMacros.h"

/* Built with MACAPL_LAYOUT_CHECK, so extended is the 10-byte SANE type and the
   records have the binary's layout (no floating point is used here). */
_Static_assert(sizeof(struct TaskRecord) == 0x19A, "TaskRecord layout");
_Static_assert(sizeof(SFReply) == 74, "SFReply layout");

/* ---- MacAPL's globals, through A5 */

static char *A5(void)
{
    char *a5;
    __asm__ volatile ("move.l %%a5,%0" : "=r" (a5));
    return a5;
}

#define gCurTaskG           (*(short *)(A5() - 0xED2))
#define gTasksG             ((struct TaskRecord *)(A5() - 0xED0))
#define gErrorJustReportedG (*(unsigned char *)(A5() - 0x1240))
#define Task                (gTasksG[gCurTaskG])

/* The element count, as ValueCount (CODE 5) computes it: the data bytes over
   gElemSize[type]. The writer only counts tokens (1 byte), function parts
   (4-byte handles) and symbol-table entries (8 bytes), so shifts will do
   (the 68000 has no 32-bit divide). */
static long Count(APLValue *p)
{
    long bytes = p->size - 0x10 - (unsigned char)(p->rank << 2);

    switch (p->type) {
    case tTokens: return bytes;
    case tFunction: return bytes >> 2;
    case tSymbolTable: return bytes >> 3;
    default: return 0;
    }
}

/* ---- writing */

typedef struct Writer {
    ParamBlockRec pb;       /* the open file; ioRefNum set */
    Boolean scan;           /* first pass: only look for what can't be saved */
    OSErr err;
} Writer;

static void Put(Writer *w, const void *data, long count)
{
    if (w->scan || w->err != noErr || count == 0)
        return;
    w->pb.ioParam.ioBuffer = (Ptr)data;
    w->pb.ioParam.ioReqCount = count;
    w->pb.ioParam.ioPosMode = fsAtMark;
    w->pb.ioParam.ioPosOffset = 0;
    w->err = PBWriteSync(&w->pb);
}

/* One record: the 4-byte id, the 4-byte size, the data (WS_ReadRecord) */
static void PutRecord(Writer *w, long id, const void *data, long size)
{
    Put(w, &id, 4);
    Put(w, &size, 4);
    Put(w, data, size);
}

static void PutHandle(Writer *w, Handle h)
{
    long size = GetHandleSize(h);
    PutRecord(w, (long)h, *h, size);
}

/* Returns errNone, or errNotInThisVersion for a value the reader can't restore */
static APLError PutValueTree(Writer *w, Handle h)
{
    APLValue *v = (APLValue *)*h;
    unsigned char *tok;
    long count, k;
    APLError err;

    switch (v->type) {
    case tNested:
        return errNotInThisVersion;     /* WS_ReadValueTree has no case for it */
    case tExecStack:
    case tValueStack: {
        /* written empty: the reader would leave the handles inside dangling */
        struct { APLValue hdr; long count; } empty;
        BlockMove(v, &empty.hdr, sizeof(APLValue));
        empty.hdr.size = sizeof empty;
        empty.count = 0;
        PutRecord(w, (long)h, &empty, sizeof empty);
        break;
    }
    default:
        PutHandle(w, h);
    }
    v = (APLValue *)*h;                 /* nothing above moves memory, but be safe */

    /* the name: a C-string handle, whose record id must be the handle itself */
    if (v->name != NULL)
        PutHandle(w, v->name);

    switch (v->type) {
    case tTokens:
        /* each constant is % + its 4-byte handle + %, read back in place */
        count = Count(v);
        tok = VData(v);
        while (count-- > 0) {
            if (*tok == tokConst) {
                Handle c;
                tok++;
                BlockMove(tok, &c, 4);
                if ((err = PutValueTree(w, c)) != errNone)
                    return err;
                v = (APLValue *)*h;
                tok += 5;
                count -= 5;
            } else
                tok++;
        }
        break;

    case tSymbolTable:
        count = Count(v);
        for (k = 0; k < count; k++) {
            SymEntry *e = (SymEntry *)VData((APLValue *)*h) + k;
            if ((err = PutValueTree(w, (Handle)e->value)) != errNone)
                return err;
        }
        break;

    case tFunction:
        if (v->sysId != sidNone)        /* a system function: nothing below it */
            break;
        if ((err = PutValueTree(w, (Handle)((APLFunction *)v)->locals)) != errNone)
            return err;
        v = (APLValue *)*h;
        count = Count(v) - 2;           /* the lines */
        if (count <= 0)
            break;                      /* the reader then skips the header too */
        PutHandle(w, ((APLFunction *)v)->header);
        for (k = 0; k < count; k++) {
            APLValueHandle line = ((APLFunction *)*h)->lines[k];
            if ((err = PutValueTree(w, (Handle)line)) != errNone)
                return err;
        }
        break;

    case tWorkspace:
        if ((err = PutValueTree(w, (Handle)((Workspace *)v)->symbols)) != errNone)
            return err;
        if ((err = PutValueTree(w, (Handle)((Workspace *)*h)->execStack)) != errNone)
            return err;
        if ((err = PutValueTree(w, (Handle)((Workspace *)*h)->valueStack)) != errNone)
            return err;
        break;

    case tPict:
        /* the data is the PicHandle; the reader reads the picture into it */
        PutHandle(w, *(Handle *)VData(v));
        break;
    }
    return errNone;
}

static APLError FileError(OSErr e)
{
    switch (e) {
    case dskFulErr: return errDiskFull;
    case vLckdErr: case wPrErr: return errDiskLocked;
    case fLckdErr: case permErr: return errFileLocked;
    default: return errDiskIO;
    }
}

/* Write the current workspace to (name, vRefNum, version) */
static APLError WriteWorkspace(StringPtr name, short vRefNum, short version)
{
    Writer w;
    short header[13];
    APLError err;
    int k;

    /* first pass: refuse before touching the file */
    w.scan = true;
    w.err = noErr;
    if ((err = PutValueTree(&w, (Handle)Task.wsRoot)) != errNone)
        return err;

    SetCursor(*GetCursor(watchCursor));
    w.scan = false;
    for (k = 0; k < (int)sizeof w.pb; k++)
        ((char *)&w.pb)[k] = 0;
    w.pb.fileParam.ioNamePtr = name;
    w.pb.fileParam.ioVRefNum = vRefNum;
    w.pb.fileParam.ioFVersNum = (SignedByte)version;

    w.err = PBCreateSync(&w.pb);
    if (w.err != noErr && w.err != dupFNErr)
        goto failed;
    w.pb.fileParam.ioFDirIndex = 0;
    if ((w.err = PBGetFInfoSync(&w.pb)) != noErr)
        goto failed;
    w.pb.fileParam.ioFlFndrInfo.fdType = 'APLw';
    w.pb.fileParam.ioFlFndrInfo.fdCreator = 'APLi';      /* MacAPL's signature (BNDL 128) */
    if ((w.err = PBSetFInfoSync(&w.pb)) != noErr)
        goto failed;

    w.pb.ioParam.ioPermssn = fsWrPerm;
    w.pb.ioParam.ioMisc = NULL;
    if ((w.err = PBOpenSync(&w.pb)) != noErr)
        goto failed;
    w.pb.ioParam.ioMisc = 0;            /* SetEOF takes the length here */
    if ((w.err = PBSetEOFSync(&w.pb)) == noErr) {
        for (k = 0; k < 13; k++)
            header[k] = 0;
        header[0] = 6;                  /* the only version the loader accepts */
        Put(&w, header, sizeof header);
        if (w.err == noErr)
            err = PutValueTree(&w, (Handle)Task.wsRoot);
    }
    {
        OSErr closeErr = PBCloseSync(&w.pb);
        if (w.err == noErr)
            w.err = closeErr;
    }
    if (w.err != noErr)
        goto failed;
    w.pb.volumeParam.ioVRefNum = vRefNum;
    w.pb.volumeParam.ioNamePtr = NULL;
    PBFlushVolSync(&w.pb);
    InitCursor();
    return err;

failed:
    InitCursor();
    return FileError(w.err);
}

/* File > Save As... ($0010) */
APLError JT333(void)
{
    SFReply reply;
    Point where;
    APLError err;
    static const unsigned char prompt[] = "\x12Save workspace as:";   /* read-only, so pc-relative */

    where.v = 80;
    where.h = 100;
    SFPutFile(where, prompt, Task.wsName, NULL, &reply);
    if (!reply.good) {
        gErrorJustReportedG = 0xFF;     /* cancelled: Close and Quit must not go on */
        return errNone;
    }
    if ((err = WriteWorkspace(reply.fName, reply.vRefNum, reply.version)) != errNone) {
        gErrorJustReportedG = 0xFF;
        return err;
    }
    /* the reply becomes the workspace's file info, as after a load */
    BlockMove(&reply, &Task.fileInfoValid, sizeof(SFReply));
    SetWTitle(Task.window, reply.fName);
    Task.flags &= ~TF_MODIFIED;
    return errNone;
}

/* File > Save, and Yes in "Save changes?" ($0000). A workspace that has never
   been saved or loaded has file volume 0 (NewWorkspaceTask). */
APLError JT334(void)
{
    APLError err;

    if (Task.fileVRefNum == 0)
        return JT333();
    if ((err = WriteWorkspace(Task.wsName, Task.fileVRefNum, Task.fileVersion)) != errNone) {
        gErrorJustReportedG = 0xFF;
        return err;
    }
    Task.flags &= ~TF_MODIFIED;
    return errNone;
}
