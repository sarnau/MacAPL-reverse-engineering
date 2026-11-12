/* CODE 23 (the get and set hooks of the quad system variables) in the form Consulair
 * Mac C 5.02 compiles into MacAPL's exact bytes: all 4692 bytes of the segment (46
 * functions, the seven pooled string literals and the 10-byte extended 0.0 after them),
 * 4155 decided by the compiler and identical, 537 filled in by the linker (235 fields:
 * A5 offsets, jump-table calls, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE23.c 23
 *
 * Same behaviour as src/CODE23_quadvars.c, bugs included (the set hooks reading the
 * unconverted value, ⎕CLIPBOARD's missing break and use-after-free, ...): the exact form
 * confirms them as written in the source. What the exact form showed:
 *  - every hook is long f(value) and the empty ones are 'return 0;' (link -$34: no
 *    locals); the rank tests for zero are if ((*value)->rank) (move.b to D7), the
 *    error codes are plain numbers; results are tested as their own statement;
 *  - QuadSI_Get's switch has its cases in the source order -6 (quad input, "\302"),
 *    -21 (quote-quad, "\262"), -7 (execute, "\263"), 0 (call pending), default: the
 *    literals are stored in that order (src/ puts quote-quad first); the default case is
 *    if (item.code < 0) break; lineNo = item.code; linePos = item.pos; break;
 *  - frames, from A6-$10: QuadSI_Get err, depth, lineNo, linePos, an unused long, item
 *    (12 bytes), numStr (char[256], signed: ext.w/ext.l of the length), fnName;
 *    QuadLC_Get err, level, code, two unused longs, item; QuadCLIPBOARD_Get an unused
 *    long, rows, rowBytes, map, offPort (src/ has the reverse order); QuadPICT_Set orig,
 *    err, elem; QuadRL_Get rl, rlX; QuadRL_Set conv, err, seed, seedX; none is register;
 *  - QuadCLIPBOARD_Set has only three longs and the GrafPort: one Handle (h) serves as
 *    the PICT handle, the "original" flag and the new TextEdit scrap, one long (n) as
 *    the bit map pointer (baseAddr = (Ptr)(n + 14), computed in D0) and the text length;
 *  - QuadQuad_Set ends err = DisplayValueLine(); PopValue(&value); if (err) return err;
 *    return err; (the redundant test is in the code); QuadQuoteQuad_Set has no test;
 *  - QuadCLIPBOARD_Get: rowBytes = ((gScalarExtent >> 4) + (gScalarExtent & 15 ? 1 : 0))
 *    * 2 (a '!= 0' compiles to sne/neg instead), SetHandleSize(value, gScalarExtent *
 *    rows + 24 + 14) (factor order), TEScrpLength + 20 and the picFrame differences are
 *    word arithmetic without casts;
 *  - QuadVERSION_Get's pointer is p + 1 + *p (p + *p + 1 loads p into A0 twice);
 *  - QuadPICT_Set copies the six elements with *elem++ (the last one *elem);
 *  - QuadTS_Get uses the 1985 name Secs2Date and (*value)->shape[i] = ((short *)&dt)[i - 1];
 *  - QuadCT_Set tests ct < 0.0 || ct >= 1 (the 0.0 is the literal, the 1 goes through
 *    _L2X); the || is materialised in D0.b;
 *  - TF_LINE_PENDING is the sixth bit field at +$198 (bclr #2); DisposHandle is the trap
 *    spelling; TEFromScrap is library glue.
 * The declarations below are only what CODE 23 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tPict 12, tBits 13, tPictureBits 14,
 * errWSFull 3, errRank 8, errLength 9, errDomain 12, errInternalStack 21).
 */
typedef char *Ptr;
typedef char **Handle;
typedef char *WindowPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct GrafPort {
    short device;
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    Handle visRgn;                      /* +$18 */
    Handle clipRgn;                     /* +$1C */
    char rest[108 - 32];
} GrafPort;
typedef struct WindowRecord {
    short device;
    BitMap portBits;
    Rect portRect;                      /* +$10 */
} WindowRecord, *WindowPeek;
typedef struct Picture {
    short picSize;
    Rect picFrame;                      /* +$02 */
} Picture, *PicPtr, **PicHandle;
typedef struct DateTimeRec {
    short year, month, day, hour, minute, second, dayOfWeek;
} DateTimeRec;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
typedef struct APLScalar {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    extended x;                         /* +$10 */
} APLScalar;
typedef struct APLPictValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[2];                      /* +$10 */
    PicHandle pic;                      /* +$18 */
} APLPictValue;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct QuadPictSpec {
    short top, left, height, width, unused4, unused5;
};
struct TaskRecord {
    char pad0[0x13E];
    long quadIO;                        /* +$13E */
    extended quadCT;                    /* +$142 */
    long quadPP;                        /* +$14C */
    long quadPW;                        /* +$150 */
    extended quadRL;                    /* +$154 */
    char pad1[0x16E - 0x15E];
    struct QuadPictSpec quadPICT;       /* +$16E */
    char pad2[0x198 - 0x17A];
    unsigned flag7 : 1;                 /* +$198, bit 7 */
    unsigned flag6 : 1;
    unsigned flag5 : 1;
    unsigned flag4 : 1;
    unsigned flag3 : 1;
    unsigned linePending : 1;           /* bit 2 (TF_LINE_PENDING) */
};
extern struct ExecItem gCurItem;
extern long gScalarExtent;
extern PicHandle gPrivScrap;
extern short gClipboardState;
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern long gOpenWSCount;
extern WindowPtr gPictWindow;
extern long ObjToInteger();
extern long ObjToPackedBool();
extern long DisposeIfTemp();
extern long DisposeValue();
extern long SetValueCount();
extern long PeekExec();
extern long PushExec();
extern long AppendData();
extern long PushValue();
extern long PopValue();
extern long DisplayValue();
extern long DisplayValueLine();
extern long ValueCount();
extern short TEFromScrap();
extern void UpdateClipboardWindow();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))
#define CurTask (gTasks[gCurTask])
#define Time (*(long *)0x20C)
#define TEScrpLength (*(short *)0xAB0)
#define TEScrpHandle (*(Handle *)0xAB4)

long QuadIO_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadIO_Set(value)
APLValueHandle value;
{
    APLValueHandle conv;
    long err;

    if ((*value)->rank)
        return 12;
    conv = value;
    err = ObjToInteger(&conv);
    if (err)
        return err;
    if ((*value)->shape[0] < 0)
        return 12;
    if ((*value)->shape[0] > 1)
        return 12;
    CurTask.quadIO = (*value)->shape[0];
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

long QuadTS_Get(value)
APLValueHandle value;
{
    long i;
    DateTimeRec dt;

    Secs2Date(Time, &dt);
    for (i = 1; i < 8; i++)
        (*value)->shape[i] = ((short *)&dt)[i - 1];
    return 0;
}

long QuadTS_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadCT_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadCT_Set(value)
APLValueHandle value;
{
    APLScalar *p;
    extended ct;

    p = (APLScalar *)*value;
    if (p->type != 3)
        return 12;
    if (p->rank)
        return 12;
    ct = p->x;
    if (ct < 0.0 || ct >= 1)
        return 12;
    CurTask.quadCT = ct;
    return 0;
}

long QuadDM_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadDM_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadPP_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadPP_Set(value)
APLValueHandle value;
{
    APLValueHandle conv;
    long err;

    if ((*value)->rank)
        return 12;
    conv = value;
    err = ObjToInteger(&conv);
    if (err)
        return err;
    if ((*value)->shape[0] < 4)
        return 12;
    if ((*value)->shape[0] > 19)
        return 12;
    CurTask.quadPP = (*value)->shape[0];
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

long QuadUL_Get(value)
APLValueHandle value;
{
    (*value)->shape[0] = gOpenWSCount;
    return 0;
}

long QuadUL_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadWA_Get(value)
APLValueHandle value;
{
    (*value)->shape[0] = FreeMem();
    return 0;
}

long QuadWA_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadSI_Get(value)
APLValueHandle value;
{
    long err;
    long depth;
    long lineNo;
    long linePos;
    long unused;
    ExecItem item;
    char numStr[256];
    Handle fnName;

    err = SetValueCount(value, 0);
    if (err)
        return err;
    (*value)->shape[0] = 0;
    depth = 0;
    do {
        numStr[1] = 0;
        err = PeekExec(&item, depth++);
        if (err)
            break;
        switch (item.code) {
        case -6:
            err = AppendData(value, "\302", 1);
            break;
        case -21:
            err = AppendData(value, "\262", 1);
            break;
        case -7:
            err = AppendData(value, "\263", 1);
            break;
        case 0:
            fnName = (*item.handle)->name;
            HLock(fnName);
            err = AppendData(value, *fnName, GetHandleSize(fnName));
            HUnlock(fnName);
            err = AppendData(value, " [", 2);
            NumToString(lineNo, numStr);
            err = AppendData(value, numStr + 1, numStr[0]);
            err = AppendData(value, "]", 1);
            if (linePos < 0)
                err = AppendData(value, " *", 2);
            err = AppendData(value, "\r", 1);
            break;
        default:
            if (item.code < 0)
                break;
            lineNo = item.code;
            linePos = item.pos;
            break;
        }
    } while (!err);
    if (err == 21)
        err = 0;
    if (err == 21)
        err = 0;
    return err;
}

long QuadSI_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadQuad_Get(value)
APLValueHandle value;
{
    long err;

    gCurItem.code = -6;
    gCurItem.handle = value;
    gCurItem.b = 0;
    gCurItem.a = 1;
    err = PushExec(&gCurItem);
    if (err)
        return err;
    err = SetValueCount(value, 0);
    (*value)->shape[0] = 0;
    CurTask.linePending = 0;
    return err;
}

long QuadQuad_Set(value)
APLValueHandle value;
{
    long err;

    err = PushValue(value);
    if (err)
        return err;
    err = DisplayValueLine();
    PopValue(&value);
    if (err)
        return err;
    return err;
}

long QuadQuoteQuad_Get(value)
APLValueHandle value;
{
    long err;

    gCurItem.code = -21;
    gCurItem.handle = value;
    gCurItem.b = 0;
    gCurItem.a = 1;
    err = PushExec(&gCurItem);
    if (err)
        return err;
    err = SetValueCount(value, 0);
    (*value)->shape[0] = 0;
    return err;
}

long QuadQuoteQuad_Set(value)
APLValueHandle value;
{
    long err;

    err = PushValue(value);
    if (err)
        return err;
    err = DisplayValue();
    PopValue(&value);
    return err;
}

long QuadALX_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadALX_Set(value)
APLValueHandle value;
{
    if ((*value)->type != 1)
        return 12;
    if ((*value)->rank != 1)
        return 12;
    return 0;
}

long QuadELX_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadELX_Set(value)
APLValueHandle value;
{
    if ((*value)->type != 1)
        return 12;
    if ((*value)->rank != 1)
        return 12;
    return 0;
}

long QuadLX_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadLX_Set(value)
APLValueHandle value;
{
    if ((*value)->type != 1)
        return 12;
    if ((*value)->rank != 1)
        return 12;
    return 0;
}

long QuadEN_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadEN_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadUnnamed1D_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadUnnamed1D_Set(value)
APLValueHandle value;
{
    APLValueHandle conv;
    long err;

    if ((*value)->rank)
        return 12;
    conv = value;
    err = ObjToInteger(&conv);
    if (err)
        return err;
    if ((*value)->shape[0] < 0)
        return 12;
    if ((*value)->shape[0] > 120)
        return 12;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

long QuadLC_Get(value)
APLValueHandle value;
{
    long err;
    long level;
    long code;
    long unused1;
    long unused2;
    ExecItem item;

    err = SetValueCount(value, 0);
    if (err)
        return err;
    (*value)->shape[0] = 0;
    level = 0;
    do {
        err = PeekExec(&item, level++);
        if (err)
            break;
        if (item.code > 0) {
            code = item.code;
            err = AppendData(value, &code, 4);
            if (err)
                return err;
        }
    } while (!err);
    if (err == 21)
        err = 0;
    return err;
}

long QuadLC_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadPR_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadPR_Set(value)
APLValueHandle value;
{
    if ((*value)->type != 1)
        return 12;
    if ((*value)->rank)
        return 12;
    return 0;
}

long QuadPW_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadPW_Set(value)
APLValueHandle value;
{
    APLValueHandle conv;
    long err;

    if ((*value)->rank)
        return 12;
    conv = value;
    err = ObjToInteger(&conv);
    if (err)
        return err;
    if ((*value)->shape[0] < 0)
        return 12;
    if ((*value)->shape[0] > 120)
        return 12;
    CurTask.quadPW = (*value)->shape[0];
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

long QuadRL_Get(value)
APLValueHandle value;
{
    long rl;
    extended rlX;

    rlX = CurTask.quadRL;
    rl = rlX;
    (*value)->shape[0] = rl;
    return 0;
}

long QuadRL_Set(value)
APLValueHandle value;
{
    APLValueHandle conv;
    long err;
    long seed;
    extended seedX;

    if (ValueCount(value) != 1)
        return 12;
    conv = value;
    err = ObjToInteger(&conv);
    if (err)
        return err;
    seed = (*value)->shape[0];
    seedX = seed;
    CurTask.quadRL = seedX;
    if (conv != value)
        err = DisposeIfTemp(conv);
    return err;
}

long QuadSF_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadSF_Set(value)
APLValueHandle value;
{
    if ((*value)->type != 1)
        return 12;
    if ((*value)->rank != 1)
        return 12;
    return 0;
}

long QuadVERSION_Get(value)
APLValueHandle value;
{
    Handle res;
    unsigned char *p;
    long *version;

    res = (Handle)GetResource('APLi', 0);
    p = (unsigned char *)*res;
    version = (long *)(p + 1 + *p);
    (*value)->shape[1] = version[0];
    (*value)->shape[2] = version[1];
    (*value)->shape[3] = version[2];
    ReleaseResource(res);
    return 0;
}

long QuadVERSION_Set(value)
APLValueHandle value;
{
    return 0;
}

long QuadCLIPBOARD_Get(value)
APLValueHandle value;
{
    long unused;
    long rows;
    long rowBytes;
    BitMap *map;
    GrafPort offPort;

    switch (gClipboardState) {
    case 0:
        if (GetScrap(gPrivScrap, 'PICT', &rows) > 0) {
            gClipboardState = 2;
            UnloadScrap();
            goto picture;
        }
        TEFromScrap();
        gClipboardState = 1;
        UnloadScrap();
    case 1:
        if ((*value)->type != 1) {
            (*value)->type = 1;
            (*value)->rank = 1;
        }
        SetHandleSize(value, TEScrpLength + 20);
        (*value)->shape[0] = (unsigned short)TEScrpLength;
        HLock(value);
        HLock(TEScrpHandle);
        BlockMove(*TEScrpHandle, VData(*value), (long)TEScrpLength);
        HUnlock(TEScrpHandle);
        break;
    case 2:
    picture:
        gScalarExtent = (*gPrivScrap)->picFrame.right - (*gPrivScrap)->picFrame.left;
        rows = (*gPrivScrap)->picFrame.bottom - (*gPrivScrap)->picFrame.top;
        rowBytes = ((gScalarExtent >> 4) + (gScalarExtent & 15 ? 1 : 0)) * 2;
        SetHandleSize(value, gScalarExtent * rows + 24 + 14);
        (*value)->type = 14;
        (*value)->rank = 2;
        (*value)->shape[0] = rows;
        (*value)->shape[1] = gScalarExtent;
        HLock(value);
        map = (BitMap *)VData(*value);
        map->baseAddr = (Ptr)map + 14;
        map->rowBytes = rowBytes;
        map->bounds.top = 0;
        map->bounds.left = 0;
        map->bounds.right = gScalarExtent;
        map->bounds.bottom = rows;
        OpenPort(&offPort);
        SetPortBits(map);
        offPort.portRect = map->bounds;
        DrawPicture(gPrivScrap, &offPort.portRect);
        ClosePort(&offPort);
        break;
    }
    (*value)->size = GetHandleSize(value);
    HUnlock(value);
    return 0;
}

long QuadCLIPBOARD_Set(value)
APLValueHandle value;
{
    Handle h;
    long n;
    long err;
    GrafPort offPort;

    switch ((*value)->type) {
    case 12:
        h = (Handle)((APLPictValue *)*value)->pic;
        if (h != (Handle)gPrivScrap) {
            HLock(h);
            PtrToXHand(*h, gPrivScrap, GetHandleSize(h));
            HUnlock(h);
        }
        gClipboardState = 2;
        if (TEScrpLength) {
            SetHandleSize(TEScrpHandle, 0);
            TEScrpLength = 0;
        }
        break;
    case 2:
    case 3:
    case 4:
        if ((*value)->rank != 2)
            return 8;
        h = (Handle)value;
        err = ObjToPackedBool(&value);
        if (err)
            return err;
        goto drawBits;
    case 13:
        if ((*value)->rank != 2)
            return 8;
    case 14:
        h = 0;
    drawBits:
        OpenPort(&offPort);
        SetRectRgn(offPort.clipRgn, -16000, -16000, 16000, 16000);
        HLock(value);
        n = (long)VData(*value);
        ((BitMap *)n)->baseAddr = (Ptr)(n + 14);
        if (gPrivScrap)
            DisposHandle(gPrivScrap);
        gPrivScrap = (PicHandle)OpenPicture(&((BitMap *)n)->bounds);
        CopyBits(n, &offPort.portBits, &((BitMap *)n)->bounds, &((BitMap *)n)->bounds, 0, 0L);
        HUnlock(value);
        ClosePicture();
        ClosePort(&offPort);
        gClipboardState = 2;
        if (h)
            DisposeValue(value);
        if (TEScrpLength) {
            SetHandleSize(TEScrpHandle, 0);
            TEScrpLength = 0;
        }
        break;
    case 1:
        if ((*value)->rank > 1)
            return 8;
        if (TEScrpHandle)
            DisposHandle(TEScrpHandle);
        n = (*value)->shape[0];
        h = (Handle)NewHandle(n);
        if (!h)
            return 3;
        TEScrpHandle = h;
        TEScrpLength = n;
        HLock(h);
        HLock(value);
        BlockMove(VData(*value), *h, n);
        HUnlock(value);
        HUnlock(h);
        gClipboardState = 1;
        if (gPrivScrap)
            SetHandleSize(gPrivScrap, 0);
    default:
        return 12;
    }
    err = SetValueCount(value, 0);
    (*value)->shape[0] = 0;
    UpdateClipboardWindow();
    return err;
}

long QuadPICT_Get(value)
APLValueHandle value;
{
    return 0;
}

long QuadPICT_Set(value)
APLValueHandle value;
{
    APLValueHandle orig;
    long err;
    long *elem;

    if ((*value)->rank != 1)
        return 8;
    if ((*value)->shape[0] != 6)
        return 9;
    orig = value;
    err = ObjToInteger(&value);
    if (err)
        return err;
    HLock(value);
    elem = (long *)VData(*value);
    CurTask.quadPICT.top = *elem++;
    CurTask.quadPICT.left = *elem++;
    CurTask.quadPICT.height = *elem++;
    CurTask.quadPICT.width = *elem++;
    CurTask.quadPICT.unused4 = *elem++;
    CurTask.quadPICT.unused5 = *elem;
    if (gPictWindow) {
        MoveWindow(gPictWindow, CurTask.quadPICT.left, CurTask.quadPICT.top, 0);
        if (CurTask.quadPICT.height && CurTask.quadPICT.width) {
            SizeWindow(gPictWindow, CurTask.quadPICT.width, CurTask.quadPICT.height, 0);
            SetPort(gPictWindow);
            InvalRect(&((WindowPeek)gPictWindow)->portRect);
        }
    }
    HUnlock(value);
    if (orig != value)
        DisposeValue(value);
    return err;
}
