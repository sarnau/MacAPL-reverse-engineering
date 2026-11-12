/* CODE 33 (DyEqual and DyNotEqual, the dyadic = and != kernels) in the form Consulair
 * Mac C 5.02 compiles into MacAPL's exact bytes: all 4698 bytes of the segment, 4252
 * decided by the compiler and identical, 446 filled in by the linker (174 fields: A5
 * offsets of gTasks, gCurTask, LMULS, _L2X, fabs, GetBit, SetBit, SetWatchCursor, label
 * displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE33.c 33
 *
 * Same behaviour as src/CODE33_equal.c, bugs included. What the exact form showed:
 *  - the same template as CODES 34-36 (nested switches, 'default: return 12', byte
 *    pointers with the scaling written out, same frame: leftP, rightP, dst, leftIndex,
 *    rightIndex, dstIndex, count, words, ct; the extended temporaries are the
 *    compiler's); DyNotEqual is DyEqual's text with '==' turned into '!=' and the
 *    quad-CT results passed as '!words';
 *  - the quad-CT tests are two statements each, the second an '&&' on the variable:
 *      words = x < y + ct;  words = words && x > y - ct;     (int = float)
 *      words = x + ct < y;  words = words && x - ct > y;     (float = int)
 *    ('move.l words,d7; beq' is the '&&' testing the variable; '(words = a) && b'
 *    gives 'tst.l d0'). The float = int bug is in the source itself: the tolerance is
 *    added on the wrong side (x + ct < y and x - ct > y can't both hold), so a float
 *    never equals an int on its right;
 *  - float = float is  words = fabs(x - y) < ct;  in one expression: the absolute,
 *    strict tolerance bug is the source's '<' against ct itself. fabs is a C call
 *    (A5+$F2) taking the extended by value on the stack and returning it through a
 *    pushed result address;
 *  - the char case is a loop with '*leftP == *rightP' in both functions: the
 *    DyNotEqual char case was not edited ('seq' there is the source's '==');
 *  - float/int with bits compare exactly ('==' against GetBit(...), no ct); the order
 *    of GetBit and the other operand doesn't change the code, written as in CODE 34;
 *  - bits = bits calls the right GetBit first: Consulair evaluates the right operand
 *    of GetBit(leftP, ..) == GetBit(rightP, ..) first; the fast path is
 *    ~(*(short *)leftP ^ *(short *)rightP) (without the '~' in DyNotEqual).
 * The declarations below are only what CODE 33 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tBits 13, tPictureBits 14, errDomain 12).
 */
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
typedef struct Rect {
    short top, left, bottom, right;
} Rect;
typedef struct BitMap {
    char *baseAddr;     /* +$00 */
    short rowBytes;     /* +$04 */
    Rect bounds;        /* +$06 */
} BitMap;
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
extern extended fabs();

long DyEqual(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long words;
    extended ct;

    ct = gTasks[gCurTask].quadCT;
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
            while (count--) {
                SetBit(dst, dstIndex, *leftP == *rightP);
                dstIndex += args->dstStep;
                leftP += args->leftStep;
                rightP += args->rightStep;
            }
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP == *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = *(long *)leftP < *(extended *)rightP + ct;
                    words = words && *(long *)leftP > *(extended *)rightP - ct;
                    SetBit(dst, dstIndex, words);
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
                    SetBit(dst, dstIndex, GetBit(rightP, rightIndex) == *(long *)leftP);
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
                    words = *(extended *)leftP + ct < *(long *)rightP;
                    words = words && *(extended *)leftP - ct > *(long *)rightP;
                    SetBit(dst, dstIndex, words);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = fabs(*(extended *)leftP - *(extended *)rightP) < ct;
                    SetBit(dst, dstIndex, words);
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
                    SetBit(dst, dstIndex, *(extended *)leftP == GetBit(rightP, rightIndex));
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
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) == *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, *(extended *)rightP == GetBit(leftP, leftIndex));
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
                    words = ((BitMap *)leftP)->rowBytes;
                    words = words / 2;
                    words = words * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (words--) {
                        *(short *)dst = ~(*(short *)leftP ^ *(short *)rightP);
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) == GetBit(rightP, rightIndex));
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

long DyNotEqual(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long words;
    extended ct;

    ct = gTasks[gCurTask].quadCT;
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
            while (count--) {
                SetBit(dst, dstIndex, *leftP == *rightP);
                dstIndex += args->dstStep;
                leftP += args->leftStep;
                rightP += args->rightStep;
            }
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP != *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = *(long *)leftP < *(extended *)rightP + ct;
                    words = words && *(long *)leftP > *(extended *)rightP - ct;
                    SetBit(dst, dstIndex, !words);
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
                    SetBit(dst, dstIndex, GetBit(rightP, rightIndex) != *(long *)leftP);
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
                    words = *(extended *)leftP + ct < *(long *)rightP;
                    words = words && *(extended *)leftP - ct > *(long *)rightP;
                    SetBit(dst, dstIndex, !words);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = fabs(*(extended *)leftP - *(extended *)rightP) < ct;
                    SetBit(dst, dstIndex, !words);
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
                    SetBit(dst, dstIndex, *(extended *)leftP != GetBit(rightP, rightIndex));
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
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) != *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, *(extended *)rightP != GetBit(leftP, leftIndex));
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
                    words = ((BitMap *)leftP)->rowBytes;
                    words = words / 2;
                    words = words * ((BitMap *)leftP)->bounds.bottom;
                    leftP += 14;
                    rightP += 14;
                    dst += 14;
                    while (words--) {
                        *(short *)dst = *(short *)leftP ^ *(short *)rightP;
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) != GetBit(rightP, rightIndex));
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
