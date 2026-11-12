/* CODE 40 - catenate: L,R along the last axis and L comma-bar R along the
 * first.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* L,R ($280000) */
APLError PrimCatenate(void)
{
    return CatenateAlongAxis(-1);
}

/* L comma-bar R ($280012) */
APLError PrimCatenateFirst(void)
{
    /* BUG: the copy loop of CatenateAlongAxis is only right for the last axis,
       so this scrambles matrices (two 2x3 matrices give a00 a01 b00 b01 ...) */
    return CatenateAlongAxis(0);
}

/* L,R along axis (-1 = the last). L is the top of the value stack, R the
   item below. The operands are brought to one type, the result shaped, and
   then filled row by row: for each row a chunk of L, then a chunk of R.
   ($280024) */
APLError CatenateAlongAxis(long axis)
{
    unsigned long resultCount;
    long rank;                          /* signed, like i, leftRank and rightRank; the counts and strides are unsigned (LMULU) */
    long resultType;
    unsigned long rows, rightChunk, leftChunk, rightStride, leftStride;
    long i;
    long leftRank, rightRank;
    APLError err;
    char *dst, *rightSrc, *leftSrc;
    APLValueHandle rightOrig, leftOrig, result, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    leftOrig = left;
    rightOrig = right;
    result = NULL;
    leftChunk = rightChunk = 0;     /* not in the binary: quiets gcc; every path that
                                       reaches the copy loop sets both */

    /* One type for both; the strides are the element sizes for now. */
    switch ((*left)->type) {
    case tChar:
        if ((*right)->type != tChar)
            return errDomain;
        rightStride = leftStride = 1;
        resultType = tChar;
        break;

    case tInt:
        switch ((*right)->type) {
        case tInt:
            rightStride = leftStride = 4;
            resultType = tInt;
            break;
        case tFloat:
            rightStride = leftStride = 10;
            /* BUG: converts L itself, so an integer variable becomes a float one */
            err = ObjToFloatInPlace(&left);
            resultType = tFloat;
            break;
        case tByteBool:
            rightStride = leftStride = 4;
            err = ObjToInteger(&right);
            resultType = tInt;
            break;
        case tBits:
        case tPictureBits:
            rightStride = leftStride = 4;
            err = ObjToInteger(&right);
            resultType = tInt;
            break;
        default:
            return errDomain;
        }
        break;

    case tFloat:
        /* whatever R is (ObjToFloatInPlace rejects what it can't convert) */
        rightStride = leftStride = 10;
        err = ObjToFloatInPlace(&right);    /* BUG: in place, as above */
        resultType = tFloat;
        break;

    case tByteBool:
        switch ((*right)->type) {
        case tInt:
            rightStride = leftStride = 4;
            err = ObjToInteger(&left);
            resultType = tInt;
            break;
        case tFloat:
            rightStride = leftStride = 10;
            err = ObjToFloatInPlace(&left);
            resultType = tFloat;
            break;
        case tByteBool:
            rightStride = leftStride = 1;
            resultType = tByteBool;
            break;
        case tBits:
        case tPictureBits:
            rightStride = leftStride = 1;
            err = ObjToByteBool(&right);
            resultType = tByteBool;
            break;
        default:
            return errDomain;
        }
        break;

    case tBits:
    case tPictureBits:
        /* Packed bits: try R as packed bits too and catenate the bitmaps; if R
           isn't boolean, widen L to R's type instead. */
        switch ((*right)->type) {
        case tInt:
            /* BUG: ObjToPackedBool's loose test also takes floats such as 0.7 */
            if ((err = ObjToPackedBool(&right)) != errNone) {
                if (err == errDomain) {
                    err = ObjToInteger(&left);
                    rightStride = leftStride = 4;
                    resultType = tInt;
                }
                goto converted;
            }
            break;
        case tFloat:
            if ((err = ObjToPackedBool(&right)) != errNone) {
                if (err == errDomain) {
                    err = ObjToFloatInPlace(&left);
                    rightStride = leftStride = 10;
                    resultType = tFloat;
                }
                goto converted;
            }
            break;
        case tByteBool:
            if ((err = ObjToPackedBool(&right)) != errNone)
                goto converted;
            break;
        case tBits:
        case tPictureBits:
            break;
        default:
            return errDomain;
        }
        if ((err = CatenateBitMatrices(left, right, axis, &result)) == errNone)
            goto done;
        /* not two matrices: catenate them as byte booleans */
        rightStride = leftStride = 1;
        if ((err = ObjToByteBool(&left)) != errNone)
            goto done;
        err = ObjToByteBool(&right);
        resultType = tByteBool;
        SetWatchCursor();
        break;

    default:
        return errDomain;
    }

converted:
    if (err != errNone)
        goto done;

    if ((i = (*left)->rank) == 0) {
        if ((*right)->rank == 0) {
            /* scalar, scalar: a 2-vector */
            rightChunk = leftChunk = leftStride;
            rank = 1;
            rows = 1;
            axis = 0;
            rightStride = leftStride = 0;
            resultCount = 2;
            if ((err = NewValue(&result, NULL, resultType, rank, resultCount)) != errNone)
                goto done;
            VShape(*result)[0] = 2;
        } else {
            /* scalar, array: the scalar once per row */
            if (axis < 0)
                axis = (unsigned char)((*right)->rank - 1);
            leftChunk = leftStride;
            leftStride = 0;
            rightChunk = VShape(*right)[axis] * rightStride;
            rightStride = rightChunk;
            resultCount = 1;
            rows = 1;
            rank = (*right)->rank;
            for (i = 0; i < rank; i++) {
                if (i == axis)
                    resultCount = (VShape(*right)[i] + 1) * resultCount;
                else {
                    rows = VShape(*right)[i] * rows;
                    resultCount = VShape(*right)[i] * resultCount;
                }
            }
            if ((err = NewValue(&result, NULL, resultType, rank, resultCount)) != errNone)
                goto done;
            for (i = 0; i < rank; i++) {
                if (i == axis)
                    VShape(*result)[i] = VShape(*right)[i] + 1;
                else
                    VShape(*result)[i] = VShape(*right)[i];
            }
        }
    } else if ((*right)->rank == 0) {
        /* array, scalar */
        if (axis < 0)
            axis = (unsigned char)((*left)->rank - 1);
        rightChunk = rightStride;
        rightStride = 0;
        leftChunk = VShape(*left)[axis] * leftStride;
        leftStride = leftChunk;
        resultCount = 1;
        rows = 1;
        rank = (*left)->rank;
        for (i = 0; i < rank; i++) {
            if (i == axis)
                resultCount = (VShape(*left)[i] + 1) * resultCount;
            else {
                rows = VShape(*left)[i] * rows;
                resultCount = VShape(*left)[i] * resultCount;
            }
        }
        if ((err = NewValue(&result, NULL, resultType, rank, resultCount)) != errNone)
            goto done;
        for (i = 0; i < rank; i++) {
            if (i == axis)
                VShape(*result)[i] = VShape(*left)[i] + 1;
            else
                VShape(*result)[i] = VShape(*left)[i];
        }
    } else {
        /* array, array: the ranks may differ by one */
        i = (long)(*left)->rank - (long)(*right)->rank;
        if (i < -1 || i > 1) {
            err = errRank;
            goto done;
        }
        rank = (unsigned char)((*right)->rank + (i > 0));
        if (axis < 0)
            axis = rank - 1;
        resultCount = ValueCount(right) + ValueCount(left);
        if ((err = NewValue(&result, NULL, resultType, rank, resultCount)) != errNone)
            goto done;
        rows = 1;
        for (i = 0; i < rank; i++) {
            if (i == axis) {
                leftRank = (*left)->rank;
                rightRank = (*right)->rank;
                if (leftRank > rightRank) {
                    if (rightRank != 1) {
                        err = errNotInThisVersion;
                        goto done;
                    }
                    VShape(*result)[i] = VShape(*left)[i] + 1;
                    leftChunk = VShape(*left)[i] * leftStride;
                    rightChunk = rightStride;
                } else if (leftRank < rightRank) {
                    if (leftRank != 1) {
                        err = errNotInThisVersion;
                        goto done;
                    }
                    VShape(*result)[i] = VShape(*right)[i] + 1;
                    rightChunk = VShape(*right)[i] * rightStride;
                    leftChunk = leftStride;
                } else {
                    VShape(*result)[i] = VShape(*left)[i] + VShape(*right)[i];
                    leftChunk = VShape(*left)[i] * leftStride;
                    rightChunk = VShape(*right)[i] * rightStride;
                }
            } else {
                /* BUG: the dimensions are matched index by index, so for M comma-bar V
                   this reads V's shape[1], which is V's first data element */
                if (VShape(*left)[i] != VShape(*right)[i]) {
                    err = errLength;
                    goto done;
                }
                VShape(*result)[i] = VShape(*left)[i];
                rows = VShape(*left)[i] * rows;
            }
        }
        leftStride = leftChunk;
        rightStride = rightChunk;
    }

    if (err == errNone) {
        HLock((Handle)left);
        HLock((Handle)right);
        HLock((Handle)result);
        leftSrc = VData(*left);
        rightSrc = VData(*right);
        dst = VData(*result);
        /* rows is the product of ALL the non-axis dimensions, which is only the
           right layout for the last axis (see PrimCatenateFirst) */
        while (rows--) {
            BlockMove(leftSrc, dst, leftChunk);
            leftSrc += leftStride;
            dst += leftChunk;
            BlockMove(rightSrc, dst, rightChunk);
            rightSrc += rightStride;
            dst += rightChunk;
        }
        HUnlock((Handle)left);
        HUnlock((Handle)right);
        HUnlock((Handle)result);
    }

done:
    if (err == errNone) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    } else if (result)
        DisposeValue(result);
    if (left != leftOrig)
        DisposeValue(left);
    if (right != rightOrig)
        DisposeValue(right);
    return err;
}

/* Catenate two rank-2 packed-bit matrices with CopyBits; anything else is
   errNotInThisVersion, which the caller takes as "use byte booleans".
   ($280C5C) */
APLError CatenateBitMatrices(APLValueHandle left, APLValueHandle right, long axis, APLValueHandle *resultOut)
{
    Rect rect;
    GrafPort port;
    BitMap *resultBits, *rightBits, *leftBits;
    long resultType;
    long rows, cols;
    APLError err;
    APLValueHandle result;

    if (!((*left)->rank == 2 && (*right)->rank == 2))
        return errNotInThisVersion;
    /* BUG: set only when one operand is picture bits; for two tBits matrices
       NewValue gets whatever is left in this stack slot as the type */
    if ((*left)->type == tPictureBits || (*right)->type == tPictureBits)
        resultType = tPictureBits;

    switch (axis) {
    case 0:
        /* first axis: the columns must match, R goes below L */
        cols = VShape(*left)[1];
        if (cols != VShape(*right)[1])
            return errLength;
        rows = VShape(*left)[0] + VShape(*right)[0];
        gScalarExtent = cols;
        if ((err = NewValue(&result, NULL, resultType, 2, cols * rows)) != errNone)
            return err;
        VShape(*result)[0] = rows;
        VShape(*result)[1] = cols;
        break;
    case -1:
    case 1:
        /* last axis: the rows must match, R goes to the right of L */
        rows = VShape(*left)[0];
        if (rows != VShape(*right)[0])
            return errLength;
        cols = VShape(*left)[1] + VShape(*right)[1];
        gScalarExtent = cols;
        if ((err = NewValue(&result, NULL, resultType, 2, cols * rows)) != errNone)
            return err;
        VShape(*result)[0] = rows;
        VShape(*result)[1] = cols;
        break;
    default:
        return errRank;
    }

    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
    leftBits = VData(*left);            /* each value's data is a BitMap, then the bits */
    rightBits = VData(*right);
    resultBits = VData(*result);
    leftBits->baseAddr = (Ptr)(leftBits + 1);
    rightBits->baseAddr = (Ptr)(rightBits + 1);
    resultBits->baseAddr = (Ptr)(resultBits + 1);
    /* BUG: the current port is neither saved nor restored, so thePort is left
       pointing at this dead stack frame; the row padding bits aren't cleared */
    OpenPort(&port);
    rect = leftBits->bounds;
    CopyBits(leftBits, resultBits, &rect, &rect, srcCopy, NULL);
    rect = rightBits->bounds;
    if (axis == 0)
        OffsetRect(&rect, 0, leftBits->bounds.bottom);
    else
        OffsetRect(&rect, leftBits->bounds.right, 0);
    CopyBits(rightBits, resultBits, &rightBits->bounds, &rect, srcCopy, NULL);
    ClosePort(&port);
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    HUnlock((Handle)result);
    *resultOut = result;
    return err;
}
