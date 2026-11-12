/* CODE 26 - the product operators: inner product A f.g B and outer product
 * A ∘.g B.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * gCurItem.pos holds the operands of the product: op.right (the second
 * byte from the bottom) is g, op.left (the low byte) is f. A is the top of
 * the value stack, B the item below it. Neither function unloads the kernel
 * segments it uses.
 */
#include "MacAPL.h"

/* A f.g B. For vectors (and scalars) it is f/A g B; otherwise only matrices
   and vectors, with result shape (¯1↓⍴A),(1↓⍴B). Each result element folds
   the products of a row of A with a column of B. ($1A0000) */
APLError OpInnerProduct(void)
{
    ScalarKernel *gKernel, *fKernel;
    long leftRows, innerLen;
    unsigned long resultCount;
    long resultRank, row, j, i, rightRank, leftRank;
    APLError err;
    struct ScalarKernelArgs copyArgs, gArgs, fArgs;
    APLValueHandle tmp, result, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    leftRank = (*left)->rank;
    rightRank = (*right)->rank;
    if (leftRank <= 1 && rightRank <= 1) {
        if ((err = ScalarDyadic(gCurItem.pos.n >> 8)) != errNone)
            return err;
        gCurItem.pos.n &= 0xFF;         /* leave f for OpReduce */
        return OpReduce();
    }
    if (leftRank == 0 || rightRank == 0)
        return errNotInThisVersion;     /* a scalar with a matrix ($1A00C6) */
    if (leftRank > 2 || rightRank > 2)
        return errNotInThisVersion;     /* rank 3 or more ($1A00E2) */
    if (VShape(*left)[leftRank - 1] != VShape(*right)[0])
        return errLength;

    /* g's kernel, then f's: on g's result type, and again on f's own result
       type for the running value */
    gArgs.leftType = (*left)->type;
    gArgs.rightType = (*right)->type;
    if ((err = SelectScalarKernel(&gArgs, &gKernel, &i, gCurItem.pos.n >> 8)) != errNone)
        return err;
    fArgs.rightType = gArgs.resultType;
    fArgs.leftType = gArgs.resultType;
    if ((err = SelectScalarKernel(&fArgs, &fKernel, &i, gCurItem.pos.n & 0xFF)) != errNone)
        return err;
    fArgs.leftType = fArgs.resultType;
    if ((err = SelectScalarKernel(&fArgs, &fKernel, &i, gCurItem.pos.n & 0xFF)) != errNone)
        return err;

    resultRank = (leftRank - 1) + (rightRank - 1);
    resultCount = 1;
    for (i = 0; i < leftRank - 1; i++) {
        gScalarExtent = VShape(*left)[i];
        resultCount *= VShape(*left)[i];
    }
    if (leftRank == 1)
        leftRows = 1;
    else
        leftRows = resultCount;
    for (i = 1; i < rightRank; i++) {
        gScalarExtent = VShape(*right)[i];
        resultCount *= VShape(*right)[i];
    }
    if (rightRank == 1)
        gScalarExtent = 1;
    /* gScalarExtent is now the number of columns of B */
    if ((err = NewValue(&result, NULL, fArgs.resultType, resultRank, resultCount)) != errNone)
        return err;
    j = 0;
    for (i = 0; i < leftRank - 1; i++)
        VShape(*result)[j++] = VShape(*left)[i];
    for (i = 1; i < rightRank; i++)
        VShape(*result)[j++] = VShape(*right)[i];

    /* a one-element scratch value for g's product */
    tmp = NULL;
    i = gScalarExtent;
    gScalarExtent = 1;
    if ((err = NewValue(&tmp, NULL, gArgs.resultType, 0, 1)) != errNone)
        goto cleanup;
    gScalarExtent = i;
    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
    HLock((Handle)tmp);

    /* the step fields of the three blocks are never set; with a count of 1
       the kernels don't use them */
    gArgs.leftData = VData(*left);
    gArgs.rightData = VData(*right);
    gArgs.dst = VData(*tmp);
    gArgs.count = 1;
    gArgs.dstIndex = 0;
    gArgs.rightIndex = 0;
    gArgs.leftIndex = 0;
    /* BUG: the result element is f's left argument and the new product its
       right one ($1A0522), so it folds left to right, ((p0 f p1) f p2)..., not
       APL's p0 f (p1 f (p2 ...)): 1 2 3-.×1 1 1 gives ¯4 (APL: 2) */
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
    copyArgs.resultType = fArgs.leftType;   /* f's result type from the first selection */
    innerLen = VShape(*left)[leftRank - 1];

    for (row = 0; row < leftRows; row++) {
        for (j = 0; j < gScalarExtent; j++) {
            /* BUG: with an inner length of 0 this loop never runs and the result
               element is never written ($1A04E8) */
            for (i = 0; i < innerLen; i++) {
                if ((err = gKernel(&gArgs)) != errNone)
                    goto cleanup;
                if (i == 0)
                    err = CopyScalarConvert(&copyArgs);
                else
                    err = fKernel(&fArgs);
                if (err != errNone)
                    goto cleanup;
                gArgs.leftIndex++;                  /* along the row of A */
                gArgs.rightIndex += gScalarExtent;  /* down the column of B */
            }
            gArgs.leftIndex -= innerLen;
            gArgs.rightIndex -= innerLen * gScalarExtent - 1;   /* next column */
            copyArgs.dstIndex++;
            fArgs.leftIndex++;
            fArgs.dstIndex++;
        }
        gArgs.leftIndex += innerLen;                /* next row of A */
        gArgs.rightIndex -= gScalarExtent;          /* back to column 0 */
    }
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
    HUnlock((Handle)result);

cleanup:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    if (tmp != NULL)
        DisposeValue(tmp);
    if (err != errNone)
        DisposeValue(result);
    return err;
}

/* A ∘.g B: g of each element of A with the whole of B. ($1A05E4) */
APLError OpOuterProduct(void)
{
    unsigned long count;
    ScalarKernel *kernel;
    long i, rightRank, leftRank, rightCount, leftCount;
    APLError err;
    struct ScalarKernelArgs args;
    APLValueHandle result, right, left;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;
    args.leftType = (*left)->type;
    args.rightType = (*right)->type;
    if ((err = SelectScalarKernel(&args, &kernel, &i, gCurItem.pos.n >> 8)) != errNone)
        return err;
    leftCount = ValueCount(left);
    rightCount = ValueCount(right);
    leftRank = (*left)->rank;
    rightRank = (*right)->rank;
    if (rightRank != 0)
        gScalarExtent = VShape(*right)[rightRank - 1];
    else if (leftRank != 0)
        gScalarExtent = VShape(*left)[leftRank - 1];
    else
        gScalarExtent = 1;
    count = leftCount * rightCount;
    if ((err = NewValue(&result, NULL, args.resultType, leftRank + rightRank, count)) != errNone)
        return err;
    for (i = 0; i < leftRank; i++)
        VShape(*result)[i] = VShape(*left)[i];
    for (i = 0; i < rightRank; i++)
        VShape(*result)[leftRank + i] = VShape(*right)[i];
    HLock((Handle)left);
    HLock((Handle)right);
    HLock((Handle)result);
    args.leftData = VData(*left);
    args.rightData = VData(*right);
    args.dst = VData(*result);
    args.dstIndex = 0;
    args.rightIndex = 0;
    args.leftIndex = 0;
    args.leftStep = 0;              /* one element of A repeated ... */
    args.dstStep = 1;
    args.rightStep = 1;             /* ... against all of B */
    args.count = rightCount;
    while (leftCount-- != 0) {
        if ((err = kernel(&args)) != errNone) {
            DisposeValue(result);
            goto done;
        }
        args.leftIndex++;
        args.dstIndex += rightCount;
    }
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
    HUnlock((Handle)result);
done:
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    return err;
}
