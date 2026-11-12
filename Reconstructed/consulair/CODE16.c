/* CODE 16 (value copies and type conversions: ObjDeepCopy, ObjCopyIntoVar, the ObjTo...
 * conversions and the ...InPlace ones, TextToCharMatrix, IsValidAPLName; the line
 * tokenizer TokenizeLine and the numeric literal parser ParseNumericLiteral) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 9004 bytes of the segment
 * (24 functions, then the string and extended literals), 8102 decided by the compiler and
 * identical, 902 filled in by the linker (376 fields: jump-table calls, A5 offsets of
 * gTasks, gCurTask, gKeyMap, gCharClass, gScalarExtent, gTmpValue and the runtime/SANE
 * glue LMULS/_L2X/_X2L/_X2C/_C2X/_NEGX/_SETBITS/RintX/TruncX/Dec2X, label displacements),
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE16.c 16
 *
 * Same behaviour as src/CODE16_convert.c, bugs included (the uninitialised err of an
 * empty nested copy, the loose float tests, the stack-argument SetBit call with an
 * extended bit, the doubled-quote strings, the 24-bit string handles, the dead GrafPort,
 * ResErr tests, the stack BitMap copy), with one exception, see the first point.
 * What the exact form showed:
 *  - ObjToInteger's range bound is the 10-byte literal $401D FFFFFFF0 00000000 =
 *    2147483640.0, not src/'s kMaxLong 2147483647.0 (a literal after the code, not a
 *    static: written x > 2147483640.0 || x < -2147483640.0, the negation by _NEGX); so
 *    floats in (2147483640, 2147483647] are a DOMAIN ERROR in MacAPL, unlike src/;
 *  - the literals after the code are the strings "&", "@", "%", "\307" (each once), then
 *    the extended 1.0, 2147483640.0 and 0.0, in that order;
 *  - the float tests are written 'rounded != tint(x + tolerance)' and
 *    'r < 0.0 || r > 1.0 || r != tint(x + tolerance)' with SANE.H's rint/tint (RintX/
 *    TruncX), tolerance = 1.0 - gTasks[gCurTask].quadCT;
 *  - ObjToByteBool and ObjToPackedBool test an integer element with a switch on an
 *    assignment, switch (i = *(long *)srcData) { case 0: case 1: ...; break; default:
 *    ... return 12; }: the loop index i doubles as the element (src/'s elem); case
 *    bodies are in the order 13/14, 2, 3, 6, default (ObjToByteBool) and 2, 4, 3, 12,
 *    default (ObjToPackedBool); ObjToFloatInPlace's are 3, 2, 13/14 falling into 4,
 *    and its default ends in 'break'; ObjToInteger's tFloat case leaves through
 *    'goto domain' to the default's label;
 *  - ObjCopyIntoVar's six saved flags are a local struct of 1-bit fields set and put
 *    back by bit-field assignments (btst/sne/neg, _SETBITS), declared first: locals keep,
 *    sysId, name, an unused long, size, d;
 *  - TokenizeLine has two register variables, text (A4) and p (A3), hence the
 *    movem A3/A4 around every call and HLock/HUnlock(text) reading the pushed copy at
 *    A6-$70; p is set by p = (unsigned char *)*text + 0x10 + (unsigned char)(rank << 2)
 *    (the cast on the base, not on the VData sum); the label scan and the main scan are
 *    label loops (labelLoop:, scan:, append:, number:, notLabel:, finish:, fail:), each
 *    token kind an 'if' ending in 'goto scan', the name, number, string and comment
 *    scans for (;;) loops; the scalar-or-vector argument is n == 1 ? 0 : 1, and its
 *    frame has unused slots (a long after tokens, one after err, a char after ch, a
 *    long after constant);
 *  - ParseNumericLiteral's NewValue gets 'count > 1 ? 1 : 0' (a plain comparison
 *    compiles to sgt/neg); its locals from A6-$14: result, ints, err, i, count,
 *    tokenLen, intVal, x, buf[30], ch, cur, dst, end, dec, validPrefix, parseIndex,
 *    isFloat, inBlank; str2dec, CtoPStr and StringToNum are C calls (D0...),
 *    dec2num returns its extended through a pushed address;
 *  - products: SetHandleSize(text, width * rows + 0x18) and dst = src + rows * width + 4
 *    (Consulair puts the right factor in D0); the in-place growths are written
 *    newSize += count * 4 - count, 10 * count - count, 10 * count - count * 4, and
 *    rank * 4 + 16 + count * 4 (byte arithmetic, widened with andi.l #$FF); typed
 *    pointers (dst += count - 1, *dst-- = *src--) in the ...InPlace conversions, char *
 *    with explicit scaling in the ObjTo... ones;
 *  - TextToCharMatrix's back scan is while (*src != '\r') { if (src < data) break; ...};
 *    ObjToPackedBool's baseAddr is (Ptr)bitmap + 14 and its mask Lo3Bytes & (long)bitmap;
 *  - ObjToChar and the six other stubs have three locals, the third unused.
 * The declarations below are only what CODE 16 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tTokens 5, tNested 6, tPict 12, tBits 13,
 * tPictureBits 14; errWSFull 3, errLabel 5, errSyntax 6, errRank 8, errDomain 12,
 * errNotInThisVersion 17, errIllegalChar 22); ResErr ($A60) and Lo3Bytes ($31A) are
 * low-memory globals.
 */
typedef char *Ptr;
typedef char **Handle;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct BitMap { char *baseAddr; short rowBytes; Rect bounds; } BitMap;
typedef struct GrafPort {
    short device;
    BitMap portBits;                    /* +$02 */
    Rect portRect;                      /* +$10 */
    Handle visRgn;                      /* +$18 */
    Handle clipRgn;                     /* +$1C */
    char rest[108 - 32];
} GrafPort;
typedef struct Picture {
    short picSize;
    Rect picFrame;                      /* +$02 */
} Picture, *PicPtr, **PicHandle;
typedef struct decimal {
    char sign, unused;
    short exp;
    struct { unsigned char length, text[20], unused; } sig;
} decimal;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned hasChildren : 1;
    unsigned locked : 1;                /* bit 5 */
    unsigned hidden : 1;
    unsigned system : 1;
    unsigned fnResult : 1;
    unsigned fnRightArg : 1;
    unsigned fnLeftArg : 1;
    char **name; unsigned char type; unsigned char rank; short sysId;
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
struct TaskRecord {
    char pad0[0x142];
    extended quadCT;                    /* +$142 */
    char pad1[0x19A - 0x14C];
};
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern unsigned char gKeyMap[256];
extern unsigned short gCharClass[256];
extern long gScalarExtent;
extern APLValueHandle gTmpValue;
extern long ValueCount();
extern long NewValue();
extern long DisposeValue();
extern long AppendData();
extern long SetValueCount();
extern long PopValue();
extern long PushValue();
extern long ElementPtr();
extern long GetBit();
extern void SetBit();
extern void SetWatchCursor();
extern void CtoPStr();
extern void StringToNum();
extern void str2dec();
extern extended dec2num();
extern extended rint();
extern extended tint();
extern long ObjDeepCopy();
extern long ObjToByteBool();
extern long IntToFloatInPlace();
extern long ByteBoolToFloatInPlace();
extern long ParseNumericLiteral();
extern long ObjToPackedBool();
#define ResErr (*(short *)0xA60)
#define Lo3Bytes (*(long *)0x31A)
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long ObjDeepCopy(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValueHandle elem;
    APLValue *obj;
    long err;
    long unused;
    long count;
    APLValueHandle *elems;

    h = *value;
    if ((*h)->temporary)
        return 0;
    HLock(h);
    obj = *h;
    elem = (APLValueHandle)NewHandle(obj->size);
    if (!elem) {
        HUnlock(h);
        return 3;
    }
    HLock(elem);
    BlockMove(obj, *elem, obj->size);
    *value = elem;
    HUnlock(h);
    h = elem;
    obj = *h;
    obj->name = 0;
    obj->temporary = 1;
    switch (obj->type) {
    case 6:
        count = ValueCount(h);
        elems = (APLValueHandle *)VData(obj);
        while (count--) {
            elem = *elems;
            err = ObjDeepCopy(&elem);
            (*elem)->temporary = 0;
            if (err)
                break;
            *elems = elem;
            elems++;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        err = 17;
        break;
    default:
        err = 0;
    }
    HUnlock(h);
    return err;
}

long ObjCopyIntoVar(src, dst)
APLValueHandle src;
APLValueHandle dst;
{
    struct {
        unsigned temporary : 1;
        unsigned fnResult : 1;
        unsigned fnLeftArg : 1;
        unsigned fnRightArg : 1;
        unsigned hidden : 1;
        unsigned locked : 1;
    } keep;
    short sysId;
    char **name;
    long unused;
    long size;
    APLValue *d;

    size = (*src)->size;
    if (dst) {
        SetHandleSize(dst, size);
        d = *dst;
    } else {
        dst = (APLValueHandle)NewHandle(size);
        d = *dst;
        d->name = 0;
        d->temporary = 1;
        d->fnResult = 0;
        d->fnRightArg = 0;
        d->fnLeftArg = 0;
    }
    name = d->name;
    sysId = d->sysId;
    keep.fnResult = d->fnResult;
    keep.fnLeftArg = d->fnLeftArg;
    keep.fnRightArg = d->fnRightArg;
    keep.temporary = d->temporary;
    keep.hidden = d->hidden;
    keep.locked = d->locked;
    HLock(dst);
    HLock(src);
    BlockMove(*src, d, size);
    HUnlock(src);
    HUnlock(dst);
    d->name = name;
    d->sysId = sysId;
    d->fnResult = keep.fnResult;
    d->fnLeftArg = keep.fnLeftArg;
    d->fnRightArg = keep.fnRightArg;
    d->temporary = keep.temporary;
    d->hidden = keep.hidden;
    d->locked = keep.locked;
    gTmpValue = dst;
    return 0;
}

long ObjToChar(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 1)
        return 0;
    return 17;
}

long ObjToInteger(value)
APLValueHandle *value;
{
    APLValueHandle src;
    APLValueHandle result;
    APLValue *s;
    long err;
    unsigned long count;
    unsigned long i;
    char *srcData;
    char *dst;
    extended tolerance;
    extended rounded;
    extended x;

    src = *value;
    if ((*src)->type == 2)
        return 0;
    HLock(src);
    s = *src;
    count = ValueCount(src);
    srcData = VData(s);
    err = NewValue(&result, 0, 2, s->rank, count);
    if (err) {
        HUnlock(src);
        return err;
    }
    (*result)->temporary = 1;
    for (i = 0; i < s->rank; i++)
        (*result)->shape[i] = s->shape[i];
    HLock(result);
    dst = VData(*result);
    switch (s->type) {
    case 3:
        tolerance = 1.0 - gTasks[gCurTask].quadCT;
        while (count--) {
            x = *(extended *)srcData;
            if (x > 2147483640.0 || x < -2147483640.0)
                goto domain;
            rounded = rint(x);
            if (rounded != tint(x + tolerance))
                goto domain;
            *(long *)dst = rounded;
            srcData += 10;
            dst += 4;
        }
        break;
    case 4:
        while (count--) {
            *(long *)dst = *srcData;
            srcData++;
            dst += 4;
        }
        break;
    case 13:
    case 14:
        SetWatchCursor();
        i = 0;
        while (count--) {
            *(long *)dst = GetBit(srcData, i++);
            dst += 4;
        }
        break;
    default:
domain:
        HUnlock(src);
        DisposeValue(result);
        return 12;
    }
    HUnlock(src);
    HUnlock(result);
    *value = result;
    return err;
}

long ObjToFloatInPlace(value)
APLValueHandle *value;
{
    long err;

    switch ((**value)->type) {
    case 3:
        err = 0;
        break;
    case 2:
        err = IntToFloatInPlace(*value);
        break;
    case 13:
    case 14:
        err = ObjToByteBool(value);
        if (err)
            return err;
    case 4:
        err = ByteBoolToFloatInPlace(*value);
        break;
    default:
        err = 12;
        break;
    }
    return err;
}

long ObjToByteBool(value)
APLValueHandle *value;
{
    APLValueHandle src;
    APLValueHandle bools;
    APLValue *s;
    long err;
    unsigned long count;
    unsigned long i;
    char *srcData;
    char *dst;
    extended tolerance;
    extended r;
    extended x;

    src = *value;
    if ((*src)->type == 4)
        return 0;
    HLock(src);
    s = *src;
    count = ValueCount(src);
    srcData = VData(s);
    err = NewValue(&bools, 0, 4, s->rank, count);
    if (err) {
        HUnlock(src);
        return err;
    }
    (*bools)->temporary = 1;
    for (i = 0; i < s->rank; i++)
        (*bools)->shape[i] = s->shape[i];
    HLock(bools);
    dst = VData(*bools);
    switch (s->type) {
    case 13:
    case 14:
        SetWatchCursor();
        i = 0;
        while (count--) {
            *dst = GetBit(srcData, i++);
            dst++;
        }
        break;
    case 2:
        while (count--) {
            switch (i = *(long *)srcData) {
            case 0:
            case 1:
                *dst = i;
                break;
            default:
                HUnlock(src);
                DisposeValue(bools);
                return 12;
            }
            srcData += 4;
            dst++;
        }
        break;
    case 3:
        tolerance = 1.0 - gTasks[gCurTask].quadCT;
        while (count--) {
            x = *(extended *)srcData;
            r = rint(x);
            if (r < 0.0 || r > 1.0 || r != tint(x + tolerance)) {
                HUnlock(src);
                DisposeValue(bools);
                return 12;
            }
            *dst = r;
            srcData += 10;
            dst++;
        }
        break;
    case 6:
        err = 17;
        break;
    default:
        err = 12;
    }
    HUnlock(src);
    HUnlock(bools);
    *value = bools;
    return err;
}

long TokenizeLine(line)
APLValueHandle *line;
{
    register APLValueHandle text;
    register unsigned char *p;
    APLValueHandle tokens;
    long unused1;
    long err;
    long unused2;
    unsigned char *litStart;
    unsigned char *end;
    unsigned char ch;
    char unused3;
    unsigned long cls;
    long n;
    long parens;
    long brackets;
    APLValueHandle constant;
    long unused4;
    unsigned long handleBytes;

    brackets = 0;
    parens = 0;
    text = *line;
    switch ((*text)->type) {
    case 5:
        return 0;
    case 1:
        break;
    default:
        return 12;
    }
    if ((*text)->rank > 1)
        return 8;
    err = NewValue(&tokens, 0, 5, 1, 0);
    if (err)
        return err;
    HLock(text);
    p = (unsigned char *)*text + 0x10 + (unsigned char)((*text)->rank << 2);
    if (err == 7)
        goto finish;
    if (err)
        goto fail;
    end = (unsigned char *)*text + (*text)->size;
    n = 0;
labelLoop:
    if (p >= end)
        goto notLabel;
    ch = gKeyMap[*p];
    if (ch == 0xC7)
        goto notLabel;
    cls = gCharClass[ch];
    if (cls & 0x80) {
        p++;
        goto labelLoop;
    }
    if (ch == ':') {
        if (!n) {
            err = 5;
            goto fail;
        }
        AppendData(tokens, &ch, 1);
        p++;
        goto scan;
    }
    if (!n) {
        if (!(cls & 1))
            goto scan;
    } else if (!(cls & 2)) {
notLabel:
        p = (unsigned char *)*text + 0x10 + (unsigned char)((*text)->rank << 2);
        err = SetValueCount(tokens, 0);
        (*tokens)->shape[0] = 0;
        goto scan;
    }
    AppendData(tokens, &ch, 1);
    n++;
    p++;
    goto labelLoop;
scan:
    if (p >= end)
        goto finish;
    ch = gKeyMap[*p];
    switch (ch) {
    case ':':
        err = 5;
        goto fail;
    case '(':
        parens++;
        break;
    case ')':
        parens--;
        break;
    case '[':
        brackets++;
        break;
    case ']':
        brackets--;
        break;
    }
    cls = gCharClass[ch];
    if (cls & 0x80) {
        p++;
        goto scan;
    }
    if (cls & 0x5070) {
append:
        AppendData(tokens, &ch, 1);
        p++;
        goto scan;
    }
    if (cls & 1) {
        AppendData(tokens, "&", 1);
        for (;;) {
            AppendData(tokens, &ch, 1);
            p++;
            ch = gKeyMap[*p];
            if (!(gCharClass[*p] & 2) || p >= end) {
                AppendData(tokens, "&", 1);
                break;
            }
        }
        goto scan;
    }
    if (ch == '.') {
        if (!(gCharClass[p[1]] & 8) || p + 1 >= end)
            goto append;
        goto number;
    }
    if (cls & 4) {
number:
        if (!((*tokens)->size & 1))
            AppendData(tokens, "@", 1);
        AppendData(tokens, "%", 1);
        litStart = p;
        n = 1;
        for (;;) {
            p++;
            ch = gKeyMap[*p];
            if (!(gCharClass[*p] & 8) || p >= end) {
                err = ParseNumericLiteral(litStart, n);
                if (err)
                    goto fail;
                err = PopValue(&constant);
                AppendData(tokens, &constant, 4);
                (*constant)->temporary = 0;
                AppendData(tokens, "%", 1);
                break;
            }
            n++;
        }
        goto scan;
    }
    if (ch == '\'') {
        if (!((*tokens)->size & 1))
            AppendData(tokens, "@", 1);
        litStart = p;
        n = 0;
        for (;;) {
            p++;
            if (p >= end) {
                err = 6;
                goto fail;
            }
            ch = gKeyMap[*p];
            if (ch == '\'') {
                p++;
                ch = gKeyMap[*p];
                if (ch == '\'') {
                    n++;
                    continue;
                }
                err = NewValue(&constant, 0, 1, n == 1 ? 0 : 1, n);
                if (err)
                    goto fail;
                if (n != 1)
                    (*constant)->shape[0] = n;
                (*constant)->temporary = 0;
                HLock(constant);
                BlockMove(litStart + 1, VData(*constant), n);
                HUnlock(constant);
                handleBytes = (long)constant & 0x7FFFFF;
                AppendData(tokens, "%", 1);
                AppendData(tokens, &handleBytes, 4);
                AppendData(tokens, "%", 1);
                break;
            }
            n++;
        }
        goto scan;
    }
    if (ch == 0xC7) {
        AppendData(tokens, "\307", 1);
        for (;;) {
            p++;
            ch = gKeyMap[*p];
            if (p >= end || ch == 0xC7) {
                AppendData(tokens, "\307", 1);
                p++;
                break;
            }
            AppendData(tokens, &ch, 1);
        }
        goto scan;
    }
    err = 22;
    goto fail;
finish:
    HUnlock(text);
    if (parens + brackets) {
        err = 6;
        goto fail;
    }
    *line = tokens;
    return 0;
fail:
    HUnlock(text);
    DisposeValue(tokens);
    return err;
}

long ParseNumericLiteral(text, len)
unsigned char *text;
long len;
{
    APLValueHandle result;
    APLValueHandle ints;
    long err;
    long i;
    long count;
    long tokenLen;
    long intVal;
    extended x;
    unsigned char buf[30];
    unsigned char ch;
    unsigned char *cur;
    char *dst;
    unsigned char *end;
    decimal dec;
    short validPrefix;
    short parseIndex;
    char isFloat;
    char inBlank;

    isFloat = 0;
    inBlank = -1;
    count = 0;
    for (i = 0; i < len; i++) {
        ch = text[i];
        if (ch == '.' || ch == 'e' || ch == 'E')
            isFloat = -1;
        if (inBlank) {
            if (!(gCharClass[ch] & 0x80)) {
                count++;
                inBlank = 0;
                tokenLen = 0;
            }
        } else {
            if (gCharClass[ch] & 0x80)
                inBlank = -1;
            if (++tokenLen > 8)
                isFloat = -1;
        }
    }
    err = NewValue(&result, 0, isFloat ? 3 : 2, count > 1 ? 1 : 0, count);
    if (count > 1)
        (*result)->shape[0] = count;
    HLock(result);
    ElementPtr(*result, &dst, 0);
    cur = text;
    end = cur + len;
    while (count--) {
        while (gCharClass[*cur] & 0x80)
            cur++;
        tokenLen = 0;
        while (gCharClass[*cur] & 8) {
            if (cur >= end)
                break;
            if (gCharClass[*cur] & 0x80)
                break;
            ch = *cur++;
            if (ch == 0xAA)
                ch = '-';
            buf[tokenLen++] = ch;
        }
        buf[tokenLen] = 0;
        if (isFloat) {
            parseIndex = 0;
            str2dec(buf, &parseIndex, &dec, &validPrefix);
            x = dec2num(&dec);
            *(extended *)dst = x;
            dst += 10;
        } else {
            CtoPStr(buf);
            StringToNum(buf, &intVal);
            *(long *)dst = intVal;
            dst += 4;
        }
    }
    HUnlock(result);
    ints = result;
    if (!isFloat) {
        err = ObjToPackedBool(&result);
        if (!err)
            DisposeValue(ints);
    }
    err = PushValue(result);
    return err;
}

long ObjToNested(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 6)
        return 0;
    return 17;
}

long ObjToSymbolTable(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 7)
        return 0;
    return 17;
}

long ObjToFunction(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 8)
        return 0;
    return 17;
}

long ObjToWorkspace(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 9)
        return 0;
    return 17;
}

long ObjToValueStack(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 10)
        return 0;
    return 17;
}

long ObjToExecStack(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 11)
        return 0;
    return 17;
}

long ObjToPict(value)
APLValueHandle *value;
{
    APLValueHandle h;
    APLValue *v;
    long unused;

    h = *value;
    v = *h;
    if (v->type == 12)
        return 0;
    return 17;
}

long IsValidAPLName(name, len)
unsigned char *name;
long len;
{
    if (len <= 0)
        return 0;
    if (!(gCharClass[*name] & 1))
        return 0;
    while (--len) {
        name++;
        if (!(gCharClass[*name] & 2))
            return 0;
    }
    return -1;
}

long ByteBoolToIntInPlace(value)
APLValueHandle value;
{
    long count;
    long newSize;
    char *src;
    long *dst;
    APLValue *v;

    count = ValueCount(value);
    newSize = GetHandleSize(value);
    newSize += count * 4 - count;
    SetHandleSize(value, newSize);
    if (ResErr)
        return 3;
    HLock(value);
    v = *value;
    v->size = newSize;
    v->type = 2;
    src = VData(v);
    dst = (long *)src;
    src += count - 1;
    dst += count - 1;
    while (count--)
        *dst-- = *src--;
    HUnlock(value);
    return 0;
}

long ByteBoolToFloatInPlace(value)
APLValueHandle value;
{
    long count;
    long newSize;
    char *src;
    extended *dst;
    APLValue *v;

    count = ValueCount(value);
    newSize = GetHandleSize(value);
    newSize += 10 * count - count;
    SetHandleSize(value, newSize);
    if (ResErr)
        return 3;
    HLock(value);
    v = *value;
    v->size = newSize;
    v->type = 3;
    src = VData(v);
    dst = (extended *)src;
    src += count - 1;
    dst += count - 1;
    while (count--)
        *dst-- = *src--;
    HUnlock(value);
    return 0;
}

long IntToFloatInPlace(value)
APLValueHandle value;
{
    long count;
    long newSize;
    long *src;
    extended *dst;
    APLValue *v;

    count = ValueCount(value);
    newSize = GetHandleSize(value);
    newSize += 10 * count - count * 4;
    SetHandleSize(value, newSize);
    if (ResErr)
        return 3;
    HLock(value);
    v = *value;
    v->size = newSize;
    v->type = 3;
    src = (long *)VData(v);
    dst = (extended *)src;
    src += count - 1;
    dst += count - 1;
    while (count--)
        *dst-- = *src--;
    HUnlock(value);
    return 0;
}

long TextToCharMatrix(text)
APLValueHandle text;
{
    long count;
    long rows;
    long lineLen;
    long width;
    long i;
    char *src;
    char *dst;
    char *data;

    HLock(text);
    count = ValueCount(text);
    rows = 1;
    width = 0;
    lineLen = 0;
    src = VData(*text);
    for (i = 0; i < count; i++) {
        if (*src++ == '\r') {
            if (lineLen > width)
                width = lineLen;
            lineLen = 0;
            rows++;
        } else
            lineLen++;
    }
    if (lineLen > width)
        width = lineLen;
    if (!count)
        rows = 0;
    HUnlock(text);
    SetHandleSize(text, width * rows + 0x18);
    if (ResErr)
        return 3;
    (*text)->size = GetHandleSize(text);
    HLock(text);
    src = VData(*text);
    data = src;
    dst = src + rows * width + 4;
    src += count - 1;
    for (i = rows; i; i--) {
        lineLen = 0;
        while (*src != '\r') {
            if (src < data)
                break;
            lineLen++;
            src--;
        }
        dst -= width;
        BlockMove(src + 1, dst, lineLen);
        dst += lineLen;
        lineLen = width - lineLen;
        while (lineLen--)
            *dst++ = ' ';
        dst -= width;
        src--;
    }
    (*text)->rank = 2;
    (*text)->shape[0] = rows;
    (*text)->shape[1] = width;
    HUnlock(text);
    return 0;
}

long ObjToPictureBitmap(value)
APLValueHandle *value;
{
    long err;

    if ((**value)->type != 14) {
        err = ObjToPackedBool(value);
        if (err)
            return err;
        (**value)->type = 14;
    }
    return 0;
}

long ObjToPackedBool(value)
APLValueHandle *value;
{
    APLValueHandle src;
    APLValueHandle bits;
    APLValue *s;
    long err;
    unsigned long count;
    unsigned long i;
    unsigned long bitIndex;
    char *srcData;
    BitMap *bitmap;
    extended tolerance;
    extended r;
    extended x;
    GrafPort port;

    src = *value;
    s = *src;
    if (s->type == 13)
        return 0;
    if (s->type == 14) {
        s->type = 13;
        return 0;
    }
    HLock(src);
    count = ValueCount(src);
    srcData = VData(s);
    if (!s->rank)
        gScalarExtent = 1;
    else
        gScalarExtent = s->shape[s->rank - 1];
    err = NewValue(&bits, 0, 13, s->rank, count);
    if (err) {
        HUnlock(src);
        return err;
    }
    (*bits)->temporary = 1;
    for (i = 0; i < s->rank; i++)
        (*bits)->shape[i] = s->shape[i];
    HLock(bits);
    bitmap = (BitMap *)VData(*bits);
    bitmap = (BitMap *)(Lo3Bytes & (long)bitmap);
    bitIndex = 0;
    switch (s->type) {
    case 2:
        while (count--) {
            switch (i = *(long *)srcData) {
            case 0:
            case 1:
                SetBit(bitmap, bitIndex++, i);
                break;
            default:
                HUnlock(src);
                DisposeValue(bits);
                return 12;
            }
            srcData += 4;
        }
        break;
    case 4:
        while (count--) {
            SetBit(bitmap, bitIndex++, *srcData);
            srcData++;
        }
        break;
    case 3:
        tolerance = 1.0 - gTasks[gCurTask].quadCT;
        while (count--) {
            x = *(extended *)srcData;
            r = rint(x);
            if (r < 0.0 || r > 1.0 || r != tint(x + tolerance)) {
                HUnlock(src);
                DisposeValue(bits);
                return 12;
            }
            SetBit(bitmap, bitIndex++, r);
            srcData += 10;
        }
        break;
    case 12:
        bitmap->baseAddr = (Ptr)bitmap + 14;
        OpenPort(&port);
        SetPortBits(bitmap);
        port.portRect = bitmap->bounds;
        DrawPicture(*(PicHandle *)srcData, &port.portRect);
        ClosePort(&port);
        err = 0;
        break;
    default:
        err = 12;
    }
    HUnlock(src);
    HUnlock(bits);
    *value = bits;
    return err;
}

long PackedBoolToIntInPlace(value)
APLValueHandle value;
{
    long count;
    long newSize;
    long *dst;
    char *data;
    struct {
        BitMap map;
        char firstBits[2];
    } copy;

    count = ValueCount(value);
    data = VData(*value);
    BlockMove(data, &copy, 16);
    copy.map.baseAddr = data + 14;
    newSize = (*value)->rank * 4 + 16 + count * 4;
    SetHandleSize(value, newSize);
    if (ResErr)
        return 3;
    (*value)->size = newSize;
    HLock(value);
    dst = (long *)((long)*value + newSize - 4);
    count--;
    while (count > 7)
        *dst-- = GetBit(&copy, count--);
    copy.map.baseAddr = copy.firstBits;
    while (count >= 0)
        *dst-- = GetBit(&copy, count--);
    HUnlock(value);
    (*value)->type = 2;
    return 0;
}

long PackedBoolToFloatInPlace(value)
APLValueHandle value;
{
    long count;
    long newSize;
    extended *dst;
    char *data;
    struct {
        BitMap map;
        char firstBits[2];
    } copy;

    count = ValueCount(value);
    data = VData(*value);
    BlockMove(data, &copy, 16);
    copy.map.baseAddr = data + 14;
    newSize = (*value)->rank * 4 + 16 + count * 10;
    SetHandleSize(value, newSize);
    if (ResErr)
        return 3;
    (*value)->size = newSize;
    HLock(value);
    dst = (extended *)((long)*value + newSize - 10);
    count--;
    while (count > 7)
        *dst-- = GetBit(&copy, count--);
    copy.map.baseAddr = copy.firstBits;
    while (count >= 0)
        *dst-- = GetBit(&copy, count--);
    HUnlock(value);
    (*value)->type = 3;
    return 0;
}
