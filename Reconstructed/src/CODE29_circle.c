/* CODE 29 - the dyadic scalar kernel for circle (A○B) and the circle
 * functions themselves.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The circle functions are evaluated on SANE extended with the numerically
 * careful forms (expm1, log1p and atan). Only an unknown selector gives
 * DOMAIN ERROR; an argument outside a function's domain gives a NaN.
 */
#include "MacAPL.h"

/* A○B for int, float and packed-bit operands; the result is always float.
   ($1D0000) */
APLError ScalarKernelCircle(struct ScalarKernelArgs *args)
{
    extended rightX;
    APLError err;
    long selector, count, rightIndex, leftIndex;
    extended *dst;
    void *rightP, *leftP;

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
                selector = *(long *)leftP;
                rightX = (extended)*(long *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                selector = *(long *)leftP;
                rightX = *(extended *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightP = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                selector = *(long *)leftP;
                rightX = (extended)GetBit((BitMap *)rightP, rightIndex);
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftP = (long *)leftP + args->leftStep;
                rightIndex += args->rightStep;
            }
            break;
        default:
            return errDomain;
        }
        break;

    case tFloat:
        /* BUG: the selector is converted with _X2L, which truncates toward zero
           with no integer check, so 1.7○X computes 1○X and ¯2.7○X computes ¯2○X */
        leftP = (extended *)args->leftData + args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                selector = (long)*(extended *)leftP;
                rightX = (extended)*(long *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                selector = (long)*(extended *)leftP;
                rightX = *(extended *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftP = (extended *)leftP + args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightP = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                selector = (long)*(extended *)leftP;
                rightX = (extended)GetBit((BitMap *)rightP, rightIndex);
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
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
        leftP = args->leftData;
        leftIndex = args->leftIndex;
        switch (args->rightType) {
        case tInt:
            rightP = (long *)args->rightData + args->rightIndex;
            while (count--) {
                selector = GetBit((BitMap *)leftP, leftIndex);
                rightX = (extended)*(long *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftIndex += args->leftStep;
                rightP = (long *)rightP + args->rightStep;
            }
            break;
        case tFloat:
            rightP = (extended *)args->rightData + args->rightIndex;
            while (count--) {
                selector = GetBit((BitMap *)leftP, leftIndex);
                rightX = *(extended *)rightP;
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
                leftIndex += args->leftStep;
                rightP = (extended *)rightP + args->rightStep;
            }
            break;
        case tBits:
        case tPictureBits:
            rightP = args->rightData;
            rightIndex = args->rightIndex;
            while (count--) {
                selector = GetBit((BitMap *)leftP, leftIndex);
                rightX = (extended)GetBit((BitMap *)rightP, rightIndex);
                if ((err = CircleFunctionEval(dst, selector, rightX)) != errNone)
                    return err;
                dst += args->dstStep;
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

/* *result = selector ○ x, for selectors -7..7. Arguments below 2^-33 in
   magnitude take the shortcut f(x) = x for the odd functions. ($1D0800) */
APLError CircleFunctionEval(extended *result, long selector, extended x)
{
    extended acc, u, k, t, tiny;

    tiny = scalb(-33, 1);           /* 2^-33 */
    switch (selector) {
    case -7:                        /* atanh x = log1p(2|x| / (1-|x|)) / 2 */
        t = fabs(x);
        if (!(t < tiny)) {
            acc = log1(2 * t / (1 - t));
            acc *= 0.5;
            t = acc;
        }
        /* BUG (new): copysign's result is thrown away and |atanh x| is stored, so
           the odd functions ¯7 ¯5 5 7 lose the sign of a negative x: ¯7○¯0.5
           gives 0.549 instead of ¯0.549 ($1D0902-$1D090E; also $1D0BC0,
           $1D119A, $1D1372) */
        copysign(x, t);
        *result = t;
        break;

    case -6:                        /* acosh |x| = log1p((t-1) + sqrt(t-1) sqrt(t+1)) */
        t = fabs(x);
        acc = sqrt(t + 1);
        u = sqrt(t - 1) + acc;
        acc = sqrt(t - 1) * u;
        *result = log1(acc);
        break;

    case -5:                        /* asinh x = log1p(t + t / (1/t + sqrt(1 + 1/t^2))) */
        t = fabs(x);
        if (!(t < tiny)) {
            acc = sqrt(1 / ipower(t, 2) + 1);
            u = 1 / t + acc;
            acc = t;
            acc /= u;
            acc += t;
            t = log1(acc);
        }
        copysign(x, t);             /* BUG (new): result discarded, see -7 */
        *result = t;
        break;

    case -4:                        /* sqrt(x^2 - 1) */
        acc = ipower(x, 2) - 1;
        *result = sqrt(acc);
        break;

    case -3:
        *result = atan(x);
        break;

    case -2:                        /* acos x = 2 atan(sqrt((1-x) / (1+x))) */
        t = x;
        acc = atan(sqrt((1 - t) / (1 + t)));
        acc *= 2;
        *result = acc;
        break;

    case -1:                        /* asin x = atan(x / sqrt(1 - x^2)) */
        t = fabs(x);
        if (!(t < 0.5)) {
            /* BUG (new): the careful form of 1 - t^2 for t >= 0.5 should be
               2(1-t) - (1-t)^2; the code subtracts 1 - t^2 instead, which gives
               (1-t)^2, so asin is computed as atan(x / (1-|x|)): ¯1○0.5 gives
               0.785 (π÷4) instead of 0.524 ($1D0D6E-$1D0E10) */
            acc = sqrt((1 - t) * 2 - (1 - ipower(t, 2)));
            u = x;
            u /= acc;
            t = atan(u);
        } else if (!(t < tiny)) {
            acc = sqrt(1 - ipower(t, 2));
            u = x;
            u /= acc;
            t = atan(u);
        } else
            t = x;
        *result = t;
        break;

    case 0:                         /* sqrt(1 - x^2) */
        *result = sqrt(1 - ipower(x, 2));
        break;

    case 1:
        *result = sin(x);
        break;

    case 2:
        *result = cos(x);
        break;

    case 3:
        *result = tan(x);
        break;

    case 4:                         /* sqrt(1 + x^2) */
        acc = ipower(x, 2) + 1;
        *result = sqrt(acc);
        break;

    case 5:                         /* sinh x = (e + e/(e+1)) / 2 with e = expm1 |x| */
        t = fabs(x);
        if (!(t < tiny)) {
            t = exp1(t);
            acc = inf();
            if (t != acc) {
                acc = 1 + t;
                u = t;
                u /= acc;
                u += t;
                u *= 0.5;
                t = u;
            }
        }
        copysign(x, t);             /* BUG (new): result discarded, see -7 */
        *result = t;
        break;

    case 6:                         /* cosh x = e/2 + 0.25/(e/2) with e = exp |x| */
        t = exp(fabs(x));
        acc = 0.5;
        acc *= t;
        u = 0.5;
        u *= t;
        k = 0.25;
        k /= u;
        acc += k;
        *result = acc;
        break;

    case 7:                         /* tanh x = -m / (m + 2) with m = expm1(-2|x|) */
        t = fabs(x);
        if (!(t < tiny)) {
            acc = t;
            acc *= -2;
            t = exp1(acc);
            acc = -t;
            acc /= 2 + t;
            t = acc;
        }
        copysign(x, t);             /* BUG (new): result discarded, see -7 */
        *result = t;
        break;

    default:
        return errDomain;
    }
    return errNone;
}
