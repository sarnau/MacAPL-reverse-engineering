// LDEF 0 (the text list definition procedure) and PACK 0 (the List Manager) as two more memory
// blocks: LDEF 0 at $E00000 and PACK 0 at $E10000, offsets as in the resource. Functions are named
// as in Reconstructed/src/LDEF0_textlist.c and PACK0_listmgr.c (the 26 List Manager routines as
// Pack0_L..., the helpers by what they do). These are Pascal-convention code resources, not
// Consulair code: the entry points get their Inside Macintosh Pascal signatures (stack arguments,
// result slot above them, callee pops). Idempotent. Run after MacAPLReconFixes.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.SourceType;
import java.nio.file.*;

public class MacAPLPackLdef extends GhidraScript {
    static final String RAW = "/Users/sarnau/Downloads/MacAPL/Extracted/MacAPL/raw/";

    MemoryBlock block(String name, long base, String file, String comment) throws Exception {
        Memory mem = currentProgram.getMemory();
        MemoryBlock b = mem.getBlock(name);
        if (b == null) {
            byte[] bytes = Files.readAllBytes(Paths.get(RAW + file));
            b = mem.createInitializedBlock(name, toAddr(base), new java.io.ByteArrayInputStream(bytes), bytes.length, monitor, false);
            b.setRead(true); b.setExecute(true); b.setWrite(false);
            b.setComment(comment);
        }
        // the code-resource header: bra.s entry; flags; type; id; version
        Address a = toAddr(base);
        currentProgram.getListing().clearCodeUnits(a.add(2), a.add(11), false);
        createData(a.add(2), WordDataType.dataType);
        createData(a.add(4), new ArrayDataType(CharDataType.dataType, 4, 1));   // the resource type
        return b;
    }

    void fn(long addr, String name, String comment) throws Exception {
        Address a = toAddr(addr);
        disassemble(a);
        Function f = getFunctionAt(a);
        if (f == null) f = createFunction(a, name);
        if (f == null) { println("could not create " + name); return; }
        f.setName(name, SourceType.USER_DEFINED);
        f.setComment(comment);
    }

    DataType t(String name) {
        java.util.List<DataType> l = new java.util.ArrayList<>();
        currentProgram.getDataTypeManager().findDataTypes(name, l);
        if (l.isEmpty()) throw new RuntimeException("no type " + name);
        return l.get(0);
    }

    // Pascal convention: arguments pushed left to right, so the last one is at SP+4; BOOLEAN
    // and INTEGER take a word (a BOOLEAN's value in its high byte); records larger than 4 bytes
    // and VAR arguments are passed by address; the result slot lies above the arguments; the
    // callee pops the arguments (the dispatcher has already removed the selector).
    void pascal(String fn, Object ret, Object... params) throws Exception {
        Function f = getGlobalFunctions(fn).get(0);
        java.util.List<ParameterImpl> ps = new java.util.ArrayList<>();
        int off = 4;
        java.util.List<Object[]> rev = new java.util.ArrayList<>();
        for (int i = params.length - 2; i >= 0; i -= 2) rev.add(new Object[] {params[i], params[i + 1]});
        java.util.Map<String, ParameterImpl> byName = new java.util.HashMap<>();
        for (Object[] p : rev) {
            DataType dt = (DataType) p[1];
            int len = dt.getLength(), slot = len <= 2 ? 2 : 4;
            byName.put((String) p[0], new ParameterImpl((String) p[0], dt,
                new VariableStorage(currentProgram, off, len), currentProgram));
            off += slot;
        }
        for (int i = 0; i < params.length; i += 2) ps.add(byName.get((String) params[i]));
        ReturnParameterImpl rp = ret == null
            ? new ReturnParameterImpl(VoidDataType.dataType, currentProgram)
            : new ReturnParameterImpl((DataType) ret, new VariableStorage(currentProgram, off, ((DataType) ret).getLength()), currentProgram);
        f.updateFunction("__toolboxtrap", rp, ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);   // the project's Pascal-stack convention
        f.setStackPurgeSize(off - 4);
    }

    void typePascal() throws Exception {
        DataType b = t("Boolean"), sh = ShortDataType.dataType, lh = t("ListHandle"), cell = t("Point");
        DataType rp = new PointerDataType(t("Rect"), currentProgram.getDataTypeManager());
        DataType ptr = t("Ptr"), shp = new PointerDataType(sh, currentProgram.getDataTypeManager());
        DataType cellp = new PointerDataType(cell, currentProgram.getDataTypeManager());
        pascal("TextListDef", null, "lMessage", sh, "lSelect", b, "lRect", rp, "lCell", cell, "lDataOffset", sh, "lDataLen", sh, "lHandle", lh);
        pascal("Pack0_LActivate", null, "act", b, "lHandle", lh);
        pascal("Pack0_LAddColumn", sh, "count", sh, "colNum", sh, "lHandle", lh);
        pascal("Pack0_LAddRow", sh, "count", sh, "rowNum", sh, "lHandle", lh);
        pascal("Pack0_LAddToCell", null, "dataPtr", ptr, "dataLen", sh, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LAutoScroll", null, "lHandle", lh);
        pascal("Pack0_LCellSize", null, "cSize", cell, "lHandle", lh);
        pascal("Pack0_LClick", b, "pt", cell, "modifiers", sh, "lHandle", lh);
        pascal("Pack0_LClrCell", null, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LDelColumn", null, "count", sh, "colNum", sh, "lHandle", lh);
        pascal("Pack0_LDelRow", null, "count", sh, "rowNum", sh, "lHandle", lh);
        pascal("Pack0_LDispose", null, "lHandle", lh);
        pascal("Pack0_LDoDraw", null, "drawIt", b, "lHandle", lh);
        pascal("Pack0_LDraw", null, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LFind", null, "offset", shp, "len", shp, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LGetCell", null, "dataPtr", ptr, "dataLen", shp, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LGetSelect", b, "next", b, "theCell", cellp, "lHandle", lh);
        pascal("Pack0_LLastClick", cell, "lHandle", lh);
        pascal("Pack0_LNew", lh, "rView", rp, "dataBounds", rp, "cSize", cell, "theProc", sh, "theWindow", t("WindowPtr"),
               "drawIt", b, "hasGrow", b, "scrollHoriz", b, "scrollVert", b);
        pascal("Pack0_LNextCell", b, "hNext", b, "vNext", b, "theCell", cellp, "lHandle", lh);
        pascal("Pack0_LRect", null, "cellRect", rp, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LScroll", null, "dCols", sh, "dRows", sh, "lHandle", lh);
        pascal("Pack0_LSearch", b, "dataPtr", ptr, "dataLen", sh, "searchProc", t("ProcPtr"), "theCell", cellp, "lHandle", lh);
        pascal("Pack0_LSetCell", null, "dataPtr", ptr, "dataLen", sh, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LSetSelect", null, "setIt", b, "theCell", cell, "lHandle", lh);
        pascal("Pack0_LSize", null, "listWidth", sh, "listHeight", sh, "lHandle", lh);
        pascal("Pack0_LUpdate", null, "theRgn", t("RgnHandle"), "lHandle", lh);
    }

    public void run() throws Exception {
        block("LDEF_0", 0xE00000L, "LDEF/0.bin", "LDEF 0: the text list definition procedure (Reconstructed/src/LDEF0_textlist.c)");
        disassemble(toAddr(0xE00000L));
        fn(0xE0000CL, "TextListDef", "LDEF 0 entry (Pascal: lMessage, lSelect, lRect, lCell, lDataOffset, lDataLen, lHandle; pops 20 bytes). "
            + "Init: indent = (ascent, 4). Draw: MoveTo(topLeft + indent), PenNormal, lock the cells by the master pointer flags byte, "
            + "EraseRect, DrawText the cell, InvertRect if selected, restore the flags. Hilite: InvertRect. Close: nothing.");

        block("PACK_0", 0xE10000L, "PACK/0.bin", "PACK 0: the List Manager for the 64K ROM (Reconstructed/src/PACK0_listmgr.c)");
        disassemble(toAddr(0xE10000L));
        fn(0xE1000CL, "Pack0_Dispatch", "PACK 0 entry: RecoverHandle/HLock its own handle (old flags byte in D1), pop the selector, "
            + "jump through the word table at $36 (index selector/2) with A1 = the exit stub at $2C, which puts the flags byte back.");
        fn(0xE1002CL, "Pack0_RestoreState", "Exit stub: RecoverHandle of the package and write the saved flags byte (D1) back into its master pointer.");
        // the selector table: 26 words, offsets from $36
        String[] sel = {"LActivate", "LAddColumn", "LAddRow", "LAddToCell", "LAutoScroll", "LCellSize", "LClick", "LClrCell", "LDelColumn", "LDelRow", "LDispose", "LDoDraw", "LDraw", "LFind", "LGetCell", "LGetSelect", "LLastClick", "LNew", "LNextCell", "LRect", "LScroll", "LSearch", "LSetCell", "LSetSelect", "LSize", "LUpdate"};
        Address t = toAddr(0xE10036L);
        currentProgram.getListing().clearCodeUnits(t, t.add(2 * sel.length - 1), false);
        createData(t, new ArrayDataType(ShortDataType.dataType, sel.length, 2));
        currentProgram.getSymbolTable().createLabel(t, "Pack0_SelectorTable", SourceType.USER_DEFINED);
        StringBuilder c = new StringBuilder("selector -> routine (offset from $36): ");
        for (int i = 0; i < sel.length; i++) c.append(i * 4).append(' ').append(sel[i]).append(i + 1 < sel.length ? ", " : "");
        currentProgram.getListing().setComment(t, CodeUnit.PLATE_COMMENT, c.toString());
        Object[][] f = {
            {0x6EL, "EnterList", "The shared prologue . A3 is read before the HLock, which does not move it."},
            {0x82L, "LockList", "The second half of the prologue : lock the list, save the port and set the list's port."},
            {0xA0L, "LeaveList", "The shared epilogue . `list` is what the epilogue finds in 8(A6) (LNew: A4)."},
            {0xBAL, "GetScrollExtent", "The range the visible rectangle may cover, in cells ."},
            {0xE0L, "Pack0_LLastClick", "Not entered through the shared prologue: it copies lastClick into the result and returns with `rts` straight to the caller."},
            {0xF0L, "UpdateScrollBars", "An internal Pascal routine (own frame, exits through $98)."},
            {0xFAL, "SetScrollBarValues", "The same without ShowControl/HiliteControl; used by LScroll."},
            {0x102L, "AdjustScrollBars", "The common body of the two scroll-bar routines ; hScroll first."},
            {0x124L, "AdjustOneBar", "Set one scroll bar's range and value . `horiz` is D4 = 2, the hScroll half. With showAndHilite (the routine at $150, passed in A2) it is also shown and hilited first; the other caller passes the `rts` at $14E."},
            {0x166L, "Pack0_LActivate", ""},
            {0x19CL, "HideScrollBars", "Hide both scroll bars ; hScroll first."},
            {0x1B0L, "RedrawBar", "Force a scroll bar to be drawn : clear contrlVis so ShowControl draws it."},
            {0x1C6L, "Pack0_LAutoScroll", ""},
            {0x218L, "Pack0_LClick", ""},
            {0x496L, "ClickScrollBar", "LClick in one of the list's scroll bars "},
            {0x500L, "SelectOnly", "Plain clicks and lOnlyOne : deselect the previous cell, select the new one. On the first pass prev is , outside any list."},
            {0x516L, "GrowSelBounds", ""},
            {0x534L, "SelectRange", "Shift, command and extendDrag clicks : set every cell of the rectangle from the anchor to the current cell, and clear the ones of the previous range that are no longer in it."},
            {0x5C8L, "ScrollAction", "The scroll bar action procedure for the arrows and the gray area . It runs inside TrackControl; LClick has put the list handle into the control's refCon."},
            {0x634L, "HiliteCell", "An internal Pascal routine: lHiliteMsg for a cell whose selection changed, only when the list is active."},
            {0x64EL, "Pack0_LDraw", ""},
            {0x660L, "DrawCellMsg", "Send a drawing message for one cell . Uses the caller's frame: the cell rectangle goes into f->work."},
            {0x6DCL, "LockDefProc", "Lock the definition procedure . The asm passes the handle to HLock in A0, relying on LoadResource to leave A0 alone."},
            {0x6F2L, "UnlockDefProc", ""},
            {0x6FCL, "Pack0_LCellSize", ""},
            {0x710L, "ComputeVisibleEnd", ""},
            {0x716L, "VisibleEnd", "visible.bottom (or .right) from rView and cellSize, and the partial-row (column) flag "},
            {0x746L, "Pack0_LSize", ""},
            {0x7B4L, "EraseGrowAreas", "Before LSize: erase and invalidate the scroll bar strips of the old rView, each with the grow box corner, but only for a list with a grow box."},
            {0x7E6L, "PlaceScrollBar", "After LSize: move and size a scroll bar to the new rView. Without the bar, its strip is erased if the list has a grow box. Either way the strip is validated."},
            {0x82EL, "Pack0_LDoDraw", ""},
            {0x84EL, "Pack0_LNew", "Builds its own frame and locks the new list through $6A."},
            {0x992L, "NewScrollBar", "A new scroll bar for LNew : procID scrollBarProc, value, min and max 0, refCon 0, visible if drawIt. The empty title is the word at -$10(A6), cleared."},
            {0x9C8L, "ScrollBarRect", "The scroll bar rectangle below (horiz) or to the right of rView : 16 pixels deep, overlapping the list's frame by one pixel."},
            {0x9E6L, "Pack0_LDispose", ""},
            {0x9F4L, "DisposeList", ""},
            {0xA2EL, "Pack0_LAddRow", ""},
            {0xA36L, "Pack0_LAddColumn", ""},
            {0xA3CL, "AddCells", "LAddRow and LAddColumn "},
            {0xACEL, "ResizeList", "Grow or shrink the list record by `cells` cellArray entries . Unlocked for SetHandleSize, locked again; A3 is reloaded."},
            {0xAE2L, "HomeVisible", "Move visible back to dataBounds' top-left "},
            {0xAFCL, "Pack0_LDelRow", ""},
            {0xB04L, "Pack0_LDelColumn", ""},
            {0xB0AL, "DeleteCells", "LDelRow and LDelColumn "},
            {0xBC8L, "RedrawFrom", "The common tail of LAddRow/LAddColumn and LDelRow/LDelColumn : clamp and scroll the visible rectangle, then erase and redraw everything from the first changed row (column) to the bottom right of rView."},
            {0xC30L, "DeleteAllCells", "Delete every cell : the record shrinks to the header and the final entry, the cells handle to nothing. The list stays locked, so A3 is kept."},
            {0xC4CL, "Pack0_LRect", "Row and column relative to visible, word arithmetic."},
            {0xC92L, "PinPoint", "Pin a point into a rectangle, both edges inclusive . An internal Pascal function without a frame."},
            {0xCC6L, "Pack0_LScroll", ""},
            {0xCF0L, "ClampVisible", "Clamp the proposed visible rectangle f->work into the scroll extent, bottom-right corner first so that top-left wins . Returns true when it equals visible, i.e. nothing has to scroll: the callers branch on the Z flag of the final `tst.b`."},
            {0xD14L, "ClampCorner", "Move f->work so that `corner` (one of its corners) lies in the extent "},
            {0xD40L, "ScrollVisible", "Make f->work the visible rectangle, scrolling the bits . The asm starts with a `bne` that returns at once; both callers reach it with Z set (from ClampVisible's \"changed\" result or a `clr.w`), so it never fires."},
            {0xD82L, "ScrollDelta", "The pixel distance from f->work to visible ; mulu, word results."},
            {0xDA6L, "Pack0_LUpdate", "Only cells in dataBounds are drawn; the rest of rView is not erased."},
            {0xE14L, "RectMeetsRgn", "Does the rectangle meet the region? An internal Pascal function with its own link. TRUE is returned as the byte $10 (`move.w #$1000`), not 1."},
            {0xE4EL, "RedrawBarInRgn", "Redraw a scroll bar that meets the update region "},
            {0xE80L, "ForEachSelected", "Call `action` for every selected entry . The routine is passed in A2 and the byte offset in D3; maxIndex is read once and the final entry is included."},
            {0xEA0L, "RedrawSelected", "LActivate's action : redraw a selected cell and validate it."},
            {0xEE0L, "DeselectCell", "LClick's action : deselect a cell and unhilite it."},
            {0xEF4L, "Pack0_LSetSelect", ""},
            {0xF36L, "Pack0_LGetSelect", ""},
            {0xF7CL, "Pack0_LNextCell", ""},
            {0xFC4L, "Pack0_LFind", "Retro68: LGetCellDataLocation. -1/-1 for a cell outside dataBounds."},
            {0xFE4L, "GetCellInfo", "LocateCell into the frame. Saves all registers; its callers test the flags left by the final `move.b d4,-8(a6)`. For a cell outside dataBounds the index slot gets the caller's stale D3; here it is left as it was."},
            {0x1002L, "LocateCell", "Offset and length are 0 for a cell outside dataBounds, and the index is not computed."},
            {0x1016L, "EntryRange", "Offset and length of the cell at a byte offset "},
            {0x102AL, "CellIndex", "Byte offset of a cell's cellArray entry : ((right-left)*v + h)*2, mulu and word arithmetic."},
            {0x103EL, "IndexToCell", "The cell of a cellArray byte offset : divu of offset/2 by the column count."},
            {0x1058L, "Pack0_LClrCell", "Not a call: it pops its return address, list and cell, pushes a NIL pointer and a 0 length under them and falls into LSetCell, which then pops 14 bytes."},
            {0x1064L, "Pack0_LSetCell", "The Munger and offset shift are not checked for failure."},
            {0x109AL, "Pack0_LAddToCell", ""},
            {0x10DCL, "ShiftOffsets", "Add delta to the offsets of all entries after the cell's, the final one included . The add is to the whole word, selection bit and all."},
            {0x10F8L, "Pack0_LGetCell", "dataLen is not touched for a cell outside dataBounds. A negative *dataLen reaches BlockMove as a negative count. "},
            {0x112EL, "Pack0_LSearch", "searchProc NIL means IUMagIDString; 0 from the comparison is a match. PACK 6 (the International Utilities, for IUMagIDString) and the cells are locked for the search and their flags bytes put back afterwards."}
        };
        for (Object[] x : f) fn(0xE10000L + (Long) x[0], (String) x[1], (String) x[2]);
        // shared pieces of the hand-written code that Ghidra found as functions of their own
        Object[][] bits = {
            {0x6AL, "EnterListFromLNew", "LNew's entry into the shared prologue: drops the return address and joins LockList"},
            {0x1A6L, "DisposeBarIfAny", "DisposeControl(D0) when D0 is not NIL (tail of HideScrollBars)"},
            {0x20AL, "PtInVisible", "PtInRect(D7, &list->visible): is the cell D7 inside the visible cell range"},
            {0x508L, "CallLSetSelect", "LSetSelect(D6, D7, A4) through _Pack0 (selector $5C)"},
            {0x646L, "SendHiliteMsg", "Call the LDEF with lHiliteMsg (2) for cell D6; joins DrawCellMsg"},
            {0x65AL, "SendDrawMsg", "Call the LDEF with lDrawMsg (1); joins DrawCellMsg"},
            {0x7C4L, "EraseBarArea", "Erase and invalidate the scroll-bar area beside the list (from EraseGrowAreas)"},
            {0xED0L, "CallLDraw", "LocateCell, then LDraw(D7, A4) through _Pack0 (selector $30)"},
            {0xEEAL, "HiliteCellAt", "HiliteCell for cell D7 of list A4 (from LSetSelect)"}};
        for (Object[] x : bits) fn(0xE10000L + (Long) x[0], (String) x[1], (String) x[2]);
        typePascal();
        println("LDEF 0 and PACK 0 loaded");
    }
}
