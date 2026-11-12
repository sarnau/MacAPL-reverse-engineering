/* CODE 32 (ScalarKernelSubtract, the dyadic minus kernel) in the form Consulair Mac C
 * 5.02 compiles into MacAPL's exact bytes: all 2326 bytes of the segment, 2078 decided
 * by the compiler and identical, 248 filled in by the linker (87 fields: A5 offsets of
 * the runtime calls LMULS/_L2X and GetBit, label displacements), consistent with
 * MacAPL's. Matched on the first compile, written after CODE 30.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE32.c 32
 *
 * Same behaviour as src/CODE32_subtract.c, bugs included (the int result is a plain
 * 32-bit sub.l that wraps; int-int into a float result subtracts in 32 bits, then
 * converts). What the exact form showed:
 *  - every one of the 13 loops is the single statement  *(T *)dst = a - b;  with the
 *    operands written in natural order: no leftX/rightX locals. The float copies and
 *    _L2X conversions into A6-$50/-$46 are the compiler's temporaries in the fixed
 *    frame area (link -$50 = the 7 longs + the 40-byte area), and FOSUB works on them;
 *  - long - long into an extended destination is computed as a long and converted
 *    by _L2X straight into *dst (no cast needed); long - extended converts the long
 *    into the temporary first;
 *  - GetBit(leftP, ..) - GetBit(rightP, ..) is one expression: Consulair calls the
 *    right operand first and keeps it on the stack (the "right bit first" of src/);
 *    with one call and one memory operand the call is made first, then the other
 *    operand is loaded (float - bits copies *leftP after GetBit returns);
 *  - the same shape as CODE 30: switch on resultType (2, 3), leftType, rightType, each
 *    case ending in 'break' and each switch in 'default: return 12'; byte pointers
 *    with explicit scaling (* 4 to lsl #2, * 10 to LMULS); locals leftP, rightP, dst,
 *    leftIndex, rightIndex, one never-used long (A6-$24), count; none register.
 * The declarations below are only what CODE 32 needs, with the binary's offsets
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

long ScalarKernelSubtract(args)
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
                    *(long *)dst = *(long *)leftP - *(long *)rightP;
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
                    *(long *)dst = *(long *)leftP - GetBit(rightP, rightIndex);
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
                    *(long *)dst = GetBit(leftP, leftIndex) - *(long *)rightP;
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
                    *(long *)dst = GetBit(leftP, leftIndex) - GetBit(rightP, rightIndex);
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
                    *(extended *)dst = *(long *)leftP - *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(long *)leftP - *(extended *)rightP;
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
                    *(extended *)dst = *(long *)leftP - GetBit(rightP, rightIndex);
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
                    *(extended *)dst = *(extended *)leftP - *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP - *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP - GetBit(rightP, rightIndex);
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
                    *(extended *)dst = GetBit(leftP, leftIndex) - *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = GetBit(leftP, leftIndex) - *(extended *)rightP;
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
                    *(extended *)dst = GetBit(leftP, leftIndex) - GetBit(rightP, rightIndex);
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
