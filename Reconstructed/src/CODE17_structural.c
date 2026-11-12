/* CODE 17 - structural ("mixed") primitives: rotate and reverse, transpose,
 * ravel, monadic iota, format, execute and to-picture, the stubs for the
 * functions that are not in this version, and an unreachable dyadic deal.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Rotate, reverse and transpose work on one byte per boolean element: a
 * packed (tBits, tPictureBits) or picture (tPict) argument is converted to
 * tByteBool first and the result packed again at the end.
 */
#include "MacAPL.h"

/* A ? B: deal A distinct integers from iota B. Nothing calls it: dyadic ?
   is classed as scalar, and SelectScalarKernel has no kernel for it. ($110000) */
APLError PrimDyadicDeal(void)
{
    APLValueHandle left, right, leftOrig, rightOrig, result;
    long count, range, io, pick;
    long *dst, *scan;
    extended rnd;
    APLError err;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if (ValueCount(left) != 1)
        return errDomain;
    if (ValueCount(right) != 1)
        return errDomain;
    leftOrig = left;
    rightOrig = right;
    if ((err = ObjToInteger(&left)) != errNone)
        return err;
    err = ObjToInteger(&right);
    result = NULL;
    if (err == errNone) {
        HLock((Handle)left);
        HLock((Handle)right);
        count = *(long *)VData(*left);
        range = *(long *)VData(*right);
        HUnlock((Handle)left);
        HUnlock((Handle)right);
        io = CurTask.quadIO;
        if (count > range || count < 0 || range < io)
            err = errDomain;
        else if ((err = NewValue(&result, NULL, tInt, 1, count)) == errNone) {
            VShape(*result)[0] = count;
            HLock((Handle)result);
            dst = VData(*result);
            while (count-- != 0) {
                /* (the binary tests *dst here and ignores the result) */
            retry:
                rnd = randomx(&CurTask.quadRL);
                pick = (long)rnd;
                pick = (pick - 1) % range + io;
                *dst = pick;
                /* draw again when the number was dealt before */
                for (scan = VData(*result); scan < dst; scan++)
                    if (pick == *scan)
                        goto retry;
                dst++;
            }
            HUnlock((Handle)result);
        }
    }
    if (left != leftOrig)
        DisposeValue(left);
    if (right != rightOrig)
        DisposeValue(right);
    if (err == errNone && result != NULL) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

/* A decode B: not in this version. ($1102EE) */
APLError PrimDecode(void)
{
    return errNotInThisVersion;
}

/* A encode B: not in this version. ($1102FC) */
APLError PrimEncode(void)
{
    return errNotInThisVersion;
}

/* Unreferenced. ($11030A) */
APLError StubNotAvailable1(void)
{
    return errNotInThisVersion;
}

/* Unreferenced. ($110318) */
APLError StubNotAvailable2(void)
{
    return errNotInThisVersion;
}

/* A rotate B along the last axis: A on top of the value stack, B below it.
   A is a scalar (every row by the same amount) or has one count per row. ($110326) */
APLError PrimDyadicRotate(void)
{
    APLValueHandle left, right, leftOrig, copy, unpacked;
    long origType, rank;
    long count, leftCount, lastLen, prod, elemSize, rowBytes, rows, i;
    long shift, leftward, leftStep;
    long *amounts;
    char *row;
    Ptr tmp;
    APLError err;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank > 1)
        return errRank;
    leftOrig = left;
    if ((err = ObjToInteger(&left)) != errNone)
        return err;

    switch (origType = (*right)->type) {
    case tByteBool:
        break;
    case tPict:
        if ((err = ObjToPackedBool(&right)) != errNone)
            return err;
        /* BUG: PopValue(&left) puts the original A back over its integer copy:
           float counts are then read as integers, and the copy leaks ($1103E4) */
        PopValue(&left);
        PopAndDispose();
        PushValue(right);
        PushValue(left);
        /* fall through */
    case tBits:
    case tPictureBits:
        if ((err = ObjToByteBool(&right)) != errNone)
            return err;
        PopValue(&left);        /* BUG: the same re-pop ($110420) */
        PopAndDispose();
        PushValue(right);
        PushValue(left);
        break;
    default:
        origType = tNone;
        break;
    }

    count = ValueCount(right);
    if (count <= 1) {
        /* nothing to rotate: drop A and leave B (a converted B stays byte-boolean) */
        err = PopAndDispose();
        goto done;
    }
    copy = right;
    err = ObjDeepCopy(&copy);   /* BUG: the error is not checked ($110492) */
    rank = (*copy)->rank;
    lastLen = VShape(*copy)[rank - 1];
    leftCount = ValueCount(left);
    if (leftCount < 1) {
        err = errLength;        /* BUG: the copy leaks ($1104D8) */
        goto done;
    }
    if (leftCount == 1)
        leftStep = 0;
    else {
        leftStep = 1;
        prod = 1;
        for (i = 0; i < rank - 1; i++)
            prod = (unsigned long)VShape(*copy)[i] * (unsigned long)prod;
        if (leftCount != prod) {
            err = errLength;    /* BUG: the copy leaks ($11054A) */
            goto done;
        }
    }
    elemSize = gElemSize[(*copy)->type];
    rows = count / lastLen;
    rowBytes = elemSize * lastLen;
    HLock((Handle)left);
    HLock((Handle)copy);
    amounts = VData(*left);
    row = VData(*copy);
    while (rows-- != 0) {
        shift = *amounts % lastLen;
        if (shift != 0) {
            if (shift > 0)
                leftward = -1;
            else {
                leftward = 0;
                shift = -shift;
            }
            tmp = NewPtr(elemSize * shift);
            if (tmp == NULL) {
                err = errWSFull;
                DisposeValue(copy);
                HUnlock((Handle)left);
                goto done;
            }
            if (leftward) {
                /* the first shift elements go to the end */
                BlockMove(row, tmp, elemSize * shift);
                BlockMove(row + elemSize * shift, row, (lastLen - shift) * elemSize);
                BlockMove(tmp, row + (lastLen - shift) * elemSize, elemSize * shift);
            } else {
                /* the last shift elements go to the front */
                BlockMove(row + (lastLen - shift) * elemSize, tmp, elemSize * shift);
                BlockMove(row, row + elemSize * shift, (lastLen - shift) * elemSize);
                BlockMove(tmp, row, elemSize * shift);
            }
            DisposePtr(tmp);
        }
        amounts += leftStep;
        row += rowBytes;
    }
    HUnlock((Handle)left);
    HUnlock((Handle)copy);
    PopAndDispose();            /* A */

    unpacked = copy;
    switch (origType) {
    case tByteBool:
    case tBits:
        if ((err = ObjToPackedBool(&copy)) != errNone)
            goto done;
        DisposeValue(unpacked);
        break;
    case tPict:
    case tPictureBits:
        if ((err = ObjToPictureBitmap(&copy)) != errNone)
            goto done;
        DisposeValue(unpacked);
        break;
    }
    if (right != copy) {
        PopAndDispose();
        err = PushValue(copy);
    }

done:
    /* PrimReverse, PrimReverseFirst and PrimMonadicTranspose branch here
       from their own frames (see there) */
    if (left != leftOrig)
        err = DisposeValue(left);   /* BUG: overwrites the error with errNone ($110832) */
    return err;
}

/* A rotate-first B. BUG: checks only that A has rank <= 1 and then calls the
   last-axis rotate, so 1 rotate-first M rotates each row; right for a vector. ($11083E) */
APLError PrimDyadicRotateFirst(void)
{
    APLValueHandle a;
    APLError err;

    if ((err = PeekValue(&a, 0)) != errNone)
        return err;
    if ((*a)->rank > 1)
        return errNotInThisVersion;
    return PrimDyadicRotate();
}

/* format B: display B into a new character value and make that a matrix. ($110880) */
APLError PrimMonadicFormat(void)
{
    APLValueHandle text;
    long savedOutputMode;
    Handle savedCapture;
    APLError err;

    if ((err = NewValue(&text, NULL, tChar, 1, 0)) != errNone)
        return err;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 6;                 /* output is appended to captureHandle */
    CurTask.captureHandle = (Handle)text;
    err = DisplayValue();
    PopAndDispose();
    if (err != errNone) {
        /* BUG: outputMode and captureHandle are not restored, so later output
           goes into the freed handle ($110910) */
        DisposeValue(text);
        return err;
    }
    (*text)->size = GetHandleSize((Handle)text);
    VShape(*text)[0] = GetHandleSize((Handle)text) - 0x14;
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    err = TextToCharMatrix(text);
    err = PushValue(text);
    return err;
}

/* iota B: the integers quadIO, quadIO+1, ... (B of them). ($11098E) */
APLError PrimMonadicIota(void)
{
    APLValueHandle b, result;
    unsigned long n;
    long v, *dst;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    if (ValueCount(b) != 1)
        return errDomain;
    result = b;
    if ((err = ObjToInteger(&result)) != errNone)
        return err;
    n = *(unsigned long *)VData(*result);   /* a negative B is not caught */
    if (result != b)
        DisposeValue(result);
    if ((err = NewValue(&result, NULL, tInt, 1, n)) != errNone)
        return err;
    VShape(*result)[0] = n;
    dst = VData(*result);
    v = CurTask.quadIO;
    while (n-- != 0)
        *dst++ = v++;
    PopAndDispose();
    PushValue(result);
    return err;
}

/* domino: not in this version. ($110AD6) */
APLError PrimDomino(void)
{
    return errNotInThisVersion;
}

/* ,B: a vector of B's elements. ($110AE4) */
APLError PrimRavel(void)
{
    APLValueHandle b, result;
    APLValue *srcObj, *dstObj;
    BitMap *bmHdr;
    long srcType, count;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    /* BUG: the type is read before the picture conversion, so ravel of a
       picture is a tPict holding bitmap data and skips the bitmap fix-up ($110B1C) */
    srcType = (*b)->type;
    if (srcType == tPict) {
        result = b;             /* (saved and never used) */
        if ((err = ObjToPictureBitmap(&b)) != errNone)
            return err;
        PopAndDispose();
        PushValue(b);
    }
    count = ValueCount(b);
    gScalarExtent = count;
    if ((err = NewValue(&result, NULL, srcType, 1, count)) != errNone)
        return err;
    srcObj = *b;
    dstObj = *result;
    VShape(dstObj)[0] = count;
    /* BUG: a bit matrix is copied with its rowBytes padding and then read as
       one row: wrong unless the column count is a multiple of 16 */
    BlockMove(VData(srcObj), VData(dstObj), dstObj->size - 0x14);
    switch (srcType) {
    case tBits:
    case tPictureBits:
        /* make the BitMap one row of count bits */
        bmHdr = (BitMap *)VData(dstObj);
        bmHdr->bounds.bottom = 1;
        bmHdr->bounds.right = (short)count;
        count = (((unsigned long)gScalarExtent >> 4) + ((gScalarExtent & 0xF) != 0)) * 2;
        if (count > 0x7FFF) {
            DisposeValue(result);
            return errLength;
        }
        bmHdr->rowBytes = (short)count;
        break;
    }
    PopAndDispose();
    PushValue(result);
    return errNone;
}

/* reverse B along the last axis. ($110CB8) */
APLError PrimReverse(void)
{
    APLValueHandle value, orig, unpacked;
    unsigned long rows;
    long origType, rank;
    long i, lastIndex, elemSize;
    unsigned char tmpElem[10];
    char *row, *lo, *hi;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    if (ValueCount(value) < 1)
        return errNone;

    switch (origType = (*value)->type) {
    case tByteBool:
        break;
    case tPict:
        if ((err = ObjToPackedBool(&value)) != errNone)
            return err;
        PopAndDispose();
        PushValue(value);
        /* fall through */
    case tBits:
    case tPictureBits:
        if ((err = ObjToByteBool(&value)) != errNone)
            return err;
        PopAndDispose();
        PushValue(value);
        break;
    default:
        origType = tNone;
        break;
    }

    orig = value;
    err = ObjDeepCopy(&value);  /* BUG: the error is not checked ($110D98) */
    rank = (*value)->rank;
    rows = 1;
    for (i = 0; i < rank - 1; i++)
        rows = (unsigned long)VShape(*value)[i] * rows;
    /* BUG: no rank-0 case: for a scalar shape slot 0 is the data, so reverse 5
       swaps 5 elements in a 1-element block ($110DFC) */
    lastIndex = VShape(*value)[i] - 1;
    elemSize = gElemSize[(*value)->type];
    HLock((Handle)value);
    row = VData(*value);
    while (rows-- != 0) {
        lo = row;
        hi = row + lastIndex * elemSize;
        while (hi + elemSize > lo) {
            BlockMove(lo, tmpElem, elemSize);
            BlockMove(hi, lo, elemSize);
            BlockMove(tmpElem, hi, elemSize);
            lo += elemSize;
            hi -= elemSize;
        }
        row += (lastIndex + 1) * elemSize;
    }
    HUnlock((Handle)value);

    unpacked = value;
    switch (origType) {
    case tByteBool:
    case tBits:
        if ((err = ObjToPackedBool(&value)) != errNone)
            goto rotateExit;
        DisposeValue(unpacked);
        break;
    case tPict:
    case tPictureBits:
        if ((err = ObjToPictureBitmap(&value)) != errNone)
            goto rotateExit;
        DisposeValue(unpacked);
        break;
    }
    if (value != orig) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;

rotateExit:
    /* The binary branches into PrimDyadicRotate's exit ($11081E), which runs on
       this frame: its left / leftOrig / err slots are value / unpacked / origType.
       In the original this is a plain 'goto' to rotate's label: Consulair's
       labels are file-wide, and it compiles a goto into another function
       without a word (consulair/CODE17.c).
       BUG: the original type number (4, 12, 13 or 14) is returned as the error,
       and the copy leaks */
    if (value != unpacked)
        origType = DisposeValue(value);
    return origType;
}

/* reverse B along the first axis: only vectors and bit matrices. ($110F80) */
APLError PrimReverseFirst(void)
{
    APLValueHandle value, orig, unpacked;
    unsigned long rows;
    long origType, rank;
    long i, lastIndex, elemSize;
    unsigned char tmpElem[10];
    char *row, *lo, *hi;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    if (ValueCount(value) < 1)
        return errNone;

    switch (origType = (*value)->type) {
    case tByteBool:
        break;
    case tPict:
        if ((err = ObjToPackedBool(&value)) != errNone)
            return err;
        PopAndDispose();
        PushValue(value);
        /* fall through */
    case tBits:
    case tPictureBits:
        if ((*value)->rank == 2)
            return BitmapFlipVertical(value);   /* a bit matrix: swap its rows */
        if ((err = ObjToByteBool(&value)) != errNone)
            return err;
        PopAndDispose();
        PushValue(value);
        break;
    default:
        origType = tNone;
        break;
    }

    orig = value;
    if ((*value)->rank > 1)
        return errNotInThisVersion;
    err = ObjDeepCopy(&value);  /* BUG: the error is not checked ($111094) */
    rank = (*value)->rank;
    rows = 1;
    for (i = 0; i < rank - 1; i++)
        rows = (unsigned long)VShape(*value)[i] * rows;
    /* BUG: no rank-0 case: a scalar's data is read as its length ($1110EA) */
    lastIndex = VShape(*value)[i] - 1;
    elemSize = gElemSize[(*value)->type];
    HLock((Handle)value);
    row = VData(*value);
    while (rows-- != 0) {
        lo = row;
        hi = row + lastIndex * elemSize;
        while (hi + elemSize > lo) {
            BlockMove(lo, tmpElem, elemSize);
            BlockMove(hi, lo, elemSize);
            BlockMove(tmpElem, hi, elemSize);
            lo += elemSize;
            hi -= elemSize;
        }
        row += (lastIndex + 1) * elemSize;
    }
    HUnlock((Handle)value);

    unpacked = value;
    switch (origType) {
    case tByteBool:
    case tBits:
        if ((err = ObjToPackedBool(&value)) != errNone)
            goto rotateExit;
        DisposeValue(unpacked);
        break;
    case tPict:
    case tPictureBits:
        if ((err = ObjToPictureBitmap(&value)) != errNone)
            goto rotateExit;
        DisposeValue(unpacked);
        break;
    }
    if (value != orig) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;

rotateExit:
    /* Into PrimDyadicRotate's exit ($11081E), as in PrimReverse.
       BUG: returns the type number as the error; the copy leaks */
    if (value != unpacked)
        origType = DisposeValue(value);
    return origType;
}

/* Reverse the rows of a bit matrix (value is the top of the value stack). ($11127C) */
APLError BitmapFlipVertical(APLValueHandle value)
{
    APLValueHandle orig;
    BitMap *map;
    Ptr topRow, bottomRow, rowBuf;
    long rowBytes, rows;
    APLError err;

    orig = value;
    if ((err = ObjDeepCopy(&value)) != errNone)
        return err;
    HLock((Handle)value);
    map = (BitMap *)VData(*value);
    topRow = (Ptr)map + sizeof(BitMap);     /* the bits follow the BitMap */
    rowBytes = map->rowBytes;
    rows = (short)(map->bounds.bottom - map->bounds.top);
    bottomRow = topRow + (rows - 1) * rowBytes;
    rowBuf = NewPtr(rowBytes);
    if (rowBuf == NULL) {
        HUnlock((Handle)value);
        return errWSFull;       /* BUG (new): the copy leaks ($111334) */
    }
    rows >>= 1;
    while (rows-- != 0) {
        BlockMove(topRow, rowBuf, rowBytes);
        BlockMove(bottomRow, topRow, rowBytes);
        BlockMove(rowBuf, bottomRow, rowBytes);
        topRow += rowBytes;
        bottomRow -= rowBytes;
    }
    HUnlock((Handle)value);
    DisposePtr(rowBuf);
    if (orig != value) {
        PopAndDispose();
        err = PushValue(value);
    }
    return err;
}

/* execute B: tokenize B and push an ecExecute frame for InterpStep to run. ($1113C6) */
APLError PrimExecute(void)
{
    APLValueHandle b;
    struct ExecItem item;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    if ((err = TokenizeLine(&b)) != errNone)
        return err;
    err = PopAndDispose();
    item.code = ecExecute;
    item.handle = b;
    (*b)->flags &= ~vfTemporary;    /* the frame owns the line now */
    HLock((Handle)b);               /* stays locked while it runs */
    item.pos.n = VShape(*b)[0];
    CurTask.lineCur = VData(*b);
    CurTask.lineEnd = CurTask.lineCur + item.pos.n - 1;
    item.a = (unsigned char)CurTask.valueDepth;
    /* item.b is never set: the uninitialized byte is pushed and copied */
    err = PushExec(&item);
    CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
    CurTask.latentItem = item;
    return errNone;
}

/* transpose B: rank 0 unchanged, rank 2 transposed, rank > 2 not in this version. ($1114F8) */
APLError PrimMonadicTranspose(void)
{
    APLValueHandle b, result, unpackedResult;
    long origType, rankB, count, elemSize;
    long srcRows, srcCols, row, col;
    char *src, *dstCur, *dstBase;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;

    switch (origType = (*b)->type) {
    case tByteBool:
        break;
    case tPict:
        /* BUG (new): the packed copy is not pushed, and ObjToByteBool replaces
           it without disposing it, so it leaks ($111542) */
        if ((err = ObjToPackedBool(&b)) != errNone)
            return err;
        /* fall through */
    case tBits:
    case tPictureBits:
        if ((err = ObjToByteBool(&b)) != errNone)
            return err;
        PopAndDispose();
        PushValue(b);
        break;
    default:
        origType = tNone;
        break;
    }

    rankB = (*b)->rank;
    if (rankB == 0)
        return errNone;
    if (rankB > 2)
        return errNotInThisVersion;
    count = ValueCount(b);
    elemSize = gElemSize[(*b)->type];
    if (rankB == 1)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(*b)[0];
    if ((err = NewValue(&result, NULL, (*b)->type, 2, count)) != errNone)
        return err;
    HLock((Handle)b);
    HLock((Handle)result);
    src = VData(*b);
    dstCur = VData(*result);
    if (rankB == 1) {
        /* BUG: a vector becomes an n x 1 matrix; APL's transpose of a vector is the vector */
        VShape(*result)[0] = VShape(*b)[0];
        VShape(*result)[1] = 1;
        BlockMove(src, dstCur, elemSize * count);
        /* BUG (new): this path skips the repacking below, so a bit vector comes
           back as a byte-boolean matrix ($111704) */
        goto finish;
    }
    VShape(*result)[0] = srcCols = VShape(*b)[1];
    VShape(*result)[1] = srcRows = VShape(*b)[0];
    row = 0;
    col = 0;
    dstBase = dstCur;
    /* walk B in order; element (row, col) goes to (col, row) of the result */
    while (count-- != 0) {
        BlockMove(src, dstCur, elemSize);
        src += elemSize;
        col++;
        if (col >= srcCols) {
            col = 0;
            row++;
        }
        dstCur = dstBase + elemSize * (srcRows * col + row);
    }

    unpackedResult = result;
    switch (origType) {
    case tByteBool:
    case tBits:
        HUnlock((Handle)result);
        if ((err = ObjToPackedBool(&result)) != errNone)
            goto rotateExit;
        DisposeValue(unpackedResult);
        break;
    case tPict:
    case tPictureBits:
        HUnlock((Handle)result);
        if ((err = ObjToPictureBitmap(&result)) != errNone)
            goto rotateExit;
        DisposeValue(unpackedResult);
        break;
    }

finish:
    HUnlock((Handle)b);
    HUnlock((Handle)result);
    PopAndDispose();
    err = PushValue(result);
    return err;

rotateExit:
    /* Into PrimDyadicRotate's exit ($11081E), whose left / leftOrig / err slots
       are b / unpackedResult / elemSize here. BUG: it disposes B, which is still
       on the value stack (and locked), returns DisposeValue's errNone, and leaks
       the result ($1117D4) */
    if (b != unpackedResult)
        elemSize = DisposeValue(b);
    return elemSize;
}

/* A transpose B: only the identity and, for a matrix, the swap (in index origin). ($111848) */
APLError PrimDyadicTranspose(void)
{
    APLValueHandle a, aOrig, b;
    long n, io;
    long *axes;
    APLError err;

    if ((err = PeekValue(&a, 0)) != errNone)
        return err;
    if ((*a)->rank != 1)
        return errRank;
    n = ValueCount(a);
    if ((err = PeekValue(&b, 1)) != errNone)
        return err;
    if ((*b)->rank != n)
        return errLength;
    if (n > 2)
        return errNotInThisVersion;
    aOrig = a;
    if ((err = ObjToInteger(&a)) != errNone)
        return err;
    /* BUG (new): A is popped (and disposed when it is a temporary integer
       value, which ObjToInteger did not copy) before its elements are read ($1118FE) */
    if ((err = PopAndDispose()) == errNone) {
        io = CurTask.quadIO;
        axes = (long *)VData(*a);
        if (n == 2) {
            if (axes[0] == io && axes[1] == io + 1)
                err = errNone;                  /* identity: B is the result */
            else if (axes[0] == io + 1 && axes[1] == io)
                err = PrimMonadicTranspose();
            else
                err = errDomain;
        } else if (n == 1) {
            if (axes[0] == io)
                err = PrimMonadicTranspose();   /* the n x 1 matrix again */
            else
                err = errDomain;
        }
    }
    if (aOrig != a)
        DisposeValue(a);
    return err;
}

/* to-picture B: a bit array becomes a picture bit array. ($1119E8) */
APLError PrimToPicture(void)
{
    APLValueHandle b, bOrig;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    switch ((*b)->type) {
    case tPict:
    case tPictureBits:
        return errNone;
    case tBits:
        (*b)->type = tPictureBits;              /* relabel in place */
        return errNone;
    }
    bOrig = b;                                  /* (saved and never used) */
    (void)bOrig;
    if ((err = ObjToPictureBitmap(&b)) != errNone)
        return err;
    PopAndDispose();
    err = PushValue(b);
    return err;
}
