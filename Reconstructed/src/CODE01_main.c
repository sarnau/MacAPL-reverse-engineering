/* CODE 1 - main, the interpreter's scheduler loop, and event handling.
 *
 * Everything below $10A04 in this segment is the Consulair runtime (START,
 * the 32-bit multiply/divide, the SANE glue, str2dec) and is not part of the
 * application source.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* A TrackControl action procedure. The binary passes a short Pascal glue
   in front of each C action routine (see HScrollAction). */
#define ActionProc(f) ((ControlActionUPP)(void *)(f))

/* SysBeep(1) when Time (seconds) is a multiple of 64. Nothing calls it: a
   debugging leftover. ($10A04) */
void BeepEvery64Seconds(void)
{
    if ((Time & 0x3F) == 0)
        SysBeep(1);
}

/* An unused Switcher hook: record whether MacAPL runs in the background,
   here and in Switcher's per-application info. Nothing calls it. ($10A26) */
void SetSwitcherBackground(long inBackground)
{
    if (inBackground)
        gInBackground = -1;
    else
        gInBackground = 0;
    *(long *)(*SwitcherGlobals->appInfo + 6) = inBackground;
}

/* Consulair's START calls main and then ExitToShell; main never returns. */

/* ($10A66) */
void main(void)
{
    ApplLimit -= 0x3000;                     /* 12 KB more stack */
    /* gMasterCount is only borrowed as the loop counter: 15 MoreMasters */
    for (gMasterCount = 64; gMasterCount < 1000; gMasterCount += 64)
        MoreMasters();
    InitApplication();
    UnloadSeg((void *)InitApplication);
    gLastError = errNone;
    gCurItem.handle = NULL;
    for (;;)
        InterpStep();
}

/* One step of the interpreter, called from main's loop for ever.
 *
 * Report the error the last step left, handle one event, pick the next open
 * workspace (round robin) and do one small piece of work on it, driven by the
 * item on top of its execution stack. Tokenized lines are scanned from right
 * to left: an item's pos counts down from the line length to 0. All scratch
 * state lives in globals. ($10AB2)
 */
void InterpStep(void)
{
    if (gCurItem.handle != NULL)
        HUnlock((Handle)gCurItem.handle);

    /* Report the error of the last step at the innermost visible item */
    if (gLastError != errNone) {
        gErrFrame.pos.n = 0;
        gErrFrame.handle = NULL;
        for (gFrameDepth = 0; gFrameDepth < CurTask.execDepth; gFrameDepth++) {
            if ((gTmpErr = PeekExec(&gErrFrame, gFrameDepth)) != errNone)
                break;
            if (gErrFrame.code > ecSIVisibleLimit)
                break;
        }
        ReportAPLError(gLastError, gErrFrame.handle, gErrFrame.pos.n);
        UnloadSeg((void *)ReportAPLError);
    }
    gErrorJustReported = 0;

    /* One event, then the next task that has a workspace; with none among
       the next five slots, handle another event */
    for (;;) {
        if ((gLastError = DoOneEvent()) != errNone)
            return;
        for (gScratchByte = 0; ; ) {
            if (++gCurTask >= 4)
                gCurTask = 0;
            if (++gScratchByte > 5)
                break;
            if (CurTask.wsRoot != NULL)
                goto haveTask;
        }
    }

haveTask:
    gFrameDepth = 0;
    gLastError = PeekExec(&gCurItem, gFrameDepth);
    if (gLastError == errInternalStack
        || (gLastError == errNone && gCurItem.code > ecCallPending && gCurItem.pos.n < 0)) {
        /* Nothing to run, or a suspended function line on top: read an
           immediate line, one character per step */
        gLastError = errNone;
        if (!(CurTask.flags & TF_LINE_PENDING)) {
            /* BUG: empties the whole value stack, also the values of the
               suspended lines' pending operands */
            while (PopAndDispose() == errNone)
                ;
            PrintInputPrompt();
            CurTask.flags |= TF_LINE_PENDING;
            UnloadSeg((void *)PrintInputPrompt);
            gLastError = SetValueCount((APLValueHandle)CurTask.inputLine, 0);
            UnloadSeg((void *)SetValueCount);
            VShape((APLValue *)*CurTask.inputLine)[0] = 0;
            ((APLValue *)*CurTask.inputLine)->type = tChar;
        }
        if (!ReadLineChar((APLVectorHandle)CurTask.inputLine))
            return;
        UnloadSeg((void *)ReadLineChar);
        gCurItem.code = ecImmediate;
        gCurItem.handle = (APLValueHandle)CurTask.inputLine;
        gLastError = TokenizeLine(&gCurItem.handle);
        UnloadSeg((void *)TokenizeLine);
        if (gLastError != errNone) {
            /* push it anyway, so that the error is reported at this line.
               The original passes a second argument here, PushExec(&gCurItem, 0L)
               (clr.l D1), which PushExec ignores */
            gCurItem.pos.n = 0;
            PushExec(&gCurItem);
            return;
        }
        if (gCurItem.handle == (APLValueHandle)CurTask.inputLine) {
            gLastError = errUnexpected;
            return;
        }

    startLine:
        /* Push the tokenized line gCurItem.handle to be run from its end;
           it is owned by the item now, no longer a temporary */
        (*gCurItem.handle)->flags &= ~vfTemporary;
        gCurItem.pos.n = VShape(*gCurItem.handle)[0];
        CurTask.lineCur = VData(*gCurItem.handle);
        CurTask.lineEnd = CurTask.lineCur + gCurItem.pos.n - 1;
        gCurItem.a = (unsigned char)CurTask.valueDepth;
        gLastError = PushExec(&gCurItem);
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        CurTask.latentItem = gCurItem;
        return;
    }
    if (gLastError != errNone)
        return;

    switch (gCurItem.code) {
    case ecDelay:
        /* quad-DL: pos is the deadline in ticks.
           BUG: compared unsigned, so a deadline past $FFFFFFFF ends at once */
        if ((unsigned long)Ticks >= (unsigned long)gCurItem.pos.n)
            gLastError = PopExec(&gCurItem);
        return;

    case ecSemicolon:
    case ecRBracket:
    case ecRParen:
        /* A marker on top: carry on scanning the line it belongs to */
        for (gFrameDepth = 1; ; gFrameDepth++) {
            if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                return;
            if (gCurItem.code > ecSIVisibleLimit)
                break;
        }
        break;

    case ecPendingProduct:
        /* Apply the product once both operands are there */
        if (CurTask.valueDepth <= 0) {
            gLastError = errSyntax;
            return;
        }
        if (CurTask.valueDepth < 2) {
            for (gFrameDepth = 1; ; gFrameDepth++) {
                if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                    return;
                if (gCurItem.code > ecSIVisibleLimit)
                    break;
            }
            break;
        }
        if ((gLastError = PopExec(&gCurItem)) != errNone)
            return;
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        gLastError = CallProduct();
        return;

    case ecPendingReduceScan:
        if (CurTask.valueDepth < 1) {
            gLastError = errSyntax;
            return;
        }
        if ((gLastError = PopExec(&gCurItem)) != errNone)
            return;
        gLastError = CallMonadicOperator();
        UnloadSeg((void *)CallMonadicOperator);
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        return;

    case ecPendingMonadic:
        /* The operand of a monadic function, or the value of an assignment,
           is complete */
        if (CurTask.valueDepth < 1) {
            gLastError = errSyntax;
            return;
        }
        if ((gLastError = PeekExec(&gCurItem, 0)) != errNone)
            return;
        gScratchByte = gCurItem.a;
        for (gFrameDepth = 0; ; gFrameDepth++) {
            if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                return;
            if (gCurItem.code > ecSIVisibleLimit)
                break;
        }
        HLock((Handle)gCurItem.handle);
        gScanPtr = (TokenByte *)VData(*gCurItem.handle) + gCurItem.pos.n;
        if (gScratchByte == tokAssign) {
            CurTask.flags |= TF_NO_RESULT_DISPLAY;
            if (*--gScanPtr == tokRBracket)
                goto scanLine;          /* N[I]<-V: done when the scan reaches [ */
            if (*gScanPtr != tokName) {
                gLastError = errSyntax;
                return;
            }
            for (gScratchByte = 0; *--gScanPtr != tokName; gScratchByte++)
                ;
            gLastError = AssignName((char *)(gScanPtr + 1), gScratchByte);
            UnloadSeg((void *)AssignName);
            if (gLastError != errNone)
                return;
            gScanPtr--;
            /* skip &name& (byte arithmetic, as for the length) */
            gCurItem.pos.n -= (unsigned char)(gScratchByte + 2);
            gLastError = PokeExec(&gCurItem, gFrameDepth);
            gLastError = PopExec(&gCurItem);    /* the <- item */
        } else {
            gLastError = PopExec(&gCurItem);
            gCurCharClass = (unsigned short)gCharClass[gScratchByte];
            CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
            gLastError = CallMonadicPrim(gScratchByte);
            UnloadSeg((void *)CallMonadicPrim);
            gScanPtr--;
        }
        return;

    case ecPendingDyadic:
        /* Apply a dyadic function once its left operand is there too */
        if (CurTask.valueDepth <= 0) {
            gLastError = errSyntax;
            return;
        }
        if (CurTask.valueDepth < 2) {
            for (gFrameDepth = 1; ; gFrameDepth++) {
                if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                    return;
                if (gCurItem.code > ecSIVisibleLimit)
                    break;
            }
            break;
        }
        if ((gLastError = PopExec(&gCurItem)) != errNone)
            return;
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        /* the binary passes a sign-extended (the item's byte was a char) */
        gLastError = CallDyadicPrim(gCurItem.a);
        UnloadSeg((void *)CallDyadicPrim);
        return;

    case ecWaitVarEditor:
    case ecWaitFnEditor:
        /* the editor sets b when it is closed */
        if (gCurItem.b != 0)
            gLastError = PopExec(&gCurItem);
        return;

    case ecQuoteQuadInput:
        if (ReadLineChar((APLVectorHandle)gCurItem.handle))
            gLastError = PopExec(&gCurItem);
        return;

    case ecQuadInput:
        if (!(CurTask.flags & TF_LINE_PENDING)) {
            /* print the quad-input prompt (quad-SF) */
            HLock(CurTask.quadSF);
            PutChars((TokenByte *)VData((APLValue *)*CurTask.quadSF),
                     VShape((APLValue *)*CurTask.quadSF)[0]);
            UnloadSeg((void *)PutChars);
            HUnlock(CurTask.quadSF);
            CurTask.flags |= TF_LINE_PENDING;
            gLastError = errNone;
        } else {
            if (!ReadLineChar((APLVectorHandle)gCurItem.handle))
                return;
            gLastError = TokenizeLine(&gCurItem.handle);
            UnloadSeg((void *)TokenizeLine);
            if (gLastError == errNone) {
                if (VShape(*gCurItem.handle)[0] != 0) {
                    /* evaluate the line; a quad on top (the quad being
                       read) goes */
                    gLastError = PeekValue(&gTmpValue, 0);
                    if (gLastError == errNone && (*gTmpValue)->sysId == sidQuad) {
                        if ((gLastError = PopValue(&gTmpValue)) != errNone)
                            return;
                    }
                    gCurItem.code = ecQuadInputEval;
                    goto startLine;
                }
                CurTask.flags &= ~TF_LINE_PENDING;      /* empty: prompt again */
            }
        }
        /* Start the input line afresh.
           BUG: after TokenizeLine, gCurItem.handle is the new (empty) token
           value, not the item's buffer; it is made a char vector here but
           never stored back, so it leaks */
        SetValueCount(gCurItem.handle, 0);
        UnloadSeg((void *)SetValueCount);
        VShape(*gCurItem.handle)[0] = 0;
        (*gCurItem.handle)->type = tChar;
        return;

    case ecCallPending:
        /* Enter a function: check its valence against the values there */
        if ((*gCurItem.handle)->flags & vfFnLeftArg) {
            switch (CurTask.valueDepth) {
            case 0:
                gLastError = errSyntax;
                return;
            case 1:
                /* the left argument is still to be evaluated */
                for (gFrameDepth = 1; ; gFrameDepth++) {
                    if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                        return;
                    if (gCurItem.code > ecSIVisibleLimit)
                        break;
                }
                goto scanLine;
            default:
                gArgCount = 2;
                break;
            }
        } else if ((*gCurItem.handle)->flags & vfFnRightArg) {
            if (CurTask.valueDepth < 1) {
                gLastError = errSyntax;
                return;
            }
            gArgCount = 1;
        } else
            gArgCount = 0;

        if ((*gCurItem.handle)->sysId != sidNone) {
            gLastError = CallSystemName(gCurItem.handle, 0);
            UnloadSeg((void *)CallSystemName);
            if (gLastError != errNone)
                return;
            PopExec(&gCurItem);
            return;
        }

        /* A defined function: push line 1 above the call item */
        gCurItem.code = ecFirstLine;
        gCurItem.a = 0;
        gCallFn = (APLFunctionHandle)gCurItem.handle;
        gTmpHandle = (*gCallFn)->lines[0];
        gCurItem.pos.n = VShape(*gTmpHandle)[0];
        gCurItem.handle = gTmpHandle;
        gLastError = PushExec(&gCurItem);
        if ((*gTmpHandle)->flags2 & vf2Stop) {
            /* BUG: the stop on line 1 is raised before the arguments are
               popped and bound; ReportAPLError then disposes them */
            gLastError = errStopPoint;
            return;
        }
        if (!((*gCallFn)->hdr.flags & vfFnRightArg))
            return;
        /* BUG: the top value (the left operand, the line being scanned
           from the right) is bound to the right-argument name, and the
           second to the left one: dyadic arguments are swapped.
           BUG: only the last call's error counts; the popped values are
           never disposed (a computed argument leaks) */
        gLastError = PopValue(&gRightArg);
        if ((*gCallFn)->hdr.flags & vfFnLeftArg) {
            gLeftArg = gRightArg;       /* dead */
            gLastError = PopValue(&gLeftArg);
        }
        /* BUG: the locals belong to the function object, not to the call:
           entry overwrites them in place, so recursion doesn't work */
        gLocalsList = (LocalsListHandle)(*gCallFn)->locals;     /* its symbol table, read as the locals list */
        HLock((Handle)gLocalsList);
        gLocalsIter = (LocalEntry *)VData(&(*gLocalsList)->hdr);
        gScanCount = ValueCount((APLValueHandle)gLocalsList);
        while (gScanCount-- != 0) {
            if ((*gLocalsIter->var)->flags & vfFnRightArg)
                gLastError = ObjCopyIntoVar(gRightArg, gLocalsIter->var);
            else if ((*gLocalsIter->var)->flags & vfFnLeftArg)
                gLastError = ObjCopyIntoVar(gLeftArg, gLocalsIter->var);
            gLocalsIter++;
        }
        UnloadSeg((void *)ObjCopyIntoVar);
        HUnlock((Handle)gLocalsList);
        return;

    default:
        /* a line: ecImmediate, ecLatent, ecQuadInputEval, ecExecute or a
           function line */
        break;
    }

scanLine:
    /* One token of the line gCurItem, the one left of pos */
    if (gCurItem.pos.n == 0)
        goto endOfLine;
    if (gCurItem.pos.n < 0)
        return;                         /* suspended */
    HLock((Handle)gCurItem.handle);
    gScanPtr = (TokenByte *)VData(*gCurItem.handle) + gCurItem.pos.n - 1;
    gScratchByte = *gScanPtr;
    switch (gScratchByte) {
    case tokConst:
        /* %handle% (the handle at an even offset): push the constant */
        gScanPtr -= 4;
        gTmpHandle = *(APLValueHandle *)gScanPtr;
        if ((gLastError = PushValue(gTmpHandle)) != errNone)
            return;
        gCurItem.pos.n -= 6;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        return;

    case tokName:
        /* &name&: a variable's value, a system name, or a function call */
        for (gScanCount = 0; *--gScanPtr != tokName; gScanCount++)
            ;
        gCurItem.pos.n -= gScanCount + 2;
        PokeExec(&gCurItem, gFrameDepth);
        gLastError = LookupName(NULL, (char *)(gScanPtr + 1), gScanCount, &gTmpHandle, NULL, NULL);
        if (gLastError != errNone)
            return;
        if ((*gTmpHandle)->type == tFunction) {
            gCurItem.code = ecCallPending;
            gCurItem.a = (unsigned char)CurTask.valueDepth;
            /* BUG: the number of lines is kept in a byte and later compared
               sign-extended: 128 or more lines break the line advance */
            gCurItem.b = (unsigned char)(((APLFunction *)*gTmpHandle)->count - 2);
            if (!((*gTmpHandle)->flags & vfFnRightArg))
                gArgCount = 0;
            else {
                if ((signed char)gCurItem.a < 1) {
                    gLastError = errSyntax;
                    return;
                }
                gArgCount = HasLeftOperand(gScanPtr) ? 2 : 1;
            }
            gCurItem.pos.n = gArgCount;
            if (gArgCount != 2 && ((*gTmpHandle)->flags & vfFnLeftArg)) {
                gLastError = errSyntax;
                return;
            }
            if (gArgCount == 2 && !((*gTmpHandle)->flags & vfFnLeftArg)) {
                gLastError = errSyntax;
                return;
            }
            /* BUG: pushed before the left argument is evaluated, so that
               argument is looked up in the callee's scope (LookupName sees
               the ecCallPending item) */
            HUnlock((Handle)gCurItem.handle);
            gCurItem.handle = gTmpHandle;
            gLastError = PushExec(&gCurItem);
            return;
        }
        if ((*gTmpHandle)->sysId != sidNone) {
            gLastError = CallSystemName(gTmpHandle, 0);
            UnloadSeg((void *)CallSystemName);
            if (gLastError != errNone)
                return;
        }
        gLastError = PushValue(gTmpHandle);
        return;

    case tokLParen:
    case tokAltLParen:
        /* ( closes a parenthesis: exactly one value inside */
        HUnlock((Handle)gCurItem.handle);
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if ((gLastError = CollectIndexList()) != errNone)
            return;
        gLastError = PeekExec(&gCurItem, 0);
        if (gCurItem.code != ecRParen) {
            gLastError = errSyntax;
            return;
        }
        gLastError = PopExec(&gCurItem);
        if (CurTask.valueDepth > 1) {
            gLastError = errSyntax;
            return;
        }
        if (CurTask.valueDepth != 1) {
            gLastError = errValue;
            return;
        }
        CurTask.valueDepth += (signed char)gCurItem.b;  /* the outer depth */
        return;

    case tokRParen:
    case tokAltRParen:
        /* ) opens a parenthesis: a marker with the outer depth */
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        HUnlock((Handle)gCurItem.handle);
        gCurItem.handle = NULL;
        gCurItem.code = ecRParen;
        gCurItem.a = (unsigned char)CurTask.execDepth;
        gCurItem.b = (unsigned char)CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        return;

    case tokLabel:
        /* the colon after a leading label: the line is done */
        goto endOfLine;

    case tokSemicolon:
        HUnlock((Handle)gCurItem.handle);
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        gCurItem.handle = NULL;
        gCurItem.code = ecSemicolon;
        gCurItem.a = (unsigned char)CurTask.execDepth;
        gCurItem.b = (unsigned char)CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        return;

    case tokPad:
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        return;

    case tokLBracket:
        /* [ closes an index list: indexing, or indexed assignment */
        gCurItem.pos.n--;
        if ((gLastError = PokeExec(&gCurItem, gFrameDepth)) != errNone)
            return;
        if ((gLastError = CollectIndexList()) != errNone)
            return;
        gLastError = PeekExec(&gCurItem, 0);
        if (gCurItem.code != ecRBracket) {
            gLastError = errSyntax;
            return;
        }
        if (CurTask.valueDepth > 1) {
            gLastError = errSyntax;
            return;
        }
        if (CurTask.valueDepth != 1) {
            gLastError = errValue;
            return;
        }
        CurTask.valueDepth += (signed char)gCurItem.b;
        gLastError = PeekExec(&gCurItem, 1);
        if (gLastError == errNone && gCurItem.code == ecPendingMonadic && gCurItem.a == tokAssign) {
            /* N[I]<-V */
            CurTask.flags |= TF_NO_RESULT_DISPLAY;
            if (*--gScanPtr != tokName) {
                gLastError = errSyntax;
                return;
            }
            for (gScratchByte = 0; *--gScanPtr != tokName; gScratchByte++)
                ;
            gLastError = AssignIndexed((char *)(gScanPtr + 1), gScratchByte);
            UnloadSeg((void *)AssignIndexed);
            if (gLastError != errNone)
                return;
            gScanPtr--;
            for (gFrameDepth = 0; ; gFrameDepth++) {
                if ((gLastError = PeekExec(&gCurItem, gFrameDepth)) != errNone)
                    return;
                if (gCurItem.code > ecSIVisibleLimit)
                    break;
            }
            HUnlock((Handle)gCurItem.handle);
            gCurItem.pos.n -= (unsigned char)(gScratchByte + 2);
            if ((gLastError = PokeExec(&gCurItem, gFrameDepth)) != errNone)
                return;
            if ((gLastError = PopExec(&gCurItem)) != errNone)     /* the ] marker */
                return;
            gLastError = PopExec(&gCurItem);                        /* the <- */
            return;
        }
        /* Indexing is the dyadic function '[' of the index list and the
           value: the marker becomes a pending dyadic item. gCurItem holds
           the item below the marker by now; only code, a and b matter. */
        gCurItem.code = ecPendingDyadic;
        gCurItem.a = tokLBracket;
        gCurItem.b = 0xFF;
        gLastError = PokeExec(&gCurItem, 0);
        return;

    case tokRBracket:
        /* ] opens an index list */
        HUnlock((Handle)gCurItem.handle);
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        gCurItem.handle = NULL;
        gCurItem.code = ecRBracket;
        gCurItem.a = (unsigned char)CurTask.execDepth;
        gCurItem.b = (unsigned char)CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        return;

    case tokComment:
        /* skip back over the comment to its opening lamp */
        gCurItem.pos.n--;
        while (*--gScanPtr != tokComment)
            gCurItem.pos.n--;
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        return;

    default:
        /* A primitive function or operator */
        gCurItem.pos.n--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if (gScratchByte == tokBranch && VShape(*gCurItem.handle)[0] == 1) {
            /* a line that is just a bare branch arrow */
            gLastError = NakedBranchUnwind();
            UnloadSeg((void *)NakedBranchUnwind);
            return;
        }
        gCurCharClass = (unsigned short)gCharClass[gScratchByte];
        /* the function right of a '.': the product takes it */
        if ((gCurCharClass & ccRightOperand) && (gCharClass[gScanPtr[-1]] & ccProductOperator))
            return;
        if ((gCurCharClass & ccProductOperator)
            && (gCharClass[gScanPtr[-1]] & ccLeftOperand)
            && (gCharClass[gScanPtr[1]] & ccRightOperand)) {
            /* f.g: pending product, pos = g << 8 | f */
            gCurItem.pos.n--;
            gLastError = PokeExec(&gCurItem, gFrameDepth);
            gCurItem.code = ecPendingProduct;
            gCurItem.a = gScratchByte;
            gCurItem.b = 0xFF;
            gCurItem.pos.n = (long)gScanPtr[1] << 8;
            gCurItem.pos.n |= gScanPtr[-1];
            gLastError = PushExec(&gCurItem);
            return;
        }
        if ((gCurCharClass & ccMonadicOperator) && (gCharClass[gScanPtr[-1]] & ccLeftOperand)) {
            /* f/ or f\: pending reduce or scan, pos = f */
            gCurItem.pos.n--;
            gLastError = PokeExec(&gCurItem, gFrameDepth);
            gCurItem.code = ecPendingReduceScan;
            gCurItem.a = gScratchByte;
            gCurItem.b = 0xFF;
            gCurItem.pos.n = gScanPtr[-1];
            gLastError = PushExec(&gCurItem);
            return;
        }
        gCurItem.code = HasLeftOperand(gScanPtr) ? ecPendingDyadic : ecPendingMonadic;
        gCurItem.a = gScratchByte;
        gCurItem.b = 0xFF;
        gLastError = PushExec(&gCurItem);
        return;
    }

endOfLine:
    /* The scan reached the start of the line */
    if ((gLastError = CollectIndexList()) != errNone)
        return;
    if (gCurItem.code == ecExecute) {
        HUnlock((Handle)gCurItem.handle);
        gLastError = PopExec(&gCurItem);
        return;
    }
    if (gCurItem.code == ecQuadInputEval) {
        if (CurTask.valueDepth < 1) {
            gLastError = errValue;
            return;
        }
        HUnlock((Handle)gCurItem.handle);
        if ((gLastError = PopExec(&gCurItem)) != errNone)
            return;
        gLastError = PopExec(&gCurItem);        /* and the ecQuadInput item */
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
        return;
    }

    /* Display the value of the line, or discard that of an assignment */
    if (CurTask.flags & TF_NO_RESULT_DISPLAY) {
        /* BUG: an assigned nested value's elements are freed here, while
           the variable still points at them (DisposeIfTemp) */
        PopAndDispose();
        CurTask.flags &= ~TF_NO_RESULT_DISPLAY;
    } else if (CurTask.valueDepth != 0) {
        if ((gLastError = DisplayValueLine()) != errNone)
            return;
        gLastError = PopAndDispose();
    }
    if (gCurItem.code == ecImmediate && CurTask.valueDepth != 0)
        gLastError = errSyntax;
    if (gLastError != errNone)
        return;

    switch (gCurItem.code) {
    case ecRBracket:
    case ecRParen:
    case ecPendingProduct:
    case ecPendingDyadic:
        gLastError = errSyntax;
        return;
    case ecLatent:
    case ecImmediate:
        CurTask.flags &= ~TF_LINE_PENDING;
        HUnlock((Handle)gCurItem.handle);
        if ((gLastError = PopExec(&gCurItem)) != errNone)
            return;
        DisposeValue(gCurItem.handle);
        gCurItem.handle = NULL;
        return;
    }
    if (gCurItem.code <= ecSIVisibleLimit) {
        gLastError = errSyntax;
        return;
    }

    /* A function line: go on with the next line, or return */
    HUnlock((Handle)gCurItem.handle);
    gMasterCount = gCurItem.a != 1;     /* not entered by a branch: advance */
    if (gMasterCount != 0)
        gCurItem.code++;
    /* BUG: b is compared sign-extended (128-255 lines return after line 1) */
    if (gCurItem.code > 0 && gCurItem.code <= (signed char)gCurItem.b) {
        gLastError = PeekExec(&gErrFrame, gFrameDepth + 1);     /* the call item */
        gTmpHandle = gErrFrame.handle;
        gTmpHandle = (*(APLFunctionHandle)gTmpHandle)->lines[gCurItem.code - 1];
        gCurItem.pos.n = VShape(*gTmpHandle)[0];
        gCurItem.handle = gTmpHandle;
        gCurItem.a = 0;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if (gMasterCount != 0 && ((*gTmpHandle)->flags2 & vf2Stop))
            gLastError = errStopPoint;
        return;
    }

    /* Return: drop the line and the call item, push the result, and empty
       every local that is not a label */
    gLastError = PopExec(&gCurItem);
    gLastError = PopExec(&gCurItem);
    gLocalsList = (LocalsListHandle)(*(APLFunctionHandle)gCurItem.handle)->locals;
    HLock((Handle)gLocalsList);
    gScanCount = ValueCount((APLValueHandle)gLocalsList);
    gLocalsIter = (LocalEntry *)VData(&(*gLocalsList)->hdr);
    while (gScanCount-- != 0) {
        gRightArg = gLocalsIter->var;
        if ((*gRightArg)->flags & vfFnResult) {
            gLastError = ObjCopyIntoVar(gRightArg, NULL);
            UnloadSeg((void *)ObjCopyIntoVar);
            if (gLastError != errNone) {
                HUnlock((Handle)gLocalsList);
                return;
            }
            if ((gLastError = PushValue(gTmpValue)) != errNone) {
                HUnlock((Handle)gLocalsList);
                return;
            }
        }
        if (!((*gRightArg)->flags & vfLocked)) {
            gLastError = SetValueCount(gLocalsIter->var, 0);
            UnloadSeg((void *)SetValueCount);
            (*gLocalsIter->var)->flags2 |= vf2NoValue;
        }
        gLocalsIter++;
    }
    HUnlock((Handle)gLocalsList);
}

/* Non-zero when the token left of the function at p ends an operand, so the
   function is used dyadically: 1 constant, 2 ')', 3 ']', 4 a name that is
   not a function, 5 a function with a result. A function at p that is the
   left arrow itself is never dyadic. ($1238A) */
long HasLeftOperand(TokenByte *p)
{
    TokenByte *cursor = p;
    TokenByte c;
    long nameLen;
    APLValueHandle fnValue;
    APLError err;

    if (*cursor == tokAssign)
        return 0;
    c = *--cursor;
    if (c == tokConst)
        return 1;
    if (c == tokRParen)                 /* tokAltRParen is not checked */
        return 2;
    if (c == tokRBracket)
        return 3;
    if (c != tokName)
        return 0;
    for (nameLen = 0; *--cursor != tokName; nameLen++)
        ;
    if ((err = LookupName(NULL, (char *)(cursor + 1), nameLen, &fnValue, NULL, NULL)) != errNone)
        return 0;
    if ((*fnValue)->type != tFunction)
        return 4;
    if ((*fnValue)->flags & vfFnResult)
        return 5;
    return 0;
}

/* At '(', '[' or the line start: fold the ecSemicolon markers on top into a
   nested list, one element per segment (0 for an empty one), and push it.
   Without a ';' nothing happens. ($1245E) */
APLError CollectIndexList(void)
{
    APLValueHandle elem, list;
    APLError err;
    struct ExecItem marker;

    list = NULL;
    for (;;) {
        if ((err = PeekExec(&marker, 0)) != errNone)
            break;
        if (marker.code != ecSemicolon)
            break;
        if ((err = PopExec(&marker)) != errNone)
            break;
        if (list == NULL) {
            err = NewValue(&list, NULL, tNested, 1, 0);
            UnloadSeg((void *)NewValue);
            if (err != errNone)
                return err;
        }
        switch (CurTask.valueDepth) {
        case 0:
            elem = NULL;                /* elided index */
            break;
        case 1:
            err = PopValue(&elem);
            break;
        default:
            err = errSyntax;
            break;
        }
        CurTask.valueDepth = (signed char)marker.b;
        /* BUG: the errors that end the loop are lost when the last segment
           holds a value (its PopValue below overwrites err), and nothing
           popped so far or the half-built list is freed */
        if (err != errNone)
            break;
        err = AppendData(list, &elem, 4);
        UnloadSeg((void *)AppendData);
        if (err != errNone)
            break;
    }
    if (err == errInternalStack)        /* the stack is empty: no marker */
        err = errNone;

    if (list != NULL) {
        /* the last (leftmost) segment */
        switch (CurTask.valueDepth) {
        case 0:
            elem = NULL;
            break;
        case 1:
            err = PopValue(&elem);
            break;
        default:
            err = errSyntax;
            break;
        }
        if (err != errNone)
            return err;
        err = AppendData(list, &elem, 4);
        UnloadSeg((void *)AppendData);
        if (err != errNone)
            return err;
        /* BUG: the list is a temporary, so disposing of it frees the
           elements, which may be variables or the values assigned */
        err = PushValue(list);
    }
    return err;
}

/* One event: idle the front window's TextEdit record and set the cursor,
   then GetNextEvent and dispatch. Returns the handler's error; restores the
   port, gCurTask and gCurEdit. ($12624) */
APLError DoOneEvent(void)
{
    WindowPtr front;
    short kind;
    GrafPtr savedPort;
    APLError err;
    long savedTask, savedEdit;
    Rect contentRect;
    Point mouse;

    ClearKey1TransFlag();
    err = errNone;
    GetPort(&savedPort);
    savedTask = gCurTask;
    savedEdit = gCurEdit;
    SystemTask();

    front = FrontWindow();
    kind = ((WindowPeek)front)->windowKind;
    if (kind < 0) {
        /* a desk accessory in front: the Commands menu goes, and the
           clipboard is handed to the desk scrap */
        if (gDAMenuState == 0) {
            gDAMenuState = 0xFF;
            DisableItem(gMenus[3], 0);
            DrawMenuBar();
            ExportScrap();
        }
    } else {
        switch (kind) {
        case dialogKind:
        case kMacAPLClipboard:
        case kMacAPLStateIndicator:
        case kMacAPLReference:
        case kMacAPLPicture:
            InitCursor();
            goto getEvent;
        case kMacAPLSession:
            TEIdle(gTasks[GetWRefCon(front)].te);
            break;
        case kMacAPLFunctionEditor:
        case kMacAPLVariableEditor:
            TEIdle(gEdits[GetWRefCon(front)].te);
            break;
        }
        /* the I-beam over the text, the arrow over the scroll bars */
        SetPort(front);
        contentRect = front->portRect;
        contentRect.bottom -= 15;
        contentRect.right -= 15;
        GetMouse(&mouse);
        if (PtInRect(mouse, &contentRect))
            SetCursor(*GetCursor(1));
        else
            InitCursor();
    }

getEvent:
    while (!GetNextEvent(everyEvent, &gEvent) && gEvent.what != nullEvent)
        ;
    switch (gEvent.what) {
    case mouseDown:
        err = DoMouseDown();
        break;
    case autoKey:
        if (gEvent.modifiers & cmdKey)
            break;
        /* fall through */
    case keyDown:
        err = DoKeyDown();
        break;
    case updateEvt:
        DoUpdate();
        UnloadSeg((void *)DoUpdate);
        break;
    case diskEvt:
        /* BUG: DoDiskEvent is empty: no DIBadMount for an unreadable disk */
        DoDiskEvent();
        UnloadSeg((void *)DoDiskEvent);
        break;
    case activateEvt:
        if (gEvent.modifiers & activeFlag)
            ActivateWindow();
        else
            DeactivateWindow();
        UnloadSeg((void *)ActivateWindow);
        break;
    case 9:
        /* unused by the Event Manager and posted by nothing in MacAPL: an
           interrupt hook for some outside program */
        err = errAttention;
        break;
    case driverEvt:
        DoDriverEvent();
        UnloadSeg((void *)DoDriverEvent);
        break;
    case app4Evt:
        /* suspend/resume (bit 0: resume; bit 1: convert the clipboard) */
        if (gEvent.message & 1) {
            if (gEvent.message & 2) {
                gClipboardState = csUnknown;
                UpdateClipboardWindow();
            }
            gInBackground = 0;
        } else {
            if (gEvent.message & 2)
                ExportScrap();
            gInBackground = -1;
        }
        break;
    }
    SetPort(savedPort);
    gCurTask = savedTask;
    gCurEdit = savedEdit;
    return err;
}

/* FindWindow dispatch of a mouse-down. ($128A4) */
APLError DoMouseDown(void)
{
    APLError err;
    long oldValue, newSize;

    err = errNone;
    switch (FindWindow(gEvent.where, &gEventWindow)) {
    case inMenuBar:
        AdjustMenus();
        UnloadSeg((void *)AdjustMenus);
        gMenuChoice = MenuSelect(gEvent.where);
        if (HiWord(gMenuChoice) != 0) {
            err = DoMenuCommand(gMenuChoice);
            UnloadSeg((void *)DoMenuCommand);
        }
        break;

    case inSysWindow:
        SystemClick(&gEvent, gEventWindow);
        break;

    case inContent:
        if (gEventWindow == gPictWindow) {
            /* the picture window has no title bar: it is dragged by its
               content */
            DragWindow(gEventWindow, gEvent.where, &gDragRect);
            break;
        }
        if (FrontWindow() != gEventWindow) {
            SelectWindow(gEventWindow);
            break;
        }
        SetPort(gEventWindow);
        GlobalToLocal(&gEvent.where);
        gHitPart = FindControl(gEvent.where, gEventWindow, &gHitControl);
        switch (((WindowPeek)gEventWindow)->windowKind) {
        case kMacAPLSession:
            gCurTask = GetWRefCon(gEventWindow);
            if (gHitPart == 0) {
                TEClick(gEvent.where, (gEvent.modifiers & shiftKey) ? (Boolean)-1 : 0, CurTask.te);
                break;
            }
            gScrollTE = CurTask.te;
            if (gHitPart == inThumb) {
                oldValue = GetControlValue(gHitControl);
                if ((gHitPart = TrackControl(gHitControl, gEvent.where, NULL)) != 0) {
                    if (gHitControl == CurTask.hScroll)
                        TEScroll(oldValue - GetControlValue(gHitControl), 0, CurTask.te);
                    else
                        TEScroll(0, oldValue - GetControlValue(gHitControl), CurTask.te);
                }
            } else if (gHitControl == CurTask.hScroll)
                TrackControl(gHitControl, gEvent.where, ActionProc(HScrollAction));
            else
                TrackControl(gHitControl, gEvent.where, ActionProc(VScrollAction));
            break;

        case kMacAPLClipboard:
            if (gHitPart == 0)
                break;
            gScrollTE = gClipTE;
            if (gHitPart == inThumb) {
                oldValue = GetControlValue(gHitControl);
                if ((gHitPart = TrackControl(gHitControl, gEvent.where, NULL)) != 0) {
                    if (gHitControl == gClipHScroll)
                        TEScroll(oldValue - GetControlValue(gHitControl), 0, gClipTE);
                    else
                        TEScroll(0, oldValue - GetControlValue(gHitControl), gClipTE);
                    if (gClipboardState == csPicture)
                        UpdateClipboardWindow();
                }
            } else if (gHitControl == gClipHScroll)
                TrackControl(gHitControl, gEvent.where, ActionProc(HScrollAction));
            else
                TrackControl(gHitControl, gEvent.where, ActionProc(VScrollAction));
            break;

        case kMacAPLStateIndicator:
            /* the 'Speed' slider */
            if (gHitPart == 0)
                break;
            if (gHitPart == inThumb)
                TrackControl(gHitControl, gEvent.where, NULL);
            else
                TrackControl(gHitControl, gEvent.where, ActionProc(ScrollStepAction));
            break;

        case kMacAPLReference:
            if (gHitPart == 0)
                break;
            gScrollTE = gRefTE;
            if (gHitPart == inThumb) {
                oldValue = GetControlValue(gHitControl);
                if ((gHitPart = TrackControl(gHitControl, gEvent.where, NULL)) != 0)
                    TEScroll(0, oldValue - GetControlValue(gHitControl), gRefTE);
            } else
                TrackControl(gHitControl, gEvent.where, ActionProc(VScrollAction));
            break;

        case kMacAPLFunctionEditor:
        case kMacAPLVariableEditor:
            if (gHitPart == 0) {
                /* BUG (new): unlike the scroll bar path below, gCurEdit is
                   not taken from the window's refCon first ($12DBC); with
                   two edit windows open the click can go to the other
                   window's text (DoOneEvent restores gCurEdit after every
                   event, so it need not be the clicked window's) */
                TEClick(gEvent.where, (gEvent.modifiers & shiftKey) ? (Boolean)-1 : 0,
                        gEdits[gCurEdit].te);
                break;
            }
            gCurEdit = GetWRefCon(gEventWindow);
            gScrollTE = gEdits[gCurEdit].te;
            if (gHitPart == inThumb) {
                oldValue = GetControlValue(gHitControl);
                if ((gHitPart = TrackControl(gHitControl, gEvent.where, NULL)) != 0) {
                    if (gHitControl == gEdits[gCurEdit].hScroll)
                        TEScroll(oldValue - GetControlValue(gHitControl), 0, gScrollTE);
                    else {
                        TEScroll(0, oldValue - GetControlValue(gHitControl), gScrollTE);
                        if (((WindowPeek)gEventWindow)->windowKind == kMacAPLFunctionEditor)
                            DrawFnLineNumbers(gScrollTE);
                    }
                }
            } else if (gHitControl == gEdits[gCurEdit].hScroll)
                TrackControl(gHitControl, gEvent.where, ActionProc(HScrollAction));
            else
                TrackControl(gHitControl, gEvent.where, ActionProc(VScrollAction));
            break;
        }
        break;

    case inDrag:
        /* a double-click on the title bar zooms */
        if (IsDoubleClick() && ToggleZoom())
            break;
        DragWindow(gEventWindow, gEvent.where, &gDragRect);
        break;

    case inGrow:
        SetPort(gEventWindow);
        if (IsDoubleClick() && ToggleZoom())
            break;
        if ((newSize = GrowWindow(gEventWindow, gEvent.where, &gGrowLimits)) != 0)
            RelayoutWindow(gEventWindow, newSize);
        break;

    case inGoAway:
        if (TrackGoAway(gEventWindow, gEvent.where))
            CloseFrontWindow();
        break;

    case inZoomIn:
        if (TrackBox(gEventWindow, gEvent.where, inZoomIn)) {
            ZoomWindow(gEventWindow, inZoomIn, (Boolean)-1);
            RelayoutWindow(gEventWindow, 0);
        }
        break;

    case inZoomOut:
        if (TrackBox(gEventWindow, gEvent.where, inZoomOut)) {
            ZoomWindow(gEventWindow, inZoomOut, (Boolean)-1);
            RelayoutWindow(gEventWindow, 0);
        }
        break;
    }
    BlockMove(&gEvent, &gPrevEvent, sizeof(EventRecord));     /* for IsDoubleClick */
    return err;
}

/* TrackControl action of a horizontal scroll bar: 7 pixels a click, 140 a
   page, clamped to the control's range; scrolls gScrollTE.
   TrackControl calls it through a Pascal glue at $1305A (pop the return
   address, the part code and the control into A0, D1 and D0, save D3-D7,
   A3, A4, call, restore, return). The binary also sets a flag (-1 for the up
   parts, 0 for the down parts) that is never read. ($12F10) */
void HScrollAction(ControlHandle control0, short w1)
{
    long delta, newValue;
    short limit;

    switch (w1) {
    case inUpButton:   delta = 7;    break;
    case inDownButton: delta = -7;   break;
    case inPageUp:     delta = 140;  break;
    case inPageDown:   delta = -140; break;
    default:           delta = 0;    break;
    }
    newValue = GetControlValue(control0) - delta;
    if (GetControlMaximum(control0) < newValue) {
        limit = GetControlMaximum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMaximum(control0);
    } else if (GetControlMinimum(control0) > newValue) {
        limit = GetControlMinimum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMinimum(control0);
    }
    if (delta == 0)
        return;
    TEScroll(delta, 0, gScrollTE);
    SetControlValue(control0, newValue);
    if (gEventWindow == gClipWindow)
        UpdateClipboardWindow();
}

/* The same for a vertical scroll bar: 12 pixels a click, 120 a page; the
   function editor's line numbers are redrawn. Pascal glue at $131B8.
   ($13070) */
void VScrollAction(ControlHandle control0, short w1)
{
    long delta, newValue;
    short limit;

    switch (w1) {
    case inUpButton:   delta = 12;   break;
    case inDownButton: delta = -12;  break;
    case inPageUp:     delta = 120;  break;
    case inPageDown:   delta = -120; break;
    default:           delta = 0;    break;
    }
    newValue = GetControlValue(control0) - delta;
    if (GetControlMaximum(control0) < newValue) {
        limit = GetControlMaximum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMaximum(control0);
    } else if (GetControlMinimum(control0) > newValue) {
        limit = GetControlMinimum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMinimum(control0);
    }
    if (delta == 0)
        return;
    TEScroll(0, delta, gScrollTE);
    if (((WindowPeek)gEventWindow)->windowKind == kMacAPLFunctionEditor)
        DrawFnLineNumbers(gScrollTE);
    SetControlValue(control0, newValue);
    if (gEventWindow == gClipWindow)
        UpdateClipboardWindow();
}

/* TrackControl action of the State Indicator's 'Speed' slider: the arrows
   step the value by 1, the page parts by 10 (up decreases), clamped to the
   range. Nothing is scrolled; the clamped delta is computed but not used.
   ($131CE) */
void ScrollStepAction(ControlHandle control0, short w1)
{
    long delta, newValue;
    short limit;

    switch (w1) {
    case inUpButton:   delta = 1;   break;
    case inDownButton: delta = -1;  break;
    case inPageUp:     delta = 10;  break;
    case inPageDown:   delta = -10; break;
    default:           delta = 0;   break;
    }
    newValue = GetControlValue(control0) - delta;
    if (GetControlMaximum(control0) < newValue) {
        limit = GetControlMaximum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMaximum(control0);
    } else if (GetControlMinimum(control0) > newValue) {
        limit = GetControlMinimum(control0);
        delta = (short)(GetControlValue(control0) - limit);
        newValue = GetControlMinimum(control0);
    }
    (void)delta;
    SetControlValue(control0, newValue);
}

/* ScrollStepActionGlue ($132DA; Ghidra starts it at $132DC, two bytes in):
   the Pascal glue in front of ScrollStepAction, which DoMouseDown passes to
   TrackControl for the 'Speed' slider. It pops the return address into A0,
   the part code into D1 and the control into D0, pushes A0 back, saves
   D3-D7, A3 and A4 around the call to ScrollStepAction and returns. */

/* The second click of a double-click: within DoubleTime of the previous
   event (any event, not only a mouse-down). ($132F0) */
long IsDoubleClick(void)
{
    return (unsigned long)(gEvent.when - gPrevEvent.when) <= (unsigned long)DoubleTime;
}

/* ($13310) */
void SetWatchCursor(void)
{
    SetCursor(*GetCursor(watchCursor));
}

/* A key-down: a menu key with Command, otherwise the key mapped to the APL
   font and handed to the front window. ($1332A) */
long DoKeyDown(void)
{
    WindowPtr front;
    long refCon;
    APLError err;
    unsigned char ch;

    ch = gEvent.message & 0xFF;
    err = errNone;
    if (gEvent.modifiers & cmdKey) {
        AdjustMenus();
        UnloadSeg((void *)AdjustMenus);
        gMenuChoice = MenuKey(ch);
        if (HiWord(gMenuChoice) != 0) {
            err = DoMenuCommand(gMenuChoice);
            UnloadSeg((void *)DoMenuCommand);
        }
        return err;
    }

    ch = gKeyMap[ch];
    front = FrontWindow();
    refCon = GetWRefCon(front);
    switch (((WindowPeek)front)->windowKind) {
    case kMacAPLSession:
        /* type-ahead, unless the workspace waits for an editor */
        if (!(gTasks[refCon].inputMode == 1 && gTasks[refCon].editWindowIndex < 0)) {
            SysBeep(1);
            /* BUG (new): a bare return in the source; D0 still holds 1 here
               (the test's flag byte) unless SysBeep changes it, and
               DoOneEvent passes it on as an error */
            return 1;
        }
        CharQueueAppend(gTasks[refCon].inputQueue, ch);
        break;
    case kMacAPLReference:
        ReferenceFindKey(ch);
        UnloadSeg((void *)ReferenceFindKey);
        break;
    case kMacAPLFunctionEditor:
        TEKey(ch, gEdits[refCon].te);
        if (ch == tokCR || ch == tokBackspace)
            DrawFnLineNumbers(gEdits[refCon].te);
        gEdits[refCon].flags |= kEditModified;
        /* BUG (new): a bare return; D0 is still refCon (the edit window's
           index, kept through the 32-bit multiply), which DoOneEvent passes
           on as an error: typing in edit window 1, 2 or 3 reports error 1,
           2 or 3 */
        return refCon;
    case kMacAPLVariableEditor:
        TEKey(ch, gEdits[refCon].te);
        gEdits[refCon].flags |= kEditModified;
        return refCon;                          /* BUG (new): as above */
    default:
        SysBeep(1);
        break;
    }
    return err;
}

/* Append the byte c to a character queue (the type-ahead queue or the
   session output buffer). ($1354A) */
void CharQueueAppend(Handle h0, char c1)
{
    CharQueue *q;
    long used;

    used = GetHandleSize(h0) - 0x10;
    /* BUG (new): the full test and the compaction use readPos and writePos
       the wrong way round. A queue that fills up before it has been read to
       the end is neither grown nor compacted, and the byte goes past the end
       of the handle; a paste of more than the queue holds into the session
       does this ($13570) */
    if (used == ((CharQueue *)*h0)->readPos) {
        HLock(h0);
        q = (CharQueue *)*h0;
        if (q->writePos != 0) {
            BlockMove(q->data + q->writePos, q->data, used - q->writePos);
            q->readPos -= q->writePos;
            if (q->writePos > 100) {
                HUnlock(h0);
                SetHandleSize(h0, GetHandleSize(h0) - q->writePos + 100);
            }
            q->writePos = 0;
        } else {
            /* BUG (new): unlocks the master pointer's target, not h0, so the
               SetHandleSize below runs on a locked handle and fails (not
               checked) unless there is free space behind it ($1361C) */
            HUnlock((Handle)q);
            SetHandleSize(h0, GetHandleSize(h0) + 100);
        }
        HUnlock(h0);
    }
    q = (CharQueue *)*h0;
    q->data[q->writePos++] = c1;
    q->count++;
}

/* Quit; also the resume procedure passed to InitDialogs, so "Resume" after
   a system error quits. ($13672) */
void QuitApp(void)
{
    SetKey1TransFlag();
    ExitToShell();
}

/* Set the byte at Key1Trans+2 (the keyboard translator) to $FF before
   quitting; ClearKey1TransFlag clears it. Presumably a flag of an APL
   keyboard translator that is not part of the release. ($13684) */
void SetKey1TransFlag(void)
{
    Key1Trans[2] = 0xFF;
}
