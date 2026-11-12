/* CODE 42 - reshape and shape (dyadic and monadic rho).
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* S rho R: S is on top of the value stack, R below it. ($2A0000) */
APLError PrimReshape(void)
{
    APLValueHandle shape, data, result, unpacked;
    APLValue *s, *d;
    APLType dataType, shapeType;
    long rank, i;
    unsigned long total, n, a;
    long chunkBytes;
    void *shapeCursor;
    char *dst;
    APLError err;

    if ((err = PeekValue(&shape, 0)) != errNone)
        return err;
    if ((err = PeekValue(&data, 1)) != errNone)
        return err;

    /* Boolean data is reshaped one byte per element and packed again at the end */
    dataType = (*data)->type;
    if (dataType != tByteBool) {
        if (dataType == tBits || dataType == tPictureBits) {
            if ((err = ObjToByteBool(&data)) != errNone)
                return err;
            PopValue(&shape);       /* replace R on the stack by its byte copy */
            PopAndDispose();
            PushValue(data);
            PushValue(shape);
        } else
            dataType = tNone;
    }

    s = *shape;     /* BUG: dereferenced before NewValue; a heap compaction leaves it stale */
    if (s->rank > 1)
        return errRank;
    shapeType = s->type;
    if (!(shapeType == tInt || shapeType == tFloat || shapeType == tByteBool
          || shapeType == tBits || shapeType == tPictureBits))
        return errDomain;

    rank = ValueCount(shape);
    /* BUG: gScalarExtent (the width of a new bitmap value) is not set here */
    if ((err = NewValue(&result, NULL, (*data)->type, (unsigned char)rank, 0)) != errNone)
        return err;
    shapeCursor = VData(s);
    d = *result;
    total = 1;
    if (shapeType == tInt) {
        for (i = 0; i < rank; i++) {
            if (*(long *)shapeCursor < 0) {
                DisposeValue(result);
                return errDomain;
            }
            VShape(d)[i] = *(long *)shapeCursor;
            total *= *(unsigned long *)shapeCursor;     /* BUG: 32-bit product, overflow unchecked */
            shapeCursor = (long *)shapeCursor + 1;
        }
    } else if (shapeType == tFloat) {
        DisposeValue(result);
        return errNotInThisVersion;                     /* even 2.0 rho R */
    } else if (shapeType == tByteBool) {
        for (i = 0; i < rank; i++) {
            VShape(d)[i] = *(unsigned char *)shapeCursor;
            total *= *(unsigned char *)shapeCursor;
            shapeCursor = (unsigned char *)shapeCursor + 1;
        }
    } else {                                            /* tBits, tPictureBits */
        for (i = 0; i < rank; i++) {
            a = GetBit((BitMap *)shapeCursor, i);
            VShape(d)[i] = a;
            total *= a;
        }
    }
    if ((long)total < 0) {                              /* only a negative product is caught */
        DisposeValue(result);
        return errDomain;
    }
    if ((err = SetValueCount(result, total)) != errNone) {
        DisposeValue(result);
        return err;
    }

    /* Fill: copy R's first n = min(total, count R) elements until total is used up */
    s = *data;
    dst = VData(*result);
    n = ValueCount(data);
    if ((long)total < (long)n)
        n = total;
    chunkBytes = (signed char)gElemSize[(*data)->type] * (long)n;
    while ((long)total > 0) {
        /* BUG: the last pass copies a whole chunk, past the end of the result when
           count R doesn't divide total; with an empty R, n = 0 and this never ends */
        BlockMove(VData(s), dst, chunkBytes);
        dst += chunkBytes;
        total -= n;
    }

    unpacked = result;
    if (dataType == tByteBool || dataType == tBits
        || (dataType == tPictureBits && (*result)->rank != 2)) {
        if ((err = ObjToPackedBool(&result)) != errNone)
            return err;
        DisposeValue(unpacked);
    } else if (dataType == tPictureBits) {
        if ((err = ObjToPictureBitmap(&result)) != errNone)
            return err;
        DisposeValue(unpacked);
    }
    PopAndDispose();
    PopAndDispose();
    PushValue(result);
    return errNone;
}

/* rho B: the shape of B as an integer vector. ($2A0472) */
APLError PrimShape(void)
{
    APLValueHandle b, result;
    APLValue *src, *dst;
    unsigned long rank, i;
    APLError err;

    if ((err = PeekValue(&b, 0)) == errNone) {
        rank = (*b)->rank;
        if ((err = NewValue(&result, NULL, tInt, 1, rank)) == errNone) {
            src = *b;
            dst = *result;
            for (i = 0; i < rank; i++)
                ((long *)VData(dst))[i] = VShape(src)[i];
            VShape(dst)[0] = rank;
            PopAndDispose();
            PushValue(result);
        }
    }
    return err;
}
