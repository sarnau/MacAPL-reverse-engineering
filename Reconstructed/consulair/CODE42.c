typedef struct APLValue {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long dim[1];               /* +$10 */
} APLValue, **APLValueHandle;
extern char gElemSize[16];
extern long PeekValue();
extern long PopValue();
extern long PushValue();
extern void PopAndDispose();
extern long ObjToByteBool();
extern long ObjToPackedBool();
extern long ObjToPictureBitmap();
extern long ValueCount();
extern long NewValue();
extern void DisposeValue();
extern long GetBit();
extern long SetValueCount();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long PrimReshape()
{
    APLValueHandle shape;
    APLValueHandle data;
    APLValueHandle result;
    APLValueHandle unpacked;
    APLValue *s;
    char *src;
    char *dst;
    unsigned char *shapeCursor;
    long err;
    long rank;
    long shapeType;
    long i;
    long total;
    long n;
    long shapeRank;
    long elemSize;
    long dataType;

    err = PeekValue(&shape, 0L);
    if (err)
        return err;
    err = PeekValue(&data, 1L);
    if (err)
        return err;
    dataType = (*data)->type;
    switch (dataType) {
    case 13:
    case 14:
        err = ObjToByteBool(&data);
        if (err)
            return err;
        PopValue(&shape);
        PopAndDispose();
        PushValue(data);
        PushValue(shape);
        break;
    case 4:
        break;
    default:
        dataType = 0;
    }
    s = *shape;
    shapeRank = s->rank;
    if (shapeRank > 1)
        return 8;
    shapeType = s->type;
    if (shapeType != 2 && shapeType != 3 && shapeType != 4
        && shapeType != 13 && shapeType != 14)
        return 12;
    rank = ValueCount(shape);
    err = NewValue(&result, 0L, (*data)->type, rank, 0L);
    if (err)
        return err;
    shapeCursor = (unsigned char *)VData(s);
    s = *result;
    total = 1;
    switch (shapeType) {
    case 2:
        for (i = 0; i < rank; i++) {
            if (*(long *)shapeCursor < 0) {
                DisposeValue(result);
                return 12;
            }
            total *= s->dim[i] = *(long *)shapeCursor;
            shapeCursor += 4;
        }
        break;
    case 4:
        for (i = 0; i < rank; i++)
            total *= s->dim[i] = *shapeCursor++;
        break;
    case 13:
    case 14:
        for (i = 0; i < rank; i++)
            total *= s->dim[i] = GetBit(shapeCursor, i);
        break;
    case 3:
        DisposeValue(result);
        return 17;
    }
    if (total < 0) {
        DisposeValue(result);
        return 12;
    }
    err = SetValueCount(result, total);
    if (err) {
        DisposeValue(result);
        return err;
    }
    src = VData(*data);
    dst = VData(*result);
    n = ValueCount(data);
    if (n > total)
        n = total;
    elemSize = gElemSize[(*data)->type];
    i = n * elemSize;
    while (total > 0) {
        BlockMove(src, dst, i);
        dst += i;
        total -= n;
    }
    unpacked = result;
    switch (dataType) {
    case 4:
    case 13:
    packed:
        err = ObjToPackedBool(&result);
        if (err)
            return err;
        DisposeValue(unpacked);
        break;
    case 14:
        if ((*result)->rank != 2)
            goto packed;
        err = ObjToPictureBitmap(&result);
        if (err)
            return err;
        DisposeValue(unpacked);
    }
    PopAndDispose();
    PopAndDispose();
    PushValue(result);
    return 0;
}

long PrimShape()
{
    APLValueHandle b;
    APLValueHandle result;
    APLValue *src;
    APLValue *dst;
    long err;
    long rank;
    long i;

    err = PeekValue(&b, 0L);
    if (err)
        return err;
    rank = (*b)->rank;
    err = NewValue(&result, 0L, 2L, 1L, rank);
    if (err)
        return err;
    src = *b;
    dst = *result;
    for (i = 0; i < rank; i++)
        dst->dim[i + 1] = src->dim[i];
    dst->dim[0] = rank;
    PopAndDispose();
    PushValue(result);
    return err;
}
