// Use the /MacOS Toolbox types in MacAPL's own data: replace the placeholder
// typedefs in /MacAPL, embed WindowRecord in TaskRecord, define EditRecord,
// type the Toolbox-related A5 globals, QuickDraw globals and the low-memory
// globals MacAPL uses. Run after MacAPLMacTypes and MacAPLTaskStruct.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLApplyMacTypes extends GhidraScript {
    static final CategoryPath MAC = new CategoryPath("/MacOS"), APL = new CategoryPath("/MacAPL");
    DataTypeManager dtm; SymbolTable st; Listing lst;
    DataType mac(String n) { DataType t = dtm.getDataType(MAC, n); if (t == null) throw new IllegalStateException("missing /MacOS/" + n); return t; }

    void place(long addr, DataType t, String name, String comment) throws Exception {
        Address a = toAddr(addr), e = a.add(t.getLength() - 1);
        lst.clearCodeUnits(a, e, false);
        if (t.getLength() > 1) for (Symbol s : st.getSymbols(new AddressSet(a.add(1), e), SymbolType.LABEL, true))
            if (s.getSource() == SourceType.USER_DEFINED) { println("  label " + s.getName() + " @" + s.getAddress() + " is now a field of " + name); s.delete(); }
        createData(a, t);
        if (name != null) st.createLabel(a, name, SourceType.USER_DEFINED).setPrimary();
        if (comment != null) lst.setComment(a, CodeUnit.EOL_COMMENT, comment);
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager(); st = currentProgram.getSymbolTable(); lst = currentProgram.getListing();
        DataType sh = ShortDataType.dataType, lg = IntegerDataType.dataType, by = ByteDataType.dataType;

        // AppleTalk records the interfaces lack (Inside Macintosh II, AppleTalk Manager)
        StructureDataType ab = new StructureDataType(MAC, "AddrBlock", 0, dtm);
        ab.add(sh, "aNet", null); ab.add(by, "aNode", null); ab.add(by, "aSocket", null);
        DataType AddrBlock = dtm.addDataType(ab, DataTypeConflictHandler.REPLACE_HANDLER);
        StructureDataType nte = new StructureDataType(MAC, "NamesTableEntry", 0, dtm);
        nte.add(mac("Ptr"), "qNext", null); nte.add(AddrBlock, "nteAddress", null);
        nte.add(new ArrayDataType(CharDataType.dataType, 100, 1), "nteData", "entity name: object, type, zone strings");
        DataType NTE = dtm.addDataType(nte, DataTypeConflictHandler.REPLACE_HANDLER);

        // 1. placeholder typedefs in /MacAPL -> the real /MacOS types
        String[][] repl = {{"Handle", "Handle"}, {"WindowPtr", "WindowPtr"}, {"TEHandle", "TEHandle"},
            {"ControlHandle", "ControlHandle"}, {"OSType", "OSType"}, {"extended80", "extended80"}, {"Str63", "Str63"}};
        for (String[] r : repl) {
            DataType old = dtm.getDataType(APL, r[0]), nw = dtm.getDataType(MAC, r[1]);
            if (old == null) continue;
            if (nw == null && r[1].equals("Str63")) {             // Str63 is a macro in the interfaces
                nw = dtm.addDataType(new TypedefDataType(MAC, "Str63", new ArrayDataType(UnsignedCharDataType.dataType, 64, 1), dtm), DataTypeConflictHandler.REPLACE_HANDLER);
            }
            if (nw == null) { println("no /MacOS/" + r[1]); continue; }
            if (nw.getLength() != old.getLength()) { println("size differs for " + r[0] + ", kept"); continue; }
            // replaceDataType keeps the placeholder's category; move the merged type to /MacOS
            DataType merged = dtm.replaceDataType(old, nw, true);
            if (!merged.getCategoryPath().equals(MAC)) merged.setCategoryPath(MAC);
            println("replaced /MacAPL/" + r[0] + " with /MacOS/" + r[1]);
        }

        // 2. TaskRecord embeds the session window's WindowRecord at +8
        Structure task = (Structure) dtm.getDataType(APL, "TaskRecord");
        DataType WR = mac("WindowRecord");
        task.replaceAtOffset(0x08, WR, WR.getLength(), "windowRecord", "storage passed to GetNewWindow; window == &windowRecord");

        // 3. edit-window record (0xD2 bytes, 4 at A5-$862)
        StructureDataType ed = new StructureDataType(APL, "EditRecord", 0xD2, dtm);
        ed.setDescription("MacAPL edit window (function or character-vector editor); gEdits[4] at A5-$862, index gCurEdit");
        ed.replaceAtOffset(0x00, mac("Handle"), 4, "value", "object being edited; 0 = free slot");
        ed.replaceAtOffset(0x14, mac("WindowPtr"), 4, "window", "= &windowRecord");
        ed.replaceAtOffset(0x18, WR, WR.getLength(), "windowRecord", null);
        ed.replaceAtOffset(0xB4, mac("TEHandle"), 4, "te", null);
        ed.replaceAtOffset(0xB8, sh, 2, "zoomTop", "saved user state for zoom");
        ed.replaceAtOffset(0xBA, sh, 2, "zoomLeft", null);
        ed.replaceAtOffset(0xBC, lg, 4, "zoomWidth", "SizeWindow's width (CODE 4 $40BA8)");
        ed.replaceAtOffset(0xC0, lg, 4, "zoomHeight", null);
        ed.replaceAtOffset(0xC4, lg, 4, "ownerTask", "index into gTasks");
        ed.replaceAtOffset(0xC8, mac("ControlHandle"), 4, "hScroll", null);
        ed.replaceAtOffset(0xCC, mac("ControlHandle"), 4, "vScroll", null);
        ed.replaceAtOffset(0xD0, by, 1, "flags", "$80 modified, $40 zoomed");
        DataType Edit = dtm.addDataType(ed, DataTypeConflictHandler.REPLACE_HANDLER);
        place(0x7FF79EL, new ArrayDataType(Edit, 4, 0xD2), "gEdits", "edit-window records");

        // 4. A5 globals that hold Toolbox objects
        place(0x7FED7CL, mac("EventRecord"), "gEvent", null);
        place(0x7FED8CL, mac("EventRecord"), "gPrevEvent", "copy of the previous event");
        place(0x7FED9CL, mac("WindowPtr"), "gEventWindow", null);
        place(0x7FEDA0L, mac("ControlHandle"), "gHitControl", "FindControl result");
        place(0x7FEDBCL, mac("TEHandle"), "gScrollTE", "TE the scroll procs act on");
        place(0x7FEDC2L, mac("ListHandle"), "gDlgList", "list in the current object-list dialog");
        place(0x7FEDC6L, mac("DialogPtr"), "gPrintProgressDlg", "DLOG 340");
        place(0x7FEDD2L, mac("THPrint"), "gPrintRec", null);
        place(0x7FEDEEL, mac("Rect"), "gDragRect", "screen bounds, top + 38");
        place(0x7FEDF6L, mac("Rect"), "gZoomRect", "full-screen rect for zoom");
        place(0x7FEDFEL, mac("Rect"), "gGrowLimits", "min 72x144, max from the screen");
        place(0x7FEE06L, new ArrayDataType(mac("MenuHandle"), 4, 4), "gMenus", "MENU 317 Apple, 318 File, 319 Edit, 320 Commands");
        place(0x7FEE20L, mac("PScrapStuff"), "gScrapInfo", "InfoScrap");
        place(0x7FEE36L, mac("WindowPtr"), "gClipWindow", null);
        place(0x7FEE42L, mac("ControlHandle"), "gClipHScroll", null);
        place(0x7FF0B8L, NTE, "gNBPEntry", "NBP names-table entry registered as <name>:MacAPL@*");
        place(0x7FFAEAL, mac("WindowPtr"), "gRefWindow", "APL Reference window");
        place(0x7FFB02L, WR, "gPictWindowRec", "picture window storage; its port.portRect is the update rect");
        place(0x7FFAFEL, mac("WindowPtr"), "gPictWindow", "picture window (WIND 328, kind kMacAPLPicture), 0 = not open; placed by quad-PICT");
        place(0x7FFF32L, mac("QDGlobals"), "qd", "QuickDraw globals; thePort = A5-4 (InitGraf(&qd.thePort))");
        place(0x7FFEFCL, new PointerDataType(mac("QDGlobals"), dtm), "gQD", "set to &qd in START");

        // 5. low-memory globals used by MacAPL (Inside Macintosh / Consulair SysEqu addresses)
        StructureDataType sw = new StructureDataType(new CategoryPath("/MacAPL"), "SwitcherInfo", 0x28, dtm);
        sw.setDescription("[inferred] record at *$282 as used by SetSwitcherBackground; only +$24 is known");
        sw.replaceAtOffset(0x24, mac("Handle"), 4, "appInfo", "*appInfo + 6 = long: application is in the background");
        DataType swp = new PointerDataType(dtm.addDataType(sw, DataTypeConflictHandler.REPLACE_HANDLER), dtm);
        Object[][] low = {
            {0x100, sh, "MonkeyLives", "The Monkey is running if >= 0"}, {0x108, mac("Ptr"), "MemTop", null},
            {0x130, mac("Ptr"), "ApplLimit", "application heap limit"}, {0x16A, lg, "Ticks", "ticks since startup"},
            {0x1FB, by, "SPConfig", "serial port configuration"}, {0x20C, lg, "Time", "seconds since 1904"},
            {0x282, swp, "SwitcherGlobals", "[inferred] Switcher's per-application info (not in the 1986 SysEqu; SwitcherTPtr is $286); see SetSwitcherBackground"},
            {0x29E, new PointerDataType(by, dtm), "Key1Trans", "keyboard translator procedure (SysEqu); MacAPL writes byte +2 of it"},
            {0x28E, sh, "ROM85", "ROM version flag"}, {0x290, by, "PortAUse", "modem port use (AppleTalk)"},
            {0x291, by, "PortBUse", "printer port use (AppleTalk)"}, {0x2F0, lg, "DoubleTime", "double-click interval"},
            {0x31A, lg, "Lo3Bytes", "$00FFFFFF"}, {0x904, mac("Ptr"), "CurrentA5", null},
            {0x910, new ArrayDataType(UnsignedCharDataType.dataType, 32, 1), "CurApName", "Str31"},
            {0x944, mac("OSErr"), "PrintErr", "Print Manager result (first word of PrintVars)"},
            {0x946, new ArrayDataType(by, 14, 1), "PrintVarsRest", "rest of PrintVars ($944, 16 bytes)"},
            {0x9D6, mac("WindowPtr"), "WindowList", null}, {0xA1C, mac("Handle"), "MenuList", null},
            {0xA60, mac("OSErr"), "ResErr", "Resource Manager result"}, {0xAB0, sh, "TEScrpLength", "TextEdit scrap length (INTEGER)"},
            {0xAB4, mac("Handle"), "TEScrpHandle", "TextEdit scrap"}, {0xAEC, mac("Handle"), "AppParmHandle", "Finder startup information"},
        };
        for (Object[] l : low) place(((Integer) l[0]).longValue(), (DataType) l[1], (String) l[2], (String) l[3]);

        // 6. auto-analysis made "references" into low memory out of struct displacements ((0x10,A0)), immediates
        //    (#$400) and stack operands; keep only absolute-short accesses ((0x0000020c).w) and drop the rest,
        //    together with the default labels and undefined data they created
        ReferenceManager rm = currentProgram.getReferenceManager();
        AddressSet lowSet = new AddressSet(toAddr(0), toAddr(0x2FFF));
        int dropped = 0;
        for (AddressIterator it = rm.getReferenceDestinationIterator(lowSet, true); it.hasNext();) {
            Address a = it.next();
            for (Reference r : getReferencesTo(a)) {
                Instruction ins = getInstructionAt(r.getFromAddress());
                if (ins == null || r.getSource() == SourceType.USER_DEFINED) continue;
                String op = ins.getDefaultOperandRepresentation(r.getOperandIndex());
                if (op.matches(".*\\(0x[0-9a-fA-F]+\\)\\.w.*")) continue;
                rm.delete(r); dropped++;
            }
            if (rm.getReferenceCountTo(a) == 0) {
                for (Symbol sy : st.getSymbols(a)) if (sy.getSource() == SourceType.DEFAULT || sy.getName().startsWith("DAT_")) sy.delete();
                Data d = getDataAt(a);
                if (d != null && Undefined.isUndefined(d.getDataType())) lst.clearCodeUnits(a, a, false);
            }
        }
        println("dropped " + dropped + " bogus low-memory references");

        // functions around them
        Object[][] fn = {
            {0x10A26L, "SetSwitcherBackground", "[inferred Switcher hook, no callers] gInBackground = inBackground ? -1 : 0; (*SwitcherGlobals->appInfo)+6 = inBackground", "inBackground"},
            {0x10A04L, "BeepEvery64Seconds", "SysBeep(1) when Time (seconds) is a multiple of 64; no callers (debug leftover?)", null},
            {0x13684L, "SetKey1TransFlag", "byte (Key1Trans)+2 := $FF; called by QuitApp before ExitToShell. Purpose unknown: probably a flag in an "
                + "installed (APL) keyboard translator, which a ROM translator would ignore [inferred]", null},
            {0x416ACL, "ClearKey1TransFlag", "byte (Key1Trans)+2 := 0; called at start-up and by DoOneEvent on every event (see SetKey1TransFlag)", null}};
        for (Object[] x : fn) {
            Function f = getFunctionAt(toAddr((Long) x[0]));
            f.setName((String) x[1], SourceType.USER_DEFINED);
            f.setComment((String) x[2]);
            List<Variable> ps = new ArrayList<>();
            if (x[3] != null) ps.add(new ParameterImpl((String) x[3], IntegerDataType.dataType, currentProgram));
            f.updateFunction("__consulair", new ReturnParameterImpl(VoidDataType.dataType, currentProgram), ps,
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        }
        println("Mac types applied: TaskRecord.windowRecord, EditRecord[4], 20 globals, qd, " + low.length + " low-memory globals");
    }
}
