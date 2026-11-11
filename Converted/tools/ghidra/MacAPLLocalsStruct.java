// Name and type the stack locals of the conversion and structural primitives (ObjToInteger, ObjToByteBool,
// ParseNumericLiteral, deal, rotate, reverse, index, indexed assign, take, drop, grade, membership,
// compress, expand, index-of). Run after MacAPLPrims.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;
import java.util.Iterator;

public class MacAPLLocalsStruct extends GhidraScript {

    DataTypeManager dtm;

    DataType T(String name) {
        for (String c : new String[] {"/MacAPL", "/MacOS"}) {
            DataType t = dtm.getDataType(new CategoryPath(c), name);
            if (t != null) return t;
        }
        Iterator<DataType> it = dtm.getAllDataTypes();
        while (it.hasNext()) { DataType t = it.next(); if (t.getName().equals(name)) return t; }
        throw new RuntimeException("missing type " + name);
    }

    DataType P(DataType t) { return new PointerDataType(t, dtm); }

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

    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType H = T("APLValueHandle"), V = P(T("APLValue")), E = T("APLError"), X = T("extended80");
        DataType I = IntegerDataType.dataType, U = UnsignedIntegerDataType.dataType;
        DataType C = CharDataType.dataType, B = ByteDataType.dataType, S = ShortDataType.dataType;
        DataType VP = P(VoidDataType.dataType), BP = P(B), CP = P(C), IP = P(I);

        // ObjToInteger: *value -> tInt copy (float elements via rint/trunc test)
        locals(0x10039e, new Object[][] {
            {-0x4e, X, "x"}, {-0x76, X, "tmpX"},
            // below the link frame: the by-value RintX argument and the x + (1 - CT) FOADD temporary
            {-0x84, X, "rintArg"}, {-0x9e, X, "xPlusTol"}});

        // ObjToByteBool: *value -> tByteBool copy
        locals(0x100754, new Object[][] {
            {-0x4e, X, "x"}, {-0x84, X, "rintArg"}, {-0x9e, X, "xPlusTol"}});

        // ParseNumericLiteral: number-vector literal text -> int (or packed bool) / float value, pushed
        locals(0x101278, new Object[][] {
            {-0x14, BP, "text"}, {-0x10, I, "textLen"}, {-0x18, H, "result"}, {-0x1c, H, "intResult"},
            {-0x20, E, "err"}, {-0x24, I, "i"}, {-0x28, U, "count"}, {-0x2c, I, "tokenLen"},
            {-0x30, I, "intVal"}, {-0x3a, X, "x"}, {-0x58, new ArrayDataType(B, 30, 1), "buf"},
            {-0x5a, B, "ch"}, {-0x5e, BP, "cur"}, {-0x62, VP, "dst"}, {-0x66, BP, "end"},
            {-0x80, T("Decimal"), "dec"}, {-0x82, C, "validPrefix"}, {-0x84, S, "parseIndex"},
            {-0x86, C, "isFloat"}, {-0x88, C, "inBlank"}});

        // PrimDyadicDeal_Dead: A?B (unreachable)
        locals(0x110000, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig"}, {-0x1c, H, "rightOrig"},
            {-0x20, H, "result"}, {-0x24, E, "err"}, {-0x28, U, "count"}, {-0x2c, I, "range"},
            {-0x30, I, "io"}, {-0x34, I, "pick"}, {-0x38, IP, "dst"}, {-0x3c, IP, "scan"}, {-0x64, X, "rnd"}});

        // PrimDyadicRotate: A rotate B along the last axis
        locals(0x110326, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig"}, {-0x1c, H, "copy"},
            {-0x20, H, "unpacked"}, {-0x24, IP, "amounts"}, {-0x2c, VP, "row"}, {-0x30, VP, "tmp"},
            {-0x34, E, "err"}, {-0x38, I, "prod_or_elemSize"}, {-0x3c, I, "count"}, {-0x40, U, "leftCount"},
            {-0x44, I, "i_or_rowBytes"}, {-0x48, I, "rowLen"}, {-0x4c, I, "rows"}, {-0x50, U, "rank"},
            {-0x54, I, "shift"}, {-0x58, I, "leftStep"}, {-0x5c, I, "leftward"}, {-0x60, U, "origType"}});

        // PrimReverse and PrimReverseFirst: reverse along the last axis (same frame layout)
        for (long f : new long[] {0x110cb8L, 0x110f80L})
            locals(f, new Object[][] {
                {-0x10, H, "value"}, {-0x14, H, "orig"}, {-0x18, H, "unpacked"}, {-0x1c, E, "err"},
                {-0x20, U, "rows"}, {-0x24, I, "lastIndex"}, {-0x28, I, "i"}, {-0x2c, U, "rank"},
                {-0x30, I, "elemSize"}, {-0x34, U, "origType"}, {-0x3e, new ArrayDataType(B, 10, 1), "tmpElem"},
                {-0x42, VP, "row"}, {-0x46, VP, "lo"}, {-0x4a, VP, "hi"}});

        // PrimIndex: A[I] with one 20-byte descriptor per axis
        locals(0x150000, new Object[][] {
            {-0x10, H, "index"}, {-0x14, H, "array"}, {-0x18, H, "result"}, {-0x1c, H, "axisIndex"},
            {-0x20, H, "unpacked"}, {-0x24, V, "indexPtr"}, {-0x28, V, "arrayPtr"}, {-0x2c, V, "resultPtr"},
            {-0x30, VP, "item_or_dst"}, {-0x34, VP, "srcBase_or_shapeDst"}, {-0x38, VP, "src"},
            {-0x3c, E, "err"}, {-0x40, I, "elemSize"}, {-0x48, U, "indexType"}, {-0x4c, U, "axisCount"},
            {-0x50, U, "resultRank"}, {-0x54, I, "axis"}, {-0x58, I, "len_or_pos"}, {-0x5c, U, "resultCount"},
            {-0x60, I, "bound"}, {-0x64, U, "stride"}, {-0x68, I, "io"}, {-0x6c, U, "origType"},
            {-0x70, IP, "axes"}, {-0x74, IP, "ax"}});

        // AssignIndexed: N[I] <- V
        locals(0x150a56, new Object[][] {
            {-0x14, CP, "name"}, {-0x10, I, "nameLen"}, {-0x18, H, "index"}, {-0x1c, H, "var"},
            {-0x20, H, "result"}, {-0x24, H, "src"}, {-0x28, H, "axisIndex"}, {-0x2c, H, "srcOrig"},
            {-0x30, H, "varOrig"}, {-0x34, V, "indexPtr"}, {-0x38, V, "varPtr"}, {-0x3c, V, "resultPtr"},
            {-0x40, VP, "item_or_dst"}, {-0x44, VP, "varData_or_shapeDst"}, {-0x48, VP, "dst"},
            {-0x4c, VP, "srcData"}, {-0x50, E, "err"}, {-0x54, I, "elemSize"}, {-0x5c, U, "indexType"},
            {-0x60, U, "axisCount"}, {-0x64, U, "resultRank"}, {-0x68, I, "axis"}, {-0x6c, I, "len_or_pos"},
            {-0x70, I, "srcStep"}, {-0x74, U, "resultCount"}, {-0x78, I, "bound"}, {-0x7c, U, "stride"},
            {-0x80, I, "io"}, {-0x84, I, "isBits"}, {-0x88, U, "dstBit"}, {-0x8c, U, "resultBit"},
            {-0x90, U, "srcBit"}});

        // PrimDyadicTake: A take B
        locals(0x1c0000, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig"}, {-0x20, H, "result"},
            {-0x24, E, "err"}, {-0x28, U, "resultCount"}, {-0x30, U, "stride"}, {-0x34, U, "i"},
            {-0x38, I, "n_or_axis"}, {-0x3c, I, "len_or_offset"}, {-0x40, I, "leftCount"}, {-0x44, I, "elemSize"},
            {-0x48, I, "resultRank"}, {-0x4c, U, "rowBytes"}, {-0x50, I, "gap"}, {-0x54, I, "rows"},
            {-0x58, U, "rightRank"}, {-0x5c, I, "isBits"}, {-0x60, U, "dstBit"}, {-0x64, U, "srcBit"},
            {-0x68, VP, "src"}, {-0x6c, VP, "dst"}, {-0x70, IP, "counts"}, {-0x104, T("GrafPort"), "port"}});

        // PrimDyadicDrop: A drop B
        locals(0x1c072c, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig"}, {-0x20, H, "result"},
            {-0x24, E, "err"}, {-0x28, U, "resultCount"}, {-0x30, U, "stride_or_n"}, {-0x34, I, "j"},
            {-0x38, I, "n_or_axis"}, {-0x3c, I, "offset"}, {-0x40, I, "leftCount"}, {-0x44, I, "elemSize"},
            {-0x48, U, "rank"}, {-0x4c, I, "rowBytes"}, {-0x50, U, "skipBytes"}, {-0x54, I, "rows"},
            {-0x58, VP, "src"}, {-0x5c, VP, "dst"}, {-0x60, IP, "counts"}, {-0x64, U, "srcBit"},
            {-0x68, U, "dstBit"}});

        // PrimGradeDown and PrimGradeUp: bubble sort of an index vector (same frame layout)
        for (long f : new long[] {0x250000L, 0x250360L})
            locals(f, new Object[][] {
                {-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, BP, "data"}, {-0x1c, IP, "idx"},
                {-0x20, E, "err"}, {-0x24, I, "i_or_swaps"}, {-0x28, U, "count"}, {-0x2c, U, "elemType"},
                {-0x30, I, "tmp"}, {-0x34, I, "j"}, {-0x38, U, "outOfOrder"}});

        // PrimMembership: A epsilon B
        locals(0x260000, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "result"}, {-0x1c, VP, "leftData"},
            {-0x20, VP, "rightData"}, {-0x24, BP, "dst"}, {-0x28, E, "err"}, {-0x2c, I, "i_or_count"},
            {-0x30, I, "n"}, {-0x34, I, "rightCount"}, {-0x5c, X, "tmpX"}});

        // PrimCompress: A/B
        locals(0x270000, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig_or_unpacked"}, {-0x1c, H, "result"},
            {-0x20, H, "rightOrig"}, {-0x24, E, "err"}, {-0x28, I, "step_or_n"}, {-0x2c, I, "elemSize"},
            {-0x30, U, "rightRank"}, {-0x34, U, "count"}, {-0x38, U, "ones"}, {-0x3c, I, "i"}, {-0x40, I, "cycle"},
            {-0x44, I, "leftCount"}, {-0x48, U, "origType"}, {-0x4c, CP, "mask"}, {-0x50, VP, "src"},
            {-0x54, VP, "dst"}});

        // PrimExpand: A\B
        locals(0x2704ac, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "leftOrig"}, {-0x1c, H, "result"},
            {-0x20, E, "err"}, {-0x24, I, "step_or_n"}, {-0x28, I, "elemSize"}, {-0x2c, U, "rightRank"},
            {-0x30, U, "count"}, {-0x34, U, "ones_or_len"}, {-0x38, I, "i"}, {-0x3c, U, "cycle"},
            {-0x40, U, "leftCount"}, {-0x44, CP, "mask"}, {-0x48, VP, "src"}, {-0x4c, VP, "dst"},
            {-0x58, X, "zeroX"}, {-0x5c, U, "fill"}});

        // PrimIndexOf: A iota B
        locals(0x290000, new Object[][] {
            {-0x10, H, "left"}, {-0x14, H, "right"}, {-0x18, H, "result"}, {-0x1c, E, "err"},
            {-0x20, I, "i"}, {-0x24, I, "leftCount"}, {-0x28, U, "count"}, {-0x2c, U, "rank_or_io"},
            {-0x30, IP, "dst"}, {-0x34, VP, "rightData"}, {-0x38, VP, "leftData"}, {-0x60, X, "tmpX"}});

        println("MacAPLLocalsStruct done");
    }
}
