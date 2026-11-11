// Name and type the remaining stack locals of system names, quad hooks, workspace creation/loading and AppleTalk glue. Run after MacAPLBugComments.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class MacAPLLocals2System extends GhidraScript {

    void locals(long faddr, Object[][] vars) throws Exception {
        StackFrame fr = getFunctionAt(toAddr(faddr)).getStackFrame();
        for (Object[] l : vars) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
    }

    DataType need(DataTypeManager dtm, CategoryPath c, String n) throws Exception {
        DataType t = dtm.getDataType(c, n);
        if (t == null) throw new Exception("missing type " + c + "/" + n);
        return t;
    }

    public void run() throws Exception {
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType H = need(dtm, APL, "APLValueHandle"), Err = need(dtm, APL, "APLError");
        DataType Vp = new PointerDataType(need(dtm, APL, "APLValue"), dtm), EI = need(dtm, APL, "ExecItem");
        DataType STH = need(dtm, APL, "SymbolTableHandle"), STp = new PointerDataType(need(dtm, APL, "SymbolTable"), dtm);
        DataType SEp = new PointerDataType(need(dtm, APL, "SymEntry"), dtm);
        DataType X = need(dtm, MAC, "extended80"), Hdl = need(dtm, MAC, "Handle"), StrH = need(dtm, MAC, "StringHandle");
        DataType Grf = need(dtm, MAC, "GrafPtr"), OSE = need(dtm, MAC, "OSErr"), PBP = need(dtm, MAC, "ParmBlkPtr");
        DataType PBR = need(dtm, MAC, "ParamBlockRec"), SFR = need(dtm, MAC, "SFReply"), Pt = need(dtm, MAC, "Point");
        DataType OST = need(dtm, MAC, "OSType"), DTR = need(dtm, MAC, "DateTimeRec"), Ptr = need(dtm, MAC, "Ptr");
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType, sh = ShortDataType.dataType;
        DataType by = ByteDataType.dataType, vp = new PointerDataType(VoidDataType.dataType, dtm);
        DataType ip = new PointerDataType(lg, dtm), bp = new PointerDataType(by, dtm), Hp = new PointerDataType(Hdl, dtm);
        DataType hdr26 = new ArrayDataType(sh, 13, 2, dtm), pb48 = new ArrayDataType(by, 0x30, 1, dtm);

        // SysNC: quad-NC name class (0 / 2 / 3)
        locals(0x160D2EL, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name"}, {-0x18, H, "entry"},
            {-0x1C, H, "result"}, {-0x20, Vp, "v"}, {-0x24, Err, "err"}, {-0x28, lg, "nc"}});
        // SysDUMP: quad-DUMP (always errSymbolName); the name slot is overwritten with the entry on success
        locals(0x160F62L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name_or_entry"}, {-0x18, H, "entry"},
            {-0x1C, Err, "err"}});
        // SysMAC: quad-MAC; -0x44/-0x48 are the pushed A4/A3 save slots below the frame (left alone)
        locals(0x161068L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, Ptr, "code_or_result"}, {-0x18, Err, "err"}});
        // SysRESET: quad-RESET, pops the value and exec stacks
        locals(0x1612AAL, new Object[][] {{-0x10, H, "valueArg"}, {-0x20, EI, "item"}});
        // SysLOCK / SysHIDE: set vfLocked / vfHidden on a named object, 1-byte boolean result
        for (long a : new long[] {0x161944L, 0x161A62L})
            locals(a, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name"}, {-0x18, H, "entry"},
                {-0x1C, H, "result"}, {-0x20, Vp, "v"}, {-0x24, Err, "err"}, {-0x26, by, "flag"}});
        // SysEX: quad-EX expunge
        locals(0x161B80L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name"}, {-0x18, H, "entry"},
            {-0x1C, H, "result"}, {-0x20, Vp, "v"}, {-0x24, Err, "err"}, {-0x26, by, "removed"}, {-0x2A, STH, "symtab"}});
        // SysCR: quad-CR via DisplayValue into a capture handle
        locals(0x161CFCL, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name"}, {-0x18, H, "result"},
            {-0x1C, H, "fn"}, {-0x20, Err, "err"}, {-0x28, lg, "savedOutputMode"}, {-0x2C, Hdl, "savedCapture"}});
        // SysVR: quad-VR, as SysCR plus the gPrintPortOrVRFlag save
        locals(0x161F62L, new Object[][] {{-0x10, H, "valueArg"}, {-0x14, H, "name"}, {-0x18, H, "result"},
            {-0x1C, H, "fn"}, {-0x20, Err, "err"}, {-0x28, lg, "savedOutputMode"}, {-0x2C, Grf, "savedVRFlag"},
            {-0x30, Hdl, "savedCapture"}});
        // NLCollectFromSymtab: quad-NL, append names of the requested classes (D0 result, D1 symbol entries, D2 classes)
        locals(0x162438L, new Object[][] {{-0x10, H, "classesArg"}, {-0x14, H, "symtabArg"}, {-0x18, H, "resultArg"},
            {-0x1C, ip, "classes"}, {-0x20, SEp, "sym"}, {-0x24, Err, "err"}, {-0x28, lg, "nClasses"}, {-0x2C, lg, "cls"},
            {-0x30, lg, "i"}, {-0x34, lg, "count"}, {-0x38, Hdl, "text"}, {-0x3C, H, "v"}});
        // QuadIO_Set / QuadPP_Set / QuadUnnamed1D_Set / QuadPW_Set: ObjToInteger result
        for (long a : new long[] {0x170010L, 0x170206L, 0x170748L, 0x1708E0L})
            locals(a, new Object[][] {{-0x18, Err, "err"}});
        // QuadTS_Get: SecondsToDate into a DateTimeRec, copied as 7 ints
        locals(0x1700B2L, new Object[][] {{-0x14, lg, "i"}, {-0x22, DTR, "dt"}});
        // QuadCT_Set: 1.0 for the upper-bound compare (bottom slot of the frame)
        locals(0x17012AL, new Object[][] {{-0x46, X, "oneX"}});
        // QuadLC_Get: walk the exec stack with PeekExec
        locals(0x1707CEL, new Object[][] {{-0x14, Err, "err"}, {-0x18, lg, "level"}, {-0x1C, lg, "code"},
            {-0x30, EI, "item"}});
        // QuadRL_Get: X2L of quadRL
        locals(0x170982L, new Object[][] {{-0x14, lg, "rl"}, {-0x1E, X, "rlX"}});
        // QuadRL_Set: L2X of the integer seed
        locals(0x1709CAL, new Object[][] {{-0x18, Err, "err"}, {-0x1C, lg, "seed"}, {-0x26, X, "seedX"}});
        // NewWorkspace: build a task and its system names (block locals below the frame at -0x60..-0x68 left alone)
        locals(0x2B0000L, new Object[][] {{-0x10, StrH, "str"}, {-0x2C, Err, "err"}, {-0x30, lg, "i"}, {-0x34, H, "v"}});
        // MenuOpenWorkspace: SFGetFile 'APLw'
        locals(0x2C0000L, new Object[][] {{-0x10, Pt, "where"}, {-0x5A, SFR, "reply"}, {-0x5E, Err, "err"},
            {-0x62, OST, "fileType"}});
        // WS_ReadRecord: read {id, size, data} with PBRead
        locals(0x2C005EL, new Object[][] {{-0x10, Hp, "hOutArg"}, {-0x14, Ptr, "idBufArg"}, {-0x18, PBP, "pbArg"},
            {-0x1C, lg, "size"}, {-0x1E, OSE, "osErr"}});
        // WS_ReadValueTree: one value and its children
        locals(0x2C0158L, new Object[][] {{-0x10, Hp, "hOutArg"}, {-0x14, PBP, "pbArg"}, {-0x16, sh, "err"},
            {-0x1A, Vp, "v_or_slot"}, {-0x1E, bp, "tok"}, {-0x22, lg, "count"}, {-0x26, Hdl, "savedName"},
            {-0x2A, Hdl, "newName"}});
        // LoadWorkspaceFile: GetFileInfo/Open/SetFPos/Read header/tree/Close, then restore quad state
        locals(0x2C0484L, new Object[][] {{-0x10, lg, "runLXArg"}, {-0x14, vp, "fileInfoArg"}, {-0x18, StrH, "str"},
            {-0x38, H, "v"}, {-0x3A, OSE, "err"}, {-0x8A, PBR, "pb"}, {-0xA4, hdr26, "header"}, {-0x1A8, ulg, "modDate"}});
        // DumpSymbolTable: print every entry's name
        locals(0x2D155EL, new Object[][] {{-0x10, STH, "tableArg"}, {-0x14, STp, "tbl"}, {-0x18, lg, "count"},
            {-0x1C, Err, "err"}, {-0x20, SEp, "entry"}, {-0x24, Vp, "v"}});
        // NBP_RegisterName: .MPP registerName; D0/D1 really go to interval/count, D2 is the NTE
        locals(0x2E0000L, new Object[][] {{-0x10, bp, "nteArg"}, {-0x14, lg, "countArg"}, {-0x18, lg, "intervalArg"},
            {-0x48, pb48, "pb"}});
        // NBP_RemoveName: .MPP removeName
        locals(0x2E0044L, new Object[][] {{-0x10, bp, "entityArg"}, {-0x40, pb48, "pb"}});
        // ATP_OpenSocket: .ATP openATPSkt
        locals(0x2E0076L, new Object[][] {{-0x10, bp, "socketOutArg"}, {-0x40, pb48, "pb"}});
        // ATP_CloseSocket: .ATP closeATPSkt
        locals(0x2E00C8L, new Object[][] {{-0x10, lg, "socketArg"}, {-0x40, pb48, "pb"}});
        // NetOpen: open .MPP/.ATP, register the NBP name (block locals below the frame at -0x44/-0x48/-0x70 left alone)
        locals(0x2E00FAL, new Object[][] {{-0x10, lg, "kind"}, {-0x14, Err, "err"}});
        println("done");
    }
}
