/* A stand-in for CODE 47, which is not in MacAPL's file (it held the workspace saver;
 * src/CODE47_save.c is a new one). MacAPL's jump table keeps its two entries, at $0000
 * and $0010, so the first function here is 16 bytes long. The table also has an entry
 * for ReturnZero (CODE 2 $0020) that no instruction in MacAPL uses: the linker makes
 * one only when a module of another segment refers to it, and the only segment that
 * could is the missing one; JT333 refers to it here for that reason. The same goes for
 * SFPutFile (CODE 9 $0068): its entry is used by nothing in MacAPL, and the saver's Save
 * dialog is what would call it. */
extern int ReturnZero();
extern long SFPutFile();

long JT334()
{
#asm
    nop
#endasm
    return 0;
}

long JT333()
{
    SFPutFile(0L, 0L, 0L, 0L, 0L);
    return ReturnZero(0L);
}
