/* CODE 45 (value display: UIntToRadixStr, FormatExtended, DisplayValue, DisplayValueLine,
 * PrintFunctionLine, DumpSymbolTable) in the form Consulair Mac C 5.02 compiles into
 * MacAPL's exact bytes: all 5748 bytes of the segment (six functions, the two pieces of
 * library assembly between the first two, and the nine string literals), the compiler's
 * bytes identical and the 815 bytes in 350 fields the linker fills in consistent.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE45.c 45
 *
 * Same behaviour as src/CODE45_display.c, bugs included. What the exact form showed:
 *  - $00B4 and $00C2 are not compiled C: $00C2 is word for word Consulair's strncpy from
 *    StdStr.Asm (MOVE.L D0,A1 ... SUB #1,D2 / BLT with a word displacement), $00B4 a
 *    7-instruction FOB2D glue taking (x, &dec, &form) in D0-D2. They sit inside
 *    the segment between UIntToRadixStr and FormatExtended, so they are written here as an
 *    #asm block after UIntToRadixStr's last statement (its epilogue comes after the first
 *    return, so nothing follows the final bra);
 *  - UIntToRadixStr tests value >= 0 && value < (unsigned short)radix (the never-taken
 *    bcs after move.l is the unsigned ">= 0");
 *  - FormatExtended's keepZeros is a short (src/: long, cast at each use); there is a local
 *    copy of pp (A6-$30), and the recursive call gets the copy; locals from A6-$28 are
 *    point, p, the copy, sign, i, pos, pointPos, dec, form (src/ lists them in reverse);
 *  - Leptonic's decimal record is 24 bytes: the sign is tested as a 16-bit word,
 *    dec.sgn & 0xFF00, and the digit count is a signed char (ext.w), text[19];
 *  - the formatting after num2dec is the default case of the switch on the first digit:
 *    the bodies are in the order '?', 'N'/'n', 'I'/'i', '0' (which falls into default),
 *    default; the special cases break out of the switch (no goto), and the last case has
 *    no break (a break adds a second jmp); "if (general) if (exp <= digits && exp >= -3)"
 *    is two ifs; the comparisons are written (pointPos = -dec.exp) >= dec.sig.length and
 *    p - point < digits (the other order swaps the cmp operands);
 *  - DisplayValue keeps data in a register (A4; the compiler saves it around every call
 *    and trap, and reads it back from the saved slot for arguments), and the header
 *    pointer s of src/ is the same variable; the case bodies are in the source order
 *    tBits, tNested, tChar, tTokens, tInt, tByteBool, tFloat, tFunction, tSymbolTable,
 *    tPict/tPictureBits, default (err = 17, no break);
 *  - one signed long (col) is the column counter and the number width, one (pad) the
 *    padding counter of both the integer and the float loops; numbering doubles as the
 *    picture width and scratch as its height (SizeWindow reads their low words); count,
 *    rank, row and colWidth are signed, cols and rowsPerPlane unsigned; the frame has an
 *    unused long after rank, 30 unused bytes after sign and two unused longs at the end;
 *  - the 0/1 values are conditionals, numbering = gPrintPortOrVRFlag ? 1 : 0,
 *    (sign == '-' ? 1 : 0), (*constant)->type == 1 ? 1 : 0 (a bare comparison compiles to
 *    seq/neg); the float padding is pad = colWidth - (...); pad -= CStrLen(numStr);
 *  - the header flags are bit fields at +4 (btst #2/#1/#0); GetNewWindow takes -1L (a
 *    plain -1 is pea -1.w); VData is (unsigned char *)p + 0x10 + ...: casting a char *
 *    result instead adds a movea through A0;
 *  - PrintFunctionLine's tok is a register long (D6) and also holds the "constant is
 *    characters" flag; caretPos itself counts down (no caretLeft copy); the delimiter test
 *    is two nested ifs, each with a || pair; DisposHandle is the trap spelling.
 * The declarations below are only what CODE 45 needs, with the binary's offsets
 * (tChar 1, tInt 2, tFloat 3, tByteBool 4, tTokens 5, tNested 6, tSymbolTable 7,
 * tFunction 8, tPict 12, tBits 13, tPictureBits 14, errAttention 13,
 * errNotInThisVersion 17).
 */
typedef char *Ptr;
typedef char **Handle;
typedef char *WindowPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct WindowRecord {
    char pad0[0x10];
    Rect portRect;                      /* +$10 */
    char pad1[0x6C - 0x18];
    short windowKind;                   /* +$6C */
    char pad2[0x9C - 0x6E];
} WindowRecord;
typedef struct decimal {
    short sgn;                          /* the sign in the high byte */
    short exp;                          /* +$2 */
    struct { char length, text[19]; } sig;   /* +$4 */
} decimal;
typedef struct decform { char style, unused; short digits; } decform;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned flag6 : 1;
    unsigned flag5 : 1;
    unsigned flag4 : 1;
    unsigned flag3 : 1;
    unsigned fnResult : 1;              /* bit 2 */
    unsigned fnRightArg : 1;            /* bit 1 */
    unsigned fnLeftArg : 1;             /* bit 0 */
    Handle name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    unsigned long shape[1];             /* +$10 */
} APLValue, **APLValueHandle;
typedef struct APLFunction { char hdr[0x18]; Handle header; } APLFunction;
typedef struct APLPictValue { char hdr[0x18]; Handle pic; } APLPictValue;
typedef struct SymEntry { APLValueHandle value; unsigned long key; } SymEntry;
typedef struct SymbolTable {
    char hdr[0x10];
    long count;                         /* +$10 */
    SymEntry entries[1];                /* +$14 */
} SymbolTable, **SymbolTableHandle;
struct TaskRecord {
    char pad0[0xAC];
    long outputMode;                    /* +$AC */
    char pad1[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad2[0x14C - 0xD4];
    long quadPP;                        /* +$14C */
    char pad3[0x16E - 0x150];
    short pictTop, pictLeft, pictHeight, pictWidth;   /* +$16E */
    char pad4[0x19A - 0x176];
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern short gHitPart;
extern char gErrorJustReported;
extern Ptr gPrintPortOrVRFlag;
extern WindowPtr gPictWindow;
extern WindowRecord gPictWindowRec;
extern APLValueHandle gPictBitmap;
extern char gElemSize[16];
extern long PeekValue();
extern long PushValue();
extern long PopValue();
extern long ValueCount();
extern long PutChar();
extern long PutChars();
extern long DoOneEvent();
extern long GetBit();
extern long CStrLen();
extern long DisposeIfTemp();
long PrintFunctionLine();
long DumpSymbolTable();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((unsigned char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

char *UIntToRadixStr(dst, value, radix)
char *dst;
unsigned long value;
short radix;
{
    if (value >= 0 && value < (unsigned short)radix) {
        *dst = value < 10 ? value + '0' : value - 10 + 'A';
        return dst + 1;
    }
    dst = UIntToRadixStr(dst, value / (unsigned short)radix, radix);
    return UIntToRadixStr(dst, value % (unsigned short)radix, radix);
#asm
X2Dec
	MOVE.L	D2,-(A7)
	MOVE.L	D0,-(A7)
	MOVE.L	D1,-(A7)
	MOVE.W	#$B,-(A7)
	DC.W	$A9EB
	RTS
StrNCopy
	MOVEA.L	D0,A1
	MOVEA.L	D1,A0
	ANDI.W	#$7FFF,D2
SNCLoop
	SUBQ.W	#1,D2
	BLT	SNCDone
	MOVE.B	(A0),(A1)+
	BEQ.S	SNCLoop
	ADDQ.W	#1,A0
	BRA.S	SNCLoop
SNCDone
	MOVEA.L	D0,A0
	RTS
#endasm
}

char FormatExtended(pp, x, expChar, general, digits, plusSign, spaceSign, keepZeros)
char **pp;
extended *x;
char expChar;
char general;
short digits;
short plusSign;
short spaceSign;
short keepZeros;
{
    char *point;
    char *p;
    char **ppSave;
    char sign;
    short i;
    short pos;
    short pointPos;
    decimal dec;
    decform form;

    ppSave = pp;
    p = *pp;
    if (expChar) {
        form.style = 0;
        form.digits = digits + 1;
    } else {
        form.style = 1;
        form.digits = digits;
    }
    X2Dec(x, &dec, &form);
    sign = 0;
    if (dec.sgn & 0xFF00)
        sign = '-';
    else if (plusSign)
        sign = '+';
    else if (spaceSign)
        sign = ' ';
    switch (dec.sig.text[0]) {
    case '?':
        *p++ = '?';
        break;
    case 'N':
    case 'n':
        StrNCopy(p, "NAN(", 4);
        p += 4;
        p = UIntToRadixStr(p, ((unsigned char *)x)[3], 10);
        *p++ = ')';
        break;
    case 'I':
    case 'i':
        StrNCopy(p, "INF", 3);
        p += 3;
        break;
    case '0':
        dec.exp = 0;
        dec.sig.length = 1;
    default:
        point = 0;
        if (expChar) {
            pointPos = dec.sig.length;
            dec.exp += pointPos - 1;
            if (general)
                if (dec.exp <= digits && dec.exp >= -3)
                    return FormatExtended(ppSave, x, 0, general, digits - dec.exp, plusSign,
                                          spaceSign, keepZeros);
            *p++ = dec.sig.text[0];
            i = 1;
        } else {
            if ((pointPos = -dec.exp) >= dec.sig.length) {
                *p++ = '0';
                *p++ = '.';
                point = p;
                while (dec.sig.length < pointPos) {
                    *p++ = '0';
                    pointPos--;
                }
                pointPos++;
            }
            i = 0;
        }
        for (pos = dec.sig.length; ; pos--) {
            if (pos == pointPos) {
                *p++ = '.';
                point = p;
            }
            if (dec.sig.length <= i)
                break;
            *p++ = dec.sig.text[i];
            i++;
        }
        if (!point) {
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
                    point--;
            } else {
                while (p - point < digits)
                    *p++ = '0';
            }
            if (point)
                p = point + digits;
        }
        if (expChar) {
            *p++ = expChar;
            if (dec.exp >= 0)
                *p++ = '+';
            else {
                *p++ = '-';
                dec.exp = -dec.exp;
            }
            if (dec.exp <= 9)
                *p++ = '0';
            p = UIntToRadixStr(p, dec.exp, 10);
        }
    }
    *pp = p;
    return sign;
}

long DisplayValue()
{
    APLValueHandle value;
    APLValueHandle elem;
    APLValue *v;
    long err;
    unsigned long type;
    long rank;
    long unused1;
    long lineNo;
    long elemSize;
    long count;
    long numbering;
    short digits;
    unsigned char numStr[54];
    char *p;
    char sign;
    char unused2[30];
    unsigned long cols;
    unsigned long rowsPerPlane;
    long col;
    long row;
    long colWidth;
    long pad;
    long scratch;
    long unused3;
    long unused4;
    register unsigned char *data;

    err = PeekValue(&value, 0);
    if (err)
        return err;
    gHitPart = -1;
    HLock(value);
    v = *value;
    type = v->type;
    rank = v->rank;
    if (rank == 0) {
        rowsPerPlane = 1;
        cols = 1;
    } else {
        cols = v->shape[rank - 1];
        if (rank == 1)
            rowsPerPlane = 1;
        else
            rowsPerPlane = v->shape[rank - 2];
    }
    elemSize = gElemSize[type];
    count = ValueCount(value);
    data = VData(v);
    switch (type) {
    case 13:
        if (count == 0)
            break;
        scratch = 0;
        row = 0;
        for (;;) {
            col = cols;
            while (col--) {
                PutChars(GetBit(data, scratch++) ? " 1" : " 0", 2);
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = 13;
                    goto done;
                }
                if (err)
                    goto done;
            }
            count -= cols;
            if (count <= 0)
                break;
            err = PutChar(13);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = PutChar(13);
            }
        }
        break;
    case 6:
        while (count--) {
            elem = *(APLValueHandle *)data;
            data += elemSize;
            if (elem) {
                err = PushValue(elem);
                if (err)
                    goto done;
                err = DisplayValue();
                if (err)
                    goto done;
                err = PopValue(&elem);
                if (err)
                    goto done;
            }
            err = DoOneEvent();
            if (gErrorJustReported) {
                err = 13;
                goto done;
            }
            if (err)
                goto done;
        }
        break;
    case 1:
        if (count == 0)
            break;
        row = 0;
        for (;;) {
            err = PutChars(data, count < cols ? count : cols);
            count -= cols;
            if (count <= 0)
                break;
            data += cols;
            err = PutChar(13);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = PutChar(13);
            }
            err = DoOneEvent();
            if (err)
                goto done;
            if (gErrorJustReported) {
                err = 13;
                goto done;
            }
        }
        break;
    case 5:
        if (count == 0)
            break;
        PrintFunctionLine(data, count, 0);
        break;
    case 2:
        if (count == 0)
            break;
        colWidth = 1;
        if (rank > 1) {
            for (row = 0; row < count; row++) {
                scratch = *(long *)data;
                if (scratch < 0)
                    scratch = -scratch;
                data += 4;
                col = 1;
                if (scratch < 0)
                    col++;
                while (scratch /= 10)
                    col++;
                if (col > colWidth)
                    colWidth = col;
            }
        }
        data = VData(*value);
        row = 0;
        for (;;) {
            for (col = cols; col; ) {
                NumToString(*(long *)data, numStr);
                data += 4;
                if (numStr[1] == '-')
                    numStr[1] = 0xAA;
                for (pad = colWidth; numStr[0] < pad; pad--)
                    PutChar(' ');
                PutChars(numStr + 1, numStr[0]);
                if (--col == 0)
                    break;
                PutChar(' ');
                err = DoOneEvent();
                if (err)
                    goto done;
                if (gErrorJustReported) {
                    err = 13;
                    goto done;
                }
            }
            count -= cols;
            if (count <= 0)
                break;
            err = PutChar(13);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = PutChar(13);
            }
        }
        break;
    case 4:
        if (count == 0)
            break;
        row = 0;
        for (;;) {
            col = cols;
            while (col--) {
                PutChars(*data ? " 1" : " 0", 2);
                data++;
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = 13;
                    goto done;
                }
                if (err)
                    goto done;
            }
            count -= cols;
            if (count <= 0)
                break;
            err = PutChar(13);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = PutChar(13);
            }
        }
        break;
    case 3:
        if (count == 0)
            break;
        digits = CurTask.quadPP - 1;
        colWidth = 1;
        if (rank > 1) {
            for (row = 0; row < count; row++) {
                p = (char *)numStr;
                sign = FormatExtended(&p, (extended *)data, 'E', -1, digits, 0, 0, 0);
                col = p - (char *)numStr;
                if (sign != ' ')
                    col++;
                if (col > colWidth)
                    colWidth = col;
                data += 10;
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = 13;
                    goto done;
                }
                if (err)
                    goto done;
            }
        }
        data = VData(*value);
        row = 0;
        for (;;) {
            for (col = cols; col; ) {
                p = (char *)numStr;
                sign = FormatExtended(&p, (extended *)data, 'E', -1, digits, 0, 0, 0);
                if (sign == '-')
                    PutChar(0xAA);
                *p = 0;
                data += 10;
                pad = colWidth - (sign == '-' ? 1 : 0);
                pad -= CStrLen(numStr);
                for (; pad > 0; pad--)
                    PutChar(' ');
                for (p = (char *)numStr; *p; p++)
                    if (*p == '-')
                        *p = 0xAA;
                PutChars(numStr, CStrLen(numStr));
                if (--col == 0)
                    break;
                PutChar(' ');
                err = DoOneEvent();
                if (gErrorJustReported) {
                    err = 13;
                    goto done;
                }
                if (err)
                    goto done;
            }
            count -= cols;
            if (count <= 0)
                break;
            err = PutChar(13);
            if (++row >= rowsPerPlane) {
                row = 0;
                err = PutChar(13);
            }
        }
        break;
    case 8:
        numbering = gPrintPortOrVRFlag ? 1 : 0;
        if (numbering)
            PutChars("    \251", 5);
        if (v->fnResult) {
            elem = (APLValueHandle)((APLFunction *)v)->header;
            HLock(elem);
            data = *(unsigned char **)elem;
            PutChars(data + 1, data[0]);
            PutChar(0xD2);
            HUnlock(elem);
        }
        if (v->fnLeftArg) {
            elem = (APLValueHandle)((APLFunction *)v)->header;
            HLock(elem);
            data = *(unsigned char **)elem;
            data += (unsigned char)(data[0] + 1);
            PutChars(data + 1, data[0]);
            PutChar(' ');
            HUnlock(elem);
        }
        elem = (APLValueHandle)v->name;
        HLock(elem);
        PutChars(*elem, GetHandleSize(elem));
        HUnlock(elem);
        if (count == 0)
            break;
        elem = (APLValueHandle)((APLFunction *)v)->header;
        HLock(elem);
        if (v->fnRightArg) {
            PutChar(' ');
            data = *(unsigned char **)elem;
            data += (unsigned char)(data[0] + 1);
            data += (unsigned char)(data[0] + 1);
            PutChars(data + 1, data[0]);
        }
        data = *(unsigned char **)elem;
        data += (unsigned char)(data[0] + 1);
        data += (unsigned char)(data[0] + 1);
        data += (unsigned char)(data[0] + 1);
        scratch = data - *(unsigned char **)elem;
        scratch = GetHandleSize(elem) - scratch;
        PutChars(data, scratch);
        HUnlock(elem);
        data = VData(*value);
        count -= 2;
        data += 8;
        lineNo = 1;
        while (count--) {
            PutChar(13);
            if (numbering) {
                PutChar('[');
                NumToString(lineNo++, numStr);
                PutChars(numStr + 1, numStr[0]);
                PutChar(']');
                PutChars("   ", (unsigned char)(3 - numStr[0]));
            }
            elem = *(APLValueHandle *)data;
            HLock(elem);
            PrintFunctionLine(VData(*elem), ValueCount(elem), 0);
            HUnlock(elem);
            data += 4;
        }
        if (numbering)
            PutChars("\r    \251", 6);
        break;
    case 7:
        DumpSymbolTable(value);
        break;
    case 12:
    case 14:
        gHitPart = 0;
        if (!gPictWindow) {
            gPictWindow = (WindowPtr)GetNewWindow(328, &gPictWindowRec, -1L);
            gPictWindowRec.windowKind = 0x86;
            MoveWindow(gPictWindow, CurTask.pictLeft, CurTask.pictTop, 0);
        } else if (gPictBitmap == value) {
            SetPort(gPictWindow);
            InvalRect(&gPictWindowRec.portRect);
            break;
        }
        SetPort(gPictWindow);
        if (gPictBitmap) {
            elem = gPictBitmap;
            gPictBitmap = 0;
            DisposeIfTemp(elem);
        }
        gPictBitmap = value;
        if (type == 12)
            SetWindowPic(gPictWindow, ((APLPictValue *)*value)->pic);
        else
            SetWindowPic(gPictWindow, 0);
        numbering = CurTask.pictWidth;
        if (!numbering)
            numbering = (*value)->shape[1];
        if (numbering < 16)
            numbering = 16;
        scratch = CurTask.pictHeight;
        if (!scratch)
            scratch = (*value)->shape[0];
        if (scratch < 16)
            scratch = 16;
        SizeWindow(gPictWindow, numbering, scratch, 0);
        if ((*value)->name) {
            numStr[0] = GetHandleSize((*value)->name);
            BlockMove(*(*value)->name, numStr + 1, numStr[0]);
            SetWTitle(gPictWindow, numStr);
        }
        ShowWindow(gPictWindow);
        InvalRect(&gPictWindowRec.portRect);
        break;
    default:
        err = 17;
    }
done:
    HUnlock(value);
    return err;
}

long DisplayValueLine()
{
    long err;

    err = DisplayValue();
    if (err)
        return err;
    if (gHitPart)
        PutChar(13);
    return 0;
}

long PrintFunctionLine(tokens, len, caretPos)
unsigned char *tokens;
long len;
long caretPos;
{
    unsigned char *end;
    long dispErr;
    long column;
    long savedOutputMode;
    long capturedLen;
    APLValueHandle constant;
    Handle capture;
    Handle savedCapture;
    register long tok;

    capture = (Handle)NewHandle(0);
    column = 0;
    end = tokens + len;
    while (tokens < end) {
        tok = *tokens++;
        if (tok == '&' || tok == '%')
            if (*tokens == '&' || *tokens == '%') {
                PutChar(' ');
                if (caretPos > 0)
                    column++;
            }
        if (tok == '@' || tok == '&' || tok == 0x83 || tok == 0x84)
            continue;
        if (tok == 0xC7) {
            if (tokens >= end)
                continue;
            PutChar(' ');
            if (caretPos > 0)
                column++;
        }
        if (tok != '%') {
            PutChar(tok);
            if (caretPos > 0) {
                caretPos--;
                column++;
            }
            continue;
        }
        constant = *(APLValueHandle *)tokens;
        tok = (*constant)->type == 1 ? 1 : 0;
        if (tok) {
            PutChar('\'');
            if (caretPos > 0)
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
        if (dispErr) {
            DisposHandle(capture);
            return column;
        }
        capturedLen = GetHandleSize(capture);
        HLock(capture);
        PutChars(*capture, capturedLen);
        HUnlock(capture);
        SetHandleSize(capture, 0);
        if (caretPos > 0)
            column += capturedLen;
        if (tok) {
            PutChar('\'');
            if (caretPos > 0)
                column++;
        }
        tokens += 5;
        if (caretPos > 0)
            caretPos -= 6;
    }
    DisposHandle(capture);
    return column;
}

long DumpSymbolTable(table)
SymbolTableHandle table;
{
    SymbolTable *tbl;
    long count;
    long err;
    SymEntry *entry;
    APLValue *v;

    PutChars("[Symbol table]\r", 15);
    HLock(table);
    tbl = *table;
    count = tbl->count;
    entry = tbl->entries;
    while (count--) {
        HLock(entry->value);
        v = *entry->value;
        HLock(v->name);
        PutChars(*v->name, GetHandleSize(v->name));
        PutChar(13);
        HUnlock(v->name);
        HUnlock(entry->value);
        entry++;
        err = DoOneEvent();
        if (err) {
            HUnlock(table);
            return err;
        }
    }
    PutChars("[End of table]", 14);
    HUnlock(table);
    return 0;
}
