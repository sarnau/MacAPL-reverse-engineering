/* CODE 22 (the function compiler CompileFunctionText and the system functions quad-FX,
 * NC, EDIT, DUMP, MAC, DL, RESET, STOP, TRACE, LOCK, HIDE, EX, CR, VR, NL and the SV*
 * stubs) in the form Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 9870
 * bytes of the segment (21 functions, the three pooled string literals and the 10-byte
 * extended 60.0 after them), the compiler's bytes identical and the 1178 bytes in 495
 * fields the linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE22.c 22
 *
 * Same behaviour as src/CODE22_sysfuncs.c, bugs included (the unchecked PeekValue
 * results, quad-FX's 0-based row, the header and matrix quirks, quad-STOP/TRACE
 * unlocking A instead of the name and writing through the undereferenced handle, ...):
 * the exact form confirms them as written. What the exact form showed:
 *  - CompileFunctionText's locals, from A6-$1C in declaration order: fn, t, ch, end, p,
 *    start, an unused long, err, lineNo, len, a long that is cleared and never read, a
 *    struct of five one-bit fields (hasResult bit 7 ... locals bit 3, cleared from bit 3
 *    up: 'hdrState' is a bit field), resultName, leftName, fnName, rightName, localName
 *    (written, never read), the five length bytes, lineText, var, context, isMatrix,
 *    width, left, localsText; none is register;
 *  - one handle (var) is the local's value, the header handle ((*fn)->header = var after
 *    var = NewHandle(0)) and the tokenized line; lineText is also the label value; the
 *    byte localLen doubles as the "still in a label" flag of the line loop (-1 / 0);
 *  - the header loop is if (gCharClass[ch] & 1) { ... } else { err = 6; goto finish; },
 *    every branch inside ending in 'continue'; the X F Y name shift is the then-branch of
 *    if (rightLen) (src/ has the opposite test); ch = left ? *p : CR is an if/else
 *    statement; the locals' skip test is 'left && ch != 13' (an && whose last term is
 *    != chains in the flags; one ending in == or a relation is materialised in D0.b);
 *  - PtrToHand is the two-argument trap form that returns the handle:
 *    (*fn)->name = PtrToHand(fnName, fnNameLen) (the three-argument call is refused);
 *  - src/'s static kZeroLenByte is the string literal "\0" (two bytes after ";", before
 *    "\r"), reached by lea d16(PC); the line loop is for (;;) with three breaks; the
 *    result store is two nested ifs, if (!err) if (fnOut) *fnOut = fn;
 *  - a switch's last case has no break when one jump follows it (quad-NC's and
 *    NLCollectFromSymtab's default); NLCollectFromSymtab's cases are in the source order
 *    tFunction, tInt (if (..) { cls = 1; break; } falling into) tChar/tFloat/tByteBool,
 *    default; quad-DL's are tInt, tByteBool, tFloat, default;
 *  - quad-DUMP has dead code after its 'return 23;': err = PopAndDispose(); return err;
 *    (the 16 bytes at $1058 that src/ leaves out);
 *  - quad-MAC: code and result are register variables (A4, A3) and their addresses go to
 *    PeekValue/NewValue, which therefore fill the copies Consulair pushes around each call
 *    (src/'s bug confirmed). One long (A6-$10) holds the entry address and D0; the call is
 *    an #asm block: NOP, MOVEM.L D1-D7/A0-A6,-(A7), MOVE.L A0,-16(A6), JSR (A0), MOVEM.L
 *    (A7)+,D1-D7/A0-A6, MOVE.L D0,-16(A6);
 *  - quad-DL: ticks is unsigned (the 'ticks < 0' test is in the code, bcc), the cases are
 *    60 * *(long *)data, *data * 60 (signed char, muls.w) and rint(60.0 * x) (SANE's rint,
 *    the 60.0 a literal after the strings); locals err, delay, data, ticks, item;
 *  - quad-RESET has an unused long before item; quad-CR and VR one after err;
 *  - quad-STOP/TRACE: the rank argument is count ? (char)1 : (char)0; the VALUE ERROR
 *    path is 'if (err == 10) goto out;' (a forward jmp), the line handles are read as
 *    (*fn)->shape[lineNo + 2];
 *  - quad-CR/VR: the empty result is built inside if (err == 10) { empty: ... return } and
 *    the four type tests reach it with backward gotos (bra);
 *  - quad-LOCK/HIDE/EX: the flag is a plain char stored as -1 into the byte at +$10;
 *    EX's RemoveName test is folded, else if (err = RemoveName(..)) (tst.l D0), and
 *    removed = err ? 0 : -1;
 *  - quad-NL keeps each class in err; the last CR goes with i = --(*result)->size;
 *    SetHandleSize(result, i);
 *  - the value flags are bit fields: +4 temporary, hasChildren, locked, hidden, system,
 *    fnResult, fnRightArg, fnLeftArg (bits 7..0); +5 trace bit 5, stop bit 3, noValue
 *    bit 1; the error codes are plain numbers; DisposHandle is the trap spelling.
 * The declarations below are only what CODE 22 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef char *WindowPtr;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    unsigned hasChildren : 1;           /* bit 6 */
    unsigned locked : 1;                /* bit 5 */
    unsigned hidden : 1;                /* bit 4 */
    unsigned system : 1;                /* bit 3 */
    unsigned fnResult : 1;              /* bit 2 */
    unsigned fnRightArg : 1;            /* bit 1 */
    unsigned fnLeftArg : 1;             /* bit 0 */
    unsigned f2bit7 : 1;                /* +$5, bit 7 */
    unsigned f2bit6 : 1;
    unsigned trace : 1;                 /* bit 5 */
    unsigned f2bit4 : 1;
    unsigned stop : 1;                  /* bit 3 */
    unsigned f2bit2 : 1;
    unsigned noValue : 1;               /* bit 1 */
    unsigned permanent : 1;             /* bit 0 */
    Handle name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    long shape[1];                      /* +$10 */
} APLValue, **APLValueHandle;
typedef struct APLScalar {
    char hdr[0x10];
    char c;                             /* +$10 */
} APLScalar;
typedef struct APLFunction {
    char hdr[0x14];
    APLValueHandle locals;              /* +$14 */
    Handle header;                      /* +$18 */
} APLFunction;
typedef struct Workspace {
    char hdr[0x14];
    APLValueHandle symbols;             /* +$14 */
    APLValueHandle execStack;           /* +$18 */
} Workspace, **WorkspaceHandle;
typedef struct SymEntry {
    APLValueHandle value;
    long hash;
} SymEntry;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    WorkspaceHandle wsRoot;             /* +$0 */
    char pad0[0xAC - 0x4];
    long outputMode;                    /* +$AC */
    char pad1[0xD0 - 0xB0];
    Handle captureHandle;               /* +$D0 */
    char pad2[0x198 - 0xD4];
    unsigned flag7 : 1;                 /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 (TF_MODIFIED) */
    unsigned flag5 : 1;
    unsigned flag4 : 1;
    unsigned flag3 : 1;
    unsigned linePending : 1;           /* bit 2 (TF_LINE_PENDING) */
};
struct HeaderState {
    unsigned hasResult : 1;             /* bit 7 */
    unsigned bit6 : 1;
    unsigned bit5 : 1;
    unsigned bit4 : 1;
    unsigned locals : 1;                /* bit 3 */
};
extern short gCharClass[];
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern long gPrintPortOrVRFlag;
extern extended rint();
extern long NewValue();
extern long DefineName();
extern long TokenizeLine();
extern long DisposeValue();
extern long AppendData();
extern long PeekValue();
extern long PopAndDispose();
extern long PushValue();
extern long PopValue();
extern long LookupName();
extern long ValueCount();
extern long OpenEditWindow();
extern long PushExec();
extern long PopExec();
extern long ObjToInteger();
extern long RemoveName();
extern long DisplayValue();
extern long TextToCharMatrix();
extern long ElementPtr();
long NLCollectFromSymtab();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))
#define CurTask (gTasks[gCurTask])
#define Ticks (*(long *)0x16A)

long CompileFunctionText(text, fnOut, errLine, unused)
APLValueHandle text;
APLValueHandle *fnOut;
long *errLine;
long *unused;
{
    APLValueHandle fn;
    APLValue *t;
    unsigned char ch;
    unsigned char *end;
    unsigned char *p;
    unsigned char *start;
    long unused1;
    long err;
    long lineNo;
    long len;
    long unused2;
    struct HeaderState hdr;
    unsigned char *resultName;
    unsigned char *leftName;
    unsigned char *fnName;
    unsigned char *rightName;
    unsigned char *localName;
    unsigned char resultLen;
    unsigned char leftLen;
    unsigned char fnNameLen;
    unsigned char rightLen;
    unsigned char localLen;
    APLValueHandle lineText;
    APLValueHandle var;
    APLValueHandle context;
    long isMatrix;
    long width;
    long left;
    Handle localsText;

    hdr.locals = 0;
    hdr.bit4 = 0;
    hdr.bit5 = 0;
    hdr.bit6 = 0;
    hdr.hasResult = 0;
    localLen = 0;
    rightLen = 0;
    fnNameLen = 0;
    leftLen = 0;
    resultLen = 0;
    localsText = (Handle)NewHandle(0);
    if (!localsText)
        return 3;
    err = NewValue(&fn, 0L, 8, 1L, 2L);
    if (err) {
        DisposHandle(localsText);
        return err;
    }
    HLock(text);
    t = *text;
    isMatrix = t->rank == 2 ? -1 : 0;
    if (isMatrix)
        width = t->shape[1];
    else
        width = 0x7FFFFFFF;
    context = ((APLFunction *)*fn)->locals;
    end = (unsigned char *)t + t->size;
    lineNo = 0;
    p = (unsigned char *)VData(t);
    unused2 = 0;
    len = 0;
    start = p;
    left = width;

    while (left && p < end) {
        while (gCharClass[*p] & 0x80) {
            p++;
            left--;
        }
        ch = *p;
        if (ch == 13)
            break;
        if (!left)
            break;
        if (gCharClass[ch] & 1) {
            p++;
            start = p - 1;
            left--;
            len = 1;
            while (left && p < end) {
                if (!(gCharClass[*p] & 2))
                    break;
                len++;
                p++;
                left--;
            }
            while (gCharClass[*p] & 0x80) {
                p++;
                left--;
            }
            if (!left)
                ch = 13;
            else
                ch = *p;
            if (ch == 0xD2) {
                if (resultLen || leftLen || fnNameLen || rightLen || localLen) {
                    err = 6;
                    goto finish;
                }
                (*fn)->fnResult = 1;
                hdr.hasResult = 1;
                resultName = start;
                resultLen = len;
                p++;
                left--;
                continue;
            }
            if (hdr.locals) {
                localName = start;
                localLen = len;
                err = PtrAndHand(";", localsText, 1L);
                err = PtrAndHand(start, localsText, len);
                ch = *p;
                *p = 0;
                err = NewValue(&var, start, 1, 0L, 1L);
                *p = ch;
                if (left && ch != 13) {
                    p++;
                    left--;
                }
                err = DefineName(context, var, 0L, 0L);
                if (err)
                    goto finish;
                (*var)->noValue = 1;
                (*var)->system = 1;
                continue;
            }
            if (ch == ';') {
                hdr.locals = 1;
                p++;
                left--;
            }
            if (!fnNameLen) {
                fnName = start;
                fnNameLen = len;
                continue;
            }
            if (rightLen) {
                leftName = fnName;
                leftLen = fnNameLen;
                fnName = rightName;
                fnNameLen = rightLen;
                rightName = start;
                rightLen = len;
                continue;
            }
            rightName = start;
            rightLen = len;
            continue;
        } else {
            err = 6;
            goto finish;
        }
    }
    if (isMatrix)
        p += left;
    else
        p++;

    if (!fnNameLen) {
        err = 6;
        goto finish;
    }
    (*fn)->name = (Handle)PtrToHand(fnName, (long)fnNameLen);
    (*fn)->temporary = 0;
    var = (APLValueHandle)NewHandle(0);
    if (!var) {
        err = 3;
        goto finish;
    }
    ((APLFunction *)*fn)->header = (Handle)var;

    if (resultLen) {
        (*fn)->fnResult = 1;
        ch = resultName[resultLen];
        resultName[resultLen] = 0;
        err = NewValue(&var, resultName, 1, 0L, 1L);
        resultName[resultLen] = ch;
        if (err)
            goto finish;
        err = DefineName(context, var, 0L, 0L);
        if (err)
            goto finish;
        (*var)->noValue = 1;
        (*var)->system = 1;
        (*var)->fnResult = 1;
        err = PtrAndHand(&resultLen, ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
        err = PtrAndHand(resultName, ((APLFunction *)*fn)->header, (long)resultLen);
        if (err) {
            err = 3;
            goto finish;
        }
    } else {
        err = PtrAndHand("\0", ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
    }

    if (leftLen) {
        (*fn)->fnLeftArg = 1;
        ch = leftName[leftLen];
        leftName[leftLen] = 0;
        err = NewValue(&var, leftName, 1, 0L, 1L);
        leftName[leftLen] = ch;
        if (err)
            goto finish;
        err = DefineName(context, var, 0L, 0L);
        if (err)
            goto finish;
        (*var)->noValue = 1;
        (*var)->system = 1;
        (*var)->fnLeftArg = 1;
        err = PtrAndHand(&leftLen, ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
        err = PtrAndHand(leftName, ((APLFunction *)*fn)->header, (long)leftLen);
        if (err) {
            err = 3;
            goto finish;
        }
    } else {
        err = PtrAndHand("\0", ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
    }

    if (rightLen) {
        (*fn)->fnRightArg = 1;
        ch = rightName[rightLen];
        rightName[rightLen] = 0;
        err = NewValue(&var, rightName, 1, 0L, 1L);
        rightName[rightLen] = ch;
        if (err)
            goto finish;
        err = DefineName(context, var, 0L, 0L);
        if (err)
            goto finish;
        (*var)->noValue = 1;
        (*var)->system = 1;
        (*var)->fnRightArg = 1;
        err = PtrAndHand(&rightLen, ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
        err = PtrAndHand(rightName, ((APLFunction *)*fn)->header, (long)rightLen);
        if (err) {
            err = 3;
            goto finish;
        }
    } else {
        err = PtrAndHand("\0", ((APLFunction *)*fn)->header, 1L);
        if (err) {
            err = 3;
            goto finish;
        }
    }

    HLock(localsText);
    err = PtrAndHand(*localsText, ((APLFunction *)*fn)->header, GetHandleSize(localsText));
    HUnlock(localsText);
    if (err) {
        err = 3;
        goto finish;
    }

    while (p < end) {
        left = width;
        lineNo++;
        while (gCharClass[*p] & 0x80) {
            p++;
            left--;
        }
        if (p >= end)
            break;
        start = p;
        len = 0;
        localLen = -1;
        for (;;) {
            ch = *p;
            if (ch == 13)
                break;
            if (p >= end)
                break;
            if (!left)
                break;
            if (localLen && ch == ':') {
                localLen = 0;
                *p = 0;
                err = NewValue(&lineText, start, 2, 0L, 1L);
                *p = ch;
                if (err)
                    goto finish;
                (*lineText)->shape[0] = lineNo;
                err = DefineName(context, lineText, 0L, 0L);
                if (err)
                    goto finish;
                (*lineText)->locked = 1;
                (*lineText)->system = 1;
            }
            if (localLen && !(gCharClass[ch] & 2))
                localLen = 0;
            p++;
            len++;
            left--;
        }
        if (isMatrix)
            p += left;
        else
            p++;
        err = NewValue(&lineText, 0L, 1, 1L, len);
        if (err)
            goto finish;
        HLock(lineText);
        BlockMove(start, VData(*lineText), len);
        (*lineText)->shape[0] = len;
        HUnlock(lineText);
        var = lineText;
        err = TokenizeLine(&var);
        if (err)
            goto finish;
        err = DisposeValue(lineText);
        if (err)
            goto finish;
        err = AppendData(fn, &var, 4L);
        if (err)
            goto finish;
        (*var)->temporary = 0;
    }
    CurTask.modified = 1;
finish:
    HUnlock(text);
    DisposHandle(localsText);
    if (!err)
        if (fnOut)
            *fnOut = fn;
    if (errLine)
        *errLine = lineNo;
    if (unused)
        *unused = 0;
    return err;
}

long SysFX(value)
APLValueHandle value;
{
    APLValueHandle arg;
    APLValueHandle result;
    APLValueHandle fn;
    long err;
    long errLine;
    long nameLen;

    err = PeekValue(&arg, 0L);
    if (err)
        return err;
    if ((*arg)->type != 1)
        return 12;
    if ((*arg)->rank != 2)
        return 8;
    err = CompileFunctionText(arg, &fn, &errLine, &nameLen);
    switch (err) {
    case 0:
        err = DefineName((*CurTask.wsRoot)->symbols, fn, 0L, 0L);
        if (err) {
            DisposeValue(fn);
            return err;
        }
        nameLen = GetHandleSize((*fn)->name);
        err = NewValue(&result, 0L, 1, 1L, nameLen);
        if (err)
            return err;
        (*result)->shape[0] = nameLen;
        HLock(result);
        HLock((*fn)->name);
        BlockMove(*(*fn)->name, VData(*result), nameLen);
        HUnlock(result);
        HUnlock((*fn)->name);
        break;
    case 4:
    case 5:
    case 6:
    case 22:
        err = NewValue(&result, 0L, 2, 0L, 1L);
        if (err)
            return err;
        (*result)->shape[0] = errLine;
        break;
    default:
        return err;
    }
    PopAndDispose();
    PushValue(result);
    return 0;
}

long SysNC(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle entry;
    APLValueHandle result;
    APLValue *v;
    long err;
    long nc;

    err = PeekValue(&name, 0L);
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank != 1)
        return 17;
    err = NewValue(&result, 0L, 2, 0L, 1L);
    if (err)
        return err;
    HLock(name);
    v = *name;
    err = LookupName(0L, VData(v), v->shape[0], &entry, 0L, 0L);
    if (err == 10)
        nc = 0;
    else if (err) {
        HUnlock(name);
        return err;
    } else {
        switch ((*entry)->type) {
        case 8:
            nc = 3;
            break;
        default:
            nc = 2;
        }
    }
    (*result)->shape[0] = nc;
    HUnlock(name);
    err = PopAndDispose();
    err = PushValue(result);
    return 0;
}

long SysEDIT(value)
APLValueHandle value;
{
    APLValueHandle text;
    APLValueHandle titleVal;
    long err;
    unsigned char title[256];

    err = PeekValue(&text, 1L);
    if (err)
        return err;
    err = PeekValue(&titleVal, 0L);
    if (err)
        return err;
    if ((*text)->type != 1)
        return 12;
    if ((*text)->rank > 1)
        return 17;
    err = OpenEditWindow(text);
    if (err)
        return err;
    HLock(titleVal);
    title[0] = ValueCount(titleVal);
    BlockMove(VData(*titleVal), title + 1, (long)title[0]);
    SetWTitle(FrontWindow(), title);
    HUnlock(titleVal);
    err = PopAndDispose();
    err = PopAndDispose();
    return err;
}

long SysDUMP(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle entry;
    long err;

    err = PeekValue(&name, 0L);
    if (err)
        return err;
    if ((*name)->type == 1) {
        HLock(name);
        err = LookupName(0L, VData(*name), ValueCount(name), &entry, 0L, 0L);
        HUnlock(name);
        if (!err)
            name = entry;
    } else if ((*name)->type == 2)
        if (!(*name)->rank)
            switch ((*name)->shape[0]) {
            case 1:
                name = (*CurTask.wsRoot)->symbols;
                break;
            }
    return 23;
    err = PopAndDispose();
    return err;
}

long SysMAC(value)
APLValueHandle value;
{
    long d0;
    long err;
    register APLValueHandle code;
    register APLValueHandle result;

    err = PeekValue(&code, 0L);
    if (err)
        return err;
    HLock(code);
    d0 = (long)VData(*code);
#asm
	NOP
	MOVEM.L	D1-D7/A0-A6,-(A7)
	MOVE.L	A0,-16(A6)
	JSR	(A0)
	MOVEM.L	(A7)+,D1-D7/A0-A6
	MOVE.L	D0,-16(A6)
#endasm
    HUnlock(code);
    err = NewValue(&result, 0L, 2, 0L, 1L);
    if (err)
        return err;
    (*result)->shape[0] = d0;
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long SysDL(value)
APLValueHandle value;
{
    long err;
    APLValueHandle delay;
    char *data;
    unsigned long ticks;
    ExecItem item;

    err = PeekValue(&delay, 0L);
    if (err)
        return err;
    if (ValueCount(delay) != 1)
        return 9;
    HLock(delay);
    data = VData(*delay);
    switch ((*delay)->type) {
    case 2:
        ticks = 60 * *(long *)data;
        break;
    case 4:
        ticks = *data * 60;
        break;
    case 3:
        ticks = rint(60.0 * *(extended *)data);
        break;
    default:
        return 12;
    }
    HUnlock(delay);
    if (ticks < 0)
        return 12;
    if (!ticks)
        return 0;
    item.code = -60;
    item.handle = 0;
    item.pos = Ticks + ticks;
    return PushExec(&item);
}

long SysRESET(value)
APLValueHandle value;
{
    long err;
    ExecItem item;

    while (!PopAndDispose())
        ;
    while (!PopExec(&item))
        ;
    CurTask.linePending = 0;
    return 0;
}

long SysSTOP(value)
APLValueHandle value;
{
    APLValueHandle lines;
    APLValueHandle name;
    APLValueHandle result;
    APLValueHandle origLines;
    APLValueHandle fn;
    APLValueHandle line;
    long err;
    long count;
    long lastLine;
    long lineNo;
    long i;
    unsigned char *dst;
    long *lineNums;

    err = PeekValue(&lines, 0L);
    if (err)
        return err;
    err = PeekValue(&name, 1L);
    if (err)
        return err;
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 8;
    if ((*lines)->rank > 1)
        return 8;
    count = ValueCount(lines);
    if (count) {
        origLines = lines;
        err = ObjToInteger(&lines);
        if (err)
            return err;
    }
    err = NewValue(&result, 0L, 4, count ? (char)1 : (char)0, count ? count : 1L);
    if (err)
        return err;
    if (count)
        (*result)->shape[0] = count;
    HLock(result);
    dst = (unsigned char *)VData((APLValue *)result);
    for (i = 0; i < count; i++)
        dst[i] = 0;
    if (!count)
        *dst = -1;
    HLock(name);
    err = LookupName(0L, VData(*name), ValueCount(name), &fn, 0L, 0L);
    HUnlock(lines);
    if (err == 10)
        goto stopOut;
    if (err) {
        DisposeValue(result);
        return err;
    }
    if ((*fn)->locked) {
        DisposeValue(result);
        return 25;
    }
    HLock(lines);
    dst = (unsigned char *)VData((APLValue *)result);
    lastLine = (*fn)->shape[0] - 2;
    lineNums = (long *)VData(*lines);
    for (lineNo = 1; lineNo <= lastLine; lineNo++) {
        line = (APLValueHandle)(*fn)->shape[lineNo + 2];
        (*line)->stop = 0;
        for (i = 0; i < count; i++) {
            if (lineNo == lineNums[i]) {
                (*line)->stop = 1;
                dst[i] = -1;
                break;
            }
        }
    }
stopOut:
    HUnlock(result);
    HUnlock(lines);
    if (origLines != lines)
        DisposeValue(lines);
    PopValue(&lines);
    PopValue(&name);
    PushValue(result);
    return err;
}

long SysTRACE(value)
APLValueHandle value;
{
    APLValueHandle lines;
    APLValueHandle name;
    APLValueHandle result;
    APLValueHandle origLines;
    APLValueHandle fn;
    APLValueHandle line;
    long err;
    long count;
    long lastLine;
    long lineNo;
    long i;
    unsigned char *dst;
    long *lineNums;

    err = PeekValue(&lines, 0L);
    if (err)
        return err;
    err = PeekValue(&name, 1L);
    if (err)
        return err;
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 8;
    if ((*lines)->rank > 1)
        return 8;
    count = ValueCount(lines);
    if (count) {
        origLines = lines;
        err = ObjToInteger(&lines);
        if (err)
            return err;
    }
    err = NewValue(&result, 0L, 4, count ? (char)1 : (char)0, count ? count : 1L);
    if (err)
        return err;
    if (count)
        (*result)->shape[0] = count;
    HLock(result);
    dst = (unsigned char *)VData((APLValue *)result);
    for (i = 0; i < count; i++)
        dst[i] = 0;
    if (!count)
        *dst = -1;
    HLock(name);
    err = LookupName(0L, VData(*name), ValueCount(name), &fn, 0L, 0L);
    HUnlock(lines);
    if (err == 10)
        goto traceOut;
    if (err) {
        DisposeValue(result);
        return err;
    }
    if ((*fn)->locked) {
        DisposeValue(result);
        return 25;
    }
    HLock(lines);
    dst = (unsigned char *)VData((APLValue *)result);
    lastLine = (*fn)->shape[0] - 2;
    lineNums = (long *)VData(*lines);
    for (lineNo = 1; lineNo <= lastLine; lineNo++) {
        line = (APLValueHandle)(*fn)->shape[lineNo + 2];
        (*line)->trace = 0;
        for (i = 0; i < count; i++) {
            if (lineNo == lineNums[i]) {
                (*line)->trace = 1;
                dst[i] = -1;
                break;
            }
        }
    }
traceOut:
    HUnlock(result);
    HUnlock(lines);
    if (origLines != lines)
        DisposeValue(lines);
    PopValue(&lines);
    PopValue(&name);
    PushValue(result);
    return err;
}

long SysLOCK(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle entry;
    APLValueHandle result;
    APLValue *v;
    long err;
    char flag;

    err = PeekValue(&name, 0L);
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 17;
    err = NewValue(&result, 0L, 4, 0L, 1L);
    if (err)
        return err;
    HLock(name);
    v = *name;
    err = LookupName(0L, VData(v), ValueCount(name), &entry, 0L, 0L);
    if (err == 10)
        flag = 0;
    else if (err) {
        HUnlock(name);
        return err;
    } else {
        flag = -1;
        (*entry)->locked = 1;
    }
    ((APLScalar *)*result)->c = flag;
    HUnlock(name);
    err = PopAndDispose();
    err = PushValue(result);
    return 0;
}

long SysHIDE(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle entry;
    APLValueHandle result;
    APLValue *v;
    long err;
    char flag;

    err = PeekValue(&name, 0L);
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 17;
    err = NewValue(&result, 0L, 4, 0L, 1L);
    if (err)
        return err;
    HLock(name);
    v = *name;
    err = LookupName(0L, VData(v), ValueCount(name), &entry, 0L, 0L);
    if (err == 10)
        flag = 0;
    else if (err) {
        HUnlock(name);
        return err;
    } else {
        flag = -1;
        (*entry)->hidden = 1;
    }
    ((APLScalar *)*result)->c = flag;
    HUnlock(name);
    err = PopAndDispose();
    err = PushValue(result);
    return 0;
}

long SysEX(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle entry;
    APLValueHandle result;
    APLValue *v;
    long err;
    char removed;
    APLValueHandle symtab;

    err = PeekValue(&name, 0L);
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 17;
    err = NewValue(&result, 0L, 4, 0L, 1L);
    if (err)
        return err;
    HLock(name);
    v = *name;
    err = LookupName(0L, VData(v), ValueCount(name), &entry, &symtab, 0L);
    if (err == 10)
        removed = 0;
    else if (err) {
        HUnlock(name);
        return err;
    } else if ((*entry)->system)
        removed = 0;
    else if ((*entry)->sysId)
        removed = 0;
    else if (err = RemoveName(symtab, entry, 0L))
        removed = 0;
    else {
        err = DisposeValue(entry);
        removed = err ? 0 : -1;
    }
    ((APLScalar *)*result)->c = removed;
    HUnlock(name);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

long SysCR(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle result;
    APLValueHandle fn;
    long err;
    long unused;
    long savedOutputMode;
    Handle savedCapture;

    err = PeekValue(&name, 0L);
    if (err)
        return err;
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 8;
    HLock(name);
    err = LookupName(0L, VData(*name), ValueCount(name), &fn, 0L, 0L);
    HUnlock(name);
    if (err == 10) {
crEmpty:
        err = NewValue(&result, 0L, 1, 2L, 0L);
        if (err)
            return err;
        (*result)->shape[1] = 0;
        (*result)->shape[0] = 0;
        PopAndDispose();
        err = PushValue(result);
        return err;
    }
    if (err)
        return err;
    if ((*fn)->type != 8)
        goto crEmpty;
    if ((*fn)->locked)
        goto crEmpty;
    if ((*fn)->noValue)
        goto crEmpty;
    if ((*fn)->sysId)
        goto crEmpty;
    err = NewValue(&result, 0L, 1, 1L, 0L);
    if (err)
        return err;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (Handle)result;
    err = PushValue(fn);
    err = DisplayValue();
    err = PopValue(&fn);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    (*result)->size = GetHandleSize(result);
    (*result)->shape[0] = GetHandleSize(result) - 20;
    err = TextToCharMatrix(result);
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long SysVR(value)
APLValueHandle value;
{
    APLValueHandle name;
    APLValueHandle result;
    APLValueHandle fn;
    long err;
    long unused;
    long savedOutputMode;
    long savedVRFlag;
    Handle savedCapture;

    err = PeekValue(&name, 0L);
    if (err)
        return err;
    if ((*name)->type != 1)
        return 12;
    if ((*name)->rank > 1)
        return 8;
    HLock(name);
    err = LookupName(0L, VData(*name), ValueCount(name), &fn, 0L, 0L);
    HUnlock(name);
    if (err == 10) {
vrEmpty:
        err = NewValue(&result, 0L, 1, 1L, 0L);
        if (err)
            return err;
        (*result)->shape[0] = 0;
        PopAndDispose();
        err = PushValue(result);
        return err;
    }
    if (err)
        return err;
    if ((*fn)->type != 8)
        goto vrEmpty;
    if ((*fn)->locked)
        goto vrEmpty;
    if ((*fn)->noValue)
        goto vrEmpty;
    if ((*fn)->sysId)
        goto vrEmpty;
    err = NewValue(&result, 0L, 1, 1L, 0L);
    if (err)
        return err;
    savedOutputMode = CurTask.outputMode;
    savedCapture = CurTask.captureHandle;
    savedVRFlag = gPrintPortOrVRFlag;
    CurTask.outputMode = 6;
    CurTask.captureHandle = (Handle)result;
    gPrintPortOrVRFlag = 1;
    err = PushValue(fn);
    err = DisplayValue();
    err = PopValue(&fn);
    CurTask.outputMode = savedOutputMode;
    CurTask.captureHandle = savedCapture;
    gPrintPortOrVRFlag = savedVRFlag;
    (*result)->size = GetHandleSize(result);
    (*result)->shape[0] = GetHandleSize(result) - 20;
    PopAndDispose();
    err = PushValue(result);
    return err;
}

long SysNL(value)
APLValueHandle value;
{
    APLValueHandle classes;
    APLValueHandle origClasses;
    APLValueHandle result;
    APLValueHandle fn;
    long *classPtr;
    long err;
    long count;
    long i;
    APLValueHandle execStack;
    ExecItem *item;
    APLValueHandle localSymtab;

    err = PeekValue(&classes, 0L);
    if (err)
        return err;
    origClasses = classes;
    err = ObjToInteger(&classes);
    if (err)
        return err;
    count = ValueCount(classes);
    if (!count) {
        err = 9;
        goto done;
    }
    HLock(classes);
    classPtr = (long *)VData(*classes);
    i = count;
    while (i--) {
        err = *classPtr++;
        if (err < 1 || err > 3) {
            err = 12;
            HUnlock(classes);
            goto done;
        }
    }
    HUnlock(classes);
    err = NewValue(&result, 0L, 1, 1L, 0L);
    if (err)
        goto done;
    (*result)->shape[0] = 0;
    execStack = (*CurTask.wsRoot)->execStack;
    HLock(execStack);
    i = ValueCount(execStack);
    ElementPtr(*execStack, &item, i - 1);
    while (i--) {
        fn = item->handle;
        if ((*fn)->hasChildren) {
            localSymtab = ((APLFunction *)*fn)->locals;
            err = NLCollectFromSymtab(result, localSymtab, classes);
            if (err) {
                HUnlock(execStack);
                goto done;
            }
        }
        item--;
    }
    HUnlock(execStack);
    err = NLCollectFromSymtab(result, (*CurTask.wsRoot)->symbols, classes);
    if (err)
        goto done;
    if ((*result)->shape[0]) {
        (*result)->shape[0]--;
        i = --(*result)->size;
        SetHandleSize(result, i);
    }
    err = TextToCharMatrix(result);
    if (err)
        goto done;
    PopAndDispose();
    err = PushValue(result);
done:
    if (classes != origClasses)
        DisposeValue(classes);
    return err;
}

long NLCollectFromSymtab(result, table, classes)
APLValueHandle result;
APLValueHandle table;
APLValueHandle classes;
{
    long *classList;
    SymEntry *sym;
    long err;
    long nClasses;
    long cls;
    long i;
    long count;
    Handle text;
    APLValueHandle v;

    HLock(classes);
    classList = (long *)VData(*classes);
    nClasses = ValueCount(classes);
    HLock(table);
    sym = (SymEntry *)VData(*table);
    count = ValueCount(table);
    while (count--) {
        v = (sym++)->value;
        if ((*v)->hidden)
            continue;
        if ((*v)->noValue)
            continue;
        switch ((*v)->type) {
        case 8:
            cls = 3;
            break;
        case 2:
            if (!(*v)->sysId && (*v)->system) {
                cls = 1;
                break;
            }
        case 1:
        case 3:
        case 4:
            cls = 2;
            break;
        default:
            cls = 0;
        }
        for (i = 0; i < nClasses; i++) {
            if (cls == classList[i]) {
                cls = 99;
                break;
            }
        }
        if (cls != 99)
            continue;
        text = (*v)->name;
        if (!text)
            continue;
        HLock(text);
        err = AppendData(result, *text, GetHandleSize(text));
        HUnlock(text);
        if (err)
            break;
        err = AppendData(result, "\r", 1L);
        if (err)
            break;
    }
    HUnlock(classes);
    HUnlock(table);
    return 0;
}

long SysSVO(value)
APLValueHandle value;
{
    return 17;
}

long SysSVC(value)
APLValueHandle value;
{
    return 17;
}

long SysSVR(value)
APLValueHandle value;
{
    return 17;
}

long SysSVQ(value)
APLValueHandle value;
{
    return 17;
}
