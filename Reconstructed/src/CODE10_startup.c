/* CODE 10 - application start-up: Toolbox, menus, key file and the
 * documents the Finder passed.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* Low-memory globals (SysEqu); MacAPLGlobals.h only lists them */

/* gPrintFlags bits (a bit field in the source; see CODE 11 CmdPageFormat) */
enum {
    pfPageNumbers = 0x8000,
    pfValues      = 0x4000,
    pfShapes      = 0x2000,
    pfDate        = 0x1000,
    pfNewPage     = 0x0800,
    pfWSName      = 0x0400
};

/* Called once from main. ($A0000) */
void InitApplication(void)
{
    SFReply reply;
    unsigned char *fileEntry;
    long opened;
    long filesLeft;
    long i;
    APLError err;
    StringHandle menuStr;

    /* The 64K ROM has no MaxApplZone; asking for 2 GB grows the zone as far as it goes */
    if (ROM85 <= 0)
        NewHandle(0x7FFFFFFF);
    else
        MaxApplZone();
    SetWatchCursor();
    InitMenus();
    TEInit();
    InitDialogs((void *)QuitApp);   /* the resume procedure after a system error */
    ClearKey1TransFlag();

    gScrapInfo = InfoScrap();
    if (gScrapInfo->scrapSize > 250)
        UnloadScrap();
    gClipboardState = csUnknown;
    gPrivScrap = (PicHandle)NewHandle(0);
    InitPack(0);

    /* Without the key file this is the free run-time version */
    if (OpenResFile((ConstStringPtr)"\pMacAPL Key") == -1)
        gNoKeyFile = -1;
    else
        gNoKeyFile = 0;

    gMenus[0] = GetMenu(317);       /* Apple */
    InsertMenu(gMenus[0], 0);
    gMenus[1] = GetMenu(318);       /* File */
    InsertMenu(gMenus[1], 0);
    gMenus[2] = GetMenu(319);       /* Edit */
    InsertMenu(gMenus[2], 0);
    gMenus[3] = GetMenu(320);       /* Commands */
    InsertMenu(gMenus[3], 0);
    if (gNoKeyFile) {
        DisableItem(gMenus[1], 4);  /* Save */
        DisableItem(gMenus[1], 5);  /* Save As */
    }
    AppendResMenu(gMenus[0], 'DRVR');
    DrawMenuBar();

    gPrintRec = (THPrint)NewHandle(120);
    /* Page Format defaults: everything but a new page per object */
    gPrintFlags |= pfWSName;
    gPrintFlags |= pfValues;
    gPrintFlags |= pfShapes;
    gPrintFlags |= pfDate;
    gPrintFlags |= pfPageNumbers;
    gPrintFlags &= ~pfNewPage;
    gListingHeader = GetString(336);        /* "MacAPL Listing" */
    DetachResource((Handle)gListingHeader);
    gPrintPortOrVRFlag = NULL;

    menuStr = GetString(321);       /* Edit menu item 8 */
    HLock((Handle)menuStr);
    SetMenuItemText(gMenus[2], 8, *menuStr);
    HUnlock((Handle)menuStr);
    ReleaseResource((Handle)menuStr);
    menuStr = GetString(328);       /* Commands menu item 1 */
    HLock((Handle)menuStr);
    SetMenuItemText(gMenus[3], 1, *menuStr);
    HUnlock((Handle)menuStr);
    ReleaseResource((Handle)menuStr);

    /* Dragging anywhere on the screen; zooming to the screen below the menu bar */
    gDragRect = gQD->screenBits.bounds;
    gZoomRect = gDragRect;
    gZoomRect.top += 38;
    gGrowLimits.top = 72;           /* minimum height */
    gGrowLimits.left = 144;         /* minimum width */
    gGrowLimits.right = gZoomRect.right + 432;
    gGrowLimits.bottom = gZoomRect.bottom;

    for (i = 0; i < 4; i++)
        gTasks[i].wsRoot = NULL;
    for (i = 0; i < 4; i++)
        gEdits[i].window = NULL;
    gPrevEvent.when = 0;

    /* The Finder's documents: AppParmHandle = message, count, then entries of
       vRefNum, fType, versNum and the file name padded to an even length */
    HLock(AppParmHandle);
    fileEntry = (unsigned char *)*AppParmHandle + 4;
    opened = 0;
    filesLeft = ((short *)*AppParmHandle)[1];
    while (filesLeft-- != 0) {
        if (*(OSType *)(fileEntry + 2) == 'APLw') {
            reply.vRefNum = *(short *)fileEntry;
            BlockMove(fileEntry + 8, reply.fName, 64);
            /* The original calls LoadWorkspaceFile(&reply) with one argument
               (consulair/CODE10.c), so the run-LX argument (D1) is whatever the
               register last held, which is never 0: the LX always runs */
            err = LoadWorkspaceFile(&reply, -1);
            if (err == errNone) {
                opened++;
                *(OSType *)(fileEntry + 2) = 0;     /* mark the entry as processed */
                gEventWindow = CurTask.window;
                ShowWindow(gEventWindow);
                SelectWindow(gEventWindow);
                if (*(short *)*AppParmHandle != 0) {    /* appPrint */
                    CmdPrintObjects();
                    CloseFrontWindow();
                }
            }
        }
        fileEntry += (unsigned char)(fileEntry[8] + 8 + ((fileEntry[8] & 1) ? 1 : 2));
    }
    HUnlock(AppParmHandle);
    if (*(short *)*AppParmHandle != 0)  /* printing from the Finder: quit when done */
        CmdQuit();
    UnloadSeg((void *)LoadWorkspaceFile);

    if (opened == 0) {
        err = NewWorkspace();
        UnloadSeg((void *)NewWorkspace);
        if (err != errNone)
            ExitToShell();
        gEventWindow = CurTask.window;
        ShowWindow(gEventWindow);
        SelectWindow(gEventWindow);
    }
}
