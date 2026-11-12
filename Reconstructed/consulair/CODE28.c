/* CODE 28 header placeholder */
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
