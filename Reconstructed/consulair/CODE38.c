/* CODE 38 (PrimMembership, dyadic epsilon) in the form Consulair Mac C 5.02 compiles
 * into MacAPL's exact bytes: all 2096 bytes of the segment, 1878 decided by the
 * compiler and identical, 218 filled in by the linker (86 fields: jump-table calls,
 * A5 offsets of _L2X/_C2X, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE38.c 38
 *
 * Same behaviour as src/CODE38_membership.c (floats still compared exactly, no quad-CT).
 * What the exact form showed:
 *  - no extended local: the long/char -> extended conversion goes to the compiler's
 *    temporary at A6-$58 (in the fixed 40-byte area), so the float comparisons are one
 *    expression each (*(extended *)leftData == *(long *)rightData), not tmpX = ...;
 *  - every comparison is written left == right; Consulair loads leftData into A0 and
 *    rightData into A1 in that order, then puts the operand that needs widening
 *    (ext.w/ext.l, _L2X, _C2X) in D0/the temporary itself;
 *  - leftData/rightData are char * (signed: tByteBool is ext.w/ext.l, _C2X), stepped by
 *    += 1, 4, 10; tChar compares as unsigned char (cmp.b);
 *  - the inner loops set n = rightCount before *dst = 0;
 *  - case bodies in source order tChar, tInt, tByteBool, tFloat, tNested, default; the
 *    inner switches tInt, tByteBool, tFloat, default (the cmpi.b chain tests 2, 3, 4);
 *    every case ends in break except the defaults (last in each switch: no break);
 *  - tChar is if ((*right)->type != 1) { err = 12; break; } then the loop (no else);
 *  - the end is if (!err) { PopAndDispose(); PopAndDispose(); err = PushValue(result); }
 *    else DisposeValue(result); NewValue's count argument is evaluated before the rank;
 *  - the shape copy is a typed index, (*result)->shape[i] = (*left)->shape[i], with
 *    i < (*left)->rank compared unsigned;
 *  - locals in declaration order from A6-$C: left, right, result, leftData, rightData,
 *    dst, err, i, n, rightCount; none is register (link -$58).
 * The declarations below are only what CODE 38 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tNested 6, errDomain 12,
 * errNotInThisVersion 17).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
extern long PeekValue();
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long PopAndDispose();
extern long PushValue();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimMembership()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    char *leftData;
    char *rightData;
    char *dst;
    long err;
    long i;
    long n;
    long rightCount;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    err = NewValue(&result, 0, 4, (*left)->rank, ValueCount(left));
    if (err)
        return err;
    for (i = 0; i < (*left)->rank; i++)
        (*result)->shape[i] = (*left)->shape[i];
    HLock(left);
    HLock(right);
    HLock(result);
    leftData = VData(*left);
    dst = VData(*result);
    i = ValueCount(result);
    rightCount = ValueCount(right);
    switch ((*left)->type) {
    case 1:
        if ((*right)->type != 1) {
            err = 12;
            break;
        }
        while (i--) {
            rightData = VData(*right);
            n = rightCount;
            *dst = 0;
            while (n--) {
                if (*(unsigned char *)leftData == *(unsigned char *)rightData) {
                    *dst = 1;
                    break;
                }
                rightData += 1;
            }
            dst++;
            leftData += 1;
        }
        break;
    case 2:
        switch ((*right)->type) {
        case 2:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(long *)leftData == *(long *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 4;
                }
                dst++;
                leftData += 4;
            }
            break;
        case 4:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(long *)leftData == *rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 1;
                }
                dst++;
                leftData += 4;
            }
            break;
        case 3:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(long *)leftData == *(extended *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 10;
                }
                dst++;
                leftData += 4;
            }
            break;
        default:
            err = 12;
        }
        break;
    case 4:
        switch ((*right)->type) {
        case 2:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*leftData == *(long *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 4;
                }
                dst++;
                leftData += 1;
            }
            break;
        case 4:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*leftData == *rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 1;
                }
                dst++;
                leftData += 1;
            }
            break;
        case 3:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*leftData == *(extended *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 10;
                }
                dst++;
                leftData += 1;
            }
            break;
        default:
            err = 12;
        }
        break;
    case 3:
        switch ((*right)->type) {
        case 2:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(extended *)leftData == *(long *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 4;
                }
                dst++;
                leftData += 10;
            }
            break;
        case 4:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(extended *)leftData == *rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 1;
                }
                dst++;
                leftData += 10;
            }
            break;
        case 3:
            while (i--) {
                rightData = VData(*right);
                n = rightCount;
                *dst = 0;
                while (n--) {
                    if (*(extended *)leftData == *(extended *)rightData) {
                        *dst = 1;
                        break;
                    }
                    rightData += 10;
                }
                dst++;
                leftData += 10;
            }
            break;
        default:
            err = 12;
        }
        break;
    case 6:
        err = 17;
        break;
    default:
        err = 12;
    }
    HUnlock(left);
    HUnlock(right);
    HUnlock(result);
    if (!err) {
        PopAndDispose();
        PopAndDispose();
        err = PushValue(result);
    } else
        DisposeValue(result);
    return err;
}
