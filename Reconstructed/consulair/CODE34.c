/* CODE 34 (ScalarKernelGreaterEq, the dyadic >= kernel) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 2082 bytes of the segment, 1876 decided by the
 * compiler and identical, 206 filled in by the linker (77 fields: A5 offsets of gTasks,
 * gCurTask, LMULS, _L2X, GetBit, SetBit, SetWatchCursor, label displacements),
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE34.c 34
 *
 * Same behaviour as src/CODE34_greatereq.c, bugs included. What the exact form showed:
 *  - the quad-CT bug is in the source expression itself: the float/int case is
 *    words = *(extended *)leftP - ct >= *(long *)rightP;  the tolerance subtracted from
 *    the left operand, where the int/float and float/float cases subtract it from the
 *    right: *(long *)leftP >= *(extended *)rightP - ct  (Consulair evaluates the
 *    extended side first and flips the test, hence the 'sls' MacAPL shows there);
 *  - the three quad-CT cases assign the comparison to 'words' and pass that to SetBit
 *    (the -$2C store); every other case puts the comparison in the SetBit call;
 *  - the extended temporaries at A6-$54/-$5E are the compiler's (only ct is declared);
 *    the frame is leftP, rightP, dst, leftIndex, rightIndex, dstIndex, count, words, ct;
 *  - the char case is one SetBit(dst, dstIndex, *leftP == *rightP) (no loop, '==');
 *  - mixed bit operands are written in natural order (GetBit(...) inside the
 *    comparison); bits >= bits is GetBit(leftP,..) >= GetBit(rightP,..) in one expression;
 *  - the bitmap fast path is two nested ifs (size == count, then the && chain; one &&
 *    chain gives a short first branch), halves rowBytes with 'words = words / 2'
 *    (Consulair compiles '>>' on a long to lsr, '/ 2' to asr), multiplies as
 *    words = words * bottom, steps leftP/rightP/dst themselves past the 14-byte BitMap
 *    and 2 bytes a word, and ends in 'break', not 'return'.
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

long ScalarKernelGreaterEq(args)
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
            SetBit(dst, dstIndex, *leftP == *rightP);
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP >= *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = *(long *)leftP >= *(extended *)rightP - ct;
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
                    SetBit(dst, dstIndex, *(long *)leftP >= GetBit(rightP, rightIndex));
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
                    words = *(extended *)leftP - ct >= *(long *)rightP;
                    SetBit(dst, dstIndex, words);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    words = *(extended *)leftP >= *(extended *)rightP - ct;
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
                    SetBit(dst, dstIndex, *(extended *)leftP >= GetBit(rightP, rightIndex));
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
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) >= *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) >= *(extended *)rightP);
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
                        *(short *)dst = ~(~*(short *)leftP & *(short *)rightP);
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) >= GetBit(rightP, rightIndex));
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
