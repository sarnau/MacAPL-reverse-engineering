/* CODE 27 (ScalarKernelAdd, the dyadic plus kernel) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 2316 bytes of the segment, 2068 decided by
 * the compiler and identical, 248 filled in by the linker (87 fields: A5 offsets of
 * LMULS, _L2X and GetBit, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE27.c 27
 *
 * Same behaviour as src/CODE27_add.c (the int+int overflow still wraps; a float
 * result of two ints or bits is the 32-bit sum converted). Matched on the first
 * compile with CODE30.c's form; what the exact form showed:
 *  - every sum is one expression written left operand first, 'left + right'
 *    (src/ writes some as right + left): the compiler loads left before right, and
 *    with a call on one side it calls GetBit first and loads the other operand
 *    into D1; GetBit(leftP, ..) + GetBit(rightP, ..) calls the right one first and
 *    keeps its result on the stack, which is the "right bit first" of src/;
 *  - no extended locals (src/'s leftX/rightX): float + float, float + int and the
 *    others are a single '+' (FADDX through _FP68K on the frame temporaries), and
 *    a long sum assigned to *(extended *)dst is converted by _L2X straight into dst;
 *  - the result switch has case tInt (2) before tFloat (3); the int result handles
 *    only int and bits operands; each inner switch ends 'default: return errDomain'
 *    and a 'break' follows each switch, as in CODE 30;
 *  - byte pointers with explicit scaling (* 4 compiles to lsl, * 10 to LMULS);
 *  - locals from A6-$10 in declaration order: leftP, rightP, dst, leftIndex,
 *    rightIndex, one long never used (A6-$24), count; none is register. The frame
 *    ($50) is these plus the fixed 40-byte temporary area, so no other locals.
 * The declarations below are only what CODE 27 needs, with the binary's offsets
 * (tInt 2, tFloat 3, tBits 13, tPictureBits 14, errDomain 12).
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
extern long GetBit();

long ScalarKernelAdd(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long unused;
    long count;

    count = args->count;
    switch (args->resultType) {

    case 2:
        dst = args->dst + args->dstIndex * 4;
        switch (args->leftType) {
        case 2:
            leftP = args->leftData + args->leftIndex * 4;
            switch (args->rightType) {
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    *(long *)dst = *(long *)leftP + *(long *)rightP;
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(long *)dst = *(long *)leftP + GetBit(rightP, rightIndex);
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
                    *(long *)dst = GetBit(leftP, leftIndex) + *(long *)rightP;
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
                    *(extended *)dst = *(long *)leftP + *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(long *)leftP + *(extended *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    *(extended *)dst = *(long *)leftP + GetBit(rightP, rightIndex);
                    dst += args->dstStep * 10;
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
                    *(extended *)dst = *(extended *)leftP + *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP + *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP + GetBit(rightP, rightIndex);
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
            case 2:
                rightP = args->rightData + args->rightIndex * 4;
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) + *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) + *(extended *)rightP;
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
                    *(extended *)dst = GetBit(leftP, leftIndex) + GetBit(rightP, rightIndex);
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
