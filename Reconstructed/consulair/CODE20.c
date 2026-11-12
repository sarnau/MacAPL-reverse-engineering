/* CODE 20 (the boolean functions: ScalarAnd, ScalarLessEq, ScalarNand, ScalarNor,
 * ScalarOr, the dyadic kernels, and PrimMonadicNot ~B) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 15296 bytes of the segment, 13574 decided by
 * the compiler and identical, 1722 filled in by the linker (795 fields: A5 offsets of
 * gTasks/gCurTask/gScalarExtent, the calls LMULS/_L2X/_NEGX/GetBit/SetBit/
 * SetWatchCursor/PeekValue/NewValue/ValueCount/ObjToPackedBool/DisposeValue/
 * PopAndDispose/PushValue, label and branch displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE20.c 20
 *
 * Same behaviour as src/CODE20_boolean.c, bugs included. Matched in 5 compiles.
 * What the exact form showed:
 *  - and, nand, nor and or are one function copied four times (src/'s LOGICAL_KERNEL),
 *    on CODE 36's template: switch (resultType) { case 13: case 14: ... default:
 *    return 12; } return 0;, nested switches on the operand types, byte pointers with
 *    the scaling written out, leftP/rightP holding the BitMap pointers too; the first
 *    'return 12' (the int/int domain test) holds the one epilogue;
 *  - their frame, in declaration order from A6-$10: leftP, rightP, dst, leftIndex,
 *    rightIndex, dstIndex, count, leftBool, rightBool, n, ct, oneMinusCT, onePlusCT;
 *    oneMinusCT = 1.0 - ct; onePlusCT = 1.0 + ct; (the 1.0 is the one 10-byte literal
 *    after the code, shared by all six functions);
 *  - an integer operand is tested  if (x != 1 && x != 0) return 12;  a float one with
 *    if (x < ct && x > -ct) b = 0; else if (x < onePlusCT && x > oneMinusCT) b = 1;
 *    else return 12;  (x read through the pointer each time, -ct through _NEGX);
 *  - the result is  n = a && b;  (or ||) then  SetBit(dst, dstIndex, n);  nand and nor
 *    pass !n; the GetBit calls sit inside the && / || expression, so && skips the
 *    right operand's GetBit when the left is 0;
 *  - the bitmap fast path is CODE 36's (two nested ifs, n = rowBytes; n = n / 2;
 *    n = n * bottom;, the pointers walked themselves) with the word expressions a & b,
 *    ~(a & b), ~(a | b), a | b, and for <= ~(a & ~b);
 *  - ScalarLessEq is CODE 36's '<' with '<=' everywhere; the bugs are, exactly:
 *    the char case  SetBit(dst, dstIndex, *(unsigned char *)leftP == *(unsigned char *)rightP);
 *    once, no loop (equality, the first element only), and the float/int case
 *    n = *(extended *)leftP + ct <= *(long *)rightP;  (quad-CT on the left side);
 *  - PrimMonadicNot's frame: value, result, err, count, rank, i, one unused long
 *    (A6-$24), src, dst, ct, x; i doubles as the result type passed to NewValue; the
 *    type switch for it ends in 'default: i = 13;' with no break;
 *  - the error exits are labels inside the last case of the type switch:
 *    default: domainError: DisposeValue(result); conversionFailed: HUnlock(value);
 *    return 12;  (a failed ObjToPackedBool does 'goto conversionFailed', so the new
 *    result is not freed);
 *  - the ~ of a bitmap is  count = rowBytes * bottom; count = count / 4;  (muls.w,
 *    then asr) and  *(long *)dst = ~*(long *)src;  in longs: the short-bitmap bug;
 *  - in ~ a float tests x > 1.0 - ct && x < 1.0 + ct inline (no locals for the
 *    bounds), with ct read in the float case.
 * The declarations below are only what CODE 20 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tPict 12, tBits 13, tPictureBits 14,
 * errDomain 12).
 */
typedef struct Rect {
    short top, left, bottom, right;
} Rect;
typedef struct BitMap {
    char *baseAddr;     /* +$00 */
    short rowBytes;     /* +$04 */
    Rect bounds;        /* +$06 */
} BitMap;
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
struct TaskRecord {
    char pad0[0x142];
    extended quadCT;                    /* +$142 */
    char pad1[0x19A - 0x14C];
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern long GetBit();
extern void SetBit();
extern void SetWatchCursor();
#define CurTask (gTasks[gCurTask])
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long gScalarExtent;
extern long PeekValue();
extern long PushValue();
extern long PopAndDispose();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long ObjToPackedBool();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long ScalarAnd(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long leftBool;
    long rightBool;
    long n;
    extended ct;
    extended oneMinusCT;
    extended onePlusCT;

    ct = CurTask.quadCT;
    oneMinusCT = 1.0 - ct;
    onePlusCT = 1.0 + ct;
    count = args->count;
    switch (args->resultType) {
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = *(long *)leftP && *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = *(long *)leftP && rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    n = *(long *)leftP && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 3:
            leftP = args->leftData + args->leftIndex * 10;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = leftBool && *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = leftBool && rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    n = leftBool && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = GetBit(leftP, leftIndex) && *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = GetBit(leftP, leftIndex) && rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count)
                if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    n = ((BitMap *)leftP)->rowBytes;
                    n = n / 2;
                    n = n * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (n--) {
                        *(short *)dst = *(short *)leftP & *(short *)rightP;
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    n = GetBit(leftP, leftIndex) && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    return 0;
}

long ScalarLessEq(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long n;
    extended ct;

    ct = CurTask.quadCT;
    count = args->count;
    switch (args->resultType) {
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 1:
            leftP = args->leftData + args->leftIndex;
            if (args->rightType != 1)
                return 12;
            rightP = args->rightData + args->rightIndex;
            SetBit(dst, dstIndex, *(unsigned char *)leftP == *(unsigned char *)rightP);
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP <= *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(long *)leftP <= *(extended *)rightP + ct;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP <= GetBit(rightP, rightIndex));
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 3:
            leftP = args->leftData + args->leftIndex * 10;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    n = *(extended *)leftP + ct <= *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(extended *)leftP <= *(extended *)rightP + ct;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, *(extended *)leftP <= GetBit(rightP, rightIndex));
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) <= *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) <= *(extended *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count)
                if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    n = ((BitMap *)leftP)->rowBytes;
                    n = n / 2;
                    n = n * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (n--) {
                        *(short *)dst = ~(*(short *)leftP & ~*(short *)rightP);
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) <= GetBit(rightP, rightIndex));
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    return 0;
}

long ScalarNand(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long leftBool;
    long rightBool;
    long n;
    extended ct;
    extended oneMinusCT;
    extended onePlusCT;

    ct = CurTask.quadCT;
    oneMinusCT = 1.0 - ct;
    onePlusCT = 1.0 + ct;
    count = args->count;
    switch (args->resultType) {
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = *(long *)leftP && *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = *(long *)leftP && rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    n = *(long *)leftP && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 3:
            leftP = args->leftData + args->leftIndex * 10;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = leftBool && *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = leftBool && rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    n = leftBool && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = GetBit(leftP, leftIndex) && *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = GetBit(leftP, leftIndex) && rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count)
                if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    n = ((BitMap *)leftP)->rowBytes;
                    n = n / 2;
                    n = n * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (n--) {
                        *(short *)dst = ~(*(short *)leftP & *(short *)rightP);
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    n = GetBit(leftP, leftIndex) && GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    return 0;
}

long ScalarNor(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long leftBool;
    long rightBool;
    long n;
    extended ct;
    extended oneMinusCT;
    extended onePlusCT;

    ct = CurTask.quadCT;
    oneMinusCT = 1.0 - ct;
    onePlusCT = 1.0 + ct;
    count = args->count;
    switch (args->resultType) {
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = *(long *)leftP || *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = *(long *)leftP || rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    n = *(long *)leftP || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 3:
            leftP = args->leftData + args->leftIndex * 10;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = leftBool || *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = leftBool || rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    n = leftBool || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = GetBit(leftP, leftIndex) || *(long *)rightP;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = GetBit(leftP, leftIndex) || rightBool;
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count)
                if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    n = ((BitMap *)leftP)->rowBytes;
                    n = n / 2;
                    n = n * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (n--) {
                        *(short *)dst = ~(*(short *)leftP | *(short *)rightP);
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    n = GetBit(leftP, leftIndex) || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, !n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    return 0;
}

long ScalarOr(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long leftBool;
    long rightBool;
    long n;
    extended ct;
    extended oneMinusCT;
    extended onePlusCT;

    ct = CurTask.quadCT;
    oneMinusCT = 1.0 - ct;
    onePlusCT = 1.0 + ct;
    count = args->count;
    switch (args->resultType) {
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = *(long *)leftP || *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = *(long *)leftP || rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(long *)leftP != 1 && *(long *)leftP != 0)
                        return 12;
                    n = *(long *)leftP || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 3:
            leftP = args->leftData + args->leftIndex * 10;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = leftBool || *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = leftBool || rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    if (*(extended *)leftP < ct && *(extended *)leftP > -ct)
                        leftBool = 0;
                    else if (*(extended *)leftP < onePlusCT && *(extended *)leftP > oneMinusCT)
                        leftBool = 1;
                    else
                        return 12;
                    n = leftBool || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    if (*(long *)rightP != 1 && *(long *)rightP != 0)
                        return 12;
                    n = GetBit(leftP, leftIndex) || *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(extended *)rightP < ct && *(extended *)rightP > -ct)
                        rightBool = 0;
                    else if (*(extended *)rightP < onePlusCT && *(extended *)rightP > oneMinusCT)
                        rightBool = 1;
                    else
                        return 12;
                    n = GetBit(leftP, leftIndex) || rightBool;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count)
                if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                    && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                    n = ((BitMap *)leftP)->rowBytes;
                    n = n / 2;
                    n = n * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (n--) {
                        *(short *)dst = *(short *)leftP | *(short *)rightP;
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    n = GetBit(leftP, leftIndex) || GetBit(rightP, rightIndex);
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightIndex += args->rightStep;
                }
                break;
            default:
                return 12;
            }
            break;
        default:
            return 12;
        }
        break;
    default:
        return 12;
    }
    return 0;
}

long PrimMonadicNot()
{
    APLValueHandle value;
    APLValueHandle result;
    long err;
    long count;
    long rank;
    long i;
    long unused;
    char *src;
    char *dst;
    extended ct;
    extended x;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    HLock(value);
    count = ValueCount(value);
    rank = (*value)->rank;
    if (rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = (*value)->shape[rank - 1];
    switch ((*value)->type) {
    case 12:
    case 14:
        i = 14;
        break;
    default:
        i = 13;
    }
    err = NewValue(&result, 0, i, rank, count);
    if (err) {
        HUnlock(value);
        return err;
    }
    for (i = 0; i < rank; i++)
        (*result)->shape[i] = (*value)->shape[i];
    HLock(result);
    dst = VData(*result);
    i = 0;
    src = VData(*value);
    switch ((*value)->type) {
    case 2:
        while (count--) {
            if (*(long *)src == 0)
                SetBit(dst, i, 1);
            else if (*(long *)src == 1)
                SetBit(dst, i, 0);
            else
                goto domainError;
            i++;
            src += 4;
        }
        break;
    case 3:
        ct = CurTask.quadCT;
        while (count--) {
            x = *(extended *)src;
            if (x < ct && x > -ct)
                SetBit(dst, i, 1);
            else if (x > 1.0 - ct && x < 1.0 + ct)
                SetBit(dst, i, 0);
            else
                goto domainError;
            i++;
            src += 10;
        }
        break;
    case 4:
        while (count--) {
            if (*src == 0)
                SetBit(dst, i, 1);
            else
                SetBit(dst, i, 0);
            i++;
            src++;
        }
        break;
    case 12:
        err = ObjToPackedBool(&value);
        if (err)
            goto conversionFailed;
        HLock(value);
        src = VData(*value);
        count = ((BitMap *)src)->rowBytes * ((BitMap *)src)->bounds.bottom;
        count = count / 4;
        src += 14;
        dst += 14;
        while (count--) {
            *(long *)dst = ~*(long *)src;
            src += 4;
            dst += 4;
        }
        DisposeValue(value);
        value = 0;
        break;
    case 13:
    case 14:
        count = ((BitMap *)src)->rowBytes * ((BitMap *)src)->bounds.bottom;
        count = count / 4;
        src += 14;
        dst += 14;
        while (count--) {
            *(long *)dst = ~*(long *)src;
            src += 4;
            dst += 4;
        }
        break;
    default:
    domainError:
        DisposeValue(result);
    conversionFailed:
        HUnlock(value);
        return 12;
    }
    if (value)
        HUnlock(value);
    HUnlock(result);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}
