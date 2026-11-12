/* CODE 31 - the dyadic multiply kernel (A times B).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Same ScalarKernelArgs walk as the other kernels (args->dstStep is the
 * result step). SelectScalarKernel always asks for a float result, so the
 * integer-result half of this function is never reached.
 */
#include "MacAPL.h"

/* A times B, element by element. ($1F0000) */
APLError ScalarKernelMultiply(struct ScalarKernelArgs *args)
{
    long wordCount, count;
    long leftIndex, rightIndex;
    void *dst;
    void *leftP, *rightP;
    BitMap *leftBits, *rightBits;
    long bit, leftBit, rightBit;
    long dstIndex = dstIndex;   /* BUG: never written, read once below (A6-$24); the
                                   self-initialisation only says so to a modern compiler */

    count = args->count;
    switch (args->resultType) {

    /* Integer result (unreachable): only int and bits operands with a bit
       operand on one side; there is no int-times-int case at all */
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tBits:
            case tPictureBits:
                rightBits = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    bit = GetBit(rightBits, rightIndex);
                    *(long *)dst = bit * *(long *)leftP;
                    dst = (long *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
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
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    bit = GetBit(leftBits, leftIndex);
                    *(long *)dst = bit * *(long *)rightP;
                    dst = (long *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightBits = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    rightBit = GetBit(rightBits, rightIndex);
                    leftBit = GetBit(leftBits, leftIndex);
                    /* BUG (new): adds the two bits instead of multiplying ($1F01C6);
                       unreachable, the result is always float */
                    *(long *)dst = leftBit + rightBit;
                    dst = (long *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        default:
            return errDomain;
        }
        break;

    /* Float result: ints and bits are converted, then multiplied in extended */
    case tFloat:
        dst = (extended *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    *(extended *)dst = (extended)*(long *)leftP * (extended)*(long *)rightP;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    *(extended *)dst = (extended)*(long *)leftP * *(extended *)rightP;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;

        case tFloat:
            leftP = (extended *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP * (extended)*(long *)rightP;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP * *(extended *)rightP;
                    dst = (extended *)dst + args->dstStep;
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
                    *(extended *)dst = *(extended *)leftP * (extended)bit;
                    dst = (extended *)dst + args->dstStep;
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
                    *(extended *)dst = (extended)bit * *(extended *)rightP;
                    dst = (extended *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightBits = args->rightData;
                rightIndex = args->rightIndex;
                /* Fast path copied from the bit-result kernels: whole bitmaps of
                   the same size, word by word.
                   BUG: only the left bitmap's size is checked ($1F0740), and
                   dstIndex is never set, so stack garbage decides ($1F0764).
                   BUG: the result is float, but the words are ANDed into it
                   past a 14-byte BitMap header ($1F07C4-$1F0808): garbage in
                   the first elements, the rest left unset. */
                if ((long)leftBits->bounds.bottom * leftBits->bounds.right == count
                    && leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    wordCount = leftBits->rowBytes;
                    wordCount >>= 1;
                    wordCount = leftBits->bounds.bottom * wordCount;
                    leftP = (char *)leftBits + 14;      /* the bits follow the BitMap */
                    rightP = (char *)rightBits + 14;
                    dst = (char *)dst + 14;
                    while (wordCount--) {
                        *(unsigned short *)dst = *(unsigned short *)leftP & *(unsigned short *)rightP;
                        leftP = (unsigned short *)leftP + 1;
                        rightP = (unsigned short *)rightP + 1;
                        dst = (unsigned short *)dst + 1;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    rightBit = GetBit(rightBits, rightIndex);
                    leftBit = GetBit(leftBits, leftIndex);
                    *(extended *)dst = (extended)(leftBit * rightBit);
                    dst = (extended *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;

        default:
            return errDomain;
        }
        break;

    default:
        return errDomain;
    }
    return errNone;
}
