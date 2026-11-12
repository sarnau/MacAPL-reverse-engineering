/* CODE 41 (PrimIndexOf, dyadic iota) in the form Consulair Mac C 5.02 compiles into
 * MacAPL's exact bytes: all 2108 bytes of the segment, 1893 decided by the compiler and
 * identical, 215 filled in by the linker (85 fields: jump-table calls, A5 offsets of
 * gTasks/gCurTask and _L2X/_C2X, label displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE41.c 41
 *
 * Same behaviour as src/CODE41_indexof.c (bugs included: floats compared exactly, the
 * result not disposed on errDomain). What the exact form showed:
 *  - no tmpX local: the 10-byte slot at A6-$5C is the compiler's temporary for the
 *    implicit long/char -> extended conversion (_L2X, _C2X) inside the comparison,
 *    in the fixed area below the locals; mixed comparisons need no cast;
 *  - the operands are always written leftData first: *(long *)leftData == *rightData
 *    and *(long *)leftData == *(extended *)rightData load leftData into A0, rightData
 *    into A1, whichever one is widened (the other order loads them the other way);
 *  - leftData/rightData are char * with the steps written out (+= 4, += 10, ++);
 *    the char compare is a plain (signed) byte compare, cmp.b;
 *  - NewValue's failure is 'if (err) goto done;' (beq over a jmp), done: being the
 *    unlocking at the end, also reached with nothing locked;
 *  - every 'default: err = 12;' has no break (a break there adds a second jmp before
 *    the dispatch); the char case's type error is 'err = 12; break;' inside an if;
 *  - the case bodies are in the source as 1, 2, 4, 3, default (outer) and 2, 4, 3,
 *    default (inner); the dispatch tests 1, 2, 3, 4 / 2, 3, 4;
 *  - *dst++ = i + io; the rank test is rank > 1 (cmpi.b #1, bls);
 *  - one long holds the rank (for NewValue and the shape copy, signed i < io) and then
 *    quad-IO; the shape is copied as typed indexing, (*result)->shape[i];
 *  - locals in declaration order from A6-$C: left, right, result, err, i, leftCount,
 *    count, io, dst, rightData, leftData; none is register (link -$5C).
 * The declarations below are only what CODE 41 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, errRank 8, errDomain 12).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
struct TaskRecord {
    char pad0[0x13E];
    long quadIO;                        /* +$13E */
    char pad1[0x19A - 0x142];
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern long PeekValue();
extern long ValueCount();
extern long NewValue();
extern long PopAndDispose();
extern long PushValue();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimIndexOf()
{
    APLValueHandle left;
    APLValueHandle right;
    APLValueHandle result;
    long err;
    long i;
    long leftCount;
    unsigned long count;
    long io;
    long *dst;
    char *rightData;
    char *leftData;

    err = PeekValue(&left, 0);
    if (err)
        return err;
    err = PeekValue(&right, 1);
    if (err)
        return err;
    if ((*left)->rank > 1)
        return 8;
    result = 0;
    count = ValueCount(right);
    io = (*right)->rank;
    err = NewValue(&result, 0, 2, io, count);
    if (err)
        goto done;
    for (i = 0; i < io; i++)
        (*result)->shape[i] = (*right)->shape[i];
    HLock(left);
    HLock(right);
    HLock(result);
    dst = (long *)VData(*result);
    rightData = VData(*right);
    leftCount = ValueCount(left);
    io = CurTask.quadIO;
    switch ((*right)->type) {
    case 1:
        if ((*left)->type != 1) {
            err = 12;
            break;
        }
        while (count--) {
            leftData = VData(*left);
            for (i = 0; i < leftCount; i++) {
                if (*leftData == *rightData)
                    break;
                leftData++;
            }
            *dst++ = i + io;
            rightData++;
        }
        break;
    case 2:
        switch ((*left)->type) {
        case 2:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(long *)leftData == *(long *)rightData)
                        break;
                    leftData += 4;
                }
                *dst++ = i + io;
                rightData += 4;
            }
            break;
        case 4:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*leftData == *(long *)rightData)
                        break;
                    leftData++;
                }
                *dst++ = i + io;
                rightData += 4;
            }
            break;
        case 3:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(extended *)leftData == *(long *)rightData)
                        break;
                    leftData += 10;
                }
                *dst++ = i + io;
                rightData += 4;
            }
            break;
        default:
            err = 12;
        }
        break;
    case 4:
        switch ((*left)->type) {
        case 2:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(long *)leftData == *rightData)
                        break;
                    leftData += 4;
                }
                *dst++ = i + io;
                rightData++;
            }
            break;
        case 4:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*leftData == *rightData)
                        break;
                    leftData++;
                }
                *dst++ = i + io;
                rightData++;
            }
            break;
        case 3:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(extended *)leftData == *rightData)
                        break;
                    leftData += 10;
                }
                *dst++ = i + io;
                rightData++;
            }
            break;
        default:
            err = 12;
        }
        break;
    case 3:
        switch ((*left)->type) {
        case 2:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(long *)leftData == *(extended *)rightData)
                        break;
                    leftData += 4;
                }
                *dst++ = i + io;
                rightData += 10;
            }
            break;
        case 4:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*leftData == *(extended *)rightData)
                        break;
                    leftData++;
                }
                *dst++ = i + io;
                rightData += 10;
            }
            break;
        case 3:
            while (count--) {
                leftData = VData(*left);
                for (i = 0; i < leftCount; i++) {
                    if (*(extended *)leftData == *(extended *)rightData)
                        break;
                    leftData += 10;
                }
                *dst++ = i + io;
                rightData += 10;
            }
            break;
        default:
            err = 12;
        }
        break;
    default:
        err = 12;
    }
done:
    HUnlock(left);
    HUnlock(right);
    if (result) {
        HUnlock(result);
        if (!err) {
            PopAndDispose();
            PopAndDispose();
            err = PushValue(result);
        }
    }
    return err;
}
