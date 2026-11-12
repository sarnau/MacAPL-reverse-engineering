/* CODE 37 - grade down and grade up.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The two functions are one text with the comparison turned round. Packed
 * bits and the other types give DOMAIN ERROR.
 */
#include "MacAPL.h"

/* grade down B: B a vector; indices of B in descending order, stable. ($250000) */
APLError PrimGradeDown(void)
{
    long outOfOrder, j, tmp, i, count;
    unsigned long elemType;
    APLError err;
    long *idx;
    unsigned char *data;
    APLValueHandle result, value;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    if ((*value)->rank != 1)
        return errRank;
    elemType = (*value)->type;
    count = ValueCount(value);
    if ((err = NewValue(&result, NULL, tInt, 1, count)) != errNone)
        return err;
    VShape(*result)[0] = count;
    HLock((Handle)result);
    HLock((Handle)value);
    data = VData(*value);

    /* the identity permutation 0 .. n-1 */
    idx = VData(*result);
    for (i = 0; i < count; i++)
        *idx++ = i;

    /* Bubble sort of the indices, passes until one makes no swap. The type is
       tested inside the loop, so a vector of fewer than 2 elements of any
       type is graded without a DOMAIN ERROR. */
    count--;
    idx = VData(*result);
    do {
        i = 0;                                  /* swaps in this pass */
        for (j = 0; j < count; j++) {
            outOfOrder = 0;
            switch (elemType) {
            case tChar:
                if (data[idx[j]] < data[idx[j + 1]])
                    outOfOrder++;
                break;
            case tInt:
                if (((long *)data)[idx[j]] < ((long *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case tFloat:
                if (((extended *)data)[idx[j]] < ((extended *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case tByteBool:
                /* compared as signed bytes */
                if (((signed char *)data)[idx[j]] < ((signed char *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            default:
                /* BUG: returns with the argument still locked */
                DisposeValue(result);
                return errDomain;
            }
            if (outOfOrder) {
                i++;
                tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    } while (i != 0);

    /* quad-IO is 0 or 1, so a non-zero origin adds 1 */
    if (CurTask.quadIO) {
        count++;
        idx = VData(*result);
        for (i = 0; i < count; i++)
            (*idx++)++;
    }
    HUnlock((Handle)value);
    HUnlock((Handle)result);
    PopAndDispose();
    return PushValue(result);
}

/* grade up B: B a vector; indices of B in ascending order, stable. ($250360) */
APLError PrimGradeUp(void)
{
    long outOfOrder, j, tmp, i, count;
    unsigned long elemType;
    APLError err;
    long *idx;
    unsigned char *data;
    APLValueHandle result, value;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    if ((*value)->rank != 1)
        return errRank;
    elemType = (*value)->type;
    count = ValueCount(value);
    if ((err = NewValue(&result, NULL, tInt, 1, count)) != errNone)
        return err;
    VShape(*result)[0] = count;
    HLock((Handle)result);
    HLock((Handle)value);
    data = VData(*value);

    /* the identity permutation 0 .. n-1 */
    idx = VData(*result);
    for (i = 0; i < count; i++)
        *idx++ = i;

    /* Bubble sort of the indices, passes until one makes no swap. The type is
       tested inside the loop, so a vector of fewer than 2 elements of any
       type is graded without a DOMAIN ERROR. */
    count--;
    idx = VData(*result);
    do {
        i = 0;                                  /* swaps in this pass */
        for (j = 0; j < count; j++) {
            outOfOrder = 0;
            switch (elemType) {
            case tChar:
                if (data[idx[j]] > data[idx[j + 1]])
                    outOfOrder++;
                break;
            case tInt:
                if (((long *)data)[idx[j]] > ((long *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case tFloat:
                if (((extended *)data)[idx[j]] > ((extended *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case tByteBool:
                /* compared as signed bytes */
                if (((signed char *)data)[idx[j]] > ((signed char *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            default:
                /* BUG: returns with the argument still locked */
                DisposeValue(result);
                return errDomain;
            }
            if (outOfOrder) {
                i++;
                tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    } while (i != 0);

    /* quad-IO is 0 or 1, so a non-zero origin adds 1 */
    if (CurTask.quadIO) {
        count++;
        idx = VData(*result);
        for (i = 0; i < count; i++)
            (*idx++)++;
    }
    HUnlock((Handle)value);
    HUnlock((Handle)result);
    PopAndDispose();
    return PushValue(result);
}
