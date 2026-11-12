/* CODE 39 (PrimCompress A/B, PrimExpand A\B, and an orphan "not available" stub) in
 * the form Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 2312 bytes of
 * the segment, 2060 decided by the compiler and identical, 252 filled in by the linker
 * (101 fields: jump-table calls, A5 offsets of gScalarExtent/gElemSize, label
 * displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE39.c 39
 *
 * Same behaviour as src/CODE39_compress.c, bugs included ((,1)/B reads the byte at +$10,
 * the float expand fill copied from &fill, the leaked byte-boolean copies). What the
 * exact form showed:
 *  - labels are file-scoped: a second 'done:' in the file is "Label used more than
 *    once", so PrimExpand's exit label has another name;
 *  - the chain is step = cycle = leftCount = ValueCount(left) (stored innermost first:
 *    leftCount, cycle, step);
 *  - ones is a signed long: with unsigned long, ones += *mask++ zero-extends the char
 *    (andi.l #$FF) instead of ext.w/ext.l; rightRank is a signed long (the loops
 *    i < rightRank - 1 compare signed); count is unsigned (LMULU), and the products are
 *    count *= (*right)->shape[i] (count = shape * count loads the operands swapped);
 *  - in PrimExpand the length is set as ones = cycle; count = ones; (not leftCount, not
 *    a chain) and the result's last axis is ones;
 *  - switch (origType = (*right)->type) with no default; its last case ends in
 *    'if (err) goto done;' with no break (a last case always gets one jmp to the end,
 *    a break adds a second); the final switch's last case does end in break; the
 *    expand type switch's default is 'err = 12; goto out;' (no break), bodies in the
 *    order 2/4, 3, 1, default;
 *  - B's handle is saved in rightOrig (A6-$1C) and never read; leftOrig is reused as a
 *    dead store before the packing; PushValue's result is not stored;
 *  - the end is one return: if (!err) {...} else if (result) DisposeValue(result);
 *  - PrimExpand has a 2-byte hole between dst and zeroX (an unused short), and fill is
 *    declared after zeroX (link -$80); zeroX = 0.0 copies a literal after the code;
 *  - gElemSize is read as signed char (ext.w/ext.l); no local is register.
 * Constants with the binary's values: tChar 1, tInt 2, tFloat 3, tByteBool 4, tPict 12,
 * tBits 13, tPictureBits 14, errRank 8, errLength 9, errDomain 12,
 * errNotInThisVersion 17.
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long gScalarExtent;
extern char gElemSize[16];
extern long PeekValue();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long DisposeIfTemp();
extern long PopAndDispose();
extern long PushValue();
extern long ObjToByteBool();
extern long ObjToPackedBool();
extern long ObjToPictureBitmap();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimCompress()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    APLValueHandle result;
    APLValueHandle rightOrig;
    long err;
    long step;
    long elemSize;
    long rightRank;
    unsigned long count;
    long ones;
    long i;
    long cycle;
    long leftCount;
    long origType;
    char *mask;
    char *src;
    char *dst;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    if ((*left)->rank > 1)
        return 8;
    if (!(*right)->rank)
        return 8;
    leftOrig = left;
    result = 0;
    err = ObjToByteBool(&left);
    if (err)
        return err;
    rightOrig = right;
    switch (origType = (*right)->type) {
    case 13:
    case 14:
        err = ObjToByteBool(&right);
        if (err)
            goto done;
    }
    rightRank = (*right)->rank;
    step = cycle = leftCount = ValueCount(left);
    if (step == 1) {
        step = 0;
        ones = *((char *)*left + 0x10) ? (*right)->shape[rightRank - 1] : 0;
    } else {
        if (step != (*right)->shape[rightRank - 1]) {
            err = 9;
            goto done;
        }
        HLock(left);
        mask = VData(*left);
        ones = 0;
        while (step--)
            ones += *mask++;
        step = 1;
        HUnlock(left);
    }
    count = ones;
    for (i = 0; i < rightRank - 1; i++)
        count *= (*right)->shape[i];
    if (!rightRank)
        gScalarExtent = 1;
    else
        gScalarExtent = (*right)->shape[rightRank - 1];
    err = NewValue(&result, 0, (*right)->type, rightRank, count);
    if (err)
        goto done;
    for (i = 0; i < rightRank - 1; i++)
        (*result)->shape[i] = (*right)->shape[i];
    (*result)->shape[i] = ones;
    HLock(left);
    HLock(right);
    HLock(result);
    elemSize = gElemSize[(*right)->type];
    mask = VData(*left);
    src = VData(*right);
    dst = VData(*result);
    count = ValueCount(right);
    while (count--) {
        if (*mask) {
            BlockMove(src, dst, elemSize);
            dst += elemSize;
        }
        mask += step;
        src += elemSize;
        if (!--cycle) {
            cycle = leftCount;
            mask = VData(*left);
        }
    }
done:
    HUnlock(left);
    HUnlock(right);
    if (result)
        HUnlock(result);
    if (leftOrig != left)
        DisposeValue(left);
    if (!err) {
        switch (origType) {
        case 4:
        case 13:
            leftOrig = result;
            err = ObjToPackedBool(&result);
            DisposeIfTemp(result);
            break;
        case 12:
        case 14:
            leftOrig = result;
            err = ObjToPictureBitmap(&result);
            DisposeIfTemp(result);
            break;
        }
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    } else if (result)
        DisposeValue(result);
    return err;
}

long PrimExpand()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    APLValueHandle result;
    long err;
    long step;
    long elemSize;
    long rightRank;
    unsigned long count;
    long ones;
    long i;
    unsigned long cycle;
    unsigned long leftCount;
    char *mask;
    char *src;
    char *dst;
    short unused;
    extended zeroX;
    long fill;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    if ((*left)->rank > 1)
        return 8;
    if (!(*right)->rank)
        return 8;
    leftOrig = left;
    result = 0;
    err = ObjToByteBool(&left);
    if (err)
        return err;
    rightRank = (*right)->rank;
    step = cycle = leftCount = ValueCount(left);
    HLock(left);
    mask = VData(*left);
    ones = 0;
    while (step--)
        ones += *mask++;
    step = 1;
    HUnlock(left);
    if (ones != (*right)->shape[rightRank - 1]) {
        err = 9;
        goto out;
    }
    ones = cycle;
    count = ones;
    for (i = 0; i < rightRank - 1; i++)
        count *= (*right)->shape[i];
    if (!rightRank)
        gScalarExtent = 1;
    else
        gScalarExtent = (*right)->shape[rightRank - 1];
    err = NewValue(&result, 0, (*right)->type, rightRank, count);
    if (err)
        goto out;
    for (i = 0; i < rightRank - 1; i++)
        (*result)->shape[i] = (*right)->shape[i];
    (*result)->shape[i] = ones;
    HLock(left);
    HLock(right);
    HLock(result);
    elemSize = gElemSize[(*right)->type];
    mask = VData(*left);
    src = VData(*right);
    dst = VData(*result);
    switch ((*right)->type) {
    case 2:
    case 4:
        fill = 0;
        break;
    case 3:
        zeroX = 0.0;
        break;
    case 1:
        fill = 0x20202020;
        break;
    default:
        err = 12;
        goto out;
    }
    count = ValueCount(result);
    while (count--) {
        if (*mask) {
            BlockMove(src, dst, elemSize);
            src += elemSize;
        } else
            BlockMove(&fill, dst, elemSize);
        dst += elemSize;
        mask += step;
        if (!--cycle) {
            cycle = leftCount;
            mask = VData(*left);
        }
    }
out:
    HUnlock(left);
    HUnlock(right);
    if (result)
        HUnlock(result);
    if (leftOrig != left)
        DisposeValue(left);
    if (!err) {
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    } else if (result)
        DisposeValue(result);
    return err;
}

long StubNotAvailable5()
{
    return 17;
}
