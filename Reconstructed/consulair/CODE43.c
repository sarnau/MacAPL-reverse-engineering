/* CODE 43 (NewWorkspace: File > New and start-up; the task slot, its workspace and
 * window, and the 48 system names) in the form Consulair Mac C 5.02 compiles into
 * MacAPL's exact bytes: all 6648 bytes of the segment (the function, the 50 string
 * literals and the two extended constants), the compiler's bytes identical and the
 * 1028 bytes in 391 fields the linker fills in consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE43.c 43
 *
 * Same behaviour as src/CODE43_newworkspace.c, bugs included (quad-DEF gets quad-VR's
 * sysId 48, quad-PORTS' shape[0] is cleared twice, quad-EDIT/NC/DEF get hasChildren,
 * STR 331 stays locked on failure). What the exact form showed:
 *  - one exit: every failure is "err = f(..); if (err) goto out;" (jmp to the
 *    epilogue), the full slots give "err = 19; goto out;", the end is "err = 0;
 *    out: return err;"; src/'s early returns would load D0 at each exit;
 *  - the loop is for (gCurTask = 0; ; gCurTask++) with the 4 test first, then
 *    if (!CurTask.wsRoot) break;
 *  - p is a register pointer (A4) declared last; the memory locals are str (A6-$C),
 *    24 bytes never used, err (A6-$28), i, v. Because p is a register, every call and
 *    stack trap saves A4, and the trap-glue reads of p (BlockMove's destination) go
 *    through the pushed copy below the frame (-$5C, -$64(A6)): correct code, not an
 *    uninitialised local;
 *  - the flags are bit fields set one at a time (one bset each), in an order that
 *    differs from block to block (the order of the statements below); vf2Permanent
 *    is the last bit of the byte at +5;
 *  - quad-SF's prompt goes to a constant offset, &p->v.c[4] (p + $14), and quad-AV's
 *    loop writes p->v.c[i + 4]: no VData there (src/ uses VData; same address for
 *    rank 1); only quad-NLT uses VData (the rank shift);
 *  - quad-NLT is a block with its own locals { long count; StringHandle res; }
 *    (adda.w #-8,SP .. addq.w #8,SP after its DefineName); count = **res is the
 *    char promotion (ext.w/ext.l), as is TEInsert's length **str;
 *  - quad-CT is a chained assignment, p->v.x = CurTask.quadCT = 1.419697693E-14 (the
 *    task field read back into the value); the constant is that 10-digit decimal
 *    literal (3FD0 FFC00000C99D6631): ANALYSIS.md's "quad-CT ~ 1E-13" (Defaults) is
 *    wrong, it is 1.419697693E-14, neither 1E-13 nor 1E-14 nor a rounded 1.42E-14;
 *  - quad-RL's seed is the literal 16807.0 (400D 834E..., stored first, after 2 pad
 *    bytes); the task fields are set in separate statements elsewhere (PICT, IO, PP,
 *    PW, TT), CurTask first except where p's store comes first (RL);
 *  - the names are plain literals "\302XLOAD" ... in creation order, then "\302" and
 *    quote-quad "\262"; the types are numbers (1 char, 2 int, 3 float, 8 function).
 * The declarations below are only what CODE 43 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle StringHandle;
typedef char *WindowPtr;
typedef char **TEHandle;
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
    unsigned flags2 : 7;                /* +$5 */
    unsigned permanent : 1;             /* +$5, bit 0 */
    Handle name;                        /* +$8 */
    unsigned char type;                 /* +$C */
    unsigned char rank;                 /* +$D */
    short sysId;                        /* +$E */
    union { long l[7]; extended x; char c[4]; } v;   /* +$10 */
} APLValue, **APLValueHandle;
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad0[0xA4 - 0x8];
    TEHandle te;                        /* +$A4 */
    char pad1[0x13E - 0xA8];
    long quadIO;                        /* +$13E */
    extended quadCT;                    /* +$142 */
    long quadPP;                        /* +$14C */
    long quadPW;                        /* +$150 */
    extended quadRL;                    /* +$154 */
    long quadTT;                        /* +$15E */
    char pad3[0x16A - 0x162];
    APLValueHandle quadSF;              /* +$16A */
    short pictTop, pictLeft, pictHeight, pictWidth, pict4, pict5;  /* +$16E */
    char pad4[0x19A - 0x17A];
};
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern void SetWatchCursor();
extern long NewWorkspaceTask();
extern long NewValue();
extern long DefineName();
#define CurTask (gTasks[gCurTask])
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long NewWorkspace()
{
    StringHandle str;
    long unused[6];                     /* A6-$10..-$27, never used */
    long err;
    long i;
    APLValueHandle v;
    register APLValue *p;

    for (gCurTask = 0; ; gCurTask++) {
        if (gCurTask == 4) {
            err = 19;
            goto out;
        }
        if (!CurTask.wsRoot)
            break;
    }
    SetWatchCursor();
    str = (StringHandle)GetString(331);
    HLock(str);
    err = NewWorkspaceTask(&CurTask.wsRoot, *str);
    if (err)
        goto out;
    HUnlock(str);
    ReleaseResource(str);

    err = NewValue(&v, "\302XLOAD", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 36;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302WA", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->sysId = 13;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302VR", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 48;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302VERSION", 2, 1, 3);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 3;
    p->sysId = 49;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302UL", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->sysId = 11;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302TT", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    CurTask.quadTT = 60;
    p->v.l[0] = 60;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302TS", 2, 1, 7);
    if (err)
        goto out;
    p = *v;
    p->sysId = 3;
    p->v.l[0] = 7;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302TRACE", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 58;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnLeftArg = 1;
    p->fnRightArg = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SVR", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 65;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SVQ", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 66;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SVO", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 63;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnLeftArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SVC", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 64;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnLeftArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302STOP", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 57;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnLeftArg = 1;
    p->fnRightArg = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SI", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 15;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302SF", 1, 1, 9);
    if (err)
        goto out;
    CurTask.quadSF = v;
    HLock(v);
    p = *v;
    p->v.l[0] = 9;
    BlockMove("\302:\r      ", &p->v.c[4], 9);
    p->sysId = 45;
    p->system = 1;
    p->hidden = 1;
    HUnlock(v);
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302RL", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 16807;
    CurTask.quadRL = 16807.0;
    p->sysId = 43;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302RESET", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 56;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302PW", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    CurTask.quadPW = 75;
    p->v.l[0] = 75;
    p->sysId = 39;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302PR", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 37;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302PP", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->sysId = 9;
    CurTask.quadPP = 10;
    p->v.l[0] = 10;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302PORTS", 1, 2, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 69;
    p->v.l[0] = 0;
    p->v.l[0] = 0;                      /* BUG: shape[0] twice, shape[1] never set */
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302PICT", 2, 1, 6);
    if (err)
        goto out;
    p = *v;
    p->sysId = 67;
    p->v.l[0] = 6;
    CurTask.pictTop = 22;
    p->v.l[1] = 22;
    CurTask.pictLeft = 256;
    p->v.l[2] = 256;
    CurTask.pictHeight = 0;
    p->v.l[3] = 0;
    CurTask.pictWidth = 0;
    p->v.l[4] = 0;
    CurTask.pict4 = 0;
    p->v.l[5] = 0;
    CurTask.pict5 = 2;
    p->v.l[6] = 2;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    {
        long count;
        StringHandle res;

        res = (StringHandle)GetString(333);
        count = **res;
        err = NewValue(&v, "\302NLT", 1, 1, count);
        if (err)
            goto out;
        p = *v;
        p->v.l[0] = count;
        p->system = 1;
        p->locked = 1;
        p->hidden = 1;
        BlockMove(*res + 1, VData(p), count);
        ReleaseResource(res);
        err = DefineName(0, v, 0, 0);
        if (err)
            goto out;
    }

    err = NewValue(&v, "\302NL", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 62;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302NC", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 47;
    p->hasChildren = 1;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnResult = 1;
    p->fnRightArg = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302MAC", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 53;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302LX", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 25;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302LOCK", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 59;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302LOAD", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 35;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302LC", 2, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 33;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302IO", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->sysId = 1;
    CurTask.quadIO = 1;
    p->v.l[0] = 1;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302HIDE", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 60;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302FX", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 32;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302EX", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 61;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302EN", 2, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 27;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302ELX", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 23;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302EDIT", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 51;
    p->hasChildren = 1;
    p->locked = 1;
    p->hidden = 1;
    p->system = 1;
    p->fnResult = 1;
    p->fnLeftArg = 1;
    p->fnRightArg = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302DUMP", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 52;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302DM", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 7;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302DL", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 55;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302DEF", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 48;                      /* BUG: quad-VR's id (copied block) */
    p->hasChildren = 1;
    p->locked = 1;
    p->system = 1;
    p->fnResult = 1;
    p->fnRightArg = 1;
    p->hidden = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302CT", 3, 0, 1);
    if (err)
        goto out;
    p = *v;
    p->sysId = 5;
    p->v.x = CurTask.quadCT = 1.419697693E-14;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302CR", 8, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 31;
    p->locked = 1;
    p->system = 1;
    p->hidden = 1;
    p->fnRightArg = 1;
    p->fnResult = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302CLIPBOARD", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 41;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302AV", 1, 1, 256);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 256;
    for (i = 0; i < 256; i++)
        p->v.c[i + 4] = i;
    p->system = 1;
    p->locked = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302ALX", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->v.l[0] = 0;
    p->sysId = 21;
    p->system = 1;
    p->hidden = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\302", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 17;
    p->system = 1;
    p->hidden = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    err = NewValue(&v, "\262", 1, 1, 0);
    if (err)
        goto out;
    p = *v;
    p->sysId = 19;
    p->system = 1;
    p->hidden = 1;
    p->permanent = 1;
    err = DefineName(0, v, 0, 0);
    if (err)
        goto out;

    SelectWindow(CurTask.window);
    ShowWindow(CurTask.window);
    str = (StringHandle)GetString(330);
    HLock(str);
    TEInsert(*str + 1, **str, CurTask.te);
    HUnlock(str);
    ReleaseResource(str);
    err = 0;
out:
    return err;
}
