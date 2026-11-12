/* CODE 18 - dyadic scalar kernels: binomial, logarithm, maximum, minimum,
 * residue and power (A!B, A log B, A max B, A min B, A|B, A*B).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Every kernel has the same shape: switch on the result type chosen by
 * SelectScalarKernel, then on the left type, then on the right type; each
 * leaf is a typed loop over args->count elements. Pointers step by
 * args->dstStep (result), leftStep and rightStep elements (0 repeats a
 * scalar). Bit operands keep a running bit index and are read with GetBit.
 * A type pair that has no leaf gives errDomain.
 *
 * Conversions from extended to long (_X2L) truncate toward zero: the runtime
 * does FOTTI ($0016, truncate to integer) before FX2L, whatever the rounding mode.
 */
#include "MacAPL.h"

/* 32-bit n!; 1 for n <= 1, negative n included. ($120000) */
long IntFactorial(long n0)
{
    long product, n;

    product = 1;
    n = n0;
    while (n > 1)
        product *= n--;             /* no overflow check: 13! already wraps */
    return product;
}

/* x is not within ctLong of the whole number n (n is x rounded) */
#define NotWhole(x, n)  ((x) > (extended)((n) + ctLong) || (x) < (extended)((n) - ctLong))

/* The binomial itself: B! / (A! x (B-A)!) in 32 bits */
#define Binomial(a, b)  (IntFactorial(b) / (IntFactorial(a) * IntFactorial((b) - (a))))

/* A!B, integer result only. ($12003E) */
APLError DyBinomialInt(struct ScalarKernelArgs *args)
{
    long ctLong, count, a, b;
    long *dst, *li, *ri;
    extended *lx, *rx;
    BitMap *lBits, *rBits;
    unsigned long lBit, rBit;

    /* BUG: the integer tolerance is quad-CT rounded to a long, which is 0,
       so only exact integers pass the NotWhole tests */
    ctLong = (long)CurTask.quadCT;
    count = args->count;
    switch (args->resultType) {
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = *li;
                    b = *ri;
                    /* BUG: IntFactorial is 32-bit, so A!B is garbage once B > 12 */
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    li += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = *li;
                    b = (long)*rx;
                    if (NotWhole(*rx, b))
                        return errDomain;
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    li += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    a = *li;
                    b = GetBit(rBits, rBit);
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    li += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tFloat:
            lx = (extended *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = (long)*lx;
                    if (NotWhole(*lx, a))
                        return errDomain;
                    b = *ri;
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    lx += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = (long)*lx;
                    if (NotWhole(*lx, a))
                        return errDomain;
                    b = (long)*rx;
                    if (NotWhole(*rx, b))
                        return errDomain;
                    *dst = Binomial(a, b);
                    /* BUG (new, $120592): the binomial just stored is overwritten
                       with A+B rounded, so float!float gives A+B (2.0!5.0 is 7) */
                    *dst = (long)(*lx + *rx);
                    dst += args->dstStep;
                    lx += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    a = (long)*lx;
                    if (NotWhole(*lx, a))
                        return errDomain;
                    b = GetBit(rBits, rBit);
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    lx += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = GetBit(lBits, lBit);
                    b = *ri;
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    a = GetBit(lBits, lBit);
                    b = (long)*rx;
                    if (NotWhole(*rx, b))
                        return errDomain;
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    a = GetBit(lBits, lBit);
                    b = GetBit(rBits, rBit);
                    *dst = Binomial(a, b);
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    rBit += args->rightStep;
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
    /* The binary reaches this return through a branch island at $120A0C to
       $120A26, which Ghidra split off as ReturnErrNone_120A26 */
    return errNone;
}

/* A log B = ln B / ln A, float result. ($120A2C)
   BUG: no domain checks: A or B <= 0 gives NaN or -INF, 1 log B gives INF and
   1 log 1 NaN, all without DOMAIN ERROR. */
APLError DyLogarithm(struct ScalarKernelArgs *args)
{
    extended lnLeft, lnRight, leftX, rightX;
    long count;
    extended *dst, *lx, *rx;
    long *li, *ri;
    BitMap *lBits, *rBits;
    unsigned long lBit, rBit;

    count = args->count;
    if (args->resultType != tFloat)
        return errDomain;
    dst = (extended *)args->dst + args->dstIndex;
    switch (args->leftType) {
    case tInt:
        li = (long *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            ri = (long *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)*li;
                rightX = (extended)*ri;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                li += args->leftStep;
                ri += args->rightStep;
            }
            break;
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)*li;
                rightX = *rx;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                li += args->leftStep;
                rx += args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rBits = (BitMap *)args->rightData;
            rBit = args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)*li;
                rightX = (extended)GetBit(rBits, rBit);
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                li += args->leftStep;
                rBit += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;
    case tFloat:
        lx = (extended *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            ri = (long *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = *lx;
                rightX = (extended)*ri;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lx += args->leftStep;
                ri += args->rightStep;
            }
            break;
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = *lx;
                rightX = *rx;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lx += args->leftStep;
                rx += args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rBits = (BitMap *)args->rightData;
            rBit = args->rightIndex;
            while (count-- != 0) {
                leftX = *lx;
                rightX = (extended)GetBit(rBits, rBit);
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lx += args->leftStep;
                rBit += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;
    case tBits:
    case tPictureBits:
        lBits = (BitMap *)args->leftData;
        lBit = args->leftIndex;
        switch (args->rightType) {
        case tInt:
            ri = (long *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)GetBit(lBits, lBit);
                rightX = (extended)*ri;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lBit += args->leftStep;
                ri += args->rightStep;
            }
            break;
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)GetBit(lBits, lBit);
                rightX = *rx;
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lBit += args->leftStep;
                rx += args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rBits = (BitMap *)args->rightData;
            rBit = args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)GetBit(lBits, lBit);
                rightX = (extended)GetBit(rBits, rBit);
                lnLeft = log(leftX);
                lnRight = log(rightX);
                lnRight /= lnLeft;
                *dst = lnRight;
                dst += args->dstStep;
                lBit += args->leftStep;
                rBit += args->rightStep;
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

/* A max B. ($121436) No quad-CT. Integer results take int and bit operands,
   float results need a float on one side, bit results (OR) need two bit
   operands. Each operand is read again for the result, so GetBit is called
   twice. */
APLError DyMaximum(struct ScalarKernelArgs *args)
{
    long count;
    unsigned long dstBit, lBit, rBit;
    long *dst, *li, *ri;
    extended *dstX, *lx, *rx;
    BitMap *dstBits, *lBits, *rBits;

    count = args->count;
    switch (args->resultType) {
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dst = *li > *ri ? *li : *ri;
                    dst += args->dstStep;
                    li += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    *dst = *li > GetBit(rBits, rBit) ? *li : GetBit(rBits, rBit);
                    dst += args->dstStep;
                    li += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dst = GetBit(lBits, lBit) > *ri ? GetBit(lBits, lBit) : *ri;
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    ri += args->rightStep;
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
        dstX = (extended *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = (extended)*li > *rx ? (extended)*li : *rx;
                    dstX += args->dstStep;
                    li += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tFloat:
            lx = (extended *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx > (extended)*ri ? *lx : (extended)*ri;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx > *rx ? *lx : *rx;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx > (extended)GetBit(rBits, rBit)
                            ? *lx : (extended)GetBit(rBits, rBit);
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = (extended)GetBit(lBits, lBit) > *rx
                            ? (extended)GetBit(lBits, lBit) : *rx;
                    dstX += args->dstStep;
                    lBit += args->leftStep;
                    rx += args->rightStep;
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
    case tBits:
    case tPictureBits:
        dstBits = (BitMap *)args->dst;
        dstBit = args->dstIndex;
        switch (args->leftType) {
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    SetBit(dstBits, dstBit, GetBit(lBits, lBit) > GetBit(rBits, rBit)
                                            ? GetBit(lBits, lBit) : GetBit(rBits, rBit));
                    dstBit += args->dstStep;
                    lBit += args->leftStep;
                    rBit += args->rightStep;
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

/* A min B: DyMaximum with the comparisons reversed; bit results are AND. ($121C72) */
APLError DyMinimum(struct ScalarKernelArgs *args)
{
    long count;
    unsigned long dstBit, lBit, rBit;
    long *dst, *li, *ri;
    extended *dstX, *lx, *rx;
    BitMap *dstBits, *lBits, *rBits;

    count = args->count;
    switch (args->resultType) {
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dst = *li < *ri ? *li : *ri;
                    dst += args->dstStep;
                    li += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    *dst = *li < GetBit(rBits, rBit) ? *li : GetBit(rBits, rBit);
                    dst += args->dstStep;
                    li += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dst = GetBit(lBits, lBit) < *ri ? GetBit(lBits, lBit) : *ri;
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    ri += args->rightStep;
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
        dstX = (extended *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = (extended)*li < *rx ? (extended)*li : *rx;
                    dstX += args->dstStep;
                    li += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tFloat:
            lx = (extended *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx < (extended)*ri ? *lx : (extended)*ri;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx < *rx ? *lx : *rx;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    *dstX = *lx < (extended)GetBit(rBits, rBit)
                            ? *lx : (extended)GetBit(rBits, rBit);
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    *dstX = (extended)GetBit(lBits, lBit) < *rx
                            ? (extended)GetBit(lBits, lBit) : *rx;
                    dstX += args->dstStep;
                    lBit += args->leftStep;
                    rx += args->rightStep;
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
    case tBits:
    case tPictureBits:
        dstBits = (BitMap *)args->dst;
        dstBit = args->dstIndex;
        switch (args->leftType) {
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    SetBit(dstBits, dstBit, GetBit(lBits, lBit) < GetBit(rBits, rBit)
                                            ? GetBit(lBits, lBit) : GetBit(rBits, rBit));
                    dstBit += args->dstStep;
                    lBit += args->leftStep;
                    rBit += args->rightStep;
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

/* A|B. ($1224AE) A = 0 gives B. Otherwise r = B rem A (integers: the sign of B;
   floats: the IEEE remainder, |r| <= |A|/2), then r += A when r lies outside
   [0,A] (A > 0) or [A,0] (A <= 0), so the result takes the sign of A.
   No quad-CT. A bit operand is read with GetBit at every use. */
APLError DyResidue(struct ScalarKernelArgs *args)
{
    extended rem;
    long r, count;
    unsigned long dstBit, lBit, rBit;
    long *dst, *li, *ri;
    extended *dstX, *lx, *rx;
    BitMap *dstBits, *lBits, *rBits;

    count = args->count;
    switch (args->resultType) {
    case tInt:
        dst = (long *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (*li == 0)
                        r = *ri;
                    else
                        r = *ri % *li;
                    if (*li > 0) {
                        if (r < 0 || r > *li)
                            r += *li;
                    } else {
                        if (r > 0 || r < *li)
                            r += *li;
                    }
                    *dst = r;
                    dst += args->dstStep;
                    li += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    if (*li == 0)
                        r = GetBit(rBits, rBit);
                    else
                        r = GetBit(rBits, rBit) % *li;
                    if (*li > 0) {
                        if (r < 0 || r > *li)
                            r += *li;
                    } else {
                        if (r > 0 || r < *li)
                            r += *li;
                    }
                    *dst = r;
                    dst += args->dstStep;
                    li += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (GetBit(lBits, lBit) == 0)
                        r = *ri;
                    else
                        r = *ri % GetBit(lBits, lBit);
                    if (GetBit(lBits, lBit) > 0) {
                        if (r < 0 || GetBit(lBits, lBit) < r)
                            r += GetBit(lBits, lBit);
                    } else {
                        if (r > 0 || GetBit(lBits, lBit) > r)
                            r += GetBit(lBits, lBit);
                    }
                    *dst = r;
                    dst += args->dstStep;
                    lBit += args->leftStep;
                    ri += args->rightStep;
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
        dstX = (extended *)args->dst + args->dstIndex;
        switch (args->leftType) {
        case tInt:
            li = (long *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (*li == 0)
                        rem = *rx;
                    else
                        rem = remainder(*rx, (extended)*li);
                    if ((extended)*li > 0.0) {
                        if (rem < 0.0 || rem > (extended)*li)
                            rem += (extended)*li;
                    } else {
                        if (rem > 0.0 || rem < (extended)*li)
                            rem += (extended)*li;
                    }
                    *dstX = rem;
                    dstX += args->dstStep;
                    li += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tFloat:
            lx = (extended *)args->leftData + args->leftIndex;
            switch (args->rightType) {
            case tInt:
                ri = (long *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (!*lx)                   /* a truth test (_X2B), not a compare */
                        rem = (extended)*ri;
                    else
                        rem = remainder((extended)*ri, *lx);
                    if (*lx > 0.0) {
                        if (rem < 0.0 || rem > *lx)
                            rem += *lx;
                    } else {
                        if (rem > 0.0 || rem < *lx)
                            rem += *lx;
                    }
                    *dstX = rem;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    ri += args->rightStep;
                }
                break;
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (!*lx)
                        rem = *rx;
                    else
                        rem = remainder(*rx, *lx);
                    if (*lx > 0.0) {
                        if (rem < 0.0 || rem > *lx)
                            rem += *lx;
                    } else {
                        if (rem > 0.0 || rem < *lx)
                            rem += *lx;
                    }
                    *dstX = rem;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rx += args->rightStep;
                }
                break;
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    if (!*lx)
                        rem = (extended)GetBit(rBits, rBit);
                    else
                        rem = remainder((extended)GetBit(rBits, rBit), *lx);
                    if (*lx > 0.0) {
                        if (rem < 0.0 || rem > *lx)
                            rem += *lx;
                    } else {
                        if (rem > 0.0 || rem < *lx)
                            rem += *lx;
                    }
                    *dstX = rem;
                    dstX += args->dstStep;
                    lx += args->leftStep;
                    rBit += args->rightStep;
                }
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tFloat:
                rx = (extended *)args->rightData + args->rightIndex;
                while (count-- != 0) {
                    if (GetBit(lBits, lBit) == 0)
                        rem = *rx;
                    else
                        rem = remainder(*rx, (extended)GetBit(lBits, lBit));
                    if ((extended)GetBit(lBits, lBit) > 0.0) {
                        if (rem < 0.0 || rem > (extended)GetBit(lBits, lBit))
                            rem += (extended)GetBit(lBits, lBit);
                    } else {
                        if (rem > 0.0 || rem < (extended)GetBit(lBits, lBit))
                            rem += (extended)GetBit(lBits, lBit);
                    }
                    *dstX = rem;
                    dstX += args->dstStep;
                    lBit += args->leftStep;
                    rx += args->rightStep;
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
    case tBits:
    case tPictureBits:
        dstBits = (BitMap *)args->dst;
        dstBit = args->dstIndex;
        switch (args->leftType) {
        case tBits:
        case tPictureBits:
            lBits = (BitMap *)args->leftData;
            lBit = args->leftIndex;
            switch (args->rightType) {
            case tBits:
            case tPictureBits:
                rBits = (BitMap *)args->rightData;
                rBit = args->rightIndex;
                while (count-- != 0) {
                    /* BUG (new, $1232E8): boolean A|B copies B and never reads A,
                       so 1|1 gives 1 (it is 0; A|B on booleans is (~A)^B) */
                    SetBit(dstBits, dstBit, GetBit(rBits, rBit));
                    dstBit += args->dstStep;
                    lBit += args->leftStep;
                    rBit += args->rightStep;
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

/* A*B, float result. ($1233BE) Integer and bit exponents go through ipower
   (XpwrI), float exponents through power (XpwrY). No domain checks: ¯8*÷3
   gives NaN and 0*¯1 INF instead of DOMAIN ERROR. */
APLError DyPower(struct ScalarKernelArgs *args)
{
    extended leftX;
    long count;
    unsigned long lBit, rBit;
    extended *dst, *lx, *rx;
    long *li, *ri;
    BitMap *lBits, *rBits;

    count = args->count;
    if (args->resultType != tFloat)
        return errDomain;
    dst = (extended *)args->dst + args->dstIndex;
    switch (args->leftType) {
    case tInt:
        li = (long *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            ri = (long *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)*li;
                /* BUG: the 32-bit exponent goes to SANE as a 16-bit INTEGER, so
                   only its low word counts: 2*65536 gives 1 */
                *dst = ipower(leftX, *ri);
                dst += args->dstStep;
                li += args->leftStep;
                ri += args->rightStep;
            }
            break;
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)*li;
                *dst = power(leftX, *rx);
                dst += args->dstStep;
                li += args->leftStep;
                rx += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;
    case tFloat:
        lx = (extended *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            ri = (long *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                *dst = ipower(*lx, *ri);        /* BUG: low 16 bits of the exponent */
                dst += args->dstStep;
                lx += args->leftStep;
                ri += args->rightStep;
            }
            break;
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                *dst = power(*lx, *rx);
                dst += args->dstStep;
                lx += args->leftStep;
                rx += args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rBits = (BitMap *)args->rightData;
            rBit = args->rightIndex;
            while (count-- != 0) {
                *dst = ipower(*lx, GetBit(rBits, rBit));
                dst += args->dstStep;
                lx += args->leftStep;
                rBit += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;
    case tBits:
    case tPictureBits:
        lBits = (BitMap *)args->leftData;
        lBit = args->leftIndex;
        switch (args->rightType) {
        case tFloat:
            rx = (extended *)args->rightData + args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)GetBit(lBits, lBit);
                *dst = power(leftX, *rx);
                dst += args->dstStep;
                lBit += args->leftStep;
                rx += args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rBits = (BitMap *)args->rightData;
            rBit = args->rightIndex;
            while (count-- != 0) {
                leftX = (extended)GetBit(lBits, lBit);
                *dst = ipower(leftX, GetBit(rBits, rBit));
                dst += args->dstStep;
                lBit += args->leftStep;
                rBit += args->rightStep;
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
