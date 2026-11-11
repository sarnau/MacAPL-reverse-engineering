// ==== NBP_RegisterName @ 002e0000  size 68  callers: NetOpen

/* .MPP csCode 253 [high; D_system] */

void __consulair NBP_RegisterName(int socket,int interval,byte *entry)

{
  short in_D3w;
  undefined1 auStack_48 [60];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_48 + 0x44;
  savedA5 = &A5;
  auStack_48._24_2_ = -10;
  auStack_48._26_2_ = 0xfd;
  auStack_48[0x33] = (undefined1)socket;
  auStack_48[0x1c] = auStack_48[0x33];
  auStack_48[0x37] = (undefined1)interval;
  auStack_48[0x1d] = auStack_48[0x37];
  auStack_48[0x22] = 1;
  auStack_48._30_4_ = entry;
  auStack_48._48_4_ = socket;
  auStack_48._52_4_ = interval;
  auStack_48._56_4_ = entry;
  pbCall((ParmBlkPtr)auStack_48,0,0xa004,in_D3w);
  return;
}


// ==== NBP_RemoveName @ 002e0044  size 50  callers: NetClose

/* .MPP csCode 252 [high; D_system] */

void __consulair NBP_RemoveName(byte *entityName)

{
  short in_D3w;
  undefined1 auStack_40 [52];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_40 + 0x3c;
  savedA5 = &A5;
  auStack_40._24_2_ = -10;
  auStack_40._26_2_ = 0xfc;
  auStack_40._30_4_ = entityName;
  auStack_40._48_4_ = entityName;
  pbCall((ParmBlkPtr)auStack_40,0,0xa004,in_D3w);
  return;
}


// ==== ATP_OpenSocket @ 002e0076  size 82  callers: NetOpen

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* .ATP csCode 254 [high; D_system] */

void __consulair ATP_OpenSocket(byte *socketOut)

{
  OSErr OVar1;
  short in_D3w;
  undefined1 auStack_40 [52];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_40 + 0x3c;
  savedA5 = &A5;
  auStack_40._24_2_ = -0xb;
  auStack_40._26_2_ = 0xfe;
  auStack_40[0x1c] = 0;
  auStack_40._30_2_ = 0;
  auStack_40[0x20] = 0;
  auStack_40[0x21] = 0;
  auStack_40._48_4_ = socketOut;
  OVar1 = pbCall((ParmBlkPtr)auStack_40,0,0xa004,in_D3w);
  if (OVar1 != noErr) {
    auStack_40[0x1c] = 0;
  }
  *(undefined1 *)auStack_40._48_4_ = auStack_40[0x1c];
  return;
}


// ==== ATP_CloseSocket @ 002e00c8  size 50  callers: NetClose

/* .ATP csCode 250 [high; D_system] */

void __consulair ATP_CloseSocket(int socket)

{
  short in_D3w;
  undefined1 auStack_40 [52];
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_40 + 0x3c;
  savedA5 = &A5;
  auStack_40._24_2_ = -0xb;
  auStack_40._26_2_ = 0xfa;
  auStack_40[0x33] = (undefined1)socket;
  auStack_40[0x1c] = auStack_40[0x33];
  auStack_40._48_4_ = socket;
  pbCall((ParmBlkPtr)auStack_40,0,0xa004,in_D3w);
  return;
}


// ==== NetOpen @ 002e00fa  size 586  callers: QuadPORTS_Get

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* select/open network kind; AppleTalk only [high; D_system] */

APLError __consulair NetOpen(int port)

{
  Byte BVar1;
  char *dst;
  byte bVar2;
  APLError AVar3;
  OSErr OVar4;
  short extraout_D0w;
  short extraout_D0w_00;
  short in_D3w;
  short extraout_D3w;
  bool bVar5;
  undefined1 auStackY_70 [18];
  char *local_5e;
  undefined2 local_56;
  undefined2 uStackY_52;
  undefined2 uStackY_50;
  undefined4 res;
  undefined4 uStack_44;
  int local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  local_10 = port;
  if (port == 0) {
    local_10 = 1;
  }
  if (gNetKind == local_10) {
    AVar3 = errNone;
  }
  else {
    if (gNetKind != 0) {
      AVar3 = NetClose();
      in_D3w = extraout_D3w;
      if (AVar3 != errNone) goto LAB_002e0122;
    }
    if (local_10 == 1) {
      bVar2 = PortBUse;
      if ((char)bVar2 < '\0') {
        bVar2 = SPConfig;
        if (((bVar2 & 0xf) != 0) && ((bVar2 & 0xf) != 1)) {
          return errNetNotAvailable;
        }
      }
      else {
        bVar2 = PortBUse;
        if ((bVar2 & 0xf) != 1) {
          return errNetNotAvailable;
        }
      }
      local_5e = "\x04.MPP";
      local_56 = 0;
      OVar4 = pbCall((ParmBlkPtr)auStackY_70,0,0xa000,in_D3w);
      if (OVar4 == noErr) {
        local_5e = "\x04.ATP";
        OVar4 = pbCall((ParmBlkPtr)auStackY_70,0,0xa000,in_D3w);
        if (OVar4 == noErr) {
          gNBPEntry.nteAddress.aNet = 0;
          gNBPEntry.nteAddress.aNode = 0;
          ATP_OpenSocket(&gNBPEntry.nteAddress.aSocket);
          if (extraout_D0w == 0) {
            uStackY_52 = 0x2e;
            uStackY_50 = 0x232;
            uStack_44 = _GetString(-0x3ee0);
            bVar5 = (StringHandle)uStack_44 == (StringHandle)0x0;
            if (!bVar5) {
              bVar5 = **(StringPtr *)uStack_44 == 0;
            }
            if (bVar5) {
              uStackY_52 = 0x2e;
              uStackY_50 = 0x252;
              uStack_44 = _GetString(0x155);
            }
            _BlockMove(*(StringPtr *)uStack_44,gNBPEntry.nteData + 2,
                       (int)(short)(char)(**(StringPtr *)uStack_44 + 1));
            dst = gNBPEntry.nteData + (byte)(**(StringPtr *)uStack_44 + 1) + 2;
            uStackY_50 = 0x2e;
            _ReleaseResource((Handle)uStack_44);
            uStackY_52 = 0x2e;
            uStackY_50 = 0x2a0;
            res = _GetString(0x156);
            _BlockMove(*(StringPtr *)res,dst,(int)(short)(char)(**(StringPtr *)res + 1));
            BVar1 = **(StringPtr *)res;
            uStackY_50 = 0x2e;
            _ReleaseResource((Handle)res);
            dst[(byte)(BVar1 + 1)] = '\x01';
            (dst + (byte)(BVar1 + 1))[1] = '*';
            NBP_RegisterName(2,8,(byte *)&gNBPEntry);
            if (extraout_D0w_00 == 0) {
              gNetKind = local_10;
              AVar3 = errNone;
            }
            else {
              AVar3 = errNetError;
            }
          }
          else {
            AVar3 = errNetError;
          }
        }
        else {
          AVar3 = errNetError;
        }
      }
      else {
        AVar3 = errNetError;
      }
    }
    else if (((local_10 == 2) || (local_10 == 3)) || (local_10 == 4)) {
      AVar3 = errNotInThisVersion;
    }
    else {
      AVar3 = errDomain;
    }
  }
LAB_002e0122:
  return AVar3;
}


// ==== NetClose @ 002e034c  size 66  callers: CmdQuit,NetClose,NetOpen

/* unregister and close socket [high; D_system] */

int __consulair NetClose(void)

{
  undefined *frameMarker;
  
  if (gNetKind != 0) {
    NBP_RemoveName((byte *)(gNBPEntry.nteData + 2));
    ATP_CloseSocket((uint)gNBPEntry.nteAddress.aSocket);
    gNetKind = 0;
  }
  return 0;
}


// ==== QuadPORTS_Get @ 002e038e  size 414  callers: jt_QuadPORTS_Get

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* read ⎕PORTS: AppleTalk users (NBP lookup); assign does nothing [JT332; via CallSystemName] */

APLError __consulair QuadPORTS_Get(APLValueHandle value)

{
  char *pcVar1;
  OSErr OVar2;
  short selector;
  undefined4 p;
  undefined4 uStack_50;
  undefined1 auStack_48 [30];
  char *pcStack_2a;
  undefined4 uStack_26;
  undefined2 uStack_22;
  undefined2 uStack_20;
  undefined2 uStack_1e;
  undefined4 uStack_18;
  undefined4 local_14;
  APLValueHandle local_10;
  undefined *savedA5;
  undefined *frameMarker;
  
  frameMarker = auStack_48 + 0x44;
  savedA5 = &A5;
  local_10 = value;
  local_14 = NetOpen(0);
  if (local_14 == errNone) {
    p = _NewPtr(0x400);
    auStack_48._24_2_ = -10;
    auStack_48._26_2_ = 0xfb;
    auStack_48[0x1c] = 5;
    auStack_48[0x1d] = 3;
    pcStack_2a = "\x01=\x06MacAPL\x01=";
    uStack_22 = 0x400;
    uStack_20 = 0xde;
    uStack_26 = p;
    OVar2 = pbCall((ParmBlkPtr)auStack_48,0,0xa004,selector);
    local_14 = SEXT24(OVar2);
    if (local_14 == 0) {
      uStack_18 = SEXT24((short)uStack_1e);
      _SetHandleSize((Handle)local_10,0x14);
      (*local_10)->size = 0x14;
      (*local_10)->rank = 1;
      (*local_10)[1].size = 0;
      uStack_50 = p;
      while (uStack_18 = uStack_18 + -1, uStack_18 != -1) {
        pcVar1 = (char *)(uStack_50 + 5);
        AppendData(local_10,(char *)(uStack_50 + 6),(int)(short)*pcVar1);
        pcVar1 = pcVar1 + (byte)(*pcVar1 + 1) + (byte)(pcVar1[(byte)(*pcVar1 + 1)] + 1);
        if (pcVar1[1] != '*') {
          AppendData(local_10,"@",1);
          AppendData(local_10,pcVar1 + 1,(int)(short)*pcVar1);
        }
        uStack_50 = (uint)(byte)(*pcVar1 + 1) + (int)pcVar1;
        if (uStack_18 != 0) {
          AppendData(local_10,"\r",1);
        }
      }
      local_14 = TextToCharMatrix(local_10);
      _DisposePtr((Ptr)p);
    }
    else {
      local_14 = errNetError;
    }
  }
  return local_14;
}


// ==== QuadPORTS_Set @ 002e052c  size 14  callers: jt_QuadPORTS_Set

/* assign ⎕PORTS [JT331; via CallSystemName] */

APLError __consulair QuadPORTS_Set(APLValueHandle value)

{
  undefined *frameMarker;
  
  return errNone;
}


