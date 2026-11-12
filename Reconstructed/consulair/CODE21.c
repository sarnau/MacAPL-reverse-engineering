/* CODE 21 (PrimIndex A[I], AssignName, AssignIndexed N[I]<-V, BuildIndexList_Dead, PrimBranch,
 * NakedBranchUnwind and two "not in this version" stubs) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 7440 bytes of the segment, 6491 decided by the
 * compiler and identical, 949 filled in by the linker (394 fields: jump-table calls, A5
 * offsets of the globals and LMULS/LMULU, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE21.c 21
 *
 * Same behaviour as src/CODE21_index.c, bugs included; the exact form confirms them as
 * written in the source: the bound is ValueCount of the whole array (bound-- only for
 * quad-IO 0), ax->index keeps the original handle (the integer copies leak), a locked
 * target returns 0, 'if (gScalarExtent > 0x7FFFFFFF)' is in the source as a signed test
 * with the literal, BuildIndexList_Dead stores through elems/r after ObjDeepCopy, and
 * PrimBranch reads (*handle)->shape[lineNo + 1] (src/'s lines[lineNo - 2]). What the exact
 * form showed:
 *  - PrimIndex and AssignIndexed declare the same list of locals in the same order (from
 *    A6-$C / A6-$14: index, the array/var, result, axisIndex, then unpacked or srcOrig/
 *    varOrig, the three APLValue pointers, the two data cursors, ..., err, elemSize, an
 *    unused long, indexType (ix->type is kept in a local), axisCount, resultRank, axis,
 *    len, ...); only AssignIndexed has register variables: axes (A4) and ax (A3), which is
 *    why every call there is wrapped in movem A3/A4 and DisposPtr(axes) reads the pushed
 *    copy at A6-$B8; PrimIndex keeps axes and ax in the frame;
 *  - Leptonic reused variables: one char * is the ElementPtr cursor (item -= 4 bytes), the
 *    result data cursor and the shape source; another is the array data base and the
 *    shape destination; 'len' is also the position; in AssignIndexed 'axis' also holds
 *    ValueCount(src) ('axis = ValueCount(src); if (axis == 1)') and the bit from GetBit;
 *  - the index tests are if (indexType != 6) { V[I] } else { A[I;J] }, and the rank-0
 *    test holds the shared error exit: if (!a->rank) { rankError: err = 8; unlock: ...
 *    return err; }, reached by 'goto rankError' (V[I] of a matrix) and 'goto unlock';
 *  - products are written stride * shape[axis], resultCount * len, len * ax->stride
 *    (Consulair loads the right factor into D0); stride is unsigned (LMULU), resultCount
 *    and the AxisDesc stride are signed (LMULS), not src/'s unsigned (same results);
 *  - pos = ax->data[ax->pos]; pos -= io; as two statements; the elided axis is the else
 *    (if (axisIndex) ... else ...; if (!ax->data) ... else ...);
 *  - the loops are while (resultCount--) and for (axis = 0; ...; axis++) with 'ax = ...'
 *    before the for and 'ax++' / 'ax--' at the end of the body (in the shape loop before
 *    'base += len');
 *  - switches: PrimIndex's first one has its bodies in the order tPict (12, falling into)
 *    13/14, 4 (break), default (no break); the last one 4/13 (packed:), 12/14 (goto
 *    packed for rank != 2), no default; AssignIndexed's conversion switch has the bodies
 *    2, 4, 3, 13/14, default, with inner orders (4,13,14), 3 | 2, 3, (13,14) | (2,4,13,14)
 *    | 4, 2, 3; isBits is a switch (13/14: -1; default: 0); the 0xB2/0xC2 name tests
 *    are switches on *name with 'unsigned char *name' (AssignName's bodies: quad first);
 *  - AssignName's frame has two unused longs (after value and after table) and an
 *    unused short before the short savedSysId; NewValue gets ValueCount(value) as an
 *    argument; the locked test is the third bit field of the flags (vfLocked, btst #5);
 *  - PrimBranch writes gCurItem.code = lineNo = *(long *)VData(*target) (the chained
 *    assignment reads the low word at +2 of the same address) and nests the immediate
 *    case as if (code > 0) { if (pos < 0) {...} else return err; } else return err;
 *  - NakedBranchUnwind is not a while loop but a label loop: next: err = PeekExec(..);
 *    if (err) { while (!PopAndDispose()) ; ... return err; } if (code <= 0) { PopExec;
 *    goto next; } else goto line; line: ... (the 'else goto' is the jmp to the next
 *    instruction at $1C80); gCurItem.a is a signed char compared as a word;
 *  - the trap spelling is DisposPtr (DisposePtr is a C call); labels are file-wide, so
 *    AssignIndexed's are rankError2/unlock2/done2 (the original names are unknown).
 * Constants with the binary's values: tInt 2, tFloat 3, tByteBool 4, tNested 6,
 * tFunction 8, tPict 12, tBits 13, tPictureBits 14, errWSFull 3, errSyntax 6, errIndex 7,
 * errRank 8, errLength 9, errValue 10, errDomain 12, errNotInThisVersion 17,
 * errInternalStack 21, errSymbolName 23, errStopPoint 32.
 */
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
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    char a;                             /* +$A */
    char b;                             /* +$B */
} ExecItem;
typedef struct SymbolTable {
    char pad0[0x14];
    Handle symbols;                     /* +$14 */
} SymbolTable, **SymbolTableHandle;
struct TaskRecord {
    SymbolTableHandle wsRoot;           /* +$0 */
    char pad0[0x13E - 4];
    long quadIO;                        /* +$13E */
    char pad1[0x17E - 0x142];
    short valueDepth;                   /* +$17E */
    char pad2[0x198 - 0x180];
    unsigned noResultDisplay : 1;       /* +$198, bit 7 (TF_NO_RESULT_DISPLAY) */
    unsigned modified : 1;              /* bit 6 (TF_MODIFIED) */
    unsigned flag5 : 1;
    unsigned flag4 : 1;
    unsigned flag3 : 1;
    unsigned linePending : 1;           /* bit 2 (TF_LINE_PENDING) */
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern char gElemSize[16];
extern struct ExecItem gCurItem;
extern long PopValue();
extern long SetValueCount();
extern long ObjDeepCopy();
extern long PeekExec();
extern long PokeExec();
extern long PopExec();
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

long BuildIndexList_Dead()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    APLValue *r;
    APLValueHandle *elems;
    long err;
    long count;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    r = *right;
    if (r->temporary && r->type == 6 && r->rank == 1) {
        result = right;
        count = ValueCount(right);
        SetValueCount(right, count + 1);
        r = *right;
        elems = (APLValueHandle *)VData(r);
        BlockMove(elems, elems + 1, count * 4);
        r->shape[0] = count + 1;
        ObjDeepCopy(&left);
        *elems = left;
        PopValue(&left);
    } else {
        err = NewValue(&result, 0, 6, 1, 2);
        if (err)
            return err;
        r = *result;
        r->shape[0] = 2;
        ObjDeepCopy(&left);
        ObjDeepCopy(&right);
        r->shape[1] = (long)left;
        r->shape[2] = (long)right;
        PopValue(&left);
        PopValue(&right);
        err = PushValue(result);
    }
    return err;
}

long PrimBranch()
{
    long err;
    long lineNo;
    APLValueHandle target;

    err = PopValue(&target);
    if (err)
        return err;
    if (!ValueCount(target))
        return err;
    err = PeekExec(&gCurItem, 0);
    err = ObjToInteger(&target);
    if (err)
        return err;
    if (gCurItem.code == -1) {
        err = PeekExec(&gCurItem, 1);
        if (err == 21)
            return 0;
        if (err)
            return err;
        if (gCurItem.code > 0) {
            if (gCurItem.pos < 0) {
                err = PopExec(&gCurItem);
                err = PeekExec(&gCurItem, 0);
                gCurItem.pos = 0;
            } else
                return err;
        } else
            return err;
    } else if (gCurItem.code < 0)
        return err;
    HLock(target);
    gCurItem.code = lineNo = *(long *)VData(*target);
    HUnlock(target);
    gCurItem.a = 1;
    err = PokeExec(&gCurItem, 0);
    if (err)
        return err;
    CurTask.noResultDisplay = 1;
    err = PeekExec(&gCurItem, 1);
    target = (APLValueHandle)(*gCurItem.handle)->shape[lineNo + 1];
    if ((*target)->stop)
        err = 32;
    return err;
}

long NakedBranchUnwind()
{
    long err;

    CurTask.linePending = 0;
    err = PeekExec(&gCurItem, 0);
    if (gCurItem.code == -1) {
        err = PopExec(&gCurItem);
        err = PopExec(&gCurItem);
    }
next:
    err = PeekExec(&gCurItem, 0);
    if (err) {
        while (!PopAndDispose())
            ;
        if (err == 21)
            return 0;
        return err;
    }
    if (gCurItem.code <= 0) {
        err = PopExec(&gCurItem);
        goto next;
    } else
        goto line;
line:
    if (gCurItem.pos >= 0) {
        err = PopExec(&gCurItem);
        goto next;
    }
    err = PeekExec(&gCurItem, 1);
    if (err)
        return err;
    while (gCurItem.a < CurTask.valueDepth) {
        err = PopAndDispose();
        if (err)
            break;
    }
    return err;
}

long StubNotAvailable3()
{
    return 17;
}

long StubNotAvailable4()
{
    return 17;
}
