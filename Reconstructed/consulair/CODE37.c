/* CODE 37 (PrimGradeDown and PrimGradeUp, grade down and grade up) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 1728 bytes of the
 * segment, 1588 decided by the compiler and identical, 140 filled in by the linker
 * (56 fields: jump-table calls, A5 offsets of gTasks/gCurTask and LMULS, label
 * displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE37.c 37
 *
 * Same behaviour as src/CODE37_grade.c. What the exact form showed:
 *  - the error tests are two statements, err = PeekValue(&value, 0); if (err) return err;
 *    (move.l d0,err then move.l err,d7 to test); if ((err = ...) != 0) compiles to a
 *    tst.l d0 instead; the end is err = PushValue(result); return err;
 *  - the case bodies of the type switch are in the source as tInt, tByteBool, tFloat,
 *    tChar, default (the dispatch tests 1, 2, 3, 4; the bodies are in another order);
 *  - data is a plain (signed) char *: the tByteBool compare is data[idx[j]] (signed,
 *    bge), and only tChar casts it, ((unsigned char *)data)[...] (bcc); the other two
 *    are typed indexing, ((long *)data)[idx[j]] and ((extended *)data)[idx[j]] (LMULS
 *    by 10, then FOCPX through _FP68K; '<' tests carry, '>' gives ble);
 *  - i is both the identity loop counter and the swap count of a pass (as in src/);
 *  - locals in declaration order from A6-$C: value, result, data, idx, err, i, count,
 *    elemType, tmp, j, outOfOrder; none is register (link -$5C: 44 bytes of locals
 *    after the fixed 48-byte area).
 * The declarations below are only what CODE 37 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, errRank 8, errDomain 12).
 */
typedef char **Handle;
typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long len;                  /* +$10 */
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
extern long DisposeValue();
extern long PopAndDispose();
extern long PushValue();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimGradeDown()
{
    APLValueHandle value;
    APLValueHandle result;
    char *data;
    long *idx;
    long err;
    long i;
    long count;
    unsigned long elemType;
    long tmp;
    long j;
    long outOfOrder;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    if ((*value)->rank != 1)
        return 8;
    elemType = (*value)->type;
    count = ValueCount(value);
    err = NewValue(&result, 0, 2, 1, count);
    if (err)
        return err;
    (*result)->len = count;
    HLock(result);
    HLock(value);
    data = VData(*value);
    idx = (long *)VData(*result);
    for (i = 0; i < count; i++)
        *idx++ = i;
    count--;
    idx = (long *)VData(*result);
    do {
        i = 0;
        for (j = 0; j < count; j++) {
            outOfOrder = 0;
            switch (elemType) {
            case 2:
                if (((long *)data)[idx[j]] < ((long *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case 4:
                if (data[idx[j]] < data[idx[j + 1]])
                    outOfOrder++;
                break;
            case 3:
                if (((extended *)data)[idx[j]] < ((extended *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case 1:
                if (((unsigned char *)data)[idx[j]] < ((unsigned char *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            default:
                DisposeValue(result);
                return 12;
            }
            if (outOfOrder) {
                i++;
                tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    } while (i);
    if (CurTask.quadIO) {
        count++;
        idx = (long *)VData(*result);
        for (i = 0; i < count; i++)
            (*idx++)++;
    }
    HUnlock(value);
    HUnlock(result);
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long PrimGradeUp()
{
    APLValueHandle value;
    APLValueHandle result;
    char *data;
    long *idx;
    long err;
    long i;
    long count;
    unsigned long elemType;
    long tmp;
    long j;
    long outOfOrder;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    if ((*value)->rank != 1)
        return 8;
    elemType = (*value)->type;
    count = ValueCount(value);
    err = NewValue(&result, 0, 2, 1, count);
    if (err)
        return err;
    (*result)->len = count;
    HLock(result);
    HLock(value);
    data = VData(*value);
    idx = (long *)VData(*result);
    for (i = 0; i < count; i++)
        *idx++ = i;
    count--;
    idx = (long *)VData(*result);
    do {
        i = 0;
        for (j = 0; j < count; j++) {
            outOfOrder = 0;
            switch (elemType) {
            case 2:
                if (((long *)data)[idx[j]] > ((long *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case 4:
                if (data[idx[j]] > data[idx[j + 1]])
                    outOfOrder++;
                break;
            case 3:
                if (((extended *)data)[idx[j]] > ((extended *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            case 1:
                if (((unsigned char *)data)[idx[j]] > ((unsigned char *)data)[idx[j + 1]])
                    outOfOrder++;
                break;
            default:
                DisposeValue(result);
                return 12;
            }
            if (outOfOrder) {
                i++;
                tmp = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = tmp;
            }
        }
    } while (i);
    if (CurTask.quadIO) {
        count++;
        idx = (long *)VData(*result);
        for (i = 0; i < count; i++)
            (*idx++)++;
    }
    HUnlock(value);
    HUnlock(result);
    PopAndDispose();
    err = PushValue(result);
    return err;
}
