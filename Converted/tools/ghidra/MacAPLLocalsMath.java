// Name and type the stack locals of the dyadic (CODE 18) and monadic (CODE 19) math primitives. Run after MacAPLPrims.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class MacAPLLocalsMath extends GhidraScript {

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
        DataTypeManager dtm = currentProgram.getDataTypeManager();
        CategoryPath APL = new CategoryPath("/MacAPL"), MAC = new CategoryPath("/MacOS");
        DataType H = dtm.getDataType(APL, "APLValueHandle"), E = dtm.getDataType(APL, "APLError");
        DataType SKA = new PointerDataType(dtm.getDataType(APL, "ScalarKernelArgs"), dtm);
        DataType X = dtm.getDataType(MAC, "extended80"), Xp = new PointerDataType(X, dtm);
        DataType lg = IntegerDataType.dataType, ulg = UnsignedIntegerDataType.dataType;
        DataType vp = new PointerDataType(VoidDataType.dataType, dtm), ip = new PointerDataType(lg, dtm);

        // dyadic kernels: args saved at A6-$C by the movem; left/right/dst element cursors, bit indices for packed operands
        // DyBinomialInt: A!B via IntFactorial; ctLong = _X2L(quad-CT) for the integrality test of float operands
        locals(0x12003EL, new Object[][] {{-0x10, SKA, "argsCopy"}, {-0x14, vp, "left"}, {-0x18, vp, "right"}, {-0x1C, ip, "dst"},
            {-0x20, ulg, "leftBit"}, {-0x24, ulg, "rightBit"}, {-0x2C, lg, "count"}, {-0x30, lg, "a"}, {-0x34, lg, "b"},
            {-0x38, lg, "ctLong"}, {-0x60, X, "tmpX"}});
        // DyLogarithm: A log B = LnX(B) / LnX(A), float result
        locals(0x120A2CL, new Object[][] {{-0x10, SKA, "argsCopy"}, {-0x14, vp, "left"}, {-0x18, vp, "right"}, {-0x1C, Xp, "dst"},
            {-0x20, ulg, "leftBit"}, {-0x24, ulg, "rightBit"}, {-0x2C, lg, "count"}, {-0x36, X, "rightX"}, {-0x40, X, "leftX"},
            {-0x5E, X, "lnRight"}, {-0x68, X, "lnLeft"}});
        // DyMaximum / DyMinimum: same frame (FOCPX against an _L2X temporary for mixed int/float)
        for (long a : new long[] {0x121436L, 0x121C72L})
            locals(a, new Object[][] {{-0x10, SKA, "argsCopy"}, {-0x14, vp, "left"}, {-0x18, vp, "right"}, {-0x1C, vp, "dst"},
                {-0x20, ulg, "leftBit"}, {-0x24, ulg, "rightBit"}, {-0x28, ulg, "dstBit"}, {-0x2C, lg, "count"}, {-0x62, X, "tmpX"}});
        // DyResidue: int r = B rem A (LDIVS) with sign fix-up; floats via FOREM into rem
        locals(0x1224AEL, new Object[][] {{-0x10, SKA, "argsCopy"}, {-0x14, vp, "left"}, {-0x18, vp, "right"}, {-0x1C, vp, "dst"},
            {-0x20, ulg, "leftBit"}, {-0x24, ulg, "rightBit"}, {-0x28, ulg, "dstBit"}, {-0x2C, lg, "count"}, {-0x30, lg, "r"},
            {-0x3A, X, "rem"}, {-0x58, X, "leftX"}, {-0x62, X, "tmpX"}});
        // DyPower: XpwrI (int exponent) or XpwrY, float result
        locals(0x1233BEL, new Object[][] {{-0x10, SKA, "argsCopy"}, {-0x14, vp, "left"}, {-0x18, vp, "right"}, {-0x1C, Xp, "dst"},
            {-0x20, ulg, "leftBit"}, {-0x24, ulg, "rightBit"}, {-0x2C, lg, "count"}, {-0x36, X, "leftX"}});

        // monadic: PeekValue(&value), NewValue(&result, ...); count is reused as the shape-copy index
        // MonCeiling / MonFloor: trunc(x + ct) or trunc(x +/- (1 - ct)) by the sign of x
        for (long a : new long[] {0x130250L, 0x130D9AL})
            locals(a, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, E, "err"}, {-0x1C, ulg, "count_or_i"},
                {-0x24, ulg, "rank"}, {-0x28, Xp, "src"}, {-0x2C, ip, "dst"}, {-0x36, X, "ct"}, {-0x40, X, "oneMinusCT"}, {-0x68, X, "tmpX"}});
        // MonNaturalLog / MonExponential: LnX / ExpX of each element, float result
        for (long a : new long[] {0x130504L, 0x130814L})
            locals(a, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, E, "err"}, {-0x1C, ulg, "count_or_i"},
                {-0x24, ulg, "rank"}, {-0x28, vp, "src"}, {-0x2C, Xp, "dst"}, {-0x36, X, "srcX"}});
        // MonFactorial: ObjToInteger(&value) (original kept to free a converted copy), product loop up to 12, then FOMUL
        locals(0x130B24L, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, H, "original"}, {-0x1C, E, "err"},
            {-0x20, ulg, "count"}, {-0x24, lg, "n"}, {-0x28, lg, "i_or_product"}, {-0x32, X, "fact"}, {-0x36, Xp, "dst"},
            {-0x3A, ip, "src"}, {-0x58, X, "nX"}, {-0x62, X, "tmpX"}});
        // MonNegate: 0 - x per type; bits give 0 / -1
        locals(0x1310E0L, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, E, "err"}, {-0x1C, ulg, "count_or_i"},
            {-0x20, ulg, "bitIndex"}, {-0x24, ulg, "rank"}, {-0x28, vp, "src"}, {-0x2C, vp, "dst"}, {-0x54, X, "negX"}});
        // MonPiTimes: PiX * x, float result
        locals(0x131450L, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, E, "err"}, {-0x1C, ulg, "count_or_i"},
            {-0x20, ulg, "bitIndex"}, {-0x24, ulg, "rank"}, {-0x28, vp, "src"}, {-0x2C, Xp, "dst"}, {-0x4A, X, "srcX"},
            {-0x54, X, "product"}});
        // MonRoll: ObjToInteger + ObjDeepCopy into work, each n replaced in place by (RandomX - 1) mod n + quad-IO
        locals(0x13198CL, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "work"}, {-0x18, E, "err"}, {-0x1C, ulg, "count"},
            {-0x28, ip, "p"}, {-0x2C, lg, "rnd"}, {-0x30, lg, "origin"}, {-0x34, lg, "n"}, {-0x3E, X, "randX"}});
        // MonSignum: int and float to -1/0/1 ints; booleans returned unchanged
        locals(0x131AECL, new Object[][] {{-0x10, H, "value"}, {-0x14, H, "result"}, {-0x18, E, "err"}, {-0x1C, ulg, "count_or_i"},
            {-0x20, lg, "n"}, {-0x24, ulg, "rank"}, {-0x28, vp, "src"}, {-0x2C, ip, "dst"}, {-0x36, X, "x"}, {-0x5E, X, "zeroX"}});
    }
}
