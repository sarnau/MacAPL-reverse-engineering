// Typed views of a value's data, applied to the system-variable hooks in CODE 23:
//   APLScalar  (rank 0): header, then the element at +$10   -> (*h)->v.i / .x / .c
//   APLVector  (rank 1): header, length at +$10, elements +$14 -> (*h)->len, (*h)->data.i[k]
// Each hook's value parameter and its handle copies (the D0 spill at -$10, the
// conversion copy at -$14) get the view matching the variable's declared shape.
// QuadCLIPBOARD_Get gets APLClipboardValue (picture bit matrix | char vector) and its globals/locals.
// Run after MacAPLSysNames (hook names).
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLValueViews extends GhidraScript {
    static final CategoryPath APL = new CategoryPath("/MacAPL");
    DataTypeManager dtm;
    DataType add(DataType t) { return dtm.addDataType(t, DataTypeConflictHandler.REPLACE_HANDLER); }
    DataType ptr(DataType t) { return new PointerDataType(t, dtm); }

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType APLValue = dtm.getDataType(APL, "APLValue"), APLError = dtm.getDataType(APL, "APLError");
        DataType X = dtm.getDataType(new CategoryPath("/MacOS"), "extended80");
        DataType Handle = dtm.getDataType(new CategoryPath("/MacOS"), "Handle");
        DataType lg = IntegerDataType.dataType, sh = ShortDataType.dataType, uc = UnsignedCharDataType.dataType;

        UnionDataType sv = new UnionDataType(APL, "APLScalarData", dtm);
        sv.add(lg, "i", "tInt"); sv.add(X, "x", "tFloat"); sv.add(uc, "c", "tChar / tByteBool");
        DataType ScalarData = add(sv);
        StructureDataType s = new StructureDataType(APL, "APLScalar", 0, dtm);
        s.setDescription("Rank-0 value: header, then the element at +$10");
        s.add(APLValue, "hdr", null); s.add(ScalarData, "v", "the element");
        DataType Scalar = add(s);
        DataType ScalarH = add(new TypedefDataType(APL, "APLScalarHandle", ptr(ptr(Scalar)), dtm));

        UnionDataType vd = new UnionDataType(APL, "APLVectorData", dtm);
        vd.add(new ArrayDataType(lg, 16, 4), "i", "tInt elements");
        vd.add(new ArrayDataType(sh, 32, 2), "s", "low/high words of tInt elements");
        vd.add(new ArrayDataType(uc, 64, 1), "c", "tChar / tByteBool elements");
        vd.add(new ArrayDataType(X, 6, 10), "x", "tFloat elements");
        vd.add(new ArrayDataType(Handle, 16, 4), "h", "tNested element handles");
        DataType VecData = add(vd);
        StructureDataType v = new StructureDataType(APL, "APLVector", 0, dtm);
        v.setDescription("Rank-1 value: header, length at +$10, elements from +$14 (arrays declared with a fixed size)");
        v.add(APLValue, "hdr", null); v.add(lg, "len", "shape[0]"); v.add(VecData, "data", "elements");
        DataType Vector = add(v);
        DataType VectorH = add(new TypedefDataType(APL, "APLVectorHandle", ptr(ptr(Vector)), dtm));

        // hook, parameter view, {stack offset, type, name}...
        Object[][] hooks = {
            {"QuadIO_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "orig"}, {-0x14, ScalarH, "conv"}}},
            {"QuadPP_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "orig"}, {-0x14, ScalarH, "conv"}}},
            {"QuadPW_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "orig"}, {-0x14, ScalarH, "conv"}}},
            {"QuadUnnamed1D_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "orig"}, {-0x14, ScalarH, "conv"}}},
            {"QuadRL_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "orig"}, {-0x14, ScalarH, "conv"}}},
            {"QuadRL_Get", ScalarH, new Object[][] {{-0x10, ScalarH, "valueArg"}}},
            {"QuadCT_Set", ScalarH, new Object[][] {{-0x10, ScalarH, "valueArg"}, {-0x14, ptr(Scalar), "valuePtr"}, {-0x1E, X, "ct"}}},
            {"QuadUL_Get", ScalarH, new Object[][] {}},
            {"QuadWA_Get", ScalarH, new Object[][] {}},
            {"QuadTS_Get", VectorH, new Object[][] {{-0x10, VectorH, "valueArg"}}},
            {"QuadSI_Get", VectorH, new Object[][] {{-0x10, VectorH, "valueArg"}}},
            {"QuadLC_Get", VectorH, new Object[][] {{-0x10, VectorH, "valueArg"}}},
            {"QuadQuad_Get", VectorH, new Object[][] {}},
            {"QuadQuoteQuad_Get", VectorH, new Object[][] {}},
            {"QuadQuoteQuad_Set", VectorH, new Object[][] {{-0x10, VectorH, "valueArg"}}},
            {"QuadVERSION_Get", VectorH, new Object[][] {}},
            {"QuadPICT_Set", VectorH, new Object[][] {{-0x10, VectorH, "conv"}}}};
        int n = 0;
        for (Object[] h : hooks) {
            List<Function> fs = getGlobalFunctions((String) h[0]);
            if (fs.isEmpty()) { println("missing " + h[0]); continue; }
            Function f = fs.get(0);
            f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
                List.of(new ParameterImpl("value", (DataType) h[1], currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            StackFrame fr = f.getStackFrame();
            for (Object[] l : (Object[][]) h[2]) {
                int off = (Integer) l[0]; DataType t = (DataType) l[1];
                for (Variable old : fr.getStackVariables()) {
                    int o = old.getStackOffset();
                    if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
                }
                Variable x = fr.getVariableContaining(off);
                if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
                else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
            }
            n++;
        }
        // ---- quad-CLIPBOARD: the value is either a char vector (text) or a picture bit matrix
        StructureDataType bm = new StructureDataType(APL, "APLBitMatrix", 0, dtm);
        bm.setDescription("Rank-2 tBits / tPictureBits value: header, rows, cols, a QuickDraw BitMap, then the bits ($26-byte prefix)");
        bm.add(APLValue, "hdr", null); bm.add(lg, "rows", "shape[0]"); bm.add(lg, "cols", "shape[1]");
        bm.add(dtm.getDataType(new CategoryPath("/MacOS"), "BitMap"), "map", "baseAddr = &bits (re-set while locked), rowBytes = ((cols+15)/16)*2, bounds = 0,0,rows,cols");
        bm.add(new ArrayDataType(uc, 2, 1), "bits", "first bytes of the bit image");
        DataType BitMatrix = add(bm);
        DataType BitMatrixH = add(new TypedefDataType(APL, "APLBitMatrixHandle", ptr(ptr(BitMatrix)), dtm));
        UnionDataType cv = new UnionDataType(APL, "APLClipboardValue", dtm);
        cv.setDescription("The quad-CLIPBOARD value: a picture bit matrix or a char vector");
        StructureDataType pv = new StructureDataType(APL, "APLPictValue", 0, dtm);
        pv.setDescription("tPict value: rank 2 (picture frame height, width), data = the PicHandle");
        pv.add(APLValue, "hdr", null); pv.add(lg, "rows", null); pv.add(lg, "cols", null);
        pv.add(dtm.getDataType(new CategoryPath("/MacOS"), "PicHandle"), "pic", "the QuickDraw picture");
        DataType PictV = add(pv);
        cv.add(BitMatrix, "pict", "tPictureBits / tBits rank 2"); cv.add(Vector, "text", "tChar rank 1");
        cv.add(PictV, "picture", "tPict");
        DataType ClipV = add(cv);
        DataType ClipH = add(new TypedefDataType(APL, "APLClipboardValueHandle", ptr(ptr(ClipV)), dtm));

        EnumDataType cs = new EnumDataType(APL, "ClipboardState", 2, dtm);
        cs.setDescription("gClipboardState: what the desk scrap holds, as last seen");
        cs.add("csUnknown", 0, "not examined since the scrap may have changed");
        cs.add("csText", 1, "no PICT: text was imported with TEFromScrap");
        cs.add("csPicture", 2, "a PICT is in gPrivScrap");
        DataType ClipState = add(cs);
        Object[][] g = {{0x7FEE2AL, ClipState, "gClipboardState"},
                        {0x7FEE26L, dtm.getDataType(new CategoryPath("/MacOS"), "PicHandle"), "gPrivScrap"}};
        for (Object[] x : g) {
            ghidra.program.model.address.Address a = toAddr((Long) x[0]); DataType t = (DataType) x[1];
            currentProgram.getListing().clearCodeUnits(a, a.add(t.getLength() - 1), false);
            createData(a, t);
            currentProgram.getSymbolTable().createLabel(a, (String) x[2], SourceType.USER_DEFINED).setPrimary();
        }
        currentProgram.getListing().setComment(toAddr(0x7FEE26L), CodeUnit.EOL_COMMENT, "clipboard PICT read with GetScrap('PICT')");
        currentProgram.getListing().setComment(toAddr(0x7FEDCCL), CodeUnit.EOL_COMMENT, "also the picture width (cols) in QuadCLIPBOARD_Get");

        Function cg = getGlobalFunctions("QuadCLIPBOARD_Get").get(0);
        cg.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("value", ClipH, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        cg.setComment("read quad-CLIPBOARD: a PICT on the desk scrap is drawn into a rank-2 tPictureBits value of the "
            + "picture frame's size; otherwise the TextEdit scrap is copied into a char vector. The result is cached in gClipboardState.");
        StackFrame fr = cg.getStackFrame();
        DataType GrafPort = dtm.getDataType(new CategoryPath("/MacOS"), "GrafPort");
        Object[][] cl = {{-0x10, ClipH, "valueArg"}, {-0x18, lg, "rows"}, {-0x1C, lg, "rowBytes"},
                         {-0x20, ptr(dtm.getDataType(new CategoryPath("/MacOS"), "BitMap")), "map"}, {-0x8C, GrafPort, "offPort"}};
        for (Object[] l : cl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : fr.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) fr.clearVariable(o);
            }
            Variable x = fr.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else fr.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        // QuadCLIPBOARD_Set: value spill at -0x10 is converted in place (ObjToPackedBool), the original at -0x14
        Function cset = getGlobalFunctions("QuadCLIPBOARD_Set").get(0);
        cset.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("value", ClipH, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        cset.setComment("assign quad-CLIPBOARD: text -> TextEdit scrap; tPict -> copied into gPrivScrap; rank-2 bits "
            + "(int/float/byte booleans converted) -> recorded as a picture with OpenPicture/CopyBits. Then the variable is emptied. "
            + "BUGS: the text case falls through into errDomain (missing break at $170FDC); after a conversion the converted copy "
            + "is disposed and then used again by the tail ($170F0E -> $17101C).");
        StackFrame sf = cset.getStackFrame();
        Object[][] sl = {{-0x10, ClipH, "cur"}, {-0x14, ClipH, "original"}, {-0x18, ptr(dtm.getDataType(new CategoryPath("/MacOS"), "BitMap")), "bitsOrLen"},
                         {-0x1C, APLError, "err"}, {-0x88, GrafPort, "offPort"}};
        for (Object[] l : sl) {
            int off = (Integer) l[0]; DataType t = (DataType) l[1];
            for (Variable old : sf.getStackVariables()) {
                int o = old.getStackOffset();
                if (o != off && o < off + t.getLength() && off < o + old.getLength()) sf.clearVariable(o);
            }
            Variable x = sf.getVariableContaining(off);
            if (x != null && x.getStackOffset() == off) { x.setDataType(t, SourceType.USER_DEFINED); x.setName((String) l[2], SourceType.USER_DEFINED); }
            else sf.createVariable((String) l[2], off, t, SourceType.USER_DEFINED);
        }
        println("APLScalar / APLVector views applied to " + n + " hooks; quad-CLIPBOARD types applied");
    }
}
