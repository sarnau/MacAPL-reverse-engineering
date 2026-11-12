/* CODE 10 (InitApplication, application start-up) in the form Consulair Mac C 5.02
 * compiles into MacAPL's exact bytes: all 976 bytes of the segment (the function and
 * its "\pMacAPL Key" literal), the compiler's bytes identical and the linker-filled ones
 * consistent with MacAPL's.
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE10.c 10
 *
 * Note: the object uses two .Rel tags consulair.py doesn't decode yet: $55 (the A5 field
 * of the *earlier* of two pending references, in gZoomRect = gDragRect's
 * move.l d16(a5),d16(a5)) and $D3 (a short branch: opcode byte, 8-bit displacement, in
 * the ?: of the file-entry step). With those two decoded the comparison is identical.
 *
 * Same behaviour as src/CODE10_startup.c. What the exact form showed:
 *  - LoadWorkspaceFile is called with ONE argument, LoadWorkspaceFile(&reply): Consulair
 *    passes arguments in D0, D1, ..., so the callee's second (run-the-LX) parameter is
 *    whatever D1 holds: the "D1 never loaded" of ANALYSIS.md is a missing argument;
 *  - err and the loop counter i are one variable (A6-$10): the result of
 *    LoadWorkspaceFile and of NewWorkspace goes into i;
 *  - the locals are declared menuStr, i, filesLeft, opened, fileEntry, reply (Consulair
 *    puts them downwards from A6-$C in declaration order, after a fixed 48-byte area);
 *  - the conditions are written the other way round from src/: if (ROM85 > 0)
 *    MaxApplZone() else NewHandle(..); if (OpenResFile(..) != -1) gNoKeyFile = 0 else -1;
 *  - after LoadWorkspaceFile the source tests "if (i)" and on failure repeats the
 *    step to the next entry and continues; the success path follows (no if/else);
 *  - the Finder entry's type is reached through a struct (AppFile, fType at +2), giving
 *    cmpi.l #'APLw',2(a0) and clr.l 2(a0); fileEntry itself is an unsigned char *;
 *  - gPrintFlags is a bit field (MSB first: pageNumbers, values, shapes, date,
 *    newPage, wsName): each assignment is one bset/bclr on the high byte;
 *  - the Toolbox results are cast ((Handle)NewHandle, (MenuHandle)GetMenu, ...), as
 *    Consulair's own examples do; the traps are SetItem and AddResMenu.
 * The declarations below are only what CODE 10 needs, with the binary's offsets.
 */
typedef char *Ptr;
typedef char **Handle;
typedef Handle MenuHandle;
typedef Handle StringHandle;
typedef char *WindowPtr;
typedef struct Rect { short top, left, bottom, right; } Rect;
typedef struct SFReply {
    char good, copy;
    long fType;
    short vRefNum, version;
    char fName[64];
} SFReply;
typedef struct ScrapStuff { long scrapSize; } ScrapStuff, *PScrapStuff;
typedef struct AppFile { short vRefNum; long fType; short versNum; unsigned char fName[256]; } AppFile;
typedef struct EventRecord { short what; long message; long when; } EventRecord;
typedef struct QDGlobals { char pad0[0x56]; Rect bounds; } QDGlobals;
struct TaskRecord {
    long wsRoot;                        /* +$0 */
    WindowPtr window;                   /* +$4 */
    char pad1[0x19A - 8];
};
struct EditRecord {
    char pad0[0x14];
    WindowPtr window;                   /* +$14 */
    char pad1[0xD2 - 0x18];
};
struct PrintFlags {
    unsigned pageNumbers : 1;
    unsigned values : 1;
    unsigned shapes : 1;
    unsigned date : 1;
    unsigned newPage : 1;
    unsigned wsName : 1;
};
extern short gNoKeyFile;
extern EventRecord gPrevEvent;
extern WindowPtr gEventWindow;
extern Handle gPrintRec;
extern Ptr gPrintPortOrVRFlag;
extern StringHandle gListingHeader;
extern struct PrintFlags gPrintFlags;
extern Rect gDragRect;
extern Rect gZoomRect;
extern Rect gGrowLimits;
extern MenuHandle gMenus[4];
extern PScrapStuff gScrapInfo;
extern Handle gPrivScrap;
extern short gClipboardState;
extern short gCurTask;
extern struct TaskRecord gTasks[4];
extern struct EditRecord gEdits[4];
extern QDGlobals *gQD;
extern void SetWatchCursor();
extern void QuitApp();
extern void ClearKey1TransFlag();
extern long LoadWorkspaceFile();
extern void CmdPrintObjects();
extern void CloseFrontWindow();
extern void CmdQuit();
extern long NewWorkspace();
#define ROM85 (*(short *)0x28E)
#define AppParmHandle (*(Handle *)0xAEC)
#define CurTask (gTasks[gCurTask])

void InitApplication()
{
    StringHandle menuStr;
    long i;
    long filesLeft;
    long opened;
    unsigned char *fileEntry;
    SFReply reply;

    if (ROM85 > 0)
        MaxApplZone();
    else
        NewHandle(0x7FFFFFFF);
    SetWatchCursor();
    InitMenus();
    TEInit();
    InitDialogs(QuitApp);
    ClearKey1TransFlag();
    gScrapInfo = (PScrapStuff)InfoScrap();
    if (gScrapInfo->scrapSize > 250)
        UnloadScrap();
    gClipboardState = 0;
    gPrivScrap = (Handle)NewHandle(0);
    InitPack(0);
    if (OpenResFile("\pMacAPL Key") != -1)
        gNoKeyFile = 0;
    else
        gNoKeyFile = -1;
    gMenus[0] = (MenuHandle)GetMenu(317);
    InsertMenu(gMenus[0], 0);
    gMenus[1] = (MenuHandle)GetMenu(318);
    InsertMenu(gMenus[1], 0);
    gMenus[2] = (MenuHandle)GetMenu(319);
    InsertMenu(gMenus[2], 0);
    gMenus[3] = (MenuHandle)GetMenu(320);
    InsertMenu(gMenus[3], 0);
    if (gNoKeyFile) {
        DisableItem(gMenus[1], 4);
        DisableItem(gMenus[1], 5);
    }
    AddResMenu(gMenus[0], 'DRVR');
    DrawMenuBar();
    gPrintRec = (Handle)NewHandle(120);
    gPrintFlags.wsName = 1;
    gPrintFlags.values = 1;
    gPrintFlags.shapes = 1;
    gPrintFlags.date = 1;
    gPrintFlags.pageNumbers = 1;
    gPrintFlags.newPage = 0;
    gListingHeader = (StringHandle)GetString(336);
    DetachResource(gListingHeader);
    gPrintPortOrVRFlag = 0;
    menuStr = (StringHandle)GetString(321);
    HLock(menuStr);
    SetItem(gMenus[2], 8, *menuStr);
    HUnlock(menuStr);
    ReleaseResource(menuStr);
    menuStr = (StringHandle)GetString(328);
    HLock(menuStr);
    SetItem(gMenus[3], 1, *menuStr);
    HUnlock(menuStr);
    ReleaseResource(menuStr);
    gDragRect = gQD->bounds;
    gZoomRect = gDragRect;
    gZoomRect.top += 38;
    gGrowLimits.top = 72;
    gGrowLimits.left = 144;
    gGrowLimits.right = gZoomRect.right + 432;
    gGrowLimits.bottom = gZoomRect.bottom;
    for (i = 0; i < 4; i++)
        gTasks[i].wsRoot = 0;
    for (i = 0; i < 4; i++)
        gEdits[i].window = 0;
    gPrevEvent.when = 0;
    HLock(AppParmHandle);
    fileEntry = (unsigned char *)*AppParmHandle + 4;
    opened = 0;
    filesLeft = ((short *)*AppParmHandle)[1];
    while (filesLeft-- != 0) {
        if (((AppFile *)fileEntry)->fType == 'APLw') {
            reply.vRefNum = *(short *)fileEntry;
            BlockMove(fileEntry + 8, reply.fName, 64);
            i = LoadWorkspaceFile(&reply);
            if (i) {
                fileEntry += (unsigned char)(fileEntry[8] + 8 + ((fileEntry[8] & 1) ? 1 : 2));
                continue;
            }
            opened++;
            ((AppFile *)fileEntry)->fType = 0;
            gEventWindow = CurTask.window;
            ShowWindow(gEventWindow);
            SelectWindow(gEventWindow);
            if (*(short *)*AppParmHandle) {
                CmdPrintObjects();
                CloseFrontWindow();
            }
        }
        fileEntry += (unsigned char)(fileEntry[8] + 8 + ((fileEntry[8] & 1) ? 1 : 2));
    }
    HUnlock(AppParmHandle);
    if (*(short *)*AppParmHandle)
        CmdQuit();
    UnloadSeg(LoadWorkspaceFile);
    if (opened == 0) {
        i = NewWorkspace();
        UnloadSeg(NewWorkspace);
        if (i)
            ExitToShell();
        gEventWindow = CurTask.window;
        ShowWindow(gEventWindow);
        SelectWindow(gEventWindow);
    }
}
