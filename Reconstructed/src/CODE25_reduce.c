/* CODE 25 - the monadic operators reduce (f/) and scan (f\), and the
 * converting copy they use for an axis of length 1.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Both operators get f's kernel from SelectScalarKernel (the function byte
 * is the low byte of gCurItem.pos, op.left) and call it through a
 * ScalarKernelArgs block, walking B from its last element to its first:
 * leftStep is -1, and the right operand (rightStep 0) is either an element
 * of B or the running result in the destination.
 */
#include "MacAPL.h"

/* f\B along the last axis. Element k of each row is computed afresh by
   folding the first k+1 elements right to left, so f is called O(n^2)
   times, but the order is right for non-associative functions. ($190000) */
APLError OpScan(void)
{
    long elemSize;
    ScalarKernel *kernel;
    struct ScalarKernelArgs args;
    long j, i, rows;
    unsigned long count;
    long rank, axisLen;
    APLError err;
    APLValue *v;
    APLValueHandle result, value;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    v = *value;
    if (v->rank == 0) {
        rows = 1;
        count = 1;
        axisLen = 0;
        rank = 0;
    } else if (ValueCount(value) == 0) {
        rank = 1;
        rows = 0;
        axisLen = 0;
        count = 0;
    } else {
        rank = v->rank;
        axisLen = VShape(v)[rank - 1];
        count = ValueCount(value);
        rows = (long)count / axisLen;
        axisLen--;                      /* calls of f per row element */
    }
    args.rightType = v->type;
    args.leftType = args.rightType;
    if ((err = SelectScalarKernel(&args, &kernel, &elemSize, gCurItem.pos.op.left)) != errNone)
        goto done;
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(v)[rank - 1];
    if ((err = NewValue(&result, NULL, args.resultType, rank, count)) != errNone)
        goto done;
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(v)[i];
    HLock((Handle)result);
    args.dst = VData(*result);
    args.leftData = VData(v);
    args.dstIndex = count - 1;
    args.leftIndex = ValueCount(value) - 1;
    args.dstStep = 0;
    args.rightStep = 0;
    args.leftStep = -1;
    while (rows-- != 0) {
        args.count = 1;
        if (axisLen == 0) {
            /* an axis of length 1: the element itself */
            if ((err = CopyScalarConvert(&args)) != errNone)
                goto fail;
            args.leftIndex--;
            args.dstIndex--;
            j = 1;
        } else {
            for (j = axisLen; j > 0; j--) {
                /* the last two elements of the prefix ... */
                args.rightData = args.leftData;
                args.rightType = args.leftType;
                args.rightIndex = args.leftIndex;
                args.leftIndex--;
                args.count = 1;
                if ((err = kernel(&args)) != errNone)
                    goto fail;
                /* ... then each earlier one with the running result */
                args.count = j - 1;
                if (args.count > 0) {
                    args.leftIndex--;
                    args.rightType = args.resultType;
                    args.rightData = args.dst;
                    args.rightIndex = args.dstIndex;
                    if ((err = kernel(&args)) != errNone)
                        goto fail;
                    args.leftIndex++;
                }
                args.dstIndex--;
            }
        }
        if (j == 0) {
            /* the row's first element is copied */
            args.count = 1;
            /* BUG (new): the error is not checked ($190318): a DOMAIN ERROR is
               overwritten by the next row's calls, and in the last row OpScan
               returns it without disposing the result */
            err = CopyScalarConvert(&args);
            args.leftIndex--;
            args.dstIndex--;
        }
    }
    UnloadSeg((void *)kernel);
    HUnlock((Handle)result);
    goto done;

fail:
    DisposeValue(result);
    UnloadSeg((void *)kernel);
done:
    HUnlock((Handle)value);
    if (err == errNone) {
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

/* f/B along the last axis, right to left: the last two elements with f,
   then each earlier element with the running result. ($19035E) */
APLError OpReduce(void)
{
    long elemSize;
    ScalarKernel *kernel;
    struct ScalarKernelArgs args;
    long i, rows, rank, axisLen;
    APLError err;
    APLValue *v;
    APLValueHandle result, value;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    v = *value;
    if (v->rank == 0) {
        rows = 1;
        axisLen = 0;
        rank = 0;
    } else if (ValueCount(value) == 0) {
        /* BUG: forces rank 1 and 0 rows, and the shape loop below copies shape[0]
           from B ($1903C2): +/⍳0 gives an empty vector (APL: 0), and +/3 0⍴0 a
           vector whose header says 3 elements with no data behind it */
        rank = 1;
        axisLen = 0;
        rows = 0;
    } else {
        rank = (unsigned char)(v->rank - 1);
        axisLen = VShape(v)[rank];
        rows = ValueCount(value) / axisLen;
        axisLen--;
    }
    args.rightType = v->type;
    args.leftType = args.rightType;
    if ((err = SelectScalarKernel(&args, &kernel, &elemSize, gCurItem.pos.op.left)) != errNone)
        goto done;
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(v)[rank - 1];
    if ((err = NewValue(&result, NULL, args.resultType, rank, rows)) != errNone)
        goto done;
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(v)[i];
    HLock((Handle)result);
    args.dst = VData(*result);
    args.leftData = VData(v);
    args.dstIndex = rows - 1;
    args.leftIndex = ValueCount(value) - 1;
    args.dstStep = 0;
    args.rightStep = 0;
    args.leftStep = -1;
    while (rows-- != 0) {
        args.count = 1;
        if (axisLen == 0) {
            /* an axis of length 1 (or a scalar): the element itself */
            if ((err = CopyScalarConvert(&args)) != errNone)
                goto fail;
        } else {
            args.rightData = args.leftData;
            args.rightIndex = args.leftIndex;
            args.rightType = args.leftType;
            args.leftIndex--;
            if ((err = kernel(&args)) != errNone)
                goto fail;
            args.count = axisLen - 1;
            if (args.count != 0) {
                args.leftIndex--;
                args.rightType = args.resultType;
                args.rightData = args.dst;
                args.rightIndex = args.dstIndex;
                if ((err = kernel(&args)) != errNone)
                    goto fail;
                args.leftIndex -= args.count;
            }
        }
        args.dstIndex--;
    }
    UnloadSeg((void *)kernel);
    HUnlock((Handle)result);
    goto done;

fail:
    DisposeValue(result);
    UnloadSeg((void *)kernel);
done:
    HUnlock((Handle)value);
    if (err == errNone) {
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

/* Copy count elements from the left operand to the destination, converting
   the left type to the result type. A float becomes an integer or a boolean
   only when it is within ⎕CT (absolute) of one. ($19065C) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wuninitialized"
APLError CopyScalarConvert(struct ScalarKernelArgs *args)
{
    extended tmp, ct, x;
    long n, dstIndex, srcIndex, count;
    void *dst, *src;
    long staleD2;                   /* see the float-to-bits case */

    ct = CurTask.quadCT;
    count = args->count;
    srcIndex = args->leftIndex;
    dstIndex = args->dstIndex;
    do {
        switch (args->resultType) {
        case tInt:
            dst = (long *)args->dst + dstIndex;
            switch (args->leftType) {
            case tInt:
                src = (long *)args->leftData + srcIndex;
                *(long *)dst = *(long *)src;
                break;
            case tByteBool:
                src = (char *)args->leftData + srcIndex;
                *(long *)dst = *(signed char *)src;
                break;
            case tFloat:
                src = (extended *)args->leftData + srcIndex;
                x = *(extended *)src;
                n = (long)x;            /* _X2L: rounds to nearest */
                tmp = x;
                tmp -= (extended)n;
                x = tmp;
                if (x > ct || x < -ct)
                    return errDomain;
                *(long *)dst = n;
                break;
            case tBits:
            case tPictureBits:
                *(long *)dst = GetBit((BitMap *)args->leftData, srcIndex);
                break;
            default:
                return errDomain;
            }
            break;

        case tByteBool:
            dst = (unsigned char *)args->dst + dstIndex;
            switch (args->leftType) {
            case tInt:
                /* only the low byte, unchecked */
                src = (long *)args->leftData + srcIndex;
                *(unsigned char *)dst = ((unsigned char *)src)[3];
                break;
            case tByteBool:
                src = (unsigned char *)args->leftData + srcIndex;
                *(unsigned char *)dst = *(unsigned char *)src;
                break;
            case tFloat:
                src = (extended *)args->leftData + srcIndex;
                x = *(extended *)src;
                n = (long)x;
                tmp = x;
                tmp -= (extended)n;
                x = tmp;
                if (x > ct || x < -ct)
                    return errDomain;
                if (!(n == 0 || n == 1))
                    return errDomain;
                *(unsigned char *)dst = n;
                break;
            case tBits:
            case tPictureBits:
                *(unsigned char *)dst = GetBit((BitMap *)args->leftData, srcIndex);
                break;
            default:
                return errDomain;
            }
            break;

        case tFloat:
            dst = (extended *)args->dst + dstIndex;
            switch (args->leftType) {
            case tInt:
                src = (long *)args->leftData + srcIndex;
                *(extended *)dst = (extended)*(long *)src;
                break;
            case tFloat:
                src = (extended *)args->leftData + srcIndex;
                *(extended *)dst = *(extended *)src;
                break;
            case tByteBool:
                src = (char *)args->leftData + srcIndex;
                *(extended *)dst = (extended)*(signed char *)src;   /* _C2X */
                break;
            case tBits:
            case tPictureBits:
                *(extended *)dst = (extended)GetBit((BitMap *)args->leftData, srcIndex);
                break;
            default:
                return errDomain;
            }
            break;

        case tBits:
        case tPictureBits:
            switch (args->leftType) {
            case tInt:
                n = ((long *)args->leftData)[srcIndex];
                if (!(n == 0 || n == 1))
                    return errDomain;
                SetBit((BitMap *)args->dst, dstIndex, n);
                break;
            case tByteBool:
                n = ((unsigned char *)args->leftData)[srcIndex];
                if (!(n == 0 || n == 1))
                    return errDomain;
                SetBit((BitMap *)args->dst, dstIndex, n);
                break;
            case tFloat:
                x = ((extended *)args->leftData)[srcIndex];
                /* within ⎕CT of 0 or of 1 */
                tmp = 1.0;
                if (x < -ct || x > (tmp += ct))
                    return errDomain;
                if (x > ct) {
                    tmp = 1.0;
                    if (x < (tmp -= ct))
                        return errDomain;
                }
                /* BUG (new): the bit index is missing from the call (most likely
                   SetBit(dst, x > ct) in the source): the 0/1 value is passed as the
                   index and whatever D2 holds as the value, so the float-to-bits
                   conversion writes bit 0 or 1 of the result with a stale value
                   ($190C04-$190C14) */
                SetBit((BitMap *)args->dst, x > ct, staleD2);
                break;
            case tBits:
            case tPictureBits:
                SetBit((BitMap *)args->dst, dstIndex, GetBit((BitMap *)args->leftData, srcIndex));
                break;
            default:
                return errDomain;
            }
            break;

        default:
            return errDomain;
        }
        if (--count <= 0)
            return errNone;
        /* BUG (new): the source advances by rightStep, not leftStep ($190CB6); all
           callers pass a count of 1, so it never matters */
        srcIndex += args->rightStep;
        dstIndex += args->dstStep;
    } while (1);
}
#pragma GCC diagnostic pop
