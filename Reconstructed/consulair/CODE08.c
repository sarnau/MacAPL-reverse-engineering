/* CODE 8 (SelectScalarKernel, CallMonadicPrim, CallDyadicPrim, ScalarDyadic,
 * CallMonadicOperator, CallProduct, CallSystemName) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 3904 bytes of the segment, 2859 decided by
 * the compiler and identical, 1045 filled in by the linker (371 fields: jump-table
 * addresses of the kernels and handlers, A5 offsets of gCurItem, gScalarExtent,
 * gElemSize and gCharClass, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE08.c 8
 *
 * Same behaviour as src/CODE08_dispatch.c, bugs included. What the exact form showed:
 *  - the case bodies sit in the source order, not in character order: the dispatch
 *    (a subtract chain, or for CallSystemName a jump table over 1..$46) is sorted by
 *    value, the bodies follow the order written here; CallSystemName's are in id
 *    order with sidMAC_Set ($36) falling to the default, which is last;
 *  - SelectScalarKernel has no ternary and no nested switch: '+' and '-', '|' / max /
 *    min, and the ten comparisons are separate cases that set *kernelOut and
 *    'goto' a label in front of the shared result-type code inside the last case of
 *    each group (the jmp's); the picture-bits test is (a && b) || (c && d);
 *  - a 'return' as the last statement of a switch's last case still gets a jmp to
 *    the end of the switch; adding 'break' adds a second one. The defaults that
 *    return (6, 12, 17) and ScalarDyadic's 'case 6: case 8: case 9: return 12;' have no
 *    break, and neither have the 'err = 6;' defaults of the operator dispatchers;
 *  - the handler of CallMonadicPrim, CallDyadicPrim and CallSystemName is a register
 *    variable (A4): Consulair calls a register function pointer by pushing A4 and
 *    reading the pushed copy back (movea.l -$3c(a6),a0 / move.l -$3c(a6),-(sp) just
 *    below the frame), which the disassembly makes look like an uninitialised local;
 *    it is correct code. A4 is also saved around every call (move.l a4,-(sp));
 *  - ScalarDyadic: err doubles as the counter of the shape-copy loops, and i (the
 *    shape-check counter) is the elemSize argument of SelectScalarKernel; three unused
 *    longs lie between i and kernel (A6-$70..-$78); in the array-array branch
 *    rightStep is set before leftStep; zero tests are '!x' / 'if (err)', every call
 *    result is err = f(); if (err) ...; the later error exits are 'goto cleanup';
 *  - CallSystemName has an unused long before id (A6-$14); id is read from an
 *    unsigned short sysId; gElemSize is read as signed char (ext.w/ext.l).
 * The declarations below are only what CODE 8 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tPict 12, tBits 13, tPictureBits 14;
 * errSyntax 6, errRank 8, errLength 9, errDomain 12, errNotInThisVersion 17).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; unsigned short sysId;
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
extern char gElemSize[16];
extern unsigned short gCharClass[256];

extern long ScalarKernelAdd(), ScalarKernelSubtract(), ScalarKernelMultiply();
extern long ScalarKernelDivide(), DyPower(), DyResidue(), DyMaximum(), DyMinimum();
extern long DyLogarithm(), DyBinomialInt(), ScalarKernelCircle(), DyEqual();
extern long DyNotEqual(), ScalarKernelLess(), ScalarLessEq(), ScalarKernelGreater();
extern long ScalarKernelGreaterEq(), ScalarOr(), ScalarAnd(), ScalarNor(), ScalarNand();

extern long MonFactorial(), MonExponential(), MonConjugateIdentity(), PrimRavel();
extern long MonNegate(), MonRoll(), MonMagnitude(), PrimMonadicNot(), MonCeiling();
extern long PrimShape(), MonReciprocal(), PrimDomino_NA(), PrimExecute(), MonFloor();
extern long MonNaturalLog(), MonPiTimes(), MonSignum(), PrimReverseFirst();
extern long PrimBranch(), PrimMonadicTranspose(), PrimMonadicFormat();
extern long PrimMonadicIota(), PrimGradeDown(), PrimGradeUp(), PrimToPicture();
extern long PrimReverse();

extern long PrimCatenate(), PrimCompress(), BuildIndexList_Dead(), PrimIndex();
extern long PrimExpand(), PrimReshape(), PrimMembership(), PrimDyadicDrop();
extern long PrimDyadicTake(), PrimDecode_NA(), PrimDyadicRotateFirst();
extern long PrimDyadicTranspose(), PrimIndexOf(), PrimEncode_NA();
extern long PrimDyadicRotate(), PrimCatenateFirst();

extern long PeekValue(), ValueCount(), ObjToPackedBool(), NewValue();
extern long DisposeValue(), PopAndDispose(), PushValue();
extern long OpReduce(), OpScan(), OpOuterProduct(), OpInnerProduct();

extern long QuadIO_Get(), QuadIO_Set(), QuadTS_Get(), QuadTS_Set();
extern long QuadCT_Get(), QuadCT_Set(), QuadDM_Get(), QuadDM_Set();
extern long QuadPP_Get(), QuadPP_Set(), QuadUL_Get(), QuadUL_Set();
extern long QuadWA_Get(), QuadWA_Set(), QuadSI_Get(), QuadSI_Set();
extern long QuadQuad_Get(), QuadQuad_Set(), QuadQuoteQuad_Get(), QuadQuoteQuad_Set();
extern long QuadALX_Get(), QuadALX_Set(), QuadELX_Get(), QuadELX_Set();
extern long QuadLX_Get(), QuadLX_Set(), QuadEN_Get(), QuadEN_Set();
extern long QuadUnnamed1D_Get(), QuadUnnamed1D_Set(), SysCR(), SysFX();
extern long QuadLC_Get(), QuadLC_Set(), SysLOAD(), SysXLOAD();
extern long QuadPR_Get(), QuadPR_Set(), QuadPW_Get(), QuadPW_Set();
extern long QuadCLIPBOARD_Get(), QuadCLIPBOARD_Set(), QuadRL_Get(), QuadRL_Set();
extern long QuadSF_Get(), QuadSF_Set(), SysNC(), SysVR();
extern long QuadVERSION_Get(), QuadVERSION_Set(), SysEDIT(), SysDUMP(), SysMAC();
extern long SysDL(), SysRESET(), SysSTOP(), SysTRACE(), SysLOCK(), SysHIDE();
extern long SysEX(), SysNL(), SysSVO(), SysSVC(), SysSVR(), SysSVQ();
extern long QuadPICT_Get(), QuadPICT_Set(), QuadPORTS_Get(), QuadPORTS_Set();

long ScalarDyadic();

#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long SelectScalarKernel(args, kernelOut, elemSizeOut, prim)
ScalarKernelArgs *args;
long (**kernelOut)();
long *elemSizeOut;
unsigned char prim;
{
    long leftType;
    long rightType;

    leftType = args->leftType;
    if (leftType == 14)
        leftType = 13;
    rightType = args->rightType;
    if (rightType == 14)
        rightType = 13;
    switch (prim) {
    case '+':
        *kernelOut = ScalarKernelAdd;
        goto addSub;
    case '-':
        *kernelOut = ScalarKernelSubtract;
    addSub:
        if (leftType == 3 || rightType == 3)
            args->resultType = 3;
        else
            args->resultType = 2;
        break;
    case 0xD0:
        *kernelOut = ScalarKernelMultiply;
        args->resultType = 3;
        break;
    case 0xAD:
        *kernelOut = ScalarKernelDivide;
        args->resultType = 3;
        break;
    case '*':
        *kernelOut = DyPower;
        args->resultType = 3;
        break;
    case '|':
        *kernelOut = DyResidue;
        goto minMax;
    case 0xA7:
        *kernelOut = DyMaximum;
        goto minMax;
    case 0xB6:
        *kernelOut = DyMinimum;
    minMax:
        if ((args->leftType == 14 && rightType == 13)
            || (args->rightType == 14 && leftType == 13))
            args->resultType = 14;
        else if (leftType == 13 && rightType == 13)
            args->resultType = 13;
        else if (leftType == 3 || rightType == 3)
            args->resultType = 3;
        else
            args->resultType = 2;
        break;
    case 0xB8:
        *kernelOut = DyLogarithm;
        args->resultType = 3;
        break;
    case '!':
        *kernelOut = DyBinomialInt;
        args->resultType = 2;
        break;
    case 0xBF:
        *kernelOut = ScalarKernelCircle;
        args->resultType = 3;
        break;
    case '=':
        *kernelOut = DyEqual;
        goto compare;
    case 0xA5:
        *kernelOut = DyNotEqual;
        goto compare;
    case '<':
        *kernelOut = ScalarKernelLess;
        goto compare;
    case 0xA2:
        *kernelOut = ScalarLessEq;
        goto compare;
    case '>':
        *kernelOut = ScalarKernelGreater;
        goto compare;
    case 0xA4:
        *kernelOut = ScalarKernelGreaterEq;
        goto compare;
    case 0xBB:
        *kernelOut = ScalarOr;
        goto compare;
    case 0xBC:
        *kernelOut = ScalarAnd;
        goto compare;
    case 0xE1:
        *kernelOut = ScalarNor;
        goto compare;
    case 0xE2:
        *kernelOut = ScalarNand;
    compare:
        if (args->leftType == 14 || args->rightType == 14)
            args->resultType = 14;
        else
            args->resultType = 13;
        break;
    default:
        return 6;
    }
    *elemSizeOut = gElemSize[args->resultType];
    return 0;
}

long CallMonadicPrim(prim)
unsigned char prim;
{
    register long (*handler)();
    long err;

    switch (prim) {
    case 0xD4: handler = PrimBranch; break;
    case '-':  handler = MonNegate; break;
    case 0xBF: handler = MonPiTimes; break;
    case '!':  handler = MonFactorial; break;
    case '*':  handler = MonExponential; break;
    case '+':  handler = MonConjugateIdentity; break;
    case ',':  handler = PrimRavel; break;
    case '?':  handler = MonRoll; break;
    case '|':  handler = MonMagnitude; break;
    case '~':  handler = PrimMonadicNot; break;
    case 0xA7: handler = MonCeiling; break;
    case 0xA8: handler = PrimShape; break;
    case 0xAD: handler = MonReciprocal; break;
    case 0xB1: handler = PrimDomino_NA; break;
    case 0xB3: handler = PrimExecute; break;
    case 0xB6: handler = MonFloor; break;
    case 0xB8: handler = MonNaturalLog; break;
    case 0xD0: handler = MonSignum; break;
    case 0xD5: handler = PrimMonadicTranspose; break;
    case 0xD6: handler = PrimMonadicFormat; break;
    case 0xE9: handler = PrimMonadicIota; break;
    case 0xED: handler = PrimGradeDown; break;
    case 0xEE: handler = PrimGradeUp; break;
    case 0xF7: handler = PrimReverse; break;
    case 0xD3: handler = PrimReverseFirst; break;
    case 0xF2: handler = PrimToPicture; break;
    default:
        return 12;
    }
    err = (*handler)();
    UnloadSeg(handler);
    return err;
}

long CallDyadicPrim(prim)
unsigned char prim;
{
    register long (*handler)();
    long err;

    if (gCharClass[prim] & 0x40)
        return ScalarDyadic(prim);
    switch (prim) {
    case '/':  handler = PrimCompress; break;
    case '\\': handler = PrimExpand; break;
    case ',':  handler = PrimCatenate; break;
    case 0xF8: handler = PrimCatenateFirst; break;
    case 0xA8: handler = PrimReshape; break;
    case 0xAB: handler = PrimMembership; break;
    case 0xB4: handler = PrimDyadicTake; break;
    case 0xBA: handler = PrimDecode_NA; break;
    case 0xD5: handler = PrimDyadicTranspose; break;
    case 0xAC: handler = PrimDyadicDrop; break;
    case 0xE9: handler = PrimIndexOf; break;
    case 0xF6: handler = PrimEncode_NA; break;
    case 0xF7: handler = PrimDyadicRotate; break;
    case 0xD3: handler = PrimDyadicRotateFirst; break;
    case '[':  handler = PrimIndex; break;
    case ';':  handler = BuildIndexList_Dead; break;
    default:
        return 6;
    }
    err = (*handler)();
    UnloadSeg(handler);
    return err;
}

long ScalarDyadic(prim)
unsigned char prim;
{
    ScalarKernelArgs args;
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    APLValueHandle leftOrig;
    APLValueHandle rightOrig;
    APLValue *l;
    APLValue *r;
    APLValue *res;
    long err;
    long rank;
    long i;
    long unused1;
    long unused2;
    long unused3;
    long (*kernel)();

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    HLock(left);
    HLock(right);
    l = *left;
    r = *right;
    switch (l->type) {
    case 1:
        if (r->type != 1)
            return 12;
        break;
    case 6:
    case 8:
    case 9:
        return 12;
    }
    rank = l->rank;
    if (rank && r->rank) {
        if (r->rank != rank)
            return 8;
        for (i = 0; i < rank; i++)
            if (l->shape[i] != r->shape[i])
                return 9;
    }
    args.leftType = l->type;
    args.rightType = r->type;
    if (!l->rank) {
        args.count = ValueCount(right);
        args.leftStep = 0;
        args.rightStep = 1;
        rank = r->rank;
        gScalarExtent = rank ? (*right)->shape[rank - 1] : 1;
    } else if (!r->rank) {
        args.count = ValueCount(left);
        args.leftStep = 1;
        args.rightStep = 0;
        rank = l->rank;
        gScalarExtent = (*right)->shape[rank - 1];
    } else {
        args.count = ValueCount(left);
        args.rightStep = 1;
        args.leftStep = 1;
        rank = l->rank;
        gScalarExtent = (*left)->shape[rank - 1];
    }
    HUnlock(left);
    HUnlock(right);
    leftOrig = left;
    rightOrig = right;
    if (args.leftType == 4 || args.leftType == 12) {
        err = ObjToPackedBool(&left);
        if (err)
            return err;
        args.leftType = 13;
    }
    if (args.rightType == 4 || args.rightType == 12) {
        err = ObjToPackedBool(&right);
        if (err)
            goto cleanup;
        args.rightType = 13;
    }
    err = SelectScalarKernel(&args, &kernel, &i, prim);
    if (err)
        goto cleanup;
    err = NewValue(&result, 0, args.resultType, rank, args.count);
    if (err)
        goto cleanup;
    HLock(result);
    HLock(left);
    HLock(right);
    l = *left;
    r = *right;
    res = *result;
    if (!l->rank)
        for (err = 0; err < rank; err++)
            res->shape[err] = r->shape[err];
    else
        for (err = 0; err < rank; err++)
            res->shape[err] = l->shape[err];
    args.leftData = VData(l);
    args.rightData = VData(r);
    args.dst = VData(res);
    args.rightIndex = 0;
    args.leftIndex = 0;
    args.dstIndex = 0;
    args.dstStep = 1;
    err = (*kernel)(&args);
    UnloadSeg(kernel);
    HUnlock(result);
    HUnlock(left);
    HUnlock(right);
    if (err)
        DisposeValue(result);
cleanup:
    if (left != leftOrig)
        DisposeValue(left);
    if (right != rightOrig)
        DisposeValue(right);
    if (err)
        return err;
    PopAndDispose();
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long CallMonadicOperator()
{
    long err;

    switch (gCurItem.a) {
    case '/':
        err = OpReduce();
        UnloadSeg(OpReduce);
        break;
    case '\\':
        err = OpScan();
        UnloadSeg(OpScan);
        break;
    default:
        err = 6;
    }
    return err;
}

long CallProduct()
{
    long err;

    switch (gCurItem.a) {
    case '.':
        if ((gCurItem.pos & 0xFF) == 0xC6) {
            err = OpOuterProduct();
            UnloadSeg(OpOuterProduct);
        } else {
            err = OpInnerProduct();
            UnloadSeg(OpInnerProduct);
        }
        break;
    default:
        err = 6;
    }
    return err;
}

long CallSystemName(value, assign)
APLValueHandle value;
long assign;
{
    register long (*handler)();
    long unused;
    unsigned long id;
    long err;

    id = (*value)->sysId;
    if (!id)
        return 0;
    err = 0;
    switch (id + assign) {
    case 1:  handler = QuadIO_Get; break;
    case 2:  handler = QuadIO_Set; break;
    case 3:  handler = QuadTS_Get; break;
    case 4:  handler = QuadTS_Set; break;
    case 5:  handler = QuadCT_Get; break;
    case 6:  handler = QuadCT_Set; break;
    case 7:  handler = QuadDM_Get; break;
    case 8:  handler = QuadDM_Set; break;
    case 9:  handler = QuadPP_Get; break;
    case 10: handler = QuadPP_Set; break;
    case 11: handler = QuadUL_Get; break;
    case 12: handler = QuadUL_Set; break;
    case 13: handler = QuadWA_Get; break;
    case 14: handler = QuadWA_Set; break;
    case 15: handler = QuadSI_Get; break;
    case 16: handler = QuadSI_Set; break;
    case 17: handler = QuadQuad_Get; break;
    case 18: handler = QuadQuad_Set; break;
    case 19: handler = QuadQuoteQuad_Get; break;
    case 20: handler = QuadQuoteQuad_Set; break;
    case 21: handler = QuadALX_Get; break;
    case 22: handler = QuadALX_Set; break;
    case 23: handler = QuadELX_Get; break;
    case 24: handler = QuadELX_Set; break;
    case 25: handler = QuadLX_Get; break;
    case 26: handler = QuadLX_Set; break;
    case 27: handler = QuadEN_Get; break;
    case 28: handler = QuadEN_Set; break;
    case 29: handler = QuadUnnamed1D_Get; break;
    case 30: handler = QuadUnnamed1D_Set; break;
    case 31: handler = SysCR; break;
    case 32: handler = SysFX; break;
    case 33: handler = QuadLC_Get; break;
    case 34: handler = QuadLC_Set; break;
    case 35: handler = SysLOAD; break;
    case 36: handler = SysXLOAD; break;
    case 37: handler = QuadPR_Get; break;
    case 38: handler = QuadPR_Set; break;
    case 39: handler = QuadPW_Get; break;
    case 40: handler = QuadPW_Set; break;
    case 41: handler = QuadCLIPBOARD_Get; break;
    case 42: handler = QuadCLIPBOARD_Set; break;
    case 43: handler = QuadRL_Get; break;
    case 44: handler = QuadRL_Set; break;
    case 45: handler = QuadSF_Get; break;
    case 46: handler = QuadSF_Set; break;
    case 47: handler = SysNC; break;
    case 48: handler = SysVR; break;
    case 49: handler = QuadVERSION_Get; break;
    case 50: handler = QuadVERSION_Set; break;
    case 51: handler = SysEDIT; break;
    case 52: handler = SysDUMP; break;
    case 53: handler = SysMAC; break;
    case 55: handler = SysDL; break;
    case 56: handler = SysRESET; break;
    case 57: handler = SysSTOP; break;
    case 58: handler = SysTRACE; break;
    case 59: handler = SysLOCK; break;
    case 60: handler = SysHIDE; break;
    case 61: handler = SysEX; break;
    case 62: handler = SysNL; break;
    case 63: handler = SysSVO; break;
    case 64: handler = SysSVC; break;
    case 65: handler = SysSVR; break;
    case 66: handler = SysSVQ; break;
    case 67: handler = QuadPICT_Get; break;
    case 68: handler = QuadPICT_Set; break;
    case 69: handler = QuadPORTS_Get; break;
    case 70: handler = QuadPORTS_Set; break;
    default:
        return 17;
    }
    err = (*handler)(value);
    UnloadSeg(handler);
    return err;
}
