// Corrections found while reconstructing the C source (Reconstructed/notes/): parameter and return
// types of 31 functions, CircleFunctionEval's stack arguments, the destination step of
// ScalarKernelArgs, the swapped zoom fields of TaskRecord/EditRecord and a ScalarKernel function type.
// Idempotent. Run after MacAPLOpenQuestions.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.util.*;

public class MacAPLReconFixes extends GhidraScript {
    DataTypeManager dtm;

    DataType t(String name) {
        for (String cat : new String[] {"/MacAPL", "/MacOS", "/"}) {
            DataType d = dtm.getDataType(new CategoryPath(cat), name);
            if (d != null) return d;
        }
        List<DataType> l = new ArrayList<>();
        dtm.findDataTypes(name, l);
        if (l.isEmpty()) throw new RuntimeException("no type " + name);
        return l.get(0);
    }

    DataType ptr(DataType d) { return new PointerDataType(d, dtm); }

    void sig(String fn, Object ret, Object... params) throws Exception {
        Function f = getGlobalFunctions(fn).get(0);
        List<ParameterImpl> ps = new ArrayList<>();
        for (int i = 0; i < params.length; i += 2)
            ps.add(new ParameterImpl((String) params[i], (DataType) params[i + 1], currentProgram));
        DataType rt = ret == null ? f.getReturnType() : (DataType) ret;
        // a parameter name that a local already uses gets the suffix "Arg" (or "In")
        Set<String> locals = new HashSet<>();
        for (Variable v : f.getLocalVariables()) locals.add(v.getName());
        for (int i = 0; i < ps.size(); i++)
            if (locals.contains(ps.get(i).getName())) {
                String n = ps.get(i).getName() + "Arg";
                if (locals.contains(n)) n = ps.get(i).getName() + "In";
                ps.set(i, new ParameterImpl(n, ps.get(i).getDataType(), currentProgram));
            }
        f.updateFunction("__consulair", new ReturnParameterImpl(rt, currentProgram), ps,
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
    }

    void setFieldName(String struct, int offset, String name) throws Exception {
        Structure s = (Structure) t(struct);
        DataTypeComponent c = s.getComponentAt(offset);
        if (c != null && c.getOffset() == offset && !name.equals(c.getFieldName()))
            c.setFieldName(name);
    }

    void renameField(String struct, String from, String to) {
        Structure s = (Structure) t(struct);
        for (DataTypeComponent c : s.getDefinedComponents())
            if (from.equals(c.getFieldName())) {
                try { c.setFieldName(to); } catch (Exception e) { throw new RuntimeException(e); }
            }
    }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType lg = IntegerDataType.dataType, sh = ShortDataType.dataType, vd = VoidDataType.dataType;
        DataType H = t("APLValueHandle"), STH = t("SymbolTableHandle"), err = t("APLError");
        DataType te = t("TEHandle"), win = t("WindowPtr"), ctl = t("ControlHandle"), dlg = t("DialogPtr");
        DataType evp = ptr(t("EventRecord")), shp = ptr(sh), lst = t("ListHandle");
        DataType pb = ptr(t("ParamBlockRec")), hp = ptr(t("Handle")), sfr = ptr(t("SFReply"));
        DataType ucp = ptr(UnsignedCharDataType.dataType), cp = ptr(CharDataType.dataType);

        sig("DefineName", null, "table", STH, "value", H, "tableOut", ptr(STH), "indexOut", ptr(lg));
        sig("RemoveName", null, "table", STH, "value", H, "unused", lg);
        sig("DrawFnLineNumbers", null, "te", te);
        sig("PlaceVScrollBar", null, "window", win, "control", ctl);
        sig("PlaceHScrollBar", null, "window", win, "control", ctl);
        sig("ResizeTE", null, "window", win, "te", te);
        sig("NewWindowTE", null, "window", win);
        sig("PrintBuffer", null, "buf", cp, "offset", lg, "count", lg);
        sig("PrintPicture", null, "value", H);
        for (String f : new String[] {"ListDialogFilter", "EditObjectDlgFilter", "CopyObjectsDlgFilter", "ObjectListDlgFilter"})
            sig(f, null, "dialog", dlg, "event", evp, "itemHit", shp);
        sig("FillObjectList", null, "list", lst, "kind", lg);
        sig("WS_ReadRecord", null, "pb", pb, "idBuf", ucp, "hOut", hp);
        sig("WS_ReadValueTree", null, "pb", pb, "slot", hp);
        sig("LoadWorkspaceFile", null, "reply", sfr, "runLX", lg);
        sig("NLCollectFromSymtab", err, "result", H, "table", STH, "classes", H);
        sig("BitmapFlipVertical", null, "value", H);
        sig("ReferenceFindKey", lg, "key", UnsignedIntegerDataType.dataType);
        for (String f : new String[] {"EditUndo", "EditPaste"}) sig(f, err);
        for (String f : new String[] {"PrintEnd", "PrintStartPage", "PrintEndPage", "PrintNewLine"}) sig(f, sh);

        // ScalarKernel: the type of the 21 kernels; SelectScalarKernel returns one through kernelOut
        FunctionDefinitionDataType kd = new FunctionDefinitionDataType(new CategoryPath("/MacAPL"), "ScalarKernel", dtm);
        kd.setReturnType(err);
        kd.setArguments(new ParameterDefinition[] {new ParameterDefinitionImpl("args", ptr(t("ScalarKernelArgs")), null)});
        DataType kp = ptr(dtm.addDataType(kd, DataTypeConflictHandler.REPLACE_HANDLER));
        Function sk = getGlobalFunctions("SelectScalarKernel").get(0);
        sig("SelectScalarKernel", null, "args", ptr(t("ScalarKernelArgs")), "kernelOut", ptr(kp),
            "elemSizeOut", ptr(lg), sk.getParameter(3).getName(), sk.getParameter(3).getDataType());

        // CircleFunctionEval(result, selector, x): three stack arguments (x by value, 10 bytes)
        Function cf = getGlobalFunctions("CircleFunctionEval").get(0);
        DataType x80 = t("extended80");
        List<ParameterImpl> cps = List.of(
            new ParameterImpl("result", ptr(x80), new ghidra.program.model.listing.VariableStorage(currentProgram, 4, 4), currentProgram),
            new ParameterImpl("selector", lg, new ghidra.program.model.listing.VariableStorage(currentProgram, 8, 4), currentProgram),
            new ParameterImpl("x", x80, new ghidra.program.model.listing.VariableStorage(currentProgram, 12, 10), currentProgram));
        cf.updateFunction("__consulair",
            new ReturnParameterImpl(err, new ghidra.program.model.listing.VariableStorage(currentProgram, currentProgram.getRegister("D0")), currentProgram),
            cps, Function.FunctionUpdateType.CUSTOM_STORAGE, true, SourceType.USER_DEFINED);

        renameField("ScalarKernelArgs", "unknown0C", "dstStep");
        // The saved zoom size: SizeWindow(w, width, height) gets the first long as the width
        // (CODE 4 $40914, $40BA8). Set by offset, so that running this script again changes nothing.
        setFieldName("TaskRecord", 0x122, "zoomWidth");
        setFieldName("TaskRecord", 0x126, "zoomHeight");
        setFieldName("EditRecord", 0xBC, "zoomWidth");
        setFieldName("EditRecord", 0xC0, "zoomHeight");
        // APLFunction.locals is the function's symbol table (DefineName/LookupName use it as one)
        Structure af = (Structure) t("APLFunction");
        for (DataTypeComponent c : af.getDefinedComponents())
            if ("locals".equals(c.getFieldName()) && !c.getDataType().getName().equals("SymbolTableHandle"))
                af.replaceAtOffset(c.getOffset(), STH, 4, "locals", c.getComment());
        // Pascal glue stubs whose function starts were wrong or missing: each pops the return
        // address, moves the stacked arguments into D0-D2 and calls the C routine
        Object[][] glue = {
            {0x132DCL, 0x132DAL, "ScrollStepActionGlue", "TrackControl action glue for the SI window's Speed slider (DoMouseDown): pops (control, part) into D0/D1 and calls ScrollStepAction"},
            {0xE1D10L, 0xE1D0AL, "ObjectListDlgFilterGlue", "ModalDialog filter glue (ObjectListCommand): pops (dialog, event, itemHit) into D0-D2, calls ObjectListDlgFilter, stores its D0 as the Pascal result"},
            {0L, 0xE154CL, "CopyObjectsDlgFilterGlue", "ModalDialog filter glue (CmdCopyObjects): pops (dialog, event, itemHit) into D0-D2, calls CopyObjectsDlgFilter, stores its D0 as the Pascal result"}};
        for (Object[] g : glue) {
            long wrong = (Long) g[0], right = (Long) g[1];
            if (wrong != 0) {
                Function w = getFunctionAt(toAddr(wrong));
                if (w != null) removeFunction(w);
            }
            Function f = getFunctionAt(toAddr(right));
            if (f == null) {
                disassemble(toAddr(right));
                f = createFunction(toAddr(right), (String) g[2]);
            }
            f.setName((String) g[2], SourceType.USER_DEFINED);
            f.setComment((String) g[3]);
        }
        getFunctionAt(toAddr(0x131CEL)).setComment("TrackControl action: inUpButton -1, inDownButton +1, inPageUp -10, inPageDown +10, "
            + "clamped to min/max. Reached through ScrollStepActionGlue ($132DA), the action procedure DoMouseDown passes "
            + "to TrackControl for the SI window's Speed slider");
        println("reconstruction fixes applied");
    }
}
