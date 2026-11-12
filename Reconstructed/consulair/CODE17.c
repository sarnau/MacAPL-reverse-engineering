/* CODE 17 (deal, the not-in-this-version stubs, rotate and reverse, format, monadic
 * iota, ravel, BitmapFlipVertical, execute, transpose, to-picture) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 6780 bytes of the
 * segment, 5872 decided by the compiler and identical, 908 filled in by the linker
 * (360 fields: jump-table calls, A5 offsets of gTasks/gCurTask/gElemSize/gScalarExtent
 * and the runtime (LMULS, LMULU, LDIVS, LMODS, _X2L, randomx), label displacements),
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE17.c 17
 *
 * Same behaviour as src/CODE17_structural.c, bugs included (the re-pop of A in rotate,
 * the unchecked ObjDeepCopy, the leaks, reverse of a scalar, rotate-first on the last
 * axis, A transpose B reading A after PopAndDispose, ravel's type read before the
 * picture conversion, format not restoring outputMode on error). What the exact form
 * showed:
 *  - the jump from PrimReverse, PrimReverseFirst and PrimMonadicTranspose into
 *    PrimDyadicRotate's exit ($11081E) is plain 'goto done;': Consulair's labels are
 *    file-wide (hence "Label used more than once"), and a goto to a label of another
 *    function compiles, without a diagnostic, to a branch into that function's code
 *    (bra.w backwards, since the label is already defined). The exit then runs on the
 *    caller's frame: A6-$C/-$14/-$30 are left/leftOrig/err in rotate and value/
 *    unpacked/origType in reverse (b/unpackedResult/elemSize in transpose). So the
 *    bug of src/ is in the source as a goto, not a compiler or hand-written artefact;
 *  - rotate's locals: one unused long between amounts and row (A6-$24); prod and
 *    elemSize are one variable, and so are the loop index and rowBytes; rank is a
 *    signed long (src/'s casts are not in the source); format has an unused first
 *    local (A6-$C); the deal has no extended local: randomx's result goes to the
 *    compiler's temporary in the fixed frame area and straight into _X2L;
 *  - comparisons written constant first: if (1 < (*left)->rank) (rotate; rotate-first
 *    and reverse-first have (*a)->rank > 1, a cmpi), if (1 >= count); in A transpose B
 *    the io + 1 tests are (*a)->shape[2] == io + 1 and (*a)->shape[1] == io + 1;
 *  - products of two plain variables put the right operand in D0: the source has
 *    elemSize * shape[i], rows * shape[i], lastLen * elemSize, shift * elemSize,
 *    elemSize * lastIndex, count * elemSize, col * srcRows, rowBytes * (rows - 1);
 *  - shift = *amounts; shift %= lastLen; (two statements); pick = *dst = (pick - 1) %
 *    range + io; srcCols = (*result)->shape[0] = (*b)->shape[1]; *dst++ = v++;
 *  - the deal loop starts with an empty 'if (*dst) ;' (a beq to the next instruction)
 *    before the retry: label; its error tests are 'goto out' with result = 0 between
 *    ObjToInteger and the test; the three-way || materialises in pairs;
 *  - the type switches have case 12 first (falling into 13/14), then case 4: break;,
 *    default without break; the repacking switches have no break on the last case,
 *    nor has ravel's one-case switch; to-picture switches on the byte (cmpi.b chain)
 *    with case 13 falling into case 12/14's return 0;
 *  - reverse-first tests the rank before orig = value; DisposPtr is the 1985 trap
 *    name (DisposePtr compiles to a C call); rows / 2 gives the asr;
 *  - ravel: (gScalarExtent >> 4) + ((gScalarExtent & 0xF) ? 1 : 0), then count <<= 1.
 * Constants with the binary's values: tChar 1, tInt 2, tByteBool 4, tPict 12,
 * tBits 13, tPictureBits 14, errWSFull 3, errRank 8, errLength 9, errDomain 12,
 * errNotInThisVersion 17, ecExecute -7.
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long shape[1];             /* +$10 */
} APLValue, **APLValueHandle;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    char pad0[0xAC];
    long outputMode;                    /* +$AC */
    char pad1[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad2[0x13E - 0xD4];
    long quadIO;                        /* +$13E */
    char pad3[0x154 - 0x142];
    extended quadRL;                    /* +$154 */
    char pad4[0x17E - 0x15E];
    short valueDepth;                   /* +$17E */
    char pad5[0x182 - 0x180];
    ExecItem latentItem;                /* +$182 */
    char pad6[0x190 - 0x18E];
    char *lineEnd;                      /* +$190 */
    char *lineCur;                      /* +$194 */
    unsigned flag7 : 1;                 /* +$198, bit 7 (TF_NO_RESULT_DISPLAY) */
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
#define CurTask (gTasks[gCurTask])
extern long gScalarExtent;
extern char gElemSize[16];
extern long PeekValue();
extern long PopValue();
extern long PushValue();
extern long PopAndDispose();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long ObjToInteger();
extern long ObjToByteBool();
extern long ObjToPackedBool();
extern long ObjToPictureBitmap();
extern long ObjDeepCopy();
extern long DisplayValue();
extern long TextToCharMatrix();
extern long TokenizeLine();
extern long PushExec();
extern extended randomx();
long PrimDyadicRotate();
long PrimMonadicTranspose();
long BitmapFlipVertical();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimDyadicDeal()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    APLValueHandle rightOrig;
    APLValueHandle result;
    long err;
    long count;
    long range;
    long io;
    long pick;
    long *dst;
    long *scan;

    err = PeekValue(&left, 0L);
    if (err)
        return err;
    err = PeekValue(&right, 1L);
    if (err)
        return err;
    if (ValueCount(left) != 1)
        return 12;
    if (ValueCount(right) != 1)
        return 12;
    leftOrig = left;
    rightOrig = right;
    err = ObjToInteger(&left);
    if (err)
        return err;
    err = ObjToInteger(&right);
    result = 0;
    if (err)
        goto out;
    HLock(left);
    HLock(right);
    count = *(long *)VData(*left);
    range = *(long *)VData(*right);
    HUnlock(left);
    HUnlock(right);
    io = CurTask.quadIO;
    if (count > range || count < 0 || range < io) {
        err = 12;
        goto out;
    }
    err = NewValue(&result, 0L, 2L, 1L, count);
    if (err)
        goto out;
    (*result)->shape[0] = count;
    HLock(result);
    dst = (long *)VData(*result);
    while (count--) {
        if (*dst)
            ;
    retry:
        pick = randomx(&CurTask.quadRL);
        pick = *dst = (pick - 1) % range + io;
        for (scan = (long *)VData(*result); scan < dst; scan++)
            if (pick == *scan)
                goto retry;
        dst++;
    }
    HUnlock(result);
out:
    if (left != leftOrig)
        DisposeValue(left);
    if (right != rightOrig)
        DisposeValue(right);
    if (!err && result) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

long PrimDecode()
{
    return 17;
}

long PrimEncode()
{
    return 17;
}

long StubNotAvailable1()
{
    return 17;
}

long StubNotAvailable2()
{
    return 17;
}

long PrimDyadicRotate()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    APLValueHandle copy;
    APLValueHandle unpacked;
    long *amounts;
    long unused;
    char *row;
    Ptr tmp;
    long err;
    long elemSize;
    long count;
    long leftCount;
    long i;
    long lastLen;
    long rows;
    long rank;
    long shift;
    long leftStep;
    long leftward;
    long origType;

    err = PeekValue(&left, 0L);
    if (err)
        return err;
    err = PeekValue(&right, 1L);
    if (err)
        return err;
    if (1 < (*left)->rank)
        return 8;
    leftOrig = left;
    err = ObjToInteger(&left);
    if (err)
        return err;
    origType = (*right)->type;
    switch (origType) {
    case 12:
        err = ObjToPackedBool(&right);
        if (err)
            return err;
        PopValue(&left);
        PopAndDispose();
        PushValue(right);
        PushValue(left);
    case 13:
    case 14:
        err = ObjToByteBool(&right);
        if (err)
            return err;
        PopValue(&left);
        PopAndDispose();
        PushValue(right);
        PushValue(left);
        break;
    case 4:
        break;
    default:
        origType = 0;
    }
    count = ValueCount(right);
    if (1 >= count) {
        err = PopAndDispose();
        goto done;
    }
    copy = right;
    err = ObjDeepCopy(&copy);
    rank = (*copy)->rank;
    lastLen = (*copy)->shape[rank - 1];
    leftCount = ValueCount(left);
    if (leftCount < 1) {
        err = 9;
        goto done;
    }
    if (leftCount == 1)
        leftStep = 0;
    else {
        leftStep = 1;
        elemSize = 1;
        for (i = 0; i < rank - 1; i++)
            elemSize = elemSize * (*copy)->shape[i];
        if (leftCount != elemSize) {
            err = 9;
            goto done;
        }
    }
    elemSize = gElemSize[(*copy)->type];
    rows = count / lastLen;
    i = lastLen * elemSize;
    HLock(left);
    HLock(copy);
    amounts = (long *)VData(*left);
    row = VData(*copy);
    while (rows--) {
        shift = *amounts;
        shift %= lastLen;
        if (shift) {
            if (shift > 0)
                leftward = -1;
            else {
                leftward = 0;
                shift = -shift;
            }
            tmp = NewPtr(shift * elemSize);
            if (!tmp) {
                err = 3;
                DisposeValue(copy);
                HUnlock(left);
                goto done;
            }
            if (leftward) {
                BlockMove(row, tmp, shift * elemSize);
                BlockMove(row + shift * elemSize, row, (lastLen - shift) * elemSize);
                BlockMove(tmp, row + (lastLen - shift) * elemSize, shift * elemSize);
            } else {
                BlockMove(row + (lastLen - shift) * elemSize, tmp, shift * elemSize);
                BlockMove(row, row + shift * elemSize, (lastLen - shift) * elemSize);
                BlockMove(tmp, row, shift * elemSize);
            }
            DisposPtr(tmp);
        }
        amounts += leftStep;
        row += i;
    }
    HUnlock(left);
    HUnlock(copy);
    PopAndDispose();
    unpacked = copy;
    switch (origType) {
    case 4:
    case 13:
        err = ObjToPackedBool(&copy);
        if (err)
            goto done;
        DisposeValue(unpacked);
        break;
    case 12:
    case 14:
        err = ObjToPictureBitmap(&copy);
        if (err)
            goto done;
        DisposeValue(unpacked);
    }
    if (right != copy) {
        PopAndDispose();
        err = PushValue(copy);
    }
done:
    if (left != leftOrig)
        err = DisposeValue(left);
    return err;
}

long PrimDyadicRotateFirst()
{
    APLValueHandle a;
    long err;

    err = PeekValue(&a, 0L);
    if (err)
        return err;
    if ((*a)->rank > 1)
        return 17;
    return PrimDyadicRotate();
}

long PrimMonadicFormat()
{
    APLValueHandle unused;
    APLValueHandle text;
    long err;
    long savedOutputMode;
    Handle savedCapture;

    err = NewValue(&text, 0L, 1L, 1L, 0L);
    if (err)
        return err;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (Handle)text;
    err = DisplayValue();
    PopAndDispose();
    if (err) {
        DisposeValue(text);
        return err;
    }
    (*text)->size = GetHandleSize(text);
    (*text)->shape[0] = GetHandleSize(text) - 0x14;
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    err = TextToCharMatrix(text);
    err = PushValue(text);
    return err;
}

long PrimMonadicIota()
{
    APLValueHandle b;
    APLValueHandle result;
    long *dst;
    unsigned long n;
    long v;
    long err;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    if (ValueCount(b) != 1)
        return 12;
    result = b;
    err = ObjToInteger(&result);
    if (err)
        return err;
    n = *(unsigned long *)VData(*result);
    if (result != b)
        DisposeValue(result);
    err = NewValue(&result, 0L, 2L, 1L, n);
    if (err)
        return err;
    (*result)->shape[0] = n;
    dst = (long *)VData(*result);
    v = CurTask.quadIO;
    while (n--)
        *dst++ = v++;
    PopAndDispose();
    PushValue(result);
    return err;
}

long PrimDomino()
{
    return 17;
}

long PrimRavel()
{
    APLValueHandle b;
    APLValueHandle result;
    APLValue *srcObj;
    APLValue *dstObj;
    long err;
    long count;
    long srcType;
    BitMap *bmHdr;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    srcType = (*b)->type;
    if (srcType == 12) {
        result = b;
        err = ObjToPictureBitmap(&b);
        if (err)
            return err;
        PopAndDispose();
        PushValue(b);
    }
    count = ValueCount(b);
    gScalarExtent = count;
    err = NewValue(&result, 0L, srcType, 1L, count);
    if (err)
        return err;
    srcObj = *b;
    dstObj = *result;
    dstObj->shape[0] = count;
    BlockMove(VData(srcObj), VData(dstObj), dstObj->size - 0x14);
    switch (srcType) {
    case 13:
    case 14:
        bmHdr = (BitMap *)VData(dstObj);
        bmHdr->bounds.bottom = 1;
        bmHdr->bounds.right = count;
        count = (gScalarExtent >> 4) + ((gScalarExtent & 0xF) ? 1 : 0);
        count <<= 1;
        if (count > 0x7FFF) {
            DisposeValue(result);
            return 9;
        }
        bmHdr->rowBytes = count;
    }
    PopAndDispose();
    PushValue(result);
    return 0;
}

long PrimReverse()
{
    APLValueHandle value;
    APLValueHandle orig;
    APLValueHandle unpacked;
    long err;
    unsigned long rows;
    long lastIndex;
    long i;
    long rank;
    long elemSize;
    long origType;
    char tmpElem[10];
    char *row;
    char *lo;
    char *hi;

    err = PeekValue(&value, 0L);
    if (err)
        return err;
    if (ValueCount(value) < 1)
        return 0;
    origType = (*value)->type;
    switch (origType) {
    case 12:
        err = ObjToPackedBool(&value);
        if (err)
            return err;
        PopAndDispose();
        PushValue(value);
    case 13:
    case 14:
        err = ObjToByteBool(&value);
        if (err)
            return err;
        PopAndDispose();
        PushValue(value);
        break;
    case 4:
        break;
    default:
        origType = 0;
    }
    orig = value;
    err = ObjDeepCopy(&value);
    rank = (*value)->rank;
    rows = 1;
    for (i = 0; i < rank - 1; i++)
        rows = rows * (*value)->shape[i];
    lastIndex = (*value)->shape[i] - 1;
    elemSize = gElemSize[(*value)->type];
    HLock(value);
    row = VData(*value);
    while (rows--) {
        lo = row;
        hi = lo + elemSize * lastIndex;
        while (hi + elemSize > lo) {
            BlockMove(lo, tmpElem, elemSize);
            BlockMove(hi, lo, elemSize);
            BlockMove(tmpElem, hi, elemSize);
            lo += elemSize;
            hi -= elemSize;
        }
        row += (lastIndex + 1) * elemSize;
    }
    HUnlock(value);
    unpacked = value;
    switch (origType) {
    case 4:
    case 13:
        err = ObjToPackedBool(&value);
        if (err)
            goto done;
        DisposeValue(unpacked);
        break;
    case 12:
    case 14:
        err = ObjToPictureBitmap(&value);
        if (err)
            goto done;
        DisposeValue(unpacked);
    }
    if (value != orig) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;
}

long PrimReverseFirst()
{
    APLValueHandle value;
    APLValueHandle orig;
    APLValueHandle unpacked;
    long err;
    unsigned long rows;
    long lastIndex;
    long i;
    long rank;
    long elemSize;
    long origType;
    char tmpElem[10];
    char *row;
    char *lo;
    char *hi;

    err = PeekValue(&value, 0L);
    if (err)
        return err;
    if (ValueCount(value) < 1)
        return 0;
    origType = (*value)->type;
    switch (origType) {
    case 12:
        err = ObjToPackedBool(&value);
        if (err)
            return err;
        PopAndDispose();
        PushValue(value);
    case 13:
    case 14:
        if ((*value)->rank == 2)
            return BitmapFlipVertical(value);
        err = ObjToByteBool(&value);
        if (err)
            return err;
        PopAndDispose();
        PushValue(value);
        break;
    case 4:
        break;
    default:
        origType = 0;
    }
    if ((*value)->rank > 1)
        return 17;
    orig = value;
    err = ObjDeepCopy(&value);
    rank = (*value)->rank;
    rows = 1;
    for (i = 0; i < rank - 1; i++)
        rows = rows * (*value)->shape[i];
    lastIndex = (*value)->shape[i] - 1;
    elemSize = gElemSize[(*value)->type];
    HLock(value);
    row = VData(*value);
    while (rows--) {
        lo = row;
        hi = lo + elemSize * lastIndex;
        while (hi + elemSize > lo) {
            BlockMove(lo, tmpElem, elemSize);
            BlockMove(hi, lo, elemSize);
            BlockMove(tmpElem, hi, elemSize);
            lo += elemSize;
            hi -= elemSize;
        }
        row += (lastIndex + 1) * elemSize;
    }
    HUnlock(value);
    unpacked = value;
    switch (origType) {
    case 4:
    case 13:
        err = ObjToPackedBool(&value);
        if (err)
            goto done;
        DisposeValue(unpacked);
        break;
    case 12:
    case 14:
        err = ObjToPictureBitmap(&value);
        if (err)
            goto done;
        DisposeValue(unpacked);
    }
    if (value != orig) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;
}

long BitmapFlipVertical(value)
APLValueHandle value;
{
    APLValueHandle orig;
    BitMap *map;
    long err;
    long rowBytes;
    long rows;
    Ptr rowBuf;
    Ptr topRow;
    Ptr bottomRow;

    orig = value;
    err = ObjDeepCopy(&value);
    if (err)
        return err;
    HLock(value);
    map = (BitMap *)VData(*value);
    topRow = (Ptr)map + 14;
    rowBytes = map->rowBytes;
    rows = map->bounds.bottom - map->bounds.top;
    bottomRow = topRow + rowBytes * (rows - 1);
    rowBuf = NewPtr(rowBytes);
    if (!rowBuf) {
        HUnlock(value);
        return 3;
    }
    rows = rows / 2;
    while (rows--) {
        BlockMove(topRow, rowBuf, rowBytes);
        BlockMove(bottomRow, topRow, rowBytes);
        BlockMove(rowBuf, bottomRow, rowBytes);
        topRow += rowBytes;
        bottomRow -= rowBytes;
    }
    HUnlock(value);
    DisposPtr(rowBuf);
    if (orig != value) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;
}

long PrimExecute()
{
    APLValueHandle b;
    long err;
    ExecItem item;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    err = TokenizeLine(&b);
    if (err)
        return err;
    err = PopAndDispose();
    item.code = -7;
    item.handle = b;
    (*b)->temporary = 0;
    HLock(b);
    item.pos = (*b)->shape[0];
    CurTask.lineCur = VData(*b);
    CurTask.lineEnd = CurTask.lineCur + item.pos - 1;
    item.a = CurTask.valueDepth;
    err = PushExec(&item);
    CurTask.flag7 = 0;
    CurTask.latentItem = item;
    return 0;
}

long PrimMonadicTranspose()
{
    APLValueHandle b;
    APLValueHandle result;
    APLValueHandle unpackedResult;
    char *src;
    char *dstCur;
    char *dstBase;
    long err;
    long rankB;
    long count;
    long elemSize;
    long srcCols;
    long col;
    long srcRows;
    long row;
    long origType;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    origType = (*b)->type;
    switch (origType) {
    case 12:
        err = ObjToPackedBool(&b);
        if (err)
            return err;
    case 13:
    case 14:
        err = ObjToByteBool(&b);
        if (err)
            return err;
        PopAndDispose();
        PushValue(b);
        break;
    case 4:
        break;
    default:
        origType = 0;
    }
    rankB = (*b)->rank;
    if (!rankB)
        return 0;
    if (rankB > 2)
        return 17;
    count = ValueCount(b);
    elemSize = gElemSize[(*b)->type];
    if (rankB == 1)
        gScalarExtent = 1;
    else
        gScalarExtent = (*b)->shape[0];
    err = NewValue(&result, 0L, (*b)->type, 2L, count);
    if (err)
        return err;
    HLock(b);
    HLock(result);
    src = VData(*b);
    dstCur = VData(*result);
    if (rankB == 1) {
        (*result)->shape[0] = (*b)->shape[0];
        (*result)->shape[1] = 1;
        BlockMove(src, dstCur, count * elemSize);
        goto finish;
    }
    srcCols = (*result)->shape[0] = (*b)->shape[1];
    srcRows = (*result)->shape[1] = (*b)->shape[0];
    row = 0;
    col = 0;
    dstBase = dstCur;
    while (count--) {
        BlockMove(src, dstCur, elemSize);
        src += elemSize;
        col++;
        if (col >= srcCols) {
            col = 0;
            row++;
        }
        dstCur = dstBase + elemSize * (col * srcRows + row);
    }
    unpackedResult = result;
    switch (origType) {
    case 4:
    case 13:
        HUnlock(result);
        err = ObjToPackedBool(&result);
        if (err)
            goto done;
        DisposeValue(unpackedResult);
        break;
    case 12:
    case 14:
        HUnlock(result);
        err = ObjToPictureBitmap(&result);
        if (err)
            goto done;
        DisposeValue(unpackedResult);
    }
finish:
    HUnlock(b);
    HUnlock(result);
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long PrimDyadicTranspose()
{
    APLValueHandle a;
    APLValueHandle aOrig;
    APLValueHandle b;
    long err;
    long n;
    long io;

    err = PeekValue(&a, 0L);
    if (err)
        return err;
    if ((*a)->rank != 1)
        return 8;
    n = ValueCount(a);
    err = PeekValue(&b, 1L);
    if (err)
        return err;
    if ((*b)->rank != n)
        return 9;
    if (n > 2)
        return 17;
    aOrig = a;
    err = ObjToInteger(&a);
    if (err)
        return err;
    err = PopAndDispose();
    if (err)
        goto out2;
    io = CurTask.quadIO;
    if (n == 2) {
        if ((*a)->shape[1] == io && (*a)->shape[2] == io + 1)
            err = 0;
        else if ((*a)->shape[1] == io + 1 && (*a)->shape[2] == io)
            err = PrimMonadicTranspose();
        else
            err = 12;
    } else if (n == 1) {
        if ((*a)->shape[1] == io)
            err = PrimMonadicTranspose();
        else
            err = 12;
    }
out2:
    if (aOrig != a)
        DisposeValue(a);
    return err;
}

long PrimToPicture()
{
    APLValueHandle b;
    APLValueHandle bOrig;
    long err;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    switch ((*b)->type) {
    case 13:
        (*b)->type = 14;
    case 12:
    case 14:
        return 0;
    }
    bOrig = b;
    err = ObjToPictureBitmap(&b);
    if (err)
        return err;
    PopAndDispose();
    err = PushValue(b);
    return err;
}
