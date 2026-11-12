/* CODE 36 - the dyadic scalar kernel for less.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * One of three copies of a template (CODE 34 >=, 35 >, 36 <) that differ
 * only in the comparisons, the side the quad-CT term goes on and the word
 * operation of the bitmap fast path. The result is packed bits (SetBit);
 * quad-CT is an absolute tolerance. Comparisons against packed bits are
 * exact.
 */
#include "MacAPL.h"

/* A<B into the bit result args->dst. ($240000) */
APLError ScalarKernelLess(struct ScalarKernelArgs *args)
{
    extended tmpX, convX, ct;
    long words;
    long count, dstIndex, rightIndex, leftIndex;
    BitMap *dst;
    void *rightP, *leftP;

    ct = CurTask.quadCT;
    count = args->count;
    switch (args->resultType) {
    case tBits:
    case tPictureBits:
        dst = (BitMap *)args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case tChar:
            leftP = (unsigned char *)args->leftData + args->leftIndex;
            if (args->rightType != tChar)
                return errDomain;
            rightP = (unsigned char *)args->rightData + args->rightIndex;
            /* BUG: only the first element is compared: the loop of DyEqual's
               char case was lost when the template was copied (here as an
               unsigned byte compare, where APL gives DOMAIN ERROR) */
            SetBit(dst, dstIndex, *(unsigned char *)leftP < *(unsigned char *)rightP);
            break;

        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP < *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    /* BUG: x < y+ct, the tolerance on the wrong side: 2<2.0 gives 1 */
                    tmpX = *(extended *)rightP;
                    tmpX += ct;
                    convX = (extended)*(long *)leftP;
                    SetBit(dst, dstIndex, tmpX > convX);
                    dstIndex += args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP < GetBit((BitMap *)rightP, rightIndex));
                    dstIndex += args->dstStep;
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
                    /* x+ct < y */
                    tmpX = *(extended *)leftP;
                    tmpX += ct;
                    convX = (extended)*(long *)rightP;
                    SetBit(dst, dstIndex, tmpX < convX);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    /* BUG: x < y+ct, the tolerance on the wrong side: 1.5<1.5 gives 1 */
                    tmpX = *(extended *)rightP;
                    tmpX += ct;
                    SetBit(dst, dstIndex, *(extended *)leftP < tmpX);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, *(extended *)leftP < tmpX);
                    dstIndex += args->dstStep;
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
                    SetBit(dst, dstIndex, GetBit((BitMap *)leftP, leftIndex) < *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)leftP, leftIndex);
                    SetBit(dst, dstIndex, *(extended *)rightP > tmpX);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                /* Whole bitmaps, from the start, all steps 1: combine the raw words.
                   BUG: only the left bitmap's size is checked against count */
                if ((long)(((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right) == count
                    && leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    unsigned short *l, *r, *d;

                    words = ((BitMap *)leftP)->rowBytes;
                    words >>= 1;
                    words = ((BitMap *)leftP)->bounds.bottom * words;   /* words in the image */
                    l = (unsigned short *)((BitMap *)leftP + 1);      /* the bits follow the BitMap */
                    r = (unsigned short *)((BitMap *)rightP + 1);
                    d = (unsigned short *)(dst + 1);
                    while (words--)
                        *d++ = ~*l++ & *r++;
                    return errNone;
                }
                SetWatchCursor();
                while (count--) {
                    long rb = GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, GetBit((BitMap *)leftP, leftIndex) < rb);
                    dstIndex += args->dstStep;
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
