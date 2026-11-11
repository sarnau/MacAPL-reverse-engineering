// ==== OpInnerProduct @ 001a0000  size 1508  callers: CallProduct,OpInnerProduct

/* A f.g B: SelectScalarKernel for g, then for f on g's result type; result shape (-1 drop rho A),(1
   drop rho B).
    Ranks above 2, or a scalar with a matrix -> errNotInThisVersion ($1A00C6/$1A00E2). For each
   result element:
    g on each pair, the first product copied (CopyScalarConvert), later ones combined with f.
    BUG: f's left argument is the running result and its right argument the new product ($1A0522),
   so it folds
    left to right, ((p0 f p1) f p2)..., not APL's p0 f (p1 f (p2 ...)): 1 2 3 -.x 1 1 1 gives -4
   (APL 2).
    With an inner length of 0 the result elements are never written ($1A04E8). The kernels are not
   UnloadSeg'd. */

APLError __consulair OpInnerProduct(void)

{
  uint uVar1;
  int iVar2;
  void *gKernel;
  void *fKernel;
  int leftRows;
  int innerLen;
  uint resultCount;
  int resultRank;
  int row;
  int j;
  int i_or_elemSize;
  int rightRank;
  int leftRank;
  APLError err;
  ScalarKernelArgs copyArgs;
  ScalarKernelArgs gArgs;
  ScalarKernelArgs fArgs;
  APLValueHandle tmp;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&left,0);
  if ((err == errNone) && (err = PeekValue(&right,1), err == errNone)) {
    leftRank = (int)(*left)->rank;
    rightRank = (int)(*right)->rank;
    uVar1 = leftRank;
    if ((uint)leftRank < 2) {
      uVar1 = rightRank;
    }
    if (uVar1 < 2) {
      err = ScalarDyadic(gCurItem.pos.op.right);
      if (err == errNone) {
        gCurItem.pos.n = gCurItem.pos.n & 0xff;
        err = OpReduce();
      }
    }
    else if (leftRank == 0 || rightRank == 0) {
      err = errNotInThisVersion;
    }
    else {
      uVar1 = leftRank;
      if ((uint)leftRank < 3) {
        uVar1 = rightRank;
      }
      if (uVar1 < 3) {
        if (*(int *)(&(*left)->type + leftRank * 4) == (*right)[1].size) {
          gArgs.leftType = (int)(*left)->type;
          gArgs.rightType = (int)(*right)->type;
          err = SelectScalarKernel(&gArgs,&gKernel,&i_or_elemSize,gCurItem.pos.op.right);
          if (err == errNone) {
            fArgs.rightType = gArgs.resultType;
            fArgs.leftType = gArgs.resultType;
            err = SelectScalarKernel(&fArgs,&fKernel,&i_or_elemSize,gCurItem.pos.op.left);
            if (err == errNone) {
              fArgs.leftType = fArgs.resultType;
              err = SelectScalarKernel(&fArgs,&fKernel,&i_or_elemSize,gCurItem.pos.op.left);
              if (err == errNone) {
                resultRank = rightRank + leftRank + -2;
                resultCount = 1;
                err = errNone;
                for (i_or_elemSize = 0; i_or_elemSize < leftRank + -1;
                    i_or_elemSize = i_or_elemSize + 1) {
                  gScalarExtent = (&(*left)[1].size)[i_or_elemSize];
                  resultCount = LMULS((&(*left)[1].size)[i_or_elemSize],resultCount);
                }
                if (leftRank == 1) {
                  leftRows = 1;
                }
                else {
                  leftRows = resultCount;
                }
                for (i_or_elemSize = 1; i_or_elemSize < rightRank; i_or_elemSize = i_or_elemSize + 1
                    ) {
                  gScalarExtent = (&(*right)[1].size)[i_or_elemSize];
                  resultCount = LMULS((&(*right)[1].size)[i_or_elemSize],resultCount);
                }
                if (rightRank == 1) {
                  gScalarExtent = 1;
                }
                err = NewValue(&result,(char *)0x0,(APLType)fArgs.resultType,(byte)resultRank,
                               resultCount);
                if (err == errNone) {
                  j = 0;
                  for (i_or_elemSize = 0; i_or_elemSize < leftRank + -1;
                      i_or_elemSize = i_or_elemSize + 1) {
                    (&(*result)[1].size)[j] = (&(*left)[1].size)[i_or_elemSize];
                    j = j + 1;
                  }
                  for (i_or_elemSize = 1; i_or_elemSize < rightRank;
                      i_or_elemSize = i_or_elemSize + 1) {
                    (&(*result)[1].size)[j] = (&(*right)[1].size)[i_or_elemSize];
                    j = j + 1;
                  }
                  tmp = (APLValueHandle)0x0;
                  i_or_elemSize = gScalarExtent;
                  gScalarExtent = 1;
                  err = NewValue(&tmp,(char *)0x0,(APLType)gArgs.resultType,0,1);
                  if (err == errNone) {
                    gScalarExtent = i_or_elemSize;
                    _HLock((Handle)left);
                    _HLock((Handle)right);
                    _HLock((Handle)result);
                    _HLock((Handle)tmp);
                    gArgs.leftData =
                         (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
                    gArgs.rightData =
                         (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
                    copyArgs.leftData =
                         (void *)((int)&(*tmp)[1].size + (uint)(byte)((*tmp)->rank << 2));
                    gArgs.count = 1;
                    gArgs.dstIndex = 0;
                    gArgs.rightIndex = 0;
                    gArgs.leftIndex = 0;
                    copyArgs.dst = (void *)((int)&(*result)[1].size +
                                           (uint)(byte)((*result)->rank << 2));
                    fArgs.count = 1;
                    fArgs.dstIndex = 0;
                    fArgs.rightIndex = 0;
                    fArgs.leftIndex = 0;
                    copyArgs.count = 1;
                    copyArgs.dstIndex = 0;
                    copyArgs.leftIndex = 0;
                    copyArgs.leftType = gArgs.resultType;
                    copyArgs.resultType = fArgs.leftType;
                    innerLen = *(int *)(&(*left)->type + leftRank * 4);
                    gArgs.dst = copyArgs.leftData;
                    fArgs.dst = copyArgs.dst;
                    fArgs.leftData = copyArgs.dst;
                    fArgs.rightData = copyArgs.leftData;
                    for (row = 0; row < leftRows; row = row + 1) {
                      for (j = 0; j < gScalarExtent; j = j + 1) {
                        for (i_or_elemSize = 0; i_or_elemSize < innerLen;
                            i_or_elemSize = i_or_elemSize + 1) {
                          err = (*gKernel)(&gArgs);
                          if (err != errNone) goto LAB_001a05b0;
                          if (i_or_elemSize == 0) {
                            err = CopyScalarConvert(&copyArgs);
                          }
                          else {
                            err = (*fKernel)(&fArgs);
                          }
                          if (err != errNone) goto LAB_001a05b0;
                          gArgs.leftIndex = gArgs.leftIndex + 1;
                          gArgs.rightIndex = gScalarExtent + gArgs.rightIndex;
                        }
                        gArgs.leftIndex = gArgs.leftIndex - innerLen;
                        iVar2 = LMULS(innerLen,gScalarExtent);
                        gArgs.rightIndex = gArgs.rightIndex - (iVar2 + -1);
                        copyArgs.dstIndex = copyArgs.dstIndex + 1;
                        fArgs.leftIndex = fArgs.leftIndex + 1;
                        fArgs.dstIndex = fArgs.dstIndex + 1;
                      }
                      gArgs.leftIndex = innerLen + gArgs.leftIndex;
                      gArgs.rightIndex = gArgs.rightIndex - gScalarExtent;
                    }
                    PopAndDispose();
                    PopAndDispose();
                    err = PushValue(result);
                    _HUnlock((Handle)result);
                  }
LAB_001a05b0:
                  _HUnlock((Handle)left);
                  _HUnlock((Handle)right);
                  if (tmp != (APLValueHandle)0x0) {
                    DisposeValue(tmp);
                  }
                  if (err != errNone) {
                    DisposeValue(result);
                  }
                }
              }
            }
          }
        }
        else {
          err = errLength;
        }
      }
      else {
        err = errNotInThisVersion;
      }
    }
  }
  return err;
}


// ==== OpOuterProduct @ 001a05e4  size 768  callers: CallProduct,OpOuterProduct

/* ∘.g [high; C2_prims] */

APLError __consulair OpOuterProduct(void)

{
  uint count;
  void *kernel;
  int i_or_elemSize;
  int rightRank;
  int leftRank;
  int rightCount;
  int leftCount;
  APLError err;
  ScalarKernelArgs args;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  err = PeekValue(&left,0);
  if ((err == errNone) && (err = PeekValue(&right,1), err == errNone)) {
    args.leftType = (int)(*left)->type;
    args.rightType = (int)(*right)->type;
    err = SelectScalarKernel(&args,&kernel,&i_or_elemSize,gCurItem.pos.op.right);
    if (err == errNone) {
      leftCount = ValueCount(left);
      rightCount = ValueCount(right);
      leftRank = (int)(*left)->rank;
      rightRank = (int)(*right)->rank;
      if (rightRank == 0) {
        if (leftRank == 0) {
          gScalarExtent = 1;
        }
        else {
          gScalarExtent = *(int *)(&(*left)->type + leftRank * 4);
        }
      }
      else {
        gScalarExtent = *(int *)(&(*right)->type + rightRank * 4);
      }
      count = LMULS(leftCount,rightCount);
      err = NewValue(&result,(char *)0x0,(APLType)args.resultType,(char)rightRank + (char)leftRank,
                     count);
      if (err == errNone) {
        for (i_or_elemSize = 0; i_or_elemSize < leftRank; i_or_elemSize = i_or_elemSize + 1) {
          (&(*result)[1].size)[i_or_elemSize] = (&(*left)[1].size)[i_or_elemSize];
        }
        for (i_or_elemSize = 0; i_or_elemSize < rightRank; i_or_elemSize = i_or_elemSize + 1) {
          (&(*result)[1].size)[leftRank + i_or_elemSize] = (&(*right)[1].size)[i_or_elemSize];
        }
        _HLock((Handle)left);
        _HLock((Handle)right);
        _HLock((Handle)result);
        args.leftData = (void *)((int)&(*left)[1].size + (uint)(byte)((*left)->rank << 2));
        args.rightData = (void *)((int)&(*right)[1].size + (uint)(byte)((*right)->rank << 2));
        args.dst = (void *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        args.dstIndex = 0;
        args.rightIndex = 0;
        args.leftIndex = 0;
        args.leftStep = 0;
        args.unknown0C = 1;
        args.rightStep = 1;
        args.count = rightCount;
        while (leftCount = leftCount + -1, leftCount != -1) {
          err = (*kernel)(&args);
          if (err != errNone) {
            DisposeValue(result);
            goto LAB_001a08d0;
          }
          args.leftIndex = args.leftIndex + 1;
          args.dstIndex = rightCount + args.dstIndex;
          err = errNone;
        }
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
        _HUnlock((Handle)result);
LAB_001a08d0:
        _HUnlock((Handle)left);
        _HUnlock((Handle)right);
      }
    }
  }
  return err;
}


