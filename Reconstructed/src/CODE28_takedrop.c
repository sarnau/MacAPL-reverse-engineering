/* CODE 28 - take and drop (dyadic ↑ and ↓).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * A (the counts) is the top of the value stack, B the item below it. Both
 * convert A with ObjToInteger, copy B row by row (the rows of the last
 * axis), with BlockMove or, for packed bits, bit by bit.
 */
#include "MacAPL.h"

/* A↑B: |A[i]| elements along axis i, from the end when A[i] is negative;
   over-take pads with blanks, zeros or clear bits. ($1C0000) */
APLError PrimDyadicTake(void)
{
    long *counts;
    void *dst, *src;
    unsigned long srcBit, dstBit;
    long isBits;
    unsigned long rightRank;
    long rows, gap;
    unsigned long rowBytes;
    long resultRank, elemSize, offset, n, i;
    unsigned long stride, resultCount;
    APLError err;
    APLValueHandle result, leftOrig, right, left;

    isBits = 0;
    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank > 1)
        return errRank;
    rightRank = (*right)->rank;
    /* one count per axis, unless B has at most one element */
    if (ValueCount(right) > 1)
        if (ValueCount(left) != (long)rightRank)
            return errRank;
    leftOrig = left;
    if ((err = ObjToInteger(&left)) != errNone)
        return err;
    HLock((Handle)left);
    counts = (long *)VData(*left);

    resultCount = 1;
    resultRank = ValueCount(left);
    for (i = 0; i < resultRank; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        resultCount *= n;
    }
    /* the rows to copy: the overlap of A and B on all but B's last axis */
    rows = 1;
    for (i = 0; i < (long)rightRank - 1; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        offset = (*right)->rank != 0 ? VShape(*right)[i] : 1;    /* B's length */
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
    if ((err = NewValue(&result, NULL, (*right)->type, resultRank, resultCount)) != errNone)
        goto done;
    HLock((Handle)right);
    HLock((Handle)result);
    for (i = 0; i < resultRank; i++) {
        n = counts[i];
        if (n < 0)
            n = -n;
        VShape(*result)[i] = n;
    }
    if (resultCount == 0)
        goto done;

    /* fill the result, for an over-take */
    elemSize = (signed char)gElemSize[(*result)->type];
    i = resultCount;
    dst = VData(*result);
    switch ((*right)->type) {
    case tChar:
        while (i-- != 0) {
            *(char *)dst = ' ';
            dst = (char *)dst + 1;
        }
        break;
    case tInt:
        while (i-- != 0) {
            *(long *)dst = 0;
            dst = (long *)dst + 1;
        }
        break;
    case tFloat:
        while (i-- != 0) {
            *(extended *)dst = 0.0;
            dst = (extended *)dst + 1;
        }
        break;
    case tByteBool:
        while (i-- != 0) {
            *(char *)dst = 0;
            dst = (char *)dst + 1;
        }
        break;
    case tBits:
    case tPictureBits: {
        /* The ANALYSIS.md row says this port lies below the stack frame; it
           doesn't: the block-local port is allocated on entry to the block
           (adda.w #-$6C,SP at $1C039E), so SP is below it during the calls */
        GrafPort port;

        isBits = -1;
        ((BitMap *)dst)->baseAddr = (Ptr)dst + 14;
        OpenPort(&port);
        SetPortBits((BitMap *)dst);
        EraseRect(&port.portRect);
        ClosePort(&port);
        break;
    }
    case tNested:
        err = errNotInThisVersion;      /* ($1C03DA) */
        goto done;
    default:
        err = errDomain;
        goto done;
    }

    /* the offset into B of the first element taken, in elements; negative
       when an over-take from the end skips the start of the result */
    offset = 0;
    for (n = 0; n < resultRank; n++) {
        stride = 1;
        /* BUG: reads B's shape[i] up to A's length, with no guard for a scalar or
           short B ($1C0470) */
        for (i = n + 1; i < resultRank; i++)
            stride *= (unsigned long)VShape(*right)[i];
        i = counts[n];
        if (i < 0)
            offset += stride * (((*right)->rank != 0 ? VShape(*right)[n] : 1) + i);
    }
    /* [I] only the last axis is adjusted between rows, so an over-take on a
       middle axis of a rank-3 array misplaces rows */
    rowBytes = VShape(*result)[resultRank - 1];
    i = (*right)->rank != 0 ? VShape(*right)[resultRank - 1] : 1;
    gap = i - rowBytes;                 /* B's row minus the result's row */
    if ((long)rowBytes > i)
        rowBytes = i;
    rowBytes = elemSize * rowBytes;
    gap = elemSize * gap;
    dst = VData(*result);
    src = VData(*right);
    if (!isBits) {
        if (offset < 0) {
            dst = (char *)dst + -offset * elemSize;
            offset = 0;
        }
        src = (char *)src + elemSize * offset;
        while (rows-- != 0) {
            BlockMove(src, dst, rowBytes);
            src = (char *)src + rowBytes;
            dst = (char *)dst + rowBytes;
            if (gap > 0)
                src = (char *)src + gap;
            else
                dst = (char *)dst - gap;
        }
    } else {
        if (offset < 0) {
            dstBit = -offset * elemSize;
            offset = 0;
        } else
            dstBit = 0;
        srcBit = elemSize * offset;
        while (rows-- != 0) {
            stride = rowBytes;
            while (stride-- != 0) {
                long bit = GetBit((BitMap *)src, srcBit++);
                SetBit((BitMap *)dst, dstBit++, bit);
            }
            if (gap > 0)
                srcBit += gap;
            else
                dstBit -= gap;
        }
    }

done:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    HUnlock((Handle)result);
    if (left != leftOrig)
        DisposeValue(left);
    if (err == errNone && result != NULL) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

/* A↓B: one count per axis of B; the result keeps max(0, shape - |count|)
   elements along each axis. ($1C072C)
   The pragmas quiet the modern compiler about n and skipBytes, which the
   binary also leaves unset on paths where they aren't used. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
APLError PrimDyadicDrop(void)
{
    unsigned long dstBit, srcBit;
    long *counts;
    void *dst, *src;
    long rows;
    unsigned long skipBytes;
    long rowBytes;
    unsigned long rank;
    long elemSize, leftCount, offset, n, j;
    unsigned long stride;
    unsigned long resultCount;
    APLError err;
    APLValueHandle result, leftOrig, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank > 1)
        return errRank;
    if ((*right)->rank != ValueCount(left))
        return errRank;                 /* no scalar extension of A */
    leftOrig = left;
    if ((err = ObjToInteger(&left)) != errNone)
        return err;
    HLock((Handle)left);
    counts = (long *)VData(*left);
    resultCount = 1;
    leftCount = ValueCount(left);
    for (j = 0; j < leftCount; j++) {
        n = *counts++;
        if (n < 0)
            n = -n;
        n = VShape(*right)[j] - n;
        if (n < 0)
            n = 0;
        resultCount *= n;
    }
    rank = (*right)->rank;
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = n;              /* the last axis */
    if ((err = NewValue(&result, NULL, (*right)->type, rank, resultCount)) != errNone)
        goto done;
    HLock((Handle)right);
    HLock((Handle)result);
    counts = (long *)VData(*left);
    for (j = 0; j < leftCount; j++) {
        n = *counts++;
        if (n < 0)
            n = -n;
        n = VShape(*right)[j] - n;
        if (n < 0)
            n = 0;
        VShape(*result)[j] = n;
    }
    if (resultCount == 0)
        goto done;

    counts = (long *)VData(*left);
    offset = 0;
    for (n = 0; n < (long)rank; n++) {
        stride = 1;
        for (j = n + 1; j < (long)rank; j++)
            stride *= (unsigned long)VShape(*right)[j];
        /* BUG: adds count x stride only for counts <= 0 ($1C0A16) and the counts are
           never negated, so 2↓1 2 3 4 5 gives 1 2 3 (APL: 3 4 5) and ¯2↓ starts
           two elements before the data, in the header */
        offset += (counts[n] > 0 ? 0 : counts[n]) * (long)stride;
    }
    elemSize = (signed char)gElemSize[(*result)->type];
    rowBytes = VShape(*result)[rank - 1];
    rows = (long)resultCount / rowBytes;
    rowBytes = elemSize * rowBytes;
    /* BUG: the skip between rows is the result's shape[rank-2] instead of the
       number of elements dropped from each row ($1C0AB0), so matrices are
       scrambled; for a vector it is never set, but then there is one row */
    if ((long)rank > 1)
        skipBytes = (unsigned long)VShape(*result)[rank - 2] * elemSize;
    src = VData(*right);
    dst = VData(*result);
    switch ((*result)->type) {
    case tBits:
    case tPictureBits:
        /* no skip between rows at all */
        dstBit = 0;
        srcBit = elemSize * offset;
        while (rows-- != 0) {
            stride = rowBytes;
            while (stride-- != 0) {
                long bit = GetBit((BitMap *)src, srcBit++);
                SetBit((BitMap *)dst, dstBit++, bit);
            }
        }
        break;
    default:
        src = (char *)src + elemSize * offset;
        while (rows-- != 0) {
            BlockMove(src, dst, rowBytes);
            src = (char *)src + rowBytes + skipBytes;
            dst = (char *)dst + rowBytes;
        }
        break;
    }

done:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    HUnlock((Handle)result);
    if (left != leftOrig)
        DisposeValue(left);
    if (err == errNone && result != NULL) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}
#pragma GCC diagnostic pop
