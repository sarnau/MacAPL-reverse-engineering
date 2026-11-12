/* CODE 40 (PrimCatenate L,R, PrimCatenateFirst, CatenateAlongAxis, CatenateBitMatrices)
 * in the form Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 4194 bytes
 * of the segment, 3770 decided by the compiler and identical, 424 filled in by the
 * linker (163 fields: jump-table calls, intra-segment calls, the A5 offset of
 * gScalarExtent, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE40.c 40
 *
 * Same behaviour as src/CODE40_catenate.c, bugs included (resultType left unset for two
 * tBits matrices, thePort left at the closed port, the row loop only right for the last
 * axis, M comma-bar V reading V's data as shape[1], ObjToFloatInPlace converting the
 * operand in place). What the exact form showed:
 *  - CatenateBitMatrices is not "switch to make the shape, then one copy": each case
 *    has its own copy of the lock/VData/baseAddr/OpenPort/CopyBits code; case 0 ends in
 *    a goto to a label inside case -1/1 before the second CopyBits, and the tail ends in
 *    break; default is return 8 (errRank); the rank-2 test is
 *    if (...) { ...; return err; } else return 17; the picture-bits test has an empty
 *    'else ;' (a jmp to the next instruction); baseAddr = (Ptr)(bits + 1);
 *  - in the tBits/tPictureBits branch the call to CatenateBitMatrices and the byte-bool
 *    fallback are the body of the inner case 13/14 (label bits:); cases 4, 2, 3 reach it
 *    by goto; case 4 is 'if (err) break; goto bits;';
 *  - inner case bodies are in the order 2, 4, 3, 13/14 (tInt) and 4, 2, 3, 13/14
 *    (tByteBool, tBits), not src/'s; defaults are 'return 12' (no break);
 *  - stride chains store rightStride first (leftStride = rightStride = n), the chunk
 *    chain rightChunk first (leftChunk = rightChunk = leftStride);
 *  - the loops test 'if (i != axis)' first, the axis case is the else;
 *  - products are written stride * shape, rows * shape (Consulair loads the shape into
 *    D0 that way); LMULU, so strides, chunks, rows and resultCount are unsigned; rank,
 *    i, leftRank, rightRank are signed (cmp/bge, ble);
 *  - ValueCount(left) + ValueCount(right) evaluates ValueCount(right) first (the binary
 *    calls it first), and (i > 0 ? 1 : 0) gives the byte move.b #1/clr.b + add.b that
 *    (i > 0) doesn't (that one is sgt/neg/ext.w);
 *  - 'if (err) goto done;' after the type switch and again before the copy loop;
 *  - locals in declaration order from A6-$10 (link -$88), the last one an unused long
 *    initialized to 0 (clr.l A6-$60 before the first PeekValue); CatenateBitMatrices'
 *    locals are in the reverse of src/'s order (result first, rect last, link -$D4).
 * Constants with the binary's values: tChar 1, tInt 2, tFloat 3, tByteBool 4, tBits 13,
 * tPictureBits 14, errRank 8, errLength 9, errDomain 12, errNotInThisVersion 17.
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct GrafPort { char bytes[108]; } GrafPort;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long gScalarExtent;
extern long PeekValue();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long PopAndDispose();
extern long PushValue();
extern long ObjToInteger();
extern long ObjToFloatInPlace();
extern long ObjToByteBool();
extern long ObjToPackedBool();
extern long SetWatchCursor();
long CatenateAlongAxis();
long CatenateBitMatrices();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimCatenate()
{
    return CatenateAlongAxis(-1);
}

long PrimCatenateFirst()
{
    return CatenateAlongAxis(0);
}

long CatenateAlongAxis(axis)
long axis;
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    APLValueHandle leftOrig;
    APLValueHandle rightOrig;
    char *leftSrc;
    char *rightSrc;
    char *dst;
    long err;
    long i;
    unsigned long leftStride;
    unsigned long rightStride;
    unsigned long leftChunk;
    unsigned long rightChunk;
    unsigned long rows;
    long resultType;
    unsigned long resultCount;
    long rank;
    long leftRank;
    long rightRank;
    long unused = 0;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    leftOrig = left;
    rightOrig = right;
    result = 0;
    switch ((*left)->type) {
    case 1:
        if ((*right)->type != 1)
            return 12;
        leftStride = rightStride = 1;
        resultType = 1;
        break;
    case 2:
        switch ((*right)->type) {
        case 2:
            leftStride = rightStride = 4;
            resultType = 2;
            break;
        case 4:
            leftStride = rightStride = 4;
            err = ObjToInteger(&right);
            resultType = 2;
            break;
        case 3:
            leftStride = rightStride = 10;
            err = ObjToFloatInPlace(&left);
            resultType = 3;
            break;
        case 13:
        case 14:
            leftStride = rightStride = 4;
            err = ObjToInteger(&right);
            resultType = 2;
            break;
        default:
            return 12;
        }
        break;
    case 3:
        leftStride = rightStride = 10;
        err = ObjToFloatInPlace(&right);
        resultType = 3;
        break;
    case 4:
        switch ((*right)->type) {
        case 4:
            leftStride = rightStride = 1;
            resultType = 4;
            break;
        case 2:
            leftStride = rightStride = 4;
            err = ObjToInteger(&left);
            resultType = 2;
            break;
        case 3:
            leftStride = rightStride = 10;
            err = ObjToFloatInPlace(&left);
            resultType = 3;
            break;
        case 13:
        case 14:
            leftStride = rightStride = 1;
            err = ObjToByteBool(&right);
            resultType = 4;
            break;
        default:
            return 12;
        }
        break;
    case 13:
    case 14:
        switch ((*right)->type) {
        case 4:
            err = ObjToPackedBool(&right);
            if (err)
                break;
            goto bits;
        case 2:
            err = ObjToPackedBool(&right);
            if (!err)
                goto bits;
            if (err == 12) {
                err = ObjToInteger(&left);
                leftStride = rightStride = 4;
                resultType = 2;
            }
            break;
        case 3:
            err = ObjToPackedBool(&right);
            if (!err)
                goto bits;
            if (err == 12) {
                err = ObjToFloatInPlace(&left);
                leftStride = rightStride = 10;
                resultType = 3;
            }
            break;
        case 13:
        case 14:
        bits:
            err = CatenateBitMatrices(left, right, axis, &result);
            if (!err)
                goto done;
            leftStride = rightStride = 1;
            err = ObjToByteBool(&left);
            if (err)
                goto done;
            err = ObjToByteBool(&right);
            resultType = 4;
            SetWatchCursor();
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    if (err)
        goto done;
    i = (*left)->rank;
    if (!i) {
        if (!(*right)->rank) {
            leftChunk = rightChunk = leftStride;
            rank = 1;
            rows = 1;
            axis = 0;
            leftStride = rightStride = 0;
            resultCount = 2;
            err = NewValue(&result, 0, resultType, rank, resultCount);
            if (err)
                goto done;
            (*result)->shape[0] = 2;
        } else {
            if (axis < 0)
                axis = (unsigned char)((*right)->rank - 1);
            leftChunk = leftStride;
            leftStride = 0;
            rightChunk = rightStride * (*right)->shape[axis];
            rightStride = rightChunk;
            resultCount = 1;
            rows = 1;
            rank = (*right)->rank;
            for (i = 0; i < rank; i++) {
                if (i != axis) {
                    rows = rows * (*right)->shape[i];
                    resultCount = resultCount * (*right)->shape[i];
                } else
                    resultCount = resultCount * ((*right)->shape[i] + 1);
            }
            err = NewValue(&result, 0, resultType, rank, resultCount);
            if (err)
                goto done;
            for (i = 0; i < rank; i++) {
                if (i != axis)
                    (*result)->shape[i] = (*right)->shape[i];
                else
                    (*result)->shape[i] = (*right)->shape[i] + 1;
            }
        }
    } else if (!(*right)->rank) {
        if (axis < 0)
            axis = (unsigned char)((*left)->rank - 1);
        rightChunk = rightStride;
        rightStride = 0;
        leftChunk = leftStride * (*left)->shape[axis];
        leftStride = leftChunk;
        resultCount = 1;
        rows = 1;
        rank = (*left)->rank;
        for (i = 0; i < rank; i++) {
            if (i != axis) {
                rows = rows * (*left)->shape[i];
                resultCount = resultCount * (*left)->shape[i];
            } else
                resultCount = resultCount * ((*left)->shape[i] + 1);
        }
        err = NewValue(&result, 0, resultType, rank, resultCount);
        if (err)
            goto done;
        for (i = 0; i < rank; i++) {
            if (i != axis)
                (*result)->shape[i] = (*left)->shape[i];
            else
                (*result)->shape[i] = (*left)->shape[i] + 1;
        }
    } else {
        i = (long)(*left)->rank - (long)(*right)->rank;
        if (i < -1 || i > 1) {
            err = 8;
            goto done;
        }
        rank = (unsigned char)((*right)->rank + (i > 0 ? 1 : 0));
        if (axis < 0)
            axis = rank - 1;
        resultCount = ValueCount(left) + ValueCount(right);
        err = NewValue(&result, 0, resultType, rank, resultCount);
        if (err)
            goto done;
        rows = 1;
        for (i = 0; i < rank; i++) {
            if (i != axis) {
                if ((*left)->shape[i] != (*right)->shape[i]) {
                    err = 9;
                    goto done;
                }
                (*result)->shape[i] = (*left)->shape[i];
                rows = rows * (*left)->shape[i];
            } else {
                leftRank = (*left)->rank;
                rightRank = (*right)->rank;
                if (leftRank > rightRank) {
                    if (rightRank != 1) {
                        err = 17;
                        goto done;
                    }
                    (*result)->shape[i] = (*left)->shape[i] + 1;
                    leftChunk = leftStride * (*left)->shape[i];
                    rightChunk = rightStride;
                } else if (leftRank < rightRank) {
                    if (leftRank != 1) {
                        err = 17;
                        goto done;
                    }
                    (*result)->shape[i] = (*right)->shape[i] + 1;
                    rightChunk = rightStride * (*right)->shape[i];
                    leftChunk = leftStride;
                } else {
                    (*result)->shape[i] = (*left)->shape[i] + (*right)->shape[i];
                    leftChunk = leftStride * (*left)->shape[i];
                    rightChunk = rightStride * (*right)->shape[i];
                }
            }
        }
        leftStride = leftChunk;
        rightStride = rightChunk;
    }
    if (err)
        goto done;
    HLock(left);
    HLock(right);
    HLock(result);
    leftSrc = VData(*left);
    rightSrc = VData(*right);
    dst = VData(*result);
    while (rows--) {
        BlockMove(leftSrc, dst, leftChunk);
        leftSrc += leftStride;
        dst += leftChunk;
        BlockMove(rightSrc, dst, rightChunk);
        rightSrc += rightStride;
        dst += rightChunk;
    }
    HUnlock(left);
    HUnlock(right);
    HUnlock(result);
done:
    if (!err) {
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

long CatenateBitMatrices(left, right, axis, resultOut)
APLValueHandle left;
APLValueHandle right;
long axis;
APLValueHandle *resultOut;
{
    APLValueHandle result;
    long err;
    long cols;
    long rows;
    long resultType;
    BitMap *leftBits;
    BitMap *rightBits;
    BitMap *resultBits;
    GrafPort port;
    Rect rect;

    if ((*left)->rank == 2 && (*right)->rank == 2) {
        if ((*left)->type == 14 || (*right)->type == 14)
            resultType = 14;
        else
            ;
        switch (axis) {
        case 0:
            cols = (*left)->shape[1];
            if (cols != (*right)->shape[1])
                return 9;
            rows = (*left)->shape[0] + (*right)->shape[0];
            gScalarExtent = cols;
            err = NewValue(&result, 0, resultType, 2, cols * rows);
            if (err)
                return err;
            (*result)->shape[0] = rows;
            (*result)->shape[1] = cols;
            HLock(left);
            HLock(right);
            HLock(result);
            leftBits = (BitMap *)VData(*left);
            rightBits = (BitMap *)VData(*right);
            resultBits = (BitMap *)VData(*result);
            leftBits->baseAddr = (Ptr)(leftBits + 1);
            rightBits->baseAddr = (Ptr)(rightBits + 1);
            resultBits->baseAddr = (Ptr)(resultBits + 1);
            OpenPort(&port);
            rect = leftBits->bounds;
            CopyBits(leftBits, resultBits, &rect, &rect, 0, 0L);
            rect = rightBits->bounds;
            OffsetRect(&rect, 0, leftBits->bounds.bottom);
            goto copy;
        case -1:
        case 1:
            rows = (*left)->shape[0];
            if (rows != (*right)->shape[0])
                return 9;
            cols = (*left)->shape[1] + (*right)->shape[1];
            gScalarExtent = cols;
            err = NewValue(&result, 0, resultType, 2, cols * rows);
            if (err)
                return err;
            (*result)->shape[0] = rows;
            (*result)->shape[1] = cols;
            HLock(left);
            HLock(right);
            HLock(result);
            leftBits = (BitMap *)VData(*left);
            rightBits = (BitMap *)VData(*right);
            resultBits = (BitMap *)VData(*result);
            leftBits->baseAddr = (Ptr)(leftBits + 1);
            rightBits->baseAddr = (Ptr)(rightBits + 1);
            resultBits->baseAddr = (Ptr)(resultBits + 1);
            OpenPort(&port);
            rect = leftBits->bounds;
            CopyBits(leftBits, resultBits, &rect, &rect, 0, 0L);
            rect = rightBits->bounds;
            OffsetRect(&rect, leftBits->bounds.right, 0);
        copy:
            CopyBits(rightBits, resultBits, &rightBits->bounds, &rect, 0, 0L);
            ClosePort(&port);
            HUnlock(left);
            HUnlock(right);
            HUnlock(result);
            *resultOut = result;
            break;
        default:
            return 8;
        }
        return err;
    } else
        return 17;
}
