// ==== PrintInputPrompt @ 000f0000  size 24  callers: InterpStep,PrintInputPrompt

/* Print 6 spaces [high; A_core] */

void __consulair PrintInputPrompt(void)

{
  undefined *frameMarker;
  
  PutChars(TokenByte_ARRAY_000f0108,6);
  return;
}


// ==== ReadLineChar @ 000f0018  size 236  callers: InterpStep,ReadLineChar

/* Read one queued character into the char vector *line, echoing it: backspace removes the last
   character (beep when empty); CR ends the line (returns -1); otherwise appended (returns 0). The
   growth is not checked. */

int __consulair ReadLineChar(APLVectorHandle line)

{
  APLVector *pAVar1;
  int *piVar2;
  int iVar3;
  TokenByte *elem;
  TokenByte ch;
  APLVectorHandle lineArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = (undefined *)((int)register_SP + -4);
  savedA5 = &A5;
  lineArg = line;
  iVar3 = InputAvailable();
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    ch = GetInputChar();
    if (ch == tokBackspace) {
      if ((*lineArg)->len == 0) {
        _SysBeep(1);
        iVar3 = 0;
      }
      else {
        iVar3 = (*lineArg)->len + -1;
        (*lineArg)->len = iVar3;
        SetValueCount((APLValueHandle)lineArg,iVar3);
        PutChar((int)(short)(char)ch);
        iVar3 = 0;
      }
    }
    else if (ch == tokCR) {
      PutChar(tokCR);
      iVar3 = -1;
    }
    else {
      PutChar((int)(short)(char)ch);
      if (ch == tokCR) {
        iVar3 = -1;
      }
      else {
        pAVar1 = *lineArg;
        piVar2 = &pAVar1->len;
        *piVar2 = *piVar2 + 1;
        iVar3 = pAVar1->len;
        SetValueCount((APLValueHandle)lineArg,iVar3);
        ElementPtr(&(*lineArg)->hdr,&elem,iVar3 + -1);
        *elem = ch;
        iVar3 = 0;
      }
    }
  }
  return iVar3;
}


