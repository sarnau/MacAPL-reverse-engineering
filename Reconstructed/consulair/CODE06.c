/* CODE 6 (closing windows: the front window, a workspace, an edit window) in the form
 * Consulair Mac C 5.02 compiles into MacAPL's exact bytes: all 1868 bytes of the segment
 * (three functions and one "\p" literal), 1520 decided by the compiler and identical,
 * 348 filled in by the linker (144 fields: A5 offsets, jump-table calls, label
 * displacements), consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE06.c 6
 *
 * Same behaviour as src/CODE06_close.c. What the exact form showed:
 *  - the two flag tests are bit fields, not masks: vfTemporary is the first (MSB) field
 *    of the value header at +4 and TF_MODIFIED the second field at +$198 of the task
 *    record; Consulair compiles them to btst #7 / btst #6 ('& 0x80' gives move/andi/tst);
 *  - CloseFrontWindow is if/else, not early returns: if (w == gClipWindow)
 *    HideClipboard(); else { ...; if (kind < 0) CloseDeskAcc(kind); else switch ... }
 *    return 0; (the then-branches jump to the final return); the cases are in the
 *    source order 128, 132/133, 130, 131, 134, default (129, the clipboard window);
 *  - the picture case's 'bitmap' is a block-local of the if body (adda.w #-4,SP /
 *    addq.w #4,SP), and CloseEditWindow's two Str255s are block-locals of the
 *    compile-error branch (adda.w #-$200,SP, never popped: the branch returns);
 *  - results are tested as their own statement: err = f(..); if (err != 0) (the
 *    reload into D7); 'if ((err = f(..)) != 0)' tests D0 instead;
 *  - CloseWorkspace has no task-record pointer in use: every field goes through
 *    gTasks[task] (one LMULS each); the frame still has a third, unused 4-byte local
 *    after title and err (A6-$114), which may be src/'s t declared and left unused;
 *  - CloseEditWindow's locals, from A6-$10: one unused long, ownerTask, err, errLine,
 *    item (12 bytes), te, text; the "-1" stores are written -1, not 0xFF (move.b #-1
 *    with a sign-extended immediate word $FFFF), so item.b and gErrorJustReported are
 *    plain (signed) char;
 *  - the four "\p" arguments of the two ParamText calls are one literal: Consulair
 *    pools identical string literals (the 2 bytes after the code);
 *  - GetIndString and NumToString are ordinary C calls (D0, D1, D2), not traps.
 * The declarations below are only what CODE 6 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef char *WindowPtr;
typedef Handle MenuHandle;
typedef Handle ControlHandle;
typedef struct WindowRecord {
    char pad0[0x6C];
    short windowKind;                   /* +$6C */
} WindowRecord, *WindowPeek;
typedef struct TERec {
    char pad0[0x3C];
    short teLength;                     /* +$3C */
    Handle hText;                       /* +$3E */
    char pad1[0x60 - 0x42];
    short lineStarts[16001];            /* +$60 */
} TERec, *TEPtr, **TEHandle;
typedef struct APLValue {
    long size;
    unsigned temporary : 1;             /* +$4, bit 7 */
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long len;                  /* +$10 */
} APLValue, **APLValueHandle;
typedef struct ExecItem {
    APLValueHandle handle;              /* +$0 */
    short code;                         /* +$4 */
    long pos;                           /* +$6 */
    unsigned char a;                    /* +$A */
    char b;                             /* +$B */
} ExecItem;
struct TaskRecord {
    APLValueHandle wsRoot;              /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad0[0xA4 - 0x8];
    TEHandle te;                        /* +$A4 */
    char pad1[0xB8 - 0xA8];
    Handle inputLine;                   /* +$B8 */
    char pad2[0x12A - 0xBC];
    long editWindowIndex;               /* +$12A */
    WindowPtr siWindow;                 /* +$12E */
    char pad3[0x136 - 0x132];
    ControlHandle hScroll;              /* +$136 */
    ControlHandle vScroll;              /* +$13A */
    char pad4[0x198 - 0x13E];
    unsigned flag7 : 1;                 /* +$198, bit 7 */
    unsigned modified : 1;              /* bit 6 (TF_MODIFIED) */
};
struct EditRecord {
    Handle value;                       /* +$0 */
    char pad0[0x14 - 0x4];
    WindowPtr window;                   /* +$14 */
    char pad1[0xB4 - 0x18];
    TEHandle te;                        /* +$B4 */
    char pad2[0xC4 - 0xB8];
    long ownerTask;                     /* +$C4 */
    char pad3[0xD2 - 0xC8];
};
extern char gErrorJustReported;
extern WindowPtr gClipWindow;
extern short gCurTask;
extern WindowPtr gPictWindow;
extern APLValueHandle gPictBitmap;
extern short gNoKeyFile;
extern long gOpenWSCount;
extern MenuHandle gMenus[4];
extern struct TaskRecord gTasks[4];
extern struct EditRecord gEdits[4];
extern void HideClipboard();
extern void HideSIWindow();
extern void CloseReferenceWindow();
extern void SetWatchCursor();
extern void JT334();
extern long DisposeValue();
extern long PeekExec();
extern long PokeExec();
extern long SetValueCount();
extern long PushValue();
extern long NewValue();
extern long CompileFunctionText();
extern long DefineName();
long CloseWorkspace();
long CloseEditWindow();
#define VData(p) ((char *)(p) + 0x10 + (unsigned char)((p)->rank << 2))

long CloseFrontWindow()
{
    WindowPtr w;
    long kind;
    long err;

    gErrorJustReported = 0;
    w = FrontWindow();
    if (w == gClipWindow)
        HideClipboard();
    else {
        kind = ((WindowPeek)w)->windowKind;
        if (kind < 0)
            CloseDeskAcc(kind);
        else
            switch (kind) {
            case 128:
                gCurTask = GetWRefCon(w);
                CloseWorkspace(gCurTask);
                if (gErrorJustReported)
                    return 0;
                break;
            case 132:
            case 133:
                err = CloseEditWindow(GetWRefCon(w));
                break;
            case 130:
                HideSIWindow();
                break;
            case 131:
                CloseReferenceWindow();
                UnloadSeg(CloseReferenceWindow);
                break;
            case 134:
                CloseWindow(gPictWindow);
                gPictWindow = 0;
                if (gPictBitmap && (*gPictBitmap)->temporary) {
                    APLValueHandle bitmap;

                    bitmap = gPictBitmap;
                    gPictBitmap = 0;
                    err = DisposeValue(bitmap);
                    if (err != 0)
                        return err;
                }
                break;
            default:
                HideWindow(w);
                return 0;
            }
    }
    return 0;
}

long CloseWorkspace(task)
long task;
{
    char title[256];
    long err;
    struct TaskRecord *t;

    if (gTasks[task].window == 0)
        return 0;
    if (gTasks[task].editWindowIndex >= 0)
        err = CloseEditWindow(gTasks[task].editWindowIndex);
    if (gTasks[task].siWindow != 0)
        HideSIWindow();
    if (!gNoKeyFile && (gTasks[task].modified)) {
        GetWTitle(gTasks[task].window, title);
        ParamText(title, "\p", "\p", "\p");
        InitCursor();
        switch (Alert(326, 0L)) {      /* Save changes? */
        case 1:
            JT334();                    /* Save (CODE 47) */
            if (gErrorJustReported)
                return 0;
            break;
        case 3:
            gErrorJustReported = -1;
            return 0;
        }
    }
    SetWatchCursor();
    err = DisposeValue(gTasks[task].wsRoot);
    if (err != 0)
        return err;
    TEDispose(gTasks[task].te);
    DisposeControl(gTasks[task].hScroll);
    DisposeControl(gTasks[task].vScroll);
    CloseWindow(gTasks[task].window);
    DisposHandle(gTasks[task].inputLine);
    gTasks[task].inputLine = 0;
    gTasks[task].window = 0;
    gTasks[task].wsRoot = 0;
    gOpenWSCount--;
    DisableItem(gMenus[3], 0);
    DrawMenuBar();
    return 0;
}

long CloseEditWindow(editIndex)
long editIndex;
{
    long unused;
    long ownerTask;
    long err;
    long errLine;
    ExecItem item;
    TEPtr te;
    APLValueHandle text;

    HLock(gEdits[editIndex].te);
    te = *gEdits[editIndex].te;
    ownerTask = gEdits[editIndex].ownerTask;
    err = PeekExec(&item, 0L);
    if (err != 0)
        return err;
    if (!(item.code == -23 || item.code == -22)) {
        HUnlock(gEdits[editIndex].te);
        return 17;
    }
    if (item.code == -23) {
        text = item.handle;
        err = SetValueCount(text, (long)te->teLength);
        if (err != 0) {
            HUnlock(gEdits[editIndex].te);
            return err;
        }
        BlockMove(*te->hText, VData(*text), (long)te->teLength);
        (*text)->len = (unsigned short)te->teLength;
        err = PushValue(text);
    } else {
        err = NewValue(&text, 0L, 1L, 1L, (long)te->teLength);
        if (err != 0) {
            HUnlock(gEdits[editIndex].te);
            return err;
        }
        BlockMove(*te->hText, VData(*text), (long)te->teLength);
        (*text)->len = (unsigned short)te->teLength;
        err = CompileFunctionText(text, &item, &errLine, 0L);
        if (err != 0) {
            char message[256];
            char lineStr[256];

            TESetSelect((long)te->lineStarts[errLine], (long)te->lineStarts[errLine + 1],
                        gEdits[editIndex].te);
            HUnlock(gEdits[editIndex].te);
            DisposeValue(text);
            if (err < 0 || err > 36)
                err = 1;
            GetIndString(message, 339L, err);
            NumToString(errLine, lineStr);
            ParamText(message, lineStr, "\p", "\p");
            Alert(349, 0L);            /* Can't define the function */
            return err;
        }
        err = DisposeValue(text);
        if (err != 0) {
            HUnlock(gEdits[editIndex].te);
            return err;
        }
        err = DefineName(0L, item.handle, 0L, 0L);
    }
    item.b = -1;
    err = PokeExec(&item, 0L);
    CloseWindow(gEdits[editIndex].window);
    HUnlock(gEdits[editIndex].te);
    TEDispose(gEdits[editIndex].te);
    gEdits[editIndex].value = 0;
    gTasks[ownerTask].editWindowIndex = -1;
    return 0;
}
