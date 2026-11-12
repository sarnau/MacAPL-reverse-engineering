/* CODE 21 - indexing, assignment (plain and indexed), and branch.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* One per axis of the indexed array (20 bytes, built in a NewPtr block).
   The positions run like an odometer, the last axis fastest. */
typedef struct AxisDesc {
    long *data;                 /* +$0 index values (integers), NULL = elided axis */
    long count;                 /* +$4 positions on this axis (index count or axis length) */
    long pos;                   /* +$8 current position */
    APLValueHandle index;       /* +$C index value, unlocked at the end; NULL = elided */
    long stride;                /* +$10 bytes (bits for a bitmap) per step on this axis (signed: LMULS) */
} AxisDesc;

/* The APL-font bytes of the two input/output names */
enum { kQuoteQuad = 0xB2, kQuad = 0xC2 };

/* A[I] or A[I;J;...]: A on top of the value stack, below it the index (one
   value, or a nested list from ';' with NULL for an elided axis). Bitmaps
   and pictures are indexed as byte booleans and packed again. ($150000) */
APLError PrimIndex(void)
{
    APLValueHandle array, index, result, axisIndex, unpacked;
    APLValue *a, *ix, *r;
    AxisDesc *axes, *ax;
    long origType, axisCount, axis, resultRank, elemSize, len, pos, bound, io;
    long resultCount;
    unsigned long stride;                /* unsigned (LMULU); resultCount is signed (LMULS) */
    char *base, *src, *dst;
    void *item;
    APLError err;

    if ((err = PeekValue(&array, 0)) != errNone)
        return err;
    origType = (*array)->type;
    switch (origType) {
    case tByteBool:
        break;
    case tPict:
        if ((err = ObjToPackedBool(&array)) != errNone)
            return err;
        PopAndDispose();
        PushValue(array);
        /* fall through - and from bits to byte booleans */
    case tBits:
    case tPictureBits:
        if ((err = ObjToByteBool(&array)) != errNone)
            return err;
        PopAndDispose();
        PushValue(array);
        break;
    default:
        origType = tNone;
    }
    HLock((Handle)array);
    a = *array;
    if ((err = PeekValue(&index, 1)) != errNone)
        return err;                     /* A stays locked */
    HLock((Handle)index);
    ix = *index;
    if (a->rank == 0) {
        err = errRank;
        goto unlock;
    }
    elemSize = gElemSize[a->type];

    if (ix->type == tNested) {
        /* A[I;J;...]: one entry per axis */
        if (ix->rank != 1) {
            err = errDomain;
            goto unlock;
        }
        axisCount = VShape(ix)[0];
        if (a->rank != axisCount) {
            err = errRank;
            goto unlock;
        }
        if ((axes = (AxisDesc *)NewPtr(sizeof(AxisDesc) * axisCount)) == NULL) {
            err = errWSFull;
            goto unlock;
        }
        resultCount = 1;
        resultRank = 0;
        ElementPtr(ix, &item, axisCount - 1);
        axis = axisCount - 1;
        ax = &axes[axis];
        stride = elemSize;
        for (; axis >= 0; axis--) {
            axisIndex = *(APLValueHandle *)item;
            /* BUG: the original handle is kept, so the integer copy made
               below is never unlocked or freed */
            ax->index = axisIndex;
            if (axisIndex == NULL) {
                ax->data = NULL;
                len = VShape(a)[axis];
                resultRank++;
            } else {
                if ((err = ObjToInteger(&axisIndex)) != errNone) {
                    DisposePtr((Ptr)axes);
                    goto unlock;
                }
                HLock((Handle)axisIndex);
                ax->data = VData(*axisIndex);
                len = ValueCount(axisIndex);
                resultRank += (*axisIndex)->rank;
            }
            ax->stride = stride;
            stride = VShape(a)[axis] * stride;
            ax->pos = 0;
            ax->count = len;
            resultCount = len * resultCount;
            item = (APLValueHandle *)item - 1;
            ax--;
        }
    } else {
        /* V[I] */
        axisCount = 1;
        if (a->rank != 1) {
            err = errRank;
            goto unlock;
        }
        if ((axes = (AxisDesc *)NewPtr(sizeof(AxisDesc))) == NULL) {
            err = errWSFull;
            goto unlock;
        }
        a = *array;
        HUnlock((Handle)index);
        if ((err = ObjToInteger(&index)) != errNone) {
            DisposePtr((Ptr)axes);
            err = errDomain;
            goto unlock;
        }
        /* BUG: the integer copy replaces index here and is never freed */
        HLock((Handle)index);
        ix = *index;
        axes->index = index;
        axes->data = VData(ix);
        axes->stride = elemSize;
        resultRank = ix->rank;
        resultCount = ValueCount(index);
        axes->count = resultCount;
        axes->pos = 0;
    }

    if ((err = NewValue(&result, NULL, a->type, (unsigned char)resultRank, resultCount)) != errNone) {
        DisposePtr((Ptr)axes);
        return err;                     /* BUG: everything is left locked */
    }
    HLock((Handle)result);
    r = *result;
    bound = ValueCount(array);
    dst = VData(r);
    base = VData(a);
    io = CurTask.quadIO;
    if (io == 0)
        bound--;
    /* BUG: an index passes when 0 <= i - quad-IO <= bound, and bound is the
       count of the whole array (less 1 only for quad-IO 0), not the length
       of the axis: V[1+rho V] and M[5;1] (M 2 by 3) read past the data */
    while (resultCount-- != 0) {
        src = base;
        for (axis = 0, ax = axes; axis < axisCount; axis++, ax++) {
            if (ax->data == NULL)
                pos = ax->pos;
            else {
                pos = ax->data[ax->pos] - io;
                if (pos < 0 || pos > bound) {
                    err = errIndex;
                    goto done;
                }
            }
            src += ax->stride * pos;
        }
        BlockMove(src, dst, elemSize);
        dst += elemSize;
        for (axis = 0, ax = &axes[axisCount - 1]; axis < axisCount; axis++, ax--) {
            if (++ax->pos < ax->count)
                break;
            ax->pos = 0;
        }
    }

    /* The result's shape: the shapes of the index values, or the lengths of
       the elided axes */
    dst = (char *)VShape(*result);
    for (axis = 0, ax = axes; axis < axisCount; axis++, ax++) {
        if (ax->index == NULL) {
            item = &ax->count;
            len = 4;
        } else {
            ix = *ax->index;
            item = VShape(ix);
            len = (unsigned char)(ix->rank << 2);
        }
        BlockMove(item, dst, len);
        dst += len;
    }

    unpacked = result;
    if (origType == tByteBool || origType == tBits
        || ((origType == tPict || origType == tPictureBits) && (*result)->rank != 2)) {
        if ((err = ObjToPackedBool(&result)) != errNone)
            goto done;
        DisposeValue(unpacked);
    } else if (origType == tPict || origType == tPictureBits) {
        if ((err = ObjToPictureBitmap(&result)) != errNone)
            goto done;
        DisposeValue(unpacked);
    }
    err = errNone;

done:
    for (axis = 0, ax = axes; axis < axisCount; axis++, ax++)
        if ((axisIndex = ax->index) != NULL)
            HUnlock((Handle)axisIndex);
    HUnlock((Handle)array);
    HUnlock((Handle)index);
    HUnlock((Handle)result);
    DisposePtr((Ptr)axes);
    if (err == errNone) {
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    }
    return err;                         /* BUG: on an error the result leaks */

unlock:
    HUnlock((Handle)array);
    HUnlock((Handle)index);
    return err;
}

/* name <- V, V = the top of the value stack (peeked: it stays there as the
   result). ($150774) */
APLError AssignName(char *name, long len)
{
    APLValueHandle value, var;
    SymbolTableHandle table;
    long index, count;
    SysNameId savedSysId;
    char cName[258];
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    if (len == 1) {
        switch ((unsigned char)*name) {
        case kQuoteQuad:
            return DisplayValue();      /* no newline */
        case kQuad:
            return DisplayValueLine();
        }
    }

    err = LookupName(NULL, name, len, &var, &table, &index);
    if (err != errNone && err != errValue)
        return err;
    if (err == errNone || var != NULL) {
        /* An existing object, with or without a value */
        if ((*var)->flags & vfLocked)
            return errNone;     /* BUG: labels, locked and system functions are silently not assigned */
        if ((*var)->type == tFunction)
            return errSyntax;
        /* For a system variable the get handler runs first */
        if ((*var)->sysId != sidNone && (err = CallSystemName(var, 0)) != errNone)
            return err;
        if (var == gPictBitmap) {
            if ((*value)->type == tBits || (*value)->type == tPictureBits) {
                SetPort(gPictWindow);   /* BUG: the port is never restored */
                InvalRect(&gPictWindowRec.port.portRect);
            } else {
                CloseWindow(gPictWindow);
                gPictBitmap = NULL;
                gPictWindow = NULL;
            }
        }
    } else {
        /* A new global */
        if (len <= 0 || len > 255)
            return errSymbolName;
        BlockMove(name, cName, len);
        cName[len] = '\0';
        if ((*value)->rank == 0)
            gScalarExtent = 1;
        else
            gScalarExtent = VShape(*value)[(unsigned char)((*value)->rank - 1)];
        count = ValueCount(value);
        if ((err = NewValue(&var, cName, (*value)->type, (*value)->rank, count)) != errNone)
            return err;
        if ((err = DefineName((*CurTask.wsRoot)->symbols, var, NULL, NULL)) != errNone) {
            DisposeValue(var);
            return err;
        }
    }

    if ((*var)->sysId != sidNone) {
        /* The set handler gets V carrying the target's system id */
        savedSysId = (*value)->sysId;
        (*value)->sysId = (*var)->sysId;
        err = CallSystemName(value, 1);
        (*value)->sysId = savedSysId;
        if (err != errNone)
            return err;
    }
    err = ObjCopyIntoVar(value, var);
    CurTask.flags |= TF_MODIFIED;       /* BUG: also when the copy failed */
    return err;
}

/* name[I] <- V: the index on top of the value stack, V below it. The values
   assigned are also built into a new value of the variable's type, which
   replaces both on the stack as the result. ($150A56) */
APLError AssignIndexed(char *name, long len)
{
    APLValueHandle var, index, src, srcOrig, result, axisIndex;
    APLValue *v, *ix, *s, *r;
    AxisDesc *axes, *ax;
    long axisCount, axis, resultRank, elemSize, srcStep, len2, pos, bound, io, isBits, bit;
    long maxLong;
    long resultCount;
    unsigned long stride, srcBit, resultBit, dstBit;
    char *srcData, *varData, *resultData, *dst;
    void *item;
    APLError err;

    if (len == 1 && ((unsigned char)*name == kQuoteQuad || (unsigned char)*name == kQuad))
        return errIndex;
    if ((err = LookupName(NULL, name, len, &var, NULL, NULL)) != errNone)
        return err;
    if ((*var)->sysId != sidNone && (err = CallSystemName(var, 0)) != errNone)
        return err;
    if ((err = PeekValue(&index, 0)) != errNone)
        return err;
    if ((err = PeekValue(&src, 1)) != errNone)
        return err;
    srcOrig = src;          /* (the binary also keeps a copy of var that it never reads) */

    /* Bring V to the variable's type, or widen the variable */
    if ((*var)->type != (*src)->type) {
        switch ((*var)->type) {
        case tInt:
            switch ((*src)->type) {
            case tFloat:
                if ((err = IntToFloatInPlace(var)) != errNone)
                    return err;
                break;
            case tByteBool:
            case tBits:
            case tPictureBits:
                if ((err = ObjToInteger(&src)) != errNone)
                    return err;
                break;
            default:
                return errDomain;
            }
            break;
        case tFloat:
            switch ((*src)->type) {
            case tInt:
            case tByteBool:
            case tBits:
            case tPictureBits:
                /* BUG: converts V itself, for good, when it is an int or
                   byte-boolean variable or constant */
                if ((err = ObjToFloatInPlace(&src)) != errNone)
                    return err;
                break;
            default:
                return errDomain;
            }
            break;
        case tByteBool:
            switch ((*src)->type) {
            case tInt:
                if ((err = ByteBoolToIntInPlace((Handle)var)) != errNone)
                    return err;
                break;
            case tFloat:
                if ((err = ByteBoolToFloatInPlace(var)) != errNone)
                    return err;
                break;
            case tBits:
            case tPictureBits:
                if ((err = ObjToByteBool(&src)) != errNone)
                    return err;
                break;
            default:
                return errDomain;
            }
            break;
        case tBits:
        case tPictureBits:
            switch ((*src)->type) {
            case tInt:
                /* V packed when it is all 0 and 1, else the variable becomes int */
                err = ObjToPackedBool(&src);
                if (err == errDomain)
                    err = PackedBoolToIntInPlace((Handle)var);
                if (err != errNone)
                    return err;
                break;
            case tFloat:
                err = ObjToPackedBool(&src);
                if (err == errDomain)
                    err = PackedBoolToFloatInPlace((Handle)var);
                if (err != errNone)
                    return err;
                break;
            case tByteBool:
                if ((err = ObjToPackedBool(&src)) != errNone)
                    return err;
                break;
            default:
                return errDomain;
            }
            break;
        default:
            return errDomain;
        }
    }
    isBits = ((*src)->type == tBits || (*src)->type == tPictureBits) ? -1 : 0;

    HLock((Handle)var);
    v = *var;
    HLock((Handle)index);
    ix = *index;
    HLock((Handle)src);
    s = *src;
    srcData = VData(s);
    srcStep = gElemSize[s->type];
    if (v->rank == 0) {
        err = errRank;
        goto unlock;
    }
    elemSize = gElemSize[v->type];

    if (ix->type == tNested) {
        /* N[I;J;...] */
        if (ix->rank != 1) {
            err = errDomain;
            goto unlock;
        }
        axisCount = VShape(ix)[0];
        if (v->rank != axisCount) {
            err = errRank;
            goto unlock;
        }
        if ((axes = (AxisDesc *)NewPtr(sizeof(AxisDesc) * axisCount)) == NULL) {
            err = errWSFull;
            goto unlock;
        }
        resultCount = 1;
        resultRank = 0;
        ElementPtr(ix, &item, axisCount - 1);
        axis = axisCount - 1;
        ax = &axes[axis];
        gScalarExtent = -1;
        stride = elemSize;
        for (; axis >= 0; axis--) {
            axisIndex = *(APLValueHandle *)item;
            ax->index = axisIndex;      /* BUG: the original; the integer copy leaks */
            if (axisIndex == NULL) {
                ax->data = NULL;
                len2 = VShape(v)[axis];
                resultRank++;
            } else {
                if ((err = ObjToInteger(&axisIndex)) != errNone) {
                    DisposePtr((Ptr)axes);
                    goto unlock;
                }
                HLock((Handle)axisIndex);
                ax->data = VData(*axisIndex);
                len2 = ValueCount(axisIndex);
                resultRank += (*axisIndex)->rank;
            }
            ax->stride = stride;
            stride = VShape(v)[axis] * stride;
            ax->pos = 0;
            ax->count = len2;
            resultCount = len2 * resultCount;
            item = (APLValueHandle *)item - 1;
            ax--;
        }
        /* BUG (new, $151262): a signed compare with $7FFFFFFF that is never
           true, so gScalarExtent stays -1 and a bitmap result gets width -1
           (and len2 here is the first axis, not the last) */
        maxLong = 0x7FFFFFFF;
        if (gScalarExtent > maxLong)
            gScalarExtent = len2;
    } else {
        /* N[I] */
        axisCount = 1;
        if (v->rank != 1) {
            err = errRank;
            goto unlock;
        }
        if ((axes = (AxisDesc *)NewPtr(sizeof(AxisDesc))) == NULL) {
            err = errWSFull;
            goto unlock;
        }
        v = *var;
        HUnlock((Handle)index);
        if ((err = ObjToInteger(&index)) != errNone) {
            DisposePtr((Ptr)axes);
            err = errDomain;
            goto unlock;
        }
        /* BUG: the integer copy replaces index here and is never freed */
        HLock((Handle)index);
        ix = *index;
        axes->index = index;
        axes->data = VData(ix);
        axes->stride = elemSize;
        resultRank = ix->rank;
        resultCount = ValueCount(index);
        axes->count = resultCount;
        axes->pos = 0;
        gScalarExtent = resultCount;    /* the width of a bitmap result */
    }

    if (ValueCount(src) == 1)
        srcStep = 0;                    /* one value for every position */
    else if (ValueCount(src) != resultCount) {
        DisposePtr((Ptr)axes);
        return errLength;               /* BUG: N, I and V stay locked; V's copy leaks */
    }
    if ((err = NewValue(&result, NULL, v->type, (unsigned char)resultRank, resultCount)) != errNone) {
        DisposePtr((Ptr)axes);
        return err;                     /* the same */
    }
    HLock((Handle)result);
    r = *result;
    bound = ValueCount(var);
    resultData = VData(r);
    varData = VData(v);
    io = CurTask.quadIO;
    if (io == 0)
        bound--;
    /* BUG: the PrimIndex bound (the whole count, off by one for quad-IO 1),
       so V[1+rho V] <- X writes past the variable and M[9;1] <- X far past it.
       On INDEX ERROR the elements already written stay changed. */
    if (!isBits) {
        while (resultCount-- != 0) {
            dst = varData;
            for (axis = 0, ax = axes; axis < axisCount; axis++, ax++) {
                if (ax->data == NULL)
                    pos = ax->pos;
                else {
                    pos = ax->data[ax->pos] - io;
                    if (pos < 0 || pos > bound) {
                        err = errIndex;
                        goto done;
                    }
                }
                dst += ax->stride * pos;
            }
            BlockMove(srcData, resultData, elemSize);
            BlockMove(srcData, dst, elemSize);
            srcData += srcStep;
            resultData += elemSize;
            for (axis = 0, ax = &axes[axisCount - 1]; axis < axisCount; axis++, ax--) {
                if (++ax->pos < ax->count)
                    break;
                ax->pos = 0;
            }
        }
    } else {
        /* Bitmaps: the positions are bit numbers (gElemSize is 1) */
        ((BitMap *)varData)->baseAddr = varData + 14;
        ((BitMap *)resultData)->baseAddr = resultData + 14;
        ((BitMap *)srcData)->baseAddr = srcData + 14;
        srcBit = 0;
        resultBit = 0;
        while (resultCount-- != 0) {
            dstBit = 0;
            for (axis = 0, ax = axes; axis < axisCount; axis++, ax++) {
                if (ax->data == NULL)
                    pos = ax->pos;
                else {
                    pos = ax->data[ax->pos] - io;
                    if (pos < 0 || pos > bound) {
                        err = errIndex;
                        goto done;
                    }
                }
                dstBit += ax->stride * pos;
            }
            bit = GetBit((BitMap *)srcData, srcBit);
            SetBit((BitMap *)resultData, resultBit, bit);
            SetBit((BitMap *)varData, dstBit, bit);
            srcBit += srcStep;
            resultBit++;
            for (axis = 0, ax = &axes[axisCount - 1]; axis < axisCount; axis++, ax--) {
                if (++ax->pos < ax->count)
                    break;
                ax->pos = 0;
            }
        }
    }

    /* The result's shape, as in PrimIndex */
    dst = (char *)VShape(*result);
    for (axis = 0, ax = axes; axis < axisCount; axis++, ax++) {
        if (ax->index == NULL) {
            item = &ax->count;
            len2 = 4;
        } else {
            ix = *ax->index;
            item = VShape(ix);
            len2 = (unsigned char)(ix->rank << 2);
        }
        BlockMove(item, dst, len2);
        dst += len2;
    }

    if (var == gPictBitmap) {
        if ((*var)->type == tBits || (*var)->type == tPictureBits) {
            SetPort(gPictWindow);       /* the port is never restored */
            InvalRect(&gPictWindowRec.port.portRect);
        } else {
            CloseWindow(gPictWindow);
            gPictBitmap = NULL;
            gPictWindow = NULL;
        }
    }
    if ((*var)->sysId != sidNone && (err = CallSystemName(var, 1)) != errNone)
        goto done;
    err = errNone;

done:
    for (axis = 0, ax = axes; axis < axisCount; axis++, ax++)
        if ((axisIndex = ax->index) != NULL)
            HUnlock((Handle)axisIndex);
    HUnlock((Handle)var);
    HUnlock((Handle)index);
    HUnlock((Handle)result);
    HUnlock((Handle)src);
    DisposePtr((Ptr)axes);
    if (srcOrig != src)
        DisposeValue(src);
    if (err == errNone) {
        if ((*result)->sysId != sidNone && (err = CallSystemName(result, 1)) != errNone) {
            DisposeValue(result);
            return err;
        }
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    }
    return err;                         /* BUG: on an error the result leaks */

unlock:
    HUnlock((Handle)var);
    HUnlock((Handle)index);
    HUnlock((Handle)src);
    if (srcOrig != src)
        DisposeValue(src);
    return err;
}

/* Dyadic ';' (L;R), unreachable: the line scanner turns ';' into an
   ecSemicolon marker and CollectIndexList builds the list. ($151882) */
APLError BuildIndexList_Dead(void)
{
    APLValueHandle left, right, result;
    APLValue *r;
    APLValueHandle *elems;
    long count;
    APLError err;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    r = *right;
    if ((r->flags & vfTemporary) && r->type == tNested && r->rank == 1) {
        /* R is a list already: put L in front.
           BUG: a nested R from parentheses or a function is flattened too */
        result = right;
        count = ValueCount(right);
        SetValueCount(right, count + 1);        /* BUG: not checked */
        r = *right;
        elems = VData(r);
        BlockMove(elems, elems + 1, count * 4);
        VShape(r)[0] = count + 1;
        /* BUG (new, $151980): ObjDeepCopy can allocate and move R; elems is
           not re-read */
        ObjDeepCopy(&left);
        *elems = left;
        PopValue(&left);
    } else {
        if ((err = NewValue(&result, NULL, tNested, 1, 2)) != errNone)
            return err;
        r = *result;
        VShape(r)[0] = 2;
        /* BUG (new, $1519DA): r is used after the two ObjDeepCopy allocations.
           The elements stay temporary while ObjDeepCopy makes nested
           children non-temporary. */
        ObjDeepCopy(&left);
        ObjDeepCopy(&right);
        ((APLValueHandle *)(VShape(r) + 1))[0] = left;
        ((APLValueHandle *)(VShape(r) + 1))[1] = right;
        PopValue(&left);
        PopValue(&right);
        err = PushValue(result);
    }
    return err;
}

/* -> B: an empty B does nothing; otherwise branch to line N = first B.
   ($151A24) */
APLError PrimBranch(void)
{
    APLValueHandle target;
    long lineNo;
    APLError err;

    /* BUG: B and its integer copy are never disposed */
    if ((err = PopValue(&target)) != errNone)
        return err;
    if (ValueCount(target) == 0)
        return err;
    err = PeekExec(&gCurItem, 0);
    if ((err = ObjToInteger(&target)) != errNone)
        return err;
    if (gCurItem.code == ecImmediate) {
        /* ->N typed in immediate execution resumes the suspended function */
        err = PeekExec(&gCurItem, 1);
        if (err == errInternalStack)
            return errNone;
        if (err != errNone)
            return err;
        if (gCurItem.code < ecFirstLine)
            return err;
        if (gCurItem.pos.n >= 0)
            return err;
        err = PopExec(&gCurItem);
        err = PeekExec(&gCurItem, 0);
        gCurItem.pos.n = 0;
    } else if (gCurItem.code < ecCallPending)
        return err;

    HLock((Handle)target);
    lineNo = *(long *)VData(*target);
    gCurItem.code = (ExecCode)lineNo;   /* the low word */
    HUnlock((Handle)target);
    gCurItem.a = 1;                     /* the line was entered by a branch */
    if ((err = PokeExec(&gCurItem, 0)) != errNone)
        return err;
    CurTask.flags |= TF_NO_RESULT_DISPLAY;
    err = PeekExec(&gCurItem, 1);
    /* BUG: function element N is line N-1 (lines[k-1] is line k), so the
       stop bit tested is that of the previous line; and N is not range
       checked: a large or negative N (->100) reads a long beyond the lines
       and dereferences it as a handle */
    target = ((APLFunction *)*gCurItem.handle)->lines[lineNo - 2];
    if ((*target)->flags2 & vf2Stop)
        err = errStopPoint;
    return err;
}

/* A bare -> : leave all suspended functions. ($151BDA) */
APLError NakedBranchUnwind(void)
{
    APLError err;

    CurTask.flags &= ~TF_LINE_PENDING;
    err = PeekExec(&gCurItem, 0);
    if (gCurItem.code == ecImmediate) {
        err = PopExec(&gCurItem);
        err = PopExec(&gCurItem);
    }
    while ((err = PeekExec(&gCurItem, 0)) == errNone) {
        if (gCurItem.code >= ecFirstLine && gCurItem.pos.n < 0) {
            /* A suspended line: drop the values above its depth */
            if ((err = PeekExec(&gCurItem, 1)) != errNone)
                return err;
            while ((signed char)gCurItem.a < CurTask.valueDepth)
                if ((err = PopAndDispose()) != errNone)
                    break;
            return err;
        }
        err = PopExec(&gCurItem);
    }
    /* The exec stack is empty: clear the value stack */
    while (PopAndDispose() == errNone)
        ;
    if (err == errInternalStack)
        return errNone;
    return err;
}

/* ($151CF4) */
APLError StubNotAvailable3(void)
{
    return errNotInThisVersion;
}

/* ($151D02) */
APLError StubNotAvailable4(void)
{
    return errNotInThisVersion;
}
