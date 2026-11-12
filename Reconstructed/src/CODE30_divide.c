/* CODE 30 - the dyadic divide kernel (A divided by B).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * ScalarDyadic hands the kernel a ScalarKernelArgs block: a base, start index
 * and element step for the result and for each operand (step 0 repeats a
 * scalar), and a count. The result is always float. args->dstStep is the
 * step of the result.
 */
#include "MacAPL.h"

/* A divided by B, element by element, into a float result. ($1E0000)
 *
 * BUG: no zero test. Ints and floats go through SANE's divide, so 1/0 gives
 * INF and 0/0 NAN instead of DOMAIN ERROR and 1; booleans divide with LDIVS,
 * whose zero divisor gives 2147483647.
 * BUG: an int with a boolean (either order) gives errDomain; only
 * int/int, int/float, float/any and bits/float, bits/bits are handled.
 */
APLError ScalarKernelDivide(struct ScalarKernelArgs *args)
{
    long count;
    long leftIndex, rightIndex;
    extended *dst;
    void *leftP, *rightP;
    BitMap *leftBits, *rightBits;
    long bit, leftBit, rightBit;

    count = args->count;
    if (args->resultType != tFloat)
        return errDomain;
    dst = (extended *)args->dst + args->dstIndex;

    switch (args->leftType) {
    case tInt:
        leftP = (long *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                *dst = (extended)*(long *)leftP / (extended)*(long *)rightP;
                dst += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                *dst = (extended)*(long *)leftP / *(extended *)rightP;
                dst += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        default:
            return errDomain;   /* BUG: int / bits not handled ($1E0192) */
        }
        break;

    case tFloat:
        leftP = (extended *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                *dst = *(extended *)leftP / (extended)*(long *)rightP;
                dst += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                *dst = *(extended *)leftP / *(extended *)rightP;
                dst += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightBits = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                bit = GetBit(rightBits, rightIndex);
                *dst = *(extended *)leftP / (extended)bit;
                dst += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightIndex += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;

    case tBits:
    case tPictureBits:
        leftBits = args->leftData;
        leftIndex = args->leftIndex;
        switch (args->rightType) {
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                bit = GetBit(leftBits, leftIndex);
                *dst = (extended)bit / *(extended *)rightP;
                dst += args->dstStep;
                leftIndex += args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightBits = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                rightBit = GetBit(rightBits, rightIndex);
                leftBit = GetBit(leftBits, leftIndex);
                /* BUG: integer LDIVS; 1/0 and 0/0 give 2147483647 ($1E04EC) */
                *dst = (extended)(leftBit / rightBit);
                dst += args->dstStep;
                leftIndex += args->leftStep;
                rightIndex += args->rightStep;
            }
            break;
        default:
            return errDomain;   /* BUG: bits / int not handled ($1E052A) */
        }
        break;

    default:
        return errDomain;
    }
    return errNone;
}
