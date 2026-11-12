/* CODE 2 (menu enabling, the clipboard export) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 862 bytes of the segment, 679 decided by the
 * compiler and identical, 183 filled in by the linker (A5 offsets of the globals, the
 * jump-table calls, label displacements), which are consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE02.c 2
 *
 * Same behaviour as src/CODE02_menus.c. What the exact form showed:
 *  - "ReturnZeroPascalGlue" is no hand-written glue: it is what Consulair makes of a
 *    pascal function (registers saved, argument popped), here one that returns the
 *    C function ReturnZero's value; ReturnZero returns int (32 bits in Consulair);
 *  - in AdjustMenus the window-kind switch holds the shared tails: the Reference case
 *    falls into noEditing, which ends with break; default falls into the Undo and Edit
 *    items and out of the switch; returns branch to the one epilogue;
 *  - the last case of ExportScrap has no break.
 * The declarations below are only what CODE 2 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle MenuHandle;
typedef struct WindowRecord {
    char pad0[0x6C];
    short windowKind;                   /* +$6C */
    char pad1[0x90 - 0x6E];
    struct WindowRecord *nextWindow;    /* +$90 */
} WindowRecord, *WindowPeek;
typedef char *WindowPtr;
struct TaskRecord {
    char pad0[0x12A];
    long editWindowIndex;               /* +$12A */
    char pad1[0x19A - 0x12E];
};
extern MenuHandle gMenus[4];
extern short gClipboardState;
extern Handle gPrivScrap;
extern long gOpenWSCount;
extern short gNoKeyFile;
extern struct TaskRecord gTasks[4];
extern short gCurTask;
extern short TEToScrap();
#define TEScrpHandle (*(Handle *)0xAB4)
#define TEScrpLength (*(short *)0xAB0)
#define CurTask (gTasks[gCurTask])

pascal short ReturnZeroPascalGlue(unused)
long unused;
{
    return ReturnZero(unused);
}

int ReturnZero(unused)
long unused;
{
    return 0;
}

void ExportScrap()
{
    switch (gClipboardState) {
    case 1:
        ZeroScrap();
        TEToScrap();
        gClipboardState = 0;
        SetHandleSize(TEScrpHandle, 0L);
        TEScrpLength = 0;
        break;
    case 2:
        ZeroScrap();
        HLock(gPrivScrap);
        PutScrap(GetHandleSize(gPrivScrap), 'PICT', *gPrivScrap);
        gClipboardState = 0;
        SetHandleSize(gPrivScrap, 0L);
    }
}

void AdjustMenus()
{
    WindowPtr front;

    front = FrontWindow();
    if (front == 0) {
        EnableItem(gMenus[1], 1);
        EnableItem(gMenus[1], 2);
        DisableItem(gMenus[1], 3);
        DisableItem(gMenus[1], 4);
        DisableItem(gMenus[1], 5);
        DisableItem(gMenus[1], 9);
        DisableItem(gMenus[1], 10);
        DisableItem(gMenus[2], 1);
        DisableItem(gMenus[2], 3);
        DisableItem(gMenus[2], 4);
        DisableItem(gMenus[2], 5);
        DisableItem(gMenus[2], 6);
        DisableItem(gMenus[2], 10);
        DisableItem(gMenus[3], 4);
        return;
    }
    EnableItem(gMenus[1], 3);
    if (((WindowPeek)front)->nextWindow != 0)
        EnableItem(gMenus[2], 10);
    else
        DisableItem(gMenus[2], 10);
    if (gOpenWSCount >= 4) {
        DisableItem(gMenus[1], 1);
        DisableItem(gMenus[1], 2);
    } else {
        EnableItem(gMenus[1], 1);
        EnableItem(gMenus[1], 2);
    }
    switch (((WindowPeek)front)->windowKind) {
    case 128:
        if (gNoKeyFile == 0) {
            EnableItem(gMenus[1], 4);
            EnableItem(gMenus[1], 5);
        }
        if (CurTask.editWindowIndex == -1)
            EnableItem(gMenus[3], 4);
        else
            DisableItem(gMenus[3], 4);
        EnableItem(gMenus[1], 9);
        EnableItem(gMenus[1], 10);
        DisableItem(gMenus[2], 1);
        goto editItems;
    case 132:
    case 133:
        DisableItem(gMenus[1], 4);
        DisableItem(gMenus[1], 5);
        EnableItem(gMenus[1], 9);
        EnableItem(gMenus[1], 10);
        goto undo;
    case 129:
        EnableItem(gMenus[1], 9);
        goto noEditing;
    case 130:
    case 134:
        DisableItem(gMenus[1], 9);
        goto noEditing;
    case 131:
        EnableItem(gMenus[1], 9);
    noEditing:
        DisableItem(gMenus[1], 4);
        DisableItem(gMenus[1], 5);
        DisableItem(gMenus[1], 10);
        DisableItem(gMenus[2], 1);
        DisableItem(gMenus[2], 3);
        DisableItem(gMenus[2], 4);
        DisableItem(gMenus[2], 5);
        DisableItem(gMenus[2], 6);
        break;
    default:
        DisableItem(gMenus[1], 4);
        DisableItem(gMenus[1], 5);
        DisableItem(gMenus[1], 9);
        DisableItem(gMenus[1], 10);
    undo:
        EnableItem(gMenus[2], 1);
    editItems:
        EnableItem(gMenus[2], 3);
        EnableItem(gMenus[2], 4);
        EnableItem(gMenus[2], 5);
        EnableItem(gMenus[2], 6);
    }
}
