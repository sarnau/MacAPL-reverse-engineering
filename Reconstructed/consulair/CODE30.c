/* CODE 30 (ScalarKernelDivide, the dyadic divide kernel) in the form Consulair Mac C
 * 5.02 compiles into MacAPL's exact bytes: all 1440 bytes of the segment, 1273 decided
 * by the compiler and identical, 167 filled in by the linker (A5 offsets of the runtime
 * calls LMULS/LDIVS/_L2X and GetBit, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE30.c 30
 *
 * Same behaviour as src/CODE30_divide.c. How Consulair does floating point: 'extended'
 * is a built-in type (10-byte SANE); a long is converted with a call of the runtime's
 * _L2X (D0 = value, A0 = 10-byte destination), and '/' is FODIV through _FP68K
 * ($A9EB, opword 6) on a temporary in the frame, then copied out with move.l/move.l/
 * move.w; mixed long/extended operands are converted implicitly, no cast needed.
 * What the exact form showed:
 *  - the type test is a switch: switch (resultType) { case tFloat: ... break;
 *    default: return errDomain; } return errNone; (not an if), with the count read
 *    before it; every inner switch ends in 'default: return errDomain' and 'break'
 *    after each switch;
 *  - the pointers are byte pointers (char *, fields and locals) with explicit scaling:
 *    p = data + index * 4 (or * 10), p += step * 10; with typed pointer arithmetic
 *    Consulair loads the base before the index and passes the LMULS operands the
 *    other way round;
 *  - int / int goes through an extended local: x = *(long *)rightP; then
 *    *dst = *(long *)leftP / x; (x is the 10-byte slot at A6-$32; the right operand is
 *    converted first because it is its own statement); the other pairs are one
 *    expression, and bits / bits divides the two GetBit results as longs (LDIVS);
 *  - leftP/rightP hold the BitMap pointers too (no separate leftBits/rightBits), and
 *    no locals hold the bits: GetBit is called inside the expression;
 *  - locals in declaration order from A6-$10: leftP, rightP, dst, leftIndex,
 *    rightIndex, one long never used (A6-$24), count, x; none is register.
 * The declarations below are only what CODE 30 needs, with the binary's offsets
 * (tInt 2, tFloat 3, tBits 13, tPictureBits 14, errDomain 12).
 */
typedef struct ScalarKernelArgs {
    long resultType;    /* +$00 */
    char *dst;          /* +$04 */
    long dstIndex;      /* +$08 */
    long dstStep;       /* +$0C */
    long leftType;      /* +$10 */
    char *leftData;      /* +$14 */
    long leftIndex;     /* +$18 */
    long leftStep;      /* +$1C */
    long rightType;     /* +$20 */
    char *rightData;    /* +$24 */
    long rightIndex;    /* +$28 */
    long rightStep;     /* +$2C */
    long count;         /* +$30 */
} ScalarKernelArgs;
extern long GetBit();

long ScalarKernelDivide(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long unused;
    long count;
    extended x;

    count = args->count;
    switch (args->resultType) {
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
                    *(extended *)dst = *(long *)leftP / x;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(long *)leftP / *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP / *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP / *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP / GetBit(rightP, rightIndex);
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
                    *(extended *)dst = GetBit(leftP, leftIndex) / *(extended *)rightP;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) / GetBit(rightP, rightIndex);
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
