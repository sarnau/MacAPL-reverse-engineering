/* CODE 29 header placeholder */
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
