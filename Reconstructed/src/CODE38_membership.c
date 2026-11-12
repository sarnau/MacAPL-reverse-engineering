/* CODE 38 - membership (dyadic epsilon).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* A epsilon B: a byte-boolean result of A's shape, by a linear search of B
   for each element of A. Floats are compared exactly (BUG: without quad-CT,
   unlike =, so (0.1+0.2) epsilon 0.3 is 0). Packed bits and char against
   numbers are DOMAIN ERROR, a nested A NOT IN THIS VERSION. ($260000) */
APLError PrimMembership(void)
{
    extended tmpX;
    long rightCount, n, i;
    APLError err;
    unsigned char *dst;
    void *rightData, *leftData;
    APLValueHandle result, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    if ((err = NewValue(&result, NULL, tByteBool, (*left)->rank, ValueCount(left))) != errNone)
        return err;
    for (i = 0; (unsigned long)i < (*left)->rank; i++)
        VShape(*result)[i] = VShape(*left)[i];
    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
    leftData = VData(*left);
    dst = VData(*result);
    i = ValueCount(result);
    rightCount = ValueCount(right);

    switch ((*left)->type) {
    case tChar:
        if ((*right)->type == tChar) {
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(unsigned char *)leftData == *(unsigned char *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (unsigned char *)rightData + 1;
                }
                dst++;
                leftData = (unsigned char *)leftData + 1;
            }
        } else
            err = errDomain;
        break;

    case tInt:
        switch ((*right)->type) {
        case tInt:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(long *)leftData == *(long *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (long *)rightData + 1;
                }
                dst++;
                leftData = (long *)leftData + 1;
            }
            break;
        case tFloat:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    tmpX = (extended)*(long *)leftData;
                    if (*(extended *)rightData == tmpX) {
                        *dst = 1;
                        break;
                    }
                    rightData = (extended *)rightData + 1;
                }
                dst++;
                leftData = (long *)leftData + 1;
            }
            break;
        case tByteBool:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(signed char *)rightData == *(long *)leftData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (signed char *)rightData + 1;
                }
                dst++;
                leftData = (long *)leftData + 1;
            }
            break;
        default:
            err = errDomain;
            break;
        }
        break;

    case tFloat:
        switch ((*right)->type) {
        case tInt:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    tmpX = (extended)*(long *)rightData;
                    if (*(extended *)leftData == tmpX) {
                        *dst = 1;
                        break;
                    }
                    rightData = (long *)rightData + 1;
                }
                dst++;
                leftData = (extended *)leftData + 1;
            }
            break;
        case tFloat:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(extended *)leftData == *(extended *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (extended *)rightData + 1;
                }
                dst++;
                leftData = (extended *)leftData + 1;
            }
            break;
        case tByteBool:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    tmpX = (extended)*(signed char *)rightData;
                    if (*(extended *)leftData == tmpX) {
                        *dst = 1;
                        break;
                    }
                    rightData = (signed char *)rightData + 1;
                }
                dst++;
                leftData = (extended *)leftData + 1;
            }
            break;
        default:
            err = errDomain;
            break;
        }
        break;

    case tByteBool:
        switch ((*right)->type) {
        case tInt:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(signed char *)leftData == *(long *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (long *)rightData + 1;
                }
                dst++;
                leftData = (signed char *)leftData + 1;
            }
            break;
        case tFloat:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    tmpX = (extended)*(signed char *)leftData;
                    if (*(extended *)rightData == tmpX) {
                        *dst = 1;
                        break;
                    }
                    rightData = (extended *)rightData + 1;
                }
                dst++;
                leftData = (signed char *)leftData + 1;
            }
            break;
        case tByteBool:
            while (i--) {
                rightData = VData(*right);
                *dst = 0;
                n = rightCount;
                while (n--) {
                    if (*(signed char *)leftData == *(signed char *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData = (signed char *)rightData + 1;
                }
                dst++;
                leftData = (signed char *)leftData + 1;
            }
            break;
        default:
            err = errDomain;
            break;
        }
        break;

    case tNested:
        err = errNotInThisVersion;
        break;
    default:
        err = errDomain;
        break;
    }

    HUnlock((Handle)left);
    HUnlock((Handle)right);
    HUnlock((Handle)result);
    if (err == errNone) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    } else
        DisposeValue(result);
    return err;
}
