/* CODE 19 - monadic scalar functions: magnitude, ceiling, natural log,
 * exponential, factorial, floor, conjugate, negate, pi times, reciprocal,
 * roll and signum.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Most of them follow one pattern: peek the argument (it stays on the value
 * stack), lock it, make a result of the same rank and count, fill it, copy
 * the shape, unlock, then replace the argument by the result. Conversions
 * from extended to long (_X2L) truncate toward zero: FOTTI ($0016), then FX2L.
 */
#include "MacAPL.h"

static const extended kFactorialLimitX = 479001600.0;  /* 12!, at $131D90 */

/* |B: absolute value; booleans, pictures and bitmaps are returned as they are. ($130000) */
APLError MonMagnitude(void)
{
    APLValueHandle b, result;
    long count, rank, i, n;
    void *src, *dst;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    HLock((Handle)b);
    count = ValueCount(b);
    src = VData(*b);
    rank = (*b)->rank;
    switch ((*b)->type) {
    case tInt:
        /* BUG (new, $1300A6): a failed NewValue returns with B still locked */
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone)
            return err;
        dst = VData(*result);
        while (count-- != 0) {
            n = *(long *)src;
            *(long *)dst = n < 0 ? -n : n;      /* -(-2147483648) stays negative */
            dst = (long *)dst + 1;
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone)
            return err;                         /* BUG (new, $130136): B left locked */
        dst = VData(*result);
        while (count-- != 0) {
            *(extended *)dst = fabs(*(extended *)src);
            dst = (extended *)dst + 1;
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
    case tPict:
    case tBits:
    case tPictureBits:
        HUnlock((Handle)b);
        return errNone;
    default:
        HUnlock((Handle)b);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*b)[i];
    HUnlock((Handle)b);
    PopAndDispose();
    return PushValue(result);
}

/* ceiling B, integer result. ($130250) quad-CT is an absolute tolerance.
   Integers, booleans, pictures and bitmaps are returned as they are. */
APLError MonCeiling(void)
{
    APLValueHandle value, result;
    long count;
    long rank, i;
    extended *src;
    long *dst;
    extended ct, oneMinusCT;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tFloat:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        ct = CurTask.quadCT;
        oneMinusCT = 1 - ct;
        while (count-- != 0) {
            if (*src < 0)
                /* BUG: tint truncates toward zero, so a negative whole number
                   comes out one too high: ceiling -2.0 is -1 */
                *dst = tint(*src + ct);
            else
                *dst = tint(*src + oneMinusCT);
            dst++;
            src++;
        }
        break;
    case tInt:
    case tByteBool:
    case tPict:
    case tBits:
    case tPictureBits:
        HUnlock((Handle)value);
        return errNone;
    default:
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* natural log B, float result. ($130504)
   BUG: no sign test, so log 0 gives -INF and log -1 NaN instead of DOMAIN ERROR. */
APLError MonNaturalLog(void)
{
    APLValueHandle value, result;
    long count;
    long rank, i;
    void *src;
    extended *dst;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tInt:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = log((extended)*(long *)src);
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = log(*(extended *)src);
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = log((extended)*(char *)src);
            src = (char *)src + 1;
        }
        break;
    default:    /* BUG: no tBits case, so every packed boolean (a literal 0 or 1, a
                   comparison result) is a DOMAIN ERROR; bitmaps and pictures too */
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* *B: e to the B, float result. ($130814) */
APLError MonExponential(void)
{
    APLValueHandle value, result;
    long count;
    long rank, i;
    void *src;
    extended *dst;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tInt:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = exp((extended)*(long *)src);
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = exp(*(extended *)src);
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *dst++ = exp((extended)*(char *)src);
            src = (char *)src + 1;
        }
        break;
    default:    /* BUG: no tBits case, so every packed boolean (a literal 0 or 1, a
                   comparison result) is a DOMAIN ERROR; bitmaps and pictures too */
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* !B, float result. ($130B24) B goes through ObjToInteger, whose loose float
   test rounds !2.7 to !3; anything it rejects gives NOT IN THIS VERSION, since
   there is no gamma function. */
APLError MonFactorial(void)
{
    APLValueHandle value, original, result;
    long count, i;
    long n, product;
    long *src;
    extended *dst;
    extended fact;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    original = value;
    err = ObjToInteger(&value);
    if (err == errDomain)
        return errNotInThisVersion;
    if (err != errNone)
        return err;
    count = ValueCount(value);
    if ((err = NewValue(&result, NULL, tFloat, (*value)->rank, count)) != errNone)
        goto done;
    for (i = 0; i < (*value)->rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HLock((Handle)value);
    HLock((Handle)result);
    src = VData(*value);
    dst = VData(*result);
    while (count-- != 0) {
        n = *src++;
        if (n < 1) {
            /* BUG: !0 is DOMAIN ERROR (APL gives 1), and this exit skips the
               HUnlocks, leaving B locked */
            err = errDomain;
            DisposeValue(result);
            goto done;
        }
        if (n <= 12) {
            product = 1;
            while (n != 0)
                product *= n--;
            fact = (extended)product;
        } else {
            /* past 12! the product goes on in SANE: 12! x 13 x ... x n */
            fact = kFactorialLimitX;
            while (n > 12)
                fact = fact * (extended)n--;
        }
        *dst++ = fact;
    }
    HUnlock((Handle)value);
    HUnlock((Handle)result);
    PopAndDispose();
    err = PushValue(result);
done:
    if (value != original)      /* the integer copy ObjToInteger made */
        DisposeValue(value);
    return err;
}

/* floor B, integer result. ($130D9A) quad-CT is an absolute tolerance.
   Integers, booleans, pictures and bitmaps are returned as they are. */
APLError MonFloor(void)
{
    APLValueHandle value, result;
    long count;
    long rank, i;
    extended *src;
    long *dst;
    extended ct, oneMinusCT;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tFloat:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        ct = CurTask.quadCT;
        oneMinusCT = 1 - ct;
        while (count-- != 0) {
            if (*src < 0)
                *dst = tint(*src - oneMinusCT);
            else
                *dst = tint(*src + ct);
            dst++;
            src++;
        }
        break;
    case tInt:
    case tByteBool:
    case tPict:
    case tBits:
    case tPictureBits:
        HUnlock((Handle)value);
        return errNone;
    default:
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* +B: identity, except that byte booleans and pictures become packed
   booleans. Everything else, tBits included, is left on the stack as it is. ($131050) */
APLError MonConjugateIdentity(void)
{
    APLValueHandle b, bOrig;
    APLError err;

    if ((err = PeekValue(&b, 0)) != errNone)
        return err;
    switch ((*b)->type) {
    case tByteBool:
    case tPict:
    case tPictureBits:
        bOrig = b;
        if ((err = ObjToPackedBool(&b)) != errNone)
            return err;
        if (bOrig != b) {
            PopAndDispose();
            err = PushValue(b);
        }
        break;
    }
    return err;
}

/* -B. Booleans and bitmaps give integers 0 and -1. ($1310E0) */
APLError MonNegate(void)
{
    APLValueHandle value, result;
    long count;
    unsigned long bitIndex;
    long rank, i;
    void *src, *dst;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tInt:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *(long *)dst = 0 - *(long *)src;    /* no overflow check */
            dst = (long *)dst + 1;
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            /* 0 - x (the constant 0.0 at $131D9A), so -0 comes out as +0 */
            *(extended *)dst = 0.0 - *(extended *)src;
            dst = (extended *)dst + 1;
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            *(long *)dst = (char)-*(char *)src; /* negated as a byte, then sign-extended */
            dst = (long *)dst + 1;
            src = (char *)src + 1;
        }
        break;
    case tBits:
    case tPictureBits:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        bitIndex = 0;
        while (count-- != 0) {
            *(long *)dst = GetBit((BitMap *)src, bitIndex++) ? -1 : 0;
            dst = (long *)dst + 1;
        }
        break;
    default:
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* circle B: pi times B, float result. ($131450) The result is made before
   the type is checked. */
APLError MonPiTimes(void)
{
    APLValueHandle value, result;
    long count;
    unsigned long bitIndex;
    long rank, i;
    void *src;
    extended *dst;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    rank = (*value)->rank;
    if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
        HUnlock((Handle)value);
        return err;
    }
    dst = VData(*result);
    src = VData(*value);
    switch ((*value)->type) {
    case tInt:
        while (count-- != 0) {
            *dst++ = pi() * (extended)*(long *)src;
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        while (count-- != 0) {
            *dst++ = pi() * *(extended *)src;
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
        while (count-- != 0) {
            *dst++ = pi() * (extended)*(char *)src;
            src = (char *)src + 1;
        }
        break;
    case tBits:
    case tPictureBits:
        bitIndex = 0;
        while (count-- != 0)
            *dst++ = GetBit((BitMap *)src, bitIndex++) ? pi() : 0.0;
        break;
    default:
        DisposeValue(result);
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* divide B: reciprocal, float result. ($13172C) No zero check: divide 0 is +INF. */
APLError MonReciprocal(void)
{
    APLValueHandle value, result;
    long count, rank, i;
    void *src;
    extended *dst;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    rank = (*value)->rank;
    if ((err = NewValue(&result, NULL, tFloat, rank, count)) != errNone) {
        HUnlock((Handle)value);
        return err;
    }
    dst = VData(*result);
    src = VData(*value);
    switch ((*value)->type) {
    case tInt:
        while (count-- != 0) {
            *dst++ = 1.0 / (extended)*(long *)src;      /* 1.0 is the constant at $131DA4 */
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        while (count-- != 0) {
            *dst++ = 1.0 / *(extended *)src;
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
    case tPict:
    case tBits:
    case tPictureBits:
        /* BUG: B is never read: every element becomes 1.0, so divide 0 1 0
           gives 1 1 1 instead of DOMAIN ERROR */
        while (count-- != 0)
            *dst++ = 1.0;
        break;
    default:
        DisposeValue(result);
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}

/* ?B: each n > 0 becomes quad-IO + ((RandomX(quad-RL) - 1) mod n); 0 stays 0. ($13198C) */
APLError MonRoll(void)
{
    APLValueHandle value, work;
    long count;
    long *p;
    long rnd, origin, n;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    work = value;
    if ((err = ObjToInteger(&work)) != errNone)
        return err;
    if ((err = ObjDeepCopy(&work)) != errNone)     /* a temporary is not copied */
        return err;
    count = ValueCount(work);
    HLock((Handle)work);
    p = VData(*work);
    origin = CurTask.quadIO;
    while (count-- != 0) {
        if ((n = *p) < 0) {
            /* BUG: work is freed while locked and, for a temporary B, while it
               is still on the value stack, which disposes it again later */
            DisposeValue(work);
            return errDomain;
        }
        if (n != 0) {
            rnd = (long)randomx(&CurTask.quadRL);
            *p = (rnd - 1) % n + origin;
        }
        p++;
    }
    HUnlock((Handle)work);
    /* BUG: when ObjToInteger made a copy, the original temporary is popped
       but never freed */
    PopValue(&value);
    return PushValue(work);
}

/* times B: signum, integer result; booleans, pictures and bitmaps are
   returned as they are. ($131AEC) */
APLError MonSignum(void)
{
    APLValueHandle value, result;
    long count;
    long rank, i, n;
    void *src;
    long *dst;
    extended x;
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    HLock((Handle)value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case tInt:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            if ((n = *(long *)src) > 0)
                *dst = 1;
            else if (n == 0)
                *dst = 0;
            else
                *dst = -1;
            dst++;
            src = (long *)src + 1;
        }
        break;
    case tFloat:
        if ((err = NewValue(&result, NULL, tInt, rank, count)) != errNone) {
            HUnlock((Handle)value);
            return err;
        }
        dst = VData(*result);
        while (count-- != 0) {
            x = *(extended *)src;
            if (!x)                             /* a truth test (_X2B), not a compare */
                *dst = 0;
            else if (x < 0)
                *dst = -1;
            else
                *dst = 1;
            dst++;
            src = (extended *)src + 1;
        }
        break;
    case tByteBool:
    case tPict:
    case tBits:
    case tPictureBits:
        HUnlock((Handle)value);
        return errNone;
    default:
        HUnlock((Handle)value);
        return errDomain;
    }
    for (i = 0; i < rank; i++)
        VShape(*result)[i] = VShape(*value)[i];
    HUnlock((Handle)value);
    PopAndDispose();
    return PushValue(result);
}
