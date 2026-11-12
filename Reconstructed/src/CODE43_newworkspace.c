/* CODE 43 - File > New: a new workspace task and its system names.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 *
 * The names are in the APL font, where $C2 is quad and $B2 quote-quad;
 * the binary keeps them as one string table after the code ($2B18EE).
 */
#include "MacAPL.h"

#define QUAD        "\xC2"
#define QUOTEQUAD   "\xB2"

/* SANE extended 3FD0 FFC00000C99D6631, about 1.42E-14 ($2B19EE) */
static const extended kQuadCTDefault = 0xFFC00000C99D6631p-110L;

/* File > New (DoMenuCommand) and start-up (InitApplication): take the first
   free task slot, build its workspace and window, and define the 48 system
   names in it. ($2B0000) */
APLError NewWorkspace(void)
{
    APLValue *p;
    APLValueHandle v;
    long i, count;
    APLError err;
    StringHandle str, res;

    for (gCurTask = 0; ; gCurTask++) {
        if (gCurTask == 4)
            /* BUG (latent): gCurTask is left at 4, and DoMenuCommand doesn't test
               the result before ShowWindow(gTasks[gCurTask].window) */
            return errTooManyWorkspaces;
        if (CurTask.wsRoot == NULL)
            break;
    }
    SetWatchCursor();
    str = GetString(331);                           /* the window title */
    HLock((Handle)str);
    /* (on failure STR 331 stays locked) */
    if ((err = NewWorkspaceTask(&CurTask.wsRoot, *str)) != errNone)
        return err;
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);

    /* System functions are count-0 tFunction objects, locked, system and
       hidden, with the valence in the vfFn bits; system variables carry their
       value. BUG: any error returns at once, leaving the task with only part
       of its names. */
    if ((err = NewValue(&v, QUAD "XLOAD", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidXLOAD;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "WA", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    p->sysId = sidWA;
    p->flags |= vfSystem | vfLocked | vfHidden;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "VR", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidVR;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "VERSION", tInt, 1, 3)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 3;
    p->sysId = sidVERSION;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "UL", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    p->sysId = sidUL;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* quad-TT is a plain locked variable (no sysId), so it never reflects
       or sets the task's quadTT */
    if ((err = NewValue(&v, QUAD "TT", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    CurTask.quadTT = 60;
    ((APLScalar *)p)->v.i = 60;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "TS", tInt, 1, 7)) != errNone)
        return err;
    p = *v;
    p->sysId = sidTS;
    VShape(p)[0] = 7;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "TRACE", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidTRACE;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnLeftArg | vfFnRightArg;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "SVR", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSVR;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "SVQ", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSVQ;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "SVO", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSVO;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnLeftArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "SVC", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSVC;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnLeftArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "STOP", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSTOP;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnLeftArg | vfFnRightArg;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "SI", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidSI;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* the quad-input prompt: the task keeps the variable itself */
    if ((err = NewValue(&v, QUAD "SF", tChar, 1, 9)) != errNone)
        return err;
    CurTask.quadSF = (Handle)v;
    HLock((Handle)v);
    p = *v;
    VShape(p)[0] = 9;
    BlockMove(QUAD ":\015      ", VData(p), 9);     /* quad: CR and 6 blanks */
    p->sysId = sidSF;
    p->flags |= vfSystem | vfHidden;
    HUnlock((Handle)v);
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "RL", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    ((APLScalar *)p)->v.i = 16807;
    CurTask.quadRL = 16807.0;                       /* the RandomX seed */
    p->sysId = sidRL;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "RESET", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidRESET;
    p->flags |= vfLocked | vfSystem | vfHidden;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "PW", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    CurTask.quadPW = 75;
    ((APLScalar *)p)->v.i = 75;
    p->sysId = sidPW;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "PR", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidPR;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "PP", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    p->sysId = sidPP;
    CurTask.quadPP = 10;
    ((APLScalar *)p)->v.i = 10;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "PORTS", tChar, 2, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidPORTS;
    VShape(p)[0] = 0;
    VShape(p)[0] = 0;   /* BUG (new): shape[0] twice; shape[1] of the 0-row matrix is never set ($2B0A84) */
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "PICT", tInt, 1, 6)) != errNone)
        return err;
    p = *v;
    p->sysId = sidPICT;
    VShape(p)[0] = 6;
    /* the picture window's place: top 22, left 256, keep the size; 0 2 unused */
    CurTask.quadPICT.top = 22;
    ((long *)VData(p))[0] = 22;
    CurTask.quadPICT.left = 256;
    ((long *)VData(p))[1] = 256;
    CurTask.quadPICT.height = 0;
    ((long *)VData(p))[2] = 0;
    CurTask.quadPICT.width = 0;
    ((long *)VData(p))[3] = 0;
    CurTask.quadPICT.unused4 = 0;
    ((long *)VData(p))[4] = 0;
    CurTask.quadPICT.unused5 = 2;
    ((long *)VData(p))[5] = 2;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* quad-NLT from STR 333; a plain locked variable (no sysId) */
    res = GetString(333);
    count = (signed char)**res;     /* the length byte, sign-extended */
    if ((err = NewValue(&v, QUAD "NLT", tChar, 1, count)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = count;
    p->flags |= vfSystem | vfLocked | vfHidden;
    BlockMove(*res + 1, VData(p), count);
    ReleaseResource((Handle)res);
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "NL", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidNL;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "NC", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidNC;
    p->flags |= vfHasChildren | vfLocked | vfSystem | vfHidden | vfFnResult | vfFnRightArg;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "MAC", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidMAC;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "LX", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidLX;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "LOCK", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidLOCK;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "LOAD", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidLOAD;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "LC", tInt, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidLC;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "IO", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    p->sysId = sidIO;
    CurTask.quadIO = 1;
    ((APLScalar *)p)->v.i = 1;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "HIDE", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidHIDE;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "FX", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidFX;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "EX", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidEX;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "EN", tInt, 0, 1)) != errNone)
        return err;
    p = *v;
    ((APLScalar *)p)->v.i = 0;
    p->sysId = sidEN;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "ELX", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidELX;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* BUG: vfHasChildren without a locals table: with a named left argument
       LookupName takes the 4 bytes past this count-0 function as a symbol table */
    if ((err = NewValue(&v, QUAD "EDIT", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidEDIT;
    p->flags |= vfHasChildren | vfLocked | vfHidden | vfSystem | vfFnResult | vfFnLeftArg | vfFnRightArg;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "DUMP", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidDUMP;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "DM", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidDM;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "DL", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidDL;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "DEF", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidVR;       /* BUG: quad-DEF runs quad-VR (the block was copied from it) */
    p->flags |= vfHasChildren | vfLocked | vfSystem | vfFnResult | vfFnRightArg | vfHidden;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* BUG: the default quad-CT is about 1.42E-14, neither 1E-13 nor 1E-14 */
    if ((err = NewValue(&v, QUAD "CT", tFloat, 0, 1)) != errNone)
        return err;
    p = *v;
    p->sysId = sidCT;
    CurTask.quadCT = kQuadCTDefault;
    ((APLScalar *)p)->v.x = CurTask.quadCT;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "CR", tFunction, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidCR;
    p->flags |= vfLocked | vfSystem | vfHidden | vfFnRightArg | vfFnResult;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "CLIPBOARD", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidCLIPBOARD;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* quad-AV, 0 .. 255; no sysId */
    if ((err = NewValue(&v, QUAD "AV", tChar, 1, 256)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 256;
    for (i = 0; i < 256; i++)
        ((unsigned char *)VData(p))[i] = i;
    p->flags |= vfSystem | vfLocked | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD "ALX", tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    VShape(p)[0] = 0;
    p->sysId = sidALX;
    p->flags |= vfSystem | vfHidden;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUAD, tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidQuad;
    p->flags |= vfSystem | vfHidden;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    if ((err = NewValue(&v, QUOTEQUAD, tChar, 1, 0)) != errNone)
        return err;
    p = *v;
    p->sysId = sidQuoteQuad;
    p->flags |= vfSystem | vfHidden;
    p->flags2 |= vf2Permanent;
    if ((err = DefineName(NULL, v, NULL, NULL)) != errNone)
        return err;

    /* show the window with the greeting from STR 330 */
    SelectWindow(CurTask.window);
    ShowWindow(CurTask.window);
    str = GetString(330);
    HLock((Handle)str);
    TEInsert((Ptr)(*str + 1), (signed char)**str, CurTask.te);
    HUnlock((Handle)str);
    ReleaseResource((Handle)str);
    return errNone;
}
