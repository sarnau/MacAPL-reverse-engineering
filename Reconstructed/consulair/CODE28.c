/* CODE 28 (PrimDyadicTake and PrimDyadicDrop, dyadic take and drop) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 3150 bytes of the
 * segment (code and the 10-byte extended 0.0 literal after it), 2792 decided by the
 * compiler and identical, 358 filled in by the linker (154 fields: jump-table calls,
 * A5 offsets of gScalarExtent/gElemSize and LMULS/LMULU/LDIVS, label displacements),
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE28.c 28
 *
 * Same behaviour as src/CODE28_takedrop.c, bugs included: the exact form confirms the
 * drop bugs of ANALYSIS.md as written in the source, not as a compiler artefact
 * (offset += (counts[n] > 0 ? 0 : counts[n]) * (long)stride, with the counts never
 * negated; skipBytes from the result's shape[rank-2]; no skip in the bit case), and
 * take's unguarded (*right)->shape[i] up to A's length. What the exact form showed:
 *  - both functions declare the same list of locals in the same order (from A6-$C:
 *    left, right, leftOrig, an unused long, result, err, resultCount, an unused long,
 *    stride, the loop index, n, offset, leftCount, elemSize, the rank, rowBytes,
 *    gap/skipBytes, rows, ...): the two holes at A6-$18 and A6-$28 are in both, and
 *    drop has a third unused long at the end (link -$90); none is register;
 *  - resultCount, rowBytes and the ranks are signed longs (LMULS, LDIVS, bge/ble):
 *    the (long) casts of src/ are not in the source; stride is unsigned (LMULU), and
 *    only drop casts it, (long)stride, to get LMULS;
 *  - the products are written with the factors the other way round from src/:
 *    rowBytes * elemSize, gap * elemSize, offset * elemSize, elemSize * -offset,
 *    elemSize * (unsigned long)shape[rank - 2], stride * (i + (rank ? shape[n] : 1));
 *  - the over-take offset loop is 'i = counts[n]; if (i >= 0) continue;' (a blt over
 *    a jmp to the increment), then the += unconditionally;
 *  - drop tests ValueCount(left) != (*right)->rank (call first, cmp.l d0,d1);
 *  - take's fill switch has its bodies in the order tInt, tByteBool, tFloat, tChar,
 *    tBits/tPictureBits (13, 14: a block with the GrafPort, allocated on entry to
 *    the block), tNested (6: err = 17; goto done;), default (err = 12; goto done; -
 *    no break, yet the last case still gets a second jmp before the jump table);
 *    drop's switch has default first, then case 13: case 14:, both ending in break;
 *  - 'while (i--)' throughout; dst/src are char * stepped by 1, 4, 10; the bits are
 *    copied as one expression, SetBit(dst, dstBit++, GetBit(src, srcBit++)) (no
 *    local for the bit);
 *  - the end is if (!err && result) (the && is materialised in d0.b and tested);
 *  - Consulair's labels are file-wide: a second 'done:' is "Label used more than
 *    once", so drop's label has another name (done2 here; the original is unknown).
 * The declarations below are only what CODE 28 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tNested 6, tBits 13, tPictureBits 14,
 * errRank 8, errDomain 12, errNotInThisVersion 17).
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct GrafPort {
    short device;
    BitMap portBits;
    Rect portRect;                      /* +$10 */
    char rest[108 - 24];
} GrafPort;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long gScalarExtent;
extern char gElemSize[16];
extern long PeekValue();
extern long ValueCount();
extern long ObjToInteger();
extern long NewValue();
extern long DisposeValue();
extern long PopAndDispose();
extern long PushValue();
extern long GetBit();
extern long SetBit();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimDyadicTake()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    long unused1;
    APLValueHandle result;
    long err;
    long resultCount;
    long unused2;
    unsigned long stride;
    long i;
    long n;
    long offset;
    long leftCount;
    long elemSize;
    long resultRank;
    long rowBytes;
    long gap;
    long rows;
    long rightRank;
    long isBits;
    unsigned long dstBit;
    unsigned long srcBit;
    char *src;
    char *dst;
    long *counts;

    isBits = 0;
    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    if ((*left)->rank > 1)
        return 8;
    rightRank = (*right)->rank;
    if (ValueCount(right) > 1)
        if (ValueCount(left) != rightRank)
            return 8;
    leftOrig = left;
    err = ObjToInteger(&left);
    if (err)
        return err;
    HLock(left);
    counts = (long *)VData(*left);
    resultCount = 1;
    leftCount = ValueCount(left);
    for (i = 0; i < leftCount; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        resultCount *= n;
    }
    rows = 1;
    for (i = 0; i < rightRank - 1; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        offset = (*right)->rank ? (*right)->shape[i] : 1;
        rows *= n > offset ? offset : n;
    }
    resultRank = ValueCount(left);
    if (resultRank == 0)
        gScalarExtent = 1;
    else {
        gScalarExtent = counts[resultRank - 1];
        if (gScalarExtent < 0)
            gScalarExtent = -gScalarExtent;
    }
    err = NewValue(&result, 0, (*right)->type, resultRank, resultCount);
    if (err)
        goto done;
    HLock(right);
    HLock(result);
    for (i = 0; i < resultRank; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        (*result)->shape[i] = n;
    }
    if (resultCount == 0)
        goto done;
    elemSize = gElemSize[(*result)->type];
    i = resultCount;
    dst = VData(*result);
    switch ((*right)->type) {
    case 2:
        while (i--) {
            *(long *)dst = 0;
            dst += 4;
        }
        break;
    case 4:
        while (i--) {
            *dst = 0;
            dst++;
        }
        break;
    case 3:
        while (i--) {
            *(extended *)dst = 0.0;
            dst += 10;
        }
        break;
    case 1:
        while (i--) {
            *dst = ' ';
            dst++;
        }
        break;
    case 13:
    case 14: {
        GrafPort port;

        isBits = -1;
        ((BitMap *)dst)->baseAddr = dst + 14;
        OpenPort(&port);
        SetPortBits((BitMap *)dst);
        EraseRect(&port.portRect);
        ClosePort(&port);
        break;
    }
    case 6:
        err = 17;
        goto done;
    default:
        err = 12;
        goto done;
    }
    offset = 0;
    for (n = 0; n < resultRank; n++) {
        stride = 1;
        for (i = n + 1; i < resultRank; i++)
            stride *= (*right)->shape[i];
        i = counts[n];
        if (i >= 0)
            continue;
        offset += stride * (i + ((*right)->rank ? (*right)->shape[n] : 1));
    }
    rowBytes = (*result)->shape[resultRank - 1];
    i = (*right)->rank ? (*right)->shape[resultRank - 1] : 1;
    gap = i - rowBytes;
    if (rowBytes > i)
        rowBytes = i;
    rowBytes = rowBytes * elemSize;
    gap = gap * elemSize;
    dst = VData(*result);
    src = VData(*right);
    if (!isBits) {
        if (offset < 0) {
            dst += elemSize * -offset;
            offset = 0;
        }
        src += offset * elemSize;
        while (rows--) {
            BlockMove(src, dst, rowBytes);
            src += rowBytes;
            dst += rowBytes;
            if (gap > 0)
                src += gap;
            else
                dst -= gap;
        }
    } else {
        if (offset < 0) {
            dstBit = elemSize * -offset;
            offset = 0;
        } else
            dstBit = 0;
        srcBit = offset * elemSize;
        while (rows--) {
            stride = rowBytes;
            while (stride--)
                SetBit(dst, dstBit++, GetBit(src, srcBit++));
            if (gap > 0)
                srcBit += gap;
            else
                dstBit -= gap;
        }
    }
done:
    HUnlock(left);
    HUnlock(right);
    HUnlock(result);
    if (left != leftOrig)
        DisposeValue(left);
    if (!err && result) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

long PrimDyadicDrop()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle leftOrig;
    long unused1;
    APLValueHandle result;
    long err;
    long resultCount;
    long unused2;
    unsigned long stride;
    long j;
    long n;
    long offset;
    long leftCount;
    long elemSize;
    long rank;
    long rowBytes;
    unsigned long skipBytes;
    long rows;
    char *src;
    char *dst;
    long *counts;
    unsigned long srcBit;
    unsigned long dstBit;
    long unused3;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    if ((*left)->rank > 1)
        return 8;
    if (ValueCount(left) != (*right)->rank)
        return 8;
    leftOrig = left;
    err = ObjToInteger(&left);
    if (err)
        return err;
    HLock(left);
    counts = (long *)VData(*left);
    resultCount = 1;
    leftCount = ValueCount(left);
    for (j = 0; j < leftCount; j++) {
        n = *counts++;
        if (n < 0)
            n = -n;
        n = (*right)->shape[j] - n;
        if (n < 0)
            n = 0;
        resultCount *= n;
    }
    rank = (*right)->rank;
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = n;
    err = NewValue(&result, 0, (*right)->type, rank, resultCount);
    if (err)
        goto done2;
    HLock(right);
    HLock(result);
    counts = (long *)VData(*left);
    for (j = 0; j < leftCount; j++) {
        n = *counts++;
        if (n < 0)
            n = -n;
        n = (*right)->shape[j] - n;
        if (n < 0)
            n = 0;
        (*result)->shape[j] = n;
    }
    if (resultCount == 0)
        goto done2;
    counts = (long *)VData(*left);
    offset = 0;
    for (n = 0; n < rank; n++) {
        stride = 1;
        for (j = n + 1; j < rank; j++)
            stride *= (*right)->shape[j];
        offset += (counts[n] > 0 ? 0 : counts[n]) * (long)stride;
    }
    elemSize = gElemSize[(*result)->type];
    rowBytes = (*result)->shape[rank - 1];
    rows = resultCount / rowBytes;
    rowBytes = rowBytes * elemSize;
    if (rank > 1)
        skipBytes = elemSize * (unsigned long)(*result)->shape[rank - 2];
    src = VData(*right);
    dst = VData(*result);
    switch ((*result)->type) {
    default:
        src += offset * elemSize;
        while (rows--) {
            BlockMove(src, dst, rowBytes);
            src += rowBytes + skipBytes;
            dst += rowBytes;
        }
        break;
    case 13:
    case 14:
        dstBit = 0;
        srcBit = offset * elemSize;
        while (rows--) {
            stride = rowBytes;
            while (stride--)
                SetBit(dst, dstBit++, GetBit(src, srcBit++));
        }
        break;
    }
done2:
    HUnlock(left);
    HUnlock(right);
    HUnlock(result);
    if (left != leftOrig)
        DisposeValue(left);
    if (!err && result) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}
