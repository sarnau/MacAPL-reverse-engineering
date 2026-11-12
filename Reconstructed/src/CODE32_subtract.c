/* CODE 32 - the dyadic scalar kernel for minus.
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

/* A-B for int, float and packed-bit operands. ($200000) */
APLError ScalarKernelSubtract(struct ScalarKernelArgs *args)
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
                    /* BUG: plain sub.l, an overflow wraps instead of going to float */
                    *(long *)dst = *(long *)leftP - *(long *)rightP;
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
                    *(long *)dst = *(long *)leftP - GetBit((BitMap *)rightP, rightIndex);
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
                    *(long *)dst = GetBit((BitMap *)leftP, leftIndex) - *(long *)rightP;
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
                    *(long *)dst = GetBit((BitMap *)leftP, leftIndex) - r;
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
                    /* the difference is taken in 32 bits and then converted */
                    *(extended *)dst = (extended)(*(long *)leftP - *(long *)rightP);
                    dst = (extended *)dst + args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    leftX = (extended)*(long *)leftP;
                    leftX -= *(extended *)rightP;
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
                    *(extended *)dst = (extended)(*(long *)leftP - GetBit((BitMap *)rightP, rightIndex));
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
                    leftX -= rightX;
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
                    leftX -= *(extended *)rightP;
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
                    leftX -= rightX;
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
                    *(extended *)dst = (extended)(GetBit((BitMap *)leftP, leftIndex) - *(long *)rightP);
                    dst = (extended *)dst + args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    leftX = (extended)GetBit((BitMap *)leftP, leftIndex);
                    leftX -= *(extended *)rightP;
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
                    *(extended *)dst = (extended)(GetBit((BitMap *)leftP, leftIndex) - r);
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
