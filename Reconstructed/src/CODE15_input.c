/* CODE 15 - the input prompt and line input for quad and quote-quad.
 *
 * Reconstructed from the 68000 code; behaviour, bugs included, follows the
 * binary. See ANALYSIS.md section 9 for the bugs marked BUG.
 */
#include "MacAPL.h"

/* The six-blank indent of the input prompt ($F0108) */
static TokenByte sPromptBlanks[6] = { ' ', ' ', ' ', ' ', ' ', ' ' };

/* Print the input prompt: six blanks. ($F0000) */
void PrintInputPrompt(void)
{
    PutChars(sPromptBlanks, 6);
}

/* Take one queued character into the char vector *line and echo it.
   Backspace removes the last character (beep when the line is empty), CR ends
   the line (returns -1), anything else is appended (returns 0). ($F0018) */
long ReadLineChar(APLVectorHandle line)
{
    TokenByte ch;
    unsigned long len;
    TokenByte *elem;

    if (!InputAvailable())
        return 0;
    ch = GetInputChar();
    switch (ch) {
    case tokBackspace:
        len = (*line)->len;
        if (len == 0) {
            SysBeep(1);
            return 0;
        }
        len--;
        (*line)->len = len;
        SetValueCount((APLValueHandle)line, len);
        PutChar((signed char)ch);
        return 0;
    case tokCR:
        PutChar((signed char)ch);
        return -1;
    }
    PutChar((signed char)ch);
    if (ch == tokCR)            /* dead: CR was handled above */
        return -1;
    len = ++(*line)->len;
    /* BUG: SetValueCount is unchecked; if the line can't grow, the store below
       writes past the end of the handle */
    SetValueCount((APLValueHandle)line, len);
    ElementPtr(&(*line)->hdr, (void **)&elem, len - 1);
    *elem = ch;
    return 0;
}
