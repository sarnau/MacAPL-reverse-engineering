/* CODE 27 - the dyadic scalar kernel for plus.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * A kernel gets its operands from the ScalarKernelArgs block ScalarDyadic
 * built: data pointers, a start index and a step (0 for a scalar operand)
 * for each side. Bit operands are a BitMap read with GetBit; dstStep is
 * the destination step.
 */
#include "MacAPL.h"

/* A+B for int, float and packed-bit operands. ($1B0000) */
APLError ScalarKernelAdd(struct ScalarKernelArgs *args)
{
    extended leftX, rightX;
    long count, rightIndex, leftIndex;
    void *dst, *rightP, *leftP;

    count = args->count;
    switch (args->resultType) {
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    /* BUG: plain add.l, an overflow wraps instead of going to float
                       ($1B0098): 2147483647+1 gives ¯2147483648 */
                    *(long *)dst = *(long *)rightP + *(long *)leftP;
                    dst = (long *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(long *)dst = GetBit((BitMap *)rightP, rightIndex) + *(long *)leftP;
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
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    *(long *)dst = *(long *)rightP + GetBit((BitMap *)leftP, leftIndex);
                    dst = (long *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    long r = GetBit((BitMap *)rightP, rightIndex);   /* right bit first */
                    *(long *)dst = r + GetBit((BitMap *)leftP, leftIndex);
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

    case tFloat:
        dst = (extended *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    /* the sum is taken in 32 bits (it can wrap) and then converted */
                    *(extended *)dst = (extended)(*(long *)rightP + *(long *)leftP);
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    leftX = (extended)*(long *)leftP;
                    leftX += *(extended *)rightP;
                    *(extended *)dst = leftX;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(extended *)dst = (extended)(GetBit((BitMap *)rightP, rightIndex) + *(long *)leftP);
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightIndex += args->rightStep;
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
                    leftX = *(extended *)leftP;
                    rightX = (extended)*(long *)rightP;
                    leftX += rightX;
                    *(extended *)dst = leftX;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    leftX = *(extended *)leftP;
                    leftX += *(extended *)rightP;
                    *(extended *)dst = leftX;
                    dst = (extended *)dst + args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    long r = GetBit((BitMap *)rightP, rightIndex);
                    leftX = *(extended *)leftP;
                    rightX = (extended)r;
                    leftX += rightX;
                    *(extended *)dst = leftX;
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
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    *(extended *)dst = (extended)(*(long *)rightP + GetBit((BitMap *)leftP, leftIndex));
                    dst = (extended *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    leftX = (extended)GetBit((BitMap *)leftP, leftIndex);
                    leftX += *(extended *)rightP;
                    *(extended *)dst = leftX;
                    dst = (extended *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    long r = GetBit((BitMap *)rightP, rightIndex);
                    *(extended *)dst = (extended)(r + GetBit((BitMap *)leftP, leftIndex));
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
