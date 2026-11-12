/* CODE 33 - the dyadic scalar kernels for = and not-equal.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Both write a packed-bit result with SetBit. quad-CT is an absolute
 * tolerance with strict compares (BUG: APL's is relative and inclusive, so
 * with quad-CT 0 equal floats compare unequal and tiny values all compare
 * equal). DyNotEqual is DyEqual's text with each result inverted.
 */
#include "MacAPL.h"

/* A=B into the bit result args->dst. ($210000) */
APLError DyEqual(struct ScalarKernelArgs *args)
{
    extended diffX, tmpX, convX, ct;
    long equal, words;
    long count, dstIndex, rightIndex, leftIndex;
    BitMap *dst;
    void *rightP, *leftP;

    ct = CurTask.quadCT;        /* an absolute tolerance */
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
            while (count--) {
                SetBit(dst, dstIndex, *(unsigned char *)leftP == *(unsigned char *)rightP);
                dstIndex += args->dstStep;
                leftP = (unsigned char *)leftP + args->leftStep;
                rightP = (unsigned char *)rightP + args->rightStep;
            }
            break;

        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP == *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* y-ct < x < y+ct, the right way round */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    tmpX = *(extended *)rightP;
                    tmpX += ct;
                    convX = (extended)*(long *)leftP;
                    equal = tmpX > convX;
                    if (equal) {
                        tmpX = *(extended *)rightP;
                        tmpX -= ct;
                        convX = (extended)*(long *)leftP;
                        equal = tmpX < convX;
                    }
                    SetBit(dst, dstIndex, equal);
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
                    SetBit(dst, dstIndex, GetBit((BitMap *)rightP, rightIndex) == *(long *)leftP);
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
                    /* BUG: x+ct < y and then x-ct > y can't both hold, so a float equals no int on its right: (6 div 2)=3 gives 0 ($2103D4 scs, $210422 ble) */
                    tmpX = *(extended *)leftP;
                    tmpX += ct;
                    convX = (extended)*(long *)rightP;
                    equal = tmpX < convX;
                    if (equal) {
                        tmpX = *(extended *)leftP;
                        tmpX -= ct;
                        convX = (extended)*(long *)rightP;
                        equal = tmpX > convX;
                    }
                    SetBit(dst, dstIndex, equal);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* BUG: |a-b| < ct: absolute and strict, so with quad-CT 0 a float
                   never equals itself and tiny values all compare equal */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    diffX = *(extended *)leftP;
                    diffX -= *(extended *)rightP;
                    tmpX = fabs(diffX);
                    SetBit(dst, dstIndex, tmpX < ct);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                /* BUG: compared exactly, without quad-CT */
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, *(extended *)leftP == tmpX);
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
                    SetBit(dst, dstIndex, GetBit((BitMap *)leftP, leftIndex) == *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* BUG: compared exactly, without quad-CT */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)leftP, leftIndex);
                    SetBit(dst, dstIndex, *(extended *)rightP == tmpX);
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
                        *d++ = ~(*r++ ^ *l++);
                    return errNone;
                }
                SetWatchCursor();
                while (count--) {
                    long rb = GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, rb == GetBit((BitMap *)leftP, leftIndex));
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

/* A!=B into the bit result args->dst. ($210922) */
APLError DyNotEqual(struct ScalarKernelArgs *args)
{
    extended diffX, tmpX, convX, ct;
    long equal, words;
    long count, dstIndex, rightIndex, leftIndex;
    BitMap *dst;
    void *rightP, *leftP;

    ct = CurTask.quadCT;        /* an absolute tolerance */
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
            while (count--) {
                /* BUG: tests '=' (seq, copied from DyEqual), so 'a'!='b' gives 0 */
                SetBit(dst, dstIndex, *(unsigned char *)leftP == *(unsigned char *)rightP);
                dstIndex += args->dstStep;
                leftP = (unsigned char *)leftP + args->leftStep;
                rightP = (unsigned char *)rightP + args->rightStep;
            }
            break;

        case tInt:
            leftP = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                rightP = (long *)args->rightData + args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP != *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP = (long *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* y-ct < x < y+ct, the right way round */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    tmpX = *(extended *)rightP;
                    tmpX += ct;
                    convX = (extended)*(long *)leftP;
                    equal = tmpX > convX;
                    if (equal) {
                        tmpX = *(extended *)rightP;
                        tmpX -= ct;
                        convX = (extended)*(long *)leftP;
                        equal = tmpX < convX;
                    }
                    SetBit(dst, dstIndex, !equal);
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
                    SetBit(dst, dstIndex, GetBit((BitMap *)rightP, rightIndex) != *(long *)leftP);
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
                    /* BUG: the same impossible pair as DyEqual, then inverted: a float is unequal to every int on its right ($210CFE scs, $210D4C ble) */
                    tmpX = *(extended *)leftP;
                    tmpX += ct;
                    convX = (extended)*(long *)rightP;
                    equal = tmpX < convX;
                    if (equal) {
                        tmpX = *(extended *)leftP;
                        tmpX -= ct;
                        convX = (extended)*(long *)rightP;
                        equal = tmpX > convX;
                    }
                    SetBit(dst, dstIndex, !equal);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* BUG: |a-b| < ct: absolute and strict, so with quad-CT 0 a float
                   never equals itself and tiny values all compare equal */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    diffX = *(extended *)leftP;
                    diffX -= *(extended *)rightP;
                    tmpX = fabs(diffX);
                    equal = tmpX < ct;
                    SetBit(dst, dstIndex, !equal);
                    dstIndex += args->dstStep;
                    leftP = (extended *)leftP + args->leftStep;
                    rightP = (extended *)rightP + args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                /* BUG: compared exactly, without quad-CT */
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, *(extended *)leftP != tmpX);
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
                    SetBit(dst, dstIndex, GetBit((BitMap *)leftP, leftIndex) != *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP = (long *)rightP + args->rightStep;
                }
                break;
            case tFloat:
                /* BUG: compared exactly, without quad-CT */
                rightP = (extended *)args->rightData + args->rightIndex;
                while (count--) {
                    tmpX = (extended)GetBit((BitMap *)leftP, leftIndex);
                    SetBit(dst, dstIndex, *(extended *)rightP != tmpX);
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
                        *d++ = *r++ ^ *l++;
                    return errNone;
                }
                SetWatchCursor();
                while (count--) {
                    long rb = GetBit((BitMap *)rightP, rightIndex);
                    SetBit(dst, dstIndex, rb != GetBit((BitMap *)leftP, leftIndex));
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
