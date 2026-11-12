/* CODE 20 - the boolean functions and/or/nand/nor, less-or-equal, and not.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The dyadic kernels get a ScalarKernelArgs block from ScalarDyadic: base,
 * start index and element step of the result and of each operand (step 0
 * repeats a scalar), and a count; args->dstStep is the result step. The
 * result is a packed bit array written with SetBit.
 */
#include "MacAPL.h"

/* An integer operand of a boolean function must be 0 or 1. */
#define CHECK_INT_BOOL(n) \
    do { if (!((n) == 1 || (n) == 0)) return errDomain; } while (0)

/* A float operand counts as 0 within quad-CT of 0 and as 1 within quad-CT
   of 1 (strictly, so NaN fails); anything else is a DOMAIN ERROR. */
#define FLOAT_BOOL(x, b) \
    do { \
        if ((x) < ct && (x) > -ct) \
            (b) = 0; \
        else if ((x) < onePlusCT && (x) > oneMinusCT) \
            (b) = 1; \
        else \
            return errDomain; \
    } while (0)

/* The body shared by and, or, nand and nor: the four kernels are the same
   code with OP (&& or ||) and NOT (! or nothing) for each element, and WOP
   and WNOT for the word-at-a-time path on two whole bitmaps. */
#define LOGICAL_KERNEL(OP, NOT, WOP, WNOT) \
    extended ct, oneMinusCT, onePlusCT; \
    long bit, wordCount, leftBool, rightBool, count; \
    long dstIndex, rightIndex, leftIndex; \
    BitMap *dst, *leftBits, *rightBits; \
    void *leftP, *rightP; \
    \
    ct = CurTask.quadCT; \
    oneMinusCT = 1.0 - ct; \
    onePlusCT = 1.0 + ct; \
    count = args->count; \
    if (!(args->resultType == tBits || args->resultType == tPictureBits)) \
        return errDomain; \
    dst = args->dst; \
    dstIndex = args->dstIndex; \
    \
    switch (args->leftType) { \
    case tInt: \
        leftP = (long *)args->leftData + args->leftIndex; \
        switch (args->rightType) { \
        case tInt: \
            rightP = (long *)args->rightData + args->rightIndex; \
            while (count--) { \
                CHECK_INT_BOOL(*(long *)leftP); \
                CHECK_INT_BOOL(*(long *)rightP); \
                bit = *(long *)leftP OP *(long *)rightP; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (long *)leftP + args->leftStep; \
                rightP = (long *)rightP + args->rightStep; \
            } \
            break; \
        case tFloat: \
            rightP = (extended *)args->rightData + args->rightIndex; \
            while (count--) { \
                CHECK_INT_BOOL(*(long *)leftP); \
                FLOAT_BOOL(*(extended *)rightP, rightBool); \
                bit = *(long *)leftP OP rightBool; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (long *)leftP + args->leftStep; \
                rightP = (extended *)rightP + args->rightStep; \
            } \
            break; \
        case tBits: \
        case tPictureBits: \
            rightBits = args->rightData; \
            rightIndex = args->rightIndex; \
            while (count--) { \
                CHECK_INT_BOOL(*(long *)leftP); \
                bit = *(long *)leftP OP GetBit(rightBits, rightIndex); \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (long *)leftP + args->leftStep; \
                rightIndex += args->rightStep; \
            } \
            break; \
        default: \
            return errDomain; \
        } \
        break; \
    \
    case tFloat: \
        leftP = (extended *)args->leftData + args->leftIndex; \
        switch (args->rightType) { \
        case tInt: \
            rightP = (long *)args->rightData + args->rightIndex; \
            while (count--) { \
                FLOAT_BOOL(*(extended *)leftP, leftBool); \
                CHECK_INT_BOOL(*(long *)rightP); \
                bit = leftBool OP *(long *)rightP; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (extended *)leftP + args->leftStep; \
                rightP = (long *)rightP + args->rightStep; \
            } \
            break; \
        case tFloat: \
            rightP = (extended *)args->rightData + args->rightIndex; \
            while (count--) { \
                FLOAT_BOOL(*(extended *)leftP, leftBool); \
                FLOAT_BOOL(*(extended *)rightP, rightBool); \
                bit = leftBool OP rightBool; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (extended *)leftP + args->leftStep; \
                rightP = (extended *)rightP + args->rightStep; \
            } \
            break; \
        case tBits: \
        case tPictureBits: \
            rightBits = args->rightData; \
            rightIndex = args->rightIndex; \
            while (count--) { \
                FLOAT_BOOL(*(extended *)leftP, leftBool); \
                bit = leftBool OP GetBit(rightBits, rightIndex); \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftP = (extended *)leftP + args->leftStep; \
                rightIndex += args->rightStep; \
            } \
            break; \
        default: \
            return errDomain; \
        } \
        break; \
    \
    case tBits: \
    case tPictureBits: \
        leftBits = args->leftData; \
        leftIndex = args->leftIndex; \
        switch (args->rightType) { \
        case tInt: \
            rightP = (long *)args->rightData + args->rightIndex; \
            while (count--) { \
                CHECK_INT_BOOL(*(long *)rightP); \
                bit = GetBit(leftBits, leftIndex) OP *(long *)rightP; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftIndex += args->leftStep; \
                rightP = (long *)rightP + args->rightStep; \
            } \
            break; \
        case tFloat: \
            rightP = (extended *)args->rightData + args->rightIndex; \
            while (count--) { \
                FLOAT_BOOL(*(extended *)rightP, rightBool); \
                bit = GetBit(leftBits, leftIndex) OP rightBool; \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftIndex += args->leftStep; \
                rightP = (extended *)rightP + args->rightStep; \
            } \
            break; \
        case tBits: \
        case tPictureBits: \
            rightBits = args->rightData; \
            rightIndex = args->rightIndex; \
            /* Two whole bitmaps: combine them a word at a time. Only the \
               left bitmap's size is checked (as in the = and times kernels). */ \
            if ((long)leftBits->bounds.bottom * leftBits->bounds.right == count \
                && leftIndex == 0 && rightIndex == 0 && dstIndex == 0 \
                && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) { \
                wordCount = leftBits->rowBytes; \
                wordCount >>= 1; \
                wordCount = leftBits->bounds.bottom * wordCount; \
                leftP = (char *)leftBits + 14;      /* the bits follow the BitMap */ \
                rightP = (char *)rightBits + 14; \
                dst = (BitMap *)((char *)dst + 14); \
                while (wordCount--) { \
                    *(unsigned short *)dst = WNOT(*(unsigned short *)leftP WOP *(unsigned short *)rightP); \
                    leftP = (unsigned short *)leftP + 1; \
                    rightP = (unsigned short *)rightP + 1; \
                    dst = (BitMap *)((unsigned short *)dst + 1); \
                } \
                break; \
            } \
            SetWatchCursor(); \
            while (count--) { \
                bit = GetBit(leftBits, leftIndex) OP GetBit(rightBits, rightIndex); \
                SetBit(dst, dstIndex, NOT bit); \
                dstIndex += args->dstStep; \
                leftIndex += args->leftStep; \
                rightIndex += args->rightStep; \
            } \
            break; \
        default: \
            return errDomain; \
        } \
        break; \
    \
    default: \
        return errDomain; \
    } \
    return errNone

/* A and B. ($140000) */
APLError ScalarAnd(struct ScalarKernelArgs *args)
{
    LOGICAL_KERNEL(&&, , &, );
}

/* A <= B. ($140B90) */
APLError ScalarLessEq(struct ScalarKernelArgs *args)
{
    extended ct;
    long bit, wordCount, count;
    long dstIndex, rightIndex, leftIndex;
    BitMap *dst, *leftBits, *rightBits;
    void *leftP, *rightP;

    ct = CurTask.quadCT;
    count = args->count;
    if (!(args->resultType == tBits || args->resultType == tPictureBits))
        return errDomain;
    dst = args->dst;
    dstIndex = args->dstIndex;

    switch (args->leftType) {
    case tChar:
        leftP = (unsigned char *)args->leftData + args->leftIndex;
        if (args->rightType != tChar)
            return errDomain;
        rightP = (unsigned char *)args->rightData + args->rightIndex;
        /* BUG: tests for equal, and only the first element, then returns
           ($140C38): 'ab'<='ac' is 'a'='a' once, the rest left unset */
        SetBit(dst, dstIndex, *(unsigned char *)leftP == *(unsigned char *)rightP);
        break;

    case tInt:
        leftP = (long *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                SetBit(dst, dstIndex, *(long *)leftP <= *(long *)rightP);
                dstIndex += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                bit = *(extended *)rightP + ct >= (extended)*(long *)leftP;
                SetBit(dst, dstIndex, bit);
                dstIndex += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightBits = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                SetBit(dst, dstIndex, GetBit(rightBits, rightIndex) >= *(long *)leftP);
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
                /* BUG: quad-CT on the wrong side, a + ct <= b: 2.0<=2 gives 0 */
                bit = *(extended *)leftP + ct <= (extended)*(long *)rightP;
                SetBit(dst, dstIndex, bit);
                dstIndex += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                bit = *(extended *)leftP <= *(extended *)rightP + ct;
                SetBit(dst, dstIndex, bit);
                dstIndex += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightBits = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                SetBit(dst, dstIndex,
                       *(extended *)leftP <= (extended)GetBit(rightBits, rightIndex));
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
        leftBits = args->leftData;
        leftIndex = args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                SetBit(dst, dstIndex, GetBit(leftBits, leftIndex) <= *(long *)rightP);
                dstIndex += args->dstStep;
                leftIndex += args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                SetBit(dst, dstIndex,
                       *(extended *)rightP >= (extended)GetBit(leftBits, leftIndex));
                dstIndex += args->dstStep;
                leftIndex += args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightBits = args->rightData;
            rightIndex = args->rightIndex;
            /* Two whole bitmaps: a <= b is (not a) or b, a word at a time.
               Only the left bitmap's size is checked. */
            if ((long)leftBits->bounds.bottom * leftBits->bounds.right == count
                && leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                wordCount = leftBits->rowBytes;
                wordCount >>= 1;
                wordCount = leftBits->bounds.bottom * wordCount;
                leftP = (char *)leftBits + 14;      /* the bits follow the BitMap */
                rightP = (char *)rightBits + 14;
                dst = (BitMap *)((char *)dst + 14);
                while (wordCount--) {
                    *(unsigned short *)dst = ~(*(unsigned short *)leftP & ~*(unsigned short *)rightP);
                    leftP = (unsigned short *)leftP + 1;
                    rightP = (unsigned short *)rightP + 1;
                    dst = (BitMap *)((unsigned short *)dst + 1);
                }
                break;
            }
            SetWatchCursor();
            while (count--) {
                bit = GetBit(rightBits, rightIndex);
                SetBit(dst, dstIndex, bit >= GetBit(leftBits, leftIndex));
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
    return errNone;
}

/* A nand B. ($1413AE) */
APLError ScalarNand(struct ScalarKernelArgs *args)
{
    LOGICAL_KERNEL(&&, !, &, ~);
}

/* A nor B. ($141F88) */
APLError ScalarNor(struct ScalarKernelArgs *args)
{
    LOGICAL_KERNEL(||, !, |, ~);
}

/* A or B. ($142B62) */
APLError ScalarOr(struct ScalarKernelArgs *args)
{
    LOGICAL_KERNEL(||, , |, );
}

/* not B: a boolean of B's shape (a picture gives picture bits). ($1436F2) */
APLError PrimMonadicNot(void)
{
    extended x, ct;
    unsigned long *dstWords, *srcWords;
    void *src;
    BitMap *dst;
    long i, rank, count;
    APLType resultType;
    APLError err;
    APLValueHandle result, value;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    rank = (*value)->rank;
    /* the width of the new bitmap */
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(*value)[rank - 1];
    if ((*value)->type == tPict || (*value)->type == tPictureBits)
        resultType = tPictureBits;
    else
        resultType = tBits;
    if ((err = NewValue(&result, NULL, resultType, rank, count)) != errNone) {
        HUnlock((Handle)value);
        return err;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HLock((Handle)result);
    dst = VData(*result);
    i = 0;
    src = VData(*value);

    switch ((*value)->type) {
    case tInt:
        while (count--) {
            if (*(long *)src == 0)
                SetBit(dst, i, 1);
            else if (*(long *)src == 1)
                SetBit(dst, i, 0);
            else
                goto domainError;
            i++;
            src = (long *)src + 1;
        }
        break;

    case tFloat:
        ct = CurTask.quadCT;
        while (count--) {
            x = *(extended *)src;
            if (x < ct && x > -ct)
                SetBit(dst, i, 1);
            else if (x > 1.0 - ct && x < 1.0 + ct)
                SetBit(dst, i, 0);
            else
                goto domainError;
            i++;
            src = (extended *)src + 1;
        }
        break;

    case tByteBool:
        /* no domain check: any non-zero byte gives 0 */
        while (count--) {
            if (*(unsigned char *)src == 0)
                SetBit(dst, i, 1);
            else
                SetBit(dst, i, 0);
            i++;
            src = (unsigned char *)src + 1;
        }
        break;

    case tPict:
        /* BUG (new): the original picture was locked above and is never
           unlocked, since value now names the converted copy ($14371E) */
        if ((err = ObjToPackedBool(&value)) != errNone)
            goto conversionFailed;  /* BUG: skips DisposeValue(result) and returns errDomain */
        HLock((Handle)value);
        src = VData(*value);
        /* BUG: rowBytes * rows / 4 longs: a one-row bitmap up to 16 wide gets
           none complemented, and a trailing odd word is left out ($143A9A) */
        count = ((BitMap *)src)->rowBytes * ((BitMap *)src)->bounds.bottom;
        count >>= 2;
        srcWords = (unsigned long *)((char *)src + 14);     /* the bits follow the BitMap */
        dstWords = (unsigned long *)((char *)dst + 14);
        while (count--)
            *dstWords++ = ~*srcWords++;
        DisposeValue(value);
        value = NULL;
        break;

    case tBits:
    case tPictureBits:
        /* BUG: rowBytes * rows / 4 longs, as above ($143B00) */
        count = ((BitMap *)src)->rowBytes * ((BitMap *)src)->bounds.bottom;
        count >>= 2;
        srcWords = (unsigned long *)((char *)src + 14);
        dstWords = (unsigned long *)((char *)dst + 14);
        while (count--)
            *dstWords++ = ~*srcWords++;
        break;

    default:
        goto domainError;
    }

    if (value != NULL)
        HUnlock((Handle)value);
    HUnlock((Handle)result);
    err = PopAndDispose();
    err = PushValue(result);
    return err;

domainError:
    DisposeValue(result);
conversionFailed:
    HUnlock((Handle)value);
    return errDomain;
}
