/* CODE 39 - compress (A/B) and expand (A\B) along the last axis.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * A goes through ObjToByteBool, which rejects anything but 0 and 1, so
 * there is no replicate. Packed-bit data is compressed as byte booleans and
 * packed again at the end; expand has no such step and gives DOMAIN ERROR.
 */
#include "MacAPL.h"

/* A/B: A is a scalar or a vector, one boolean per element of B's last axis.
   ($270000) */
APLError PrimCompress(void)
{
    char *dst, *src, *mask;
    unsigned long origType;
    long leftCount, cycle, i;
    long ones, rightRank;               /* signed: ones += *mask sign-extends */
    unsigned long count;                /* unsigned (LMULU) */
    long elemSize, step;
    APLError err;
    APLValueHandle result, leftOrig, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank > 1)
        return errRank;
    if ((*right)->rank == 0)
        return errRank;
    leftOrig = left;
    result = NULL;
    if ((err = ObjToByteBool(&left)) != errNone)
        return err;
    /* (the binary also saves B's handle here, in a slot it never reads) */
    origType = (*right)->type;
    switch (origType) {
    case tBits:
    case tPictureBits:
        /* BUG: this byte-boolean copy of B is never freed */
        if ((err = ObjToByteBool(&right)) != errNone)
            goto done;
        break;
    }

    rightRank = (*right)->rank;
    leftCount = cycle = step = ValueCount(left);
    if (step == 1) {
        /* a single boolean is used for every element */
        step = 0;
        /* BUG (new): reads the byte at +$10, the data only for a scalar
           A; for a one-element vector (,1) it is the high byte of the length, 0,
           so ones is 0 while the copy loop below still copies every element of
           B, past the end of the empty result ($270118) */
        ones = ((APLScalar *)*left)->v.c ? VShape(*right)[rightRank - 1] : 0;
    } else {
        if (step != VShape(*right)[rightRank - 1]) {
            err = errLength;
            goto done;
        }
        HLock((Handle)left);
        mask = VData(*left);
        ones = 0;
        while (step--)
            ones += *mask++;
        step = 1;
        HUnlock((Handle)left);
    }

    count = ones;
    for (i = 0; i < rightRank - 1; i++)
        count = VShape(*right)[i] * count;
    if (rightRank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(*right)[rightRank - 1];
    if ((err = NewValue(&result, NULL, (*right)->type, rightRank, count)) != errNone)
        goto done;
    for (i = 0; i < rightRank - 1; i++)
        VShape(*result)[i] = VShape(*right)[i];
    VShape(*result)[i] = ones;

    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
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
        if (--cycle == 0) {             /* next row: back to the mask's start */
            cycle = leftCount;
            mask = VData(*left);
        }
    }

done:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    if (result)
        HUnlock((Handle)result);
    if (leftOrig != left)
        DisposeValue(left);
    if (err != errNone) {
        if (result)
            DisposeValue(result);
        return err;
    }

    /* Booleans go back to packed bits (a byte-boolean B too) */
    switch (origType) {
    case tByteBool:
    case tBits:
        leftOrig = result;
        err = ObjToPackedBool(&result);
        /* BUG: frees the new packed result (pushed below) instead of the byte
           result, which leaks; the conversion's error is returned but the
           result is pushed anyway */
        DisposeIfTemp(result);
        break;
    case tPict:
    case tPictureBits:
        leftOrig = result;
        err = ObjToPictureBitmap(&result);
        DisposeIfTemp(result);          /* BUG: the same */
        break;
    }
    PopAndDispose();
    PopAndDispose();
    PushValue(result);
    return err;
}

/* A\B: A a boolean vector with one 1 per element of B's last axis; each 0
   inserts a fill element (blank or zero). ($2704AC) */
APLError PrimExpand(void)
{
    struct {                            /* two adjacent locals in the frame */
        long fill;                      /* A6-$58 */
        extended zeroX;                 /* A6-$54 */
    } f;
    char *dst, *src, *mask;
    unsigned long leftCount, cycle;
    long i;
    long ones, rightRank;               /* signed: ones += *mask sign-extends */
    unsigned long count;                /* unsigned (LMULU) */
    long elemSize, step;
    APLError err;
    APLValueHandle result, leftOrig, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank > 1)
        return errRank;
    if ((*right)->rank == 0)
        return errRank;
    leftOrig = left;
    result = NULL;
    if ((err = ObjToByteBool(&left)) != errNone)
        return err;

    rightRank = (*right)->rank;
    leftCount = cycle = step = ValueCount(left);
    HLock((Handle)left);
    mask = VData(*left);
    ones = 0;
    while (step--)
        ones += *mask++;
    step = 1;
    HUnlock((Handle)left);
    if (ones != VShape(*right)[rightRank - 1]) {
        err = errLength;
        goto done;
    }

    count = leftCount;
    for (i = 0; i < rightRank - 1; i++)
        count = VShape(*right)[i] * count;
    if (rightRank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(*right)[rightRank - 1];
    if ((err = NewValue(&result, NULL, (*right)->type, rightRank, count)) != errNone)
        goto done;
    for (i = 0; i < rightRank - 1; i++)
        VShape(*result)[i] = VShape(*right)[i];
    VShape(*result)[i] = leftCount;

    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
    elemSize = gElemSize[(*right)->type];
    mask = VData(*left);
    src = VData(*right);
    dst = VData(*result);
    switch ((*right)->type) {
    case tChar:
        f.fill = 0x20202020;              /* blanks */
        break;
    case tInt:
    case tByteBool:
        f.fill = 0;
        break;
    case tFloat:
        /* BUG: the zero goes into zeroX but the fill is copied from &fill below,
           so a float fill is 4 uninitialized bytes of fill and 6 of zeroX:
           1 0 1\1.5 2.5 has a garbage middle element */
        f.zeroX = 0.0;
        break;
    default:
        err = errDomain;
        goto done;
    }

    count = ValueCount(result);
    while (count--) {
        if (*mask) {
            BlockMove(src, dst, elemSize);
            src += elemSize;
        } else
            BlockMove(&f.fill, dst, elemSize);
        dst += elemSize;
        mask += step;
        if (--cycle == 0) {
            cycle = leftCount;
            mask = VData(*left);
        }
    }

done:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    if (result)
        HUnlock((Handle)result);
    if (leftOrig != left)
        DisposeValue(left);
    if (err == errNone) {
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    } else if (result)
        DisposeValue(result);
    return err;
}

/* An orphan "not available" entry: no jump-table entry and no caller.
   ($2708F0) */
APLError StubNotAvailable5(void)
{
    return errNotInThisVersion;
}
