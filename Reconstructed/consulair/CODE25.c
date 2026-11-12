/* CODE 25 (OpScan f\B, OpReduce f/B, and CopyScalarConvert, the converting copy they
 * use for an axis of length 1) in the form Consulair Mac C 5.02 compiles into MacAPL's
 * exact bytes: all 3294 bytes of the segment, 2905 decided by the compiler and
 * identical, 389 filled in by the linker (157 fields: jump-table calls, A5 offsets of
 * gCurItem, gScalarExtent, gTasks, gCurTask, LMULS, LDIVS, _X2L, _L2X, _C2X, _NEGX,
 * label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE25.c 25
 *
 * Same behaviour as src/CODE25_reduce.c, bugs included (scan's unchecked last copy,
 * reduce's rank-1/0-row empty case, the source stepped by rightStep, and the float-to-
 * bits SetBit call). What the exact form showed:
 *  - the float-to-bits case is literally  SetBit(args->dst, x > ct);  an unprototyped
 *    call with two arguments: the 0/1 goes in D1 (the index) and D2 is never loaded;
 *    the comparison is evaluated before args->dst (it uses the _FP68K trap);
 *  - its range test has no temporary local: if (x < -ct || x > 1.0 + ct) and then
 *    one && chain  if (x > ct && x < 1.0 - ct)  (src/'s 'tmp += ct' / nested if);
 *    the 1.0 is the 10-byte literal after the code;
 *  - the near-integer test is  n = x; x = x - n;  (no tmp local; the temporaries at
 *    A6-$60/-$56 are the compiler's), then if (x > ct || x < -ct);
 *  - the 0/1 tests are  if (n != 0 && n != 1)  (not !(n == 0 || n == 1));
 *  - the element loop is a label and a backward goto:  if (--count > 0) { srcIndex +=
 *    args->rightStep; dstIndex += args->dstStep; goto next; } return 0;  (a for/do
 *    loop with 'return'/'break' inside compiles to a branch around a jmp);
 *  - the float result's inner cases are in the order int, byte-bool, float, bits
 *    (src/ has float before byte-bool); the outer order is int, byte-bool, float, bits;
 *  - byte pointers with explicit scaling, including n = *(long *)(args->leftData +
 *    srcIndex * 4) in the bits cases (src/ indexes typed pointers);
 *  - CopyScalarConvert's locals from A6-$10: src, dst, count, srcIndex, dstIndex, n,
 *    x, ct (no tmp); none is register;
 *  - OpScan/OpReduce pass all of gCurItem.pos to SelectScalarKernel (no '& 0xFF',
 *    unlike CODE 26), test zero as '!x', write every call as err = f(); if (err) ...;
 *    the forward error exits are 'goto done' (jmp), and the 'fail' code (DisposeValue,
 *    UnloadSeg, goto done) sits inside the first 'if (err) { fail: ... }', reached
 *    backwards by the kernel calls' 'goto fail' (bra); so there is no 'goto done'
 *    after the success path's HUnlock (src/ has one and puts fail: after it);
 *  - the row loops are while (rows--); OpReduce's partial test is if (args.count),
 *    OpScan's if (args.count > 0); count in OpScan is a signed long (LDIVS);
 *  - frames (no register locals): value, result, v, an unused 10-byte local, axisLen,
 *    err, rank, count (OpScan only), rows, unused longs, i, j (OpScan only), 24 unused
 *    bytes, args, kernel, elemSize (link -$BA and -$B6). What the unused slots held is
 *    not visible; they are declared as unused locals of the right size.
 * The declarations below are only what CODE 25 needs, with the binary's offsets
 * (tInt 2, tFloat 3, tByteBool 4, tBits 13, tPictureBits 14, errDomain 12).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
typedef struct ScalarKernelArgs {
    long resultType;    /* +$00 */
    char *dst;          /* +$04 */
    long dstIndex;      /* +$08 */
    long dstStep;       /* +$0C */
    long leftType;      /* +$10 */
    char *leftData;     /* +$14 */
    long leftIndex;     /* +$18 */
    long leftStep;      /* +$1C */
    long rightType;     /* +$20 */
    char *rightData;    /* +$24 */
    long rightIndex;    /* +$28 */
    long rightStep;     /* +$2C */
    long count;         /* +$30 */
} ScalarKernelArgs;
typedef struct ExecItem {
    Handle handle;                      /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    char pad0[0x142];
    extended quadCT;                    /* +$142 */
    char pad1[0x19A - 0x14C];
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern struct ExecItem gCurItem;
extern long gScalarExtent;
extern long PeekValue();
extern long ValueCount();
extern long SelectScalarKernel();
extern long NewValue();
extern long CopyScalarConvert();
extern long PopAndDispose();
extern long PushValue();
extern long DisposeValue();
extern long GetBit();
extern void SetBit();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long OpScan()
{
    APLValueHandle value;
    APLValueHandle result;
    APLValue *v;
    extended unused1;
    long axisLen;
    long err;
    long rank;
    long count;
    long rows;
    long unused2;
    long i;
    long j;
    long unused3[6];
    ScalarKernelArgs args;
    long (*kernel)();
    long elemSize;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    v = *value;
    if (!v->rank) {
        rows = 1;
        count = 1;
        axisLen = 0;
        rank = 0;
    } else if (!ValueCount(value)) {
        rank = 1;
        rows = 0;
        axisLen = 0;
        count = 0;
    } else {
        rank = v->rank;
        axisLen = v->shape[rank - 1];
        count = ValueCount(value);
        rows = count / axisLen;
        axisLen--;
    }
    args.rightType = v->type;
    args.leftType = args.rightType;
    err = SelectScalarKernel(&args, &kernel, &elemSize, gCurItem.pos);
    if (err)
        goto done;
    if (!rank)
        gScalarExtent = 1;
    else
        gScalarExtent = v->shape[rank - 1];
    err = NewValue(&result, 0, args.resultType, rank, count);
    if (err)
        goto done;
    for (i = 0; i < rank; i++)
        (*result)->shape[i] = v->shape[i];
    HLock(result);
    args.dst = VData(*result);
    args.leftData = VData(v);
    args.dstIndex = count - 1;
    args.leftIndex = ValueCount(value) - 1;
    args.dstStep = 0;
    args.rightStep = 0;
    args.leftStep = -1;
    while (rows--) {
        args.count = 1;
        if (!axisLen) {
            err = CopyScalarConvert(&args);
            if (err) {
fail:
                DisposeValue(result);
                UnloadSeg(kernel);
                goto done;
            }
            args.leftIndex--;
            args.dstIndex--;
            j = 1;
        } else {
            for (j = axisLen; j > 0; j--) {
                args.rightData = args.leftData;
                args.rightType = args.leftType;
                args.rightIndex = args.leftIndex;
                args.leftIndex--;
                args.count = 1;
                err = (*kernel)(&args);
                if (err)
                    goto fail;
                args.count = j - 1;
                if (args.count > 0) {
                    args.leftIndex--;
                    args.rightType = args.resultType;
                    args.rightData = args.dst;
                    args.rightIndex = args.dstIndex;
                    err = (*kernel)(&args);
                    if (err)
                        goto fail;
                    args.leftIndex++;
                }
                args.dstIndex--;
            }
        }
        if (!j) {
            args.count = 1;
            err = CopyScalarConvert(&args);
            args.leftIndex--;
            args.dstIndex--;
        }
    }
    UnloadSeg(kernel);
    HUnlock(result);
done:
    HUnlock(value);
    if (!err) {
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

long OpReduce()
{
    APLValueHandle value;
    APLValueHandle result;
    APLValue *v;
    extended unused1;
    long axisLen;
    long err;
    long rank;
    long rows;
    long unused2;
    long unused3;
    long i;
    long unused4[6];
    ScalarKernelArgs args;
    long (*kernel)();
    long elemSize;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    v = *value;
    if (!v->rank) {
        rows = 1;
        axisLen = 0;
        rank = 0;
    } else if (!ValueCount(value)) {
        rank = 1;
        axisLen = 0;
        rows = 0;
    } else {
        rank = (unsigned char)(v->rank - 1);
        axisLen = v->shape[rank];
        rows = ValueCount(value) / axisLen;
        axisLen--;
    }
    args.rightType = v->type;
    args.leftType = args.rightType;
    err = SelectScalarKernel(&args, &kernel, &elemSize, gCurItem.pos);
    if (err)
        goto out;
    if (!rank)
        gScalarExtent = 1;
    else
        gScalarExtent = v->shape[rank - 1];
    err = NewValue(&result, 0, args.resultType, rank, rows);
    if (err)
        goto out;
    for (i = 0; i < rank; i++)
        (*result)->shape[i] = v->shape[i];
    HLock(result);
    args.dst = VData(*result);
    args.leftData = VData(v);
    args.dstIndex = rows - 1;
    args.leftIndex = ValueCount(value) - 1;
    args.dstStep = 0;
    args.rightStep = 0;
    args.leftStep = -1;
    while (rows--) {
        args.count = 1;
        if (!axisLen) {
            err = CopyScalarConvert(&args);
            if (err) {
failed:
                DisposeValue(result);
                UnloadSeg(kernel);
                goto out;
            }
        } else {
            args.rightData = args.leftData;
            args.rightIndex = args.leftIndex;
            args.rightType = args.leftType;
            args.leftIndex--;
            err = (*kernel)(&args);
            if (err)
                goto failed;
            args.count = axisLen - 1;
            if (args.count) {
                args.leftIndex--;
                args.rightType = args.resultType;
                args.rightData = args.dst;
                args.rightIndex = args.dstIndex;
                err = (*kernel)(&args);
                if (err)
                    goto failed;
                args.leftIndex -= args.count;
            }
        }
        args.dstIndex--;
    }
    UnloadSeg(kernel);
    HUnlock(result);
out:
    HUnlock(value);
    if (!err) {
        PopAndDispose();
        err = PushValue(result);
    }
    return err;
}

long CopyScalarConvert(args)
ScalarKernelArgs *args;
{
    char *src;
    char *dst;
    long count;
    long srcIndex;
    long dstIndex;
    long n;
    extended x;
    extended ct;

    ct = gTasks[gCurTask].quadCT;
    count = args->count;
    srcIndex = args->leftIndex;
    dstIndex = args->dstIndex;
next:
    switch (args->resultType) {
    case 2:
        dst = args->dst + dstIndex * 4;
        switch (args->leftType) {
        case 2:
            src = args->leftData + srcIndex * 4;
            *(long *)dst = *(long *)src;
            break;
        case 4:
            src = args->leftData + srcIndex;
            *(long *)dst = *src;
            break;
        case 3:
            src = args->leftData + srcIndex * 10;
            x = *(extended *)src;
            n = x;
            x = x - n;
            if (x > ct || x < -ct)
                return 12;
            *(long *)dst = n;
            break;
        case 13:
        case 14:
            *(long *)dst = GetBit(args->leftData, srcIndex);
            break;
        default:
            return 12;
        }
        break;
    case 4:
        dst = args->dst + dstIndex;
        switch (args->leftType) {
        case 2:
            src = args->leftData + srcIndex * 4;
            *dst = src[3];
            break;
        case 4:
            src = args->leftData + srcIndex;
            *dst = *src;
            break;
        case 3:
            src = args->leftData + srcIndex * 10;
            x = *(extended *)src;
            n = x;
            x = x - n;
            if (x > ct || x < -ct)
                return 12;
            if (n != 0 && n != 1)
                return 12;
            *dst = n;
            break;
        case 13:
        case 14:
            *dst = GetBit(args->leftData, srcIndex);
            break;
        default:
            return 12;
        }
        break;
    case 3:
        dst = args->dst + dstIndex * 10;
        switch (args->leftType) {
        case 2:
            src = args->leftData + srcIndex * 4;
            *(extended *)dst = *(long *)src;
            break;
        case 4:
            src = args->leftData + srcIndex;
            *(extended *)dst = *src;
            break;
        case 3:
            src = args->leftData + srcIndex * 10;
            *(extended *)dst = *(extended *)src;
            break;
        case 13:
        case 14:
            *(extended *)dst = GetBit(args->leftData, srcIndex);
            break;
        default:
            return 12;
        }
        break;
    case 13:
    case 14:
        switch (args->leftType) {
        case 2:
            n = *(long *)(args->leftData + srcIndex * 4);
            if (n != 0 && n != 1)
                return 12;
            SetBit(args->dst, dstIndex, n);
            break;
        case 4:
            n = *(unsigned char *)(args->leftData + srcIndex);
            if (n != 0 && n != 1)
                return 12;
            SetBit(args->dst, dstIndex, n);
            break;
        case 3:
            x = *(extended *)(args->leftData + srcIndex * 10);
            if (x < -ct || x > 1.0 + ct)
                return 12;
            if (x > ct && x < 1.0 - ct)
                return 12;
            SetBit(args->dst, x > ct);
            break;
        case 13:
        case 14:
            SetBit(args->dst, dstIndex, GetBit(args->leftData, srcIndex));
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    if (--count > 0) {
        srcIndex += args->rightStep;
        dstIndex += args->dstStep;
        goto next;
    }
    return 0;
}
