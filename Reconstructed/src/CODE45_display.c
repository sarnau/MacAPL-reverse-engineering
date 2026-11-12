/* CODE 45 - value display: numbers to text, DisplayValue (the session's
 * output of every value), function lines and symbol tables.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * SANE_X2Dec ($2D00B4) is a seven-instruction FOB2D (Pack4 opword $000B)
 * glue inside this segment, not a library routine: in the original it is
 * '#asm' after UIntToRadixStr, called as X2Dec(x, &dec, &form) with the
 * arguments in D0-D2 (consulair/CODE45.c). It does what SANE's num2dec
 * does, and is called as num2dec here. Its decimal record is Leptonic's own
 * 24 bytes (a word sign, tested by its high byte, a signed char digit count
 * and 19 digits), not SANE's 26-byte decimal; the fields used are at the
 * same offsets.
 */
#include "MacAPL.h"

static TokenByte kBoolOne[]   = " 1";
static TokenByte kBoolZero[]  = " 0";
static TokenByte kFnHeader[]  = "    \xA9";      /* 4 blanks and del, before a quad-VR style header */
static TokenByte kLinePad[]   = "   ";          /* pads [n] to 4 columns */
static TokenByte kFnTrailer[] = "\r    \xA9";    /* the closing del line */
static TokenByte kSymTabHead[] = "[Symbol table]\r";
static TokenByte kSymTabTail[] = "[End of table]";

/* An extended is 10 bytes in a value (Consulair's size; long double is 12 here) */
#define kExtendedBytes 10

/* Write value in base radix at dst, most significant digit first; returns
   the end. ($2D0000) */
char *UIntToRadixStr(char *dst, unsigned long value, short radix)
{
    if (value < (unsigned short)radix) {
        *dst = value < 10 ? value + '0' : value - 10 + 'A';
        return dst + 1;
    }
    dst = UIntToRadixStr(dst, value / (unsigned short)radix, radix);
    return UIntToRadixStr(dst, value % (unsigned short)radix, radix);
}

/* strncpy: copy n bytes of src, NUL-padding after its end. ($2D00C2) Not
   Leptonic's code: it is the strncpy of Consulair's library (StdStr.Asm),
   instruction for instruction, in this segment (see consulair/CODE45.c). */
char *StrNCopy(char *dst, char *src, short n)
{
    char *d = dst;

    n &= 0x7FFF;
    while (--n >= 0) {
        if ((*d++ = *src) != '\0')
            src++;
    }
    return dst;
}

/* Format *x as text at *pp, which is advanced past it. The sign is not
   written: the result is '-' for a negative number, else '+' (plusSign),
   ' ' (spaceSign) or 0. expChar 0 is fixed notation with digits decimals,
   else scientific with digits+1 significant digits. general (scientific
   only) uses fixed notation for exponents -3..digits and drops trailing
   zeros and the point unless keepZeros: printf's %f, %e, %g and '#'.
   ($2D00DC) */
char FormatExtended(char **pp, extended *x, char expChar, char general, short digits,
                    short plusSign, short spaceSign, short keepZeros)
{
    decform form;
    decimal dec;
    short pointPos, pos, i;
    char sign;
    char *p, *point;

    p = *pp;
    if (expChar != 0) {
        form.style = FLOATDECIMAL;
        form.digits = digits + 1;
    } else {
        form.style = FIXEDDECIMAL;
        form.digits = digits;
    }
    num2dec(&form, *x, &dec);

    sign = 0;
    if (dec.sign)
        sign = '-';
    else if (plusSign)
        sign = '+';
    else if (spaceSign)
        sign = ' ';

    switch (dec.sig.text[0]) {
    case '0':
        dec.exp = 0;
        dec.sig.length = 1;
        break;
    case '?':
        *p++ = '?';
        goto done;
    case 'I':
    case 'i':
        StrNCopy(p, "INF", 3);
        p += 3;
        goto done;
    case 'N':
    case 'n':
        StrNCopy(p, "NAN(", 4);
        p += 4;
        p = UIntToRadixStr(p, ((unsigned char *)x)[3], 10);   /* the NaN code */
        *p++ = ')';
        goto done;
    }

    point = NULL;
    if (expChar != 0) {
        pointPos = (signed char)dec.sig.length;
        dec.exp += pointPos - 1;
        if (general && dec.exp <= digits && dec.exp >= -3)
            return FormatExtended(pp, x, 0, general, digits - dec.exp, plusSign,
                                  spaceSign, keepZeros);
        *p++ = dec.sig.text[0];
        i = 1;
    } else {
        pointPos = -dec.exp;
        if ((signed char)dec.sig.length <= pointPos) {
            /* below 1: "0." and the leading zeros */
            *p++ = '0';
            *p++ = '.';
            point = p;
            while ((signed char)dec.sig.length < pointPos) {
                *p++ = '0';
                pointPos--;
            }
            pointPos++;
        }
        i = 0;
    }

    /* the digits, with the point where pos meets pointPos */
    for (pos = (signed char)dec.sig.length; ; pos--) {
        if (pos == pointPos) {
            *p++ = '.';
            point = p;
        }
        if ((signed char)dec.sig.length <= i)
            break;
        *p++ = dec.sig.text[i];
        i++;
    }
    if (point == NULL) {
        *p++ = '.';
        point = p;
    }

    if (general && keepZeros == 0) {
        while (p[-1] == '0')
            p--;
        if (p[-1] == '.')
            p--;
    } else {
        if (digits == 0) {
            if (keepZeros == 0)
                point--;                        /* no decimals: drop the point */
        } else {
            while ((long)digits > p - point)
                *p++ = '0';
        }
        if (point != NULL)
            p = point + digits;
    }

    /* BUG: the exponent always gets a sign and at least two digits (E+05) */
    if (expChar != 0) {
        *p++ = expChar;
        if (dec.exp >= 0)
            *p++ = '+';
        else {
            *p++ = '-';
            dec.exp = -dec.exp;
        }
        if (dec.exp <= 9)
            *p++ = '0';
        p = UIntToRadixStr(p, (long)dec.exp, 10);
    }
done:
    *pp = p;
    return sign;
}

/* Print the value on top of the value stack (it stays there). Rows end in
   CR, with one more CR after each plane. Polls events between elements:
   an attention returns errAttention. Sets gHitPart to -1, or 0 for a
   picture (shown in its window, no line to end). ($2D04AA) */
APLError DisplayValue(void)
{
    APLValueHandle value, elem;
    APLValue *v;
    /* In the original rank, count, row, col and pad are signed longs (only
       cols and rowsPerPlane are unsigned); the (long) casts give its signed tests */
    unsigned long type, rank, count, cols, rowsPerPlane;
    unsigned long row, col, pad;
    long elemSize, colWidth, len, scratch, width, lineNo;
    long numbering;
    unsigned char *data, *s;
    char *p;
    char sign;
    short digits;
    unsigned char numStr[54];
    APLError err;

    if ((err = PeekValue(&value, 0)) != errNone)
        return err;
    gHitPart = -1;
    HLock((Handle)value);
    v = *value;
    type = v->type;
    rank = v->rank;
    if (rank == 0) {
        rowsPerPlane = 1;
        cols = 1;
    } else {
        cols = VShape(v)[rank - 1];
        if (rank == 1)
            rowsPerPlane = 1;
        else
            rowsPerPlane = VShape(v)[rank - 2];
    }
    elemSize = gElemSize[type];
    count = ValueCount(value);
    data = VData(v);

    switch (type) {
    case tChar:
        if (count == 0)
            break;
        row = 0;
        for (;;) {
            err = PutChars(data, count < cols ? count : cols);
            count -= cols;
            if ((long)count <= 0)
                break;
            data += cols;
            err = SessionPutChar(tokCR);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = SessionPutChar(tokCR);
            }
            if ((err = DoOneEvent()) != errNone)
                goto done;
            if (gErrorJustReported) {
                err = errAttention;
                goto done;
            }
        }
        break;

    case tInt:
        if (count == 0)
            break;
        /* a matrix: the column width is the widest number */
        colWidth = 1;
        if ((long)rank > 1) {
            for (row = 0; (long)row < (long)count; row++) {
                /* BUG: abs is taken before the sign test, so the high minus
                   is not counted (only -2147483648 stays negative) */
                scratch = *(long *)data;
                if (scratch < 0)
                    scratch = -scratch;
                data += 4;
                len = 1;
                if (scratch < 0)
                    len++;
                while ((scratch /= 10) != 0)
                    len++;
                if (len > colWidth)
                    colWidth = len;
            }
        }
        data = VData(*value);
        row = 0;
        for (;;) {
            for (col = cols; col != 0; ) {
                NumToString(*(long *)data, numStr);
                data += 4;
                if (numStr[1] == '-')
                    numStr[1] = tokHighMinus;
                for (pad = colWidth; numStr[0] < pad; pad--)
                    SessionPutChar(tokSpace);
                PutChars(numStr + 1, numStr[0]);
                if (--col == 0)
                    break;
                SessionPutChar(tokSpace);
                if ((err = DoOneEvent()) != errNone)
                    goto done;
                if (gErrorJustReported) {
                    err = errAttention;
                    goto done;
                }
            }
            count -= cols;
            if ((long)count <= 0)
                break;
            err = SessionPutChar(tokCR);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = SessionPutChar(tokCR);
            }
        }
        break;

    case tFloat:
        if (count == 0)
            break;
        digits = CurTask.quadPP - 1;
        colWidth = 1;
        if ((long)rank > 1) {
            for (row = 0; (long)row < (long)count; row++) {
                p = (char *)numStr;
                sign = FormatExtended(&p, (extended *)data, 'E', -1, digits, 0, 0, 0);
                len = p - (char *)numStr;
                if (sign != ' ')                /* always true: the sign is 0 or '-' */
                    len++;
                if (len > colWidth)
                    colWidth = len;
                data += kExtendedBytes;
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = errAttention;
                    goto done;
                }
                if (err != errNone)
                    goto done;
            }
        }
        data = VData(*value);
        row = 0;
        for (;;) {
            for (col = cols; col != 0; ) {
                p = (char *)numStr;
                sign = FormatExtended(&p, (extended *)data, 'E', -1, digits, 0, 0, 0);
                /* BUG (new): the high minus is printed before the padding, so in
                   a matrix it stands at the column's left edge, apart from its
                   digits ($2D0BD8-$2D0C2C) */
                if (sign == '-')
                    SessionPutChar(tokHighMinus);
                *p = '\0';
                data += kExtendedBytes;
                for (len = colWidth - (sign == '-') - CStrLen((char *)numStr); len > 0; len--)
                    SessionPutChar(tokSpace);
                /* BUG: only '-' becomes high minus; the exponent keeps its '+'
                   and leading zero (1.234E+15, 1E¯05) */
                for (p = (char *)numStr; *p != '\0'; p++)
                    if (*p == '-')
                        *p = tokHighMinus;
                PutChars(numStr, CStrLen((char *)numStr));
                if (--col == 0)
                    break;
                SessionPutChar(tokSpace);
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = errAttention;
                    goto done;
                }
                if (err != errNone)
                    goto done;
            }
            count -= cols;
            if ((long)count <= 0)
                break;
            err = SessionPutChar(tokCR);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = SessionPutChar(tokCR);
            }
        }
        break;

    case tByteBool:
        /* BUG: booleans print with a leading blank (" 1 0 1") */
        if (count == 0)
            break;
        row = 0;
        for (;;) {
            for (col = cols; col-- != 0; ) {
                PutChars(*data ? kBoolOne : kBoolZero, 2);
                data++;
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = errAttention;
                    goto done;
                }
                if (err != errNone)
                    goto done;
            }
            count -= cols;
            if ((long)count <= 0)
                break;
            err = SessionPutChar(tokCR);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = SessionPutChar(tokCR);
            }
        }
        break;

    case tTokens:
        if (count == 0)
            break;
        PrintFunctionLine(data, count, 0);
        break;

    case tNested:
        /* BUG: the elements are printed back to back, with no blank between */
        while (count-- != 0) {
            elem = *(APLValueHandle *)data;
            data += elemSize;
            if (elem != NULL) {
                if ((err = PushValue(elem)) != errNone)
                    goto done;
                if ((err = DisplayValue()) != errNone)
                    goto done;
                if ((err = PopValue(&elem)) != errNone)
                    goto done;
            }
            err = DoOneEvent();
            if (gErrorJustReported) {
                err = errAttention;
                goto done;
            }
            if (err != errNone)
                goto done;
        }
        break;

    case tSymbolTable:
        DumpSymbolTable((SymbolTableHandle)value);
        break;

    case tFunction:
        /* The header: [result<-][left ]name[ right]locals. While printing, or
           for quad-VR, the del lines and line numbers too */
        numbering = gPrintPortOrVRFlag != NULL;
        if (numbering)
            PutChars(kFnHeader, 5);
        if (v->flags & vfFnResult) {
            elem = (APLValueHandle)((APLFunction *)v)->header;
            HLock((Handle)elem);
            s = *(unsigned char **)elem;
            PutChars(s + 1, s[0]);
            SessionPutChar(tokAssign);
            HUnlock((Handle)elem);
        }
        if (v->flags & vfFnLeftArg) {
            elem = (APLValueHandle)((APLFunction *)v)->header;
            HLock((Handle)elem);
            s = *(unsigned char **)elem;
            s += (unsigned char)(s[0] + 1);
            PutChars(s + 1, s[0]);
            SessionPutChar(tokSpace);
            HUnlock((Handle)elem);
        }
        elem = (APLValueHandle)v->name;
        HLock((Handle)elem);
        PutChars(*(TokenByte **)elem, GetHandleSize((Handle)elem));
        HUnlock((Handle)elem);
        if (count == 0)
            break;
        elem = (APLValueHandle)((APLFunction *)v)->header;
        HLock((Handle)elem);
        if (v->flags & vfFnRightArg) {
            SessionPutChar(tokSpace);
            s = *(unsigned char **)elem;
            s += (unsigned char)(s[0] + 1);
            s += (unsigned char)(s[0] + 1);
            PutChars(s + 1, s[0]);
        }
        /* the rest of the header handle is the locals, ";A;B" */
        s = *(unsigned char **)elem;
        s += (unsigned char)(s[0] + 1);
        s += (unsigned char)(s[0] + 1);
        s += (unsigned char)(s[0] + 1);
        scratch = s - *(unsigned char **)elem;
        scratch = GetHandleSize((Handle)elem) - scratch;
        PutChars(s, scratch);
        HUnlock((Handle)elem);

        data = VData(*value);
        count -= 2;
        data += 8;                              /* skip locals and header: the lines */
        lineNo = 1;
        while (count-- != 0) {
            SessionPutChar(tokCR);
            if (numbering) {
                SessionPutChar(tokLBracket);
                lineNo++;
                NumToString(lineNo - 1, numStr);
                PutChars(numStr + 1, numStr[0]);
                SessionPutChar(tokRBracket);
                PutChars(kLinePad, (unsigned char)(3 - numStr[0]));
            }
            elem = *(APLValueHandle *)data;
            HLock((Handle)elem);
            PrintFunctionLine(VData(*elem), ValueCount(elem), 0);
            HUnlock((Handle)elem);
            data += 4;
        }
        if (numbering)
            PutChars(kFnTrailer, 6);
        break;

    default:                                    /* workspace, stacks */
        err = errNotInThisVersion;
        break;

    case tPict:
    case tPictureBits:
        /* BUG: the window is moved to the quad-PICT position only when it is
           created, and each size falls back to the picture's (at least 16) */
        gHitPart = 0;
        if (gPictWindow == NULL) {
            gPictWindow = GetNewWindow(328, &gPictWindowRec, (WindowPtr)-1);
            gPictWindowRec.windowKind = kMacAPLPicture;
            MoveWindow(gPictWindow, CurTask.quadPICT.left, CurTask.quadPICT.top, false);
        } else if (gPictBitmap == value) {
            /* already shown: just redraw */
            SetPort(gPictWindow);
            InvalRect(&gPictWindowRec.port.portRect);
            break;
        }
        SetPort(gPictWindow);
        if (gPictBitmap != NULL) {
            elem = gPictBitmap;
            gPictBitmap = NULL;
            DisposeIfTemp(elem);
        }
        gPictBitmap = value;
        if (type == tPict)
            SetWindowPic(gPictWindow, ((APLPictValue *)*value)->pic);
        else
            SetWindowPic(gPictWindow, NULL);
        width = CurTask.quadPICT.width;
        if (width == 0)
            width = VShape(*value)[1];
        if (width < 16)
            width = 16;
        scratch = CurTask.quadPICT.height;
        if (scratch == 0)
            scratch = VShape(*value)[0];
        if (scratch < 16)
            scratch = 16;
        SizeWindow(gPictWindow, width, scratch, false);
        if ((*value)->name != NULL) {
            numStr[0] = GetHandleSize((*value)->name);
            BlockMove(*(*value)->name, numStr + 1, numStr[0]);
            SetWTitle(gPictWindow, numStr);
        }
        ShowWindow(gPictWindow);
        InvalRect(&gPictWindowRec.port.portRect);
        break;

    case tBits:
        if (count == 0)
            break;
        scratch = 0;                            /* bit index */
        row = 0;
        for (;;) {
            for (col = cols; col-- != 0; ) {
                scratch++;
                PutChars(GetBit((BitMap *)data, scratch - 1) ? kBoolOne : kBoolZero, 2);
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = errAttention;
                    goto done;
                }
                if (err != errNone)
                    goto done;
            }
            count -= cols;
            if ((long)count <= 0)
                break;
            err = SessionPutChar(tokCR);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = SessionPutChar(tokCR);
            }
        }
        break;
    }
done:
    HUnlock((Handle)value);
    return err;
}

/* DisplayValue, then end the line (not after a picture). ($2D129E) */
APLError DisplayValueLine(void)
{
    APLError err;

    if ((err = DisplayValue()) != errNone)
        return err;
    if (gHitPart != 0)
        SessionPutChar(tokCR);
    return errNone;
}

/* Print a tokenized line as text. Name delimiters, alignment pads and the
   alternative parentheses are dropped; a constant %handle% is printed with
   DisplayValue (captured into a handle), in quotes when it is characters.
   Returns the output column of byte caretPos (for the error caret).
   ($2D12D0) */
long PrintFunctionLine(TokenByte *tokens, long len, long caretPos)
{
    Handle capture, savedCapture;
    APLValueHandle constant;
    TokenByte *end;
    long column, capturedLen, savedOutputMode;
    long caretLeft = caretPos;
    TokenCode tok;
    long isChar;
    APLError dispErr;

    capture = NewHandle(0);
    column = 0;
    end = tokens + len;
    while (tokens < end) {
        tok = *tokens++;
        /* BUG: a blank only where a delimiter is directly followed by & or %;
           a constant's closing % is skipped with its handle and never tested,
           and the @ pad hides the delimiter */
        if ((tok == tokName || tok == tokConst) && (*tokens == tokName || *tokens == tokConst)) {
            SessionPutChar(tokSpace);
            if (caretLeft > 0)
                column++;
        }
        /* BUG: & and @ are skipped without counting, so the caret drifts */
        if (tok == tokPad || tok == tokName || tok == tokAltLParen || tok == tokAltRParen)
            continue;
        if (tok == tokComment) {
            if (tokens >= end)
                continue;                       /* the closing lamp is dropped */
            SessionPutChar(tokSpace);
            if (caretLeft > 0)
                column++;
        }
        if (tok != tokConst) {
            SessionPutChar(tok);
            if (caretLeft > 0) {
                caretLeft--;
                column++;
            }
            continue;
        }

        /* BUG: an embedded quote is not doubled, and numbers come out with
           quad-PP digits */
        constant = *(APLValueHandle *)tokens;
        isChar = (*constant)->type == tChar;
        if (isChar) {
            SessionPutChar(tokQuote);
            if (caretLeft > 0)
                column++;
        }
        savedOutputMode = CurTask.outputMode;
        savedCapture = CurTask.captureHandle;
        CurTask.outputMode = 6;
        CurTask.captureHandle = capture;
        PushValue(constant);
        dispErr = DisplayValue();
        PopValue(&constant);
        CurTask.outputMode = savedOutputMode;
        CurTask.captureHandle = savedCapture;
        if (dispErr != errNone) {
            DisposeHandle(capture);
            return column;
        }
        capturedLen = GetHandleSize(capture);
        HLock(capture);
        PutChars((TokenByte *)*capture, capturedLen);
        HUnlock(capture);
        SetHandleSize(capture, 0);
        if (caretLeft > 0)
            column += capturedLen;
        if (isChar) {
            SessionPutChar(tokQuote);
            if (caretLeft > 0)
                column++;
        }
        tokens += 5;                            /* the handle and the closing % */
        if (caretLeft > 0)
            caretLeft -= 6;
    }
    DisposeHandle(capture);
    return column;
}

/* Print the names in a symbol table, one per line. ($2D155E) */
APLError DumpSymbolTable(SymbolTableHandle table)
{
    SymbolTable *tbl;
    struct SymEntry *entry;
    APLValue *v;
    long count;
    APLError err;

    PutChars(kSymTabHead, 15);
    HLock((Handle)table);
    tbl = *table;
    count = tbl->count;
    entry = tbl->entries;
    while (count-- != 0) {
        HLock((Handle)entry->value);
        v = *entry->value;
        HLock(v->name);
        PutChars((TokenByte *)*v->name, GetHandleSize(v->name));
        SessionPutChar(tokCR);
        HUnlock(v->name);
        HUnlock((Handle)entry->value);
        entry++;
        if ((err = DoOneEvent()) != errNone) {
            HUnlock((Handle)table);
            return err;
        }
    }
    PutChars(kSymTabTail, 14);
    HUnlock((Handle)table);
    return errNone;
}
