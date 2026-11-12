/* CODE 31 (ScalarKernelMultiply, the dyadic multiply kernel) in the form Consulair Mac C
 * 5.02 compiles into MacAPL's exact bytes: all 2298 bytes of the segment, 2051 decided by
 * the compiler and identical, 247 filled in by the linker (90 fields: A5 offsets of
 * LMULS, _L2X, GetBit, SetWatchCursor, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE31.c 31
 *
 * Same behaviour as src/CODE31_multiply.c, bugs included (the unreachable integer
 * result adds two bits instead of multiplying; the bitmap fast path checks only the left
 * bitmap, reads the never-written dstIndex and ANDs words into a float result).
 * What the exact form showed:
 *  - two extended locals, x (A6-$36) and y (A6-$40), after 'words'; the frame is leftP,
 *    rightP, dst, leftIndex, rightIndex, dstIndex, count, words, x, y. Every int or float
 *    operand pair except those with a bit operand copies one operand into x first:
 *      int*int:     x = *(long *)rightP; y = *(long *)leftP; *dst = y * x;
 *      int*float:   x = *(extended *)rightP; *dst = *(long *)leftP * x;
 *      float*int:   x = *(extended *)leftP;  *dst = x * *(long *)rightP;
 *      float*float: x = *(extended *)rightP; *dst = *(extended *)leftP * x;
 *    (the right operand, except for float*int); the bit cases are one expression with
 *    GetBit inside, the extended temporaries at A6-$5E/-$68 are the compiler's;
 *  - the integer int*bits case is written *(long *)leftP * GetBit(...): with GetBit first
 *    Consulair adds a 'move.l d1,d0' before the store, which bits*int does have;
 *  - bits+bits (int) and bits*bits (float) are GetBit(leftP,..) op GetBit(rightP,..) in
 *    natural order (Consulair calls the right one first);
 *  - the bitmap fast path is CODE 34's, nested ifs, words / 2, words = words * bottom,
 *    with a plain '&' of the two words, ending in 'break';
 *  - integer-result pointers are scaled with * 4 like the others (lsl), and every
 *    switch ends 'default: return 12;' with 'break' after each inner switch.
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
extern long GetBit();
extern void SetWatchCursor();

long ScalarKernelMultiply(args)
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
    extended x;
    extended y;

    count = args->count;
    switch (args->resultType) {
    case 2:
        dst = args->dst + args->dstIndex * 4;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(long *)dst = *(long *)leftP * GetBit(rightP, rightIndex);
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 4;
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
                    *(long *)dst = GetBit(leftP, leftIndex) * *(long *)rightP;
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(long *)dst = GetBit(leftP, leftIndex) + GetBit(rightP, rightIndex);
                    dst += args->dstStep * 4;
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
    case 3:
        dst = args->dst + args->dstIndex * 10;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    x = *(long *)rightP;
                    y = *(long *)leftP;
                    *(extended *)dst = y * x;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    x = *(extended *)rightP;
                    *(extended *)dst = *(long *)leftP * x;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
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
                    x = *(extended *)leftP;
                    *(extended *)dst = x * *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    x = *(extended *)rightP;
                    *(extended *)dst = *(extended *)leftP * x;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP * GetBit(rightP, rightIndex);
                    dst += args->dstStep * 10;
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
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) * *(extended *)rightP;
                    dst += args->dstStep * 10;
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
                        *(short *)dst = *(short *)leftP & *(short *)rightP;
                        leftP += 2;
                        rightP += 2;
                        dst += 2;
                    }
                    break;
                }
                SetWatchCursor();
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) * GetBit(rightP, rightIndex);
                    dst += args->dstStep * 10;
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
