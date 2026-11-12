/* CODE 41 - index of (dyadic iota).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* A iota B: A (the top of the value stack) must be a vector or scalar. For
   each element of B the quad-IO-based position of its first occurrence in
   A, or quad-IO + count A when it is absent; an int result of B's shape.
   Floats are compared exactly (BUG: without quad-CT, unlike =, so
   0.3 iota 0.1+0.2 gives 2). ($290000) */
APLError PrimIndexOf(void)
{
    extended tmpX;
    void *leftData, *rightData;
    long *dst;
    long io;                            /* (the frame slot holds the rank first) */
    unsigned long count, rank;
    long leftCount, i;
    APLError err;
    APLValueHandle result, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((*left)->rank >= 2)
        return errRank;
    result = NULL;
    count = ValueCount(right);
    rank = (*right)->rank;
    if ((err = NewValue(&result, NULL, tInt, rank, count)) == errNone) {
        for (i = 0; i < (long)rank; i++)
            VShape(*result)[i] = VShape(*right)[i];
        HLock((Handle)left);
        HLock((Handle)right);
        HLock((Handle)result);
        dst = VData(*result);
        rightData = VData(*right);
        leftCount = ValueCount(left);
        io = CurTask.quadIO;

        switch ((*right)->type) {
        case tChar:
            if ((*left)->type != tChar) {
                err = errDomain;
                break;
            }
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(unsigned char *)leftData == *(unsigned char *)rightData)
                        break;
                    leftData = (unsigned char *)leftData + 1;
                }
                *dst++ = io + i;
                rightData = (unsigned char *)rightData + 1;
            }
            break;

        case tInt:
            switch ((*left)->type) {
            case tInt:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        if (*(long *)leftData == *(long *)rightData)
                            break;
                        leftData = (long *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (long *)rightData + 1;
                }
                break;
            case tFloat:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        tmpX = (extended)*(long *)rightData;
                        if (*(extended *)leftData == tmpX)
                            break;
                        leftData = (extended *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (long *)rightData + 1;
                }
                break;
            case tByteBool:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        if (*(signed char *)leftData == *(long *)rightData)
                            break;
                        leftData = (signed char *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (long *)rightData + 1;
                }
                break;
            default:
                err = errDomain;
                break;
            }
            break;

        case tFloat:
            switch ((*left)->type) {
            case tInt:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        tmpX = (extended)*(long *)leftData;
                        if (*(extended *)rightData == tmpX)
                            break;
                        leftData = (long *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (extended *)rightData + 1;
                }
                break;
            case tFloat:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        if (*(extended *)leftData == *(extended *)rightData)
                            break;
                        leftData = (extended *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (extended *)rightData + 1;
                }
                break;
            case tByteBool:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        tmpX = (extended)*(signed char *)leftData;
                        if (*(extended *)rightData == tmpX)
                            break;
                        leftData = (signed char *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (extended *)rightData + 1;
                }
                break;
            default:
                err = errDomain;
                break;
            }
            break;

        case tByteBool:
            switch ((*left)->type) {
            case tInt:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        if (*(signed char *)rightData == *(long *)leftData)
                            break;
                        leftData = (long *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (signed char *)rightData + 1;
                }
                break;
            case tFloat:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        tmpX = (extended)*(signed char *)rightData;
                        if (*(extended *)leftData == tmpX)
                            break;
                        leftData = (extended *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (signed char *)rightData + 1;
                }
                break;
            case tByteBool:
                while (count--) {
                    leftData = VData(*left);
                    for (i = 0; i < leftCount; i++) {
                        if (*(signed char *)leftData == *(signed char *)rightData)
                            break;
                        leftData = (signed char *)leftData + 1;
                    }
                    *dst++ = io + i;
                    rightData = (signed char *)rightData + 1;
                }
                break;
            default:
                err = errDomain;
                break;
            }
            break;

        default:
            err = errDomain;
            break;
        }
    }

    /* (also reached when NewValue failed, with nothing locked) */
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    if (result) {
        HUnlock((Handle)result);
        /* BUG: on errDomain the result is never disposed */
        if (err == errNone) {
            PopAndDispose();
            PopAndDispose();
            err = PushValue(result);
        }
    }
    return err;
}
