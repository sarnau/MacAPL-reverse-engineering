/* CODE 22 - the function compiler (CompileFunctionText) and the system
 * functions that work on names and functions: quad-FX, NC, EDIT, DUMP, MAC,
 * DL, RESET, STOP, TRACE, LOCK, HIDE, EX, CR, VR and NL, plus the
 * shared-variable stubs.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The Sys* handlers are called by CallSystemName with the system name's own
 * value object; only SysFX's caller-visible behaviour depends on the stack.
 * They take their arguments from the value stack (depth 0 = the right
 * argument for monadic forms, the left one for dyadic forms).
 */
#include "MacAPL.h"

static const unsigned char kZeroLenByte = 0;    /* "no such name" in the header record */

/* CompileFunctionText's header state */
enum {
    kHdrLocals = 0x08,      /* past the first ';': the names are locals */
    kHdrHasResult = 0x80    /* a "Z<-" was seen (set, never tested) */
};

/* Compile function text: a character matrix (one line per row) or a character
   vector with CR line ends. Line 0 is the header "[Z<-][X] F [Y][;L1;L2...]".
   Each header name and local becomes a variable in the function's locals;
   lines 1..n are tokenized and appended to the function value. ($160000) */
APLError CompileFunctionText(APLValueHandle text, APLFunctionHandle *fnOut, long *errLine, long *unused)
{
    APLFunctionHandle fn;
    SymbolTableHandle context;
    Handle localsText, header, nameH;
    APLValue *t;
    APLValueHandle var, label, lineText, tokens;
    TokenByte *p, *end, *start;
    /* (cleared only to quiet the compiler: the binary leaves them unset, and
       each is read only when its length byte is non-zero) */
    TokenByte *resultName = NULL, *leftName = NULL, *fnName = NULL, *rightName = NULL;
    unsigned char resultLen, leftLen, fnNameLen, rightLen, localLen, inLabel;
    unsigned char hdrState;
    TokenByte ch;
    long isMatrix, width, left, len, lineNo;
    APLError err;

    hdrState = 0;           /* (the binary clears bits 3 to 7; 0 to 2 are never used) */
    localLen = 0;
    rightLen = 0;
    fnNameLen = 0;
    leftLen = 0;
    resultLen = 0;
    if ((localsText = NewHandle(0)) == NULL)   /* the ";A;B" text of the locals */
        return errWSFull;
    if ((err = NewValue((APLValueHandle *)&fn, NULL, tFunction, 1, 2)) != errNone) {
        DisposeHandle(localsText);
        return err;
    }
    HLock((Handle)text);
    t = *text;
    isMatrix = (t->rank == 2) ? -1 : 0;
    if (isMatrix)
        width = VShape(t)[1];
    else
        width = 0x7FFFFFFF;
    context = (*fn)->locals;
    end = (TokenByte *)t + t->size;
    lineNo = 0;
    p = VData(t);
    /* (a long at A6-$42 is cleared here and never used) */
    len = 0;
    start = p;
    left = width;               /* characters left in this row */

    /* The header (line 0) */
    while (left != 0 && p < end) {
        /* BUG: the blank skips test only the blank class, not the row width,
           so left can go negative ($160132, $160212) */
        while (gCharClass[*p] & ccBlank) {
            p++;
            left--;
        }
        ch = *p;
        if (ch == tokCR)
            break;
        if (left == 0)
            break;
        if (!(gCharClass[ch] & ccNameStart)) {
            err = errSyntax;
            goto finish;
        }
        p++;
        start = p - 1;
        left--;
        len = 1;
        while (left != 0 && p < end && (gCharClass[*p] & ccNameChar)) {
            len++;
            p++;
            left--;
        }
        while (gCharClass[*p] & ccBlank) {
            p++;
            left--;
        }
        ch = (left == 0) ? tokCR : *p;

        if (ch == tokAssign) {
            /* the result name must come first */
            if (resultLen != 0 || leftLen != 0 || fnNameLen != 0 || rightLen != 0 || localLen != 0) {
                err = errSyntax;
                goto finish;
            }
            (*fn)->hdr.flags |= vfFnResult;
            hdrState |= kHdrHasResult;
            resultName = start;
            resultLen = (unsigned char)len;     /* header name lengths are stored in a byte */
            p++;
            left--;
        } else if (hdrState & kHdrLocals) {
            /* a local: append ";NAME" to the locals text and define it */
            localLen = (unsigned char)len;      /* (the binary also saves start, never read) */
            err = PtrAndHand(";", localsText, 1);
            err = PtrAndHand(start, localsText, len);
            /* BUG: the name ends where the blank skip stopped, so ";A ;B" declares
               "A " with the blank ($1602F6/$160302) */
            ch = *p;
            *p = 0;
            err = NewValue(&var, (char *)start, tChar, 0, 1);  /* BUG (new): error not checked ($160318) */
            *p = ch;
            /* BUG: the next character is skipped whatever it is, so ";A+B" declares A and B */
            if (left != 0 && ch != tokCR) {
                p++;
                left--;
            }
            if ((err = DefineName(context, var, NULL, NULL)) != errNone)
                goto finish;
            (*var)->flags2 |= vf2NoValue;
            (*var)->flags |= vfSystem;
        } else {
            if (ch == tokSemicolon) {
                hdrState |= kHdrLocals;
                p++;
                left--;
            }
            if (fnNameLen == 0) {
                fnName = start;
                fnNameLen = (unsigned char)len;
            } else if (rightLen == 0) {
                rightName = start;
                rightLen = (unsigned char)len;
            } else {
                /* X F Y: shift the names along.
                   BUG: with a fourth name the first one is silently dropped */
                leftName = fnName;
                leftLen = fnNameLen;
                fnName = rightName;
                fnNameLen = rightLen;
                rightName = start;
                rightLen = (unsigned char)len;
            }
        }
    }
    if (isMatrix)
        p += left;          /* to the next row */
    else
        p++;                /* past the CR */

    if (fnNameLen == 0) {
        err = errSyntax;
        goto finish;
    }
    PtrToHand(fnName, &nameH, fnNameLen);       /* error not checked */
    (*fn)->hdr.name = nameH;
    (*fn)->hdr.flags &= ~vfTemporary;
    if ((header = NewHandle(0)) == NULL) {
        err = errWSFull;
        goto finish;
    }
    (*fn)->header = header;

    /* The header record: [len][result] [len][left] [len][right], then the locals */
    if (resultLen != 0) {
        (*fn)->hdr.flags |= vfFnResult;
        ch = resultName[resultLen];
        resultName[resultLen] = 0;
        err = NewValue(&var, (char *)resultName, tChar, 0, 1);
        resultName[resultLen] = ch;
        if (err != errNone)
            goto finish;
        if ((err = DefineName(context, var, NULL, NULL)) != errNone)
            goto finish;
        (*var)->flags2 |= vf2NoValue;
        (*var)->flags |= vfSystem;
        (*var)->flags |= vfFnResult;
        if ((err = PtrAndHand(&resultLen, (*fn)->header, 1)) != errNone) {
            err = errWSFull;
            goto finish;
        }
        if ((err = PtrAndHand(resultName, (*fn)->header, resultLen)) != errNone) {
            err = errWSFull;
            goto finish;
        }
    } else if ((err = PtrAndHand(&kZeroLenByte, (*fn)->header, 1)) != errNone) {
        err = errWSFull;
        goto finish;
    }

    if (leftLen != 0) {
        (*fn)->hdr.flags |= vfFnLeftArg;
        ch = leftName[leftLen];
        leftName[leftLen] = 0;
        err = NewValue(&var, (char *)leftName, tChar, 0, 1);
        leftName[leftLen] = ch;
        if (err != errNone)
            goto finish;
        if ((err = DefineName(context, var, NULL, NULL)) != errNone)
            goto finish;
        (*var)->flags2 |= vf2NoValue;
        (*var)->flags |= vfSystem;
        (*var)->flags |= vfFnLeftArg;
        if ((err = PtrAndHand(&leftLen, (*fn)->header, 1)) != errNone) {
            err = errWSFull;
            goto finish;
        }
        if ((err = PtrAndHand(leftName, (*fn)->header, leftLen)) != errNone) {
            err = errWSFull;
            goto finish;
        }
    } else if ((err = PtrAndHand(&kZeroLenByte, (*fn)->header, 1)) != errNone) {
        err = errWSFull;
        goto finish;
    }

    if (rightLen != 0) {
        (*fn)->hdr.flags |= vfFnRightArg;
        ch = rightName[rightLen];
        rightName[rightLen] = 0;
        err = NewValue(&var, (char *)rightName, tChar, 0, 1);
        rightName[rightLen] = ch;
        if (err != errNone)
            goto finish;
        if ((err = DefineName(context, var, NULL, NULL)) != errNone)
            goto finish;
        (*var)->flags2 |= vf2NoValue;
        (*var)->flags |= vfSystem;
        (*var)->flags |= vfFnRightArg;
        if ((err = PtrAndHand(&rightLen, (*fn)->header, 1)) != errNone) {
            err = errWSFull;
            goto finish;
        }
        if ((err = PtrAndHand(rightName, (*fn)->header, rightLen)) != errNone) {
            err = errWSFull;
            goto finish;
        }
    } else if ((err = PtrAndHand(&kZeroLenByte, (*fn)->header, 1)) != errNone) {
        err = errWSFull;
        goto finish;
    }

    HLock(localsText);
    err = PtrAndHand(*localsText, (*fn)->header, GetHandleSize(localsText));
    HUnlock(localsText);
    if (err != errNone) {
        err = errWSFull;
        goto finish;
    }

    /* The lines */
    while (p < end) {
        left = width;
        lineNo++;
        /* BUG: leading blanks are skipped without the width check, so an
           all-blank row runs into the next ones ($1608C0) */
        while (gCharClass[*p] & ccBlank) {
            p++;
            left--;
        }
        if (p >= end)
            break;
        start = p;
        len = 0;
        inLabel = 0xFF;     /* still in a leading name */
        while ((ch = *p) != tokCR && p < end && left != 0) {
            /* a label is only seen when ':' directly follows the name */
            if (inLabel && ch == tokLabel) {
                inLabel = 0;
                *p = 0;
                err = NewValue(&label, (char *)start, tInt, 0, 1);
                *p = ch;
                if (err != errNone)
                    goto finish;
                ((struct APLScalar *)*label)->v.i = lineNo;    /* 1-based, ignoring quadIO */
                if ((err = DefineName(context, label, NULL, NULL)) != errNone)
                    goto finish;
                (*label)->flags |= vfLocked;
                (*label)->flags |= vfSystem;
            }
            if (inLabel && !(gCharClass[ch] & ccNameChar))
                inLabel = 0;
            p++;
            len++;
            left--;
        }
        if (isMatrix)
            p += left;
        else
            p++;

        /* the line (label included) goes to the tokenizer */
        if ((err = NewValue(&lineText, NULL, tChar, 1, len)) != errNone)
            goto finish;
        HLock((Handle)lineText);
        BlockMove(start, VData(*lineText), len);
        VShape(*lineText)[0] = len;
        HUnlock((Handle)lineText);
        tokens = lineText;
        if ((err = TokenizeLine(&tokens)) != errNone)
            goto finish;    /* BUG: the line's character vector leaks too */
        if ((err = DisposeValue(lineText)) != errNone)
            goto finish;
        if ((err = AppendData((APLValueHandle)fn, &tokens, 4)) != errNone)
            goto finish;
        (*tokens)->flags &= ~vfTemporary;
    }
    CurTask.flags |= TF_MODIFIED;

finish:
    HUnlock((Handle)text);
    DisposeHandle(localsText);
    /* BUG: on any error the function value (its locals and the lines so far)
       is not disposed ($160B1C) */
    if (err == errNone && fnOut != NULL)
        *fnOut = fn;
    if (errLine != NULL)
        *errLine = lineNo;      /* 0 = the header */
    if (unused != NULL)
        *unused = 0;
    return err;
}

/* quad-FX M: define the function in the character matrix M. Returns its name,
   or the number of the line in error. ($160B66) */
APLError SysFX(APLValueHandle value)
{
    APLValueHandle arg, result;
    APLFunctionHandle fn;
    long errLine, nameLen;
    APLError err;

    if ((err = PeekValue(&arg, 0)) != errNone)
        return err;
    if ((*arg)->type != tChar)
        return errDomain;
    /* BUG: only a matrix: a CR-separated vector, which CompileFunctionText can
       compile, is rejected with RANK ERROR */
    if ((*arg)->rank != 2)
        return errRank;
    err = CompileFunctionText(arg, &fn, &errLine, &nameLen);
    switch (err) {
    case errNone:
        /* BUG: replaces whatever has the name, with no checks (a variable, a
           locked function, a running or suspended one) ($160BFC) */
        if ((err = DefineName((*CurTask.wsRoot)->symbols,
                              (APLValueHandle)fn, NULL, NULL)) != errNone) {
            DisposeValue((APLValueHandle)fn);
            return err;
        }
        nameLen = GetHandleSize((*fn)->hdr.name);
        if ((err = NewValue(&result, NULL, tChar, 1, nameLen)) != errNone)
            return err;
        VShape(*result)[0] = nameLen;
        HLock((Handle)result);
        HLock((*fn)->hdr.name);
        BlockMove(*(*fn)->hdr.name, VData(*result), nameLen);
        HUnlock((Handle)result);
        HUnlock((*fn)->hdr.name);
        break;
    case errDefn:
    case errLabel:
    case errSyntax:
    case errIllegalChar:
        /* BUG: the failing line is 0 for the header and k for line k,
           regardless of quadIO, so with quadIO 1 the row index is one too low */
        if ((err = NewValue(&result, NULL, tInt, 0, 1)) != errNone)
            return err;
        *(long *)VData(*result) = errLine;
        break;
    default:
        return err;
    }
    PopAndDispose();
    PushValue(result);
    return errNone;
}

/* quad-NC 'NAME': 0 undefined, 2 variable, 3 function. ($160D2E) */
APLError SysNC(APLValueHandle value)
{
    APLValueHandle name, entry, result;
    APLValue *v;
    long nc;
    APLError err;

    err = PeekValue(&name, 0);  /* BUG (new): the error is not checked ($160D44) */
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank != 1)
        return errNotInThisVersion;
    if ((err = NewValue(&result, NULL, tInt, 0, 1)) != errNone)
        return err;
    HLock((Handle)name);
    v = *name;
    err = LookupName(NULL, (char *)VData(v), VShape(v)[0], &entry, NULL, NULL);
    if (err == errValue)
        nc = 0;
    else if (err != errNone) {
        HUnlock((Handle)name);
        return err;             /* BUG: the result value leaks */
    } else {
        /* BUG: never 1: a label (a locked integer variable) gives 2 */
        switch ((*entry)->type) {
        case tFunction:
            nc = 3;
            break;
        default:
            nc = 2;
            break;
        }
    }
    *(long *)VData(*result) = nc;
    HUnlock((Handle)name);
    err = PopAndDispose();
    err = PushValue(result);
    return errNone;
}

/* 'TITLE' quad-EDIT TEXT: open an editor window on TEXT. ($160E66) */
APLError SysEDIT(APLValueHandle value)
{
    APLValueHandle text, titleVal;
    Str255 title;
    APLError err;

    if ((err = PeekValue(&text, 1)) != errNone)
        return err;
    if ((err = PeekValue(&titleVal, 0)) != errNone)
        return err;
    if ((*text)->type != tChar)
        return errDomain;
    if ((*text)->rank > 1)
        return errNotInThisVersion;
    if ((err = OpenEditWindow(text)) != errNone)
        return err;
    /* the title's type is not checked; its length is taken mod 256 */
    HLock((Handle)titleVal);
    title[0] = (unsigned char)ValueCount(titleVal);
    BlockMove(VData(*titleVal), title + 1, title[0]);
    SetWTitle(FrontWindow(), title);
    HUnlock((Handle)titleVal);
    /* BUG: the editor keeps TEXT's handle, but a temporary TEXT is freed
       here, and closing the editor then writes into the freed block */
    err = PopAndDispose();
    err = PopAndDispose();
    return err;
}

/* quad-DUMP: looks up its argument and then always fails. ($160F62) */
APLError SysDUMP(APLValueHandle value)
{
    APLValueHandle name, entry;
    APLError err;

    if ((err = PeekValue(&name, 0)) != errNone)
        return err;
    if ((*name)->type == tChar) {
        HLock((Handle)name);
        err = LookupName(NULL, (char *)VData(*name), ValueCount(name), &entry, NULL, NULL);
        HUnlock((Handle)name);
        if (err == errNone)
            name = entry;
    } else if ((*name)->type == tInt && (*name)->rank == 0) {
        switch (*(long *)VData(*name)) {
        case 1:
            name = (APLValueHandle)(*CurTask.wsRoot)->symbols;  /* the workspace */
            break;
        }
    }
    (void)name;                 /* the object found is never dumped */
    return errSymbolName;
}

/* quad-MAC B: call the 68000 code in B's data and return D0 as an integer
   scalar. ($161068)
   BUG (new): code and result are register variables (A4, A3) whose address
   is taken. PeekValue and NewValue fill stack copies (A6-$40, A6-$44), which
   HLock, HUnlock and PushValue use, but the two dereferences marked below
   read the registers. Those still hold the caller's values: A4 is
   CallSystemName's pointer to the jump-table entry jt_SysMAC, A3 is
   whatever CallSystemName's caller left there. So the code address is
   computed from the first long of the jump-table entry (the JMP opcode),
   and D0 is stored through A3 ($1610A8, $161116). */
APLError SysMAC(APLValueHandle value)
{
    APLValueHandle code, result;
    long (*entry)(void);
    long d0;
    APLError err;

    if ((err = PeekValue(&code, 0)) != errNone)
        return err;
    HLock((Handle)code);
    entry = (long (*)(void))VData(*code);      /* binary: *A4 */
    /* inline asm: save D1-D7/A0-A6, JSR (A0), restore them */
    d0 = entry();
    HUnlock((Handle)code);
    if ((err = NewValue(&result, NULL, tInt, 0, 1)) != errNone)
        return err;
    *(long *)VData(*result) = d0;               /* binary: (*A3)+$10 */
    PopAndDispose();
    err = PushValue(result);
    return err;
}

/* quad-DL B: wait B seconds (an ecDelay frame that InterpStep polls). ($161146) */
APLError SysDL(APLValueHandle value)
{
    APLValueHandle delay;
    void *data;
    unsigned long ticks;
    struct ExecItem item;
    APLError err;

    if ((err = PeekValue(&delay, 0)) != errNone)
        return err;
    if (ValueCount(delay) != 1)
        return errLength;
    HLock((Handle)delay);
    data = VData(*delay);
    switch ((*delay)->type) {
    case tInt:
        ticks = 60 * *(long *)data;
        break;
    case tFloat:
        ticks = (unsigned long)rint(60.0 * *(extended *)data);
        break;
    case tByteBool:
        ticks = (short)(signed char)*(unsigned char *)data * 60;
        break;
    default:
        return errDomain;       /* BUG (new): B stays locked ($161242) */
    }
    HUnlock((Handle)delay);
    /* (a test for a negative delay here, returning errDomain, can never fire:
       ticks is unsigned) */
    if (ticks == 0)
        return errNone;
    item.code = ecDelay;
    item.handle = NULL;
    item.pos.n = Ticks + ticks;  /* the deadline */
    return PushExec(&item);
}

/* quad-RESET: clear the value and execution stacks. ($1612AA) */
APLError SysRESET(APLValueHandle value)
{
    struct ExecItem item;

    while (PopAndDispose() == errNone)
        ;
    while (PopExec(&item) == errNone)
        ;
    CurTask.flags &= ~TF_LINE_PENDING;
    return errNone;
}

/* SysSTOP and SysTRACE read origLines uninitialized on purpose (the binary's
   bug), so the compiler's warning is switched off for the two of them. */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

/* LINES quad-STOP 'NAME': set the stop flag on those lines of the function,
   clear it on the others. The result has a 1 for each line number that hit. ($1612EC) */
APLError SysSTOP(APLValueHandle value)
{
    APLValueHandle lines, name, result, origLines, fn, line;
    long count, lastLine, lineNo, i;
    long *lineNums;
    unsigned char *dst;
    APLError err;

    if ((err = PeekValue(&lines, 0)) != errNone)
        return err;
    if ((err = PeekValue(&name, 1)) != errNone)
        return err;
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errRank;
    if ((*lines)->rank > 1)
        return errRank;
    count = ValueCount(lines);
    /* BUG (new): origLines is only set for a non-empty A; with an empty A the
       exit compares with an uninitialized slot and normally disposes A, which
       is still on the value stack and may be a variable ($1615E0) */
    if (count != 0) {
        origLines = lines;
        if ((err = ObjToInteger(&lines)) != errNone)
            return err;
    }
    if ((err = NewValue(&result, NULL, tByteBool, count != 0, count != 0 ? count : 1)) != errNone)
        return err;
    if (count != 0)
        VShape(*result)[0] = count;
    HLock((Handle)result);
    /* BUG (new): the handle is not dereferenced: dst is computed from the
       master pointer block (rank byte at result+$D), so the result's data is
       never set and these stores overwrite other master pointers ($161404) */
    dst = (unsigned char *)VData((APLValue *)result);
    for (i = 0; i < count; i++)
        dst[i] = 0;
    if (count == 0)
        dst[0] = 0xFF;
    HLock((Handle)name);
    err = LookupName(NULL, (char *)VData(*name), ValueCount(name), &fn, NULL, NULL);
    HUnlock((Handle)lines);     /* BUG: unlocks A instead of the name, which stays locked ($1614A2) */
    if (err != errValue) {
        if (err != errNone) {
            DisposeValue(result);
            return err;         /* BUG: the integer copy of A leaks */
        }
        if ((*fn)->flags & vfLocked) {
            DisposeValue(result);
            return errLockedObject;     /* BUG: the integer copy of A leaks ($1614E8) */
        }
        HLock((Handle)lines);
        dst = (unsigned char *)VData((APLValue *)result);  /* BUG (new): the same ($1614F4) */
        /* BUG (new): the object is not checked to be a function */
        lastLine = VShape(*fn)[0] - 2;
        lineNums = VData(*lines);
        for (lineNo = 1; lineNo <= lastLine; lineNo++) {
            line = ((APLFunction *)*fn)->lines[lineNo - 1];
            (*line)->flags2 &= ~vf2Stop;
            for (i = 0; i < count; i++) {
                if (lineNo == lineNums[i]) {
                    (*line)->flags2 |= vf2Stop;
                    dst[i] = 0xFF;
                    break;
                }
            }
        }
    }
    /* BUG: a VALUE ERROR from LookupName comes here too: both arguments are
       popped and the result pushed, and the error is still returned ($1614A8) */
    HUnlock((Handle)result);
    HUnlock((Handle)lines);
    if (origLines != lines)
        DisposeValue(lines);
    PopValue(&lines);
    PopValue(&name);
    PushValue(result);
    return err;
}

/* LINES quad-TRACE 'NAME': SysSTOP's code with the trace flag. ($161618) */
APLError SysTRACE(APLValueHandle value)
{
    APLValueHandle lines, name, result, origLines, fn, line;
    long count, lastLine, lineNo, i;
    long *lineNums;
    unsigned char *dst;
    APLError err;

    if ((err = PeekValue(&lines, 0)) != errNone)
        return err;
    if ((err = PeekValue(&name, 1)) != errNone)
        return err;
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errRank;
    if ((*lines)->rank > 1)
        return errRank;
    count = ValueCount(lines);
    /* BUG (new): origLines uninitialized for an empty A, as in SysSTOP ($16190C) */
    if (count != 0) {
        origLines = lines;
        if ((err = ObjToInteger(&lines)) != errNone)
            return err;
    }
    if ((err = NewValue(&result, NULL, tByteBool, count != 0, count != 0 ? count : 1)) != errNone)
        return err;
    if (count != 0)
        VShape(*result)[0] = count;
    HLock((Handle)result);
    /* BUG (new): the handle is not dereferenced, as in SysSTOP ($161730) */
    dst = (unsigned char *)VData((APLValue *)result);
    for (i = 0; i < count; i++)
        dst[i] = 0;
    if (count == 0)
        dst[0] = 0xFF;
    HLock((Handle)name);
    err = LookupName(NULL, (char *)VData(*name), ValueCount(name), &fn, NULL, NULL);
    HUnlock((Handle)lines);     /* BUG: the wrong handle; the name stays locked ($1617CE) */
    if (err != errValue) {
        if (err != errNone) {
            DisposeValue(result);
            return err;         /* BUG: the integer copy of A leaks ($1617F4) */
        }
        if ((*fn)->flags & vfLocked) {
            DisposeValue(result);
            return errLockedObject;     /* BUG: the integer copy of A leaks ($161814) */
        }
        HLock((Handle)lines);
        dst = (unsigned char *)VData((APLValue *)result);  /* BUG (new): the same ($161820) */
        /* BUG (new): the object is not checked to be a function */
        lastLine = VShape(*fn)[0] - 2;
        lineNums = VData(*lines);
        for (lineNo = 1; lineNo <= lastLine; lineNo++) {
            line = ((APLFunction *)*fn)->lines[lineNo - 1];
            (*line)->flags2 &= ~vf2Trace;
            for (i = 0; i < count; i++) {
                if (lineNo == lineNums[i]) {
                    (*line)->flags2 |= vf2Trace;
                    dst[i] = 0xFF;
                    break;
                }
            }
        }
    }
    /* BUG: a VALUE ERROR takes the normal exit and is still returned */
    HUnlock((Handle)result);
    HUnlock((Handle)lines);
    if (origLines != lines)
        DisposeValue(lines);
    PopValue(&lines);
    PopValue(&name);
    PushValue(result);
    return err;
}

#pragma GCC diagnostic pop

/* quad-LOCK 'NAME': lock the object; 1 if it exists. ($161944) */
APLError SysLOCK(APLValueHandle value)
{
    APLValueHandle name, entry, result;
    APLValue *v;
    unsigned char flag;
    APLError err;

    err = PeekValue(&name, 0);  /* BUG (new): the error is not checked ($16195A) */
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errNotInThisVersion;
    if ((err = NewValue(&result, NULL, tByteBool, 0, 1)) != errNone)
        return err;
    HLock((Handle)name);
    v = *name;
    err = LookupName(NULL, (char *)VData(v), ValueCount(name), &entry, NULL, NULL);
    if (err == errValue)
        flag = 0;
    else if (err != errNone) {
        HUnlock((Handle)name);
        return err;             /* the result leaks */
    } else {
        flag = 0xFF;
        (*entry)->flags |= vfLocked;
    }
    *(unsigned char *)VData(*result) = flag;
    HUnlock((Handle)name);
    err = PopAndDispose();
    err = PushValue(result);
    return errNone;
}

/* quad-HIDE 'NAME': hide the object from the object lists; 1 if it exists. ($161A62) */
APLError SysHIDE(APLValueHandle value)
{
    APLValueHandle name, entry, result;
    APLValue *v;
    unsigned char flag;
    APLError err;

    err = PeekValue(&name, 0);  /* BUG (new): the error is not checked ($161A78) */
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errNotInThisVersion;
    if ((err = NewValue(&result, NULL, tByteBool, 0, 1)) != errNone)
        return err;
    HLock((Handle)name);
    v = *name;
    err = LookupName(NULL, (char *)VData(v), ValueCount(name), &entry, NULL, NULL);
    if (err == errValue)
        flag = 0;
    else if (err != errNone) {
        HUnlock((Handle)name);
        return err;             /* the result leaks */
    } else {
        flag = 0xFF;
        (*entry)->flags |= vfHidden;
    }
    *(unsigned char *)VData(*result) = flag;
    HUnlock((Handle)name);
    err = PopAndDispose();
    err = PushValue(result);
    return errNone;
}

/* quad-EX 'NAME': expunge the object; 1 if it was removed. System names and
   objects with the system flag (labels, header names) are kept. ($161B80) */
APLError SysEX(APLValueHandle value)
{
    APLValueHandle name, entry, result;
    SymbolTableHandle symtab;
    APLValue *v;
    unsigned char removed;
    APLError err;

    err = PeekValue(&name, 0);  /* BUG (new): the error is not checked ($161B96) */
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errNotInThisVersion;
    if ((err = NewValue(&result, NULL, tByteBool, 0, 1)) != errNone)
        return err;
    HLock((Handle)name);
    v = *name;
    err = LookupName(NULL, (char *)VData(v), ValueCount(name), &entry, &symtab, NULL);
    if (err == errValue)
        removed = 0;
    else if (err != errNone) {
        HUnlock((Handle)name);
        return err;             /* the result leaks */
    } else if ((*entry)->flags & vfSystem)
        removed = 0;
    else if ((*entry)->sysId != sidNone)
        removed = 0;
    else if ((err = RemoveName(symtab, entry, 0)) != errNone)
        removed = 0;
    else {
        err = DisposeValue(entry);
        removed = (err != errNone) ? 0 : 0xFF;
    }
    *(unsigned char *)VData(*result) = removed;
    HUnlock((Handle)name);
    err = PopAndDispose();
    err = PushValue(result);
    return err;
}

/* quad-CR 'NAME': the function's text as a character matrix; an empty
   matrix for anything that is not an unlocked function. ($161CFC) */
APLError SysCR(APLValueHandle value)
{
    APLValueHandle name, fn, result;
    long savedOutputMode;
    Handle savedCapture;
    APLError err;

    if ((err = PeekValue(&name, 0)) != errNone)
        return err;
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errRank;
    HLock((Handle)name);
    err = LookupName(NULL, (char *)VData(*name), ValueCount(name), &fn, NULL, NULL);
    HUnlock((Handle)name);
    if (err != errValue) {
        if (err != errNone)
            return err;
        if ((*fn)->type == tFunction && !((*fn)->flags & vfLocked)
            && !((*fn)->flags2 & vf2NoValue) && (*fn)->sysId == sidNone) {
            if ((err = NewValue(&result, NULL, tChar, 1, 0)) != errNone)
                return err;
            /* display the function into result */
            savedOutputMode = CurTask.outputMode;
            savedCapture = CurTask.captureHandle;
            CurTask.outputMode = 6;
            CurTask.captureHandle = (Handle)result;
            err = PushValue(fn);
            err = DisplayValue();       /* its error is overwritten */
            err = PopValue(&fn);
            CurTask.outputMode = savedOutputMode;
            CurTask.captureHandle = savedCapture;
            (*result)->size = GetHandleSize((Handle)result);
            VShape(*result)[0] = GetHandleSize((Handle)result) - 0x14;
            err = TextToCharMatrix(result);
            PopAndDispose();
            err = PushValue(result);
            return err;
        }
    }
    /* undefined, or not a displayable function: a 0 x 0 matrix */
    if ((err = NewValue(&result, NULL, tChar, 2, 0)) != errNone)
        return err;
    VShape(*result)[1] = 0;
    VShape(*result)[0] = 0;
    PopAndDispose();
    err = PushValue(result);
    return err;
}

/* quad-VR 'NAME': the function's text with line numbers, as a vector;
   an empty vector otherwise. ($161F62) */
APLError SysVR(APLValueHandle value)
{
    APLValueHandle name, fn, result;
    long savedOutputMode;
    GrafPtr savedVRFlag;
    Handle savedCapture;
    APLError err;

    if ((err = PeekValue(&name, 0)) != errNone)
        return err;
    if ((*name)->type != tChar)
        return errDomain;
    if ((*name)->rank > 1)
        return errRank;
    HLock((Handle)name);
    err = LookupName(NULL, (char *)VData(*name), ValueCount(name), &fn, NULL, NULL);
    HUnlock((Handle)name);
    if (err != errValue) {
        if (err != errNone)
            return err;
        if ((*fn)->type == tFunction && !((*fn)->flags & vfLocked)
            && !((*fn)->flags2 & vf2NoValue) && (*fn)->sysId == sidNone) {
            if ((err = NewValue(&result, NULL, tChar, 1, 0)) != errNone)
                return err;
            savedOutputMode = CurTask.outputMode;
            savedCapture = CurTask.captureHandle;
            savedVRFlag = gPrintPortOrVRFlag;
            CurTask.outputMode = 6;
            CurTask.captureHandle = (Handle)result;
            gPrintPortOrVRFlag = (GrafPtr)1;    /* DisplayValue numbers the lines */
            err = PushValue(fn);
            err = DisplayValue();
            err = PopValue(&fn);
            CurTask.outputMode = savedOutputMode;
            CurTask.captureHandle = savedCapture;
            gPrintPortOrVRFlag = savedVRFlag;
            (*result)->size = GetHandleSize((Handle)result);
            VShape(*result)[0] = GetHandleSize((Handle)result) - 0x14;
            PopAndDispose();
            err = PushValue(result);
            return err;
        }
    }
    if ((err = NewValue(&result, NULL, tChar, 1, 0)) != errNone)
        return err;
    VShape(*result)[0] = 0;
    PopAndDispose();
    err = PushValue(result);
    return err;
}

/* quad-NL B: the names of the classes in B (1 labels, 2 variables, 3
   functions) as a character matrix: the locals of every active function,
   innermost first, then the workspace. ($1621C4) */
APLError SysNL(APLValueHandle value)
{
    APLValueHandle classes, origClasses, result, fn;
    SymbolTableHandle localSymtab;
    ExecStackHandle execStack;
    struct ExecItem *item;
    long count, i, cls;
    long *classPtr;
    APLError err;

    if ((err = PeekValue(&classes, 0)) != errNone)
        return err;
    origClasses = classes;
    if ((err = ObjToInteger(&classes)) != errNone)
        return err;
    count = ValueCount(classes);
    if (count == 0) {
        err = errLength;
        goto done;
    }
    HLock((Handle)classes);
    classPtr = VData(*classes);
    i = count;
    while (i-- != 0) {
        cls = *classPtr++;      /* (kept in the err slot) */
        if (cls < 1 || cls > 3) {
            err = errDomain;
            HUnlock((Handle)classes);
            goto done;
        }
    }
    HUnlock((Handle)classes);
    if ((err = NewValue(&result, NULL, tChar, 1, 0)) != errNone)
        goto done;
    VShape(*result)[0] = 0;

    /* the active functions' locals, from the top of the execution stack down */
    execStack = (*CurTask.wsRoot)->execStack;
    HLock((Handle)execStack);
    i = ValueCount((APLValueHandle)execStack);
    ElementPtr((APLValue *)*execStack, (void **)&item, i - 1);
    while (i-- != 0) {
        fn = item->handle;
        if ((*fn)->flags & vfHasChildren) {
            localSymtab = (SymbolTableHandle)((HandleVector *)*fn)->items[0];
            if ((err = NLCollectFromSymtab(result, localSymtab, classes)) != errNone) {
                HUnlock((Handle)execStack);
                goto done;      /* BUG: the result leaks ($16237A) */
            }
        }
        item--;
    }
    HUnlock((Handle)execStack);
    if ((err = NLCollectFromSymtab(result, (*CurTask.wsRoot)->symbols, classes)) != errNone)
        goto done;              /* BUG: the result leaks ($1623C2) */

    /* drop the last CR */
    if (VShape(*result)[0] != 0) {
        VShape(*result)[0]--;
        (*result)->size--;
        SetHandleSize((Handle)result, (*result)->size);
    }
    if ((err = TextToCharMatrix(result)) != errNone)
        goto done;              /* BUG: the result leaks ($162408) */
    PopAndDispose();
    err = PushValue(result);

done:
    if (classes != origClasses)
        DisposeValue(classes);
    return err;
}

/* Append to result the names in table whose class is in classes, each
   followed by a CR. Hidden objects and names without a value are skipped. ($162438) */
APLError NLCollectFromSymtab(APLValueHandle result, SymbolTableHandle table, APLValueHandle classes)
{
    APLValueHandle v;
    struct SymEntry *sym;
    Handle text;
    long *classList;
    long nClasses, count, cls, i;
    APLError err;

    HLock((Handle)classes);
    classList = VData(*classes);
    nClasses = ValueCount(classes);
    HLock((Handle)table);
    sym = VData(&(*table)->hdr);
    count = ValueCount((APLValueHandle)table);
    while (count-- != 0) {
        v = sym->value;
        sym++;
        if ((*v)->flags & vfHidden)
            continue;
        if ((*v)->flags2 & vf2NoValue)
            continue;
        switch ((*v)->type) {
        case tChar:
            cls = 2;
            break;
        case tInt:
            /* a label: an integer with the system flag that is no system name */
            cls = ((*v)->sysId == sidNone && ((*v)->flags & vfSystem)) ? 1 : 2;
            break;
        case tFloat:
        case tByteBool:
            cls = 2;
            break;
        case tFunction:
            cls = 3;
            break;
        default:
            cls = 0;
            break;
        }
        for (i = 0; i < nClasses; i++) {
            if (cls == classList[i]) {
                cls = 99;       /* wanted */
                break;
            }
        }
        if (cls != 99)
            continue;
        if ((text = (*v)->name) == NULL)
            continue;
        HLock(text);
        err = AppendData(result, *text, GetHandleSize(text));
        HUnlock(text);
        if (err != errNone)
            break;
        if ((err = AppendData(result, (void *)"\r", 1)) != errNone)
            break;
    }
    HUnlock((Handle)classes);
    HUnlock((Handle)table);
    return errNone;     /* BUG (new): an AppendData error is dropped ($162638) */
}

/* quad-SVO: shared variables are not in this version. ($16263E) */
APLError SysSVO(APLValueHandle value)
{
    return errNotInThisVersion;
}

/* quad-SVC. ($16264E) */
APLError SysSVC(APLValueHandle value)
{
    return errNotInThisVersion;
}

/* quad-SVR. ($16265E) */
APLError SysSVR(APLValueHandle value)
{
    return errNotInThisVersion;
}

/* quad-SVQ. ($16266E) */
APLError SysSVQ(APLValueHandle value)
{
    return errNotInThisVersion;
}
