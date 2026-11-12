/* LDEF 0 - the list definition procedure: one line of plain text per cell.
 *
 * A separate code resource, not a CODE segment: the List Manager (PACK 0, which
 * MacAPL also carries, for the 64K ROM) loads LDEF 0 for every list made with
 * procID 0, such as the object lists of Edit Object, Print Objects and the object
 * dialogs. Unlike the rest of MacAPL it is not Consulair code: it uses the Pascal
 * calling convention (link A6,#0, arguments pushed left to right, all 20 bytes
 * popped by the callee) and saves D3-D7/A2-A4 the way a hand-written or Pascal
 * definition procedure does. It is almost certainly Apple's standard text LDEF,
 * shipped with the List Manager. The 12-byte code-resource header in front of the
 * code (bra.s to the entry, flags 0, 'LDEF', id 0, version 0) has no C form.
 *
 * Reconstructed from the 146 bytes of the resource (Extracted/MacAPL/disasm/LDEF_0.s,
 * whose first lines are that header misread as instructions). This file only uses
 * the Toolbox, so it includes Multiverse.h directly instead of MacAPL.h.
 */
#include <Multiverse.h>

/* ($0C; the resource's entry point, reached through the header's bra.s) */
pascal void TextListDef(short lMessage, Boolean lSelect, Rect *lRect, Cell lCell,
                        short lDataOffset, short lDataLen, ListHandle lHandle)
{
    ListPtr list = *lHandle;            /* kept across the calls below; nothing here moves memory */
    FontInfo fi;
    Point pen;
    DataHandle cells;
    char cellsState;

    (void)lCell;
    switch (lMessage) {
    case lInitMsg:
        /* text sits one ascent below the cell's top and 4 pixels in */
        GetFontInfo(&fi);
        list->indent.v = fi.ascent;
        list->indent.h = 4;
        break;

    case lDrawMsg:
        pen.v = lRect->top;            /* the rect's topLeft */
        pen.h = lRect->left;
        AddPt(list->indent, &pen);
        MoveTo(pen.h, pen.v);
        PenNormal();
        /* lock the cell data by setting the lock bit in the master pointer's high
           byte (the flags byte of the 24-bit Memory Manager), and put the old byte
           back afterwards: HGetState / HLock / HSetState done by hand */
        cells = list->cells;
        cellsState = *(char *)cells;
        *(char *)cells |= 0x80;
        EraseRect(lRect);
        if (lDataLen > 0)
            DrawText((Ptr)*cells, lDataOffset, lDataLen);
        if (lSelect)
            InvertRect(lRect);
        *(char *)cells = cellsState;
        break;

    case lHiliteMsg:
        InvertRect(lRect);
        break;

    default:                            /* lCloseMsg and anything above: nothing to do */
        break;
    }
}
