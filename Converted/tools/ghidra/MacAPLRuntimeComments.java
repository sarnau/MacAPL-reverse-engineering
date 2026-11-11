// Comments for the last uncommented routines: Consulair start-up and SANE glue in CODE 1, the List
// Manager glue at $9019A (named LAddColumnGlue) and a branch island in CODE 18. Idempotent.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class MacAPLRuntimeComments extends GhidraScript {
    public void run() throws Exception {
        Object[][] c = {
            {0x10034L, null, "Consulair start-up: build the A5 world from CODE 255 (the global-initialisation resource; none -> return).\n"
                + " Header words: flags (low 7 bits), size above A5, size below A5. Flags & $E: the globals get their own NewPtr block\n"
                + " (A5 then points into it) instead of the Segment Loader's A5 world. The globals are zeroed, then 8-byte records\n"
                + " are applied: kind (bits 2..7 of byte 0: 0 absolute value, 1 an A5-relative address, else an address in CODE 1),\n"
                + " width (bits 0..1: byte, word, long), A5 offset (word), value (long). Releases CODE 255; returns A5 in A1..A4."},
            {0x10120L, null, "Part of Signal (longjmp): a normal frame holds its own A6 at -4(A6) (every prologue does move.l A6,-4(A6)),\n"
                + " so keep unwinding; a CatchSignal frame holds the resume address there: restore SP from -8(A6) and jump to it\n"
                + " with the code in A0/D0."},
            {0x102DEL, null, "SANE: extended -> char: X2L_COMMON with limit $7F (out of range gives $80)."},
            {0x102E6L, null, "SANE: extended -> short: X2L_COMMON with limit $7FFF (out of range gives $8000)."},
            {0x102F2L, null, "SANE: extended -> long (X2L_COMMON, limit 0 = none): convert the source with opword D7, FOTTI (truncate),\n"
                + " FX2L. With a limit, a result outside -limit-1..limit becomes limit+1 ($80/$8000) and 'invalid' is signalled\n"
                + " through Pack4 opword 1 (SetEnvironment, not SetException: it also resets rounding and halts)."},
            {0x10394L, null, "SANE: extended -> unsigned long: FOTTI, then FOREM by FLOAT232 (2^32), which leaves -2^31..2^31; +2^31\n"
                + " (exponent $401E) gets its sign bit set so that FX2L gives $80000000. Then FX2L: the bits are the value mod 2^32."},
            {0x103EEL, null, "SANE: compare a comp with 0 (opword $3008, falls into X2B_COMMON); result only in the condition codes."},
            {0x103F2L, null, "SANE: FOCMP *A0 with 0.0 using opword D7; the result is only in the condition codes (used by _F2B/_D2B/_X2B)."},
            {0x103FEL, null, "SANE: compare a float with 0 (opword $1008); result only in the condition codes."},
            {0x10404L, null, "SANE: compare a double with 0 (opword $0808); result only in the condition codes."},
            {0x10466L, null, "SANE: *A1 = -*A0: convert/copy with opword D7, then flip the sign bit of the destination (used by _NEGD/_NEGF/_NEGX)."},
            {0x10486L, null, "SANE str2dec glue (s, &index, &decimal, &validPrefix in D0..D3): calls str2decScan, then widens the decimal\n"
                + " record's sign byte to the C short."},
            {0x10A66L, null, "main: ApplLimit -= $3000 (12 KB more stack); MoreMasters 15 times (gMasterCount used as the loop counter,\n"
                + " 64 to 960 step 64); InitApplication; gLastError = 0, gCurItem = 0; then InterpStep forever."},
            {0x9019AL, "LAddColumnGlue", "List Manager glue: LAddColumn(count D0, colNum D1, lHandle D2) via Pack0 selector 4; returns the column.\n"
                + " Unreferenced."},
            {0x120A0CL, null, "Branch island inside DyBinomialInt: jmp to its errNone return at $120A26. A function only because the\n"
                + " three far branches to it look like calls."},
        };
        for (Object[] x : c) {
            Function f = getFunctionAt(toAddr((Long) x[0]));
            if (f == null) { println("no function at " + Long.toHexString((Long) x[0])); continue; }
            if (x[1] != null) f.setName((String) x[1], SourceType.USER_DEFINED);
            f.setComment((String) x[2]);
        }
        println(c.length + " runtime comments set");
    }
}
