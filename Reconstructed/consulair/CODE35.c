/* CODE 35 (ScalarKernelGreater, the dyadic > kernel) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 2080 bytes of the segment, 1874 decided by the
 * compiler and identical, 206 filled in by the linker (77 fields: A5 offsets of gTasks/
 * gCurTask, the calls of SetBit/GetBit/LMULS/_L2X/SetWatchCursor, label displacements),
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE35.c 35
 *
 * Same behaviour as src/CODE35_greater.c, bugs included (char case compares only the
 * first element and with ==; int>float puts quad-CT on the wrong side; the bitmap fast
 * path checks only the left bitmap's size). What the exact form showed:
 *  - the same template as CODE 30: nested switches with 'default: return 12' and
 *    'break', byte pointers with explicit scaling, locals in declaration order from
 *    A6-$10 (leftP, rightP, dst, leftIndex, rightIndex, dstIndex, count, n, ct), none
 *    register; ct = CurTask.quadCT is read before count;
 *  - there are no tmpX/convX locals: the tolerance arithmetic is written in the
 *    comparison (x > y + ct), and A6-$54/-$5E are the compiler's extended temporaries;
 *    the frame (link -$5E) needs nothing else;
 *  - the three cases with quad-CT assign the comparison to the long n first and pass
 *    n to SetBit (D2 reloaded from A6-$2C); the others pass the comparison inline;
 *    n is the same variable that later counts the bitmap words;
 *  - int>float is written *(long *)leftP > *(extended *)rightP - ct (leftP is loaded
 *    first, the compiler then turns it round into temp < converted left, scs);
 *    bits>float as *(extended *)rightP < GetBit(...), bits>bits as
 *    GetBit(left) > GetBit(right) (right is evaluated and pushed first);
 *  - the fast path is two nested ifs (the size test branches straight to the slow
 *    path; the index/step && chain shares one final branch), it walks the raw words
 *    with leftP/rightP/dst themselves (+= 14 past the BitMap, += 2 per word) and ends
 *    in 'break', not return; the word count is n /= 2 (asr: '>>' gives lsr in
 *    Consulair) and n = n * bottom (the LMULS operand order).
 * The declarations below are only what CODE 35 needs, with the binary's offsets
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
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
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

long ScalarKernelGreater(args)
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
            SetBit(dst, dstIndex, *leftP == *rightP);
            break;
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    SetBit(dst, dstIndex, *(long *)leftP > *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(long *)leftP > *(extended *)rightP - ct;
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
                    SetBit(dst, dstIndex, *(long *)leftP > GetBit(rightP, rightIndex));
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
                    n = *(extended *)leftP - ct > *(long *)rightP;
                    SetBit(dst, dstIndex, n);
                    dstIndex += args->dstStep;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    n = *(extended *)leftP > *(extended *)rightP + ct;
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
                    SetBit(dst, dstIndex, *(extended *)leftP > GetBit(rightP, rightIndex));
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
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) > *(long *)rightP);
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    SetBit(dst, dstIndex, *(extended *)rightP < GetBit(leftP, leftIndex));
                    dstIndex += args->dstStep;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                if (((BitMap *)leftP)->bounds.bottom * ((BitMap *)leftP)->bounds.right == count) {
                    if (leftIndex == 0 && rightIndex == 0 && dstIndex == 0
                        && args->leftStep == 1 && args->rightStep == 1 && args->dstStep == 1) {
                        n = ((BitMap *)leftP)->rowBytes;
                        n /= 2;
                        n = n * ((BitMap *)leftP)->bounds.bottom;
                        leftP += 14;
                        rightP += 14;
                        dst += 14;
                        while (n--) {
                            *(short *)dst = *(short *)leftP & ~*(short *)rightP;
                            leftP += 2;
                            rightP += 2;
                            dst += 2;
                        }
                        break;
                    }
                }
                SetWatchCursor();
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) > GetBit(rightP, rightIndex));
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
