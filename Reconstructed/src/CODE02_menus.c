/* CODE 2 - menu enabling and the export of MacAPL's clipboard.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* gMenus[1] File, gMenus[2] Edit, gMenus[3] Commands */
enum { iNew = 1, iOpen = 2, iClose = 3, iSave = 4, iSaveAs = 5, iPrintText = 9, iPrintObjects = 10 };
enum { iUndo = 1, iCut = 3, iCopy = 4, iPaste = 5, iClear = 6, iSendToBack = 10 };
enum { iEditObject = 4 };

/* ReturnZeroPascalGlue ($20000): a pascal function that returns ReturnZero's
   value (Consulair compiles a pascal function with that entry: D3-D7 and A2-A4
   saved, the stack argument passed on in D0, the result word stored over it,
   the argument popped; see consulair/CODE02.c). Nothing refers to it: perhaps
   a callback stub. It isn't written out here: gcc has no Consulair pascal entry. */

/* A stub, returning int (32 bits in Consulair). In MacAPL only the
   unreferenced pascal function above calls it, yet the jump table has an
   entry for it, which the linker makes only when another segment refers to
   the name: most likely the missing CODE 47 (consulair/link/README.md). ($20020) */
long ReturnZero(long unused)
{
    return 0;
}

/* Hand MacAPL's clipboard to the desk scrap (a desk accessory comes to the
   front, or MacAPL is suspended). ($20030) */
void ExportScrap(void)
{
    switch (gClipboardState) {
    case csText:
        ZeroScrap();
        TEToScrap();
        gClipboardState = csUnknown;
        SetHandleSize(TEScrpHandle, 0);
        TEScrpLength = 0;
        break;
    case csPicture:
        ZeroScrap();
        HLock((Handle)gPrivScrap);
        PutScrap(GetHandleSize((Handle)gPrivScrap), 'PICT', (Ptr)*gPrivScrap);
        gClipboardState = csUnknown;
        /* BUG (new): gPrivScrap is never unlocked again ($20068); a later
           GetScrap into it has to grow a locked handle */
        SetHandleSize((Handle)gPrivScrap, 0);
        break;
    }
}

/* Enable and disable the menu items for the front window; called before
   MenuSelect and MenuKey. ($200A4) */
void AdjustMenus(void)
{
    WindowPtr front;

    front = FrontWindow();
    if (front == NULL) {
        EnableItem(gMenus[1], iNew);
        EnableItem(gMenus[1], iOpen);
        DisableItem(gMenus[1], iClose);
        DisableItem(gMenus[1], iSave);
        DisableItem(gMenus[1], iSaveAs);
        DisableItem(gMenus[1], iPrintText);
        DisableItem(gMenus[1], iPrintObjects);
        DisableItem(gMenus[2], iUndo);
        DisableItem(gMenus[2], iCut);
        DisableItem(gMenus[2], iCopy);
        DisableItem(gMenus[2], iPaste);
        DisableItem(gMenus[2], iClear);
        DisableItem(gMenus[2], iSendToBack);
        DisableItem(gMenus[3], iEditObject);
        return;
    }

    EnableItem(gMenus[1], iClose);
    if (((WindowPeek)front)->nextWindow != NULL)
        EnableItem(gMenus[2], iSendToBack);
    else
        DisableItem(gMenus[2], iSendToBack);
    if (gOpenWSCount >= 4) {
        DisableItem(gMenus[1], iNew);
        DisableItem(gMenus[1], iOpen);
    } else {
        EnableItem(gMenus[1], iNew);
        EnableItem(gMenus[1], iOpen);
    }

    switch (((WindowPeek)front)->windowKind) {
    case kMacAPLSession:
        if (gNoKeyFile == 0) {          /* no saving in the run-time version */
            EnableItem(gMenus[1], iSave);
            EnableItem(gMenus[1], iSaveAs);
        }
        if (CurTask.editWindowIndex == -1)
            EnableItem(gMenus[3], iEditObject);
        else
            DisableItem(gMenus[3], iEditObject);
        EnableItem(gMenus[1], iPrintText);
        EnableItem(gMenus[1], iPrintObjects);
        DisableItem(gMenus[2], iUndo);
        goto editItems;

    case kMacAPLClipboard:
        EnableItem(gMenus[1], iPrintText);
        goto noEditing;

    case kMacAPLStateIndicator:
    case kMacAPLPicture:
        DisableItem(gMenus[1], iPrintText);
        goto noEditing;

    case kMacAPLReference:
        EnableItem(gMenus[1], iPrintText);
        goto noEditing;

    case kMacAPLFunctionEditor:
    case kMacAPLVariableEditor:
        DisableItem(gMenus[1], iSave);
        DisableItem(gMenus[1], iSaveAs);
        EnableItem(gMenus[1], iPrintText);
        EnableItem(gMenus[1], iPrintObjects);
        break;

    default:
        /* a desk accessory: the Edit items go to SystemEdit */
        DisableItem(gMenus[1], iSave);
        DisableItem(gMenus[1], iSaveAs);
        DisableItem(gMenus[1], iPrintText);
        DisableItem(gMenus[1], iPrintObjects);
        break;
    }
    EnableItem(gMenus[2], iUndo);
editItems:
    EnableItem(gMenus[2], iCut);
    EnableItem(gMenus[2], iCopy);
    EnableItem(gMenus[2], iPaste);
    EnableItem(gMenus[2], iClear);
    return;

noEditing:
    DisableItem(gMenus[1], iSave);
    DisableItem(gMenus[1], iSaveAs);
    DisableItem(gMenus[1], iPrintObjects);
    DisableItem(gMenus[2], iUndo);
    DisableItem(gMenus[2], iCut);
    DisableItem(gMenus[2], iCopy);
    DisableItem(gMenus[2], iPaste);
    DisableItem(gMenus[2], iClear);
}
