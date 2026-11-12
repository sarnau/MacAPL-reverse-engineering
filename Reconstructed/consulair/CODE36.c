/* CODE 36 (ScalarKernelLess, the dyadic < kernel) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 2074 bytes of the segment, 1868 decided by
 * the compiler and identical, 206 filled in by the linker (A5 offsets of gTasks/
 * gCurTask and of the calls LMULS/_L2X/GetBit/SetBit/SetWatchCursor, label and
 * branch displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE36.c 36
 *
 * Same behaviour as src/CODE36_less.c, bugs included. What the exact form showed:
 *  - the same template as CODE 30: nested switches, each ending in
 *    'default: return 12', 'break' after each inner switch, byte pointers with the
 *    scaling written out (+ index * 4, * 10); the first 'return 12' (char with a
 *    non-char right operand) holds the one epilogue, the others branch back to it;
 *  - the comparisons with extended arithmetic are one expression each, with quad-CT
 *    added inside it (x + ct < y, x < y + ct): the sum goes to a compiler temporary
 *    at A6-$5E, the converted long to A6-$54 (the 40-byte temporary area below the
 *    locals); the compiler puts the extended operand on the FOCPX destination side
 *    and flips the condition (sgt for <). Those three results are assigned to a long
 *    local first and passed to SetBit in a second statement; the GetBit and integer
 *    comparisons are written straight into the SetBit call;
 *  - the one long local (A6-$2C) is both that comparison result and the word count
 *    of the bitmap fast path;
 *  - the fast-path test is two nested ifs: the size test, then an '&&' chain of the
 *    six index/step tests (Consulair's '&&' gives short branches from test to test,
 *    an outer '&&' would have made the first branch short as well);
 *  - the word count is n = rowBytes; n = n / 2; n = n * bottom; ('/ 2' is asr, '>>'
 *    would be lsr; 'n * bottom' puts bottom in D0 for LMULS); the fast path walks the
 *    three pointer locals themselves (+= 14, then += 2) and ends with 'break', not
 *    'return 0' (same result);
 *  - locals in declaration order from A6-$10: leftP, rightP, dst, leftIndex,
 *    rightIndex, dstIndex, count, n, ct (extended); none is register.
 * The declarations below are only what CODE 36 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tBits 13, tPictureBits 14, errDomain 12).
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

long ScalarKernelLess(args)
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
            SetBit(dst, dstIndex, *(unsigned char *)leftP < *(unsigned char *)rightP);
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP < *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(long *)leftP < *(extended *)rightP + ct;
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
                    SetBit(dst, dstIndex, *(long *)leftP < GetBit(rightP, rightIndex));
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
                    n = *(extended *)leftP + ct < *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(extended *)leftP < *(extended *)rightP + ct;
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
                    SetBit(dst, dstIndex, *(extended *)leftP < GetBit(rightP, rightIndex));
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
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) < *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) < *(extended *)rightP);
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
                        *(short *)dst = ~*(short *)leftP & *(short *)rightP;
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) < GetBit(rightP, rightIndex));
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
