/* CODE 15 (the input prompt, line input for quad and quote-quad) in the form Consulair
 * Mac C 5.02 compiles into MacAPL's exact bytes: all 272 bytes of the segment; the 230
 * the compiler decides are identical, the 42 the linker fills in are consistent with
 * MacAPL's (the tool flags the lea of the string literal, $0008, as an "unexpected
 * opcode 41FA" only because its checker knows jmp/jsr/bsr fields, not lea d16(PC); the
 * literal sits at $0108 in both).
 *
 *   python3 Converted/tools/macemu/consulair.py compare-segment Reconstructed/consulair/CODE15.c 15
 *
 * Same behaviour as src/CODE15_input.c. What the exact form showed:
 *  - the six blanks at $0108 are no static array but a string literal, PutChars("      ", 6):
 *    Consulair puts literals after the segment's code (lea d16(PC)), a static array goes
 *    to the A5 globals; the two zero bytes after it are its NUL and the pad;
 *  - in ReadLineChar the CR case comes before the Backspace case in the source (the
 *    dispatch compares 8 then 13, but the case bodies are in the other order);
 *  - the empty-line test is if (len <= 0) on the unsigned len (move.l to D7, bhi);
 *    len == 0 compiles differently;
 *  - no locals are register variables; they are declared ch, elem, len;
 *  - ch is plain (signed) char: PutChar(ch) extends it.
 * The declarations below are only what CODE 15 needs, with the binary's offsets.
 */
typedef char **Handle;
typedef struct APLVector {
    long size; char flags; char flags2; short reserved;
    char **name; unsigned char type; unsigned char rank; short sysId;
    unsigned long len;                  /* +$10 */
} APLVector, **APLVectorHandle;
extern long InputAvailable();
extern char GetInputChar();
extern long PutChar();
extern long PutChars();
extern long SetValueCount();
extern long ElementPtr();

void PrintInputPrompt()
{
    PutChars("      ", 6L);
}

long ReadLineChar(line)
APLVectorHandle line;
{
    char ch;
    char *elem;
    unsigned long len;

    if (!InputAvailable())
        return 0;
    ch = GetInputChar();
    switch (ch) {
    case 13:
        PutChar(ch);
        return -1;
    case 8:
        len = (*line)->len;
        if (len <= 0) {
            SysBeep(1);
            return 0;
        }
        len--;
        (*line)->len = len;
        SetValueCount(line, len);
        PutChar(ch);
        return 0;
    }
    PutChar(ch);
    if (ch == 13)
        return -1;
    len = ++(*line)->len;
    SetValueCount(line, len);
    ElementPtr(*line, &elem, len - 1);
    *elem = ch;
    return 0;
}
