// ==== PrimGradeDown @ 00250000  size 860  callers: PrimGradeDown

/* grade down B: as PrimGradeUp, in descending order. The errDomain path disposes the result but
   leaves B locked ($250250). */

APLError __consulair PrimGradeDown(void)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  bool bVar7;
  undefined1 auStack_60 [40];
  uint outOfOrder;
  int j;
  int tmp;
  uint elemType;
  uint count;
  int i_or_swaps;
  APLError err;
  int *idx;
  byte *data;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = auStack_60 + 0x5c;
  err = PeekValue(&value,0);
  if (err == errNone) {
    if ((*value)->rank == 1) {
      elemType = (uint)(*value)->type;
      count = ValueCount(value);
      err = NewValue(&result,(char *)0x0,tInt,1,count);
      if (err == errNone) {
        (*result)[1].size = count;
        _HLock((Handle)result);
        _HLock((Handle)value);
        puVar6 = auStack_60;
        data = (byte *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
        idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        for (i_or_swaps = 0; i_or_swaps < (int)count; i_or_swaps = i_or_swaps + 1) {
          *idx = i_or_swaps;
          idx = idx + 1;
        }
        count = count - 1;
        idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        do {
          i_or_swaps = 0;
          for (j = 0; pbVar1 = data, j < (int)count; j = j + 1) {
            outOfOrder = 0;
            if (elemType == 1) {
              outOfOrder = (uint)(data[idx[j]] < data[idx[j + 1]]);
            }
            else if (elemType == 2) {
              outOfOrder = (uint)(*(int *)(data + idx[j] * 4) < *(int *)(data + idx[j + 1] * 4));
            }
            else if (elemType == 3) {
              iVar4 = idx[j];
              *(undefined4 *)(puVar6 + -4) = 0x2501e6;
              iVar3 = LMULS(iVar4,10);
              pbVar2 = data;
              iVar4 = idx[j + 1];
              *(undefined4 *)(puVar6 + -4) = 0x250202;
              iVar4 = LMULS(iVar4,10);
              *(byte **)(puVar6 + -4) = pbVar2 + iVar4;
              *(byte **)(puVar6 + -8) = pbVar1 + iVar3;
              *(undefined2 *)(puVar6 + -10) = 10;
              bVar7 = false;
              *(undefined4 *)(puVar6 + -0xe) = 0x25020e;
              _Pack4();
              puVar5 = puVar6 + -10;
              puVar6 = puVar6 + -10;
              if (bVar7) {
                outOfOrder = outOfOrder + 1;
                puVar6 = puVar5;
              }
            }
            else {
              if (elemType != 4) {
                *(undefined4 *)(puVar6 + -4) = 0x250258;
                DisposeValue(result);
                return errDomain;
              }
              outOfOrder = (uint)((char)data[idx[j]] < (char)data[idx[j + 1]]);
            }
            if (outOfOrder != 0) {
              i_or_swaps = i_or_swaps + 1;
              tmp = idx[j];
              idx[j] = idx[j + 1];
              idx[j + 1] = tmp;
            }
          }
        } while (i_or_swaps != 0);
        if (gTasks[gCurTask].quadIO != 0) {
          count = count + 1;
          idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
          for (i_or_swaps = 0; i_or_swaps < (int)count; i_or_swaps = i_or_swaps + 1) {
            *idx = *idx + 1;
            idx = idx + 1;
          }
        }
        *(undefined4 *)(puVar6 + -4) = 0x250342;
        _HUnlock((Handle)value);
        *(undefined4 *)(puVar6 + -4) = 0x250348;
        _HUnlock((Handle)result);
        *(undefined4 *)(puVar6 + -4) = 0x25034c;
        PopAndDispose();
        *(undefined4 *)(puVar6 + -4) = 0x250354;
        err = PushValue(result);
      }
    }
    else {
      err = errRank;
    }
  }
  return err;
}


// ==== PrimGradeUp @ 00250360  size 860  callers: PrimGradeUp

/* grade up B: B must be a vector (else errRank); an int index vector from a bubble sort (passes
   until no swap),
    unsupported types errDomain; quad-IO added at the end.
    The errDomain path disposes the result but leaves B locked ($250250 in PrimGradeDown, same
   here). */

APLError __consulair PrimGradeUp(void)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  char cVar7;
  bool bVar8;
  char cVar9;
  undefined1 auStack_60 [40];
  uint outOfOrder;
  int j;
  int tmp;
  uint elemType;
  uint count;
  int i_or_swaps;
  APLError err;
  int *idx;
  byte *data;
  APLValueHandle result;
  APLValueHandle value;
  undefined *frameMarker;
  
  frameMarker = auStack_60 + 0x5c;
  err = PeekValue(&value,0);
  if (err == errNone) {
    if ((*value)->rank == 1) {
      elemType = (uint)(*value)->type;
      count = ValueCount(value);
      err = NewValue(&result,(char *)0x0,tInt,1,count);
      if (err == errNone) {
        (*result)[1].size = count;
        _HLock((Handle)result);
        _HLock((Handle)value);
        puVar6 = auStack_60;
        data = (byte *)((int)&(*value)[1].size + (uint)(byte)((*value)->rank << 2));
        idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        for (i_or_swaps = 0; i_or_swaps < (int)count; i_or_swaps = i_or_swaps + 1) {
          *idx = i_or_swaps;
          idx = idx + 1;
        }
        count = count - 1;
        idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
        do {
          i_or_swaps = 0;
          for (j = 0; pbVar1 = data, j < (int)count; j = j + 1) {
            outOfOrder = 0;
            if (elemType == 1) {
              outOfOrder = (uint)(data[idx[j + 1]] < data[idx[j]]);
            }
            else if (elemType == 2) {
              outOfOrder = (uint)(*(int *)(data + idx[j + 1] * 4) < *(int *)(data + idx[j] * 4));
            }
            else if (elemType == 3) {
              iVar4 = idx[j];
              *(undefined4 *)(puVar6 + -4) = 0x250546;
              iVar3 = LMULS(iVar4,10);
              pbVar2 = data;
              iVar4 = idx[j + 1];
              *(undefined4 *)(puVar6 + -4) = 0x250562;
              iVar4 = LMULS(iVar4,10);
              *(byte **)(puVar6 + -4) = pbVar2 + iVar4;
              *(byte **)(puVar6 + -8) = pbVar1 + iVar3;
              *(undefined2 *)(puVar6 + -10) = 10;
              cVar7 = '\0';
              bVar8 = false;
              cVar9 = '\0';
              *(undefined4 *)(puVar6 + -0xe) = 0x25056e;
              _Pack4();
              puVar5 = puVar6 + -10;
              puVar6 = puVar6 + -10;
              if (!bVar8 && cVar9 == cVar7) {
                outOfOrder = outOfOrder + 1;
                puVar6 = puVar5;
              }
            }
            else {
              if (elemType != 4) {
                *(undefined4 *)(puVar6 + -4) = 0x2505b8;
                DisposeValue(result);
                return errDomain;
              }
              outOfOrder = (uint)((char)data[idx[j + 1]] < (char)data[idx[j]]);
            }
            if (outOfOrder != 0) {
              i_or_swaps = i_or_swaps + 1;
              tmp = idx[j];
              idx[j] = idx[j + 1];
              idx[j + 1] = tmp;
            }
          }
        } while (i_or_swaps != 0);
        if (gTasks[gCurTask].quadIO != 0) {
          count = count + 1;
          idx = (int *)((int)&(*result)[1].size + (uint)(byte)((*result)->rank << 2));
          for (i_or_swaps = 0; i_or_swaps < (int)count; i_or_swaps = i_or_swaps + 1) {
            *idx = *idx + 1;
            idx = idx + 1;
          }
        }
        *(undefined4 *)(puVar6 + -4) = 0x2506a2;
        _HUnlock((Handle)value);
        *(undefined4 *)(puVar6 + -4) = 0x2506a8;
        _HUnlock((Handle)result);
        *(undefined4 *)(puVar6 + -4) = 0x2506ac;
        PopAndDispose();
        *(undefined4 *)(puVar6 + -4) = 0x2506b4;
        err = PushValue(result);
      }
    }
    else {
      err = errRank;
    }
  }
  return err;
}


