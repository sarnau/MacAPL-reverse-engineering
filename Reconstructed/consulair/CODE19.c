/* CODE 19 (the monadic scalar functions: MonMagnitude |B, MonCeiling, MonNaturalLog,
 * MonExponential, MonFactorial !B, MonFloor, MonConjugateIdentity +B, MonNegate -B,
 * MonPiTimes, MonReciprocal, MonRoll ?B, MonSignum) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 7598 bytes of the segment, 6872 decided by the
 * compiler and identical, 726 filled in by the linker (282 fields: jump-table calls,
 * A5 offsets of gTasks, gCurTask, LMULS, LDIVS, _L2X, _C2X, _X2L, _X2B and the SANE
 * glue AbsX/TruncX/LnX/ExpX/PiX/RandomX, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE19.c 19
 *
 * Same behaviour as src/CODE19_monmath.c, bugs included (ceiling of a negative whole
 * number through trunc, |B and !B leaving B locked, roll freeing its locked argument,
 * reciprocal of booleans ignoring B, log without a domain test). Matched in 2 compiles.
 * What the exact form showed:
 *  - one frame template, copied from function to function: value, result, err, count,
 *    n, rank, src, dst (then x, or ct and oneMinusCT), even where n or rank is unused;
 *    there is no separate i: the shape-copy loop reuses count
 *    (for (count = 0; count < rank; count++)), so count is a signed long (bge), not
 *    src/'s unsigned long; in MonNegate/MonPiTimes the n slot is bitIndex;
 *  - src and dst are char * with explicit steps (dst += 10; src += 4), except in
 *    MonFactorial, which has typed long * and extended * pointers with *src++ / *dst++, its
 *    own frame (value, result, original, err, count, n, i, fact, dst, src) and i doubling
 *    as the 12! product (i *= n--, LMULS);
 *  - the closing sequence is err = PopAndDispose(); err = PushValue(result); return err;
 *    (MonFactorial alone discards PopAndDispose's result; MonRoll stores PopValue's);
 *  - int and byte operands of log/exp go through the extended local: x = *(long *)src;
 *    *(extended *)dst = log(x); a float operand is passed directly;
 *  - |n| is n >= 0 ? n : -n; -B is 0 - x for ints, 0.0 - x for floats (the 0.0 literal),
 *    and (char)(0 - *src) for byte booleans (a byte subtract, then ext.w/ext.l);
 *  - ceiling and floor put the pass-through group (case 2, 4, 12, 13, 14) BEFORE the
 *    float case; the floor/ceiling rounding is the SANE trunc of *src + ct (or of
 *    *src -/+ oneMinusCT, with oneMinusCT = 1 - ct, 1 an int through _L2X), then _X2L;
 *  - MonConjugateIdentity's switch has no 'break' after its only case group (the
 *    'break' adds a second jump);
 *  - MonRoll converts the random number through an extended local: x = randomx(
 *    &gTasks[gCurTask].quadRL); rnd = x; then *p = (rnd - 1) % n + origin (LDIVS);
 *    its frame is value, work, err, count, two unused longs, p, rnd, origin, n, x;
 *  - the literals after the code are 479001600.0 (12!), 0.0 and 1.0, in that order;
 *    1.0 is shared by the two uses in MonReciprocal;
 *  - the dispatch shape (cmpi.b chain, or andi.w/subq chain) is the compiler's choice
 *    from the case values; the source is an ordinary switch on (*value)->type.
 * The declarations below are only what CODE 19 needs, with the binary's offsets
 * (tInt 2, tFloat 3, tByteBool 4, tPict 12, tBits 13, tPictureBits 14, errDomain 12,
 * errNotInThisVersion 17; quadIO +$13E, quadCT +$142, quadRL +$154 in a task record).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
struct TaskRecord {
    char pad0[0x13E];
    long quadIO;                        /* +$13E */
    extended quadCT;                    /* +$142 */
    char pad1[0x154 - 0x14C];
    extended quadRL;                    /* +$154 */
    char pad2[0x19A - 0x15E];
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern long PeekValue();
extern long PopValue();
extern long PushValue();
extern long PopAndDispose();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long ObjToInteger();
extern long ObjToPackedBool();
extern long ObjDeepCopy();
extern long GetBit();
extern extended fabs();
extern extended trunc();
extern extended log();
extern extended exp();
extern extended pi();
extern extended randomx();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long MonMagnitude()
{
    APLValueHandle b;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;

    err = PeekValue(&b, 0);
    if (err)
        return err;
    HLock(b);
    count = ValueCount(b);
    src = VData(*b);
    rank = (*b)->rank;
    switch ((*b)->type) {
    case 2:
        err = NewValue(&result, 0, 2, rank, count);
        if (err)
            return err;
        dst = VData(*result);
        while (count--) {
            n = *(long *)src;
            *(long *)dst = n >= 0 ? n : -n;
            dst += 4;
            src += 4;
        }
        break;
    case 3:
        err = NewValue(&result, 0, 3, rank, count);
        if (err)
            return err;
        dst = VData(*result);
        while (count--) {
            *(extended *)dst = fabs(*(extended *)src);
            dst += 10;
            src += 10;
        }
        break;
    case 4:
    case 12:
    case 13:
    case 14:
        HUnlock(b);
        return 0;
    default:
        HUnlock(b);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*b)->shape[count];
    HUnlock(b);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonCeiling()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;
    extended ct;
    extended oneMinusCT;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 14:
        HUnlock(value);
        return 0;
    case 3:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        ct = gTasks[gCurTask].quadCT;
        oneMinusCT = 1 - ct;
        while (count--) {
            if (*(extended *)src < 0)
                *(long *)dst = trunc(*(extended *)src + ct);
            else
                *(long *)dst = trunc(*(extended *)src + oneMinusCT);
            dst += 4;
            src += 10;
        }
        break;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonNaturalLog()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;
    extended x;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            x = *(long *)src;
            *(extended *)dst = log(x);
            dst += 10;
            src += 4;
        }
        break;
    case 3:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            *(extended *)dst = log(*(extended *)src);
            dst += 10;
            src += 10;
        }
        break;
    case 4:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            x = *src;
            *(extended *)dst = log(x);
            dst += 10;
            src += 1;
        }
        break;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonExponential()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;
    extended x;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            x = *(long *)src;
            *(extended *)dst = exp(x);
            dst += 10;
            src += 4;
        }
        break;
    case 3:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            *(extended *)dst = exp(*(extended *)src);
            dst += 10;
            src += 10;
        }
        break;
    case 4:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            x = *src;
            *(extended *)dst = exp(x);
            dst += 10;
            src += 1;
        }
        break;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonFactorial()
{
    APLValueHandle value;
    APLValueHandle result;
    APLValueHandle original;
    long err;
    long count;
    long n;
    long i;
    extended fact;
    extended *dst;
    long *src;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    original = value;
    err = ObjToInteger(&value);
    if (err == 12)
        return 17;
    if (err)
        return err;
    count = ValueCount(value);
    err = NewValue(&result, 0, 3, (*value)->rank, count);
    if (err)
        goto done;
    for (i = 0; i < (*value)->rank; i++)
        (*result)->shape[i] = (*value)->shape[i];
    HLock(value);
    HLock(result);
    src = (long *)VData(*value);
    dst = (extended *)VData(*result);
    while (count--) {
        n = *src++;
        if (n < 1) {
            err = 12;
            DisposeValue(result);
            goto done;
        }
        if (n <= 12) {
            i = 1;
            while (n)
                i *= n--;
            fact = i;
        } else {
            fact = 479001600.0;
            while (n > 12)
                fact = fact * n--;
        }
        *dst++ = fact;
    }
    HUnlock(value);
    HUnlock(result);
    PopAndDispose();
    err = PushValue(result);
done:
    if (value != original)
        DisposeValue(value);
    return err;
}

long MonFloor()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;
    extended ct;
    extended oneMinusCT;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 14:
        HUnlock(value);
        return 0;
    case 3:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        ct = gTasks[gCurTask].quadCT;
        oneMinusCT = 1 - ct;
        while (count--) {
            if (*(extended *)src < 0)
                *(long *)dst = trunc(*(extended *)src - oneMinusCT);
            else
                *(long *)dst = trunc(*(extended *)src + ct);
            dst += 4;
            src += 10;
        }
        break;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonConjugateIdentity()
{
    APLValueHandle b;
    APLValueHandle bOrig;
    long err;

    err = PeekValue(&b, 0);
    if (err)
        return err;
    switch ((*b)->type) {
    case 4:
    case 12:
    case 14:
        bOrig = b;
        err = ObjToPackedBool(&b);
        if (err)
            return err;
        if (bOrig != b) {
            PopAndDispose();
            err = PushValue(b);
        }
    }
    return err;
}

long MonNegate()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long bitIndex;
    long rank;
    char *src;
    char *dst;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            *(long *)dst = 0 - *(long *)src;
            dst += 4;
            src += 4;
        }
        break;
    case 3:
        err = NewValue(&result, 0, 3, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            *(extended *)dst = 0.0 - *(extended *)src;
            dst += 10;
            src += 10;
        }
        break;
    case 4:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            *(long *)dst = (char)(0 - *src);
            dst += 4;
            src += 1;
        }
        break;
    case 13:
    case 14:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        bitIndex = 0;
        while (count--) {
            *(long *)dst = GetBit(src, bitIndex++) ? -1 : 0;
            dst += 4;
        }
        break;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonPiTimes()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long bitIndex;
    long rank;
    char *src;
    char *dst;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    rank = (*value)->rank;
    err = NewValue(&result, 0, 3, rank, count);
    if (err) {
        HUnlock(value);
        return err;
    }
    dst = VData(*result);
    src = VData(*value);
    switch ((*value)->type) {
    case 2:
        while (count--) {
            *(extended *)dst = pi() * *(long *)src;
            dst += 10;
            src += 4;
        }
        break;
    case 3:
        while (count--) {
            *(extended *)dst = pi() * *(extended *)src;
            dst += 10;
            src += 10;
        }
        break;
    case 4:
        while (count--) {
            *(extended *)dst = pi() * *src;
            dst += 10;
            src += 1;
        }
        break;
    case 13:
    case 14:
        bitIndex = 0;
        while (count--) {
            *(extended *)dst = GetBit(src, bitIndex++) ? pi() : 0.0;
            dst += 10;
        }
        break;
    default:
        DisposeValue(result);
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonReciprocal()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    rank = (*value)->rank;
    err = NewValue(&result, 0, 3, rank, count);
    if (err) {
        HUnlock(value);
        return err;
    }
    dst = VData(*result);
    src = VData(*value);
    switch ((*value)->type) {
    case 2:
        while (count--) {
            *(extended *)dst = 1.0 / *(long *)src;
            dst += 10;
            src += 4;
        }
        break;
    case 3:
        while (count--) {
            *(extended *)dst = 1.0 / *(extended *)src;
            dst += 10;
            src += 10;
        }
        break;
    case 4:
    case 12:
    case 13:
    case 14:
        while (count--) {
            *(extended *)dst = 1.0;
            dst += 10;
        }
        break;
    default:
        DisposeValue(result);
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long MonRoll()
{
    APLValueHandle value;
    APLValueHandle work;
    long err;
    long count;
    long unused1;
    long unused2;
    long *p;
    long rnd;
    long origin;
    long n;
    extended x;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    work = value;
    err = ObjToInteger(&work);
    if (err)
        return err;
    err = ObjDeepCopy(&work);
    if (err)
        return err;
    count = ValueCount(work);
    HLock(work);
    p = (long *)VData(*work);
    origin = gTasks[gCurTask].quadIO;
    while (count--) {
        n = *p;
        if (n < 0) {
            DisposeValue(work);
            return 12;
        }
        if (n) {
            x = randomx(&gTasks[gCurTask].quadRL);
            rnd = x;
            *p = (rnd - 1) % n + origin;
        }
        p++;
    }
    HUnlock(work);
    err = PopValue(&value);
    err = PushValue(work);
    return err;
}

long MonSignum()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long n;
    long rank;
    char *src;
    char *dst;
    extended x;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    src = VData(*value);
    rank = (*value)->rank;
    switch ((*value)->type) {
    case 2:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            n = *(long *)src;
            if (n > 0)
                *(long *)dst = 1;
            else if (n == 0)
                *(long *)dst = 0;
            else
                *(long *)dst = -1;
            dst += 4;
            src += 4;
        }
        break;
    case 3:
        err = NewValue(&result, 0, 2, rank, count);
        if (err) {
            HUnlock(value);
            return err;
        }
        dst = VData(*result);
        while (count--) {
            x = *(extended *)src;
            if (!x)
                *(long *)dst = 0;
            else if (x < 0)
                *(long *)dst = -1;
            else
                *(long *)dst = 1;
            dst += 4;
            src += 10;
        }
        break;
    case 4:
    case 12:
    case 13:
    case 14:
        HUnlock(value);
        return 0;
    default:
        HUnlock(value);
        return 12;
    }
    for (count = 0; count < rank; count++)
        (*result)->shape[count] = (*value)->shape[count];
    HUnlock(value);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}
