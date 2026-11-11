// Function comments for the routines whose bugs were found while naming their locals (MacAPLLocals*),
// so that the decompiled code says what ANALYSIS.md says. Each comment is set in full (idempotent).
// Run after the MacAPLLocals* scripts.
// @category MacAPL
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;

public class MacAPLBugComments extends GhidraScript {
    public void run() throws Exception {
        Object[][] c = {
            {0x1C072CL, "A drop B: A (depth 0) rank <= 1 with one count per axis of B (errRank); counts via ObjToInteger.\n"
                + " Result shape per axis max(0, shape - |count|), allocated with B's type. Copies rows with BlockMove (GetBit/SetBit for bits).\n"
                + " BUG: the start offset is sum(stride * (count <= 0 ? count : 0)) ($1C0A08-$1C0A34; counts are not negated), so a\n"
                + " positive count drops nothing from the front (2 drop 1 2 3 4 5 -> 1 2 3) and a negative count starts copying |count|\n"
                + " elements before the data (header bytes). Only 0 drop is right. The between-rows skip ($1C0AB0) uses the result's\n"
                + " shape[rank-2] instead of the difference of the last-axis lengths, so matrices are scrambled too."},
            {0x130250L, "ceiling B, result int of B's shape. ct = quad-CT. Ints copied; floats: x >= 0 -> TruncX(x + (1 - ct)) (right);\n"
                + " BUG x < 0 -> TruncX(x + ct) ($1303AA-$1303FE): FOTTI truncates toward zero, so a negative whole-number float comes\n"
                + " out one too high (ceiling -2.0 = -1, ceiling -1.0 = 0). Booleans, pictures and bitmaps are returned unchanged (identity)."},
            {0x130D9AL, "floor B, result int of B's shape. ct = quad-CT. Floats: x >= 0 -> TruncX(x + ct); x < 0 -> TruncX(x - (1 - ct))\n"
                + " (both right, with tolerance). Booleans, pictures and bitmaps are returned unchanged (identity)."},
            {0x1C0000L, "A take B: A (depth 0) must be rank <= 1 with one count per axis of B (errRank); counts via ObjToInteger (negative\n"
                + " floats rejected, see ObjToInteger); |count| per axis, a negative count takes from the end; over-take fills with\n"
                + " blanks (char) or 0; bits/pict handled as bitmaps.\n"
                + " BUG: for bitmaps the over-take fill uses a GrafPort at A6-$100..-$95, below the link -$94 frame, so the\n"
                + " OpenPort/SetPortBits/EraseRect/ClosePort calls ($1C03BA-$1C03D0) push onto the port while QuickDraw uses it.\n"
                + " The stride loop ($1C0470) reads B's shape[j] without a rank-0 guard."},
            {0x2704ACL, "A expand B: A boolean vector, one 1 per element of B's last axis; 0s insert a fill element (blank for char, 0).\n"
                + " BUG: the fill is BlockMove'd from A6-$58 with elemSize bytes ($270832), but the float zero is stored at A6-$54\n"
                + " ($2707A6), so a float fill is 4 uninitialized bytes + 6 zero bytes: 1 0 1 expand 1.5 2.5 has a garbage middle."},
            {0x110CB8L, "reverse B along the last axis: ObjDeepCopy, then swap elements in each row (bits: via byte booleans and back).\n"
                + " BUG: no rank-0 case: the last-axis length is read from shape slot 0 ($110DFC), which for a scalar is the data,\n"
                + " so reverse 5 swaps 5 elements in a 1-element block. The ObjDeepCopy error is not checked ($110D98). A failing\n"
                + " ObjToPackedBool/ObjToPictureBitmap branches to PrimDyadicRotate's exit ($11081E), which returns the original\n"
                + " type number as the error and leaks the copy."},
            {0x110F80L, "reverse B along the first axis; the same code as PrimReverse with a different stride.\n"
                + " BUG: no rank-0 case (the scalar's data is read as its length, $1110EA); ObjDeepCopy error unchecked ($111094);\n"
                + " conversion failures branch to PrimDyadicRotate's exit ($11081E): wrong error code, the copy leaks."},
            {0x1436F2L, "not B. Int: 0/1 else errDomain; byte booleans: any non-zero byte -> 0 (no domain check); bits/pictures (pictures\n"
                + " via ObjToPackedBool): complement the bitmap as longs.\n"
                + " BUGS: the long count is rowBytes*rows >> 2 ($143A9A/$143B00) while rowBytes = 2*ceil(width/16) and NewValue\n"
                + " doesn't clear the block: a one-row bitmap up to 16 wide gets nothing complemented (not (1 2 3=1 5 3) returns\n"
                + " uncleared memory), and when rowBytes*rows = 2 mod 4 the last word is left out. A failing ObjToPackedBool\n"
                + " ($143A50 -> $143B4A) skips DisposeValue(result) and returns errDomain instead of the error."},
            {0x13198CL, "roll B: work <- B, ObjToInteger(&work), ObjDeepCopy(&work) (temporaries are not copied); each element n > 0\n"
                + " becomes quad-IO + (RandomX(quad-RL) mod n), 0 stays 0, negative -> errDomain.\n"
                + " BUGS: on a negative element DisposeValue(work) ($131A60) frees it while locked and, for a temporary B, while it\n"
                + " is still on the value stack (disposed again later). The exit PopValue(&value)/PushValue(work) ($131AD0) never\n"
                + " frees the original when ObjToInteger made a copy."},
            {0x1A0000L, "A f.g B: SelectScalarKernel for g, then for f on g's result type; result shape (-1 drop rho A),(1 drop rho B).\n"
                + " Ranks above 2, or a scalar with a matrix -> errNotInThisVersion ($1A00C6/$1A00E2). For each result element:\n"
                + " g on each pair, the first product copied (CopyScalarConvert), later ones combined with f.\n"
                + " BUG: f's left argument is the running result and its right argument the new product ($1A0522), so it folds\n"
                + " left to right, ((p0 f p1) f p2)..., not APL's p0 f (p1 f (p2 ...)): 1 2 3 -.x 1 1 1 gives -4 (APL 2).\n"
                + " With an inner length of 0 the result elements are never written ($1A04E8). The kernels are not UnloadSeg'd."},
            {0x19035EL, "f/B along the last axis, right to left (correct order): the last two elements with f, then f of each earlier\n"
                + " element with the running result. Result rank-1 lower; an axis of length 1 is copied (CopyScalarConvert).\n"
                + " BUG: when B has no elements it forces rank 1 and 0 rows but copies shape[0] from B ($1903C2): +/iota 0 gives an\n"
                + " empty vector (APL: 0), and +/3 0 rho 0 gives a vector whose header says 3 elements with no data."},
            {0xE0FBAL, "Edit > Copy Objects...: SFGetFile for a workspace, then a dialog listing objects (checkbox 'skip existing names').\n"
                + " BUG: copies nothing. The list is filled from the current workspace's own symbol table, not the chosen file, so\n"
                + " 'skip existing' hides every entry (each is found by LookupName); STR 340 '(empty list)' is drawn over the list\n"
                + " every time; on OK the selection is read with LGetCell's data length 0, the checkbox is read, and it returns."},
            {0x210000L, "A=B into the bit result args->dst (result type must be tBits/tPictureBits, else errDomain); SetBit per element.\n"
                + " char-char, int-int, bits-int: exact. ct = quad-CT (absolute): float-float |a-b| < ct (FOSUB, AbsX, FOCPX);\n"
                + " int-float y-ct < x < y+ct ($2101FE sgt, $21024C bcc). Strict '<': with quad-CT 0 equal floats compare unequal.\n"
                + " BUG: float-int ($2103AE-$210422) tests x+ct < y (scs) and then x-ct > y (ble), which can't both hold, so\n"
                + " (6 div 2)=3 and 1.0=1 give 0 (3=6 div 2 gives 1). float-bits and bits-float compare exactly (FOCMP + seq,\n"
                + " $210592/$2106F4). bits-bits has a whole-bitmap fast path that checks only the left bitmap's size ($210754)."},
            {0x210922L, "A!=B. BUG: char-char tests '=' (seq, copied from DyEqual), so 'a'!='b' is 0 and 'a'!='a' is 1. Floats: the\n"
                + " negation of DyEqual's tests; BUG: float-int has the same reversed pair as DyEqual ($210CFE scs, $210D4C ble)\n"
                + " and then inverts, so a float compared with an int on its right is always unequal. Bits against floats exact.\n"
                + " Result into args->dst with SetBit."},
            {0x1612ECL, "quad-STOP: A is the line numbers (ObjToInteger), B the function name; sets the stop flag ($08) on those lines.\n"
                + " BUGS: locks the name at A6-$14 ($16145C) but unlocks A6-$10 ($1614A2), so the name stays locked; a VALUE ERROR\n"
                + " from LookupName takes the normal exit ($1614A8: pops both arguments, pushes the result, still returns the error);\n"
                + " other LookupName errors leak the integer copy ($1614C8). [JT227; via CallSystemName]"},
            {0x161618L, "quad-TRACE: the same code as SysSTOP with the trace flag ($20); the same wrong unlock, error exit and leak.\n"
                + " [JT228; via CallSystemName]"},
            {0x2C0484L, "Load a workspace file (p0 = its file info, 74 bytes): GetFileInfo, Open, SetFPos 0, NewWorkspaceTask, read the\n"
                + " 26-byte header (version must be 6, else errBadFileFormat), WS_ReadValueTree, Close; then title, file info and\n"
                + " flags, and quad-PW/RL/IO/CT/PP/SF/PICT read back from the loaded variables. File errors map nsvErr/fnfErr to 2,\n"
                + " others to 30. BUGS: every error after Open (SetFPos, the header Read, a bad version, the tree reader) goes to\n"
                + " the exit at $2C0508 without Close; the NewWorkspaceTask result is overwritten unchecked; a failed load leaves the\n"
                + " half-built workspace in its slot."},
            {0x2C0158L, "Read one value and its children: WS_ReadRecord for the value, its name (checked against the saved handle), then\n"
                + " by type: tTokens (each %handle% constant, recursively), tSymbolTable (every entry), tFunction (header, locals,\n"
                + " lines), tWorkspace (its three handles), tPict (the picture). BUGS: no tNested case, so a nested array's elements\n"
                + " keep the saving session's handle values (dangling); the first WS_ReadRecord's error is ignored and the handle is\n"
                + " locked anyway; errors from the token-constant recursion are ignored."},
            {0x11083EL, "A first-axis-rotate B: checks only that A (depth 0) has rank <= 1 (else errNotInThisVersion), then calls\n"
                + " PrimDyadicRotate, the last-axis code. So 1 rotate-first M rotates each row; on a vector it is right."},
            {0x110326L, "A rotate B along the last axis: A (depth 0) rank <= 1 (errRank), counts via ObjToInteger, B via ObjDeepCopy;\n"
                + " byte booleans/pictures converted to and from bits. BUGS: with a bits/pict B, PopValue(&left) ($1103E4/$110420)\n"
                + " replaces A's integer copy with the original (float counts read as ints; the copy leaks); the ObjDeepCopy error\n"
                + " is not checked ($110492); the LENGTH ERROR exits ($1104D8, $11054A) leak the copy."},
            {0x160D2EL, "quad-NC B: B a character vector (else errNotInThisVersion; non-char errDomain). 0 if LookupName gives\n"
                + " errValue, 3 for a function, 2 for anything else (so labels, which are locked integer variables, give 2; the\n"
                + " manual's 1 never occurs; an invalid name gives 0). Another LookupName error returns without disposing the\n"
                + " result (leak). [JT242; via CallSystemName]"},
            {0x130504L, "natural log B, result float: LnX on every element (int via L2X, float, byte boolean) with no domain check, so\n"
                + " log 0 gives -INF and log -1 gives NaN instead of DOMAIN ERROR ($13061C, $1306C0)."},
            {0x1E0000L, "A/B, result float. No zero test: ints and floats via FODIV, so 1/0 = INF and 0/0 = NAN (SANE defaults) instead\n"
                + " of DOMAIN ERROR and 1; bits/bits via LDIVS, whose zero divisor gives 2147483647.\n"
                + " Type pairs: int with int/float; float with int/float/bits; bits with float/bits. BUG: int with bits (either\n"
                + " order) gives errDomain ($1E0192, $1E052A)."},
            {0x1F0000L, "AxB, result always float (SelectScalarKernel): ints converted with L2X, then FOMUL (no overflow). The\n"
                + " integer-result branches are unreachable. BUG: the float branch's bits x bits fast path (same-size bitmaps, all\n"
                + " indices 0, steps 1) is copied from the bit-result code: it skips a 14-byte BitMap header in the float result\n"
                + " and ANDs raw bitmap words into it ($1F07C4-$1F0808). Its entry test reads A6-$24, which is never written\n"
                + " ($1F0764), and checks only the left bitmap's size ($1F0740)."},
            {0x12003EL, "A!B = B! / (A! x (B-A)!) with IntFactorial (32-bit) and LMULS/LDIVS: wrong as soon as B > 12 (13! overflows),\n"
                + " e.g. 5!20. Non-integral floats -> errDomain. The integer test's tolerance is _X2L(quad-CT) ($12005C), which\n"
                + " rounds to 0, so only exact integers pass ($1201A6/$1201C8)."},
            {0x270000L, "A compress B along the last axis: A booleans (ObjToByteBool), one per element of the axis; bits B via byte\n"
                + " booleans. BUGS: DisposeIfTemp is applied to the new packed/picture result instead of the old value\n"
                + " ($27043C/$270460), which is then pushed (freed while in use, or the old value leaks), and the conversion's\n"
                + " error is ignored; a bits B's byte-boolean copy is never freed ($2700B0)."},
            {0x170304L, "read quad-SI: the state indicator from the exec stack: an entry for quote-quad input, execute and quad input, and\n"
                + " 'name [line' for each pending call. BUG: for a call item with no\n"
                + " line item before it, lineNo and linePos are uninitialized ($1703F8); every AppendData error but the last is\n"
                + " overwritten unchecked. [JT259; via CallSystemName]"},
            {0x1621C4L, "quad-NL B: the names of the classes in B (empty B errLength) as a character matrix, from the running function's\n"
                + " locals and the workspace (NLCollectFromSymtab, TextToCharMatrix). BUG: errors from those two jump to the exit without\n"
                + " DisposeValue(result) ($16237A, $1623C2, $162408). [JT245; via CallSystemName]"},
            {0x2E038EL, "read quad-PORTS: the AppleTalk users (NBP lookup into a 1 KB NewPtr buffer); assign does nothing. BUG: NewPtr is\n"
                + " not checked, and a pbCall error returns errNetError without DisposePtr ($2E0410). [JT332; via CallSystemName]"},
            {0x290000L, "A iota B: A must be a vector (errRank). For each element of B the first position in A, quad-IO + position, or\n"
                + " quad-IO + count(A) when absent. Linear search; floats compared exactly (FOCMP, no quad-CT, unlike '=').\n"
                + " The errDomain exit unlocks the result but never disposes it ($290818-$290834)."},
            {0x250360L, "grade up B: B must be a vector (else errRank); an int index vector from a bubble sort (passes until no swap),\n"
                + " unsupported types errDomain; quad-IO added at the end.\n"
                + " The errDomain path disposes the result but leaves B locked ($250250 in PrimGradeDown, same here)."},
            {0x250000L, "grade down B: as PrimGradeUp, in descending order. The errDomain path disposes the result but leaves B locked ($250250)."},
            {0x101278L, "Parse a numeric literal (text, len): blank-separated numbers, high minus, E exponent, into an int, float or\n"
                + " byte-boolean vector (scalar for one number) via Dec2X; pushes it. BUGS: each token is copied into a 30-byte\n"
                + " buffer with no length check ($10148E; a token over 29 characters overwrites the locals after it); the\n"
                + " NewValue error is stored but not checked before *result is used ($101386)."},
            {0x170206L, "assign quad-PP: ObjToInteger; accepts 4..19 ($17024C, $170262; the manual says 3..19), else errDomain; the\n"
                + " number stored is read from the original value, not the converted copy. [JT279; via CallSystemName]"},
            {0x1708E0L, "assign quad-PW: ObjToInteger; accepts 0..120 ($17092A, $170938; the manual says 12..255), else errDomain; the\n"
                + " number stored is read from the original value, not the converted copy. [JT284; via CallSystemName]"},
            // found in the second locals pass (MacAPLLocals2*)
            {0x102088L, "Convert a packed-boolean value to int in place (AssignIndexed only): grow the handle, then expand the bits\n"
                + " backwards. BUG: the BitMap header is copied to a stack local ($1020CA) and that copy is passed to GetBit, which\n"
                + " ignores baseAddr and reads at bitmap+14+row*rowBytes: bits 0..15 come from the copied first data word, every\n"
                + " later bit from this function's locals and saved registers. The baseAddr stores are dead."},
            {0x1021B6L, "Convert a packed-boolean value to float in place (AssignIndexed only); the same stack-copy BUG as\n"
                + " PackedBoolToIntInPlace: bits 16 and up are read from the stack."},
            {0xE08C2L, "Filter for the Edit Object (quad-EDIT name) dialog: on keys and item hits reads the name item and enables OK.\n"
                + " BUG: GetDialogItemText writes a Str255 into a 54-byte buffer at A6-$5C ($E0910, $E0AB0), the bottom of the frame:\n"
                + " a name over 53 characters overwrites the locals and saved argument registers, ~90 reach the saved A6/return."},
            {0x1114F8L, "transpose B: rank 0 returned as is, rank > 2 errNotInThisVersion; bits/pictures via byte booleans.\n"
                + " BUG: a vector becomes an n x 1 matrix (shape (n,1), data copied); APL's transpose of a vector is the vector."},
            {0x110880L, "format B: outputMode 6 with captureHandle = a new char value, DisplayValue, then the captured text becomes a\n"
                + " character matrix (TextToCharMatrix). BUG: when DisplayValue fails ($110910 -> $110914) the text is disposed but\n"
                + " outputMode and captureHandle are not restored, so later output goes into the freed handle."},
            {0x110AE4L, "ravel B: a rank-1 copy (pictures via ObjToPictureBitmap, bitmaps get a 1 x N BitMap, rowBytes <= $7FFF).\n"
                + " BUGS: the type is read ($110B1C) before the picture conversion, so ravel of a picture is a tPict holding bitmap\n"
                + " data and skips the bitmap fix-up; a bit matrix is copied with its rowBytes padding and then read as one row."},
        };
        for (Object[] x : c) {
            Function f = getFunctionAt(toAddr((Long) x[0]));
            if (f == null) { println("no function at " + Long.toHexString((Long) x[0])); continue; }
            f.setComment((String) x[1]);
        }
        println(c.length + " comments set");
    }
}
