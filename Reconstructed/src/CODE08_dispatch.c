/* CODE 8 - primitive dispatch: the scalar-function kernels and their result
 * types, the monadic and dyadic primitive tables, the operators, and the
 * system-name dispatch.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * Handlers in other segments are called through their jump-table entries and
 * the segment is unloaded right after (UnloadSeg on the same address).
 */
#include "MacAPL.h"

/* Kernel and result type for the scalar dyadic function prim (picture bits
   count as bits); *elemSizeOut = gElemSize[result type]. ($80000) */
APLError SelectScalarKernel(struct ScalarKernelArgs *args, ScalarKernel **kernelOut, long *elemSizeOut, TokenByte prim)
{
    long leftType, rightType;

    leftType = args->leftType;
    if (leftType == tPictureBits)
        leftType = tBits;
    rightType = args->rightType;
    if (rightType == tPictureBits)
        rightType = tBits;

    switch (prim) {
    case '!':                                       /* binomial */
        *kernelOut = DyBinomialInt;
        args->resultType = tInt;
        break;
    case '*':                                       /* power */
        *kernelOut = DyPower;
        args->resultType = tFloat;
        break;
    case '+':
    case '-':
        *kernelOut = prim == '+' ? ScalarKernelAdd : ScalarKernelSubtract;
        if (leftType == tFloat || rightType == tFloat)
            args->resultType = tFloat;
        else
            args->resultType = tInt;
        break;
    case 0xD0:                                      /* times */
        *kernelOut = ScalarKernelMultiply;
        args->resultType = tFloat;
        break;
    case 0xAD:                                      /* divide */
        *kernelOut = ScalarKernelDivide;
        args->resultType = tFloat;
        break;
    case '|':                                       /* residue */
    case 0xA7:                                      /* maximum */
    case 0xB6:                                      /* minimum */
        if (prim == '|')
            *kernelOut = DyResidue;
        else if (prim == 0xA7)
            *kernelOut = DyMaximum;
        else
            *kernelOut = DyMinimum;
        /* bits only when both are bits (picture bits if either is) */
        if ((args->leftType == tPictureBits && rightType == tBits)
            || (args->rightType == tPictureBits && leftType == tBits))
            args->resultType = tPictureBits;
        else if (leftType == tBits && rightType == tBits)
            args->resultType = tBits;
        else if (leftType == tFloat || rightType == tFloat)
            args->resultType = tFloat;
        else
            args->resultType = tInt;
        break;
    case 0xB8:                                      /* logarithm */
        *kernelOut = DyLogarithm;
        args->resultType = tFloat;
        break;
    case 0xBF:                                      /* circle */
        *kernelOut = ScalarKernelCircle;
        args->resultType = tFloat;
        break;
    case '<':
    case '=':
    case '>':
    case 0xA2:                                      /* less or equal */
    case 0xA4:                                      /* greater or equal */
    case 0xA5:                                      /* not equal */
    case 0xBB:                                      /* or */
    case 0xBC:                                      /* and */
    case 0xE1:                                      /* nor */
    case 0xE2:                                      /* nand */
        switch (prim) {
        case '<':  *kernelOut = ScalarKernelLess; break;
        case '=':  *kernelOut = DyEqual; break;
        case '>':  *kernelOut = ScalarKernelGreater; break;
        case 0xA2: *kernelOut = ScalarLessEq; break;
        case 0xA4: *kernelOut = ScalarKernelGreaterEq; break;
        case 0xA5: *kernelOut = DyNotEqual; break;
        case 0xBB: *kernelOut = ScalarOr; break;
        case 0xBC: *kernelOut = ScalarAnd; break;
        case 0xE1: *kernelOut = ScalarNor; break;
        default:   *kernelOut = ScalarNand; break;
        }
        /* a boolean result: picture bits if either operand is */
        if (args->leftType == tPictureBits || args->rightType == tPictureBits)
            args->resultType = tPictureBits;
        else
            args->resultType = tBits;
        break;
    default:
        /* BUG: no kernel for dyadic ? (deal) or ~, which are classed as
           scalar dyadic: SYNTAX ERROR */
        return errSyntax;
    }
    *elemSizeOut = (signed char)gElemSize[args->resultType];
    return errNone;
}

/* Apply the monadic primitive prim to the top value. ($80362) */
APLError CallMonadicPrim(TokenByte prim)
{
    PrimHandler *handler;
    APLError err;

    switch (prim) {
    case '!':  handler = MonFactorial; break;
    case '*':  handler = MonExponential; break;
    case '+':  handler = MonConjugateIdentity; break;
    case ',':  handler = PrimRavel; break;
    case '-':  handler = MonNegate; break;
    case '?':  handler = MonRoll; break;
    case '|':  handler = MonMagnitude; break;
    case '~':  handler = PrimMonadicNot; break;
    case 0xA7: handler = MonCeiling; break;
    case 0xA8: handler = PrimShape; break;          /* rho */
    case 0xAD: handler = MonReciprocal; break;
    case 0xB1: handler = PrimDomino_NA; break;
    case 0xB3: handler = PrimExecute; break;
    case 0xB6: handler = MonFloor; break;
    case 0xB8: handler = MonNaturalLog; break;
    case 0xBF: handler = MonPiTimes; break;
    case 0xD0: handler = MonSignum; break;
    case 0xD3: handler = PrimReverseFirst; break;
    case 0xD4: handler = PrimBranch; break;         /* right arrow */
    case 0xD5: handler = PrimMonadicTranspose; break;
    case 0xD6: handler = PrimMonadicFormat; break;
    case 0xE9: handler = PrimMonadicIota; break;
    case 0xED: handler = PrimGradeDown; break;
    case 0xEE: handler = PrimGradeUp; break;
    case 0xF2: handler = PrimToPicture; break;
    case 0xF7: handler = PrimReverse; break;
    default:
        return errDomain;
    }
    err = (*handler)();
    UnloadSeg((void *)handler);
    return err;
}

/* Apply the dyadic primitive prim to the top two values: a scalar function
   goes to ScalarDyadic, the others by character. ($80520) */
APLError CallDyadicPrim(TokenByte prim)
{
    PrimHandler *handler;
    APLError err;

    if (gCharClass[prim] & ccScalar)
        return ScalarDyadic(prim);
    switch (prim) {
    case ',':  handler = PrimCatenate; break;
    case '/':  handler = PrimCompress; break;
    case ';':  handler = BuildIndexList_Dead; break;    /* unreachable: ';' never gets here */
    case '[':  handler = PrimIndex; break;
    case '\\': handler = PrimExpand; break;
    case 0xA8: handler = PrimReshape; break;        /* rho */
    case 0xAB: handler = PrimMembership; break;     /* epsilon */
    case 0xAC: handler = PrimDyadicDrop; break;
    case 0xB4: handler = PrimDyadicTake; break;
    case 0xBA: handler = PrimDecode_NA; break;
    case 0xD3: handler = PrimDyadicRotateFirst; break;
    case 0xD5: handler = PrimDyadicTranspose; break;
    case 0xE9: handler = PrimIndexOf; break;        /* iota */
    case 0xF6: handler = PrimEncode_NA; break;
    case 0xF7: handler = PrimDyadicRotate; break;
    case 0xF8: handler = PrimCatenateFirst; break;  /* comma-bar */
    default:
        /* BUG: 11 characters classed as dyadic functions have no handler
           ($B1 $BD $C0 $C3 $C5 $C8 $D6 $E4 $E7 $ED $EE, among them first-axis
           compress/expand and dyadic grade): SYNTAX ERROR */
        return errSyntax;
    }
    err = (*handler)();
    UnloadSeg((void *)handler);
    return err;
}

/* L f R for the scalar function prim, L on top of the value stack and R
   below it; the result replaces both. ($80680) */
APLError ScalarDyadic(TokenByte prim)
{
    struct ScalarKernelArgs args;
    APLValueHandle left, right, result, leftOrig, rightOrig;
    APLValue *l, *r, *res;
    ScalarKernel *kernel;
    long elemSize, rank, i;
    APLError err;

    if ((err = PeekValue(&left, 0)) != errNone)
        return err;
    if ((err = PeekValue(&right, 1)) != errNone)
        return err;

    /* BUG: both are locked before the checks, and the DOMAIN, RANK and LENGTH
       returns below leave them locked */
    HLock((Handle)left);
    HLock((Handle)right);
    l = *left;
    r = *right;
    switch (l->type) {
    case tChar:                                     /* characters only with characters */
        if (r->type != tChar)
            return errDomain;
        break;
    case tNested:
    case tFunction:
    case tWorkspace:
        return errDomain;
    }
    rank = l->rank;
    if (rank != 0 && r->rank != 0) {                /* unless one is a scalar: same shape */
        if (r->rank != rank)
            return errRank;
        for (i = 0; i < rank; i++)
            if (VShape(l)[i] != VShape(r)[i])
                return errLength;
    }

    /* the element count, and in gScalarExtent the width (last axis) for a
       packed-bit result */
    args.leftType = l->type;
    args.rightType = r->type;
    if (l->rank == 0) {
        args.count = ValueCount(right);
        args.leftStep = 0;
        args.rightStep = 1;
        rank = r->rank;
        gScalarExtent = rank != 0 ? VShape(*right)[rank - 1] : 1;
    } else if (r->rank == 0) {
        args.count = ValueCount(left);
        args.leftStep = 1;
        args.rightStep = 0;
        rank = l->rank;
        /* BUG: reads R's handle, the scalar, at L's rank: the scalar's own data
           or past it, so array f scalar gets a wrong bit width */
        gScalarExtent = VShape(*right)[rank - 1];
    } else {
        args.count = ValueCount(left);
        args.leftStep = 1;
        args.rightStep = 1;
        rank = l->rank;
        gScalarExtent = VShape(*left)[rank - 1];
    }
    HUnlock((Handle)left);
    HUnlock((Handle)right);

    /* byte booleans and pictures are worked on as packed bits (as copies) */
    leftOrig = left;
    rightOrig = right;
    if (args.leftType == tByteBool || args.leftType == tPict) {
        if ((err = ObjToPackedBool(&left)) != errNone)
            return err;
        args.leftType = tBits;
    }
    if (args.rightType == tByteBool || args.rightType == tPict) {
        if ((err = ObjToPackedBool(&right)) != errNone)
            goto cleanup;
        args.rightType = tBits;
    }
    if ((err = SelectScalarKernel(&args, &kernel, &elemSize, prim)) != errNone)
        goto cleanup;
    if ((err = NewValue(&result, NULL, (APLType)args.resultType, (unsigned char)rank, args.count)) != errNone)
        goto cleanup;

    HLock((Handle)result);
    HLock((Handle)left);
    HLock((Handle)right);
    l = *left;
    r = *right;
    res = *result;
    if (l->rank == 0)
        for (i = 0; i < rank; i++)
            VShape(res)[i] = VShape(r)[i];
    else
        for (i = 0; i < rank; i++)
            VShape(res)[i] = VShape(l)[i];
    args.leftData = VData(l);
    args.rightData = VData(r);
    args.dst = VData(res);
    args.rightIndex = 0;
    args.leftIndex = 0;
    args.dstIndex = 0;
    args.dstStep = 1;
    err = (*kernel)(&args);
    UnloadSeg((void *)kernel);
    HUnlock((Handle)result);
    HUnlock((Handle)left);
    HUnlock((Handle)right);
    if (err != errNone)
        DisposeValue(result);

cleanup:
    if (left != leftOrig)
        DisposeValue(left);
    if (right != rightOrig)
        DisposeValue(right);
    if (err != errNone)
        return err;
    PopAndDispose();
    PopAndDispose();
    return PushValue(result);
}

/* f/B reduce or f\B scan, by the operator character in the current item. ($80B4C) */
APLError CallMonadicOperator(void)
{
    APLError err;

    switch (gCurItem.a) {
    case '/':
        err = OpReduce();
        UnloadSeg((void *)OpReduce);
        break;
    case '\\':
        err = OpScan();
        UnloadSeg((void *)OpScan);
        break;
    default:
        err = errSyntax;
        break;
    }
    return err;
}

/* Outer product (jot as the left operand) or inner product. ($80BA2) */
APLError CallProduct(void)
{
    APLError err;

    switch (gCurItem.a) {
    case '.':
        if ((gCurItem.pos.n & 0xFF) == 0xC6) {      /* pos.op.left = jot */
            err = OpOuterProduct();
            UnloadSeg((void *)OpOuterProduct);
        } else {
            err = OpInnerProduct();
            UnloadSeg((void *)OpInnerProduct);
        }
        break;
    default:
        err = errSyntax;
        break;
    }
    return err;
}

/* Run the handler of a system name: handler[sysId + assign](value), assign 0
   to read (or call a system function), 1 to assign. An ordinary name does
   nothing. ($80C06) */
APLError CallSystemName(APLValueHandle value, long assign)
{
    SysHandler *handler;
    unsigned long id;
    APLError err;

    id = (unsigned short)(*value)->sysId;
    if (id == sidNone)
        return errNone;
    err = errNone;
    switch (id + assign) {
    case sidIO:             handler = QuadIO_Get; break;
    case sidIO_Set:         handler = QuadIO_Set; break;
    case sidTS:             handler = QuadTS_Get; break;
    case sidTS_Set:         handler = QuadTS_Set; break;
    case sidCT:             handler = QuadCT_Get; break;
    case sidCT_Set:         handler = QuadCT_Set; break;
    case sidDM:             handler = QuadDM_Get; break;
    case sidDM_Set:         handler = QuadDM_Set; break;
    case sidPP:             handler = QuadPP_Get; break;
    case sidPP_Set:         handler = QuadPP_Set; break;
    case sidUL:             handler = QuadUL_Get; break;
    case sidUL_Set:         handler = QuadUL_Set; break;
    case sidWA:             handler = QuadWA_Get; break;
    case sidWA_Set:         handler = QuadWA_Set; break;
    case sidSI:             handler = QuadSI_Get; break;
    case sidSI_Set:         handler = QuadSI_Set; break;
    case sidQuad:           handler = QuadQuad_Get; break;
    case sidQuad_Set:       handler = QuadQuad_Set; break;
    case sidQuoteQuad:      handler = QuadQuoteQuad_Get; break;
    case sidQuoteQuad_Set:  handler = QuadQuoteQuad_Set; break;
    case sidALX:            handler = QuadALX_Get; break;
    case sidALX_Set:        handler = QuadALX_Set; break;
    case sidELX:            handler = QuadELX_Get; break;
    case sidELX_Set:        handler = QuadELX_Set; break;
    case sidLX:             handler = QuadLX_Get; break;
    case sidLX_Set:         handler = QuadLX_Set; break;
    case sidEN:             handler = QuadEN_Get; break;
    case sidEN_Set:         handler = QuadEN_Set; break;
    case sidUnnamed1D:      handler = QuadUnnamed1D_Get; break;
    case sidUnnamed1D_Set:  handler = QuadUnnamed1D_Set; break;
    case sidCR:             handler = SysCR; break;
    case sidFX:             handler = SysFX; break;
    case sidLC:             handler = QuadLC_Get; break;
    case sidLC_Set:         handler = QuadLC_Set; break;
    case sidLOAD:           handler = SysLOAD; break;
    case sidXLOAD:          handler = SysXLOAD; break;
    case sidPR:             handler = QuadPR_Get; break;
    case sidPR_Set:         handler = QuadPR_Set; break;
    case sidPW:             handler = QuadPW_Get; break;
    case sidPW_Set:         handler = QuadPW_Set; break;
    case sidCLIPBOARD:      handler = QuadCLIPBOARD_Get; break;
    case sidCLIPBOARD_Set:  handler = QuadCLIPBOARD_Set; break;
    case sidRL:             handler = QuadRL_Get; break;
    case sidRL_Set:         handler = QuadRL_Set; break;
    case sidSF:             handler = QuadSF_Get; break;
    case sidSF_Set:         handler = QuadSF_Set; break;
    case sidNC:             handler = SysNC; break;
    case sidVR:             handler = SysVR; break;
    case sidVERSION:        handler = QuadVERSION_Get; break;
    case sidVERSION_Set:    handler = QuadVERSION_Set; break;
    case sidEDIT:           handler = SysEDIT; break;
    case sidDUMP:           handler = SysDUMP; break;
    case sidMAC:            handler = SysMAC; break;
    case sidDL:             handler = SysDL; break;
    case sidRESET:          handler = SysRESET; break;
    case sidSTOP:           handler = SysSTOP; break;
    case sidTRACE:          handler = SysTRACE; break;
    case sidLOCK:           handler = SysLOCK; break;
    case sidHIDE:           handler = SysHIDE; break;
    case sidEX:             handler = SysEX; break;
    case sidNL:             handler = SysNL; break;
    case sidSVO:            handler = SysSVO; break;
    case sidSVC:            handler = SysSVC; break;
    case sidSVR:            handler = SysSVR; break;
    case sidSVQ:            handler = SysSVQ; break;
    case sidPICT:           handler = QuadPICT_Get; break;
    case sidPICT_Set:       handler = QuadPICT_Set; break;
    case sidPORTS:          handler = QuadPORTS_Get; break;
    case sidPORTS_Set:      handler = QuadPORTS_Set; break;
    default:                /* sidMAC_Set ($36), or outside 1..$46 */
        return errNotInThisVersion;
    }
    err = (*handler)(value);
    UnloadSeg((void *)handler);
    return err;
}
