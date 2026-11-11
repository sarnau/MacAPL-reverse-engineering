// ==== NBP_RegisterName @ 002e0000  size 68  callers: NetOpen

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* .MPP csCode 253 [high; D_system] */

OSErr __consulair NBP_RegisterName(int interval,int count,byte *nte)

{
  OSErr OVar1;
  short in_D3w;
  byte pb [48];
  int intervalArg;
  int countArg;
  byte *nteArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pb[0x18] = 0xff;
  pb[0x19] = 0xf6;
  pb[0x1a] = 0;
  pb[0x1b] = 0xfd;
  intervalArg._3_1_ = (byte)interval;
  pb[0x1c] = (byte)intervalArg;
  countArg._3_1_ = (byte)count;
  pb[0x1d] = (byte)countArg;
  pb[0x22] = 1;
  pb._30_4_ = nte;
  OVar1 = pbCall((ParmBlkPtr)pb,0,0xa004,in_D3w);
  return OVar1;
}


// ==== NBP_RemoveName @ 002e0044  size 50  callers: NetClose

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* .MPP csCode 252 [high; D_system] */

OSErr __consulair NBP_RemoveName(byte *entityName)

{
  OSErr OVar1;
  short in_D3w;
  byte pb [48];
  byte *entityArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pb[0x18] = 0xff;
  pb[0x19] = 0xf6;
  pb[0x1a] = 0;
  pb[0x1b] = 0xfc;
  pb._30_4_ = entityName;
  OVar1 = pbCall((ParmBlkPtr)pb,0,0xa004,in_D3w);
  return OVar1;
}


// ==== ATP_OpenSocket @ 002e0076  size 82  callers: NetOpen

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* .ATP csCode 254 [high; D_system] */

OSErr __consulair ATP_OpenSocket(byte *socketOut)

{
  OSErr OVar1;
  short in_D3w;
  byte pb [48];
  byte *socketOutArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pb[0x18] = 0xff;
  pb[0x19] = 0xf5;
  pb[0x1a] = 0;
  pb[0x1b] = 0xfe;
  pb[0x1c] = 0;
  pb[0x1e] = 0;
  pb[0x1f] = 0;
  pb[0x20] = 0;
  pb[0x21] = 0;
  OVar1 = pbCall((ParmBlkPtr)pb,0,0xa004,in_D3w);
  if (OVar1 != noErr) {
    pb[0x1c] = 0;
  }
  *socketOut = pb[0x1c];
  OVar1._0_1_ = pb[0x10];
  OVar1._1_1_ = pb[0x11];
  return OVar1;
}


// ==== ATP_CloseSocket @ 002e00c8  size 50  callers: NetClose

/* WARNING: Enum "OSErrCode": Some values do not have unique names */
/* .ATP csCode 250 [high; D_system] */

OSErr __consulair ATP_CloseSocket(int socket)

{
  OSErr OVar1;
  short in_D3w;
  byte pb [48];
  int socketArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  pb[0x18] = 0xff;
  pb[0x19] = 0xf5;
  pb[0x1a] = 0;
  pb[0x1b] = 0xfa;
  socketArg._3_1_ = (byte)socket;
  pb[0x1c] = (byte)socketArg;
  OVar1 = pbCall((ParmBlkPtr)pb,0,0xa004,in_D3w);
  return OVar1;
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
  APLError err;
  int kind;
  undefined *savedA5;
  undefined *frameMarker;
  
  kind = port;
  if (port == 0) {
    kind = 1;
  }
  if (gNetKind == kind) {
    AVar3 = errNone;
  }
  else {
    if (gNetKind != 0) {
      AVar3 = NetClose();
      in_D3w = extraout_D3w;
      if (AVar3 != errNone) goto LAB_002e0122;
    }
    if (kind == 1) {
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
          OVar4 = ATP_OpenSocket(&gNBPEntry.nteAddress.aSocket);
          if (OVar4 == noErr) {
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
            OVar4 = NBP_RegisterName(2,8,(byte *)&gNBPEntry);
            if (OVar4 == noErr) {
              gNetKind = kind;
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
    else if (((kind == 2) || (kind == 3)) || (kind == 4)) {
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
/* read quad-PORTS: the AppleTalk users (NBP lookup into a 1 KB NewPtr buffer); assign does nothing.
   BUG: NewPtr is
    not checked, and a pbCall error returns errNetError without DisposePtr ($2E0410). [JT332; via
   CallSystemName] */

APLError __consulair QuadPORTS_Get(APLValueHandle value)

{
  byte *pbVar1;
  APLError AVar2;
  OSErr OVar3;
  short selector;
  byte *p_00;
  byte *p;
  Ptr buf;
  byte nbpPB [44];
  int count;
  APLError err;
  APLValueHandle valueArg;
  undefined *savedA5;
  undefined *frameMarker;
  
  AVar2 = NetOpen(0);
  if (AVar2 == errNone) {
    p_00 = (byte *)_NewPtr(0x400);
    nbpPB[0x18] = 0xff;
    nbpPB[0x19] = 0xf6;
    nbpPB[0x1a] = 0;
    nbpPB[0x1b] = 0xfb;
    nbpPB[0x1c] = 5;
    nbpPB[0x1d] = 3;
    nbpPB._30_4_ = s___MacAPL___002e0546;
    nbpPB[0x26] = 4;
    nbpPB[0x27] = 0;
    nbpPB[0x28] = 0;
    nbpPB[0x29] = 0xde;
    nbpPB._34_4_ = p_00;
    OVar3 = pbCall((ParmBlkPtr)nbpPB,0,0xa004,selector);
    if (OVar3 == noErr) {
      count = (int)(short)nbpPB._42_2_;
      _SetHandleSize((Handle)value,0x14);
      (*value)->size = 0x14;
      (*value)->rank = 1;
      (*value)[1].size = 0;
      p = p_00;
      while (count = count + -1, count != -1) {
        pbVar1 = p + 5;
        AppendData(value,p + 6,(int)(short)(char)*pbVar1);
        pbVar1 = pbVar1 + (byte)(*pbVar1 + 1) + (byte)(pbVar1[(byte)(*pbVar1 + 1)] + 1);
        if (pbVar1[1] != 0x2a) {
          AppendData(value,"@",1);
          AppendData(value,pbVar1 + 1,(int)(short)(char)*pbVar1);
        }
        p = pbVar1 + (byte)(*pbVar1 + 1);
        if (count != 0) {
          AppendData(value,"\r",1);
        }
      }
      AVar2 = TextToCharMatrix(value);
      _DisposePtr((Ptr)p_00);
    }
    else {
      AVar2 = errNetError;
    }
  }
  return AVar2;
}


// ==== QuadPORTS_Set @ 002e052c  size 14  callers: jt_QuadPORTS_Set

/* assign ⎕PORTS [JT331; via CallSystemName] */

APLError __consulair QuadPORTS_Set(APLValueHandle value)

{
  undefined *frameMarker;
  
  return errNone;
}


