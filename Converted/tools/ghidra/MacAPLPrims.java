// Primitive functions analysed one by one (CODE 42 ...). Run after MacAPLAssign.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class MacAPLPrims extends GhidraScript {
    DataTypeManager dtm; CategoryPath APL = new CategoryPath("/MacAPL");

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
        DataType H = dtm.getDataType(APL, "APLValueHandle"), lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType;
        DataType vp = new PointerDataType(VoidDataType.dataType, dtm), ip = new PointerDataType(lg, dtm);

        // PrimReshape: S rho R  (S = depth 0, R = depth 1)
        Function rs = getFunctionAt(toAddr(0x2A0000L));
        rs.setComment("S rho R (S = top of the value stack, R below). R tBits/tPictureBits -> ObjToByteBool first (stack rearranged).\n"
            + " S rank <= 1 (errRank); tInt (negative -> errDomain), tByteBool, tBits or tPictureBits; tFloat -> errNotInThisVersion\n"
            + " (even 2.0); other types errDomain. Result: NewValue(R's type, rank = (byte)count(S), 0), shape copied from S,\n"
            + " total = product (LMULU; only a negative result -> errDomain), SetValueCount(total). Fill: n = min(total, count(R));\n"
            + " while total > 0 { BlockMove(n * elemSize); total -= n } - the last pass copies a full n (overrun) and n = 0 never\n"
            + " ends. A shallow copy (nested elements repeated and shared with R). R byte-bool or bits -> ObjToPackedBool;\n"
            + " picture bits of rank 2 -> ObjToPictureBitmap. Pops S and R (PopAndDispose), pushes the result.");
        locals(0x2A0000L, new Object[][] {{-0x10, H, "shape"}, {-0x14, H, "data"}, {-0x18, H, "result"},
            {-0x2C, vp, "shapeCursor"}, {-0x28, vp, "dst"}, {-0x3C, ulg, "i_or_chunkBytes"}, {-0x40, ulg, "total"}, {-0x44, ulg, "n"}});
        // ObjToPackedBool (CODE 16 $101C70)
        CategoryPath MAC = new CategoryPath("/MacOS");
        DataType BM = dtm.getDataType(MAC, "BitMap"), GP = dtm.getDataType(MAC, "GrafPort"), X = dtm.getDataType(MAC, "extended80");
        DataType APLError = dtm.getDataType(APL, "APLError"), V = dtm.getDataType(APL, "APLValue");
        Function pb = getFunctionAt(toAddr(0x101C70L));
        pb.setComment("*value -> tBits (packed bits in an embedded BitMap). tBits: unchanged. tPictureBits: relabelled tBits IN PLACE\n"
            + " (no copy). Otherwise a new temporary tBits of the same shape (gScalarExtent = last dimension, 1 for a scalar) and:\n"
            + " tInt: each element 0 or 1 (else errDomain, new value freed); tFloat: the ObjToByteBool test (rint in 0..1 and\n"
            + " trunc(x + 1 - quad-CT) = rint: accepts (0.5, 1+CT) as 1 and (-0.5, CT) as 0);\n"
            + " tByteBool: copied; tPict: OpenPort on a local GrafPort, SetPortBits(the BitMap, baseAddr set), DrawPicture into it\n"
            + " (bits not erased first), ClosePort - the previous port is never restored. Other types: errDomain, but *value is\n"
            + " still replaced by the empty new value. The original is not freed.");
        locals(0x101C70L, new Object[][] {{-0x10, new PointerDataType(H, dtm), "valueArg"}, {-0x14, H, "src"}, {-0x18, H, "bits"},
            {-0x1C, new PointerDataType(V, dtm), "s"}, {-0x20, APLError, "err"}, {-0x24, ulg, "count"}, {-0x28, ulg, "i_or_elem"},
            {-0x2C, ulg, "bitIndex"}, {-0x30, vp, "srcData"}, {-0x34, new PointerDataType(BM, dtm), "bitmap"},
            {-0x48, X, "x"}, {-0xBE, GP, "port"}});
        // ObjToByteBool (CODE 16 $100754)
        Function bb = getFunctionAt(toAddr(0x100754L));
        bb.setComment("*value -> tByteBool (one byte per element). tByteBool: unchanged. Otherwise a new temporary of the same shape:\n"
            + " tInt: 0 or 1 (else errDomain, new value freed); tFloat: r = rint(x) must be in 0..1 and trunc(x + (1 - quad-CT)) = r,\n"
            + " which accepts (0.5, 1+CT) as 1 and (-0.5, CT) as 0 (so 0.7 and -0.3 pass); tBits / tPictureBits: GetBit each.\n"
            + " tNested: errNotInThisVersion, other types errDomain - but *value is still replaced by the new value. The original\n"
            + " is not freed. ObjToPackedBool uses the same float test.");
        locals(0x100754L, new Object[][] {{-0x10, new PointerDataType(H, dtm), "valueArg"}, {-0x14, H, "src"}, {-0x18, H, "bools"},
            {-0x1C, new PointerDataType(V, dtm), "s"}, {-0x20, APLError, "err"}, {-0x24, ulg, "count"}, {-0x28, ulg, "i_or_elem"},
            {-0x2C, vp, "srcData"}, {-0x30, new PointerDataType(ByteDataType.dataType, dtm), "dst"},
            {-0x3A, X, "tolerance"}, {-0x44, X, "r"}, {-0x76, X, "oneMinusCT"}});
        getFunctionAt(toAddr(0x10039EL)).setComment("*value -> tInt. tInt: unchanged. Otherwise a new temporary of the same shape: tByteBool / tBits /\n"
            + " tPictureBits copied bit by bit; tFloat: |x| <= 2147483647 (constant at $102318), r = rint(x), accepted when\n"
            + " trunc(x + (1 - quad-CT)) = r, then X2L(r). That accepts (n-0.5, n+CT) as n for n >= 0 (2.7 -> 3) and rejects every\n"
            + " negative float, even -2.0 (truncation toward zero gives r+1): errDomain, new value freed. Other types errDomain.\n"
            + " The original is not freed.");
        getFunctionAt(toAddr(0x1006BCL)).setComment("*value -> tFloat. tFloat: unchanged. tInt: IntToFloatInPlace(*value); tByteBool: ByteBoolToFloatInPlace(*value)\n"
            + " - both convert the caller's object itself, so a variable or a line constant passed in (catenate and AssignIndexed peek\n"
            + " their operands) becomes float for good. tBits / tPictureBits: ObjToByteBool first (a new copy), then in place. Others\n"
            + " errDomain.");
        Object[][] inplace = {{0x10191AL, "IntToFloatInPlace", "4-byte ints", "L2X"}, {0x10182AL, "ByteBoolToFloatInPlace", "byte booleans", "C2X"}};
        for (Object[] p : inplace) {
            Function f = getFunctionAt(toAddr((Long) p[0]));
            f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
                List.of(new ParameterImpl("value", H, currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            f.setComment("Convert value's " + p[2] + " to 10-byte extended in place: SetHandleSize(GetHandleSize + count * growth) (from the\n"
                + " handle size, so slack from SetValueCount/AppendData is kept and counted in the size field; failure tested with ResErr),\n"
                + " type = tFloat, then " + p[3] + " from the last element backwards (no overlap). Shape unchanged.");
        }
        // CatenateAlongAxis (CODE 40 $280024): ',' passes axis -1 (last), quad-comma-bar passes 0
        Function ca = getFunctionAt(toAddr(0x280024L));
        ca.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("axis", lg, currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        ca.setComment("L,R (L = depth 0, R = depth 1) along axis (-1 = last; PrimCatenate -1, PrimCatenateFirst 0). Types unified:\n"
            + " char only with char; int/float/byte-bool widened (ObjToFloatInPlace in place, ObjToInteger copies); packed bits:\n"
            + " the other operand is tried as bits (ObjToPackedBool - accepts 0.7 as 1) and CatenateBitMatrices (CopyBits), else\n"
            + " both as byte booleans. Shapes: scalar,scalar -> 2-vector; a scalar is repeated along the axis; ranks may differ by 1\n"
            + " (the smaller must be a vector, else errNotInThisVersion); the other dimensions must match index by index (errLength).\n"
            + " Copy: for each of (product of ALL non-axis dimensions) rows, axisLen(L)*elem bytes of L then of R - only correct\n"
            + " for the last axis. Pops L and R, pushes the result; converted copies are freed.");
        locals(0x280024L, new Object[][] {{-0x10, lg, "axisArg"}, {-0x14, H, "left"}, {-0x18, H, "right"}, {-0x1C, H, "result"},
            {-0x28, vp, "leftSrc"}, {-0x2C, vp, "rightSrc"}, {-0x30, vp, "dst"}, {-0x34, APLError, "err"}, {-0x38, ulg, "i"},
            {-0x3C, ulg, "leftStride"}, {-0x40, ulg, "rightStride"}, {-0x44, ulg, "leftChunk"}, {-0x48, ulg, "rightChunk"},
            {-0x4C, ulg, "rows"}, {-0x54, ulg, "resultCount"}});
        // ScalarDyadic (CODE 8 $80680) and SelectScalarKernel ($80000): the argument block handed to the kernels
        StructureDataType ka = new StructureDataType(APL, "ScalarKernelArgs", 0, dtm);
        ka.setDescription("Built by ScalarDyadic, filled by SelectScalarKernel (resultType), read by the kernels (Dy*, ScalarKernel*)");
        ka.add(lg, "resultType", "APLType chosen by SelectScalarKernel"); ka.add(vp, "dst", "result data (a BitMap for tBits)");
        ka.add(lg, "dstIndex", null); ka.add(lg, "unknown0C", "set to 1");
        ka.add(lg, "leftType", null); ka.add(vp, "leftData", null); ka.add(lg, "leftIndex", null); ka.add(lg, "leftStep", "0 = scalar (extended), 1");
        ka.add(lg, "rightType", null); ka.add(vp, "rightData", null); ka.add(lg, "rightIndex", null); ka.add(lg, "rightStep", "0 = scalar (extended), 1");
        ka.add(lg, "count", "number of result elements");
        DataType KA = dtm.addDataType(ka, DataTypeConflictHandler.REPLACE_HANDLER);
        DataType kfn = new PointerDataType(VoidDataType.dataType, dtm);
        Function ssk = getFunctionAt(toAddr(0x80000L));
        ssk.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("args", new PointerDataType(KA, dtm), currentProgram), new ParameterImpl("kernelOut", new PointerDataType(kfn, dtm), currentProgram),
                    new ParameterImpl("elemSizeOut", new PointerDataType(lg, dtm), currentProgram), new ParameterImpl("prim", dtm.getDataType(APL, "TokenByte"), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        ssk.setComment("Kernel and result type for a scalar dyadic (picture bits count as bits): '!' binomial int; '*' power, $AD divide,\n"
            + " $B8 log, $BF circle, $D0 times -> float; + - -> int, float if either is float; < = > $A2 $A4 $A5(!=) $BB(or) $BC(and)\n"
            + " $E1(nor) $E2(nand) -> tBits (tPictureBits if either operand is); | residue, $A7 max, $B6 min -> bits if both are bits,\n"
            + " else float/int. Anything else (also '?', '~') -> 6 = errSyntax. *elemSizeOut = gElemSize[result type].");
        Function sd = getFunctionAt(toAddr(0x80680L));
        sd.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("prim", dtm.getDataType(APL, "TokenByte"), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        sd.setComment("L f R for a scalar function (L = depth 0, R = depth 1). Locks both, then: char only with char; nested/function/\n"
            + " workspace errDomain; ranks equal (errRank) and shapes equal (errLength) unless one is a scalar - these returns leave\n"
            + " both handles locked. Count and gScalarExtent (bit width): L scalar -> from R; R scalar -> read from R's handle at L's\n"
            + " rank (BUG: R is the scalar, so this is R's data, or past it); else from L. Byte booleans / pict -> ObjToPackedBool.\n"
            + " SelectScalarKernel; NewValue(result type, rank, count); shape copied; args filled; kernel(&args) and UnloadSeg.\n"
            + " Converted copies freed; pops L and R, pushes the result.");
        locals(0x80680L, new Object[][] {{-0x10, ulg, "primArg"}, {-0x44, KA, "args"}, {-0x48, H, "left"}, {-0x4C, H, "right"},
            {-0x50, H, "result"}, {-0x54, H, "leftOrig"}, {-0x58, H, "rightOrig"}, {-0x5C, new PointerDataType(V, dtm), "l"},
            {-0x60, new PointerDataType(V, dtm), "r"}, {-0x64, new PointerDataType(V, dtm), "res"}, {-0x68, APLError, "err_or_i"},
            {-0x6C, ulg, "rank"}, {-0x70, lg, "elemSize"}, {-0x80, kfn, "kernel"}});
        // DyEqual (CODE 33 $210000): the '=' kernel
        Function de = getFunctionAt(toAddr(0x210000L));
        de.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("args", new PointerDataType(KA, dtm), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        de.setComment("A=B into the bit result args->dst (result type must be tBits/tPictureBits, else errDomain); SetBit per element.\n"
            + " char-char, int-int, bits-int: exact. Float involved, with ct = quad-CT (absolute): float-float |a-b| < ct (FOSUB, AbsX,\n"
            + " FOCPX); int-float y-ct < x < y+ct. Strict '<': with quad-CT 0 equal floats compare unequal. bits-bits has a\n"
            + " whole-bitmap fast path when both are full and unit-stepped.");
        // ScalarKernelLess (CODE 36 $240000): the '<' kernel
        Function lt = getFunctionAt(toAddr(0x240000L));
        lt.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("args", new PointerDataType(KA, dtm), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        lt.setComment("A<B into the bit result (SetBit per element). char-char: unsigned byte compare (no DOMAIN ERROR); int-int: signed.\n"
            + " With ct = quad-CT (absolute): float-int  a + ct < b  (correct tolerant <); int-float and float-float  a < b + ct  (BUG:\n"
            + " the tolerance is on the wrong side, so equal values give 1: 1.5<1.5, 2<2.0). Bits against int/float/bits: exact.");
        // the other comparison kernels: same 10-case template (char, int-int, int-float, int-bits, float-int, float-float,
        // float-bits, bits-int, bits-float, bits-bits); ct = quad-CT used absolutely
        Object[][] cmp = {
            {0x140B90L, "ScalarLessEq", "A<=B. BUGS: char-char tests '=' (copied); float<=int is a+ct <= b, so equal values give 0 (2.0<=2)."
                + " int-float a <= b+ct and float-float a <= b+ct are tolerant <=."},
            {0x220000L, "ScalarKernelGreaterEq", "A>=B. BUGS: char-char tests '='; float>=int is a-ct >= b, so equal values give 0 (2.0>=2)."
                + " int-float a >= b-ct and float-float a >= b-ct are tolerant >=."},
            {0x230000L, "ScalarKernelGreater", "A>B. BUGS: char-char tests '='; int>float is a > b-ct, so equal values give 1 (2>2.0)."
                + " float-int a-ct > b and float-float a > b+ct are correct."},
            {0x210922L, "DyNotEqual", "A!=B. BUG: char-char tests '=' (seq, copied from DyEqual), so 'a'!='b' is 0 and 'a'!='a' is 1."
                + " Floats: not (y-ct < x < y+ct) / |a-b| >= ct, i.e. the negation of DyEqual; bits against floats exact."}};
        for (Object[] c : cmp) {
            Function k = getFunctionAt(toAddr((Long) c[0]));
            k.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
                List.of(new ParameterImpl("args", new PointerDataType(KA, dtm), currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            k.setComment(c[2] + " Bits against int/float/bits: exact. Result into args->dst with SetBit.");
        }
        // every kernel SelectScalarKernel can return takes the args block
        String[] kernels = {"DyBinomialInt", "DyPower", "ScalarKernelAdd", "ScalarKernelSubtract", "DyResidue", "DyMaximum", "DyMinimum",
            "ScalarKernelDivide", "DyLogarithm", "ScalarOr", "ScalarAnd", "ScalarKernelCircle", "ScalarKernelMultiply", "ScalarNor", "ScalarNand"};
        Map<String, String> kc = new HashMap<>();
        kc.put("ScalarKernelAdd", "A+B. int+int is a plain add.l (result tInt): no overflow check, 2147483647+1 wraps to -2147483648. Floats via FOADD.");
        kc.put("ScalarKernelSubtract", "A-B. int-int is a plain sub.l (result tInt): wraps on overflow. Floats via FOSUB.");
        kc.put("ScalarKernelMultiply", "AxB, result always float (SelectScalarKernel): ints converted with L2X, then FOMUL (no overflow). "
            + "The integer-result branches are unreachable.");
        kc.put("ScalarKernelDivide", "A/B, result float. No zero test: ints and floats via FODIV, so 1/0 = INF and 0/0 = NAN (SANE defaults) "
            + "instead of DOMAIN ERROR and 1; bits/bits via LDIVS, whose zero divisor gives 2147483647.");
        kc.put("DyResidue", "A|B. int: r = B rem A (LDIVS), then r += A if r is outside [0,A) (A>0) or (A,0] (A<=0). A=0: the remainder of a "
            + "zero divisor is 0, so 0|B gives 0 instead of B. Floats via FOREM with sign fix-ups; bits/bits integer.");
        kc.put("DyLogarithm", "A log B = ln B / ln A for every type pair (ints and bits converted with L2X / GetBit, LnX twice, FODIV with "
            + "ln A as divisor), result float. No domain or zero checks: A or B <= 0 gives NaN or -INF, 1 log B gives +-INF (ln 1 = 0) and "
            + "1 log 1 gives NAN, all without DOMAIN ERROR. Char or other types: errDomain.");
        kc.put("DyPower", "A*B, result float. Integer or boolean B: XpwrI (SANE FOXPWRI), which reads only the low 16 bits of the exponent as a "
            + "signed INTEGER (the glue passes the address of the long's low word), so 2*65536 = 1, 2*40000 = 0 and 1.0001*70000 = about 1.56. "
            + "Float B: XpwrY (FOXPWRY). No domain checks: a negative base with a non-integral exponent gives NaN, 0*negative gives INF, "
            + "instead of DOMAIN ERROR. Char or other types: errDomain.");
        kc.put("DyBinomialInt", "A!B = B! / (A! x (B-A)!) with IntFactorial (32-bit) and LMULS/LDIVS: wrong as soon as B > 12 (13! overflows), "
            + "e.g. 5!20. Non-integral floats -> errDomain.");
        for (String n : kernels) {
            Function k = getGlobalFunctions(n).get(0);
            k.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
                List.of(new ParameterImpl("args", new PointerDataType(KA, dtm), currentProgram)),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            if (kc.containsKey(n)) k.setComment(kc.get(n));
        }
        // structural primitives reviewed for bounds and quad-IO
        Object[][] st2 = {
            {0x150000L, "A[I] (top of stack = A, below it the index: one value or a ';' list). Bits/pict A converted to byte booleans (and back).\n"
                + " One 20-byte descriptor per axis {data, count, pos, element stride, index handle}; elided axes run 0..n-1.\n"
                + " BUG: the bound is 0 <= i - quad-IO <= ValueCount(A) (minus 1 only when quad-IO = 0) - the whole array's count, not the\n"
                + " axis length, and off by one for quad-IO 1: V[1+rho V] and M[5;1] (2x3) read past the data. Index values that need\n"
                + " ObjToInteger leave their copy locked and undisposed (only the original handle is unlocked)."},
            {0x150A56L, "N[I] <- V. Same per-axis descriptors and the same bound as PrimIndex (BUG: total count, off by one for quad-IO 1),\n"
                + " so V[1+rho V] <- X writes one element past the variable and M[9;1] <- X writes far past it. Float V into an int N\n"
                + " converts N in place (IntToFloatInPlace); the source goes through ObjToFloatInPlace."},
            {0x290000L, "A iota B: A must be a vector (errRank). For each element of B the first position in A, quad-IO + position, or\n"
                + " quad-IO + count(A) when absent. Linear search; floats compared exactly (FOCMP, no quad-CT, unlike '=')."},
            {0x260000L, "A epsilon B: byte-boolean result of A's shape; linear search in B; floats compared exactly (FOCMP, no quad-CT)."},
            {0x1C0000L, "A take B: A (depth 0) must be rank <= 1 with one count per axis of B (errRank); counts via ObjToInteger (negative\n"
                + " floats rejected, see ObjToInteger); |count| per axis, a negative count takes from the end; over-take fills with\n"
                + " blanks (char) or 0; bits/pict handled as bitmaps."}};
        for (Object[] x : st2) getFunctionAt(toAddr((Long) x[0])).setComment((String) x[1]);
        // MonFactorial (CODE 19 $130B24)
        getFunctionAt(toAddr(0x130B24L)).setComment("!B, result float of B's shape. B goes through ObjToInteger (its loose float test rounds 2.7 to 3, so !2.7\n"
            + " gives 6; other non-integers and every negative float -> errNotInThisVersion: no gamma function). Per element n: n < 1 ->\n"
            + " errDomain (so !0 fails, APL gives 1), the result is disposed but B and the result stay locked (the HUnlocks are skipped);\n"
            + " n <= 12: exact 32-bit product, L2X; n > 12: kFactorialLimitX (12!) times n, n-1, ..., 13 with FOMUL. Stored at $130D48.");
        // MonReciprocal (CODE 19 $13172C)
        getFunctionAt(toAddr(0x13172CL)).setComment("divide B: float result of B's shape (NewValue tFloat, shape copied after the loop). tInt: _L2X, then FODIV of a\n"
            + " copy of 1.0 ($131DA4) by it; tFloat: FODIV of 1.0 by each element. No zero check: 1/0 gives +INF (SANE, no halt).\n"
            + " BUG: tByteBool, tPict, tBits, tPictureBits store the constant 1.0 in every element without reading B (so divide 0 1 0\n"
            + " gives 1 1 1). Other types: result disposed, B unlocked, errDomain. Then HUnlock, PopAndDispose, PushValue(result).");
        locals(0x13172CL, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, APLError, "err"}, {-0x1C, lg, "count_or_axis"},
            {-0x24, ulg, "rank"}, {-0x28, new PointerDataType(VoidDataType.dataType, dtm), "src"}, {-0x2C, new PointerDataType(X, dtm), "dst"},
            {-0x4A, X, "srcX"}, {-0x54, X, "quotient"}});
        // QuadQuad_Set (CODE 23 $17055A): the decompiler can't structure this function ("Could not finish collapsing block
        // structure", with every option tried), so its C is given in the comment, from the asm
        getFunctionAt(toAddr(0x17055AL)).setComment("assign quad (quad <- X): display X on its own line. From the asm (the decompiler fails here):\n"
            + "   err = PushValue(value); if (err) return err;\n"
            + "   err = DisplayValueLine();      // print the top of the value stack and end the line\n"
            + "   PopValue(&value);              // pop it back into the parameter's frame slot; result ignored\n"
            + "   return err;                    // both branches after PopValue return err\n"
            + " The caller (CallSystemName) still owns value. [JT253]");
        locals(0x17055AL, new Object[][] {{-0x10, H, "valueSlot"}, {-0x14, APLError, "err"}});
        // circle functions (CODE 29)
        getFunctionAt(toAddr(0x1D0000L)).setComment("A circle B driver: for each element pair, the selector from A (int as is, float via _X2L - rounded to\n"
            + " nearest with no integrality check, so 1.7 selects 2 - bits via GetBit) and B as an extended, then CircleFunctionEval;\n"
            + " result always float. Char or other types: errDomain.");
        getFunctionAt(toAddr(0x1D0800L)).setComment("sel circle x on SANE extended (selector and x on the stack). Jump table at $1D13B0 for -7..7:\n"
            + " 0 sqrt(1-x^2) | 1 sin | 2 cos | 3 tan | 4 sqrt(1+x^2) | 5 sinh (Exp1X) | 6 cosh (ExpX, (e+1/e)/2) | 7 tanh (Exp1X(-2|x|))\n"
            + " -1 asin = atan(x/sqrt(1-x^2)) | -2 acos = 2 atan(sqrt((1-x)/(1+x))) | -3 atan | -4 sqrt(x^2-1) | -5 asinh, -6 acosh,\n"
            + " -7 atanh (Ln1X forms). 2^-33 (ScalbX) is the small-|x| threshold. Only an unknown selector gives errDomain: arguments\n"
            + " outside a function's domain (-1 circle 2, -6 circle 0.5, -7 circle 2, 0 circle 2) return SANE NaN instead.");
        // CallDyadicPrim (CODE 8 $80520), called only by InterpStep for ecPendingDyadic items
        getFunctionAt(toAddr(0x80520L)).setComment("Apply the dyadic primitive prim to the top two values. gCharClass[prim] & ccScalar -> ScalarDyadic(prim).\n"
            + " Otherwise by character, through the jump table (handler = the A5 slot in A4, called and then UnloadSeg'd):\n"
            + " $2C , PrimCatenate | $2F / PrimCompress | $3B ; BuildIndexList_Dead (unreachable) | $5B [ PrimIndex | $5C \\ PrimExpand\n"
            + " $A8 rho PrimReshape | $AB epsilon PrimMembership | $AC drop PrimDyadicDrop | $B4 take PrimDyadicTake | $BA decode\n"
            + " PrimDecode_NA | $D3 circle-bar PrimDyadicRotateFirst | $D5 transpose PrimDyadicTranspose | $E9 iota PrimIndexOf |\n"
            + " $F6 encode PrimEncode_NA | $F7 rotate PrimDyadicRotate | $F8 comma-bar PrimCatenateFirst.\n"
            + " Anything else -> errSyntax: including the dyadic-class chars $B1 $BD $C0 $C3 $C5 $C8 $D6 $E4 $E7 $ED $EE (e.g. first-axis\n"
            + " compress/expand $C0/$C8, dyadic grade $ED/$EE).");
        // PrimCatenate / PrimCatenateFirst: CallDyadicPrim JT318 (',' $2C) and JT317 (quad-comma-bar $F8)
        Object[][] wrap = {{0x280000L, "L,R: CatenateAlongAxis(-1) (last axis); returns its error in D0"},
            {0x280012L, "L comma-bar R (CallDyadicPrim char $F8): CatenateAlongAxis(0) (first axis); returns its error in D0. Correct for\n"
                + " vectors and scalars; for rank-2+ operands the general copy loop scrambles the data, M comma-bar V reads V's data as a\n"
                + " dimension, and two packed-bit matrices go through CatenateBitMatrices (garbage result type) - see ANALYSIS.md."}};
        for (Object[] w : wrap) {
            Function f = getFunctionAt(toAddr((Long) w[0]));
            f.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram), new ArrayList<Variable>(),
                Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
            f.setComment((String) w[1]);
        }
        // CatenateBitMatrices (CODE 40 $280C5C)
        DataType T = dtm.getDataType(APL, "APLType"), RectT = dtm.getDataType(MAC, "Rect");
        Function cb = getFunctionAt(toAddr(0x280C5CL));
        cb.updateFunction("__consulair", new ReturnParameterImpl(APLError, currentProgram),
            List.of(new ParameterImpl("left", H, currentProgram), new ParameterImpl("right", H, currentProgram),
                    new ParameterImpl("axis", lg, currentProgram), new ParameterImpl("resultOut", new PointerDataType(H, dtm), currentProgram)),
            Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED);
        cb.setComment("Catenate two rank-2 packed-bit matrices with CopyBits (else errNotInThisVersion, and the caller falls back to byte\n"
            + " booleans). Result type = tPictureBits if either operand is one - otherwise the type variable is never set and NewValue\n"
            + " gets stack garbage (bug). axis 0: columns must match (errLength), rows added, right copied below; axis -1/1: rows must\n"
            + " match, columns added, right copied to the right; other axes errRank. Sets baseAddr of all three BitMaps, OpenPort on a\n"
            + " local GrafPort, CopyBits (srcCopy) twice, ClosePort - the previous port isn't restored. Row padding bits are not cleared.");
        locals(0x280C5CL, new Object[][] {{-0x10, new PointerDataType(H, dtm), "resultOutArg"}, {-0x14, lg, "axisArg"},
            {-0x18, H, "rightArg"}, {-0x1C, H, "leftArg"}, {-0x20, H, "result"}, {-0x24, APLError, "err"}, {-0x28, lg, "cols"},
            {-0x2C, lg, "rows"}, {-0x30, lg, "resultType"}, {-0x34, new PointerDataType(BM, dtm), "leftBits"},
            {-0x38, new PointerDataType(BM, dtm), "rightBits"}, {-0x3C, new PointerDataType(BM, dtm), "resultBits"},
            {-0xA8, GP, "port"}, {-0xB0, RectT, "rect"}});
        println("PrimReshape, ObjToPackedBool, ObjToByteBool, ObjToInteger, ObjToFloatInPlace, CatenateAlongAxis, CatenateBitMatrices typed");
    }
}
