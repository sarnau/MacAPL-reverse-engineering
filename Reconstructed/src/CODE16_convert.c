/* CODE 16 - value copies and type conversions, the line tokenizer and the
 * numeric literal parser.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The ObjTo... conversions take a value handle by reference. When a value
 * has to change type they build a new temporary and store it in *value; the
 * original is never freed (the caller compares the handles). The ...InPlace
 * conversions instead grow and rewrite the value itself.
 */
#include "MacAPL.h"

/* Puts one flag bit back from a saved bit field (Consulair _SETBITS) */
#define PutFlag(flags, bit, on)  ((on) ? ((flags) |= (bit)) : ((flags) &= ~(bit)))

/* BUG (new): the bound is 2147483640.0, not 2^31-1, so a float in
   (2147483640, 2147483647] gives DOMAIN ERROR ($102318; the constant's bytes,
   and consulair/CODE16.c, which compiles to them) */
static const extended kMaxLong = 2147483640.0;     /* $102318 */

/* Copy *value unless it is a temporary (then *value is unchanged). The copy
   is a nameless temporary; nested elements are copied recursively and lose
   vfTemporary, so that disposing the copy keeps them. ($100000) */
APLError ObjDeepCopy(APLValueHandle *value)
{
    APLValueHandle h, elem;
    APLValue *obj;
    APLValueHandle *elems;
    long count;
    APLError err;           /* left uninitialized, as in the binary (see the
                               empty nested case) */

    h = *value;
    if ((*h)->flags & vfTemporary)
        return errNone;
    HLock((Handle)h);
    obj = *h;
    elem = (APLValueHandle)NewHandle(obj->size);
    if (elem == NULL) {
        HUnlock((Handle)h);
        return errWSFull;
    }
    HLock((Handle)elem);
    BlockMove(obj, *elem, obj->size);
    *value = elem;
    HUnlock((Handle)h);

    h = elem;
    obj = *h;
    obj->name = NULL;
    obj->flags |= vfTemporary;
    switch (obj->type) {
    case tNested:
        count = ValueCount(h);
        elems = VData(obj);
        /* BUG (new, $100122): for an empty nested value the loop never runs
           and err is returned uninitialized */
        while (count-- != 0) {
            elem = *elems;
            err = ObjDeepCopy(&elem);
            (*elem)->flags &= ~vfTemporary;
            if (err != errNone)
                break;
            *elems++ = elem;
        }
        break;
    case tSymbolTable:
    case tFunction:
    case tWorkspace:
    case tValueStack:
    case tExecStack:
    case tPict:
        err = errNotInThisVersion;              /* the copy is kept */
        break;
    default:
        err = errNone;
    }
    HUnlock((Handle)h);
    return err;
}

/* Copy the value src into the variable dst (dst 0: into a new temporary);
   the copy is left in gTmpValue. A shallow copy that keeps dst's name,
   system id and argument/result/temporary/hidden/locked bits. ($100170) */
APLError ObjCopyIntoVar(APLValueHandle src, APLValueHandle dst)
{
    long size;
    APLValue *d;
    Handle name;
    SysNameId sysId;
    struct {                    /* a bit-field byte in the binary, MSB first */
        unsigned temporary : 1;
        unsigned fnResult : 1;
        unsigned fnLeftArg : 1;
        unsigned fnRightArg : 1;
        unsigned hidden : 1;
        unsigned locked : 1;
    } keep;

    size = (*src)->size;
    if (dst != NULL) {
        /* BUG: SetHandleSize is not checked; a variable that can't grow is
           overrun by the BlockMove below */
        SetHandleSize((Handle)dst, size);
        d = *dst;
    } else {
        /* BUG: NewHandle is not checked for NULL, and the sysId and the
           hidden/locked bits saved below come from the uninitialized block */
        dst = (APLValueHandle)NewHandle(size);
        d = *dst;
        d->name = NULL;
        d->flags |= vfTemporary;
        d->flags &= ~vfFnResult;
        d->flags &= ~vfFnRightArg;
        d->flags &= ~vfFnLeftArg;
    }
    name = d->name;
    sysId = d->sysId;
    keep.fnResult = (d->flags & vfFnResult) != 0;
    keep.fnLeftArg = (d->flags & vfFnLeftArg) != 0;
    keep.fnRightArg = (d->flags & vfFnRightArg) != 0;
    keep.temporary = (d->flags & vfTemporary) != 0;
    keep.hidden = (d->flags & vfHidden) != 0;
    keep.locked = (d->flags & vfLocked) != 0;

    /* BUG: a plain BlockMove, so nested elements are shared with src and
       dst's old children are neither freed nor kept */
    HLock((Handle)dst);
    HLock((Handle)src);
    BlockMove(*src, d, size);
    HUnlock((Handle)src);
    HUnlock((Handle)dst);

    /* BUG: vfSystem and all of flags2 come from src */
    d->name = name;
    d->sysId = sysId;
    PutFlag(d->flags, vfFnResult, keep.fnResult);
    PutFlag(d->flags, vfFnLeftArg, keep.fnLeftArg);
    PutFlag(d->flags, vfFnRightArg, keep.fnRightArg);
    PutFlag(d->flags, vfTemporary, keep.temporary);
    PutFlag(d->flags, vfHidden, keep.hidden);
    PutFlag(d->flags, vfLocked, keep.locked);
    gTmpValue = dst;
    return errNone;
}

/* *value -> tChar: no conversion (unreferenced). ($10036C) */
APLError ObjToChar(APLValueHandle *value)
{
    if ((**value)->type == tChar)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tInt. Byte and packed booleans copy their bits; a float passes
   when it rounds to an integer by the quad-CT test below. ($10039E) */
APLError ObjToInteger(APLValueHandle *value)
{
    APLValueHandle src, result;
    APLValue *s;
    unsigned long count, i;
    void *srcData;
    long *dst;
    extended tolerance, x, rounded;
    APLError err;

    src = *value;
    if ((*src)->type == tInt)
        return errNone;
    HLock((Handle)src);
    s = *src;
    count = ValueCount(src);
    srcData = VData(s);
    if ((err = NewValue(&result, NULL, tInt, s->rank, count)) != errNone) {
        HUnlock((Handle)src);
        return err;
    }
    (*result)->flags |= vfTemporary;
    for (i = 0; i < s->rank; i++)
        VShape(*result)[i] = VShape(s)[i];
    HLock((Handle)result);
    dst = VData(*result);

    switch (s->type) {
    case tFloat:
        tolerance = 1.0 - CurTask.quadCT;
        while (count-- != 0) {
            x = *(extended *)srcData;
            if (x > kMaxLong || x < -kMaxLong)
                goto domain;
            rounded = rint(x);
            /* BUG: accepts (n - 0.5, n + CT) as n for n >= 0 (2.7 -> 3), and
               rejects every negative float, even -2.0: truncation toward zero
               makes the right side one more than rint(x) */
            if (rounded != tint(x + tolerance))
                goto domain;
            *dst++ = (long)rounded;
            srcData = (extended *)srcData + 1;
        }
        break;
    case tByteBool:
        while (count-- != 0) {
            *dst++ = *(signed char *)srcData;
            srcData = (char *)srcData + 1;
        }
        break;
    case tBits:
    case tPictureBits:
        SetWatchCursor();
        i = 0;
        while (count-- != 0)
            *dst++ = GetBit((BitMap *)srcData, i++);
        break;
    default:
    domain:
        HUnlock((Handle)src);
        DisposeValue(result);
        return errDomain;
    }
    HUnlock((Handle)src);
    HUnlock((Handle)result);
    *value = result;
    return err;
}

/* *value -> tFloat. ($1006BC) */
APLError ObjToFloatInPlace(APLValueHandle *value)
{
    APLError err;

    /* BUG: ints and byte booleans are converted in the caller's object
       itself, so a variable or a line constant passed in becomes float */
    switch ((**value)->type) {
    case tInt:
        return IntToFloatInPlace(*value);
    case tFloat:
        return errNone;
    case tBits:
    case tPictureBits:
        if ((err = ObjToByteBool(value)) != errNone)
            return err;
        /* fall through - the byte copy is converted in place */
    case tByteBool:
        return ByteBoolToFloatInPlace(*value);
    default:
        return errDomain;
    }
}

/* *value -> tByteBool, one byte per element. ($100754) */
APLError ObjToByteBool(APLValueHandle *value)
{
    APLValueHandle src, bools;
    APLValue *s;
    unsigned long count, i;
    long elem;
    void *srcData;
    unsigned char *dst;
    extended tolerance, x, r;
    APLError err;

    src = *value;
    if ((*src)->type == tByteBool)
        return errNone;
    HLock((Handle)src);
    s = *src;
    count = ValueCount(src);
    srcData = VData(s);
    if ((err = NewValue(&bools, NULL, tByteBool, s->rank, count)) != errNone) {
        HUnlock((Handle)src);
        return err;
    }
    (*bools)->flags |= vfTemporary;
    for (i = 0; i < s->rank; i++)
        VShape(*bools)[i] = VShape(s)[i];
    HLock((Handle)bools);
    dst = VData(*bools);

    switch (s->type) {
    case tInt:
        while (count-- != 0) {
            elem = *(long *)srcData;
            if (elem != 0 && elem != 1) {
                HUnlock((Handle)src);
                DisposeValue(bools);
                return errDomain;
            }
            *dst++ = (unsigned char)elem;
            srcData = (long *)srcData + 1;
        }
        break;
    case tFloat:
        tolerance = 1.0 - CurTask.quadCT;
        while (count-- != 0) {
            x = *(extended *)srcData;
            r = rint(x);
            /* BUG: far too loose, accepts (0.5, 1+CT) as 1 and (-0.5, CT) as 0 */
            if (r < 0.0 || r > 1.0 || tint(x + tolerance) != r) {
                HUnlock((Handle)src);
                DisposeValue(bools);
                return errDomain;
            }
            *dst++ = (unsigned char)r;
            srcData = (extended *)srcData + 1;
        }
        break;
    case tNested:
        err = errNotInThisVersion;
        break;
    case tBits:
    case tPictureBits:
        SetWatchCursor();
        i = 0;
        while (count-- != 0)
            *dst++ = GetBit((BitMap *)srcData, i++);
        break;
    default:
        err = errDomain;
    }
    HUnlock((Handle)src);
    HUnlock((Handle)bools);
    /* BUG: on errNotInThisVersion / errDomain *value is still replaced by the
       empty new value; the caller loses its handle and the new one leaks */
    *value = bools;
    return err;
}

/* Tokenize the char vector *line (rank <= 1) into a tTokens line: names as
   &name&, numbers and strings as [@]%handle% (the @ puts the handle at an
   even offset), comments as lamp..lamp; blanks are dropped and other symbols
   kept. Every byte goes through gKeyMap. ($100AB0) */
APLError TokenizeLine(APLValueHandle *line)
{
    APLValueHandle text, tokens, constant;
    unsigned char *p, *end, *litStart;
    TokenByte ch;
    unsigned long cls;
    unsigned long handleBytes;
    long n, parens, brackets;
    APLError err;

    brackets = 0;
    parens = 0;
    text = *line;
    switch ((*text)->type) {
    case tChar:
        break;
    case tTokens:
        return errNone;
    default:
        return errDomain;
    }
    if ((*text)->rank > 1)
        return errRank;
    if ((err = NewValue(&tokens, NULL, tTokens, 1, 0)) != errNone)
        return err;
    HLock((Handle)text);
    p = VData(*text);
    if (err == errIndex)                /* dead: err is errNone here */
        goto finish;
    if (err != errNone)
        goto fail;

    /* An optional leading label NAME: is copied as it is.
       BUG: blanks are skipped inside it too (A B: becomes AB:) */
    end = (unsigned char *)*text + (*text)->size;
    n = 0;
    while (p < end) {
        ch = gKeyMap[*p];
        if (ch == tokComment)
            break;
        cls = (unsigned short)gCharClass[ch];
        if (cls & ccBlank) {
            p++;
            continue;
        }
        if (ch == tokLabel) {
            if (n == 0) {
                err = errLabel;
                goto fail;
            }
            AppendData(tokens, &ch, 1);
            p++;
            goto scan;
        }
        if (n == 0) {
            if (!(cls & ccNameStart))
                goto scan;              /* no label, nothing appended yet */
        } else if (!(cls & ccNameChar))
            break;
        AppendData(tokens, &ch, 1);
        n++;
        p++;
    }
    /* Not a label: start again at the first character */
    p = VData(*text);
    err = SetValueCount(tokens, 0);
    VShape(*tokens)[0] = 0;

scan:
    while (p < end) {
        ch = gKeyMap[*p];
        switch (ch) {
        case tokLParen:   parens++;   break;
        case tokRParen:   parens--;   break;
        case tokLabel:    err = errLabel; goto fail;   /* a label after code */
        case tokLBracket: brackets++; break;
        case tokRBracket: brackets--; break;
        }
        cls = (unsigned short)gCharClass[ch];
        if (cls & ccBlank)
            p++;
        else if (cls & (ccMonadic | ccDyadic | ccScalar | ccLeftOperand | ccBracket)) {
            AppendData(tokens, &ch, 1);
            p++;
        } else if (cls & ccNameStart) {
            /* The name characters are classed from the raw byte, not the mapped one */
            AppendData(tokens, "&", 1);
            do {
                AppendData(tokens, &ch, 1);
                p++;
                ch = gKeyMap[*p];
            } while ((gCharClass[*p] & ccNameChar) && p < end);
            AppendData(tokens, "&", 1);
        } else if (ch == '.' && (!(gCharClass[p[1]] & ccNumberChar) || p + 1 >= end)) {
            AppendData(tokens, &ch, 1);         /* a '.' not starting a number: product */
            p++;
        } else if (ch == '.' || (cls & ccNumberStart)) {
            /* A numeric vector: parsed into a constant, its handle stored */
            if (((*tokens)->size & 1) == 0)
                AppendData(tokens, "@", 1);
            AppendData(tokens, "%", 1);
            litStart = p;
            n = 1;
            /* BUG: blanks and E/e are number characters, so 2 EXP 3 hands
               "2 E" to ParseNumericLiteral */
            for (;;) {
                p++;
                ch = gKeyMap[*p];
                if (!(gCharClass[*p] & ccNumberChar) || p >= end)
                    break;
                n++;
            }
            if ((err = ParseNumericLiteral(litStart, n)) != errNone)
                goto fail;
            err = PopValue(&constant);
            AppendData(tokens, &constant, 4);
            (*constant)->flags &= ~vfTemporary;         /* owned by the line now */
            AppendData(tokens, "%", 1);
        } else if (ch == tokQuote) {
            /* A string: a char constant ('' is one quote) */
            if (((*tokens)->size & 1) == 0)
                AppendData(tokens, "@", 1);
            litStart = p;
            n = 0;
            for (;;) {
                p++;
                if (p >= end) {
                    err = errSyntax;            /* no closing quote */
                    goto fail;
                }
                ch = gKeyMap[*p];
                if (ch == tokQuote) {
                    p++;
                    ch = gKeyMap[*p];
                    if (ch != tokQuote)
                        break;
                }
                n++;
            }
            if ((err = NewValue(&constant, NULL, tChar, n != 1, n)) != errNone)
                goto fail;
            if (n != 1)
                VShape(*constant)[0] = n;
            (*constant)->flags &= ~vfTemporary;
            HLock((Handle)constant);
            /* BUG: n counts '' as one character, but n raw source bytes are
               copied, so 'IT''S' is stored as IT'' */
            BlockMove(litStart + 1, VData(*constant), n);
            HUnlock((Handle)constant);
            /* BUG: string handles are stored masked to 24 bits, numeric ones in full */
            handleBytes = (unsigned long)constant & 0x7FFFFF;
            AppendData(tokens, "%", 1);
            AppendData(tokens, &handleBytes, 4);
            AppendData(tokens, "%", 1);
        } else if (ch == tokComment) {
            /* BUG: a comment ends at the next lamp, and the rest of the line
               is tokenized as code again */
            AppendData(tokens, "\307", 1);
            for (;;) {
                p++;
                ch = gKeyMap[*p];
                if (p >= end || ch == tokComment)
                    break;
                AppendData(tokens, &ch, 1);
            }
            AppendData(tokens, "\307", 1);
            p++;
        } else {
            err = errIllegalChar;               /* BUG: including the dieresis */
            goto fail;
        }
    }

finish:
    HUnlock((Handle)text);
    /* BUG: only the sum is checked, never the order: (1] and )( pass */
    if (parens + brackets != 0) {
        err = errSyntax;
        goto fail;
    }
    *line = tokens;
    return errNone;

fail:
    HUnlock((Handle)text);
    DisposeValue(tokens);
    return err;
}

/* Parse len bytes of numeric literal text (blank separated numbers, high
   minus, E exponent) into an int or float vector, a scalar for one number,
   and push it. An integer result that is all 0 and 1 is pushed packed.
   ($101278) */
APLError ParseNumericLiteral(unsigned char *text, long len)
{
    APLValueHandle result, ints;
    char isFloat, inBlank;
    long count, i, tokenLen, intVal;
    unsigned char ch, *cur, *end;
    unsigned char buf[30];
    void *dst;
    short parseIndex, validPrefix;
    decimal dec;
    extended x;
    APLError err;

    /* Count the numbers and decide the type */
    isFloat = 0;
    inBlank = -1;
    count = 0;
    for (i = 0; i < len; i++) {
        ch = text[i];
        if (ch == '.' || ch == 'e' || ch == 'E')
            isFloat = -1;
        if (inBlank) {
            if (!(gCharClass[ch] & ccBlank)) {
                count++;
                inBlank = 0;
                tokenLen = 0;
            }
        } else {
            if (gCharClass[ch] & ccBlank)
                inBlank = -1;
            if (++tokenLen > 8)
                isFloat = -1;           /* too long for a long: read it as float */
        }
    }

    /* BUG: the NewValue error is not checked before *result is used */
    err = NewValue(&result, NULL, isFloat ? tFloat : tInt, count > 1, count);
    if (count > 1)
        VShape(*result)[0] = count;
    HLock((Handle)result);
    ElementPtr(*result, &dst, 0);
    cur = text;
    end = text + len;
    while (count-- != 0) {
        while (gCharClass[*cur] & ccBlank)
            cur++;
        tokenLen = 0;
        while ((gCharClass[*cur] & ccNumberChar) && cur < end && !(gCharClass[*cur] & ccBlank)) {
            ch = *cur++;
            if (ch == tokHighMinus)
                ch = '-';
            /* BUG: no length check; a number over 29 characters overwrites
               the locals after buf */
            buf[tokenLen++] = ch;
        }
        buf[tokenLen] = 0;
        if (isFloat) {
            parseIndex = 0;
            str2dec((char *)buf, &parseIndex, &dec, &validPrefix);
            x = dec2num(&dec);
            *(extended *)dst = x;
            dst = (extended *)dst + 1;
        } else {
            CtoPStr((char *)buf);
            StringToNum(buf, &intVal);
            *(long *)dst = intVal;
            dst = (long *)dst + 1;
        }
    }
    HUnlock((Handle)result);

    ints = result;
    if (!isFloat && (err = ObjToPackedBool(&result)) == errNone)
        DisposeValue(ints);
    err = PushValue(result);
    return err;
}

/* *value -> tNested: no conversion (unreferenced). ($10156E) */
APLError ObjToNested(APLValueHandle *value)
{
    if ((**value)->type == tNested)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tSymbolTable: no conversion (unreferenced). ($1015A0) */
APLError ObjToSymbolTable(APLValueHandle *value)
{
    if ((**value)->type == tSymbolTable)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tFunction: no conversion (unreferenced). ($1015D2) */
APLError ObjToFunction(APLValueHandle *value)
{
    if ((**value)->type == tFunction)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tWorkspace: no conversion (unreferenced). ($101604) */
APLError ObjToWorkspace(APLValueHandle *value)
{
    if ((**value)->type == tWorkspace)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tValueStack: no conversion (unreferenced). ($101636) */
APLError ObjToValueStack(APLValueHandle *value)
{
    if ((**value)->type == tValueStack)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tExecStack: no conversion (unreferenced). ($101668) */
APLError ObjToExecStack(APLValueHandle *value)
{
    if ((**value)->type == tExecStack)
        return errNone;
    return errNotInThisVersion;
}

/* *value -> tPict: no conversion (unreferenced). ($10169A) */
APLError ObjToPict(APLValueHandle *value)
{
    if ((**value)->type == tPict)
        return errNone;
    return errNotInThisVersion;
}

/* -1 when name[0] may start a name and every following byte may continue
   one; 0 otherwise, also for len <= 0. ($1016CC) */
long IsValidAPLName(unsigned char *name, long len)
{
    if (len <= 0)
        return 0;
    if (!(gCharClass[*name] & ccNameStart))
        return 0;
    while (--len != 0) {
        name++;
        if (!(gCharClass[*name] & ccNameChar))
            return 0;
    }
    return -1;
}

/* Convert a byte-boolean value to tInt in place, from the last element
   backwards. ($10174A) */
APLError ByteBoolToIntInPlace(Handle value)
{
    APLValue *v;
    signed char *src;
    long *dst;
    long count, newSize;

    count = ValueCount((APLValueHandle)value);
    /* BUG: grows from the handle size, not the size field, so any slack in
       the handle is counted as data */
    newSize = GetHandleSize(value) + count * 3;
    SetHandleSize(value, newSize);
    if (ResErr != noErr)         /* BUG: ResErr, not MemErr: a failed grow passes */
        return errWSFull;
    HLock(value);
    v = (APLValue *)*value;
    v->size = newSize;
    v->type = tInt;
    src = (signed char *)VData(v) + count - 1;
    dst = (long *)VData(v) + count - 1;
    while (count-- != 0)
        *dst-- = *src--;
    HUnlock(value);
    return errNone;
}

/* Convert a byte-boolean value to tFloat in place. ($10182A) */
APLError ByteBoolToFloatInPlace(APLValueHandle value)
{
    APLValue *v;
    char *src;
    extended *dst;
    long count, newSize;

    count = ValueCount(value);
    /* BUG: grows from the handle size (slack is counted), tested with ResErr */
    newSize = GetHandleSize((Handle)value) + count * 10 - count;
    SetHandleSize((Handle)value, newSize);
    if (ResErr != noErr)
        return errWSFull;
    HLock((Handle)value);
    v = *value;
    v->size = newSize;
    v->type = tFloat;
    src = (char *)VData(v) + count - 1;
    dst = (extended *)VData(v) + count - 1;
    while (count-- != 0)
        *dst-- = (extended)*src--;
    HUnlock((Handle)value);
    return errNone;
}

/* Convert an integer value to tFloat in place. ($10191A) */
APLError IntToFloatInPlace(APLValueHandle value)
{
    APLValue *v;
    long *src;
    extended *dst;
    long count, newSize;

    count = ValueCount(value);
    /* BUG: grows from the handle size (slack is counted), tested with ResErr */
    newSize = GetHandleSize((Handle)value) + count * 10 - count * 4;
    SetHandleSize((Handle)value, newSize);
    if (ResErr != noErr)
        return errWSFull;
    HLock((Handle)value);
    v = *value;
    v->size = newSize;
    v->type = tFloat;
    src = (long *)VData(v) + count - 1;
    dst = (extended *)VData(v) + count - 1;
    while (count-- != 0)
        *dst-- = (extended)*src--;
    HUnlock((Handle)value);
    return errNone;
}

/* Turn a char vector into a matrix in place: one row per CR-separated line,
   padded with blanks to the longest. ($101A10) */
APLError TextToCharMatrix(APLValueHandle text)
{
    long count, rows, width, lineLen, i;
    char *data, *src, *dst;

    HLock((Handle)text);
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
    if (count == 0)
        rows = 0;
    HUnlock((Handle)text);

    /* BUG: the handle is cut to the matrix size before the end of the text
       has been read, when the matrix is smaller than the text; and the grow
       is tested with ResErr */
    SetHandleSize((Handle)text, rows * width + 0x18);
    if (ResErr != noErr)
        return errWSFull;
    (*text)->size = GetHandleSize((Handle)text);
    HLock((Handle)text);

    /* Still rank 1: the text starts at +$14; the rank-2 matrix starts at +$18.
       Fill it from the last row backwards. */
    data = VData(*text);
    dst = data + width * rows + 4;
    src = data + count - 1;
    for (i = rows; i != 0; i--) {
        lineLen = 0;
        while (*src != '\r' && src >= data) {
            lineLen++;
            src--;
        }
        dst -= width;
        BlockMove(src + 1, dst, lineLen);
        dst += lineLen;
        lineLen = width - lineLen;
        while (lineLen-- != 0)
            *dst++ = ' ';
        dst -= width;
        src--;                          /* skip the CR */
    }
    (*text)->rank = 2;
    VShape(*text)[0] = rows;
    VShape(*text)[1] = width;
    HUnlock((Handle)text);
    return errNone;
}

/* *value -> tPictureBits: a packed bitmap relabelled. ($101C26) */
APLError ObjToPictureBitmap(APLValueHandle *value)
{
    APLError err;

    if ((**value)->type != tPictureBits) {
        if ((err = ObjToPackedBool(value)) != errNone)
            return err;
        (**value)->type = tPictureBits;
    }
    return errNone;
}

/* *value -> tBits: packed bits behind an embedded BitMap. ($101C70) */
APLError ObjToPackedBool(APLValueHandle *value)
{
    APLValueHandle src, bits;
    APLValue *s;
    BitMap *bitmap;
    void *srcData;
    unsigned long count, i, bitIndex;
    long elem;
    extended tolerance, x, r;
    GrafPort port;
    APLError err;

    src = *value;
    s = *src;
    if (s->type == tBits)
        return errNone;
    if (s->type == tPictureBits) {
        s->type = tBits;        /* BUG: relabels the caller's value itself, not a copy */
        return errNone;
    }
    HLock((Handle)src);
    count = ValueCount(src);
    srcData = VData(s);
    /* The new bitmap's width (BUG: 0 columns make NewValue divide by zero) */
    if (s->rank == 0)
        gScalarExtent = 1;
    else
        gScalarExtent = VShape(s)[(unsigned char)(s->rank - 1)];
    if ((err = NewValue(&bits, NULL, tBits, s->rank, count)) != errNone) {
        HUnlock((Handle)src);
        return err;
    }
    (*bits)->flags |= vfTemporary;
    for (i = 0; i < s->rank; i++)
        VShape(*bits)[i] = VShape(s)[i];
    HLock((Handle)bits);
    bitmap = (BitMap *)((long)VData(*bits) & Lo3Bytes);
    bitIndex = 0;

    switch (s->type) {
    case tInt:
        while (count-- != 0) {
            elem = *(long *)srcData;
            if (elem != 0 && elem != 1) {
                HUnlock((Handle)src);
                DisposeValue(bits);
                return errDomain;
            }
            SetBit(bitmap, bitIndex++, elem);
            srcData = (long *)srcData + 1;
        }
        break;
    case tFloat:
        tolerance = 1.0 - CurTask.quadCT;
        while (count-- != 0) {
            x = *(extended *)srcData;
            r = rint(x);
            /* BUG: the loose ObjToByteBool test, (0.5, 1+CT) -> 1, (-0.5, CT) -> 0 */
            if (r < 0.0 || r > 1.0 || tint(x + tolerance) != r) {
                HUnlock((Handle)src);
                DisposeValue(bits);
                return errDomain;
            }
            /* BUG (new, $101FBC-$101FE2): called without a prototype, as the original
               was, with an extended argument. Consulair then passes all three
               arguments on the stack, but SetBit takes them in D0-D2: it gets the
               bit index (left in D0) as the BitMap pointer and stale D1/D2, and sets
               or clears a bit in low memory. */
            ((void (*)())SetBit)(bitmap, bitIndex++, r);
            srcData = (extended *)srcData + 1;
        }
        break;
    case tByteBool:
        while (count-- != 0) {
            SetBit(bitmap, bitIndex++, *(signed char *)srcData);
            srcData = (char *)srcData + 1;
        }
        break;
    case tPict:
        /* Draw the picture into the bitmap through a private port.
           BUG: the bits are not erased first, and the current port is never
           saved or restored: thePort is left at this closed port in a dead
           stack frame */
        bitmap->baseAddr = (Ptr)(bitmap + 1);
        OpenPort(&port);
        SetPortBits(bitmap);
        port.portRect = bitmap->bounds;
        DrawPicture(*(PicHandle *)srcData, &port.portRect);
        ClosePort(&port);
        err = errNone;
        break;
    default:
        err = errDomain;
    }
    HUnlock((Handle)src);
    HUnlock((Handle)bits);
    *value = bits;              /* BUG: also on errDomain (the empty new value) */
    return err;
}

/* Convert a packed-boolean value to tInt in place (AssignIndexed only).
   ($102088) */
APLError PackedBoolToIntInPlace(Handle value)
{
    struct {                    /* laid out like the value: BitMap, then the bits */
        BitMap map;
        unsigned char firstBits[2];
    } copy;
    char *data;
    long *dst;
    long count, newSize;

    count = ValueCount((APLValueHandle)value);
    data = VData((APLValue *)*value);
    BlockMove(data, &copy, 16);
    copy.map.baseAddr = data + 14;      /* dead: GetBit ignores baseAddr */
    newSize = (unsigned char)(((APLValue *)*value)->rank * 4 + 0x10) + count * 4;
    SetHandleSize(value, newSize);
    if (ResErr != noErr)         /* BUG: ResErr, not MemErr */
        return errWSFull;
    ((APLValue *)*value)->size = newSize;
    HLock(value);
    dst = (long *)(*value + newSize) - 1;
    /* BUG: the BitMap given to GetBit is the stack copy, and GetBit reads at
       bitmap + 14 + row * rowBytes: bits 0-15 come from the copied first
       data word, every later bit from this frame's locals */
    count--;
    while (count > 7)
        *dst-- = GetBit(&copy.map, count--);
    copy.map.baseAddr = (Ptr)copy.firstBits;
    while (count >= 0)
        *dst-- = GetBit(&copy.map, count--);
    HUnlock(value);
    ((APLValue *)*value)->type = tInt;
    return errNone;
}

/* Convert a packed-boolean value to tFloat in place (AssignIndexed only);
   the same stack-copy bug. ($1021B6) */
APLError PackedBoolToFloatInPlace(Handle value)
{
    struct {
        BitMap map;
        unsigned char firstBits[2];
    } copy;
    char *data;
    extended *dst;
    long count, newSize;

    count = ValueCount((APLValueHandle)value);
    data = VData((APLValue *)*value);
    BlockMove(data, &copy, 16);
    copy.map.baseAddr = data + 14;      /* dead: GetBit ignores baseAddr */
    newSize = (unsigned char)(((APLValue *)*value)->rank * 4 + 0x10) + count * 10;
    SetHandleSize(value, newSize);
    if (ResErr != noErr)         /* BUG: ResErr, not MemErr */
        return errWSFull;
    ((APLValue *)*value)->size = newSize;
    HLock(value);
    dst = (extended *)(*value + newSize) - 1;
    /* BUG: bits 16 and up are read from this frame, see PackedBoolToIntInPlace */
    count--;
    while (count > 7)
        *dst-- = (extended)GetBit(&copy.map, count--);
    copy.map.baseAddr = (Ptr)copy.firstBits;
    while (count >= 0)
        *dst-- = (extended)GetBit(&copy.map, count--);
    HUnlock(value);
    ((APLValue *)*value)->type = tFloat;
    return errNone;
}
