// Name and type the remaining stack locals of the value stack, dispatch, conversions and primitives. Run after MacAPLBugComments.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLLocals2Values extends GhidraScript {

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

    DataTypeManager dtm;
    DataType ty(String cat, String name) throws Exception {
        DataType t = dtm.getDataType(new CategoryPath(cat), name);
        if (t == null) throw new Exception(cat + "/" + name + " not found");
        return t;
    }
    DataType ptr(DataType t) { return new PointerDataType(t, 4, dtm); }

    @Override
    public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        DataType i4 = IntegerDataType.dataType;
        DataType u4 = UnsignedIntegerDataType.dataType;
        DataType i2 = ShortDataType.dataType;
        DataType ch = CharDataType.dataType;
        DataType vh = ty("/MacAPL", "APLValueHandle");
        DataType val = ty("/MacAPL", "APLValue");
        DataType err = ty("/MacAPL", "APLError");
        DataType tokCode = ty("/MacAPL", "TokenCode");
        DataType tokByte = ty("/MacAPL", "TokenByte");
        DataType execItem = ty("/MacAPL", "ExecItem");
        DataType ska = ty("/MacAPL", "ScalarKernelArgs");
        DataType ext = ty("/MacOS", "extended80");
        DataType bitmap = ty("/MacOS", "BitMap");
        DataType hnd = ty("/MacOS", "Handle");
        DataType p = ty("/MacOS", "Ptr");
        DataType valP = ptr(val), vhP = ptr(vh), extP = ptr(ext), chP = ptr(ch), i4P = ptr(i4);
        DataType bitmapP = ptr(bitmap);

        // GetBit @0x5101c: no frame locals (-0x38..-0x46 are pushed BitTst args / movem saves) - skipped
        // ObjToPackedBool @0x101c70: already fully named - skipped

        // PutChar: D0 copy of the token (PtrAndHand takes its low byte), the task's output buffer
        locals(0x501e0, new Object[][] { { -0x10, tokCode, "tokenArg" }, { -0x14, hnd, "outBuf" } });
        // PopAndDispose: popped value, PopValue/DisposeIfTemp error
        locals(0x51422, new Object[][] { { -0x14, vh, "value" }, { -0x10, err, "err" } });
        // SelectScalarKernel: movem copies of D0-D3 (prim is D3's low byte), operand types with tPictureBits folded to tBits
        locals(0x80000, new Object[][] { { -0x1c, ptr(ska), "argsArg" }, { -0x18, ptr(ptr(VoidDataType.dataType)), "kernelOutArg" },
            { -0x14, i4P, "elemSizeOutArg" }, { -0xd, tokByte, "primArg" }, { -0x20, i4, "leftType" }, { -0x24, i4, "rightType" } });
        // CallMonadicOperator: reduce/scan result
        locals(0x80b4c, new Object[][] { { -0x10, err, "err" } });
        // CallProduct: outer/inner product result
        locals(0x80ba2, new Object[][] { { -0x10, err, "err" } });
        // ObjDeepCopy: arg copy, original/copy handle, new copy (then each nested element), its master pointer, element loop
        locals(0x100000, new Object[][] { { -0x10, vhP, "valueArg" }, { -0x14, vh, "h" }, { -0x18, vh, "copy_or_elem" },
            { -0x1c, valP, "obj" }, { -0x20, err, "err" }, { -0x28, i4, "count" }, { -0x2c, vhP, "elemPtr" } });
        // ObjToFloatInPlace: arg copy, conversion result
        locals(0x1006bc, new Object[][] { { -0x10, vhP, "valueArg" }, { -0x14, err, "err" } });
        // ByteBoolToIntInPlace: backward byte -> long widening
        locals(0x10174a, new Object[][] { { -0x10, hnd, "hArg" }, { -0x14, i4, "count" }, { -0x18, i4, "newSize" },
            { -0x1c, chP, "src" }, { -0x20, i4P, "dst" }, { -0x24, valP, "obj" } });
        // ByteBoolToFloatInPlace: backward byte -> extended (C2X)
        locals(0x10182a, new Object[][] { { -0x10, vh, "valueArg" }, { -0x14, i4, "count" }, { -0x18, i4, "newSize" },
            { -0x1c, chP, "src" }, { -0x20, extP, "dst" }, { -0x24, valP, "obj" } });
        // IntToFloatInPlace: backward long -> extended (L2X)
        locals(0x10191a, new Object[][] { { -0x10, vh, "valueArg" }, { -0x14, i4, "count" }, { -0x18, i4, "newSize" },
            { -0x1c, i4P, "src" }, { -0x20, extP, "dst" }, { -0x24, valP, "obj" } });
        // TextToCharMatrix: line count/width scan, then backward pad-copy of each line
        locals(0x101a10, new Object[][] { { -0x10, vh, "valueArg" }, { -0x14, i4, "count" }, { -0x18, i4, "rows" },
            { -0x1c, i4, "lineLen" }, { -0x20, i4, "width" }, { -0x24, i4, "i" }, { -0x28, chP, "src" },
            { -0x2c, chP, "dst" }, { -0x30, chP, "dataStart" } });
        // PackedBoolToIntInPlace: header copy + first 2 data bytes saved on the stack, backward GetBit -> long
        locals(0x102088, new Object[][] { { -0x10, hnd, "hArg" }, { -0x14, i4, "count_or_i" }, { -0x18, i4, "newSize" },
            { -0x1c, i4P, "dst" }, { -0x20, p, "bitsHdr" }, { -0x22, new ArrayDataType(ch, 2, 1), "headBits" },
            { -0x30, bitmap, "bitsCopy" } });
        // PackedBoolToFloatInPlace: same, GetBit -> extended (L2X)
        locals(0x1021b6, new Object[][] { { -0x10, hnd, "hArg" }, { -0x14, i4, "count_or_i" }, { -0x18, i4, "newSize" },
            { -0x1c, extP, "dst" }, { -0x20, p, "bitsHdr" }, { -0x22, new ArrayDataType(ch, 2, 1), "headBits" },
            { -0x30, bitmap, "bitsCopy" } });
        // PrimDyadicRotateFirst: A (depth 0)
        locals(0x11083e, new Object[][] { { -0x10, vh, "a" }, { -0x14, err, "err" } });
        // PrimMonadicFormat: capture handle, saved outputMode/captureHandle
        locals(0x110880, new Object[][] { { -0x14, vh, "text" }, { -0x18, err, "err" }, { -0x1c, i4, "savedOutputMode" },
            { -0x20, hnd, "savedCapture" } });
        // PrimMonadicIota: B, its integer copy then the result, fill pointer, count, next value from quadIO
        locals(0x11098e, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "bInt_or_result" }, { -0x18, i4P, "dst" },
            { -0x1c, u4, "n" }, { -0x20, i4, "v" }, { -0x24, err, "err" } });
        // PrimRavel: B, result, master pointers, count (later rowBytes), B's type, result bitmap header
        locals(0x110ae4, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "bOrig_or_result" }, { -0x18, valP, "srcObj" },
            { -0x1c, valP, "dstObj" }, { -0x20, err, "err" }, { -0x22, i2, "w16" }, { -0x24, i4, "count_or_rowBytes" },
            { -0x28, i4, "srcType" }, { -0x2c, bitmapP, "bmHdr" } });
        // BitmapFlipVertical: deep-copied value (D0 slot), original, row swap pointers
        locals(0x11127c, new Object[][] { { -0x10, vh, "value" }, { -0x14, vh, "orig" }, { -0x18, valP, "obj" },
            { -0x1c, err, "err" }, { -0x20, i4, "rowBytes" }, { -0x24, i4, "rows_or_half" }, { -0x28, p, "rowBuf" },
            { -0x2c, p, "topRow" }, { -0x30, p, "bottomRow" } });
        // PrimExecute: B (tokenized), error, the ecExecute item pushed
        locals(0x1113c6, new Object[][] { { -0x10, vh, "b" }, { -0x14, err, "err" }, { -0x20, execItem, "item" } });
        // PrimMonadicTranspose: B, result, unpacked result, element copy loop over (row, col)
        locals(0x1114f8, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "result" }, { -0x18, vh, "unpackedResult" },
            { -0x1c, p, "src" }, { -0x20, p, "dstCur" }, { -0x24, p, "dstBase" }, { -0x28, err, "err" },
            { -0x2c, i4, "rankB" }, { -0x30, i4, "count" }, { -0x34, i4, "elemSize" }, { -0x38, i4, "srcCols" },
            { -0x3c, i4, "col" }, { -0x40, i4, "srcRows" }, { -0x44, i4, "row" }, { -0x48, i4, "origType" } });
        // PrimDyadicTranspose: A (depth 0), its pre-ObjToInteger handle, B (depth 1), length of A, quadIO
        locals(0x111848, new Object[][] { { -0x10, vh, "a" }, { -0x14, vh, "aOrig" }, { -0x18, vh, "b" },
            { -0x1c, err, "err" }, { -0x20, i4, "n" }, { -0x24, i4, "io" } });
        // PrimToPicture: B, unused copy of B, error
        locals(0x1119e8, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "bOrig" }, { -0x18, err, "err" } });
        // IntFactorial: D0 copy (counts down), running product
        locals(0x120000, new Object[][] { { -0x10, i4, "n" }, { -0x14, i4, "product" } });
        // MonMagnitude: B, result, element loop (extended slots below the frame are pushed AbsX args)
        locals(0x130000, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "result" }, { -0x18, err, "err" },
            { -0x1c, i4, "count_or_i" }, { -0x20, i4, "elem" }, { -0x24, i4, "rankB" }, { -0x28, extP, "src" },
            { -0x2c, extP, "dst" } });
        // MonConjugateIdentity: B, unused copy of B, error
        locals(0x131050, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "bOrig" }, { -0x18, err, "err" } });
        // BuildIndexList_Dead: L (depth 0), R (depth 1), result, R's master pointer and data
        locals(0x151882, new Object[][] { { -0x10, vh, "left" }, { -0x14, vh, "right" }, { -0x18, vh, "result" },
            { -0x1c, valP, "obj" }, { -0x20, vhP, "elems" }, { -0x24, err, "err" }, { -0x28, i4, "count" } });
        // PrimBranch: error, target line number, popped B
        locals(0x151a24, new Object[][] { { -0x10, err, "err" }, { -0x14, i4, "lineNo" }, { -0x18, vh, "target" } });
        // NakedBranchUnwind: error
        locals(0x151bda, new Object[][] { { -0x10, err, "err" } });
        // CircleFunctionEval: extended temporaries (2^-33 threshold, work values, PC-relative constant);
        // stack params +4 result ptr, +8 selector, +0xc x; slots below -0x48 are pushed SANE args
        locals(0x1d0800, new Object[][] { { -0x16, ext, "tiny" }, { -0x20, ext, "t" }, { -0x34, ext, "k" },
            { -0x3e, ext, "u" }, { -0x48, ext, "acc" } });
        // PrimShape: B, result, master pointers, B's rank, loop index
        locals(0x2a0472, new Object[][] { { -0x10, vh, "b" }, { -0x14, vh, "result" }, { -0x18, valP, "srcObj" },
            { -0x1c, valP, "dstObj" }, { -0x20, err, "err" }, { -0x24, i4, "nAxes" }, { -0x28, i4, "i" } });
        println("MacAPLLocals2Values done");
    }
}
