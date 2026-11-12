/* CODE 21 header (to be written) */
typedef char *Ptr;
typedef char **Handle;
typedef char *WindowPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct WindowRecord {
    short device;
    BitMap portBits;
    Rect portRect;                      /* +$10 */
} WindowRecord;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned hasChildren : 1;
    unsigned locked : 1;                /* bit 5 (vfLocked) */
    unsigned hidden : 1;
    unsigned system : 1;
    unsigned fnResult : 1;
    unsigned fnRightArg : 1;
    unsigned fnLeftArg : 1;
    unsigned f2_7 : 1;                  /* +$5, bit 7 */
    unsigned f2_6 : 1;
    unsigned trace : 1;
    unsigned f2_4 : 1;
    unsigned stop : 1;                  /* +$5, bit 3 (vf2Stop) */
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
typedef struct AxisDesc {
    long *data;                         /* +$0 */
    long count;                         /* +$4 */
    long pos;                           /* +$8 */
    APLValueHandle index;               /* +$C */
    long stride;                        /* +$10 */
} AxisDesc;
typedef struct SymbolTable {
    char pad0[0x14];
    Handle symbols;                     /* +$14 */
} SymbolTable, **SymbolTableHandle;
struct TaskRecord {
    SymbolTableHandle wsRoot;           /* +$0 */
    char pad0[0x13E - 4];
    long quadIO;                        /* +$13E */
    char pad1[0x198 - 0x142];
    unsigned flag7 : 1;                 /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 (TF_MODIFIED) */
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern char gElemSize[16];
extern long gScalarExtent;
extern APLValueHandle gPictBitmap;
extern WindowPtr gPictWindow;
extern WindowRecord gPictWindowRec;
extern long LookupName();
extern long IntToFloatInPlace();
extern long ObjToFloatInPlace();
extern long ByteBoolToIntInPlace();
extern long ByteBoolToFloatInPlace();
extern long PackedBoolToIntInPlace();
extern long PackedBoolToFloatInPlace();
extern long GetBit();
extern long SetBit();
extern long DefineName();
extern long CallSystemName();
extern long ObjCopyIntoVar();
extern long DisplayValue();
extern long DisplayValueLine();
extern long PeekValue();
extern long PushValue();
extern long PopAndDispose();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long ElementPtr();
extern long ObjToInteger();
extern long ObjToByteBool();
extern long ObjToPackedBool();
extern long ObjToPictureBitmap();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))
#define CurTask (gTasks[gCurTask])

long PrimIndex()
{
    APLValueHandle index;
    APLValueHandle array;
    APLValueHandle result;
    APLValueHandle axisIndex;
    APLValueHandle unpacked;
    APLValue *ix;
    APLValue *a;
    APLValue *r;
    char *dst;
    char *base;
    char *src;
    long err;
    long elemSize;
    long unused;
    long indexType;
    long axisCount;
    long resultRank;
    long axis;
    long len;
    long resultCount;
    long bound;
    unsigned long stride;
    long io;
    long origType;
    AxisDesc *axes;
    AxisDesc *ax;

    err = PeekValue(&array, 0);
    if (err)
        return err;
    origType = (*array)->type;
    switch (origType) {
    case 12:
        err = ObjToPackedBool(&array);
        if (err)
            return err;
        PopAndDispose();
        PushValue(array);
    case 13:
    case 14:
        err = ObjToByteBool(&array);
        if (err)
            return err;
        PopAndDispose();
        PushValue(array);
        break;
    case 4:
        break;
    default:
        origType = 0;
    }
    HLock(array);
    a = *array;
    err = PeekValue(&index, 1);
    if (err)
        return err;
    HLock(index);
    ix = *index;
    if (!a->rank) {
    rankError:
        err = 8;
    unlock:
        HUnlock(array);
        HUnlock(index);
        return err;
    }
    elemSize = gElemSize[a->type];
    indexType = ix->type;
    if (indexType != 6) {
        axisCount = 1;
        if (a->rank != 1)
            goto rankError;
        axes = (AxisDesc *)NewPtr(20);
        if (!axes) {
            err = 3;
            goto unlock;
        }
        a = *array;
        HUnlock(index);
        err = ObjToInteger(&index);
        if (err) {
            DisposPtr(axes);
            err = 12;
            goto unlock;
        }
        HLock(index);
        ix = *index;
        axes->index = index;
        axes->data = (long *)VData(ix);
        axes->stride = elemSize;
        resultRank = ix->rank;
        resultCount = ValueCount(index);
        axes->count = resultCount;
        axes->pos = 0;
    } else {
        if (ix->rank != 1) {
            err = 12;
            goto unlock;
        }
        axisCount = ix->shape[0];
        if (a->rank != axisCount) {
            err = 8;
            goto unlock;
        }
        axes = (AxisDesc *)NewPtr(20 * axisCount);
        if (!axes) {
            err = 3;
            goto unlock;
        }
        resultCount = 1;
        resultRank = 0;
        stride = elemSize;
        ElementPtr(ix, &dst, axisCount - 1);
        axis = axisCount - 1;
        ax = &axes[axis];
        while (axis >= 0) {
            axisIndex = *(APLValueHandle *)dst;
            ax->index = axisIndex;
            if (axisIndex) {
                err = ObjToInteger(&axisIndex);
                if (err) {
                    DisposPtr(axes);
                    goto unlock;
                }
                HLock(axisIndex);
                ax->data = (long *)VData(*axisIndex);
                len = ValueCount(axisIndex);
                resultRank += (*axisIndex)->rank;
            } else {
                ax->data = 0;
                len = a->shape[axis];
                resultRank++;
            }
            ax->stride = stride;
            stride = stride * a->shape[axis];
            ax->pos = 0;
            ax->count = len;
            resultCount = resultCount * len;
            dst -= 4;
            ax--;
            axis--;
        }
    }
    err = NewValue(&result, 0, a->type, resultRank, resultCount);
    if (err) {
        DisposPtr(axes);
        return err;
    }
    HLock(result);
    r = *result;
    bound = ValueCount(array);
    dst = VData(r);
    base = VData(a);
    io = CurTask.quadIO;
    if (!io)
        bound--;
    while (resultCount--) {
        src = base;
        ax = axes;
        for (axis = 0; axis < axisCount; axis++) {
            if (!ax->data)
                len = ax->pos;
            else {
                len = ax->data[ax->pos];
                len -= io;
                if (len < 0 || len > bound) {
                    err = 7;
                    goto done;
                }
            }
            src += len * ax->stride;
            ax++;
        }
        BlockMove(src, dst, elemSize);
        dst += elemSize;
        ax = &axes[axisCount - 1];
        for (axis = 0; axis < axisCount; axis++) {
            if (++ax->pos < ax->count)
                break;
            ax->pos = 0;
            ax--;
        }
    }
    base = (char *)(*result)->shape;
    ax = axes;
    for (axis = 0; axis < axisCount; axis++) {
        if (ax->index) {
            ix = *ax->index;
            dst = (char *)ix->shape;
            len = (unsigned char)(ix->rank << 2);
        } else {
            dst = (char *)&ax->count;
            len = 4;
        }
        BlockMove(dst, base, len);
        ax++;
        base += len;
    }
    unpacked = result;
    switch (origType) {
    case 4:
    case 13:
    packed:
        err = ObjToPackedBool(&result);
        if (err)
            goto done;
        DisposeValue(unpacked);
        break;
    case 12:
    case 14:
        if ((*result)->rank != 2)
            goto packed;
        err = ObjToPictureBitmap(&result);
        if (err)
            goto done;
        DisposeValue(unpacked);
    }
    err = 0;
done:
    ax = axes;
    for (axis = 0; axis < axisCount; axis++) {
        axisIndex = ax->index;
        if (axisIndex)
            HUnlock(axisIndex);
        ax++;
    }
    HUnlock(array);
    HUnlock(index);
    HUnlock(result);
    DisposPtr(axes);
    if (!err) {
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    }
    return err;
}

long AssignName(name, len)
unsigned char *name;
long len;
{
    APLValueHandle var;
    APLValueHandle value;
    long unused1;
    SymbolTableHandle table;
    long unused2;
    long err;
    long index;
    short unused3;
    short savedSysId;
    char cName[258];

    err = PeekValue(&value, 0);
    if (err)
        return err;
    if (len == 1) {
        switch (*name) {
        case 0xC2:
            return DisplayValueLine();
        case 0xB2:
            return DisplayValue();
        }
    }
    err = LookupName(0, name, len, &var, &table, &index);
    if (err && err != 10)
        return err;
    if (!err || var) {
        if ((*var)->locked)
            return 0;
        if ((*var)->type == 8)
            return 6;
        if ((*var)->sysId) {
            err = CallSystemName(var, 0);
            if (err)
                return err;
        }
        if (var == gPictBitmap) {
            switch ((*value)->type) {
            case 13:
            case 14:
                SetPort(gPictWindow);
                InvalRect(&gPictWindowRec.portRect);
                break;
            default:
                CloseWindow(gPictWindow);
                gPictBitmap = 0;
                gPictWindow = 0;
            }
        }
    } else {
        if (len <= 0 || len > 255)
            return 23;
        BlockMove(name, cName, len);
        cName[len] = 0;
        if (!(*value)->rank)
            gScalarExtent = 1;
        else
            gScalarExtent = (*value)->shape[(unsigned char)((*value)->rank - 1)];
        err = NewValue(&var, cName, (*value)->type, (*value)->rank, ValueCount(value));
        if (err)
            return err;
        err = DefineName((*CurTask.wsRoot)->symbols, var, 0, 0);
        if (err) {
            DisposeValue(var);
            return err;
        }
    }
    if ((*var)->sysId) {
        savedSysId = (*value)->sysId;
        (*value)->sysId = (*var)->sysId;
        err = CallSystemName(value, 1);
        (*value)->sysId = savedSysId;
        if (err)
            return err;
    }
    err = ObjCopyIntoVar(value, var);
    CurTask.modified = 1;
    return err;
}

long AssignIndexed(name, len)
unsigned char *name;
long len;
{
    APLValueHandle index;
    APLValueHandle var;
    APLValueHandle result;
    APLValueHandle src;
    APLValueHandle axisIndex;
    APLValueHandle srcOrig;
    APLValueHandle varOrig;
    APLValue *ix;
    APLValue *v;
    APLValue *r;
    char *resultData;
    char *varData;
    char *dst;
    char *srcData;
    long err;
    long elemSize;
    long unused;
    long indexType;
    long axisCount;
    long resultRank;
    long axis;
    long len2;
    long srcStep;
    long resultCount;
    long bound;
    unsigned long stride;
    long io;
    long isBits;
    long dstBit;
    long resultBit;
    long srcBit;
    register AxisDesc *axes;
    register AxisDesc *ax;

    if (len == 1) {
        switch (*name) {
        case 0xB2:
        case 0xC2:
            return 7;
        }
    }
    err = LookupName(0, name, len, &var, 0, 0);
    if (err)
        return err;
    if ((*var)->sysId) {
        err = CallSystemName(var, 0);
        if (err)
            return err;
    }
    err = PeekValue(&index, 0);
    if (err)
        return err;
    err = PeekValue(&src, 1);
    if (err)
        return err;
    srcOrig = src;
    varOrig = var;
    if ((*var)->type != (*src)->type) {
        switch ((*var)->type) {
        case 2:
            switch ((*src)->type) {
            case 4:
            case 13:
            case 14:
                err = ObjToInteger(&src);
                if (err)
                    return err;
                break;
            case 3:
                err = IntToFloatInPlace(var);
                if (err)
                    return err;
                break;
            default:
                return 12;
            }
            break;
        case 4:
            switch ((*src)->type) {
            case 2:
                err = ByteBoolToIntInPlace(var);
                if (err)
                    return err;
                break;
            case 3:
                err = ByteBoolToFloatInPlace(var);
                if (err)
                    return err;
                break;
            case 13:
            case 14:
                err = ObjToByteBool(&src);
                if (err)
                    return err;
                break;
            default:
                return 12;
            }
            break;
        case 3:
            switch ((*src)->type) {
            case 2:
            case 4:
            case 13:
            case 14:
                err = ObjToFloatInPlace(&src);
                if (err)
                    return err;
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            switch ((*src)->type) {
            case 4:
                err = ObjToPackedBool(&src);
                if (err)
                    return err;
                break;
            case 2:
                err = ObjToPackedBool(&src);
                if (err == 12)
                    err = PackedBoolToIntInPlace(var);
                if (err)
                    return err;
                break;
            case 3:
                err = ObjToPackedBool(&src);
                if (err == 12)
                    err = PackedBoolToFloatInPlace(var);
                if (err)
                    return err;
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
    }
    switch ((*src)->type) {
    case 13:
    case 14:
        isBits = -1;
        break;
    default:
        isBits = 0;
    }
    HLock(var);
    v = *var;
    HLock(index);
    ix = *index;
    HLock(src);
    srcData = VData(*src);
    srcStep = gElemSize[(*src)->type];
    if (!v->rank) {
    rankError2:
        err = 8;
    unlock2:
        HUnlock(var);
        HUnlock(index);
        HUnlock(src);
        if (srcOrig != src)
            DisposeValue(src);
        return err;
    }
    elemSize = gElemSize[v->type];
    indexType = ix->type;
    if (indexType != 6) {
        axisCount = 1;
        if (v->rank != 1)
            goto rankError2;
        axes = (AxisDesc *)NewPtr(20);
        if (!axes) {
            err = 3;
            goto unlock2;
        }
        v = *var;
        HUnlock(index);
        err = ObjToInteger(&index);
        if (err) {
            DisposPtr(axes);
            err = 12;
            goto unlock2;
        }
        HLock(index);
        ix = *index;
        axes->index = index;
        axes->data = (long *)VData(ix);
        axes->stride = elemSize;
        resultRank = ix->rank;
        resultCount = ValueCount(index);
        axes->count = resultCount;
        axes->pos = 0;
        gScalarExtent = resultCount;
    } else {
        if (ix->rank != 1) {
            err = 12;
            goto unlock2;
        }
        axisCount = ix->shape[0];
        if (v->rank != axisCount) {
            err = 8;
            goto unlock2;
        }
        axes = (AxisDesc *)NewPtr(20 * axisCount);
        if (!axes) {
            err = 3;
            goto unlock2;
        }
        resultCount = 1;
        resultRank = 0;
        stride = elemSize;
        ElementPtr(ix, &resultData, axisCount - 1);
        axis = axisCount - 1;
        ax = &axes[axis];
        gScalarExtent = -1;
        while (axis >= 0) {
            axisIndex = *(APLValueHandle *)resultData;
            ax->index = axisIndex;
            if (axisIndex) {
                err = ObjToInteger(&axisIndex);
                if (err) {
                    DisposPtr(axes);
                    goto unlock2;
                }
                HLock(axisIndex);
                ax->data = (long *)VData(*axisIndex);
                len2 = ValueCount(axisIndex);
                resultRank += (*axisIndex)->rank;
            } else {
                ax->data = 0;
                len2 = v->shape[axis];
                resultRank++;
            }
            ax->stride = stride;
            stride = stride * v->shape[axis];
            ax->pos = 0;
            ax->count = len2;
            resultCount = resultCount * len2;
            resultData -= 4;
            ax--;
            axis--;
        }
        if (gScalarExtent > 0x7FFFFFFF)
            gScalarExtent = len2;
    }
    axis = ValueCount(src);
    if (axis == 1)
        srcStep = 0;
    else if (ValueCount(src) != resultCount) {
        err = 9;
        DisposPtr(axes);
        return err;
    }
    err = NewValue(&result, 0, v->type, resultRank, resultCount);
    if (err) {
        DisposPtr(axes);
        return err;
    }
    HLock(result);
    r = *result;
    bound = ValueCount(var);
    resultData = VData(r);
    varData = VData(v);
    io = CurTask.quadIO;
    if (!io)
        bound--;
    if (!isBits) {
        while (resultCount--) {
            dst = varData;
            ax = axes;
            for (axis = 0; axis < axisCount; axis++) {
                if (!ax->data)
                    len2 = ax->pos;
                else {
                    len2 = ax->data[ax->pos];
                    len2 -= io;
                    if (len2 < 0 || len2 > bound) {
                        err = 7;
                        goto done2;
                    }
                }
                dst += len2 * ax->stride;
                ax++;
            }
            BlockMove(srcData, resultData, elemSize);
            BlockMove(srcData, dst, elemSize);
            srcData += srcStep;
            resultData += elemSize;
            ax = &axes[axisCount - 1];
            for (axis = 0; axis < axisCount; axis++) {
                if (++ax->pos < ax->count)
                    break;
                ax->pos = 0;
                ax--;
            }
        }
    } else {
        ((BitMap *)varData)->baseAddr = varData + 14;
        ((BitMap *)resultData)->baseAddr = resultData + 14;
        ((BitMap *)srcData)->baseAddr = srcData + 14;
        srcBit = 0;
        resultBit = 0;
        while (resultCount--) {
            dstBit = 0;
            ax = axes;
            for (axis = 0; axis < axisCount; axis++) {
                if (!ax->data)
                    len2 = ax->pos;
                else {
                    len2 = ax->data[ax->pos];
                    len2 -= io;
                    if (len2 < 0 || len2 > bound) {
                        err = 7;
                        goto done2;
                    }
                }
                dstBit += len2 * ax->stride;
                ax++;
            }
            axis = GetBit(srcData, srcBit);
            SetBit(resultData, resultBit, axis);
            SetBit(varData, dstBit, axis);
            srcBit += srcStep;
            resultBit++;
            ax = &axes[axisCount - 1];
            for (axis = 0; axis < axisCount; axis++) {
                if (++ax->pos < ax->count)
                    break;
                ax->pos = 0;
                ax--;
            }
        }
    }
    varData = (char *)(*result)->shape;
    ax = axes;
    for (axis = 0; axis < axisCount; axis++) {
        if (ax->index) {
            ix = *ax->index;
            resultData = (char *)ix->shape;
            len2 = (unsigned char)(ix->rank << 2);
        } else {
            resultData = (char *)&ax->count;
            len2 = 4;
        }
        BlockMove(resultData, varData, len2);
        ax++;
        varData += len2;
    }
    if (var == gPictBitmap) {
        switch ((*var)->type) {
        case 13:
        case 14:
            SetPort(gPictWindow);
            InvalRect(&gPictWindowRec.portRect);
            break;
        default:
            CloseWindow(gPictWindow);
            gPictBitmap = 0;
            gPictWindow = 0;
        }
    }
    if ((*var)->sysId) {
        err = CallSystemName(var, 1);
        if (err)
            goto done2;
    }
    err = 0;
done2:
    ax = axes;
    for (axis = 0; axis < axisCount; axis++) {
        axisIndex = ax->index;
        if (axisIndex)
            HUnlock(axisIndex);
        ax++;
    }
    HUnlock(var);
    HUnlock(index);
    HUnlock(result);
    HUnlock(src);
    DisposPtr(axes);
    if (srcOrig != src)
        DisposeValue(src);
    if (!err) {
        if ((*result)->sysId) {
            err = CallSystemName(result, 1);
            if (err) {
                DisposeValue(result);
                return err;
            }
        }
        PopAndDispose();
        PopAndDispose();
        PushValue(result);
    }
    return err;
}
