/* CODE 18 (the dyadic math kernels: IntFactorial, DyBinomialInt A!B, DyLogarithm A log B,
 * DyMaximum, DyMinimum, DyResidue A|B, DyPower A*B) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 14770 bytes of the segment, 13022 decided by
 * the compiler and identical, 1748 filled in by the linker (679 fields: A5 offsets of
 * gTasks, gCurTask, LMULS, LDIVS, the % routine, _L2X, _X2L, _X2B, GetBit, SetBit and the
 * SANE glue LnX/XpwrI/XpwrY, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE18.c 18
 *
 * Same behaviour as src/CODE18_dymath.c, bugs included. What the exact form showed:
 *  - every kernel is CODE 30's shape, Log and Power too (src/'s 'if (resultType !=
 *    tFloat)' is a one-case switch (resultType) { case 3: ... default: return 12; }
 *    return 0;); char * pointers scaled with * 4 / * 10, 'default: return 12' and
 *    'break' after every inner switch. src/'s "branch island" before ReturnErrNone is
 *    only the break after the left-type switch jumping to the end of the outer one;
 *  - frames: leftP, rightP, dst, leftIndex, rightIndex, dstIndex, count (A6-$10..-$28;
 *    dst and dstIndex double as the result BitMap and bit index), then per kernel:
 *    a, b, ctLong (binomial); rightX, leftX (log, in that order); r, rem (residue, and
 *    also declared, never used, in max and min: their frames are the residue's size);
 *    leftX (power). None is register;
 *  - IntFactorial counts its parameter down itself: product *= n--; (no copy of n);
 *  - the quad-CT bug is the plain assignment ctLong = CurTask.quadCT; (an _X2L of
 *    gTasks[gCurTask].quadCT, so 0); the integer tests are written long side first,
 *      if (b + ctLong < x || b - ctLong > x) return 12;
 *    with x first ('x > b + ctLong', with or without casts) the pointer is loaded before
 *    the sum is computed;
 *  - the binomial is the one expression IntFactorial(b) / (IntFactorial(a) *
 *    IntFactorial(b - a)) with a, b longs (the 32-bit overflow above 12), and the
 *    float!float bug is a second statement after it in that leaf only,
 *      *(long *)dst = *(extended *)leftP + *(extended *)rightP;
 *    (FOADD on a temporary, then _X2L into the result): A+B overwrites A!B;
 *  - log: *(extended *)dst = log(rightX) / log(leftX); src/'s lnLeft and lnRight are
 *    the compiler's temporaries (the right operand, log(leftX), is evaluated first);
 *  - max and min are one conditional expression, L > R ? L : R, with the operands
 *    written again in both arms (so GetBit is called twice); mixed long/extended
 *    operands are converted implicitly;
 *  - residue: '%' on extended values compiles inline to FOREM (_FP68K opword $0C, the
 *    IEEE remainder), no library call; the zero tests are '== 0' on longs and bits
 *    (move.l to D7 / tst.l) and the truth test '!*(extended *)leftP' on floats (_X2B);
 *    with a float result the comparisons are against the constant 0.0 (one 10-byte
 *    literal after the code); the conditions 'r < 0 || r > L' compile to a boolean in
 *    D0 that is tested again, except with a bit left operand, where the second
 *    comparison is written GetBit(...) < r / > r. The boolean bug is
 *      SetBit(dst, dstIndex, GetBit(rightP, rightIndex));
 *    (A is never read);
 *  - power: *(extended *)dst = ipower(x, *(long *)rightP); passes the 32-bit long as it
 *    is: the 16-bit exponent is the XpwrI glue's, not a cast in the source; with a float
 *    left operand there is no leftX copy (ipower/power(*(extended *)leftP, ...)).
 * The declarations below are only what CODE 18 needs, with the binary's offsets
 * (tInt 2, tFloat 3, tBits 13, tPictureBits 14, errDomain 12; quadCT at task +$142).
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
struct TaskRecord {
    char pad0[0x142];
    extended quadCT;                    /* +$142 */
    char pad1[0x19A - 0x14C];
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
#define CurTask (gTasks[gCurTask])
extern long GetBit();
extern void SetBit();
extern long IntFactorial();
extern extended log();
extern extended ipower();
extern extended power();

long IntFactorial(n)
long n;
{
    long product;

    product = 1;
    while (n > 1)
        product *= n--;
    return product;
}

long DyBinomialInt(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long a;
    long b;
    long ctLong;

    ctLong = CurTask.quadCT;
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
                    a = *(long *)leftP;
                    b = *(long *)rightP;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    a = *(long *)leftP;
                    b = *(extended *)rightP;
                    if (b + ctLong < *(extended *)rightP || b - ctLong > *(extended *)rightP)
                        return 12;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    a = *(long *)leftP;
                    b = GetBit(rightP, rightIndex);
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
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
                    a = *(extended *)leftP;
                    if (a + ctLong < *(extended *)leftP || a - ctLong > *(extended *)leftP)
                        return 12;
                    b = *(long *)rightP;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    a = *(extended *)leftP;
                    if (a + ctLong < *(extended *)leftP || a - ctLong > *(extended *)leftP)
                        return 12;
                    b = *(extended *)rightP;
                    if (b + ctLong < *(extended *)rightP || b - ctLong > *(extended *)rightP)
                        return 12;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    *(long *)dst = *(extended *)leftP + *(extended *)rightP;
                    dst += args->dstStep * 4;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    a = *(extended *)leftP;
                    if (a + ctLong < *(extended *)leftP || a - ctLong > *(extended *)leftP)
                        return 12;
                    b = GetBit(rightP, rightIndex);
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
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
                    a = GetBit(leftP, leftIndex);
                    b = *(long *)rightP;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    a = GetBit(leftP, leftIndex);
                    b = *(extended *)rightP;
                    if (b + ctLong < *(extended *)rightP || b - ctLong > *(extended *)rightP)
                        return 12;
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
                }
                break;
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    a = GetBit(leftP, leftIndex);
                    b = GetBit(rightP, rightIndex);
                    *(long *)dst = IntFactorial(b) / (IntFactorial(a) * IntFactorial(b - a));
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
    default:
        return 12;
    }
    return 0;
}

long DyLogarithm(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    extended rightX;
    extended leftX;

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
                    leftX = *(long *)leftP;
                    rightX = *(long *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    leftX = *(long *)leftP;
                    rightX = *(extended *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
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
                    leftX = *(long *)leftP;
                    rightX = GetBit(rightP, rightIndex);
                    *(extended *)dst = log(rightX) / log(leftX);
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
                    leftX = *(extended *)leftP;
                    rightX = *(long *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    leftX = *(extended *)leftP;
                    rightX = *(extended *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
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
                    leftX = *(extended *)leftP;
                    rightX = GetBit(rightP, rightIndex);
                    *(extended *)dst = log(rightX) / log(leftX);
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
                    leftX = GetBit(leftP, leftIndex);
                    rightX = *(long *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    leftX = GetBit(leftP, leftIndex);
                    rightX = *(extended *)rightP;
                    *(extended *)dst = log(rightX) / log(leftX);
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
                    leftX = GetBit(leftP, leftIndex);
                    rightX = GetBit(rightP, rightIndex);
                    *(extended *)dst = log(rightX) / log(leftX);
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

long DyMaximum(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long r;
    extended rem;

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
                    *(long *)dst = *(long *)leftP > *(long *)rightP ? *(long *)leftP : *(long *)rightP;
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
                    *(long *)dst = *(long *)leftP > GetBit(rightP, rightIndex) ? *(long *)leftP : GetBit(rightP, rightIndex);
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
                    *(long *)dst = GetBit(leftP, leftIndex) > *(long *)rightP ? GetBit(leftP, leftIndex) : *(long *)rightP;
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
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
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(long *)leftP > *(extended *)rightP ? *(long *)leftP : *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP > *(long *)rightP ? *(extended *)leftP : *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP > *(extended *)rightP ? *(extended *)leftP : *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP > GetBit(rightP, rightIndex) ? *(extended *)leftP : GetBit(rightP, rightIndex);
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
                    *(extended *)dst = GetBit(leftP, leftIndex) > *(extended *)rightP ? GetBit(leftP, leftIndex) : *(extended *)rightP;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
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
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) > GetBit(rightP, rightIndex) ? GetBit(leftP, leftIndex) : GetBit(rightP, rightIndex));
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

long DyMinimum(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long r;
    extended rem;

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
                    *(long *)dst = *(long *)leftP < *(long *)rightP ? *(long *)leftP : *(long *)rightP;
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
                    *(long *)dst = *(long *)leftP < GetBit(rightP, rightIndex) ? *(long *)leftP : GetBit(rightP, rightIndex);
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
                    *(long *)dst = GetBit(leftP, leftIndex) < *(long *)rightP ? GetBit(leftP, leftIndex) : *(long *)rightP;
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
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
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(long *)leftP < *(extended *)rightP ? *(long *)leftP : *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP < *(long *)rightP ? *(extended *)leftP : *(long *)rightP;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = *(extended *)leftP < *(extended *)rightP ? *(extended *)leftP : *(extended *)rightP;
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
                    *(extended *)dst = *(extended *)leftP < GetBit(rightP, rightIndex) ? *(extended *)leftP : GetBit(rightP, rightIndex);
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
                    *(extended *)dst = GetBit(leftP, leftIndex) < *(extended *)rightP ? GetBit(leftP, leftIndex) : *(extended *)rightP;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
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
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(leftP, leftIndex) < GetBit(rightP, rightIndex) ? GetBit(leftP, leftIndex) : GetBit(rightP, rightIndex));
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

long DyResidue(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    long r;
    extended rem;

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
                    if (*(long *)leftP == 0)
                        r = *(long *)rightP;
                    else
                        r = *(long *)rightP % *(long *)leftP;
                    if (*(long *)leftP > 0) {
                        if (r < 0 || r > *(long *)leftP)
                            r += *(long *)leftP;
                    } else {
                        if (r > 0 || r < *(long *)leftP)
                            r += *(long *)leftP;
                    }
                    *(long *)dst = r;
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
                    if (*(long *)leftP == 0)
                        r = GetBit(rightP, rightIndex);
                    else
                        r = GetBit(rightP, rightIndex) % *(long *)leftP;
                    if (*(long *)leftP > 0) {
                        if (r < 0 || r > *(long *)leftP)
                            r += *(long *)leftP;
                    } else {
                        if (r > 0 || r < *(long *)leftP)
                            r += *(long *)leftP;
                    }
                    *(long *)dst = r;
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
                    if (GetBit(leftP, leftIndex) == 0)
                        r = *(long *)rightP;
                    else
                        r = *(long *)rightP % GetBit(leftP, leftIndex);
                    if (GetBit(leftP, leftIndex) > 0) {
                        if (r < 0 || GetBit(leftP, leftIndex) < r)
                            r += GetBit(leftP, leftIndex);
                    } else {
                        if (r > 0 || GetBit(leftP, leftIndex) > r)
                            r += GetBit(leftP, leftIndex);
                    }
                    *(long *)dst = r;
                    dst += args->dstStep * 4;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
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
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (*(long *)leftP == 0)
                        rem = *(extended *)rightP;
                    else
                        rem = *(extended *)rightP % *(long *)leftP;
                    if (*(long *)leftP > 0.0) {
                        if (rem < 0.0 || rem > *(long *)leftP)
                            rem += *(long *)leftP;
                    } else {
                        if (rem > 0.0 || rem < *(long *)leftP)
                            rem += *(long *)leftP;
                    }
                    *(extended *)dst = rem;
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
                    if (!*(extended *)leftP)
                        rem = *(long *)rightP;
                    else
                        rem = *(long *)rightP % *(extended *)leftP;
                    if (*(extended *)leftP > 0.0) {
                        if (rem < 0.0 || rem > *(extended *)leftP)
                            rem += *(extended *)leftP;
                    } else {
                        if (rem > 0.0 || rem < *(extended *)leftP)
                            rem += *(extended *)leftP;
                    }
                    *(extended *)dst = rem;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    if (!*(extended *)leftP)
                        rem = *(extended *)rightP;
                    else
                        rem = *(extended *)rightP % *(extended *)leftP;
                    if (*(extended *)leftP > 0.0) {
                        if (rem < 0.0 || rem > *(extended *)leftP)
                            rem += *(extended *)leftP;
                    } else {
                        if (rem > 0.0 || rem < *(extended *)leftP)
                            rem += *(extended *)leftP;
                    }
                    *(extended *)dst = rem;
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
                    if (!*(extended *)leftP)
                        rem = GetBit(rightP, rightIndex);
                    else
                        rem = GetBit(rightP, rightIndex) % *(extended *)leftP;
                    if (*(extended *)leftP > 0.0) {
                        if (rem < 0.0 || rem > *(extended *)leftP)
                            rem += *(extended *)leftP;
                    } else {
                        if (rem > 0.0 || rem < *(extended *)leftP)
                            rem += *(extended *)leftP;
                    }
                    *(extended *)dst = rem;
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
                    if (GetBit(leftP, leftIndex) == 0)
                        rem = *(extended *)rightP;
                    else
                        rem = *(extended *)rightP % GetBit(leftP, leftIndex);
                    if (GetBit(leftP, leftIndex) > 0.0) {
                        if (rem < 0.0 || rem > GetBit(leftP, leftIndex))
                            rem += GetBit(leftP, leftIndex);
                    } else {
                        if (rem > 0.0 || rem < GetBit(leftP, leftIndex))
                            rem += GetBit(leftP, leftIndex);
                    }
                    *(extended *)dst = rem;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 10;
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
    case 13:
    case 14:
        dst = args->dst;
        dstIndex = args->dstIndex;
        switch (args->leftType) {
        case 13:
        case 14:
            leftP = args->leftData;
            leftIndex = args->leftIndex;
            switch (args->rightType) {
            case 13:
            case 14:
                rightP = args->rightData;
                rightIndex = args->rightIndex;
                while (count--) {
                    SetBit(dst, dstIndex, GetBit(rightP, rightIndex));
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

long DyPower(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long dstIndex;
    long count;
    extended leftX;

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
                    leftX = *(long *)leftP;
                    *(extended *)dst = ipower(leftX, *(long *)rightP);
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    leftX = *(long *)leftP;
                    *(extended *)dst = power(leftX, *(extended *)rightP);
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
                    *(extended *)dst = ipower(*(extended *)leftP, *(long *)rightP);
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    *(extended *)dst = power(*(extended *)leftP, *(extended *)rightP);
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
                    *(extended *)dst = ipower(*(extended *)leftP, GetBit(rightP, rightIndex));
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
                    leftX = GetBit(leftP, leftIndex);
                    *(extended *)dst = power(leftX, *(extended *)rightP);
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
                    leftX = GetBit(leftP, leftIndex);
                    *(extended *)dst = ipower(leftX, GetBit(rightP, rightIndex));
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
