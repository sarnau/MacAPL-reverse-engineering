/* CODE 26 (OpInnerProduct and OpOuterProduct, A f.g B and A jot.g B) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 2276 bytes of the
 * segment, 2052 decided by the compiler and identical, 224 filled in by the linker
 * (95 fields: jump-table calls, A5 offsets of gCurItem, gScalarExtent and LMULS, label
 * displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE26.c 26
 *
 * Same behaviour as src/CODE26_product.c, bugs included (the left-to-right fold of f,
 * the unwritten result for an inner length of 0). What the exact form showed:
 *  - the result-count loops are one chained statement,
 *    resultCount *= gScalarExtent = (*left)->shape[i];  (the product reloads the
 *    element through the same A0; two statements recompute the address);
 *  - the column step is gArgs.rightIndex -= gScalarExtent * innerLen - 1; operands in
 *    that order (the other order swaps D0/D1 around LMULS);
 *  - the shape copies index the result with j and step it in the for header,
 *    for (...; i++, j++) (addq i before addq j), not with shape[j++];
 *  - OpOuterProduct has no 'count' local: leftCount * rightCount is NewValue's last
 *    argument (hence the exg d4,d1 shuffle); its gScalarExtent choice is written
 *    if (!rightRank) { if (!leftRank) ... = 1; else ... left ...; } else ... right ...;
 *    the reverse of src/'s if/else-if order (same effect);
 *  - the zero tests are '!x' (move.l x,d7; bne): !leftRank || !rightRank, if (!i),
 *    if (tmp), if (err); every call result is err = f(); if (err) ...;
 *    'return OpReduce()' is err = OpReduce(); return err;
 *  - the error exits after the first NewValue are 'goto cleanup;' / 'goto done;'
 *    (the jmp's); the kernels are long (*gKernel)() called as (*gKernel)(&gArgs);
 *  - locals in declaration order from A6-$C, none register: left, right, result, tmp,
 *    fArgs, gArgs, copyArgs, err, leftRank, rightRank, i, j, row, resultRank,
 *    resultCount, innerLen, leftRows, fKernel, gKernel (link -$10C); and left, right,
 *    result, args, err, leftCount, rightCount, leftRank, rightRank, i, kernel (link -$8C).
 * The declarations below are only what CODE 26 needs, with the binary's offsets
 * (errLength 9, errNotInThisVersion 17).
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
extern struct ExecItem gCurItem;
extern long gScalarExtent;
extern long PeekValue();
extern long ScalarDyadic();
extern long OpReduce();
extern long SelectScalarKernel();
extern long NewValue();
extern long CopyScalarConvert();
extern long PopAndDispose();
extern long PushValue();
extern long DisposeValue();
extern long ValueCount();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long OpInnerProduct()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    APLValueHandle tmp;
    ScalarKernelArgs fArgs;
    ScalarKernelArgs gArgs;
    ScalarKernelArgs copyArgs;
    long err;
    long leftRank;
    long rightRank;
    long i;
    long j;
    long row;
    long resultRank;
    unsigned long resultCount;
    long innerLen;
    long leftRows;
    long (*fKernel)();
    long (*gKernel)();

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    leftRank = (*left)->rank;
    rightRank = (*right)->rank;
    if (leftRank <= 1 && rightRank <= 1) {
        err = ScalarDyadic(gCurItem.pos >> 8);
        if (err)
            return err;
        gCurItem.pos &= 0xFF;
        err = OpReduce();
        return err;
    }
    if (!leftRank || !rightRank)
        return 17;
    if (leftRank > 2 || rightRank > 2)
        return 17;
    if ((*left)->shape[leftRank - 1] != (*right)->shape[0])
        return 9;
    gArgs.leftType = (*left)->type;
    gArgs.rightType = (*right)->type;
    err = SelectScalarKernel(&gArgs, &gKernel, &i, gCurItem.pos >> 8);
    if (err)
        return err;
    fArgs.rightType = gArgs.resultType;
    fArgs.leftType = gArgs.resultType;
    err = SelectScalarKernel(&fArgs, &fKernel, &i, gCurItem.pos & 0xFF);
    if (err)
        return err;
    fArgs.leftType = fArgs.resultType;
    err = SelectScalarKernel(&fArgs, &fKernel, &i, gCurItem.pos & 0xFF);
    if (err)
        return err;
    resultRank = (leftRank - 1) + (rightRank - 1);
    resultCount = 1;
    for (i = 0; i < leftRank - 1; i++) {
        resultCount *= gScalarExtent = (*left)->shape[i];
    }
    if (leftRank == 1)
        leftRows = 1;
    else
        leftRows = resultCount;
    for (i = 1; i < rightRank; i++) {
        resultCount *= gScalarExtent = (*right)->shape[i];
    }
    if (rightRank == 1)
        gScalarExtent = 1;
    err = NewValue(&result, 0, fArgs.resultType, resultRank, resultCount);
    if (err)
        return err;
    j = 0;
    for (i = 0; i < leftRank - 1; i++, j++)
        (*result)->shape[j] = (*left)->shape[i];
    for (i = 1; i < rightRank; i++, j++)
        (*result)->shape[j] = (*right)->shape[i];
    tmp = 0;
    i = gScalarExtent;
    gScalarExtent = 1;
    err = NewValue(&tmp, 0, gArgs.resultType, 0, 1);
    if (err)
        goto cleanup;
    gScalarExtent = i;
    HLock(left);
    HLock(right);
    HLock(result);
    HLock(tmp);
    gArgs.leftData = VData(*left);
    gArgs.rightData = VData(*right);
    gArgs.dst = VData(*tmp);
    gArgs.count = 1;
    gArgs.dstIndex = 0;
    gArgs.rightIndex = 0;
    gArgs.leftIndex = 0;
    fArgs.leftData = VData(*result);
    fArgs.rightData = gArgs.dst;
    fArgs.dst = fArgs.leftData;
    fArgs.count = 1;
    fArgs.dstIndex = 0;
    fArgs.rightIndex = 0;
    fArgs.leftIndex = 0;
    copyArgs.leftData = gArgs.dst;
    copyArgs.dst = fArgs.leftData;
    copyArgs.count = 1;
    copyArgs.dstIndex = 0;
    copyArgs.leftIndex = 0;
    copyArgs.leftType = gArgs.resultType;
    copyArgs.resultType = fArgs.leftType;
    innerLen = (*left)->shape[leftRank - 1];
    for (row = 0; row < leftRows; row++) {
        for (j = 0; j < gScalarExtent; j++) {
            for (i = 0; i < innerLen; i++) {
                err = (*gKernel)(&gArgs);
                if (err)
                    goto cleanup;
                if (!i)
                    err = CopyScalarConvert(&copyArgs);
                else
                    err = (*fKernel)(&fArgs);
                if (err)
                    goto cleanup;
                gArgs.leftIndex++;
                gArgs.rightIndex += gScalarExtent;
            }
            gArgs.leftIndex -= innerLen;
            gArgs.rightIndex -= gScalarExtent * innerLen - 1;
            copyArgs.dstIndex++;
            fArgs.leftIndex++;
            fArgs.dstIndex++;
        }
        gArgs.leftIndex += innerLen;
        gArgs.rightIndex -= gScalarExtent;
    }
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
    HUnlock(result);
cleanup:
    HUnlock(left);
    HUnlock(right);
    if (tmp)
        DisposeValue(tmp);
    if (err)
        DisposeValue(result);
    return err;
}

long OpOuterProduct()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    ScalarKernelArgs args;
    long err;
    long leftCount;
    long rightCount;
    long leftRank;
    long rightRank;
    long i;
    long (*kernel)();

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    args.leftType = (*left)->type;
    args.rightType = (*right)->type;
    err = SelectScalarKernel(&args, &kernel, &i, gCurItem.pos >> 8);
    if (err)
        return err;
    leftCount = ValueCount(left);
    rightCount = ValueCount(right);
    leftRank = (*left)->rank;
    rightRank = (*right)->rank;
    if (!rightRank) {
        if (!leftRank)
            gScalarExtent = 1;
        else
            gScalarExtent = (*left)->shape[leftRank - 1];
    } else
        gScalarExtent = (*right)->shape[rightRank - 1];
    err = NewValue(&result, 0, args.resultType, leftRank + rightRank, leftCount * rightCount);
    if (err)
        return err;
    for (i = 0; i < leftRank; i++)
        (*result)->shape[i] = (*left)->shape[i];
    for (i = 0; i < rightRank; i++)
        (*result)->shape[i + leftRank] = (*right)->shape[i];
    HLock(left);
    HLock(right);
    HLock(result);
    args.leftData = VData(*left);
    args.rightData = VData(*right);
    args.dst = VData(*result);
    args.dstIndex = 0;
    args.rightIndex = 0;
    args.leftIndex = 0;
    args.leftStep = 0;
    args.dstStep = 1;
    args.rightStep = 1;
    args.count = rightCount;
    while (leftCount--) {
        err = (*kernel)(&args);
        if (err) {
            DisposeValue(result);
            goto done;
        }
        args.leftIndex++;
        args.dstIndex += rightCount;
    }
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
    HUnlock(result);
done:
    HUnlock(left);
    HUnlock(right);
    return err;
}
