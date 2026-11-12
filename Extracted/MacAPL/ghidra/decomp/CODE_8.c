// ==== SelectScalarKernel @ 00080000  size 862  callers: OpInnerProduct,OpOuterProduct,OpReduce,OpScan,ScalarDyadic,SelectScalarKernel

/* Kernel and result type for a scalar dyadic (picture bits count as bits): '!' binomial int; '*'
   power, $AD divide,
    $B8 log, $BF circle, $D0 times -> float; + - -> int, float if either is float; < = > $A2 $A4
   $A5(!=) $BB(or) $BC(and)
    $E1(nor) $E2(nand) -> tBits (tPictureBits if either operand is); | residue, $A7 max, $B6 min ->
   bits if both are bits,
    else float/int. Anything else (also '?', '~') -> 6 = errSyntax. *elemSizeOut = gElemSize[result
   type]. */

APLError __consulair
SelectScalarKernel(ScalarKernelArgs *args,ScalarKernel **kernelOut,int *elemSizeOut,TokenByte prim)

{
  bool bVar1;
  bool bVar2;
  int rightType;
  int leftType;
  ScalarKernelArgs *argsArg;
  void **kernelOutArg;
  int *elemSizeOutArg;
  TokenByte primArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  leftType = args->leftType;
  if (leftType == 0xe) {
    leftType = 0xd;
  }
  rightType = args->rightType;
  if (rightType == 0xe) {
    rightType = 0xd;
  }
  if (prim == 0x21) {
    *kernelOut = DyBinomialInt;
    args->resultType = 2;
    goto LAB_00080346;
  }
  if (prim == 0x2a) {
    *kernelOut = DyPower;
    args->resultType = 3;
    goto LAB_00080346;
  }
  if (prim == ~tokBranch) {
    *kernelOut = ScalarKernelAdd;
  }
  else {
    if (prim != ~tokAssign) {
      if (prim == 0x3c) {
        *kernelOut = ScalarKernelLess;
      }
      else if (prim == 0x3d) {
        *kernelOut = DyEqual;
      }
      else if (prim == 0x3e) {
        *kernelOut = ScalarKernelGreater;
      }
      else {
        if (prim == ~tokAltLParen) {
          *kernelOut = DyResidue;
          goto LAB_00080106;
        }
        if (prim == ~tokRBracket) {
          *kernelOut = ScalarLessEq;
        }
        else if (prim == ~tokLBracket) {
          *kernelOut = ScalarKernelGreaterEq;
        }
        else {
          if (prim != 0xa5) {
            if (prim == 0xa7) {
              *kernelOut = DyMaximum;
            }
            else {
              if (prim == 0xad) {
                *kernelOut = ScalarKernelDivide;
                args->resultType = 3;
                goto LAB_00080346;
              }
              if (prim != 0xb6) {
                if (prim == 0xb8) {
                  *kernelOut = DyLogarithm;
                  args->resultType = 3;
                  goto LAB_00080346;
                }
                if (prim == 0xbb) {
                  *kernelOut = ScalarOr;
                }
                else if (prim == 0xbc) {
                  *kernelOut = ScalarAnd;
                }
                else {
                  if (prim == ~tokPad) {
                    *kernelOut = ScalarKernelCircle;
                    args->resultType = 3;
                    goto LAB_00080346;
                  }
                  if (prim == 0xd0) {
                    *kernelOut = ScalarKernelMultiply;
                    args->resultType = 3;
                    goto LAB_00080346;
                  }
                  if (prim == 0xe1) {
                    *kernelOut = ScalarNor;
                  }
                  else {
                    if (prim != 0xe2) {
                      return errSyntax;
                    }
                    *kernelOut = ScalarNand;
                  }
                }
                goto LAB_0008026c;
              }
              *kernelOut = DyMinimum;
            }
LAB_00080106:
            bVar1 = args->leftType == 0xe;
            bVar2 = bVar1 && rightType == 0xd;
            if ((!bVar1 || rightType != 0xd) && (bVar2 = false, args->rightType == 0xe)) {
              bVar2 = leftType == 0xd;
            }
            if (bVar2) {
              args->resultType = 0xe;
            }
            else if (leftType == 0xd && rightType == 0xd) {
              args->resultType = 0xd;
            }
            else if (leftType == 3 || rightType == 3) {
              args->resultType = 3;
            }
            else {
              args->resultType = 2;
            }
            goto LAB_00080346;
          }
          *kernelOut = DyNotEqual;
        }
      }
LAB_0008026c:
      bVar2 = args->leftType == 0xe;
      if (!bVar2) {
        bVar2 = args->rightType == 0xe;
      }
      if (bVar2) {
        args->resultType = 0xe;
      }
      else {
        args->resultType = 0xd;
      }
      goto LAB_00080346;
    }
    *kernelOut = ScalarKernelSubtract;
  }
  if (leftType == 3 || rightType == 3) {
    args->resultType = 3;
  }
  else {
    args->resultType = 2;
  }
LAB_00080346:
  *elemSizeOut = (int)(short)(char)gElemSize[args->resultType];
  return errNone;
}


// ==== CallMonadicPrim @ 00080362  size 442  callers: CallMonadicPrim,InterpStep

/* WARNING: Variable defined which should be unmapped: savedA5 */
/* WARNING: Variable defined which should be unmapped: frameMarker */
/* Monadic primitive dispatch [high; A_core] */

APLError __consulair CallMonadicPrim(TokenByte prim)

{
  undefined2 uVar1;
  undefined3 in_register_00000000;
  uint uVar2;
  short sVar5;
  undefined4 uVar3;
  APLError AVar4;
  code *addr;
  undefined *savedA5;
  undefined *frameMarker;
  
  uVar2 = CONCAT22((short)((uint3)in_register_00000000 >> 8),
                   (short)CONCAT31(in_register_00000000,prim)) & 0xffff00ff;
  sVar5 = (short)uVar2;
  uVar1 = (undefined2)(uVar2 >> 0x10);
  uVar3 = CONCAT22(uVar1,sVar5 + -0x21);
  if ((short)(sVar5 + -0x21) == 0) {
    addr = MonFactorial;
  }
  else {
    uVar3 = CONCAT22(uVar1,sVar5 + -0x2a);
    if ((short)(sVar5 + -0x2a) == 0) {
      addr = MonExponential;
    }
    else {
      uVar3 = CONCAT22(uVar1,sVar5 + -0x2b);
      if ((short)(sVar5 + -0x2b) == 0) {
        addr = MonConjugateIdentity;
      }
      else {
        uVar3 = CONCAT22(uVar1,sVar5 + -0x2c);
        if ((short)(sVar5 + -0x2c) == 0) {
          addr = PrimRavel;
        }
        else {
          uVar3 = CONCAT22(uVar1,sVar5 + -0x2d);
          if ((short)(sVar5 + -0x2d) == 0) {
            addr = MonNegate;
          }
          else {
            uVar3 = CONCAT22(uVar1,sVar5 + -0x3f);
            if ((short)(sVar5 + -0x3f) == 0) {
              addr = MonRoll;
            }
            else {
              uVar3 = CONCAT22(uVar1,sVar5 + -0x7c);
              if ((short)(sVar5 + -0x7c) == 0) {
                addr = MonMagnitude;
              }
              else {
                uVar3 = CONCAT22(uVar1,sVar5 + -0x7e);
                if ((short)(sVar5 + -0x7e) == 0) {
                  addr = PrimMonadicNot;
                }
                else {
                  uVar3 = CONCAT22(uVar1,sVar5 + -0xa7);
                  if ((short)(sVar5 + -0xa7) == 0) {
                    addr = MonCeiling;
                  }
                  else {
                    uVar3 = CONCAT22(uVar1,sVar5 + -0xa8);
                    if ((short)(sVar5 + -0xa8) == 0) {
                      addr = PrimShape;
                    }
                    else {
                      uVar3 = CONCAT22(uVar1,sVar5 + -0xad);
                      if ((short)(sVar5 + -0xad) == 0) {
                        addr = MonReciprocal;
                      }
                      else {
                        uVar3 = CONCAT22(uVar1,sVar5 + -0xb1);
                        if ((short)(sVar5 + -0xb1) == 0) {
                          addr = PrimDomino_NA;
                        }
                        else {
                          uVar3 = CONCAT22(uVar1,sVar5 + -0xb3);
                          if ((short)(sVar5 + -0xb3) == 0) {
                            addr = PrimExecute;
                          }
                          else {
                            uVar3 = CONCAT22(uVar1,sVar5 + -0xb6);
                            if ((short)(sVar5 + -0xb6) == 0) {
                              addr = MonFloor;
                            }
                            else {
                              uVar3 = CONCAT22(uVar1,sVar5 + -0xb8);
                              if ((short)(sVar5 + -0xb8) == 0) {
                                addr = MonNaturalLog;
                              }
                              else {
                                uVar3 = CONCAT22(uVar1,sVar5 + -0xbf);
                                if ((short)(sVar5 + -0xbf) == 0) {
                                  addr = MonPiTimes;
                                }
                                else {
                                  uVar3 = CONCAT22(uVar1,sVar5 + -0xd0);
                                  if ((short)(sVar5 + -0xd0) == 0) {
                                    addr = MonSignum;
                                  }
                                  else {
                                    uVar3 = CONCAT22(uVar1,sVar5 + -0xd3);
                                    if ((short)(sVar5 + -0xd3) == 0) {
                                      addr = PrimReverseFirst;
                                    }
                                    else {
                                      uVar3 = CONCAT22(uVar1,sVar5 + -0xd4);
                                      if ((short)(sVar5 + -0xd4) == 0) {
                                        addr = PrimBranch;
                                      }
                                      else {
                                        uVar3 = CONCAT22(uVar1,sVar5 + -0xd5);
                                        if ((short)(sVar5 + -0xd5) == 0) {
                                          addr = PrimMonadicTranspose;
                                        }
                                        else {
                                          uVar3 = CONCAT22(uVar1,sVar5 + -0xd6);
                                          if ((short)(sVar5 + -0xd6) == 0) {
                                            addr = PrimMonadicFormat;
                                          }
                                          else {
                                            uVar3 = CONCAT22(uVar1,sVar5 + -0xe9);
                                            if ((short)(sVar5 + -0xe9) == 0) {
                                              addr = PrimMonadicIota;
                                            }
                                            else {
                                              uVar3 = CONCAT22(uVar1,sVar5 + -0xed);
                                              if ((short)(sVar5 + -0xed) == 0) {
                                                addr = PrimGradeDown;
                                              }
                                              else {
                                                uVar3 = CONCAT22(uVar1,sVar5 + -0xee);
                                                if ((short)(sVar5 + -0xee) == 0) {
                                                  addr = PrimGradeUp;
                                                }
                                                else {
                                                  uVar3 = CONCAT22(uVar1,sVar5 + -0xf2);
                                                  if ((short)(sVar5 + -0xf2) == 0) {
                                                    addr = PrimToPicture;
                                                  }
                                                  else {
                                                    uVar3 = CONCAT22(uVar1,sVar5 + -0xf7);
                                                    if ((short)(sVar5 + -0xf7) != 0) {
                                                      return errDomain;
                                                    }
                                                    addr = PrimReverse;
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  AVar4 = (*addr)(uVar3,0x800000,(int)register_SP + -4);
  _UnloadSeg(addr);
  return AVar4;
}


// ==== CallDyadicPrim @ 00080520  size 348  callers: CallDyadicPrim,InterpStep

/* Apply the dyadic primitive prim to the top two values. gCharClass[prim] & ccScalar ->
   ScalarDyadic(prim).
    Otherwise by character, through the jump table (handler = the A5 slot in A4, called and then
   UnloadSeg'd):
    $2C , PrimCatenate | $2F / PrimCompress | $3B ; BuildIndexList_Dead (unreachable) | $5B [
   PrimIndex | $5C \ PrimExpand
    $A8 rho PrimReshape | $AB epsilon PrimMembership | $AC drop PrimDyadicDrop | $B4 take
   PrimDyadicTake | $BA decode
    PrimDecode_NA | $D3 circle-bar PrimDyadicRotateFirst | $D5 transpose PrimDyadicTranspose | $E9
   iota PrimIndexOf |
    $F6 encode PrimEncode_NA | $F7 rotate PrimDyadicRotate | $F8 comma-bar PrimCatenateFirst.
    Anything else -> errSyntax: including the dyadic-class chars $B1 $BD $C0 $C3 $C5 $C8 $D6 $E4 $E7
   $ED $EE (e.g. first-axis
    compress/expand $C0/$C8, dyadic grade $ED/$EE). */

APLError __consulair CallDyadicPrim(TokenByte prim)

{
  APLError AVar1;
  code *addr;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((gCharClass[prim] & ccScalar) == ccNone) {
    if (prim == 0x2c) {
      addr = jt_PrimCatenate;
    }
    else if (prim == 0x2f) {
      addr = jt_PrimCompress;
    }
    else if (prim == tokSemicolon) {
      addr = jt_BuildIndexList_Dead;
    }
    else if (prim == tokLBracket) {
      addr = jt_PrimIndex;
    }
    else if (prim == 0x5c) {
      addr = jt_PrimExpand;
    }
    else if (prim == tokRho) {
      addr = jt_PrimReshape;
    }
    else if (prim == 0xab) {
      addr = jt_PrimMembership;
    }
    else if (prim == 0xac) {
      addr = jt_PrimDyadicDrop;
    }
    else if (prim == 0xb4) {
      addr = jt_PrimDyadicTake;
    }
    else if (prim == 0xba) {
      addr = jt_PrimDecode_NA;
    }
    else if (prim == 0xd3) {
      addr = jt_PrimDyadicRotateFirst;
    }
    else if (prim == 0xd5) {
      addr = jt_PrimDyadicTranspose;
    }
    else if (prim == 0xe9) {
      addr = jt_PrimIndexOf;
    }
    else if (prim == 0xf6) {
      addr = jt_PrimEncode_NA;
    }
    else if (prim == ~tokBackspace) {
      addr = jt_PrimDyadicRotate;
    }
    else {
      if (prim != 0xf8) {
        return errSyntax;
      }
      addr = jt_PrimCatenateFirst;
    }
    AVar1 = (*addr)();
    _UnloadSeg(addr);
  }
  else {
    AVar1 = ScalarDyadic(prim);
  }
  return AVar1;
}


// ==== ScalarDyadic @ 00080680  size 1224  callers: CallDyadicPrim,OpInnerProduct,ScalarDyadic

/* L f R for a scalar function (L = depth 0, R = depth 1). Locks both, then: char only with char;
   nested/function/
    workspace errDomain; ranks equal (errRank) and shapes equal (errLength) unless one is a scalar -
   these returns leave
    both handles locked. Count and gScalarExtent (bit width): L scalar -> from R; R scalar -> read
   from R's handle at L's
    rank (BUG: R is the scalar, so this is R's data, or past it); else from L. Byte booleans / pict
   -> ObjToPackedBool.
    SelectScalarKernel; NewValue(result type, rank, count); shape copied; args filled; kernel(&args)
   and UnloadSeg.
    Converted copies freed; pops L and R, pushes the result. */

APLError __consulair ScalarDyadic(TokenByte prim)

{
  APLType AVar1;
  APLError AVar2;
  bool bVar3;
  void *kernel;
  int elemSize;
  uint rank;
  APLError err_or_i;
  APLValue *res;
  APLValue *r;
  APLValue *l;
  APLValueHandle rightOrig;
  APLValueHandle leftOrig;
  APLValueHandle result;
  APLValueHandle right;
  APLValueHandle left;
  ScalarKernelArgs args;
  uint primArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  err_or_i = PeekValue(&left,0);
  if (err_or_i != errNone) {
    return err_or_i;
  }
  err_or_i = PeekValue(&right,1);
  if (err_or_i != errNone) {
    return err_or_i;
  }
  _HLock((Handle)left);
  _HLock((Handle)right);
  l = *left;
  r = *right;
  AVar1 = l->type;
  if (AVar1 == tChar) {
    if (r->type != tChar) {
      return errDomain;
    }
  }
  else if (((AVar1 == tNested) || (AVar1 == tFunction)) || (AVar1 == tWorkspace)) {
    return errDomain;
  }
  rank = (uint)l->rank;
  bVar3 = rank == 0;
  if (!bVar3) {
    bVar3 = r->rank == 0;
  }
  if (!bVar3) {
    if (r->rank != rank) {
      return errRank;
    }
    for (elemSize = 0; elemSize < (int)rank; elemSize = elemSize + 1) {
      if ((&l[1].size)[elemSize] != (&r[1].size)[elemSize]) {
        return errLength;
      }
    }
  }
  args.leftType = (int)l->type;
  args.rightType = (int)r->type;
  if (l->rank == 0) {
    args.count = ValueCount(right);
    args.leftStep = 0;
    args.rightStep = 1;
    rank = (uint)r->rank;
    if (rank == 0) {
      gScalarExtent = 1;
    }
    else {
      gScalarExtent = *(int *)(&(*right)->type + rank * 4);
    }
  }
  else if (r->rank == 0) {
    args.count = ValueCount(left);
    args.leftStep = 1;
    args.rightStep = 0;
    rank = (uint)l->rank;
    gScalarExtent = *(int *)(&(*right)->type + rank * 4);
  }
  else {
    args.count = ValueCount(left);
    args.rightStep = 1;
    args.leftStep = 1;
    rank = (uint)l->rank;
    gScalarExtent = *(int *)(&(*left)->type + rank * 4);
  }
  _HUnlock((Handle)left);
  _HUnlock((Handle)right);
  leftOrig = left;
  rightOrig = right;
  if (args.leftType == 4 || args.leftType == 0xc) {
    AVar2 = ObjToPackedBool(&left);
    if (AVar2 != errNone) {
      return AVar2;
    }
    args.leftType = 0xd;
    err_or_i = errNone;
  }
  if (args.rightType == 4 || args.rightType == 0xc) {
    err_or_i = ObjToPackedBool(&right);
    if (err_or_i != errNone) goto LAB_00080af8;
    args.rightType = 0xd;
    err_or_i = errNone;
  }
  err_or_i = SelectScalarKernel(&args,&kernel,&elemSize,prim);
  if ((err_or_i == errNone) &&
     (err_or_i = NewValue(&result,(char *)0x0,(APLType)args.resultType,(byte)rank,args.count),
     err_or_i == errNone)) {
    _HLock((Handle)result);
    _HLock((Handle)left);
    _HLock((Handle)right);
    l = *left;
    r = *right;
    res = *result;
    if (l->rank == 0) {
      for (err_or_i = errNone; (int)err_or_i < (int)rank; err_or_i = err_or_i + errUnexpected) {
        (&res[1].size)[err_or_i] = (&r[1].size)[err_or_i];
      }
    }
    else {
      for (err_or_i = errNone; (int)err_or_i < (int)rank; err_or_i = err_or_i + errUnexpected) {
        (&res[1].size)[err_or_i] = (&l[1].size)[err_or_i];
      }
    }
    args.leftData = (void *)((int)&l[1].size + (uint)(byte)(l->rank << 2));
    args.rightData = (void *)((int)&r[1].size + (uint)(byte)(r->rank << 2));
    args.dst = (void *)((int)&res[1].size + (uint)(byte)(res->rank << 2));
    args.rightIndex = 0;
    args.leftIndex = 0;
    args.dstIndex = 0;
    args.dstStep = 1;
    err_or_i = (*kernel)(&args);
    _UnloadSeg(kernel);
    _HUnlock((Handle)result);
    _HUnlock((Handle)left);
    _HUnlock((Handle)right);
    if (err_or_i != errNone) {
      DisposeValue(result);
    }
  }
LAB_00080af8:
  if (left != leftOrig) {
    DisposeValue(left);
  }
  if (right != rightOrig) {
    DisposeValue(right);
  }
  if (err_or_i == errNone) {
    PopAndDispose();
    PopAndDispose();
    err_or_i = PushValue(result);
  }
  return err_or_i;
}


// ==== CallMonadicOperator @ 00080b4c  size 86  callers: CallMonadicOperator,InterpStep

/* `/` reduce, `\` scan [high; A_core] */

APLError __consulair CallMonadicOperator(void)

{
  APLError err;
  undefined *frameMarker;
  
  if (gCurItem.a == 0x2f) {
    err = OpReduce();
    _UnloadSeg(OpReduce);
  }
  else if (gCurItem.a == 0x5c) {
    err = OpScan();
    _UnloadSeg(OpScan);
  }
  else {
    err = errSyntax;
  }
  return err;
}


// ==== CallProduct @ 00080ba2  size 100  callers: CallProduct,InterpStep

/* Outer (`∘.`) or inner product [high; A_core] */

APLError __consulair CallProduct(void)

{
  APLError err;
  undefined *frameMarker;
  
  if (gCurItem.a == 0x2e) {
    if ((gCurItem.pos.n & 0xffU) == 0xc6) {
      err = OpOuterProduct();
      _UnloadSeg(OpOuterProduct);
    }
    else {
      err = OpInnerProduct();
      _UnloadSeg(OpInnerProduct);
    }
  }
  else {
    err = errSyntax;
  }
  return err;
}


// ==== CallSystemName @ 00080c06  size 678  callers: AssignIndexed,AssignName,CallSystemName,CmdEditObject,CmdPrintObjects,InterpStep

/* Dispatch a system name: handler[(*value)->sysId + assign](value). assign = 0 to read (or call a
   system function), 1 to assign. sysId 0 -> errNone; id $36 or > $46 -> errNotInThisVersion. */

APLError __consulair CallSystemName(APLValueHandle value,int assign)

{
  APLError AVar1;
  code *addr;
  SysHandlerPtr handler;
  APLError err;
  int id;
  APLValueHandle valueArg;
  int assignArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  if ((*value)->sysId == 0) {
    AVar1 = errNone;
  }
  else {
    switch(assign + (uint)(*value)->sysId) {
    case 1:
      addr = jt_QuadIO_Get;
      break;
    case 2:
      addr = jt_QuadIO_Set;
      break;
    case 3:
      addr = jt_QuadTS_Get;
      break;
    case 4:
      addr = jt_QuadTS_Set;
      break;
    case 5:
      addr = jt_QuadCT_Get;
      break;
    case 6:
      addr = jt_QuadCT_Set;
      break;
    case 7:
      addr = jt_QuadDM_Get;
      break;
    case 8:
      addr = jt_QuadDM_Set;
      break;
    case 9:
      addr = jt_QuadPP_Get;
      break;
    case 10:
      addr = jt_QuadPP_Set;
      break;
    case 0xb:
      addr = jt_QuadUL_Get;
      break;
    case 0xc:
      addr = jt_QuadUL_Set;
      break;
    case 0xd:
      addr = jt_QuadWA_Get;
      break;
    case 0xe:
      addr = jt_QuadWA_Set;
      break;
    case 0xf:
      addr = jt_QuadSI_Get;
      break;
    case 0x10:
      addr = jt_QuadSI_Set;
      break;
    case 0x11:
      addr = jt_QuadQuad_Get;
      break;
    case 0x12:
      addr = jt_QuadQuad_Set;
      break;
    case 0x13:
      addr = jt_QuadQuoteQuad_Get;
      break;
    case 0x14:
      addr = jt_QuadQuoteQuad_Set;
      break;
    case 0x15:
      addr = jt_QuadALX_Get;
      break;
    case 0x16:
      addr = jt_QuadALX_Set;
      break;
    case 0x17:
      addr = jt_QuadELX_Get;
      break;
    case 0x18:
      addr = jt_QuadELX_Set;
      break;
    case 0x19:
      addr = jt_QuadLX_Get;
      break;
    case 0x1a:
      addr = jt_QuadLX_Set;
      break;
    case 0x1b:
      addr = jt_QuadEN_Get;
      break;
    case 0x1c:
      addr = jt_QuadEN_Set;
      break;
    case 0x1d:
      addr = jt_QuadUnnamed1D_Get;
      break;
    case 0x1e:
      addr = jt_QuadUnnamed1D_Set;
      break;
    case 0x1f:
      addr = jt_SysCR;
      break;
    case 0x20:
      addr = jt_SysFX;
      break;
    case 0x21:
      addr = jt_QuadLC_Get;
      break;
    case 0x22:
      addr = jt_QuadLC_Set;
      break;
    case 0x23:
      addr = jt_SysLOAD;
      break;
    case 0x24:
      addr = jt_SysXLOAD;
      break;
    case 0x25:
      addr = jt_QuadPR_Get;
      break;
    case 0x26:
      addr = jt_QuadPR_Set;
      break;
    case 0x27:
      addr = jt_QuadPW_Get;
      break;
    case 0x28:
      addr = jt_QuadPW_Set;
      break;
    case 0x29:
      addr = jt_QuadCLIPBOARD_Get;
      break;
    case 0x2a:
      addr = jt_QuadCLIPBOARD_Set;
      break;
    case 0x2b:
      addr = jt_QuadRL_Get;
      break;
    case 0x2c:
      addr = jt_QuadRL_Set;
      break;
    case 0x2d:
      addr = jt_QuadSF_Get;
      break;
    case 0x2e:
      addr = jt_QuadSF_Set;
      break;
    case 0x2f:
      addr = jt_SysNC;
      break;
    case 0x30:
      addr = jt_SysVR;
      break;
    case 0x31:
      addr = jt_QuadVERSION_Get;
      break;
    case 0x32:
      addr = jt_QuadVERSION_Set;
      break;
    case 0x33:
      addr = jt_SysEDIT;
      break;
    case 0x34:
      addr = jt_SysDUMP;
      break;
    case 0x35:
      addr = jt_SysMAC;
      break;
    default:
      return errNotInThisVersion;
    case 0x37:
      addr = jt_SysDL;
      break;
    case 0x38:
      addr = jt_SysRESET;
      break;
    case 0x39:
      addr = jt_SysSTOP;
      break;
    case 0x3a:
      addr = jt_SysTRACE;
      break;
    case 0x3b:
      addr = jt_SysLOCK;
      break;
    case 0x3c:
      addr = jt_SysHIDE;
      break;
    case 0x3d:
      addr = jt_SysEX;
      break;
    case 0x3e:
      addr = jt_SysNL;
      break;
    case 0x3f:
      addr = jt_SysSVO;
      break;
    case 0x40:
      addr = jt_SysSVC;
      break;
    case 0x41:
      addr = jt_SysSVR;
      break;
    case 0x42:
      addr = jt_SysSVQ;
      break;
    case 0x43:
      addr = jt_QuadPICT_Get;
      break;
    case 0x44:
      addr = jt_QuadPICT_Set;
      break;
    case 0x45:
      addr = jt_QuadPORTS_Get;
      break;
    case 0x46:
      addr = jt_QuadPORTS_Set;
    }
    AVar1 = (*addr)(value);
    _UnloadSeg(addr);
  }
  return AVar1;
}


