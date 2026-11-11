; CODE 13  (2008 bytes; first jump-table entry at A5+$04B8, 8 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT152:
  000000  4e56ffca             link.w   a6, #$ffca
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  42a7                 clr.l    -(a7)
  00000A  a924                 _FrontWindow                             ; trap $A924
  00000C  205f                 movea.l  (a7)+, a0
  00000E  2d48fff4             move.l   a0, -$c(a6)
  000012  206efff4             movea.l  -$c(a6), a0
  000016  3028006c             move.w   $6c(a0), d0
  00001A  4efa00ca             jmp      loc_00E6(pc)

loc_001E:
  00001E  a850                 _InitCursor                              ; trap $A850
  000020  4267                 clr.w    -(a7)
  000022  3f3c0148             move.w   #$148, -(a7)
  000026  42a7                 clr.l    -(a7)
  000028  a988                 _CautionAlert                            ; trap $A988
  00002A  301f                 move.w   (a7)+, d0
  00002C  0c400001             cmpi.w   #$1, d0
  000030  66000006             bne.w    loc_0038

loc_0034:
  000034  4e5e                 unlk     a6
  000036  4e75                 rts

loc_0038:
  000038  486deda8             pea.l    -$1258(a5)
  00003C  201f                 move.l   (a7)+, d0
  00003E  4281                 clr.l    d1
  000040  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000044  0c6dffeaedac         cmpi.w   #$ffea, -$1254(a5)
  00004A  6706                 beq.b    loc_0052
  00004C  0c6dffe9edac         cmpi.w   #$ffe9, -$1254(a5)

loc_0052:
  000052  67000006             beq.w    loc_005A
  000056  7015                 moveq    #$15, d0
  000058  60da                 bra.b    loc_0034

loc_005A:
  00005A  42a7                 clr.l    -(a7)
  00005C  42a7                 clr.l    -(a7)
  00005E  a924                 _FrontWindow                             ; trap $A924
  000060  205f                 movea.l  (a7)+, a0
  000062  2f08                 move.l   a0, -(a7)
  000064  a917                 _GetWRefCon                              ; trap $A917
  000066  201f                 move.l   (a7)+, d0
  000068  3b40f79c             move.w   d0, -$864(a5)
  00006C  486deda8             pea.l    -$1258(a5)
  000070  201f                 move.l   (a7)+, d0
  000072  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  000076  41edf79e             lea.l    -$862(a5), a0
  00007A  302df79c             move.w   -$864(a5), d0
  00007E  c1fc00d2             muls.w   #$d2, d0
  000082  d1c0                 adda.l   d0, a0
  000084  2f280014             move.l   $14(a0), -(a7)
  000088  a92d                 _CloseWindow                             ; trap $A92D
  00008A  41edf79e             lea.l    -$862(a5), a0
  00008E  302df79c             move.w   -$864(a5), d0
  000092  c1fc00d2             muls.w   #$d2, d0
  000096  d1c0                 adda.l   d0, a0
  000098  206800b4             movea.l  $b4(a0), a0
  00009C  a02a                 _HUnlock                                 ; trap $A02A
  00009E  41edf79e             lea.l    -$862(a5), a0
  0000A2  302df79c             move.w   -$864(a5), d0
  0000A6  c1fc00d2             muls.w   #$d2, d0
  0000AA  d1c0                 adda.l   d0, a0
  0000AC  2f2800b4             move.l   $b4(a0), -(a7)
  0000B0  a9cd                 _TEDispose                               ; trap $A9CD
  0000B2  41edf79e             lea.l    -$862(a5), a0
  0000B6  302df79c             move.w   -$864(a5), d0
  0000BA  c1fc00d2             muls.w   #$d2, d0
  0000BE  d1c0                 adda.l   d0, a0
  0000C0  4290                 clr.l    (a0)
  0000C2  41edf130             lea.l    -$ed0(a5), a0
  0000C6  302df12e             move.w   -$ed2(a5), d0
  0000CA  c1fc019a             muls.w   #$19a, d0
  0000CE  d1c0                 adda.l   d0, a0
  0000D0  217cffffffff012a     move.l   #$ffffffff, $12a(a0)
  0000D8  4efa001e             jmp      loc_00F8(pc)

loc_00DC:
  0000DC  3f3c0001             move.w   #$1, -(a7)
  0000E0  a9c8                 _SysBeep                                 ; trap $A9C8
  0000E2  4efa0014             jmp      loc_00F8(pc)

loc_00E6:
  0000E6  0c400084             cmpi.w   #$84, d0
  0000EA  6700ff32             beq.w    loc_001E
  0000EE  0c400085             cmpi.w   #$85, d0
  0000F2  6700ff2a             beq.w    loc_001E
  0000F6  60e4                 bra.b    loc_00DC

loc_00F8:
  0000F8  4280                 clr.l    d0
  0000FA  6000ff38             bra.w    loc_0034

JT154:
  0000FE  4e56ffcc             link.w   a6, #$ffcc
  000102  2d4efffc             move.l   a6, -$4(a6)
  000106  42a7                 clr.l    -(a7)
  000108  42a7                 clr.l    -(a7)
  00010A  a924                 _FrontWindow                             ; trap $A924
  00010C  205f                 movea.l  (a7)+, a0
  00010E  2b48ed9c             move.l   a0, -$1264(a5)
  000112  2f08                 move.l   a0, -(a7)
  000114  a917                 _GetWRefCon                              ; trap $A917
  000116  201f                 move.l   (a7)+, d0
  000118  2d40fff4             move.l   d0, -$c(a6)
  00011C  206ded9c             movea.l  -$1264(a5), a0
  000120  3028006c             move.w   $6c(a0), d0
  000124  4efa00b6             jmp      loc_01DC(pc)

loc_0128:
  000128  41edf130             lea.l    -$ed0(a5), a0
  00012C  202efff4             move.l   -$c(a6), d0
  000130  223c0000019a         move.l   #$19a, d1
  000136  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00013A  d1c1                 adda.l   d1, a0
  00013C  2f2800a4             move.l   $a4(a0), -(a7)
  000140  a9d6                 _TECut                                   ; trap $A9D6
  000142  4efa00ac             jmp      loc_01F0(pc)

loc_0146:
  000146  41edf79e             lea.l    -$862(a5), a0
  00014A  202efff4             move.l   -$c(a6), d0
  00014E  223c000000d2         move.l   #$d2, d1
  000154  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000158  d1c1                 adda.l   d1, a0
  00015A  2f2800b4             move.l   $b4(a0), -(a7)
  00015E  a9d6                 _TECut                                   ; trap $A9D6
  000160  41edf79e             lea.l    -$862(a5), a0
  000164  202efff4             move.l   -$c(a6), d0
  000168  223c000000d2         move.l   #$d2, d1
  00016E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000172  d1c1                 adda.l   d1, a0
  000174  202800b4             move.l   $b4(a0), d0
  000178  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60
  00017C  41edf79e             lea.l    -$862(a5), a0
  000180  202efff4             move.l   -$c(a6), d0
  000184  223c000000d2         move.l   #$d2, d1
  00018A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00018E  d1c1                 adda.l   d1, a0
  000190  08e8000700d0         bset.b   #$7, $d0(a0)
  000196  4efa0058             jmp      loc_01F0(pc)

loc_019A:
  00019A  41edf79e             lea.l    -$862(a5), a0
  00019E  202efff4             move.l   -$c(a6), d0
  0001A2  223c000000d2         move.l   #$d2, d1
  0001A8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001AC  d1c1                 adda.l   d1, a0
  0001AE  2f2800b4             move.l   $b4(a0), -(a7)
  0001B2  a9d6                 _TECut                                   ; trap $A9D6
  0001B4  41edf79e             lea.l    -$862(a5), a0
  0001B8  202efff4             move.l   -$c(a6), d0
  0001BC  223c000000d2         move.l   #$d2, d1
  0001C2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001C6  d1c1                 adda.l   d1, a0
  0001C8  08e8000700d0         bset.b   #$7, $d0(a0)
  0001CE  4efa0020             jmp      loc_01F0(pc)

loc_01D2:
  0001D2  7011                 moveq    #$11, d0

loc_01D4:
  0001D4  4e5e                 unlk     a6
  0001D6  4e75                 rts
  0001D8  4efa0016             jmp      loc_01F0(pc)

loc_01DC:
  0001DC  0640ff80             addi.w   #$ff80, d0
  0001E0  6700ff46             beq.w    loc_0128
  0001E4  5940                 subq.w   #$4, d0
  0001E6  6700ff5e             beq.w    loc_0146
  0001EA  5340                 subq.w   #$1, d0
  0001EC  67ac                 beq.b    loc_019A
  0001EE  60e2                 bra.b    loc_01D2

loc_01F0:
  0001F0  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  0001F6  206dee26             movea.l  -$11da(a5), a0
  0001FA  4280                 clr.l    d0
  0001FC  a024                 _SetHandleSize                           ; trap $A024
  0001FE  42a7                 clr.l    -(a7)
  000200  a9fa                 _UnloadScrap                             ; trap $A9FA
  000202  201f                 move.l   (a7)+, d0
  000204  4eba04c8             jsr      JT149(pc)
  000208  4280                 clr.l    d0
  00020A  60c8                 bra.b    loc_01D4

JT153:
  00020C  4e56ffcc             link.w   a6, #$ffcc
  000210  2d4efffc             move.l   a6, -$4(a6)
  000214  42a7                 clr.l    -(a7)
  000216  42a7                 clr.l    -(a7)
  000218  a924                 _FrontWindow                             ; trap $A924
  00021A  205f                 movea.l  (a7)+, a0
  00021C  2b48ed9c             move.l   a0, -$1264(a5)
  000220  2f08                 move.l   a0, -(a7)
  000222  a917                 _GetWRefCon                              ; trap $A917
  000224  201f                 move.l   (a7)+, d0
  000226  2d40fff4             move.l   d0, -$c(a6)
  00022A  206ded9c             movea.l  -$1264(a5), a0
  00022E  3028006c             move.w   $6c(a0), d0
  000232  4efa0048             jmp      loc_027C(pc)

loc_0236:
  000236  41edf130             lea.l    -$ed0(a5), a0
  00023A  202efff4             move.l   -$c(a6), d0
  00023E  223c0000019a         move.l   #$19a, d1
  000244  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000248  d1c1                 adda.l   d1, a0
  00024A  2f2800a4             move.l   $a4(a0), -(a7)
  00024E  a9d5                 _TECopy                                  ; trap $A9D5
  000250  4efa003a             jmp      loc_028C(pc)

loc_0254:
  000254  41edf79e             lea.l    -$862(a5), a0
  000258  202efff4             move.l   -$c(a6), d0
  00025C  223c000000d2         move.l   #$d2, d1
  000262  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000266  d1c1                 adda.l   d1, a0
  000268  2f2800b4             move.l   $b4(a0), -(a7)
  00026C  a9d5                 _TECopy                                  ; trap $A9D5
  00026E  4efa001c             jmp      loc_028C(pc)

loc_0272:
  000272  7011                 moveq    #$11, d0
  000274  4ead00fa             jsr      $fa(a5)                         ; -> CODE 1 Signal (JT27)
  000278  4efa0012             jmp      loc_028C(pc)

loc_027C:
  00027C  0640ff80             addi.w   #$ff80, d0
  000280  67b4                 beq.b    loc_0236
  000282  5940                 subq.w   #$4, d0
  000284  67ce                 beq.b    loc_0254
  000286  5340                 subq.w   #$1, d0
  000288  67ca                 beq.b    loc_0254
  00028A  60e6                 bra.b    loc_0272

loc_028C:
  00028C  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  000292  206dee26             movea.l  -$11da(a5), a0
  000296  4280                 clr.l    d0
  000298  a024                 _SetHandleSize                           ; trap $A024
  00029A  42a7                 clr.l    -(a7)
  00029C  a9fa                 _UnloadScrap                             ; trap $A9FA
  00029E  201f                 move.l   (a7)+, d0
  0002A0  4eba042c             jsr      JT149(pc)
  0002A4  4e5e                 unlk     a6
  0002A6  4e75                 rts

JT151:
  0002A8  4e56ffba             link.w   a6, #$ffba
  0002AC  2d4efffc             move.l   a6, -$4(a6)
  0002B0  302dee2a             move.w   -$11d6(a5), d0
  0002B4  4efa001c             jmp      loc_02D2(pc)

loc_02B8:
  0002B8  7011                 moveq    #$11, d0

loc_02BA:
  0002BA  4e5e                 unlk     a6
  0002BC  4e75                 rts

loc_02BE:
  0002BE  4ead0412             jsr      $412(a5)                        ; -> CODE 9 JT126
  0002C2  42a7                 clr.l    -(a7)
  0002C4  a9fa                 _UnloadScrap                             ; trap $A9FA
  0002C6  201f                 move.l   (a7)+, d0
  0002C8  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  0002CE  4efa000a             jmp      loc_02DA(pc)

loc_02D2:
  0002D2  4a40                 tst.w    d0
  0002D4  67e8                 beq.b    loc_02BE
  0002D6  5540                 subq.w   #$2, d0
  0002D8  67de                 beq.b    loc_02B8

loc_02DA:
  0002DA  42a7                 clr.l    -(a7)
  0002DC  a924                 _FrontWindow                             ; trap $A924
  0002DE  205f                 movea.l  (a7)+, a0
  0002E0  2d48fff4             move.l   a0, -$c(a6)
  0002E4  42a7                 clr.l    -(a7)
  0002E6  2f2efff4             move.l   -$c(a6), -(a7)
  0002EA  a917                 _GetWRefCon                              ; trap $A917
  0002EC  201f                 move.l   (a7)+, d0
  0002EE  2d40fff0             move.l   d0, -$10(a6)
  0002F2  206efff4             movea.l  -$c(a6), a0
  0002F6  3028006c             move.w   $6c(a0), d0
  0002FA  4efa0126             jmp      loc_0422(pc)

loc_02FE:
  0002FE  41edf130             lea.l    -$ed0(a5), a0
  000302  202efff0             move.l   -$10(a6), d0
  000306  223c0000019a         move.l   #$19a, d1
  00030C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000310  d1c1                 adda.l   d1, a0
  000312  0ca80000000100a8     cmpi.l   #$1, $a8(a0)
  00031A  6700000a             beq.w    loc_0326
  00031E  3f3c0001             move.w   #$1, -(a7)
  000322  a9c8                 _SysBeep                                 ; trap $A9C8
  000324  6094                 bra.b    loc_02BA

loc_0326:
  000326  3d780ab0ffee         move.w   $ab0.w, -$12(a6)
  00032C  20780ab4             movea.l  $ab4.w, a0
  000330  a029                 _HLock                                   ; trap $A029
  000332  20780ab4             movea.l  $ab4.w, a0
  000336  2d50ffe2             move.l   (a0), -$1e(a6)
  00033A  41edf130             lea.l    -$ed0(a5), a0
  00033E  202efff0             move.l   -$10(a6), d0
  000342  223c0000019a         move.l   #$19a, d1
  000348  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00034C  d1c1                 adda.l   d1, a0
  00034E  2d6800b0ffea         move.l   $b0(a0), -$16(a6)

loc_0354:
  000354  536effee             subq.w   #$1, -$12(a6)
  000358  302effee             move.w   -$12(a6), d0
  00035C  5240                 addq.w   #$1, d0
  00035E  4a40                 tst.w    d0
  000360  6700001c             beq.w    loc_037E
  000364  52aeffe2             addq.l   #$1, -$1e(a6)
  000368  206effe2             movea.l  -$1e(a6), a0
  00036C  1228ffff             move.b   -$1(a0), d1
  000370  4881                 ext.w    d1
  000372  48c1                 ext.l    d1
  000374  202effea             move.l   -$16(a6), d0
  000378  4ead0082             jsr      $82(a5)                         ; -> CODE 1 JT12
  00037C  60d6                 bra.b    loc_0354

loc_037E:
  00037E  20780ab4             movea.l  $ab4.w, a0
  000382  a02a                 _HUnlock                                 ; trap $A02A
  000384  4efa00b0             jmp      loc_0436(pc)

loc_0388:
  000388  41edf79e             lea.l    -$862(a5), a0
  00038C  202efff0             move.l   -$10(a6), d0
  000390  223c000000d2         move.l   #$d2, d1
  000396  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00039A  d1c1                 adda.l   d1, a0
  00039C  2f2800b4             move.l   $b4(a0), -(a7)
  0003A0  a9db                 _TEPaste                                 ; trap $A9DB
  0003A2  41edf79e             lea.l    -$862(a5), a0
  0003A6  202efff0             move.l   -$10(a6), d0
  0003AA  223c000000d2         move.l   #$d2, d1
  0003B0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003B4  d1c1                 adda.l   d1, a0
  0003B6  202800b4             move.l   $b4(a0), d0
  0003BA  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60
  0003BE  41edf79e             lea.l    -$862(a5), a0
  0003C2  202efff0             move.l   -$10(a6), d0
  0003C6  223c000000d2         move.l   #$d2, d1
  0003CC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003D0  d1c1                 adda.l   d1, a0
  0003D2  08e8000700d0         bset.b   #$7, $d0(a0)
  0003D8  4efa005c             jmp      loc_0436(pc)

loc_03DC:
  0003DC  41edf79e             lea.l    -$862(a5), a0
  0003E0  202efff0             move.l   -$10(a6), d0
  0003E4  223c000000d2         move.l   #$d2, d1
  0003EA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003EE  d1c1                 adda.l   d1, a0
  0003F0  2f2800b4             move.l   $b4(a0), -(a7)
  0003F4  a9db                 _TEPaste                                 ; trap $A9DB
  0003F6  41edf79e             lea.l    -$862(a5), a0
  0003FA  202efff0             move.l   -$10(a6), d0
  0003FE  223c000000d2         move.l   #$d2, d1
  000404  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000408  d1c1                 adda.l   d1, a0
  00040A  08e8000700d0         bset.b   #$7, $d0(a0)
  000410  4efa0024             jmp      loc_0436(pc)

loc_0414:
  000414  3f3c0001             move.w   #$1, -(a7)
  000418  a9c8                 _SysBeep                                 ; trap $A9C8
  00041A  4efa001a             jmp      loc_0436(pc)
  00041E  4efa0016             jmp      loc_0436(pc)

loc_0422:
  000422  0640ff80             addi.w   #$ff80, d0
  000426  6700fed6             beq.w    loc_02FE
  00042A  5940                 subq.w   #$4, d0
  00042C  6700ff5a             beq.w    loc_0388
  000430  5340                 subq.w   #$1, d0
  000432  67a8                 beq.b    loc_03DC
  000434  60de                 bra.b    loc_0414

loc_0436:
  000436  6000fe82             bra.w    loc_02BA

JT148:
  00043A  4e56ffc8             link.w   a6, #$ffc8
  00043E  2d4efffc             move.l   a6, -$4(a6)
  000442  42a7                 clr.l    -(a7)
  000444  a924                 _FrontWindow                             ; trap $A924
  000446  205f                 movea.l  (a7)+, a0
  000448  2d48fff4             move.l   a0, -$c(a6)
  00044C  42a7                 clr.l    -(a7)
  00044E  2f2efff4             move.l   -$c(a6), -(a7)
  000452  a917                 _GetWRefCon                              ; trap $A917
  000454  201f                 move.l   (a7)+, d0
  000456  2d40fff0             move.l   d0, -$10(a6)
  00045A  206efff4             movea.l  -$c(a6), a0
  00045E  3028006c             move.w   $6c(a0), d0
  000462  4efa0098             jmp      loc_04FC(pc)

loc_0466:
  000466  41edf79e             lea.l    -$862(a5), a0
  00046A  202efff0             move.l   -$10(a6), d0
  00046E  223c000000d2         move.l   #$d2, d1
  000474  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000478  d1c1                 adda.l   d1, a0
  00047A  2f2800b4             move.l   $b4(a0), -(a7)
  00047E  a9d7                 _TEDelete                                ; trap $A9D7
  000480  41edf79e             lea.l    -$862(a5), a0
  000484  202efff0             move.l   -$10(a6), d0
  000488  223c000000d2         move.l   #$d2, d1
  00048E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000492  d1c1                 adda.l   d1, a0
  000494  202800b4             move.l   $b4(a0), d0
  000498  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60
  00049C  41edf79e             lea.l    -$862(a5), a0
  0004A0  202efff0             move.l   -$10(a6), d0
  0004A4  223c000000d2         move.l   #$d2, d1
  0004AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004AE  d1c1                 adda.l   d1, a0
  0004B0  08e8000700d0         bset.b   #$7, $d0(a0)
  0004B6  4efa0054             jmp      loc_050C(pc)

loc_04BA:
  0004BA  41edf79e             lea.l    -$862(a5), a0
  0004BE  202efff0             move.l   -$10(a6), d0
  0004C2  223c000000d2         move.l   #$d2, d1
  0004C8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004CC  d1c1                 adda.l   d1, a0
  0004CE  2f2800b4             move.l   $b4(a0), -(a7)
  0004D2  a9d7                 _TEDelete                                ; trap $A9D7
  0004D4  41edf79e             lea.l    -$862(a5), a0
  0004D8  202efff0             move.l   -$10(a6), d0
  0004DC  223c000000d2         move.l   #$d2, d1
  0004E2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004E6  d1c1                 adda.l   d1, a0
  0004E8  08e8000700d0         bset.b   #$7, $d0(a0)
  0004EE  4efa001c             jmp      loc_050C(pc)

loc_04F2:
  0004F2  3f3c0001             move.w   #$1, -(a7)
  0004F6  a9c8                 _SysBeep                                 ; trap $A9C8
  0004F8  4efa0012             jmp      loc_050C(pc)

loc_04FC:
  0004FC  0c400084             cmpi.w   #$84, d0
  000500  6700ff64             beq.w    loc_0466
  000504  0c400085             cmpi.w   #$85, d0
  000508  67b0                 beq.b    loc_04BA
  00050A  60e6                 bra.b    loc_04F2

loc_050C:
  00050C  4e5e                 unlk     a6
  00050E  4e75                 rts

JT150:
  000510  4e56ffbc             link.w   a6, #$ffbc
  000514  2d4efffc             move.l   a6, -$4(a6)
  000518  2e2dee36             move.l   -$11ca(a5), d7
  00051C  67000006             beq.w    loc_0524

loc_0520:
  000520  4e5e                 unlk     a6
  000522  4e75                 rts

loc_0524:
  000524  42a7                 clr.l    -(a7)
  000526  3f3c0142             move.w   #$142, -(a7)
  00052A  a9ba                 _GetString                               ; trap $A9BA
  00052C  205f                 movea.l  (a7)+, a0
  00052E  2d48fff4             move.l   a0, -$c(a6)
  000532  206efff4             movea.l  -$c(a6), a0
  000536  a029                 _HLock                                   ; trap $A029
  000538  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00053C  3f3c0008             move.w   #$8, -(a7)
  000540  206efff4             movea.l  -$c(a6), a0
  000544  2f10                 move.l   (a0), -(a7)
  000546  a947                 _SetMenuItemText                         ; trap $A947
  000548  206efff4             movea.l  -$c(a6), a0
  00054C  a02a                 _HUnlock                                 ; trap $A02A
  00054E  2f2efff4             move.l   -$c(a6), -(a7)
  000552  a9a3                 _ReleaseResource                         ; trap $A9A3
  000554  42a7                 clr.l    -(a7)
  000556  3f3c0145             move.w   #$145, -(a7)
  00055A  42a7                 clr.l    -(a7)
  00055C  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000562  a9bd                 _GetNewWindow                            ; trap $A9BD
  000564  205f                 movea.l  (a7)+, a0
  000566  2b48ee36             move.l   a0, -$11ca(a5)
  00056A  206dee36             movea.l  -$11ca(a5), a0
  00056E  317c0081006c         move.w   #$81, $6c(a0)
  000574  2f2dee36             move.l   -$11ca(a5), -(a7)
  000578  a873                 _SetPort                                 ; trap $A873
  00057A  3f3c00f2             move.w   #$f2, -(a7)
  00057E  a887                 _TextFont                                ; trap $A887
  000580  206dee36             movea.l  -$11ca(a5), a0
  000584  2d680010ffec         move.l   $10(a0), -$14(a6)
  00058A  2d680014fff0         move.l   $14(a0), -$10(a6)
  000590  302efff2             move.w   -$e(a6), d0
  000594  0440000f             subi.w   #$f, d0
  000598  3d40ffee             move.w   d0, -$12(a6)
  00059C  526efff2             addq.w   #$1, -$e(a6)
  0005A0  046e000efff0         subi.w   #$e, -$10(a6)
  0005A6  536effec             subq.w   #$1, -$14(a6)
  0005AA  42a7                 clr.l    -(a7)
  0005AC  2f2dee36             move.l   -$11ca(a5), -(a7)
  0005B0  486effec             pea.l    -$14(a6)
  0005B4  487a0220             pea.l    $7d6(pc)
  0005B8  1f3cffff             move.b   #$ff, -(a7)
  0005BC  4267                 clr.w    -(a7)
  0005BE  4267                 clr.w    -(a7)
  0005C0  3f3c0318             move.w   #$318, -(a7)
  0005C4  3f3c0010             move.w   #$10, -(a7)
  0005C8  42a7                 clr.l    -(a7)
  0005CA  a954                 _NewControl                              ; trap $A954
  0005CC  205f                 movea.l  (a7)+, a0
  0005CE  2b48ee46             move.l   a0, -$11ba(a5)
  0005D2  206dee36             movea.l  -$11ca(a5), a0
  0005D6  2d680010ffec         move.l   $10(a0), -$14(a6)
  0005DC  2d680014fff0         move.l   $14(a0), -$10(a6)
  0005E2  302efff0             move.w   -$10(a6), d0
  0005E6  0440000f             subi.w   #$f, d0
  0005EA  3d40ffec             move.w   d0, -$14(a6)
  0005EE  536effee             subq.w   #$1, -$12(a6)
  0005F2  046e000efff2         subi.w   #$e, -$e(a6)
  0005F8  526efff0             addq.w   #$1, -$10(a6)
  0005FC  42a7                 clr.l    -(a7)
  0005FE  2f2dee36             move.l   -$11ca(a5), -(a7)
  000602  486effec             pea.l    -$14(a6)
  000606  487a01ce             pea.l    $7d6(pc)
  00060A  1f3cffff             move.b   #$ff, -(a7)
  00060E  4267                 clr.w    -(a7)
  000610  4267                 clr.w    -(a7)
  000612  3f3c03f0             move.w   #$3f0, -(a7)
  000616  3f3c0010             move.w   #$10, -(a7)
  00061A  42a7                 clr.l    -(a7)
  00061C  a954                 _NewControl                              ; trap $A954
  00061E  205f                 movea.l  (a7)+, a0
  000620  2b48ee42             move.l   a0, -$11be(a5)
  000624  206dee36             movea.l  -$11ca(a5), a0
  000628  2d680010ffec         move.l   $10(a0), -$14(a6)
  00062E  2d680014fff0         move.l   $14(a0), -$10(a6)
  000634  046e0010fff2         subi.w   #$10, -$e(a6)
  00063A  046e0010fff0         subi.w   #$10, -$10(a6)
  000640  2d6effecffe4         move.l   -$14(a6), -$1c(a6)
  000646  2d6efff0ffe8         move.l   -$10(a6), -$18(a6)
  00064C  586effe6             addq.w   #$4, -$1a(a6)
  000650  42a7                 clr.l    -(a7)
  000652  486effe4             pea.l    -$1c(a6)
  000656  486effec             pea.l    -$14(a6)
  00065A  a9d2                 _TENew                                   ; trap $A9D2
  00065C  205f                 movea.l  (a7)+, a0
  00065E  2b48ee4a             move.l   a0, -$11b6(a5)
  000662  206dee4a             movea.l  -$11b6(a5), a0
  000666  2050                 movea.l  (a0), a0
  000668  317cffff0048         move.w   #$ffff, $48(a0)
  00066E  4eba005e             jsr      JT149(pc)
  000672  6000feac             bra.w    loc_0520

JT147:
  000676  4e56ffcc             link.w   a6, #$ffcc
  00067A  2d4efffc             move.l   a6, -$4(a6)
  00067E  42a7                 clr.l    -(a7)
  000680  3f3c0141             move.w   #$141, -(a7)
  000684  a9ba                 _GetString                               ; trap $A9BA
  000686  205f                 movea.l  (a7)+, a0
  000688  2d48fff4             move.l   a0, -$c(a6)
  00068C  206efff4             movea.l  -$c(a6), a0
  000690  a029                 _HLock                                   ; trap $A029
  000692  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000696  3f3c0008             move.w   #$8, -(a7)
  00069A  206efff4             movea.l  -$c(a6), a0
  00069E  2f10                 move.l   (a0), -(a7)
  0006A0  a947                 _SetMenuItemText                         ; trap $A947
  0006A2  206efff4             movea.l  -$c(a6), a0
  0006A6  a02a                 _HUnlock                                 ; trap $A02A
  0006A8  2f2efff4             move.l   -$c(a6), -(a7)
  0006AC  a9a3                 _ReleaseResource                         ; trap $A9A3
  0006AE  2f2dee42             move.l   -$11be(a5), -(a7)
  0006B2  a955                 _DisposeControl                          ; trap $A955
  0006B4  2f2dee46             move.l   -$11ba(a5), -(a7)
  0006B8  a955                 _DisposeControl                          ; trap $A955
  0006BA  2f2dee4a             move.l   -$11b6(a5), -(a7)
  0006BE  a9cd                 _TEDispose                               ; trap $A9CD
  0006C0  2f2dee36             move.l   -$11ca(a5), -(a7)
  0006C4  a914                 _DisposeWindow                           ; trap $A914
  0006C6  42adee36             clr.l    -$11ca(a5)
  0006CA  4e5e                 unlk     a6
  0006CC  4e75                 rts

JT149:
  0006CE  4e56ffc4             link.w   a6, #$ffc4
  0006D2  2d4efffc             move.l   a6, -$4(a6)
  0006D6  2e2dee36             move.l   -$11ca(a5), d7
  0006DA  66000006             bne.w    loc_06E2

loc_06DE:
  0006DE  4e5e                 unlk     a6
  0006E0  4e75                 rts

loc_06E2:
  0006E2  2f2dee36             move.l   -$11ca(a5), -(a7)
  0006E6  a873                 _SetPort                                 ; trap $A873
  0006E8  206dee36             movea.l  -$11ca(a5), a0
  0006EC  2d680010fff0         move.l   $10(a0), -$10(a6)
  0006F2  2d680014fff4         move.l   $14(a0), -$c(a6)
  0006F8  046e0010fff4         subi.w   #$10, -$c(a6)
  0006FE  046e0010fff6         subi.w   #$10, -$a(a6)
  000704  486efff0             pea.l    -$10(a6)
  000708  a8a3                 _EraseRect                               ; trap $A8A3
  00070A  302dee2a             move.w   -$11d6(a5), d0
  00070E  4efa0088             jmp      loc_0798(pc)

loc_0712:
  000712  42a7                 clr.l    -(a7)
  000714  2f2dee26             move.l   -$11da(a5), -(a7)
  000718  2f3c50494354         move.l   #$50494354, -(a7)
  00071E  486effec             pea.l    -$14(a6)
  000722  a9fd                 _GetScrap                                ; trap $A9FD
  000724  201f                 move.l   (a7)+, d0
  000726  4a80                 tst.l    d0
  000728  6c000016             bge.w    loc_0740
  00072C  4ead0412             jsr      $412(a5)                        ; -> CODE 9 JT126
  000730  42a7                 clr.l    -(a7)
  000732  a9fa                 _UnloadScrap                             ; trap $A9FA
  000734  201f                 move.l   (a7)+, d0
  000736  3b7c0001ee2a         move.w   #$1, -$11d6(a5)
  00073C  4efa0064             jmp      loc_07A2(pc)

loc_0740:
  000740  42a7                 clr.l    -(a7)
  000742  a9fa                 _UnloadScrap                             ; trap $A9FA
  000744  201f                 move.l   (a7)+, d0
  000746  3b7c0002ee2a         move.w   #$2, -$11d6(a5)

loc_074C:
  00074C  206dee26             movea.l  -$11da(a5), a0
  000750  2050                 movea.l  (a0), a0
  000752  2d680002fff0         move.l   $2(a0), -$10(a6)
  000758  2d680006fff4         move.l   $6(a0), -$c(a6)
  00075E  486efff0             pea.l    -$10(a6)
  000762  4267                 clr.w    -(a7)
  000764  2f2dee42             move.l   -$11be(a5), -(a7)
  000768  a960                 _GetControlValue                         ; trap $A960
  00076A  301f                 move.w   (a7)+, d0
  00076C  4440                 neg.w    d0
  00076E  3f00                 move.w   d0, -(a7)
  000770  4267                 clr.w    -(a7)
  000772  2f2dee46             move.l   -$11ba(a5), -(a7)
  000776  a960                 _GetControlValue                         ; trap $A960
  000778  301f                 move.w   (a7)+, d0
  00077A  4440                 neg.w    d0
  00077C  3f00                 move.w   d0, -(a7)
  00077E  a8a8                 _OffsetRect                              ; trap $A8A8
  000780  2f2dee26             move.l   -$11da(a5), -(a7)
  000784  486efff0             pea.l    -$10(a6)
  000788  a8f6                 _DrawPicture                             ; trap $A8F6
  00078A  2f2dee36             move.l   -$11ca(a5), -(a7)
  00078E  a969                 _DrawControls                            ; trap $A969
  000790  6000ff4c             bra.w    loc_06DE
  000794  4efa000c             jmp      loc_07A2(pc)

loc_0798:
  000798  4a40                 tst.w    d0
  00079A  6700ff76             beq.w    loc_0712
  00079E  5540                 subq.w   #$2, d0
  0007A0  67aa                 beq.b    loc_074C

loc_07A2:
  0007A2  20780ab4             movea.l  $ab4.w, a0
  0007A6  a029                 _HLock                                   ; trap $A029
  0007A8  20780ab4             movea.l  $ab4.w, a0
  0007AC  2f10                 move.l   (a0), -(a7)
  0007AE  30380ab0             move.w   $ab0.w, d0
  0007B2  48c0                 ext.l    d0
  0007B4  2f00                 move.l   d0, -(a7)
  0007B6  2f2dee4a             move.l   -$11b6(a5), -(a7)
  0007BA  a9cf                 _TESetText                               ; trap $A9CF
  0007BC  20780ab4             movea.l  $ab4.w, a0
  0007C0  a02a                 _HUnlock                                 ; trap $A02A
  0007C2  2f2dee4a             move.l   -$11b6(a5), -(a7)
  0007C6  a9d0                 _TECalText                               ; trap $A9D0
  0007C8  486efff0             pea.l    -$10(a6)
  0007CC  2f2dee4a             move.l   -$11b6(a5), -(a7)
  0007D0  a9d3                 _TEUpdate                                ; trap $A9D3
  0007D2  6000ff0a             bra.w    loc_06DE
  0007D6  0000                 ori.b    #$aa, d0
