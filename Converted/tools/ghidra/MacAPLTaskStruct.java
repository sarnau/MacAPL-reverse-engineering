// Define the MacAPL workspace task record (0x19A bytes, 4 of them at A5-$ED0)
// and the 12-byte execution-stack item, then apply TaskRecord[4] as gTasks.
// Field meanings: Extracted/MacAPL/ANALYSIS.md and analysis/*.md; widths were
// checked against every lea -$ed0(a5) / muls #$19a access in the code.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class MacAPLTaskStruct extends GhidraScript {
    DataTypeManager dtm; CategoryPath cat = new CategoryPath("/MacAPL");
    DataType add(DataType t) { return dtm.addDataType(t, DataTypeConflictHandler.REPLACE_HANDLER); }
    // prefer the real Toolbox type from /MacOS (MacAPLMacTypes); otherwise a placeholder typedef
    DataType td(String n, DataType base) {
        DataType m = dtm.getDataType(new CategoryPath("/MacOS"), n);
        return m != null && m.getLength() == base.getLength() ? m : add(new TypedefDataType(cat, n, base, dtm));
    }

    // quad-PICT as stored in the task: assigned by QuadPICT_Set (low 16 bits of each element)
    DataType pictSpec(DataType sh) {
        StructureDataType p = new StructureDataType(cat, "QuadPictSpec", 0, dtm);
        p.setDescription("quad-PICT: picture window placement; elements 5 and 6 are stored but never read (defaults 0 and 2)");
        p.add(sh, "top", "MoveWindow v (global)"); p.add(sh, "left", "MoveWindow h (global)");
        p.add(sh, "height", "SizeWindow h; 0 = keep the size"); p.add(sh, "width", "SizeWindow w; 0 = keep the size");
        p.add(sh, "unused4", "never read"); p.add(sh, "unused5", "never read");
        return add(p);
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType b = ByteDataType.dataType, sh = ShortDataType.dataType, lg = IntegerDataType.dataType;
        DataType ptr = PointerDataType.dataType;
        DataType Handle = td("Handle", new PointerDataType(ptr, dtm));
        DataType WindowPtr = td("WindowPtr", ptr);
        DataType TEHandle = td("TEHandle", Handle);
        DataType ControlHandle = td("ControlHandle", Handle);
        DataType OSType = td("OSType", new ArrayDataType(CharDataType.dataType, 4, 1, dtm));
        DataType Str63 = td("Str63", new ArrayDataType(b, 64, 1, dtm));
        DataType ext = td("extended80", new ArrayDataType(b, 10, 1, dtm));   // SANE 80-bit extended
        DataType bytePtr = new PointerDataType(b, dtm);

        // control/execution-stack frame, 12 bytes
        StructureDataType it = new StructureDataType(cat, "ExecItem", 12, dtm);
        it.replaceAtOffset(0, Handle, 4, "handle", "tokenized line, function, or 0");
        it.replaceAtOffset(4, sh, 2, "code", "n>=1 function line n; 0 call pending; -1 immediate; -2 latent (ELX/ALX); -5/-6 quad input; -7 execute; FFEB quote-quad; FFEA/FFE9 editor wait; FFE2/FFE1 pending dyadic/monadic; FFD8 reduce/scan; FFD7 product; FFCE/FFCD/FFCC ) ] ; markers; FFC4 quad-DL timer");
        it.replaceAtOffset(6, lg, 4, "pos", "byte position in the line, counting down; -1 = suspended (reused by some codes)");
        it.replaceAtOffset(10, b, 1, "a", "primitive/operator char, saved depth, or branch-taken flag");
        it.replaceAtOffset(11, b, 1, "b", "saved outer depth or number of lines");
        DataType ExecItem = add(it);

        EnumDataType fe = new EnumDataType(cat, "TaskFlags", 1, dtm);
        fe.add("TF_02", 0x02); fe.add("TF_LINE_PENDING", 0x04); fe.add("TF_08", 0x08); fe.add("TF_INIT", 0x10);
        fe.add("TF_ZOOMED", 0x20); fe.add("TF_MODIFIED", 0x40); fe.add("TF_NO_RESULT_DISPLAY", 0x80);
        DataType TaskFlags = add(fe);

        StructureDataType s = new StructureDataType(cat, "TaskRecord", 0x19A, dtm);
        s.setDescription("MacAPL open-workspace task; gTasks[4] at A5-$ED0, current index gCurTask (A5-$ED2)");
        Object[][] f = {
            {0x000, Handle, "wsRoot", "type-9 workspace value: [0] $Wsy symbol table, [1] $WSI exec stack, [2] $Wos value stack; 0 = slot free"},
            {0x004, WindowPtr, "window", "session window (= &windowRecord)"},
            {0x008, dtm.getDataType(new CategoryPath("/MacOS"), "WindowRecord") != null ? dtm.getDataType(new CategoryPath("/MacOS"), "WindowRecord")
                     : new ArrayDataType(b, 0x9C, 1, dtm), "windowRecord", "WindowRecord storage passed to GetNewWindow"},
            {0x0A4, TEHandle, "te", "session TextEdit record"},
            {0x0A8, lg, "inputMode", "1 = accepting keyboard/paste input"},
            {0x0AC, lg, "outputMode", "1 session window, 6 capture into captureHandle, 7 printer"},
            {0x0B0, Handle, "inputQueue", "type-ahead buffer (+4 count, +$C read pos, +$10 data)"},
            {0x0B4, Handle, "outputBuffer", "pending output, flushed into te"},
            {0x0B8, Handle, "inputLine", "\"$Wst\" char vector of the line being typed"},
            {0x0D0, Handle, "captureHandle", "output target for outputMode 6 (builds quad-DM)"},
            {0x0D4, b, "fileInfoValid", "$FF at creation [inferred]"},
            {0x0D6, OSType, "fileType", "'APLw'"},
            {0x0DA, sh, "fileVRefNum", "[inferred]"},
            {0x0DC, sh, "fileVersion", "[inferred]"},
            {0x0DE, Str63, "wsName", "workspace name (Pascal string)"},
            {0x11E, sh, "zoomTop", "saved user state for zoom"},
            {0x120, sh, "zoomLeft", null},
            {0x122, lg, "zoomWidth", "SizeWindow's width (CODE 4 $40914)"},
            {0x126, lg, "zoomHeight", null},
            {0x12A, lg, "editWindowIndex", "edit window owned by this workspace, -1 = none"},
            {0x12E, WindowPtr, "siWindow", "State Indicator window, 0 = closed"},
            {0x132, ControlHandle, "siSpeedControl", "SI 'Speed' slider (CNTL 321)"},
            {0x136, ControlHandle, "hScroll", null},
            {0x13A, ControlHandle, "vScroll", null},
            {0x13E, lg, "quadIO", null},
            {0x142, ext, "quadCT", "absolute comparison tolerance"},
            {0x14C, lg, "quadPP", null},
            {0x150, lg, "quadPW", "output wraps at this column"},
            {0x154, ext, "quadRL", "RandomX seed"},
            {0x15E, lg, "quadTT", "set to 60 by NewWorkspace ($2B0328); never read"},
            {0x16A, Handle, "quadSF", "quad-input prompt text"},
            {0x16E, pictSpec(sh), "quadPICT", "quad-PICT: picture window top, left, height, width (+2 unused words)"},
            {0x17E, sh, "valueDepth", "value-stack depth of the current (sub)expression"},
            {0x180, sh, "execDepth", "execution (control) stack depth"},
            {0x182, ExecItem, "latentItem", "saved item for the latent / immediate line"},
            {0x18E, sh, "reserved_18E", "written only by NewWorkspaceTask ($50B4E), cleared with valueDepth and execDepth; never read in 2.11"},
            {0x190, bytePtr, "lineEnd", "last byte of the line being executed"},
            {0x194, bytePtr, "lineCur", "current/first byte of the line being executed"},
            {0x198, TaskFlags, "flags", null},
        };
        for (Object[] r : f) {
            DataType t = (DataType) r[1];
            s.replaceAtOffset((Integer) r[0], t, t.getLength(), (String) r[2], (String) r[3]);
        }
        DataType TaskRecord = add(s);
        if (TaskRecord.getLength() != 0x19A) throw new IllegalStateException("size " + TaskRecord.getLength());

        Address base = toAddr(0x7FF130L);
        DataType arr = new ArrayDataType(TaskRecord, 4, 0x19A, dtm);
        Address end = base.add(arr.getLength() - 1);
        currentProgram.getListing().clearCodeUnits(base, end, false);
        SymbolTable st = currentProgram.getSymbolTable();
        int removed = 0;
        for (Symbol sym : st.getSymbols(new AddressSet(base.add(1), end), SymbolType.LABEL, true)) { println("  removing label " + sym.getName() + " @ " + sym.getAddress()); sym.delete(); removed++; }
        createData(base, arr);
        st.createLabel(base, "gTasks", SourceType.USER_DEFINED).setPrimary();
        println("TaskRecord size=0x" + Integer.toHexString(TaskRecord.getLength()) + " applied at " + base + ".." + end + " (labels inside removed: " + removed + ")");

        // gCurItem (A5-$1258): the interpreter's current frame
        Address ci = toAddr(0x7FEDA8L);
        currentProgram.getListing().clearCodeUnits(ci, ci.add(11), false);
        for (int o = 1; o < 12; o++)
            for (Symbol sym : st.getSymbols(ci.add(o))) if (sym.getSource() == SourceType.USER_DEFINED) sym.delete();
        createData(ci, ExecItem);
        st.createLabel(ci, "gCurItem", SourceType.USER_DEFINED).setPrimary();

        // control-stack routines (CODE 5): JT83 push, JT76 pop, JT66 peek, JT75 poke
        DataType itp = new PointerDataType(ExecItem, dtm);
        Object[][] protos = {{0x514D0L, "PushExec", false}, {0x515ACL, "PopExec", false},
                             {0x516BEL, "PeekExec", true}, {0x51746L, "PokeExec", true}};
        for (Object[] p : protos) {
            Function fn = getFunctionAt(toAddr((Long) p[0]));
            if (fn == null) { println("no function at " + p[0]); continue; }
            java.util.List<Variable> ps = new java.util.ArrayList<>();
            ps.add(new ParameterImpl("item", itp, currentProgram));
            if ((Boolean) p[2]) ps.add(new ParameterImpl("depth", lg, currentProgram));
            fn.updateFunction("__consulair", new ReturnParameterImpl(lg, currentProgram), ps,
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            fn.setName((String) p[1], SourceType.USER_DEFINED);
        }
        println("gCurItem typed ExecItem; exec-stack prototypes set");
    }
}
