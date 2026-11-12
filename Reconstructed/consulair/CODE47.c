/* CODE 47 (saving workspaces: File > Save and File > Save As...) in the Consulair Mac C
 * 5.02 dialect of the other files here.
 *
 * This is a NEW saver, not a recovered original. MacAPL 2.11's release has no CODE 47:
 * the segment came in the "MacAPL Key" file of a registered copy, and is lost. The
 * behaviour is that of src/CODE47_save.c (the gcc saver of `make key`, see
 * notes/CODE47.md); this file writes the same bytes for the same workspace. It is written
 * the way the rest of consulair/ is (K&R C, MacAPL.h, the PBDefs.h File Manager calls
 * through pbCall, Toolbox traps, library glue called as C), so that the rebuilt MacAPL,
 * linked with Consulair's linker, can save workspaces.
 *
 * What comes from MacAPL's binary (and nothing else here does):
 *  - two entry points, at segment offsets $0000 and $0010: JT334 (File item 4, Save,
 *    also Yes in "Save changes?", CODE 6) and JT333 (File item 5, Save As...). CODE 4
 *    calls them with no arguments and takes the result in D0 as an error code. So JT334
 *    is a 16-byte wrapper (link, move.l a6,-4(a6), the call, unlk, rts) and JT333
 *    follows it at $10;
 *  - CODE 6's CloseWorkspace (and Quit) test gErrorJustReported, not the result, after
 *    JT334, so a failed or cancelled save sets it;
 *  - MacAPL's jump table has entries for ReturnZero (CODE 2 $0020) and SFPutFile (CODE 9
 *    $0068) that nothing in MacAPL uses. The linker makes an entry only for a symbol a
 *    module of another segment refers to, so the original CODE 47 referred to both.
 *    SFPutFile is the Save As dialog here; how the original used ReturnZero is not known
 *    (it is not a usable dlgHook), so here it gives the result of a cancelled Save As;
 *  - the file format, which is what CODE 44's LoadWorkspaceFile and WS_ReadValueTree
 *    read back (Extracted/MacAPL/workspace-format.md): type 'APLw', creator 'APLi'
 *    (BNDL 128), a 26-byte header whose first word is 6, then the object graph depth
 *    first as {handle, size, block} records, each value followed by its name and its
 *    children in the reader's order.
 * The rules the loader imposes (all from src/CODE47_save.c, which explains each):
 *  - the control stack ($WSI) and value stack ($Wos) are written empty, as NewValue
 *    makes them (rank 1, shape 0);
 *  - quad-PW, RL, IO, CT, PP and PICT are written from the task record, which is what
 *    LoadWorkspaceFile copies them back into (the variable can be stale); quad-RL goes
 *    through _X2L as QuadRL_Get (CODE 23) converts it. _X2L truncates (FTINTX) where
 *    the gcc saver rounds, but quad-RL only ever holds integers (QuadRL_Set, the
 *    16807 of a new workspace, randomx), so the two write the same bytes;
 *  - the empty function the Edit Object dialog defines (count 0) is left out of the
 *    global symbol table;
 *  - refused with NOT IN THIS VERSION (17) before the file is touched: a nested array,
 *    a function with only its header line, a % inside a comment of a function line, a
 *    missing handle where the loader reads one;
 *  - File Manager errors become DISK FULL (29), DISK LOCKED (27), FILE LOCKED (28) or
 *    DISK I/O ERROR (30).
 * The helpers' names start with Sv. Nothing outside this segment calls them, so they get
 * no jump-table entries; the only externals are ones other segments already use (the
 * globals, pbCall, _X2L, SetWatchCursor) and the two above, so the jump table should
 * keep MacAPL's 335 entries.
 */
#include "MacAPL.h"

/* the open file and the state of a pass over the graph */
typedef struct SvWriter {
    ParamBlockRec pb;                   /* ioRefNum set once the file is open */
    short scan;                         /* first pass: only look for what can't be saved */
    short err;                          /* the first File Manager error */
} SvWriter;

extern long SvSave();
extern long SvWriteWorkspace();
extern long SvPutTree();

/* File > Save, and Yes in "Save changes?" ($0000): 16 bytes, so that JT333 is at $0010 */
long JT334()
{
    return SvSave();
}

/* File > Save As... ($0010) */
long JT333()
{
    SFReply reply;
    Point where;
    long err;

    where.v = 80;
    where.h = 100;
    SFPutFile(&where, "\022Save workspace as:", CurTask.fileInfo.fName, 0L, &reply);
    if (!reply.good) {
        gErrorJustReported = -1;        /* cancelled: Close and Quit must not go on */
        return ReturnZero(0L);
    }
    err = SvWriteWorkspace(reply.fName, (long)reply.vRefNum, (long)reply.version);
    if (err) {
        gErrorJustReported = -1;
        return err;
    }
    /* the reply becomes the workspace's file, as after a load */
    CurTask.fileInfo = reply;
    SetWTitle(CurTask.window, reply.fName);
    CurTask.modified = 0;
    return 0;
}

/* A workspace never saved or loaded has file volume 0 (NewWorkspaceTask) */
long SvSave()
{
    long err;

    if (CurTask.fileInfo.vRefNum == 0)
        return JT333();
    err = SvWriteWorkspace(CurTask.fileInfo.fName, (long)CurTask.fileInfo.vRefNum,
                           (long)CurTask.fileInfo.version);
    if (err) {
        gErrorJustReported = -1;
        return err;
    }
    CurTask.modified = 0;
    return 0;
}

/* The element count of the values the writer walks, as ValueCount (CODE 5) gives it:
 * tokens 1 byte, function parts 4 (handles), symbol-table entries 8 */
long SvCount(p)
APLValue *p;
{
    long bytes;

    bytes = p->size - 0x10 - (unsigned char)(p->rank << 2);
    switch (p->type) {
    case 5:
        return bytes;
    case 8:
        return bytes >> 2;
    case 7:
        return bytes >> 3;
    }
    return 0;
}

/* The empty function the Edit Object dialog defines before anything is typed: count 0,
 * so its block ends where the locals would be */
long SvIsEmptyFn(p)
APLValue *p;
{
    if (p->type == 8 && p->sysId == 0 && SvCount(p) == 0)
        return 1;
    return 0;
}

/* name handle == the len bytes at s */
long SvSameName(name, s, len)
Handle name;
char *s;
long len;
{
    char *p;

    if (GetHandleSize(name) != len)
        return 0;
    p = *name;
    while (len-- != 0)
        if (*p++ != *s++)
            return 0;
    return 1;
}

/* Which of the quad variables LoadWorkspaceFile copies into the task record a global
 * is, by its name: 1 PW, 2 RL, 3 IO, 4 CT, 5 PP, 6 PICT, 0 none */
long SvQuadKind(name)
Handle name;
{
    if (!name)
        return 0;
    if (SvSameName(name, "\302PW", 3L))
        return 1;
    if (SvSameName(name, "\302RL", 3L))
        return 2;
    if (SvSameName(name, "\302IO", 3L))
        return 3;
    if (SvSameName(name, "\302CT", 3L))
        return 4;
    if (SvSameName(name, "\302PP", 3L))
        return 5;
    if (SvSameName(name, "\302PICT", 5L))
        return 6;
    return 0;
}

/* ---- writing */

long SvPut(w, data, count)
SvWriter *w;
char *data;
long count;
{
    if (w->scan || w->err || count <= 0)
        return 0;
    w->pb.ParamUnion.ioParam.ioBuffer = data;
    w->pb.ParamUnion.ioParam.ioReqCount = count;
    w->pb.ParamUnion.ioParam.ioPosMode = 0;            /* fsAtMark */
    w->pb.ParamUnion.ioParam.ioPosOffset = 0;
    w->err = PBWrite(&w->pb, 0);
    return 0;
}

/* A record's head: the 4-byte id (the handle), the 4-byte size; the data follows
 * (WS_ReadRecord) */
long SvPutHead(w, id, size)
SvWriter *w;
long id;
long size;
{
    long head[2];

    head[0] = id;
    head[1] = size;
    SvPut(w, (char *)head, 8L);
    return 0;
}

long SvPutRecord(w, id, data, size)
SvWriter *w;
long id;
char *data;
long size;
{
    SvPutHead(w, id, size);
    SvPut(w, data, size);
    return 0;
}

long SvPutHandle(w, h)
SvWriter *w;
Handle h;
{
    SvPutRecord(w, (long)h, *h, GetHandleSize(h));
    return 0;
}

/* A quad variable as the task record holds it, in the form LoadWorkspaceFile reads: an
 * integer scalar (the long at +$10), quad-CT a float scalar (10 bytes at +$10),
 * quad-PICT a 6-integer vector (the low words at +$16 ...). The flags, name and sysId
 * are the variable's own. */
long SvPutQuad(w, h, kind)
SvWriter *w;
APLValueHandle h;
long kind;
{
    long r[11];
    APLValue *p;
    long rl;
    extended rlX;

    p = (APLValue *)r;
    BlockMove((Ptr)*h, (Ptr)r, 16L);
    p->type = 2;
    p->rank = 0;
    p->size = 0x14;
    switch (kind) {
    case 1:
        r[4] = CurTask.quadPW;
        break;
    case 2:
        rlX = CurTask.quadRL;
        rl = rlX;
        r[4] = rl;
        break;
    case 3:
        r[4] = CurTask.quadIO;
        break;
    case 5:
        r[4] = CurTask.quadPP;
        break;
    case 4:
        p->type = 3;
        p->size = 0x1A;
        BlockMove((Ptr)&CurTask.quadCT, (Ptr)&r[4], 10L);
        break;
    case 6:
        p->rank = 1;
        p->size = 0x2C;
        r[4] = 6;
        r[5] = CurTask.quadPICT.top;
        r[6] = CurTask.quadPICT.left;
        r[7] = CurTask.quadPICT.height;
        r[8] = CurTask.quadPICT.width;
        r[9] = CurTask.quadPICT.unused4;
        r[10] = CurTask.quadPICT.unused5;
        break;
    }
    SvPutRecord(w, (long)h, (char *)r, p->size);
    return 0;
}

/* The global symbol table without the empty functions: the loader reads as many
 * entries as the size says */
long SvPutGlobals(w, h, kept)
SvWriter *w;
APLValueHandle h;
long kept;
{
    APLValue *v;
    long head, count, k;
    long hdr[5];
    SymEntry *e;

    v = *h;
    head = 0x10 + (unsigned char)(v->rank << 2);
    count = SvCount(v);
    BlockMove((Ptr)v, (Ptr)hdr, 16L);
    ((APLValue *)hdr)->size = head + (kept << 3);
    hdr[4] = kept;                                      /* shape[0], the entry count */
    SvPutHead(w, (long)h, ((APLValue *)hdr)->size);
    SvPut(w, (char *)hdr, 0x14L);
    SvPut(w, (char *)*h + 0x14, head - 0x14);           /* further shape words, if any */
    for (k = 0; k < count; k++) {
        e = (SymEntry *)(VData(*h) + (k << 3));
        if (!SvIsEmptyFn(*e->value))
            SvPut(w, (char *)e, 8L);
    }
    return 0;
}

/* Write the value at h and, after it, what WS_ReadValueTree reads after it. role: 0 a
 * value anywhere, 1 the global symbol table, 2 an entry of it. Returns 0, or 17 (NOT IN
 * THIS VERSION) for what the loader can't restore. */
long SvPutTree(w, h, role)
SvWriter *w;
APLValueHandle h;
long role;
{
    APLValue *v;
    unsigned char *tok;
    APLValueHandle part;
    SymEntry *e;
    long count, k, kept, kind, inComment, err;
    long hdr[5];

    if (!h)
        return 17;                      /* the loader would read through it */
    v = *h;
    kind = 0;
    if (role == 2)
        kind = SvQuadKind(v->name);

    /* the value itself */
    switch (v->type) {
    case 6:
        return 17;                      /* WS_ReadValueTree has no case for a nested array */
    case 10:
    case 11:
        /* the stacks: empty, as NewValue makes them, rank 1, shape 0 */
        BlockMove((Ptr)v, (Ptr)hdr, 16L);
        ((APLValue *)hdr)->rank = 1;
        ((APLValue *)hdr)->size = 0x14;
        hdr[4] = 0;
        SvPutRecord(w, (long)h, (char *)hdr, 0x14L);
        break;
    case 7:
        if (role == 1) {
            count = SvCount(v);
            kept = 0;
            for (k = 0; k < count; k++) {
                e = (SymEntry *)(VData(v) + (k << 3));
                if (!e->value)
                    return 17;
                if (!SvIsEmptyFn(*e->value))
                    kept++;
            }
            SvPutGlobals(w, h, kept);
            break;
        }
        SvPutHandle(w, (Handle)h);
        break;
    default:
        if (kind)
            SvPutQuad(w, h, kind);
        else
            SvPutHandle(w, (Handle)h);
    }
    v = *h;

    /* the name: a plain handle, whose record id must be the handle itself */
    if (v->name)
        SvPutHandle(w, v->name);
    if (kind)
        return 0;                       /* written as a number or numbers: no children */

    /* the children, in the loader's order */
    switch (v->type) {
    case 5:
        /* each constant is % + its 4-byte handle + %, read back in place. The loader
         * takes every % for one, so a % must not occur anywhere else; the tokenizer
         * copies comments (lamp ... lamp) as they are */
        count = SvCount(v);
        inComment = 0;
        for (k = 0; k < count; ) {
            tok = UVData(*h) + k;
            if (inComment) {
                if (*tok == 37)
                    return 17;
                if (*tok == 199)
                    inComment = 0;
                k++;
            } else if (*tok == 199) {
                inComment = 1;
                k++;
            } else if (*tok == 37) {
                if (k + 5 >= count || tok[5] != 37)
                    return 17;
                BlockMove((Ptr)(tok + 1), (Ptr)&part, 4L);
                err = SvPutTree(w, part, 0L);
                if (err)
                    return err;
                k += 6;
            } else
                k++;
        }
        break;
    case 7:
        count = SvCount(v);
        for (k = 0; k < count; k++) {
            e = (SymEntry *)(VData(*h) + (k << 3));
            if (role == 1 && SvIsEmptyFn(*e->value))
                continue;               /* left out of the table above */
            err = SvPutTree(w, e->value, role == 1 ? 2L : 0L);
            if (err)
                return err;
        }
        break;
    case 8:
        if (v->sysId)                   /* a system function: nothing below it */
            break;
        /* count 0 (an empty function outside the global table), 1, or 2 (only the
         * header line): refused */
        count = SvCount(v);
        if (count < 3)
            return 17;
        err = SvPutTree(w, ((APLFunction *)v)->locals, 0L);
        if (err)
            return err;                 /* the locals, at +$14 */
        part = *(APLValueHandle *)(VData(*h) + 4);
        if (!part)
            return 17;
        SvPutHandle(w, (Handle)part);   /* the header: a plain handle */
        for (k = 2; k < count; k++) {
            err = SvPutTree(w, *(APLValueHandle *)(VData(*h) + (k << 2)), 0L);
            if (err)
                return err;
        }
        break;
    case 9:
        err = SvPutTree(w, ((Workspace *)v)->symbols, 1L);
        if (err)
            return err;
        err = SvPutTree(w, ((Workspace *)*h)->execStack, 0L);
        if (err)
            return err;
        err = SvPutTree(w, ((Workspace *)*h)->valueStack, 0L);
        if (err)
            return err;
        break;
    case 12:
        /* the data is the PicHandle; the reader reads the picture into it */
        part = *(APLValueHandle *)VData(v);
        if (!part)
            return 17;
        SvPutHandle(w, (Handle)part);
        break;
    }
    return 0;
}

long SvFileError(e)
long e;
{
    switch ((short)e) {
    case -34:                           /* dskFulErr */
        return 29;
    case -46:                           /* vLckdErr */
    case -44:                           /* wPrErr */
        return 27;
    case -45:                           /* fLckdErr */
    case -54:                           /* permErr */
        return 28;
    }
    return 30;
}

/* Write the current workspace to the file (name, vRefNum, version) */
long SvWriteWorkspace(name, vRefNum, version)
char *name;
long vRefNum;
long version;
{
    SvWriter w;
    short header[13];
    long err, k;
    short closeErr;

    /* first pass: refuse before touching the file */
    w.scan = 1;
    w.err = 0;
    err = SvPutTree(&w, CurTask.wsRoot, 0L);
    if (err)
        return err;

    SetWatchCursor();
    w.scan = 0;
    for (k = 0; k < sizeof(ParamBlockRec); k++)
        ((char *)&w.pb)[k] = 0;
    w.pb.ioNamePtr = (StringPtr)name;
    w.pb.ioVRefNum = vRefNum;
    w.pb.ParamUnion.fileParam.ioFVersNum = version;
    w.err = PBCreate(&w.pb, 0);
    if (w.err && w.err != -48)          /* dupFNErr: the file is there */
        goto saveFailed;
    w.pb.ParamUnion.fileParam.ioFDirIndex = 0;
    w.err = PBGetFInfo(&w.pb, 0);
    if (w.err)
        goto saveFailed;
    w.pb.ParamUnion.fileParam.ioFlFndrInfo.fdType = 'APLw';
    w.pb.ParamUnion.fileParam.ioFlFndrInfo.fdCreator = 'APLi';    /* MacAPL (BNDL 128) */
    w.err = PBSetFInfo(&w.pb, 0);
    if (w.err)
        goto saveFailed;

    w.pb.ParamUnion.ioParam.ioPermssn = 2;              /* fsWrPerm */
    w.pb.ParamUnion.ioParam.ioMisc = 0;
    w.err = PBOpen(&w.pb, 0);
    if (w.err)
        goto saveFailed;
    w.pb.ParamUnion.ioParam.ioMisc = 0;                 /* SetEOF takes the length here */
    w.err = PBSetEOF(&w.pb, 0);
    if (!w.err) {
        for (k = 0; k < 13; k++)
            header[k] = 0;
        header[0] = 6;                  /* the only version the loader accepts */
        SvPut(&w, (char *)header, 26L);
        if (!w.err)
            err = SvPutTree(&w, CurTask.wsRoot, 0L);
    }
    closeErr = PBClose(&w.pb, 0);
    if (!w.err)
        w.err = closeErr;
    if (w.err)
        goto saveFailed;
    w.pb.ioVRefNum = vRefNum;
    w.pb.ioNamePtr = 0;
    PBFlshVol(&w.pb, 0);
    InitCursor();
    return err;

saveFailed:
    InitCursor();
    return SvFileError((long)w.err);
}
