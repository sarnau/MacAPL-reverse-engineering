/* CODE 44 - the workspace loader: File > Open, quad-LOAD and quad-XLOAD.
 *
 * A workspace file ('APLw') is a 26-byte header (first word: version 6)
 * followed by the object graph, depth first, as {old handle, size, block}
 * records. Each value's children (its name, the constants of a tokenized
 * line, symbol-table entries, function parts) follow it, and the reader puts
 * the new handles where the old ones were. The writer was in CODE 47, which
 * is missing.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Names of the system variables read back after a load (APL font, $C2 = quad) */
static char kQuadPW[]   = "\xC2" "PW";
static char kQuadRL[]   = "\xC2" "RL";
static char kQuadIO[]   = "\xC2" "IO";
static char kQuadCT[]   = "\xC2" "CT";
static char kQuadPP[]   = "\xC2" "PP";
static char kQuadSF[]   = "\xC2" "SF";
static char kQuadPICT[] = "\xC2" "PICT";
static char kQuadLX[]   = "\xC2" "LX";

/* File > Open: ask for a workspace and load it, running its quad-LX. ($2C0000) */
APLError MenuOpenWorkspace(void)
{
    SFReply reply;
    Point where;
    SFTypeList fileType;
    APLError err;

    where.h = 60;
    where.v = 80;
    fileType[0] = 'APLw';
    SFGetFile(where, NULL, NULL, 1, fileType, NULL, &reply);
    if (!reply.good)
        return errNone;
    err = LoadWorkspaceFile(&reply, -1);
    return err;
}

/* Read one record {id, size, data}: the 4-byte id into idBuf (into a scratch
   long when idBuf is 0), then the data into a new handle at *hOut.
   Returns the File Manager error as it is (negative), or errWSFull. ($2C005E) */
APLError WS_ReadRecord(ParamBlockRec *pb, unsigned char *idBuf, Handle *hOut)
{
    long size;
    OSErr osErr;

    if (idBuf != NULL)
        pb->ioParam.ioBuffer = (Ptr)idBuf;
    else
        pb->ioParam.ioBuffer = (Ptr)&size;
    pb->ioParam.ioReqCount = 4;
    if ((osErr = PBReadSync(pb)) != noErr)
        return osErr;

    pb->ioParam.ioBuffer = (Ptr)&size;
    pb->ioParam.ioReqCount = 4;
    if ((osErr = PBReadSync(pb)) != noErr)
        return osErr;

    *hOut = NewHandle(size);
    if (*hOut == NULL)
        return errWSFull;
    HLock(*hOut);
    pb->ioParam.ioBuffer = **hOut;
    pb->ioParam.ioReqCount = size;
    osErr = PBReadSync(pb);
    HUnlock(*hOut);
    return osErr;
}

/* Read one value into the slot *slot, then its children, replacing the saved
   handles inside it by the new ones. ($2C0158) */
APLError WS_ReadValueTree(ParamBlockRec *pb, Handle *slot)
{
    APLValue *v;
    TokenByte *tok;
    void *part;
    long count;
    Handle savedName, newName;
    short err;

    /* BUG: this read's error is not tested; the handle is locked and
       dereferenced anyway */
    err = WS_ReadRecord(pb, NULL, slot);
    HLock(*slot);
    v = (APLValue *)**slot;

    /* The name record's id is the saved name handle, which must match */
    if (v->name != NULL) {
        err = WS_ReadRecord(pb, (unsigned char *)&savedName, &newName);
        if (err != 0)
            goto done;
        if (savedName != v->name) {
            HUnlock(*slot);
            return errBadFileFormat;
        }
        v->name = newName;
    }

    /* BUG: no tNested case: a nested array's elements keep the saving
       session's handle values (dangling) */
    switch (v->type) {
    case tTokens:
        /* each constant is %handle% in the line */
        count = ValueCount((APLValueHandle)*slot);
        tok = VData(v);
        while (count-- != 0) {
            if (*tok == tokConst) {
                tok++;
                /* BUG: the error of the constant's read is ignored */
                WS_ReadValueTree(pb, (Handle *)tok);
                (**(APLValueHandle *)tok)->flags &= ~vfTemporary;
                tok += 5;
                count -= 5;
            } else
                tok++;
        }
        break;

    case tSymbolTable:
        count = ValueCount((APLValueHandle)*slot);
        part = VData(v);
        while (count-- != 0) {
            if ((err = WS_ReadValueTree(pb, part)) != 0)
                break;
            part = (struct SymEntry *)part + 1;
        }
        break;

    case tFunction:
        if (v->sysId != sidNone)
            break;
        if ((err = WS_ReadValueTree(pb, (Handle *)&((APLFunction *)v)->locals)) != 0)
            break;
        (*((APLFunction *)v)->locals)->hdr.flags &= ~vfTemporary;
        count = ValueCount((APLValueHandle)*slot) - 2;
        if (count == 0)
            break;
        /* the header is a plain handle (its id is read and dropped), then the lines */
        ElementPtr(v, &part, 1);
        if ((err = WS_ReadRecord(pb, (unsigned char *)&savedName, part)) != 0)
            break;
        while (count-- != 0) {
            part = (Handle *)part + 1;
            if ((err = WS_ReadValueTree(pb, part)) != 0)
                break;
            (**(APLValueHandle *)part)->flags &= ~vfTemporary;
        }
        break;

    case tWorkspace:
        if ((err = WS_ReadValueTree(pb, (Handle *)&((Workspace *)v)->symbols)) != 0)
            break;
        if ((err = WS_ReadValueTree(pb, (Handle *)&((Workspace *)v)->execStack)) != 0)
            break;
        err = WS_ReadValueTree(pb, (Handle *)&((Workspace *)v)->valueStack);
        break;

    case tPict:
        /* the picture's data is its PicHandle */
        err = WS_ReadRecord(pb, NULL, VData(v));
        break;
    }
done:
    HUnlock(*slot);
    return err;
}

/* Load the workspace file described by reply into a free task slot;
   runLX non-zero runs its quad-LX. ($2C0484) */
APLError LoadWorkspaceFile(SFReply *reply, long runLX)
{
    ParamBlockRec pb;
    short header[13];
    unsigned long modDate;
    Str255 dateText;
    StringHandle str;
    APLValueHandle v;
    short err;

    for (gCurTask = 0; ; gCurTask++) {
        if (gCurTask == 4)
            return errTooManyWorkspaces;
        if (CurTask.wsRoot == NULL)
            break;
    }
    SetWatchCursor();

    pb.ioParam.ioNamePtr = reply->fName;
    pb.ioParam.ioVRefNum = reply->vRefNum;
    pb.ioParam.ioVersNum = (SignedByte)reply->version;     /* low byte of the version word */
    pb.fileParam.ioFDirIndex = 0;
    if ((err = PBGetFInfoSync(&pb)) != noErr)
        goto fileError;
    modDate = pb.fileParam.ioFlMdDat;

    pb.ioParam.ioPermssn = fsRdPerm;
    pb.ioParam.ioMisc = NULL;
    if ((err = PBOpenSync(&pb)) != noErr)
        goto fileError;

    /* BUG: from here on, every error returns without closing the file, and
       leaves the half-built workspace in its slot */
    pb.ioParam.ioPosMode = fsFromStart;
    pb.ioParam.ioPosOffset = 0;
    if ((err = PBSetFPosSync(&pb)) != noErr)
        goto fileError;

    str = GetString(331);
    HLock((Handle)str);
    /* BUG: the result is overwritten by the header read without being checked */
    err = NewWorkspaceTask(&CurTask.wsRoot, *str);
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);

    pb.ioParam.ioBuffer = (Ptr)header;
    pb.ioParam.ioReqCount = 26;
    if ((err = PBReadSync(&pb)) != noErr)
        goto fileError;
    if (header[0] != 6)
        return errBadFileFormat;

    /* BUG (new): the workspace value NewWorkspaceTask just made is not freed;
       the loaded one replaces it in wsRoot ($2C0658) */
    if ((err = WS_ReadValueTree(&pb, (Handle *)&CurTask.wsRoot)) != noErr)
        goto fileError;
    if ((err = PBCloseSync(&pb)) != noErr)
        goto fileError;

    SetWTitle(CurTask.window, reply->fName);
    BlockMove(reply, &CurTask.fileInfoValid, sizeof(SFReply));   /* the reply becomes the file info */
    CurTask.flags &= ~TF_MODIFIED;
    CurTask.flags &= ~TF_INIT;
    CurTask.flags &= ~TF_LINE_PENDING;
    CurTask.flags &= ~TF_ZOOMED;
    CurTask.outputMode = 1;
    CurTask.inputMode = 1;
    SelectWindow(CurTask.window);
    ShowWindow(CurTask.window);

    /* Copy the loaded system variables back into the task record */
    if ((err = LookupName(NULL, kQuadPW, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadPW = ((APLScalar *)*v)->v.i;
    if ((err = LookupName(NULL, kQuadRL, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadRL = (extended)((APLScalar *)*v)->v.i;
    if ((err = LookupName(NULL, kQuadIO, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadIO = ((APLScalar *)*v)->v.i;
    if ((err = LookupName(NULL, kQuadCT, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadCT = ((APLScalar *)*v)->v.x;
    if ((err = LookupName(NULL, kQuadPP, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadPP = ((APLScalar *)*v)->v.i;
    if ((err = LookupName(NULL, kQuadSF, 3, &v, NULL, NULL)) != errNone)
        return err;
    CurTask.quadSF = (Handle)v;
    if ((err = LookupName(NULL, kQuadPICT, 5, &v, NULL, NULL)) != errNone)
        return err;
    /* the low word of each of the six elements */
    CurTask.quadPICT.top     = ((APLVector *)*v)->data.i[0];
    CurTask.quadPICT.left    = ((APLVector *)*v)->data.i[1];
    CurTask.quadPICT.height  = ((APLVector *)*v)->data.i[2];
    CurTask.quadPICT.width   = ((APLVector *)*v)->data.i[3];
    CurTask.quadPICT.unused4 = ((APLVector *)*v)->data.i[4];
    CurTask.quadPICT.unused5 = ((APLVector *)*v)->data.i[5];

    /* "SAVED" and the file's modification date */
    str = GetString(332);
    HLock((Handle)str);
    TEInsert((Ptr)*str + 1, (signed char)(*str)[0], CurTask.te);
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);
    SessionPutChar(tokSpace);
    FormatDateTime(modDate, dateText);
    PutChars(dateText + 1, (signed char)dateText[0]);
    SessionPutChar(tokCR);

    if (runLX == 0)
        return errNone;
    if ((err = LookupName(NULL, kQuadLX, 3, &v, NULL, NULL)) != errNone)
        return err;
    if (ValueCount(v) == 0)
        return errNone;
    if ((err = TokenizeLine(&v)) != errNone)
        return err;

    /* Run quad-LX as the latent line */
    gCurItem.code = ecLatent;
    gCurItem.handle = v;
    (*v)->flags &= ~vfTemporary;
    HLock((Handle)v);
    gCurItem.pos.n = VShape(*v)[0];
    CurTask.lineCur = VData(*v);
    CurTask.lineEnd = CurTask.lineCur + gCurItem.pos.n - 1;
    gCurItem.a = 0;
    err = PushExec(&gCurItem);                  /* not tested */
    CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
    CurTask.latentItem = gCurItem;
    CurTask.flags |= TF_LINE_PENDING;
    return errNone;

fileError:
    if (err == nsvErr || err == fnfErr)
        err = errWSNotFound;
    else if (err < 0)
        err = errDiskIO;
    return err;
}

/* quad-LOAD ($2C0C32) */
APLError SysLOAD(APLValueHandle value)
{
    return QuadLoadCommon(-1);
}

/* quad-XLOAD: load without running quad-LX ($2C0C46) */
APLError SysXLOAD(APLValueHandle value)
{
    return QuadLoadCommon(0);
}

/* quad-LOAD / quad-XLOAD 'name': an empty name asks with SFGetFile. The result
   is 1 when a workspace was loaded, 0 when the dialog was cancelled. The
   loaded workspace's task does not become the current one. ($2C0C5A) */
APLError QuadLoadCommon(long n0)
{
    long runLX = n0;
    long savedTask;
    APLValueHandle name, result;
    SFReply reply;
    Point where;
    SFTypeList typeList;
    APLError err;

    savedTask = gCurTask;
    if ((err = PeekValue(&name, 0)) != errNone)
        return err;

    if (ValueCount(name) == 0) {
        where.h = 60;
        where.v = 80;
        typeList[0] = 'APLw';
        SFGetFile(where, NULL, NULL, 1, typeList, NULL, &reply);
        if (reply.good)
            err = LoadWorkspaceFile(&reply, runLX);
        gCurTask = savedTask;
        if (err != errNone)
            return err;
        if ((err = NewValue(&result, NULL, tInt, 0, 1)) != errNone)
            return err;
        err = reply.good ? 1 : 0;
        ((APLScalar *)*result)->v.i = err;
        PopAndDispose();
        PushValue(result);
        return errNone;
    }

    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank != 1)
        return errRank;
    if ((unsigned long)VShape(*name)[0] > 63)
        return errLength;
    if ((err = NewValue(&result, NULL, tInt, 0, 1)) != errNone)
        return err;
    /* BUG (new): reply.version is left uninitialised, and LoadWorkspaceFile
       passes its low byte to the File Manager as ioVersNum ($2C0DC0) */
    reply.vRefNum = 0;
    reply.fName[0] = VShape(*name)[0];
    BlockMove(VData(*name), reply.fName + 1, (signed char)reply.fName[0]);
    err = LoadWorkspaceFile(&reply, runLX);
    gCurTask = savedTask;
    if (err != errNone) {
        DisposeValue(result);
        return err;
    }
    ((APLScalar *)*result)->v.i = 1;
    PopAndDispose();
    PushValue(result);
    return errNone;
}
