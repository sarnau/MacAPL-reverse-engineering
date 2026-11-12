/* CODE 47 - saving workspaces: File > Save and File > Save As...
 *
 * MacAPL 2.11 calls this segment through two jump-table entries, but the
 * segment itself is not in the release: it came in the "MacAPL Key" file of
 * a registered copy. This is a NEW implementation, not the lost original.
 * It is written to fit the binary exactly:
 *
 *  - Entry points: JT334 (Save) at segment offset $0000 and JT333 (Save As)
 *    at $0010; CODE47_entry.s puts a branch at each. Both are called with no
 *    arguments and return an APLError in D0, which is all the Consulair
 *    convention asks of them (gcc also keeps D2-D7/A2-A6, more than needed).
 *  - It uses MacAPL's globals like every other segment. Built on its own for
 *    the key file (make key), MACAPL_A5_GLOBALS turns each one into its
 *    offset from A5 (MacAPLGlobals.h), the same offsets the rest of MacAPL
 *    uses: gTasks A5-$ED0, gCurTask A5-$ED2, gErrorJustReported A5-$1240.
 *  - The file is exactly what LoadWorkspaceFile/WS_ReadValueTree (CODE 44)
 *    read back: type 'APLw', a 26-byte header whose first word is 6, then the
 *    object graph depth first as {handle, size, block} records, the children
 *    in the order the reader expects them.
 *  - "Save changes?" (CloseWorkspace) ignores the result and tests
 *    gErrorJustReported instead, and so does Quit. So a failed or cancelled
 *    save sets it, and the workspace isn't closed.
 *
 * The loader (CODE 44, WS_ReadValueTree and LoadWorkspaceFile) is the
 * specification. What it implies for the writer, case by case:
 *  - Children are read at the loader's addresses: a function's locals at
 *    +$14, its header and lines as elements 1, 2, ... (ElementPtr), symbol
 *    table entries every 8 bytes from the data, a workspace's parts at +$14,
 *    +$18, +$1C, a picture's PicHandle at the data.
 *  - The control stack ($WSI) and the value stack ($Wos) are written empty,
 *    as NewValue makes them: the loader takes them as they are but leaves
 *    the task's execDepth and valueDepth at the 0 NewWorkspaceTask set, and
 *    it doesn't follow the handles inside them.
 *  - The quad variables the loader copies into the task record (quad-PW, RL,
 *    IO, CT, PP, PICT, at fixed offsets) are written from the task record,
 *    which is what the session uses. The variable itself can be stale:
 *    quad-RL after a roll, quad-PICT after a float or indexed assignment.
 *  - The empty function the Edit Object dialog defines for a new name (count
 *    0, no locals slot) is left out of the global symbol table: the loader
 *    would read its locals past the end of the block. It holds nothing.
 *  - Refused with NOT IN THIS VERSION, before the file is touched, because
 *    the loader can't restore them: a nested array (no case for it, the
 *    elements would dangle); a function with only its header line (count 2:
 *    the loader skips the header, which the display and DisposeValue then
 *    use); a % in a comment of a function line (the loader takes every % for
 *    a constant and would overwrite the comment); a missing handle where the
 *    loader reads one.
 *
 * Built for the key file, the code must be position independent: it is
 * compiled with -mpcrel, has no static data, and make key links it at two
 * addresses to prove that.
 */
#include "MacAPL.h"

#ifdef MACAPL_A5_GLOBALS
/* The key-file build needs the binary's layouts: extended must be the 10-byte
   SANE type (no floating point is used here), or every task after the first
   would be at the wrong offset. */
#ifndef MACAPL_LAYOUT_CHECK
#error "build CODE 47 for the key file with MACAPL_LAYOUT_CHECK"
#endif
_Static_assert(sizeof(struct TaskRecord) == 0x19A, "TaskRecord layout");
_Static_assert(sizeof(SFReply) == 74, "SFReply layout");
#endif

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

/* The data of a value, at the offset the loader computes: $10 + 4 * rank */
static void *Data(APLValue *p)
{
    return (char *)p + 0x10 + (unsigned char)(p->rank << 2);
}

/* The empty function the Edit Object dialog defines before anything is
   edited: count 0, so its block ends where the locals would be */
static Boolean IsEmptyFunction(APLValue *p)
{
    return p->type == tFunction && p->sysId == sidNone && Count(p) == 0;
}

/* ---- the quad variables LoadWorkspaceFile copies into the task record */

enum { qvNone, qvPW, qvRL, qvIO, qvCT, qvPP, qvPICT };

/* The kind of a global, by its name, as LoadWorkspaceFile looks it up */
static short QuadVarKind(Handle name)
{
    static const unsigned char names[] =      /* length, name; in qv order; $C2 = quad */
        "\3\xC2PW" "\3\xC2RL" "\3\xC2IO" "\3\xC2" "CT" "\3\xC2PP" "\5\xC2PICT";
    const unsigned char *n = names;
    short kind, k;
    long len;

    if (name == NULL)
        return qvNone;
    len = GetHandleSize(name);
    for (kind = qvPW; kind <= qvPICT; kind++, n += n[0] + 1) {
        if (len != n[0])
            continue;
        for (k = 0; k < len && (unsigned char)(*name)[k] == n[k + 1]; k++)
            ;
        if (k == len)
            return kind;
    }
    return qvNone;
}

/* (long) of a SANE extended, rounded to nearest-even as _X2L does (QuadRL_Get),
   without floating point; out of range gives $80000000 */
static long ExtendedToLong(const void *x)
{
    const unsigned char *b = x;
    unsigned short se = (b[0] << 8) | b[1];
    unsigned long hi = ((unsigned long)b[2] << 24) | ((unsigned long)b[3] << 16) | (b[4] << 8) | b[5];
    unsigned long lo = ((unsigned long)b[6] << 24) | ((unsigned long)b[7] << 16) | (b[8] << 8) | b[9];
    short e = (short)(se & 0x7FFF) - 16383;    /* value = hi.lo * 2^(e - 63) */
    unsigned long ip, rest;
    short k;

    if (e < -1)
        return 0;                               /* |x| < 0.5, also zero */
    if (e > 31)
        return (long)0x80000000;                /* also infinities and NaNs */
    k = 63 - e - 32;                            /* hi >> k is the integer part; 0..32 */
    ip = k == 32 ? 0 : hi >> k;
    if (k > 0) {
        rest = k == 32 ? hi : hi & ((1UL << k) - 1);
        /* round: above half, or exactly half and odd */
        if ((rest >> (k - 1)) & 1) {
            if ((rest & ((1UL << (k - 1)) - 1)) != 0 || lo != 0 || (ip & 1))
                ip++;
        }
    }
    if (se & 0x8000)
        return ip > 0x80000000UL ? (long)0x80000000 : -(long)ip;
    return ip > 0x7FFFFFFFUL ? (long)0x80000000 : (long)ip;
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

/* A record's head: the 4-byte id, the 4-byte size; the data follows (WS_ReadRecord) */
static void PutHead(Writer *w, long id, long size)
{
    Put(w, &id, 4);
    Put(w, &size, 4);
}

static void PutRecord(Writer *w, long id, const void *data, long size)
{
    PutHead(w, id, size);
    Put(w, data, size);
}

static void PutHandle(Writer *w, Handle h)
{
    PutRecord(w, (long)h, *h, GetHandleSize(h));
}

/* A quad variable as the task record holds it, in the form LoadWorkspaceFile
   reads: an integer scalar (the long at +$10), quad-CT a float scalar (10
   bytes at +$10), quad-PICT a 6-integer vector (the low words at +$16 ...) */
static void PutQuadVar(Writer *w, Handle h, short kind)
{
    struct { APLValue hdr; long d[7]; } r;
    struct QuadPictSpec *pict = &CurTask.quadPICT;

    BlockMove(*h, &r.hdr, sizeof r.hdr);        /* flags, name, sysId as they are */
    r.hdr.type = tInt;
    r.hdr.rank = 0;
    r.hdr.size = 0x14;
    switch (kind) {
    case qvPW: r.d[0] = CurTask.quadPW; break;
    case qvRL: r.d[0] = ExtendedToLong(&CurTask.quadRL); break;
    case qvIO: r.d[0] = CurTask.quadIO; break;
    case qvPP: r.d[0] = CurTask.quadPP; break;
    case qvCT:
        r.hdr.type = tFloat;
        r.hdr.size = 0x1A;
        BlockMove(&CurTask.quadCT, &r.d[0], 10);
        break;
    case qvPICT:
        r.hdr.rank = 1;
        r.hdr.size = 0x2C;
        r.d[0] = 6;
        r.d[1] = pict->top;
        r.d[2] = pict->left;
        r.d[3] = pict->height;
        r.d[4] = pict->width;
        r.d[5] = pict->unused4;
        r.d[6] = pict->unused5;
        break;
    }
    PutRecord(w, (long)h, &r, r.hdr.size);
}

/* The global symbol table without the empty functions: the loader reads as
   many entries as the size says */
static void PutGlobals(Writer *w, Handle h, long kept)
{
    APLValue *v = (APLValue *)*h;
    long head = 0x10 + (unsigned char)(v->rank << 2), count = Count(v), k;
    SymEntry *e;
    APLValue hdr;

    BlockMove(v, &hdr, sizeof hdr);
    hdr.size = head + kept * 8;
    PutHead(w, (long)h, hdr.size);
    Put(w, &hdr, sizeof hdr);
    Put(w, &kept, 4);                           /* shape[0], the entry count */
    Put(w, (char *)v + 0x14, head - 0x14);      /* (further shape words, if any) */
    for (k = 0; k < count; k++) {
        e = (SymEntry *)Data((APLValue *)*h) + k;
        if (!IsEmptyFunction(*e->value))
            Put(w, e, 8);
    }
}

enum { rValue, rGlobals, rGlobal };     /* where a value is: anywhere, the global table, in it */

/* Write the value at h and, after it, what WS_ReadValueTree reads after it.
   Returns errNone, or errNotInThisVersion for what the loader can't restore. */
static APLError PutValueTree(Writer *w, Handle h, short role)
{
    APLValue *v;
    unsigned char *tok;
    Handle part, *elem;
    long count, k, kept;
    short kind = qvNone;
    Boolean inComment;
    APLError err;

    if (h == NULL)
        return errNotInThisVersion;     /* the loader would read through it */
    v = (APLValue *)*h;
    if (role == rGlobal)
        kind = QuadVarKind(v->name);

    /* the value itself */
    switch (v->type) {
    case tNested:
        return errNotInThisVersion;     /* WS_ReadValueTree has no case for it */
    case tExecStack:
    case tValueStack: {
        /* empty, as NewValue makes it: rank 1, shape 0 */
        APLValue hdr;
        long shape = 0;
        BlockMove(v, &hdr, sizeof hdr);
        hdr.rank = 1;
        hdr.size = 0x14;
        PutHead(w, (long)h, 0x14);
        Put(w, &hdr, sizeof hdr);
        Put(w, &shape, 4);
        break;
    }
    case tSymbolTable:
        if (role == rGlobals) {
            count = Count(v);
            for (k = kept = 0; k < count; k++) {
                SymEntry *e = (SymEntry *)Data(v) + k;
                if (e->value == NULL)
                    return errNotInThisVersion;
                if (!IsEmptyFunction(*e->value))
                    kept++;
            }
            PutGlobals(w, h, kept);
            break;
        }
        PutHandle(w, h);
        break;
    default:
        if (kind != qvNone)
            PutQuadVar(w, h, kind);
        else
            PutHandle(w, h);
    }
    v = (APLValue *)*h;                 /* nothing above moves memory, but be safe */

    /* the name: a plain handle, whose record id must be the handle itself */
    if (v->name != NULL)
        PutHandle(w, v->name);
    if (kind != qvNone)
        return errNone;                 /* written as a number or numbers: no children */

    /* the children, in the loader's order */
    switch (v->type) {
    case tTokens:
        /* each constant is % + its 4-byte handle + %, read back in place. The
           loader takes every % for one, so a % must not occur anywhere else;
           the tokenizer copies comments (lamp ... lamp) as they are */
        count = Count(v);
        inComment = false;
        for (k = 0; k < count; ) {
            tok = (unsigned char *)Data((APLValue *)*h) + k;
            if (inComment) {
                if (*tok == tokConst)
                    return errNotInThisVersion;
                if (*tok == tokComment)
                    inComment = false;
                k++;
            } else if (*tok == tokComment) {
                inComment = true;
                k++;
            } else if (*tok == tokConst) {
                if (k + 5 >= count || tok[5] != tokConst)
                    return errNotInThisVersion;
                BlockMove(tok + 1, &part, 4);
                if ((err = PutValueTree(w, part, rValue)) != errNone)
                    return err;
                k += 6;
            } else
                k++;
        }
        break;

    case tSymbolTable:
        count = Count(v);
        for (k = 0; k < count; k++) {
            SymEntry *e = (SymEntry *)Data((APLValue *)*h) + k;
            if (role == rGlobals && IsEmptyFunction(*e->value))
                continue;               /* left out of the table above */
            if ((err = PutValueTree(w, (Handle)e->value, role == rGlobals ? rGlobal : rValue)) != errNone)
                return err;
        }
        break;

    case tFunction:
        if (v->sysId != sidNone)        /* a system function: nothing below it */
            break;
        /* count 0 (an empty function outside the global table), 1, or 2
           (only the header line): see above */
        count = Count(v);
        if (count < 3)
            return errNotInThisVersion;
        if ((err = PutValueTree(w, *(Handle *)((char *)v + 0x14), rValue)) != errNone)
            return err;                 /* the locals, at +$14 */
        elem = (Handle *)Data((APLValue *)*h);
        if (elem[1] == NULL)
            return errNotInThisVersion;
        PutHandle(w, elem[1]);          /* the header: a plain handle */
        for (k = 2; k < count; k++) {
            elem = (Handle *)Data((APLValue *)*h);
            if ((err = PutValueTree(w, elem[k], rValue)) != errNone)
                return err;
        }
        break;

    case tWorkspace:
        if ((err = PutValueTree(w, *(Handle *)((char *)v + 0x14), rGlobals)) != errNone)
            return err;
        if ((err = PutValueTree(w, *(Handle *)(*h + 0x18), rValue)) != errNone)
            return err;
        if ((err = PutValueTree(w, *(Handle *)(*h + 0x1C), rValue)) != errNone)
            return err;
        break;

    case tPict:
        /* the data is the PicHandle; the reader reads the picture into it */
        part = *(Handle *)Data(v);
        if (part == NULL)
            return errNotInThisVersion;
        PutHandle(w, part);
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
    if ((err = PutValueTree(&w, (Handle)CurTask.wsRoot, rValue)) != errNone)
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
            err = PutValueTree(&w, (Handle)CurTask.wsRoot, rValue);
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
    SFPutFile(where, prompt, CurTask.wsName, NULL, &reply);
    if (!reply.good) {
        gErrorJustReported = 0xFF;     /* cancelled: Close and Quit must not go on */
        return errNone;
    }
    if ((err = WriteWorkspace(reply.fName, reply.vRefNum, reply.version)) != errNone) {
        gErrorJustReported = 0xFF;
        return err;
    }
    /* the reply becomes the workspace's file info, as after a load */
    BlockMove(&reply, &CurTask.fileInfoValid, sizeof(SFReply));
    SetWTitle(CurTask.window, reply.fName);
    CurTask.flags &= ~TF_MODIFIED;
    return errNone;
}

/* File > Save, and Yes in "Save changes?" ($0000). A workspace that has never
   been saved or loaded has file volume 0 (NewWorkspaceTask). */
APLError JT334(void)
{
    APLError err;

    if (CurTask.fileVRefNum == 0)
        return JT333();
    if ((err = WriteWorkspace(CurTask.wsName, CurTask.fileVRefNum, CurTask.fileVersion)) != errNone) {
        gErrorJustReported = 0xFF;
        return err;
    }
    CurTask.flags &= ~TF_MODIFIED;
    return errNone;
}
