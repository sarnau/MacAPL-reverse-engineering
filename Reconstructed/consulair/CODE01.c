/* CODE 1 (main, the interpreter's step, event handling, scrolling, the type-ahead
 * queue) in the form Consulair Mac C 5.02 compiles into MacAPL's exact bytes: CODE 1
 * from $0A04 to its end (CODE 1's first $A04 bytes are Consulair's runtime library):
 * all 11416 bytes, 7973 decided by the compiler and identical, 3443 in 1536 fields
 * filled in by the linker.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-range Reconstructed/consulair/CODE01.c 1 A04
 *
 * All 1536 fields are consistent. Three of them ($146C, $150A, $1550, the three
 * gCurItem.a = gScratchByte) taught the tool a rule: their .Rel bytes are 03 0045 0000
 * 0A 82 42 1B 6D 03 0049 51 20 51 C2, and the last 51 (the destination field) belongs
 * to the earlier reference (gCurItem+$A), the latest one still without a field.
 *
 * Same behaviour as src/CODE01_main.c, bugs included. What the exact form showed:
 *  - InterpStep has no 'return': all 88 exits are 'goto done;' to a label before its
 *    closing brace (a return puts the epilogue at the first one; MacAPL jumps forward to
 *    the one epilogue at the end);
 *  - the scheduler is a label and a do/while: nextEvent: ...; gScratchByte = 0; do { if
 *    (++gCurTask >= 4) gCurTask = 0; if (gScratchByte++ > 4) goto nextEvent; } while
 *    (!CurTask.wsRoot); gScratchByte is unsigned (bls), gMasterCount too (main's bcc);
 *  - the exec-code switch has no default; its bodies are in the source order -23/-22,
 *    -6, -21, -30, -41, -31, -52/-51/-50 (an endless loop followed by a dead break), -40,
 *    0, -60; the pending dyadic and product cases are if / else if / else chains with
 *    one exit after them; the quad-input case jumps back to startLine (inside the
 *    immediate-line if) and shares its reset code through a label inside 'if (gLastError)';
 *  - the call-pending case is two separate ifs: the valueDepth switch (cases 0, 1,
 *    default: gArgCount = 2; goto haveArgs;) and if (rightArg) { ...; haveArgs: ... },
 *    then gArgCount = 0; goto haveArgs; (src/: if / else if / else);
 *  - the token switch: ':', '@', comment, constant, name, ')', ';', '(', ']', '[',
 *    default (no break); the name case is if (type != 8) { ... exit } before the function
 *    path; '[' tests if (!gLastError) if (code == -31 && a == 210) (an && chain inside
 *    a nested if);
 *  - nested ifs where src/ has &&: sysId == 17, the bare branch arrow, the char-class
 *    tests, if (gMasterCount) if (stop); materialised in D0.b: the "read a line" test,
 *    code == -1 && valueDepth, code > 0 && b >= code (b on the left);
 *  - the error-path PushExec(&gCurItem, 0L) has a second argument (clr.l D1);
 *  - a function's lines are indexed from +$18 by line number (lines[n] is line n; with
 *    lines[n - 1] at +$1C the compiler keeps the subtraction): MacAPL.h's
 *    APLFunctionLines; the first line and the locals are APLFunction's lines[0] and locals;
 *  - VData yields unsigned char * (MacAPL.h's UVData; a cast of the whole sum moves the
 *    +$10), except where it is stored into CurTask.lineCur (a char *), which takes
 *    MacAPL.h's VData: a (char *) cast of UVData moves the +$10 after the gTasks address;
 *  - HasLeftOperand: c is a register char (D6), p is decremented in place; locals
 *    nameLen, err, fnValue; CollectIndexList's loop is while (!(err = PeekExec(..))),
 *    locals marker, err, list, elem, and both defaults end in break;
 *  - DoOneEvent: GetNextEvent is a label and a backward goto in two nested ifs, getEvent:
 *    if (!GetNextEvent(..)) if (gEvent.what) goto getEvent; the window-kind switch ends
 *    with the InitCursor case (goto getEvent); the event cases are in the order 5 (falls
 *    into 3), 3, 1, 8, 6, 7, 9, 11, 15, the last with break; contentRect.right is
 *    decreased before bottom;
 *  - DoMouseDown has one local (err); grow's newSize and each thumb branch's oldValue
 *    are block locals (adda.w #-4,SP); IsDoubleClick/ToggleZoom are nested ifs; the
 *    FindWindow cases are in the order 1, 2, 4, 5, 6, 7, 8, 3, the window kinds 128,
 *    129, 132/133, 131, 130, all with break; Points go as &gEvent.where;
 *  - the scroll actions have no 'limit': delta = GetCtlValue(c) - GetCtlMax(c) (a word
 *    subtraction); frames delta, upFlag (V and step: an unused long), newValue; each
 *    Pascal glue ($1305A, $131B8, $132DA) is an #asm block after its action's final
 *    'return;' (ScrollStepAction's return places its epilogue before the glue);
 *  - DoKeyDown's session and editor exits are bare 'return;'; the session test is
 *    inputMode != 1 || editWindowIndex >= 0; the default has no break;
 *  - CharQueueAppend: h is a register parameter (A4), q a register (A3), used the one
 *    memory local; IsDoubleClick compares unsigned; SetSwitcherBackground has two
 *    locals; SetKey1TransFlag is *(char *)(Key1Trans + 2) = -1 (long arithmetic).
 */
#include "MacAPL.h"

void BeepEvery64Seconds()
{
    if ((Time & 0x3F) == 0)
        SysBeep(1);
}

void SetSwitcherBackground(inBackground)
long inBackground;
{
    struct SwitcherInfo *info;
    Handle appInfo;

    if (inBackground)
        gInBackground = -1;
    else
        gInBackground = 0;
    info = SwitcherGlobals;
    appInfo = info->appInfo;
    *(long *)(*appInfo + 6) = inBackground;
}

void main()
{
    ApplLimit -= 0x3000;
    for (gMasterCount = 64; gMasterCount < 1000; gMasterCount += 64)
        MoreMasters();
    InitApplication();
    UnloadSeg(InitApplication);
    gLastError = 0;
    gCurItem.handle = 0;
    for (;;)
        InterpStep();
}

void InterpStep()
{
    if (gCurItem.handle)
        HUnlock(gCurItem.handle);

    if (gLastError) {
        gErrFrame.pos = 0;
        gErrFrame.handle = 0;
        for (gFrameDepth = 0; gFrameDepth < CurTask.execDepth; gFrameDepth++) {
            if ((gTmpErr = PeekExec(&gErrFrame, gFrameDepth)) != 0)
                break;
            if (gErrFrame.code > -10)
                break;
        }
        ReportAPLError(gLastError, gErrFrame.handle, gErrFrame.pos);
        UnloadSeg(ReportAPLError);
    }
    gErrorJustReported = 0;

nextEvent:
    gLastError = DoOneEvent();
    if (gLastError)
        goto done;
    gScratchByte = 0;
    do {
        if (++gCurTask >= 4)
            gCurTask = 0;
        if (gScratchByte++ > 4)
            goto nextEvent;
    } while (!CurTask.wsRoot);

    gFrameDepth = 0;
    gLastError = PeekExec(&gCurItem, gFrameDepth);
    if (gLastError == 21 || !gLastError && gCurItem.code > 0 && gCurItem.pos < 0) {
        gLastError = 0;
        if (!CurTask.linePending) {
            while (PopAndDispose() == 0)
                ;
            PrintInputPrompt();
            CurTask.linePending = 1;
            UnloadSeg(PrintInputPrompt);
            gLastError = SetValueCount(CurTask.inputLine, 0L);
            UnloadSeg(SetValueCount);
            (*CurTask.inputLine)->shape[0] = 0;
            (*CurTask.inputLine)->type = 1;
        }
        if (!ReadLineChar(CurTask.inputLine))
            goto done;
        UnloadSeg(ReadLineChar);
        gCurItem.code = -1;
        gCurItem.handle = CurTask.inputLine;
        gLastError = TokenizeLine(&gCurItem.handle);
        UnloadSeg(TokenizeLine);
        if (gLastError) {
            gCurItem.pos = 0;
            PushExec(&gCurItem, 0L);
            goto done;
        }
        if (gCurItem.handle == CurTask.inputLine) {
            gLastError = 1;
            goto done;
        }
startLine:
        (*gCurItem.handle)->temporary = 0;
        gCurItem.pos = (*gCurItem.handle)->shape[0];
        CurTask.lineCur = VData(*gCurItem.handle);
        CurTask.lineEnd = CurTask.lineCur + gCurItem.pos - 1;
        gCurItem.a = CurTask.valueDepth;
        gLastError = PushExec(&gCurItem);
        CurTask.noResultDisplay = 0;
        CurTask.latentItem = gCurItem;
        goto done;
    }
    if (gLastError)
        goto done;

    switch (gCurItem.code) {
    case -23:
    case -22:
        if (!gCurItem.b)
            goto done;
        gLastError = PopExec(&gCurItem);
        goto done;
    case -6:
        if (!CurTask.linePending) {
            HLock(CurTask.quadSF);
            PutChars(UVData(*CurTask.quadSF), (*CurTask.quadSF)->shape[0]);
            UnloadSeg(PutChars);
            HUnlock(CurTask.quadSF);
            CurTask.linePending = 1;
            gLastError = 0;
            goto resetLine;
        }
        if (!ReadLineChar(gCurItem.handle))
            goto done;
        gLastError = TokenizeLine(&gCurItem.handle);
        UnloadSeg(TokenizeLine);
        if (gLastError) {
resetLine:
            SetValueCount(gCurItem.handle, 0L);
            UnloadSeg(SetValueCount);
            (*gCurItem.handle)->shape[0] = 0;
            (*gCurItem.handle)->type = 1;
            goto done;
        }
        if (!(*gCurItem.handle)->shape[0]) {
            CurTask.linePending = 0;
            goto resetLine;
        }
        gLastError = PeekValue(&gTmpValue, 0L);
        if (!gLastError)
            if ((*gTmpValue)->sysId == 17) {
                gLastError = PopValue(&gTmpValue);
                if (gLastError)
                    goto done;
            }
        gCurItem.code = -5;
        goto startLine;
    case -21:
        if (!ReadLineChar(gCurItem.handle))
            goto done;
        gLastError = PopExec(&gCurItem);
        goto done;
    case -30:
        if (CurTask.valueDepth <= 0)
            gLastError = 6;
        else if (CurTask.valueDepth >= 2) {
            gLastError = PopExec(&gCurItem);
            if (gLastError)
                goto done;
            CurTask.noResultDisplay = 0;
            gLastError = CallDyadicPrim((long)(char)gCurItem.a);
            UnloadSeg(CallDyadicPrim);
        } else
            for (gFrameDepth = 1; ; gFrameDepth++) {
                gLastError = PeekExec(&gCurItem, gFrameDepth);
                if (gLastError)
                    goto done;
                if (gCurItem.code > -10)
                    goto scanLine;
            }
        goto done;
    case -41:
        if (CurTask.valueDepth <= 0)
            gLastError = 6;
        else if (CurTask.valueDepth >= 2) {
            gLastError = PopExec(&gCurItem);
            if (gLastError)
                goto done;
            CurTask.noResultDisplay = 0;
            gLastError = CallProduct();
        } else
            for (gFrameDepth = 1; ; gFrameDepth++) {
                gLastError = PeekExec(&gCurItem, gFrameDepth);
                if (gLastError)
                    goto done;
                if (gCurItem.code > -10)
                    goto scanLine;
            }
        goto done;
    case -31:
        if (CurTask.valueDepth < 1)
            gLastError = 6;
        else {
            gLastError = PeekExec(&gCurItem, 0L);
            if (gLastError)
                goto done;
            gScratchByte = gCurItem.a;
            for (gFrameDepth = 0; ; gFrameDepth++) {
                gLastError = PeekExec(&gCurItem, gFrameDepth);
                if (gLastError)
                    goto done;
                if (gCurItem.code > -10)
                    break;
            }
            HLock(gCurItem.handle);
            gScanPtr = UVData(*gCurItem.handle) + gCurItem.pos;
            if (gScratchByte == 210) {
                CurTask.noResultDisplay = 1;
                if (*--gScanPtr == 93)
                    goto scanLine;
                if (*gScanPtr != 38) {
                    gLastError = 6;
                    goto done;
                }
                for (gScratchByte = 0; *--gScanPtr != 38; gScratchByte++)
                    ;
                gLastError = AssignName(gScanPtr + 1, (long)gScratchByte);
                UnloadSeg(AssignName);
                if (gLastError)
                    goto done;
                gScanPtr--;
                gCurItem.pos -= (unsigned char)(gScratchByte + 2);
                gLastError = PokeExec(&gCurItem, gFrameDepth);
                gLastError = PopExec(&gCurItem);
            } else {
                gLastError = PopExec(&gCurItem);
                gCurCharClass = gCharClass[gScratchByte];
                CurTask.noResultDisplay = 0;
                gLastError = CallMonadicPrim((long)gScratchByte);
                UnloadSeg(CallMonadicPrim);
                gScanPtr--;
            }
        }
        goto done;
    case -52:
    case -51:
    case -50:
        for (gFrameDepth = 1; ; gFrameDepth++) {
            gLastError = PeekExec(&gCurItem, gFrameDepth);
            if (gLastError)
                goto done;
            if (gCurItem.code > -10)
                goto scanLine;
        }
        break;
    case -40:
        if (CurTask.valueDepth < 1) {
            gLastError = 6;
            goto done;
        }
        gLastError = PopExec(&gCurItem);
        if (gLastError)
            goto done;
        gLastError = CallMonadicOperator();
        UnloadSeg(CallMonadicOperator);
        CurTask.noResultDisplay = 0;
        goto done;
    case 0:
        if ((*gCurItem.handle)->fnLeftArg)
            switch (CurTask.valueDepth) {
            case 0:
                gLastError = 6;
                goto done;
            case 1:
                for (gFrameDepth = 1; ; gFrameDepth++) {
                    gLastError = PeekExec(&gCurItem, gFrameDepth);
                    if (gLastError)
                        goto done;
                    if (gCurItem.code > -10)
                        goto scanLine;
                }
            default:
                gArgCount = 2;
                goto haveArgs;
            }
        if ((*gCurItem.handle)->fnRightArg) {
            if (CurTask.valueDepth < 1) {
                gLastError = 6;
                goto done;
            }
            gArgCount = 1;
haveArgs:
            if ((*gCurItem.handle)->sysId) {
                gLastError = CallSystemName(gCurItem.handle, 0L);
                UnloadSeg(CallSystemName);
                if (gLastError)
                    goto done;
                PopExec(&gCurItem);
                goto done;
            }
            gCurItem.code = 1;
            gCurItem.a = 0;
            gCallFn = gCurItem.handle;
            gTmpHandle = (*(APLFunctionHandle)gCallFn)->lines[0];
            gCurItem.pos = (*gTmpHandle)->shape[0];
            gCurItem.handle = gTmpHandle;
            gLastError = PushExec(&gCurItem);
            if ((*gTmpHandle)->stop) {
                gLastError = 32;
                goto done;
            }
            if (!(*gCallFn)->fnRightArg)
                goto done;
            gLastError = PopValue(&gRightArg);
            if ((*gCallFn)->fnLeftArg) {
                gLeftArg = gRightArg;
                gLastError = PopValue(&gLeftArg);
            }
            gLocalsList = (*(APLFunctionHandle)gCallFn)->locals;
            HLock(gLocalsList);
            gLocalsIter = (LocalEntry *)UVData(*gLocalsList);
            gScanCount = ValueCount(gLocalsList);
            while (gScanCount-- != 0) {
                if ((*gLocalsIter->var)->fnRightArg)
                    gLastError = ObjCopyIntoVar(gRightArg, gLocalsIter->var);
                else if ((*gLocalsIter->var)->fnLeftArg)
                    gLastError = ObjCopyIntoVar(gLeftArg, gLocalsIter->var);
                gLocalsIter++;
            }
            UnloadSeg(ObjCopyIntoVar);
            HUnlock(gLocalsList);
            goto done;
        }
        gArgCount = 0;
        goto haveArgs;
    case -60:
        if (Ticks >= gCurItem.pos)
            gLastError = PopExec(&gCurItem);
        goto done;
    }

scanLine:
    if (!gCurItem.pos)
        goto endOfLine;
    if (gCurItem.pos < 0)
        goto done;
    HLock(gCurItem.handle);
    gScanPtr = UVData(*gCurItem.handle) + gCurItem.pos - 1;
    gScratchByte = *gScanPtr;
    switch (gScratchByte) {
    case 58:
        goto endOfLine;
    case 64:
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        goto done;
    case 199:
        gCurItem.pos--;
        while (*--gScanPtr != 199)
            gCurItem.pos--;
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        goto done;
    case 37:
        gScanPtr -= 4;
        gTmpHandle = *(APLValueHandle *)gScanPtr;
        gLastError = PushValue(gTmpHandle);
        if (gLastError)
            goto done;
        gCurItem.pos -= 6;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        goto done;
    case 38:
        for (gScanCount = 0; *--gScanPtr != 38; gScanCount++)
            ;
        gCurItem.pos -= gScanCount + 2;
        PokeExec(&gCurItem, gFrameDepth);
        gLastError = LookupName(0L, gScanPtr + 1, gScanCount, &gTmpHandle, 0L, 0L);
        if (gLastError)
            goto done;
        if ((*gTmpHandle)->type != 8) {
            if ((*gTmpHandle)->sysId) {
                gLastError = CallSystemName(gTmpHandle, 0L);
                UnloadSeg(CallSystemName);
                if (gLastError)
                    goto done;
            }
            gLastError = PushValue(gTmpHandle);
            goto done;
        }
        gCurItem.code = 0;
        gCurItem.a = CurTask.valueDepth;
        gCurItem.b = (*gTmpHandle)->shape[0] - 2;
        if (!(*gTmpHandle)->fnRightArg)
            gArgCount = 0;
        else {
            if ((char)gCurItem.a < 1) {
                gLastError = 6;
                goto done;
            }
            gArgCount = HasLeftOperand(gScanPtr) ? (char)2 : (char)1;
        }
        gCurItem.pos = gArgCount;
        if (gArgCount != 2 && (*gTmpHandle)->fnLeftArg) {
            gLastError = 6;
            goto done;
        }
        if (gArgCount == 2 && !(*gTmpHandle)->fnLeftArg) {
            gLastError = 6;
            goto done;
        }
        HUnlock(gCurItem.handle);
        gCurItem.handle = gTmpHandle;
        gLastError = PushExec(&gCurItem);
        goto done;
    case 41:
    case 132:
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        HUnlock(gCurItem.handle);
        gCurItem.handle = 0;
        gCurItem.code = -50;
        gCurItem.a = CurTask.execDepth;
        gCurItem.b = CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        goto done;
    case 59:
        HUnlock(gCurItem.handle);
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        gCurItem.handle = 0;
        gCurItem.code = -52;
        gCurItem.a = CurTask.execDepth;
        gCurItem.b = CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        goto done;
    case 40:
    case 131:
        HUnlock(gCurItem.handle);
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        gLastError = CollectIndexList();
        if (gLastError)
            goto done;
        gLastError = PeekExec(&gCurItem, 0L);
        if (gCurItem.code != -50) {
            gLastError = 6;
            goto done;
        }
        gLastError = PopExec(&gCurItem);
        if (CurTask.valueDepth > 1) {
            gLastError = 6;
            goto done;
        }
        if (CurTask.valueDepth != 1) {
            gLastError = 10;
            goto done;
        }
        CurTask.valueDepth += gCurItem.b;
        goto done;
    case 93:
        HUnlock(gCurItem.handle);
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        gCurItem.handle = 0;
        gCurItem.code = -51;
        gCurItem.a = CurTask.execDepth;
        gCurItem.b = CurTask.valueDepth;
        CurTask.valueDepth = 0;
        gLastError = PushExec(&gCurItem);
        goto done;
    case 91:
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if (gLastError)
            goto done;
        gLastError = CollectIndexList();
        if (gLastError)
            goto done;
        gLastError = PeekExec(&gCurItem, 0L);
        if (gCurItem.code != -51) {
            gLastError = 6;
            goto done;
        }
        if (CurTask.valueDepth > 1) {
            gLastError = 6;
            goto done;
        }
        if (CurTask.valueDepth != 1) {
            gLastError = 10;
            goto done;
        }
        CurTask.valueDepth += gCurItem.b;
        gLastError = PeekExec(&gCurItem, 1L);
        if (!gLastError)
            if (gCurItem.code == -31 && gCurItem.a == 210) {
                CurTask.noResultDisplay = 1;
                if (*--gScanPtr != 38) {
                    gLastError = 6;
                    goto done;
                }
                for (gScratchByte = 0; *--gScanPtr != 38; gScratchByte++)
                    ;
                gLastError = AssignIndexed(gScanPtr + 1, (long)gScratchByte);
                UnloadSeg(AssignIndexed);
                if (gLastError)
                    goto done;
                gScanPtr--;
                for (gFrameDepth = 0; ; gFrameDepth++) {
                    gLastError = PeekExec(&gCurItem, gFrameDepth);
                    if (gLastError)
                        goto done;
                    if (gCurItem.code > -10)
                        break;
                }
                HUnlock(gCurItem.handle);
                gCurItem.pos -= (unsigned char)(gScratchByte + 2);
                gLastError = PokeExec(&gCurItem, gFrameDepth);
                if (gLastError)
                    goto done;
                gLastError = PopExec(&gCurItem);
                if (gLastError)
                    goto done;
                gLastError = PopExec(&gCurItem);
                goto done;
            }
        gCurItem.code = -30;
        gCurItem.a = 91;
        gCurItem.b = -1;
        gLastError = PokeExec(&gCurItem, 0L);
        goto done;
    default:
        gCurItem.pos--;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if (gScratchByte == 212)
            if ((*gCurItem.handle)->shape[0] == 1) {
                gLastError = NakedBranchUnwind();
                UnloadSeg(NakedBranchUnwind);
                goto done;
            }
        gCurCharClass = gCharClass[gScratchByte];
        if (gCurCharClass & 0x2000)
            if (gCharClass[gScanPtr[-1]] & 0x800)
                goto done;
        if (gCurCharClass & 0x800)
            if ((gCharClass[gScanPtr[-1]] & 0x1000) && (gCharClass[gScanPtr[1]] & 0x2000)) {
                gCurItem.pos--;
                gLastError = PokeExec(&gCurItem, gFrameDepth);
                gCurItem.code = -41;
                gCurItem.a = gScratchByte;
                gCurItem.b = -1;
                gCurItem.pos = gScanPtr[1];
                gCurItem.pos <<= 8;
                gCurItem.pos |= gScanPtr[-1];
                gLastError = PushExec(&gCurItem);
                goto done;
            }
        if (gCurCharClass & 0x400)
            if (gCharClass[gScanPtr[-1]] & 0x1000) {
                gCurItem.pos--;
                gLastError = PokeExec(&gCurItem, gFrameDepth);
                gCurItem.code = -40;
                gCurItem.a = gScratchByte;
                gCurItem.b = -1;
                gCurItem.pos = gScanPtr[-1];
                gLastError = PushExec(&gCurItem);
                goto done;
            }
        gCurItem.code = HasLeftOperand(gScanPtr) ? -30 : -31;
        gCurItem.a = gScratchByte;
        gCurItem.b = -1;
        gLastError = PushExec(&gCurItem);
    }
    goto done;

endOfLine:
    gLastError = CollectIndexList();
    if (gLastError)
        goto done;
    if (gCurItem.code == -7) {
        HUnlock(gCurItem.handle);
        gLastError = PopExec(&gCurItem);
        goto done;
    }
    if (gCurItem.code == -5) {
        if (CurTask.valueDepth < 1) {
            gLastError = 10;
            goto done;
        }
        HUnlock(gCurItem.handle);
        gLastError = PopExec(&gCurItem);
        if (gLastError)
            goto done;
        gLastError = PopExec(&gCurItem);
        CurTask.noResultDisplay = 0;
        goto done;
    }
    if (CurTask.noResultDisplay) {
        PopAndDispose();
        CurTask.noResultDisplay = 0;
    } else if (CurTask.valueDepth) {
        gLastError = DisplayValueLine();
        if (gLastError)
            goto done;
        gLastError = PopAndDispose();
    }
    if (gCurItem.code == -1 && CurTask.valueDepth)
        gLastError = 6;
    if (gLastError)
        goto done;
    switch (gCurItem.code) {
    case -2:
    case -1:
        CurTask.linePending = 0;
        HUnlock(gCurItem.handle);
        gLastError = PopExec(&gCurItem);
        if (gLastError)
            goto done;
        DisposeValue(gCurItem.handle);
        gCurItem.handle = 0;
        goto done;
    case -51:
    case -50:
    case -41:
    case -30:
        gLastError = 6;
        goto done;
    }
    if (gCurItem.code <= -10) {
        gLastError = 6;
        goto done;
    }
    HUnlock(gCurItem.handle);
    gMasterCount = gCurItem.a != 1;
    if (gMasterCount)
        gCurItem.code++;
    if (gCurItem.code > 0 && gCurItem.b >= gCurItem.code) {
        gLastError = PeekExec(&gErrFrame, gFrameDepth + 1);
        gTmpHandle = gErrFrame.handle;
        gTmpHandle = (*(APLFunctionLinesHandle)gTmpHandle)->lines[gCurItem.code];
        gCurItem.pos = (*gTmpHandle)->shape[0];
        gCurItem.handle = gTmpHandle;
        gCurItem.a = 0;
        gLastError = PokeExec(&gCurItem, gFrameDepth);
        if (gMasterCount)
            if ((*gTmpHandle)->stop)
                gLastError = 32;
        goto done;
    }
    gLastError = PopExec(&gCurItem);
    gLastError = PopExec(&gCurItem);
    gLocalsList = (*(APLFunctionHandle)gCurItem.handle)->locals;
    HLock(gLocalsList);
    gScanCount = ValueCount(gLocalsList);
    gLocalsIter = (LocalEntry *)UVData(*gLocalsList);
    while (gScanCount-- != 0) {
        gRightArg = gLocalsIter->var;
        if ((*gRightArg)->fnResult) {
            gLastError = ObjCopyIntoVar(gRightArg, 0L);
            UnloadSeg(ObjCopyIntoVar);
            if (gLastError) {
                HUnlock(gLocalsList);
                goto done;
            }
            gLastError = PushValue(gTmpValue);
            if (gLastError) {
                HUnlock(gLocalsList);
                goto done;
            }
        }
        if (!(*gRightArg)->locked) {
            gLastError = SetValueCount(gLocalsIter->var, 0L);
            UnloadSeg(SetValueCount);
            (*gLocalsIter->var)->noValue = 1;
        }
        gLocalsIter++;
    }
    HUnlock(gLocalsList);
done:
    ;
}

long HasLeftOperand(p)
unsigned char *p;
{
    register char c;
    long nameLen;
    long err;
    APLValueHandle fnValue;

    if (*p == 210)
        return 0;
    c = *--p;
    if (c == 37)
        return 1;
    if (c == 41)
        return 2;
    if (c == 93)
        return 3;
    if (c != 38)
        return 0;
    for (nameLen = 0; *--p != 38; nameLen++)
        ;
    err = LookupName(0L, p + 1, nameLen, &fnValue, 0L, 0L);
    if (err)
        return 0;
    if ((*fnValue)->type != 8)
        return 4;
    if ((*fnValue)->fnResult)
        return 5;
    return 0;
}

long CollectIndexList()
{
    ExecItem marker;
    long err;
    APLValueHandle list;
    APLValueHandle elem;

    list = 0;
    while (!(err = PeekExec(&marker, 0L))) {
        if (marker.code != -52)
            break;
        err = PopExec(&marker);
        if (err)
            break;
        if (!list) {
            err = NewValue(&list, 0L, 6L, 1L, 0L);
            UnloadSeg(NewValue);
            if (err)
                return err;
        }
        switch (CurTask.valueDepth) {
        case 0:
            elem = 0;
            break;
        case 1:
            err = PopValue(&elem);
            break;
        default:
            err = 6;
            break;
        }
        CurTask.valueDepth = marker.b;
        if (err)
            break;
        err = AppendData(list, &elem, 4L);
        UnloadSeg(AppendData);
        if (err)
            break;
    }
    if (err == 21)
        err = 0;
    if (list) {
        switch (CurTask.valueDepth) {
        case 0:
            elem = 0;
            break;
        case 1:
            err = PopValue(&elem);
            break;
        default:
            err = 6;
            break;
        }
        if (err)
            return err;
        err = AppendData(list, &elem, 4L);
        UnloadSeg(AppendData);
        if (err)
            return err;
        err = PushValue(list);
    }
    return err;
}

long DoOneEvent()
{
    WindowPtr front;
    short kind;
    GrafPtr savedPort;
    long err;
    long savedTask;
    long savedEdit;
    Rect contentRect;
    long mouse;

    ClearKey1TransFlag();
    err = 0;
    GetPort(&savedPort);
    savedTask = gCurTask;
    savedEdit = gCurEdit;
    SystemTask();
    front = (WindowPtr)FrontWindow();
    kind = ((WindowPeek)front)->windowKind;
    if (kind < 0) {
        if (!gDAMenuState) {
            gDAMenuState = -1;
            DisableItem(gMenus[3], 0);
            DrawMenuBar();
            ExportScrap();
        }
    } else {
        switch (kind) {
        case 128:
            TEIdle(gTasks[GetWRefCon(front)].te);
            break;
        case 132:
        case 133:
            TEIdle(gEdits[GetWRefCon(front)].te);
            break;
        case 2:
        case 129:
        case 130:
        case 131:
        case 134:
            InitCursor();
            goto getEvent;
        }
        SetPort(front);
        contentRect = ((WindowPeek)front)->port.portRect;
        contentRect.right -= 15;
        contentRect.bottom -= 15;
        GetMouse(&mouse);
        if (PtInRect(&mouse, &contentRect))
            SetCursor(*(Ptr *)GetCursor(1));
        else
            InitCursor();
    }
getEvent:
    if (!GetNextEvent(-1, &gEvent))
        if (gEvent.what)
            goto getEvent;
    switch (gEvent.what) {
    case 5:
        if (gEvent.modifiers & 0x100)
            break;
    case 3:
        err = DoKeyDown();
        break;
    case 1:
        err = DoMouseDown();
        break;
    case 8:
        if (gEvent.modifiers & 1)
            ActivateWindow();
        else
            DeactivateWindow();
        UnloadSeg(ActivateWindow);
        break;
    case 6:
        DoUpdate();
        UnloadSeg(DoUpdate);
        break;
    case 7:
        DoDiskEvent();
        UnloadSeg(DoDiskEvent);
        break;
    case 9:
        err = 13;
        break;
    case 11:
        DoDriverEvent();
        UnloadSeg(DoDriverEvent);
        break;
    case 15:
        if (gEvent.message & 1) {
            if (gEvent.message & 2) {
                gClipboardState = 0;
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

long DoMouseDown()
{
    long err;

    err = 0;
    switch (FindWindow(&gEvent.where, &gEventWindow)) {
    case 1:
        AdjustMenus();
        UnloadSeg(AdjustMenus);
        gMenuChoice = MenuSelect(&gEvent.where);
        if (HiWord(gMenuChoice)) {
            err = DoMenuCommand(gMenuChoice);
            UnloadSeg(DoMenuCommand);
        }
        break;
    case 2:
        SystemClick(&gEvent, gEventWindow);
        break;
    case 4:
        if (IsDoubleClick())
            if (ToggleZoom())
                break;
        DragWindow(gEventWindow, &gEvent.where, &gDragRect);
        break;
    case 5:
        SetPort(gEventWindow);
        if (IsDoubleClick())
            if (ToggleZoom())
                break;
        {
            long newSize;

            newSize = GrowWindow(gEventWindow, &gEvent.where, &gGrowLimits);
            if (newSize)
                RelayoutWindow(gEventWindow, newSize);
        }
        break;
    case 6:
        if (TrackGoAway(gEventWindow, &gEvent.where))
            CloseFrontWindow();
        break;
    case 7:
        if (TrackBox(gEventWindow, &gEvent.where, 7)) {
            ZoomWindow(gEventWindow, 7, -1);
            RelayoutWindow(gEventWindow, 0L);
        }
        break;
    case 8:
        if (TrackBox(gEventWindow, &gEvent.where, 8)) {
            ZoomWindow(gEventWindow, 8, -1);
            RelayoutWindow(gEventWindow, 0L);
        }
        break;
    case 3:
        if (gEventWindow == gPictWindow) {
            DragWindow(gEventWindow, &gEvent.where, &gDragRect);
            break;
        }
        if ((WindowPtr)FrontWindow() != gEventWindow) {
            SelectWindow(gEventWindow);
            break;
        }
        SetPort(gEventWindow);
        GlobalToLocal(&gEvent.where);
        gHitPart = FindControl(&gEvent.where, gEventWindow, &gHitControl);
        switch (((WindowPeek)gEventWindow)->windowKind) {
        case 128:
            gCurTask = GetWRefCon(gEventWindow);
            if (gHitPart) {
                gScrollTE = CurTask.te;
                if (gHitPart == 129) {
                    long oldValue;

                    oldValue = GetCtlValue(gHitControl);
                    gHitPart = TrackControl(gHitControl, &gEvent.where, 0L);
                    if (gHitPart) {
                        if (gHitControl == CurTask.hScroll)
                            TEScroll(oldValue - GetCtlValue(gHitControl), 0, CurTask.te);
                        else
                            TEScroll(0, oldValue - GetCtlValue(gHitControl), CurTask.te);
                    }
                } else if (gHitControl == CurTask.hScroll)
                    TrackControl(gHitControl, &gEvent.where, HScrollActionGlue);
                else
                    TrackControl(gHitControl, &gEvent.where, VScrollActionGlue);
            } else
                TEClick(&gEvent.where, (gEvent.modifiers & 0x200) ? -1 : 0, CurTask.te);
            break;
        case 129:
            if (gHitPart) {
                gScrollTE = gClipTE;
                if (gHitPart == 129) {
                    long oldValue;

                    oldValue = GetCtlValue(gHitControl);
                    gHitPart = TrackControl(gHitControl, &gEvent.where, 0L);
                    if (gHitPart) {
                        if (gHitControl == gClipHScroll)
                            TEScroll(oldValue - GetCtlValue(gHitControl), 0, gClipTE);
                        else
                            TEScroll(0, oldValue - GetCtlValue(gHitControl), gClipTE);
                        if (gClipboardState == 2)
                            UpdateClipboardWindow();
                    }
                } else if (gHitControl == gClipHScroll)
                    TrackControl(gHitControl, &gEvent.where, HScrollActionGlue);
                else
                    TrackControl(gHitControl, &gEvent.where, VScrollActionGlue);
            }
            break;
        case 132:
        case 133:
            if (gHitPart) {
                gCurEdit = GetWRefCon(gEventWindow);
                gScrollTE = gEdits[gCurEdit].te;
                if (gHitPart == 129) {
                    long oldValue;

                    oldValue = GetCtlValue(gHitControl);
                    gHitPart = TrackControl(gHitControl, &gEvent.where, 0L);
                    if (gHitPart) {
                        if (gHitControl == gEdits[gCurEdit].hScroll)
                            TEScroll(oldValue - GetCtlValue(gHitControl), 0, gScrollTE);
                        else {
                            TEScroll(0, oldValue - GetCtlValue(gHitControl), gScrollTE);
                            if (((WindowPeek)gEventWindow)->windowKind == 132)
                                DrawFnLineNumbers(gScrollTE);
                        }
                    }
                } else if (gHitControl == gEdits[gCurEdit].hScroll)
                    TrackControl(gHitControl, &gEvent.where, HScrollActionGlue);
                else
                    TrackControl(gHitControl, &gEvent.where, VScrollActionGlue);
            } else
                TEClick(&gEvent.where, (gEvent.modifiers & 0x200) ? -1 : 0, gEdits[gCurEdit].te);
            break;
        case 131:
            if (gHitPart) {
                gScrollTE = gRefTE;
                if (gHitPart == 129) {
                    long oldValue;

                    oldValue = GetCtlValue(gHitControl);
                    gHitPart = TrackControl(gHitControl, &gEvent.where, 0L);
                    if (gHitPart)
                        TEScroll(0, oldValue - GetCtlValue(gHitControl), gRefTE);
                } else
                    TrackControl(gHitControl, &gEvent.where, VScrollActionGlue);
            }
            break;
        case 130:
            if (gHitPart) {
                if (gHitPart == 129)
                    TrackControl(gHitControl, &gEvent.where, 0L);
                else
                    TrackControl(gHitControl, &gEvent.where, ScrollStepActionGlue);
            }
            break;
        }
        break;
    }
    BlockMove(&gEvent, &gPrevEvent, 16L);
    return err;
}

void HScrollAction(control, part)
ControlHandle control;
short part;
{
    long delta;
    long upFlag;
    long newValue;

    switch (part) {
    case 20:
        delta = 7;
        upFlag = -1;
        break;
    case 21:
        delta = -7;
        upFlag = 0;
        break;
    case 22:
        delta = 140;
        upFlag = -1;
        break;
    case 23:
        delta = -140;
        upFlag = 0;
        break;
    default:
        delta = 0;
    }
    newValue = GetCtlValue(control) - delta;
    if (GetCtlMax(control) < newValue) {
        delta = GetCtlValue(control) - GetCtlMax(control);
        newValue = GetCtlMax(control);
    } else if (GetCtlMin(control) > newValue) {
        delta = GetCtlValue(control) - GetCtlMin(control);
        newValue = GetCtlMin(control);
    }
    if (!delta)
        return;
    TEScroll(delta, 0, gScrollTE);
    SetCtlValue(control, newValue);
    if (gEventWindow == gClipWindow)
        UpdateClipboardWindow();
    return;
#asm
HScrollActionGlue
	MOVEA.L	(A7)+,A0
	MOVE.W	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A0,-(A7)
	MOVEM.L	D3-D7/A3-A4,-(A7)
	JSR	HScrollAction
	MOVEM.L	(A7)+,D3-D7/A3-A4
	RTS
#endasm
}

void VScrollAction(control, part)
ControlHandle control;
short part;
{
    long delta;
    long unused;
    long newValue;

    switch (part) {
    case 20:
        delta = 12;
        break;
    case 21:
        delta = -12;
        break;
    case 22:
        delta = 120;
        break;
    case 23:
        delta = -120;
        break;
    default:
        delta = 0;
    }
    newValue = GetCtlValue(control) - delta;
    if (GetCtlMax(control) < newValue) {
        delta = GetCtlValue(control) - GetCtlMax(control);
        newValue = GetCtlMax(control);
    } else if (GetCtlMin(control) > newValue) {
        delta = GetCtlValue(control) - GetCtlMin(control);
        newValue = GetCtlMin(control);
    }
    if (!delta)
        return;
    TEScroll(0, delta, gScrollTE);
    if (((WindowPeek)gEventWindow)->windowKind == 132)
        DrawFnLineNumbers(gScrollTE);
    SetCtlValue(control, newValue);
    if (gEventWindow == gClipWindow)
        UpdateClipboardWindow();
    return;
#asm
VScrollActionGlue
	MOVEA.L	(A7)+,A0
	MOVE.W	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A0,-(A7)
	MOVEM.L	D3-D7/A3-A4,-(A7)
	JSR	VScrollAction
	MOVEM.L	(A7)+,D3-D7/A3-A4
	RTS
#endasm
}

void ScrollStepAction(control, part)
ControlHandle control;
short part;
{
    long delta;
    long unused;
    long newValue;

    switch (part) {
    case 20:
        delta = 1;
        break;
    case 21:
        delta = -1;
        break;
    case 22:
        delta = 10;
        break;
    case 23:
        delta = -10;
        break;
    default:
        delta = 0;
    }
    newValue = GetCtlValue(control) - delta;
    if (GetCtlMax(control) < newValue) {
        delta = GetCtlValue(control) - GetCtlMax(control);
        newValue = GetCtlMax(control);
    } else if (GetCtlMin(control) > newValue) {
        delta = GetCtlValue(control) - GetCtlMin(control);
        newValue = GetCtlMin(control);
    }
    SetCtlValue(control, newValue);
    return;
#asm
ScrollStepActionGlue
	MOVEA.L	(A7)+,A0
	MOVE.W	(A7)+,D1
	MOVE.L	(A7)+,D0
	MOVE.L	A0,-(A7)
	MOVEM.L	D3-D7/A3-A4,-(A7)
	JSR	ScrollStepAction
	MOVEM.L	(A7)+,D3-D7/A3-A4
	RTS
#endasm
}

long IsDoubleClick()
{
    return gEvent.when - gPrevEvent.when <= DoubleTime;
}

void SetWatchCursor()
{
    SetCursor(*(Ptr *)GetCursor(4));
}

long DoKeyDown()
{
    WindowPtr front;
    long refCon;
    long err;
    unsigned char ch;

    ch = gEvent.message & 0xFF;
    err = 0;
    if (gEvent.modifiers & 0x100) {
        AdjustMenus();
        UnloadSeg(AdjustMenus);
        gMenuChoice = MenuKey(ch);
        if (HiWord(gMenuChoice)) {
            err = DoMenuCommand(gMenuChoice);
            UnloadSeg(DoMenuCommand);
        }
        return err;
    }
    ch = gKeyMap[ch];
    front = (WindowPtr)FrontWindow();
    refCon = GetWRefCon(front);
    switch (((WindowPeek)front)->windowKind) {
    case 128:
        if (gTasks[refCon].inputMode != 1 || gTasks[refCon].editWindowIndex >= 0) {
            SysBeep(1);
            return;
        }
        CharQueueAppend(gTasks[refCon].inputQueue, ch);
        break;
    case 132:
        TEKey(ch, gEdits[refCon].te);
        if (ch == 13 || ch == 8)
            DrawFnLineNumbers(gEdits[refCon].te);
        gEdits[refCon].modified = 1;
        return;
    case 133:
        TEKey(ch, gEdits[refCon].te);
        gEdits[refCon].modified = 1;
        return;
    case 131:
        ReferenceFindKey(ch);
        UnloadSeg(ReferenceFindKey);
        break;
    default:
        SysBeep(1);
    }
    return err;
}

void CharQueueAppend(h, c)
register Handle h;
char c;
{
    register CharQueue *q;
    long used;

    used = GetHandleSize(h) - 16;
    if (used == (*(CharQueue **)h)->readPos) {
        HLock(h);
        q = *(CharQueue **)h;
        if (q->writePos) {
            BlockMove(q->data + q->writePos, q->data, used - q->writePos);
            q->readPos -= q->writePos;
            if (q->writePos > 100) {
                HUnlock(h);
                SetHandleSize(h, GetHandleSize(h) - q->writePos + 100);
            }
            q->writePos = 0;
        } else {
            HUnlock(q);
            SetHandleSize(h, GetHandleSize(h) + 100);
        }
        HUnlock(h);
    }
    q = *(CharQueue **)h;
    q->data[q->writePos++] = c;
    q->count++;
}

void QuitApp()
{
    SetKey1TransFlag();
    ExitToShell();
}

void SetKey1TransFlag()
{
    *(char *)(Key1Trans + 2) = -1;
}
