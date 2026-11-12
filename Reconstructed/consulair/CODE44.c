/* CODE 44 draft */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef char *WindowPtr;
typedef char **TEHandle;
typedef struct Point { short v, h; } Point;
typedef struct SFReply {
    char good, copy;
    long fType;
    short vRefNum, version;
    char fName[64];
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
    char pad1[0x4C - 0x32];
    unsigned long ioFlMdDat;            /* +$4C */
} ParamBlockRec;
#define ioMisc u1.misc
#define ioFDirIndex u1.dirIndex
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    Handle name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    union { long i; extended x; unsigned long len; } v;   /* +$10 */
} APLValue, **APLValueHandle;
typedef struct APLFunction { char hdr[0x14]; APLValueHandle locals; } APLFunction;
typedef struct Workspace { char hdr[0x14]; Handle symbols, execStack, valueStack; } Workspace;
typedef struct APLVector { char hdr[0x14]; long i[6]; } APLVector;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad0[0xA4 - 0x8];
    TEHandle te;                        /* +$A4 */
    long inputMode;                     /* +$A8 */
    long outputMode;                    /* +$AC */
    char pad1[0xD4 - 0xB0];
    SFReply fileInfo;                   /* +$D4 */
    char pad2[0x13E - 0x11E];
    long quadIO;                        /* +$13E */
    extended quadCT;                    /* +$142 */
    long quadPP;                        /* +$14C */
    long quadPW;                        /* +$150 */
    extended quadRL;                    /* +$154 */
    char pad3[0x16A - 0x15E];
    APLValueHandle quadSF;              /* +$16A */
    short pictTop, pictLeft, pictHeight, pictWidth, pict4, pict5;  /* +$16E */
    char pad4[0x182 - 0x17A];
    ExecItem latentItem;                /* +$182 */
    char pad5[0x190 - 0x18E];
    char *lineEnd;                      /* +$190 */
    char *lineCur;                      /* +$194 */
    unsigned noResultDisplay : 1;       /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 */
    unsigned zoomed : 1;                /* bit 5 */
    unsigned init : 1;                  /* bit 4 */
    unsigned flag3 : 1;                 /* bit 3 */
    unsigned linePending : 1;           /* bit 2 */
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern struct ExecItem gCurItem;
extern short pbCall();
#define PBClose(pb, a)		pbCall(pb, a, 0xA001)
#define PBGetFInfo(pb, a)	pbCall(pb, a, 0xA00C)
#define PBOpen(pb, a)		pbCall(pb, a, 0xA000)
#define PBRead(pb, a)		pbCall(pb, a, 0xA002)
#define PBSetFPos(pb, a)	pbCall(pb, a, 0xA044)
extern SFGetFile();
extern void SetWatchCursor();
extern long ValueCount();
extern long ElementPtr();
extern long NewWorkspaceTask();
extern long LookupName();
extern void PutChar();
extern long PutChars();
extern long FormatDateTime();
extern long TokenizeLine();
extern long PushExec();
extern long PeekValue();
extern long NewValue();
extern long PopAndDispose();
extern long PushValue();
extern long DisposeValue();
long LoadWorkspaceFile();
long WS_ReadValueTree();
long QuadLoadCommon();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long MenuOpenWorkspace()
{
    Point where;
    SFReply reply;
    long err;
    long fileType;

    where.h = 60;
    where.v = 80;
    fileType = 'APLw';
    SFGetFile(&where, 0, 0, 1, &fileType, 0, &reply);
    if (!reply.good)
        return 0;
    err = LoadWorkspaceFile(&reply, -1);
    return err;
}

long WS_ReadRecord(pb, idBuf, hOut)
ParamBlockRec *pb;
Ptr idBuf;
Handle *hOut;
{
    long size;
    short osErr;

    if (idBuf)
        pb->ioBuffer = idBuf;
    else
        pb->ioBuffer = (Ptr)&size;
    pb->ioReqCount = 4;
    osErr = PBRead(pb, 0);
    if (osErr)
        return osErr;
    pb->ioBuffer = (Ptr)&size;
    pb->ioReqCount = 4;
    osErr = PBRead(pb, 0);
    if (osErr)
        return osErr;
    *hOut = (Handle)NewHandle(size);
    if (!*hOut)
        return 3;
    HLock(*hOut);
    pb->ioBuffer = **hOut;
    pb->ioReqCount = size;
    osErr = PBRead(pb, 0);
    HUnlock(*hOut);
    return osErr;
}

long WS_ReadValueTree(pb, slot)
ParamBlockRec *pb;
Handle *slot;
{
    short err;
    char *v;
    char *tok;
    long count;
    Handle savedName;
    Handle newName;

    err = WS_ReadRecord(pb, 0, slot);
    HLock(*slot);
    v = **slot;
    if (((APLValue *)v)->name) {
        err = WS_ReadRecord(pb, &savedName, &newName);
        if (err)
            goto done;
        if (savedName != ((APLValue *)v)->name) {
            HUnlock(*slot);
            return 24;
        }
        ((APLValue *)v)->name = newName;
    }
    switch (((APLValue *)v)->type) {
    case 9:
        err = WS_ReadValueTree(pb, &((Workspace *)v)->symbols);
        if (err)
            goto done;
        err = WS_ReadValueTree(pb, &((Workspace *)v)->execStack);
        if (err)
            goto done;
        err = WS_ReadValueTree(pb, &((Workspace *)v)->valueStack);
        break;
    case 8:
        if (((APLValue *)v)->sysId)
            break;
        err = WS_ReadValueTree(pb, &((APLFunction *)v)->locals);
        if (err)
            goto done;
        (*((APLFunction *)v)->locals)->temporary = 0;
        count = ValueCount(*slot) - 2;
        if (!count)
            break;
        ElementPtr(v, &v, 1);
        err = WS_ReadRecord(pb, &savedName, v);
        if (err)
            goto done;
        while (count-- != 0) {
            v += 4;
            err = WS_ReadValueTree(pb, v);
            if (err)
                goto done;
            (**(APLValueHandle *)v)->temporary = 0;
        }
        break;
    case 7:
        count = ValueCount(*slot);
        v = VData((APLValue *)v);
        while (count-- != 0) {
            err = WS_ReadValueTree(pb, v);
            if (err)
                goto done;
            v += 8;
        }
        break;
    case 5:
        count = ValueCount(*slot);
        tok = VData((APLValue *)v);
        while (count-- != 0) {
            if (*tok != 0x25) {
                tok++;
                continue;
            }
            tok++;
            WS_ReadValueTree(pb, tok);
            (**(APLValueHandle *)tok)->temporary = 0;
            tok += 5;
            count -= 5;
        }
        break;
    case 12:
        err = WS_ReadRecord(pb, 0, VData((APLValue *)v));
        if (err)
            goto done;
        break;
    }
done:
    HUnlock(*slot);
    return err;
}

long LoadWorkspaceFile(reply, runLX)
SFReply *reply;
long runLX;
{
    register char *unusedA4;
    StringHandle str;
    char unused[28];
    APLValueHandle v;
    short err;
    ParamBlockRec pb;
    short header[13];
    unsigned char dateText[256];
    unsigned long modDate;

    for (gCurTask = 0; ; gCurTask++) {
        if (gCurTask == 4)
            return 19;
        if (!CurTask.wsRoot)
            break;
    }
    SetWatchCursor();
    pb.ioNamePtr = reply->fName;
    pb.ioVRefNum = reply->vRefNum;
    pb.ioVersNum = reply->version;
    pb.ioFDirIndex = 0;
    err = PBGetFInfo(&pb, 0);
fileError:
    if (err) {
        if (err == -35 || err == -43)
            err = 2;
        else if (err < 0)
            err = 30;
        return err;
    }
    modDate = pb.ioFlMdDat;
    pb.ioPermssn = 1;
    pb.ioMisc = 0;
    err = PBOpen(&pb, 0);
    if (err)
        goto fileError;
    pb.ioPosMode = 1;
    pb.ioPosOffset = 0;
    err = PBSetFPos(&pb, 0);
    if (err)
        goto fileError;
    str = (StringHandle)GetString(331);
    HLock(str);
    err = NewWorkspaceTask(&CurTask.wsRoot, *str);
    HUnlock(str);
    ReleaseResource(str);
    pb.ioBuffer = (Ptr)header;
    pb.ioReqCount = 26;
    err = PBRead(&pb, 0);
    if (err)
        goto fileError;
    if (header[0] != 6)
        return 24;
    err = WS_ReadValueTree(&pb, &CurTask.wsRoot);
    if (err)
        goto fileError;
    err = PBClose(&pb, 0);
    if (err)
        goto fileError;
    SetWTitle(CurTask.window, reply->fName);
    CurTask.fileInfo = *reply;
    CurTask.modified = 0;
    CurTask.init = 0;
    CurTask.linePending = 0;
    CurTask.zoomed = 0;
    CurTask.outputMode = 1;
    CurTask.inputMode = 1;
    SelectWindow(CurTask.window);
    ShowWindow(CurTask.window);
    err = LookupName(0, "\302PW", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadPW = (*v)->v.i;
    err = LookupName(0, "\302RL", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadRL = (*v)->v.i;
    err = LookupName(0, "\302IO", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadIO = (*v)->v.i;
    err = LookupName(0, "\302CT", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadCT = (*v)->v.x;
    err = LookupName(0, "\302PP", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadPP = (*v)->v.i;
    err = LookupName(0, "\302SF", 3, &v, 0, 0);
    if (err)
        return err;
    CurTask.quadSF = v;
    err = LookupName(0, "\302PICT", 5, &v, 0, 0);
    if (err)
        return err;
    CurTask.pictTop = ((APLVector *)*v)->i[0];
    CurTask.pictLeft = ((APLVector *)*v)->i[1];
    CurTask.pictHeight = ((APLVector *)*v)->i[2];
    CurTask.pictWidth = ((APLVector *)*v)->i[3];
    CurTask.pict4 = ((APLVector *)*v)->i[4];
    CurTask.pict5 = ((APLVector *)*v)->i[5];
    str = (StringHandle)GetString(332);
    HLock(str);
    TEInsert(*str + 1, (long)**str, CurTask.te);
    HUnlock(str);
    ReleaseResource(str);
    PutChar(' ');
    FormatDateTime(modDate, dateText);
    PutChars(dateText + 1, (char)dateText[0]);
    PutChar('\r');
    if (!runLX)
        return 0;
    err = LookupName(0, "\302LX", 3, &v, 0, 0);
    if (err)
        return err;
    if (!ValueCount(v))
        return 0;
    err = TokenizeLine(&v);
    if (err)
        return err;
    gCurItem.code = -2;
    gCurItem.handle = v;
    (*v)->temporary = 0;
    HLock(v);
    gCurItem.pos = (*v)->v.len;
    CurTask.lineCur = VData(*v);
    CurTask.lineEnd = CurTask.lineCur + gCurItem.pos - 1;
    gCurItem.a = 0;
    err = PushExec(&gCurItem);
    CurTask.noResultDisplay = 0;
    CurTask.latentItem = gCurItem;
    CurTask.linePending = 1;
    return 0;
}

long SysLOAD(value)
APLValueHandle value;
{
    return QuadLoadCommon(-1);
}

long SysXLOAD(value)
APLValueHandle value;
{
    return QuadLoadCommon(0);
}

long QuadLoadCommon(runLX)
long runLX;
{
    SFReply reply;
    Point where;
    long err;
    long typeList;
    long savedTask;
    APLValueHandle result;
    APLValueHandle name;

    savedTask = gCurTask;
    err = PeekValue(&name, 0);
    if (err)
        return err;
    if (!ValueCount(name)) {
        where.h = 60;
        where.v = 80;
        typeList = 'APLw';
        SFGetFile(&where, 0, 0, 1, &typeList, 0, &reply);
        if (reply.good)
            err = LoadWorkspaceFile(&reply, runLX);
        gCurTask = savedTask;
        if (err)
            return err;
        err = NewValue(&result, 0, 2, 0, 1);
        if (err)
            return err;
        if (reply.good)
            err = 1;
        else
            err = 0;
        (*result)->v.i = err;
        PopAndDispose();
        PushValue(result);
        return 0;
    }
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank != 1)
        return 8;
    if (63 < (*name)->v.len)
        return 9;
    err = NewValue(&result, 0, 2, 0, 1);
    if (err)
        return err;
    reply.vRefNum = 0;
    reply.fName[0] = (*name)->v.len;
    BlockMove(VData(*name), reply.fName + 1, (long)reply.fName[0]);
    err = LoadWorkspaceFile(&reply, runLX);
    gCurTask = savedTask;
    if (err) {
        DisposeValue(result);
        return err;
    }
    (*result)->v.i = 1;
    PopAndDispose();
    PushValue(result);
    return 0;
}
