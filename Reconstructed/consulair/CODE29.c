/* CODE 29 (ScalarKernelCircle, the dyadic kernel for A○B, and CircleFunctionEval, the
 * circle functions) in the form Consulair Mac C 5.02 compiles into MacAPL's exact bytes:
 * all 5096 bytes of the segment, 4567 decided by the compiler and identical, 529 filled
 * in by the linker (189 fields: A5 offsets of LMULS, _L2X, _X2L, _NEGX, GetBit and the
 * SANE library glue ScalbX/AbsX/Ln1X/SqrtX/XpwrI/AtanX/SinX/CosX/TanX/Exp1X/ExpX/InfX/
 * CopySignX, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE29.c 29
 *
 * Same behaviour as src/CODE29_circle.c, bugs included (copysign's result discarded for
 * ¯7 ¯5 5 7; asin wrong for |x| >= 0.5; _X2L rounding of a float selector).
 * What the exact form showed:
 *  - the kernel is CODE 30's shape: switch (resultType) { case 3: ... default: return 12; }
 *    return 0;, char * pointers scaled with * 4 / * 10, 'default: return 12' and 'break'
 *    after every inner switch; frame leftP, rightP, dst, leftIndex, rightIndex, one long
 *    never used (A6-$24), count, selector, err, rightX; the call result is tested in a
 *    second statement (err = ...; if (err) return err;), and the conversions are plain
 *    assignments (selector = *(extended *)leftP is the _X2L, rightX = *(long *)rightP
 *    the _L2X, no casts);
 *  - a function with an extended parameter takes ALL its arguments on the stack (the
 *    kernel pushes rightX, selector, dst and pops 18 bytes), and its frame saves only A6;
 *    the SANE routines are likewise called with stack arguments and a result address,
 *    except scalb(-33, 1), whose two ints go in D0/D1;
 *  - CircleFunctionEval has only TWO locals, tiny (A6-$12) and t (A6-$1C): src/'s acc,
 *    u and k (A6-$44/-$3A/-$30) are the compiler's temporaries in the 40-byte area, so
 *    every case is one expression per statement, e.g.
 *      ¯7: t = log1(2 * t / (1 - t)) * 0.5;
 *      ¯6: *result = log1(sqrt(t - 1) * (sqrt(t - 1) + sqrt(t + 1)));
 *      ¯5: t = log1(t / (1 / t + sqrt(1 / ipower(t, 2) + 1)) + t);
 *       6: t = exp(fabs(x)); *result = 0.5 * t + 0.25 / (0.5 * t);
 *       7: t = exp1(t * -2); t = -t / (2 + t);
 *    (an operand containing a call is evaluated before the other one);
 *  - the asin bug is the single source expression
 *      t = atan(x / sqrt((1 - t) * 2 - (1 - ipower(t, 2))));
 *    i.e. 2(1-t) - (1-t^2) = (1-t)^2, as src/ and ANALYSIS.md describe;
 *  - the tests are written 't >= tiny' / 't >= 0.5' (FOCPX then blt over the body);
 *    '!(t < tiny)', src/'s spelling, compiles to scs/neg/ext/tst/bne instead;
 *  - copysign(x, t); is a statement of its own whose value is discarded (it is not an
 *    assignment that lost its left side in the reconstruction);
 *  - 0.5 and 0.25 are 10-byte literals after the code; 1, 2 and -2 are ints converted
 *    with _L2X at each use.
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
extern long CircleFunctionEval();
extern extended scalb();
extern extended fabs();
extern extended log1();
extern extended copysign();
extern extended sqrt();
extern extended ipower();
extern extended atan();
extern extended sin();
extern extended cos();
extern extended tan();
extern extended exp1();
extern extended exp();
extern extended inf();

long ScalarKernelCircle(args)
ScalarKernelArgs *args;
{
    char *leftP;
    char *rightP;
    char *dst;
    long leftIndex;
    long rightIndex;
    long unused;
    long count;
    long selector;
    long err;
    extended rightX;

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
                    selector = *(long *)leftP;
                    rightX = *(long *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 4;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    selector = *(long *)leftP;
                    rightX = *(extended *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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
                    selector = *(long *)leftP;
                    rightX = GetBit(rightP, rightIndex);
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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
                    selector = *(extended *)leftP;
                    rightX = *(long *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
                    dst += args->dstStep * 10;
                    leftP += args->leftStep * 10;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    selector = *(extended *)leftP;
                    rightX = *(extended *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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
                    selector = *(extended *)leftP;
                    rightX = GetBit(rightP, rightIndex);
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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
                    selector = GetBit(leftP, leftIndex);
                    rightX = *(long *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
                    dst += args->dstStep * 10;
                    leftIndex += args->leftStep;
                    rightP += args->rightStep * 4;
                }
                break;
            case 3:
                rightP = args->rightData + args->rightIndex * 10;
                while (count--) {
                    selector = GetBit(leftP, leftIndex);
                    rightX = *(extended *)rightP;
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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
                    selector = GetBit(leftP, leftIndex);
                    rightX = GetBit(rightP, rightIndex);
                    err = CircleFunctionEval(dst, selector, rightX);
                    if (err)
                        return err;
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

long CircleFunctionEval(result, selector, x)
extended *result;
long selector;
extended x;
{
    extended tiny;
    extended t;

    tiny = scalb(-33, 1);
    switch (selector) {
    case -7:
        t = fabs(x);
        if (t >= tiny)
            t = log1(2 * t / (1 - t)) * 0.5;
        copysign(x, t);
        *result = t;
        break;
    case -6:
        t = fabs(x);
        *result = log1(sqrt(t - 1) * (sqrt(t - 1) + sqrt(t + 1)));
        break;
    case -5:
        t = fabs(x);
        if (t >= tiny)
            t = log1(t / (1 / t + sqrt(1 / ipower(t, 2) + 1)) + t);
        copysign(x, t);
        *result = t;
        break;
    case -4:
        *result = sqrt(ipower(x, 2) - 1);
        break;
    case -3:
        *result = atan(x);
        break;
    case -2:
        t = x;
        *result = atan(sqrt((1 - t) / (1 + t))) * 2;
        break;
    case -1:
        t = fabs(x);
        if (t >= 0.5)
            t = atan(x / sqrt((1 - t) * 2 - (1 - ipower(t, 2))));
        else if (t >= tiny)
            t = atan(x / sqrt(1 - ipower(t, 2)));
        else
            t = x;
        *result = t;
        break;
    case 0:
        *result = sqrt(1 - ipower(x, 2));
        break;
    case 1:
        *result = sin(x);
        break;
    case 2:
        *result = cos(x);
        break;
    case 3:
        *result = tan(x);
        break;
    case 4:
        *result = sqrt(ipower(x, 2) + 1);
        break;
    case 5:
        t = fabs(x);
        if (t >= tiny) {
            t = exp1(t);
            if (t != inf())
                t = (t / (1 + t) + t) * 0.5;
        }
        copysign(x, t);
        *result = t;
        break;
    case 6:
        t = exp(fabs(x));
        *result = 0.5 * t + 0.25 / (0.5 * t);
        break;
    case 7:
        t = fabs(x);
        if (t >= tiny) {
            t = exp1(t * -2);
            t = -t / (2 + t);
        }
        copysign(x, t);
        *result = t;
        break;
    default:
        return 12;
    }
    return 0;
}
