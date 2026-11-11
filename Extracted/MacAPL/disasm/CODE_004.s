; CODE 4  (6960 bytes; first jump-table entry at A5+$01C0, 10 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT57:
  000000  4e56ffc2             link.w   a6, #$ffc2
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  42aeffec             clr.l    -$14(a6)
  00000E  4267                 clr.w    -(a7)
  000010  2f2efff4             move.l   -$c(a6), -(a7)
  000014  a86a                 _HiWord                                  ; trap $A86A
  000016  301f                 move.w   (a7)+, d0
  000018  3d40fff2             move.w   d0, -$e(a6)
  00001C  2e2efff4             move.l   -$c(a6), d7
  000020  6600000a             bne.w    loc_002C
  000024  202effec             move.l   -$14(a6), d0

loc_0028:
  000028  4e5e                 unlk     a6
  00002A  4e75                 rts

loc_002C:
  00002C  a850                 _InitCursor                              ; trap $A850
  00002E  3d6efff6fff0         move.w   -$a(a6), -$10(a6)
  000034  302efff2             move.w   -$e(a6), d0
  000038  4efa043a             jmp      loc_0474(pc)

loc_003C:
  00003C  0c6e0001fff0         cmpi.w   #$1, -$10(a6)
  000042  660000be             bne.w    loc_0102
  000046  defcff94             adda.w   #$ff94, a7
  00004A  42a7                 clr.l    -(a7)
  00004C  2f3c41504c69         move.l   #$41504c69, -(a7)
  000052  4267                 clr.w    -(a7)
  000054  a9a0                 _GetResource                             ; trap $A9A0
  000056  205f                 movea.l  (a7)+, a0
  000058  2d48ff5e             move.l   a0, -$a2(a6)
  00005C  2e2eff5e             move.l   -$a2(a6), d7
  000060  66000010             bne.w    loc_0072
  000064  3f3c0001             move.w   #$1, -(a7)
  000068  a9c8                 _SysBeep                                 ; trap $A9C8
  00006A  defc006c             adda.w   #$6c, a7
  00006E  4efa041e             jmp      loc_048E(pc)

loc_0072:
  000072  206eff5e             movea.l  -$a2(a6), a0
  000076  a029                 _HLock                                   ; trap $A029
  000078  206eff5e             movea.l  -$a2(a6), a0
  00007C  2d50ff5a             move.l   (a0), -$a6(a6)
  000080  206eff5a             movea.l  -$a6(a6), a0
  000084  226eff5a             movea.l  -$a6(a6), a1
  000088  1011                 move.b   (a1), d0
  00008A  024000ff             andi.w   #$ff, d0
  00008E  02800000ffff         andi.l   #$ffff, d0
  000094  d1c0                 adda.l   d0, a0
  000096  5288                 addq.l   #$1, a0
  000098  2d48ff56             move.l   a0, -$aa(a6)
  00009C  206eff56             movea.l  -$aa(a6), a0
  0000A0  2010                 move.l   (a0), d0
  0000A2  486effa2             pea.l    -$5e(a6)
  0000A6  221f                 move.l   (a7)+, d1
  0000A8  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0000AC  206eff56             movea.l  -$aa(a6), a0
  0000B0  20280004             move.l   $4(a0), d0
  0000B4  486eff82             pea.l    -$7e(a6)
  0000B8  221f                 move.l   (a7)+, d1
  0000BA  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0000BE  206eff56             movea.l  -$aa(a6), a0
  0000C2  20280008             move.l   $8(a0), d0
  0000C6  486eff62             pea.l    -$9e(a6)
  0000CA  221f                 move.l   (a7)+, d1
  0000CC  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0000D0  206eff5e             movea.l  -$a2(a6), a0
  0000D4  a02a                 _HUnlock                                 ; trap $A02A
  0000D6  2f2eff5e             move.l   -$a2(a6), -(a7)
  0000DA  a9a3                 _ReleaseResource                         ; trap $A9A3
  0000DC  486effa2             pea.l    -$5e(a6)
  0000E0  486eff82             pea.l    -$7e(a6)
  0000E4  486eff62             pea.l    -$9e(a6)
  0000E8  487a1a22             pea.l    $1b0c(pc)
  0000EC  a98b                 _ParamText                               ; trap $A98B
  0000EE  4267                 clr.w    -(a7)
  0000F0  3f3c013a             move.w   #$13a, -(a7)
  0000F4  42a7                 clr.l    -(a7)
  0000F6  a985                 _Alert                                   ; trap $A985
  0000F8  301f                 move.w   (a7)+, d0
  0000FA  defc006c             adda.w   #$6c, a7
  0000FE  4efa038e             jmp      loc_048E(pc)

loc_0102:
  000102  0c6e0002fff0         cmpi.w   #$2, -$10(a6)
  000108  66000010             bne.w    loc_011A
  00010C  4ead0942             jsr      $942(a5)                        ; -> CODE 24 JT292
  000110  486d0942             pea.l    $942(a5)
  000114  a9f1                 _UnloadSeg                               ; trap $A9F1
  000116  4efa0376             jmp      loc_048E(pc)

loc_011A:
  00011A  defcff00             adda.w   #$ff00, a7
  00011E  2f2dee06             move.l   -$11fa(a5), -(a7)
  000122  3f2efff0             move.w   -$10(a6), -(a7)
  000126  486efec2             pea.l    -$13e(a6)
  00012A  a946                 _GetMenuItemText                         ; trap $A946
  00012C  4267                 clr.w    -(a7)
  00012E  486efec2             pea.l    -$13e(a6)
  000132  a9b6                 _OpenDeskAcc                             ; trap $A9B6
  000134  301f                 move.w   (a7)+, d0
  000136  defc0100             adda.w   #$100, a7
  00013A  4efa0352             jmp      loc_048E(pc)

loc_013E:
  00013E  302efff0             move.w   -$10(a6), d0
  000142  4efa00f6             jmp      loc_023A(pc)
  000146  4ead0a32             jsr      $a32(a5)                        ; -> CODE 43 JT322
  00014A  2d40ffec             move.l   d0, -$14(a6)
  00014E  41edf130             lea.l    -$ed0(a5), a0
  000152  302df12e             move.w   -$ed2(a5), d0
  000156  c1fc019a             muls.w   #$19a, d0
  00015A  d1c0                 adda.l   d0, a0
  00015C  2f280004             move.l   $4(a0), -(a7)
  000160  a915                 _ShowWindow                              ; trap $A915
  000162  486d0a32             pea.l    $a32(a5)
  000166  a9f1                 _UnloadSeg                               ; trap $A9F1
  000168  4efa00fe             jmp      loc_0268(pc)
  00016C  4ead0a52             jsr      $a52(a5)                        ; -> CODE 44 JT326
  000170  2d40ffec             move.l   d0, -$14(a6)
  000174  486d0a52             pea.l    $a52(a5)
  000178  a9f1                 _UnloadSeg                               ; trap $A9F1
  00017A  4efa00ec             jmp      loc_0268(pc)
  00017E  4ead02ea             jsr      $2ea(a5)                        ; -> CODE 6 JT89
  000182  2d40ffec             move.l   d0, -$14(a6)
  000186  486d02ea             pea.l    $2ea(a5)
  00018A  a9f1                 _UnloadSeg                               ; trap $A9F1
  00018C  4efa00da             jmp      loc_0268(pc)
  000190  3e2ded7a             move.w   -$1286(a5), d7
  000194  6700000e             beq.w    loc_01A4
  000198  2d7c0000001fffec     move.l   #$1f, -$14(a6)
  0001A0  4efa00c6             jmp      loc_0268(pc)

loc_01A4:
  0001A4  4ead0a92             jsr      $a92(a5)                        ; -> CODE 47 JT334
  0001A8  2d40ffec             move.l   d0, -$14(a6)
  0001AC  486d0a92             pea.l    $a92(a5)
  0001B0  a9f1                 _UnloadSeg                               ; trap $A9F1
  0001B2  4efa00b4             jmp      loc_0268(pc)
  0001B6  3e2ded7a             move.w   -$1286(a5), d7
  0001BA  6700000e             beq.w    loc_01CA
  0001BE  2d7c0000001fffec     move.l   #$1f, -$14(a6)
  0001C6  4efa00a0             jmp      loc_0268(pc)

loc_01CA:
  0001CA  4ead0a8a             jsr      $a8a(a5)                        ; -> CODE 47 JT333
  0001CE  2d40ffec             move.l   d0, -$14(a6)
  0001D2  486d0a8a             pea.l    $a8a(a5)
  0001D6  a9f1                 _UnloadSeg                               ; trap $A9F1
  0001D8  4efa008e             jmp      loc_0268(pc)
  0001DC  4ead044a             jsr      $44a(a5)                        ; -> CODE 11 JT133
  0001E0  2d40ffec             move.l   d0, -$14(a6)
  0001E4  486d044a             pea.l    $44a(a5)
  0001E8  a9f1                 _UnloadSeg                               ; trap $A9F1
  0001EA  4efa007c             jmp      loc_0268(pc)
  0001EE  4ead0452             jsr      $452(a5)                        ; -> CODE 11 JT134
  0001F2  2d40ffec             move.l   d0, -$14(a6)
  0001F6  486d0452             pea.l    $452(a5)
  0001FA  a9f1                 _UnloadSeg                               ; trap $A9F1
  0001FC  4efa006a             jmp      loc_0268(pc)
  000200  4ead02f2             jsr      $2f2(a5)                        ; -> CODE 7 JT90
  000204  2d40ffec             move.l   d0, -$14(a6)
  000208  486d02f2             pea.l    $2f2(a5)
  00020C  a9f1                 _UnloadSeg                               ; trap $A9F1
  00020E  4efa0058             jmp      loc_0268(pc)
  000212  4ead0302             jsr      $302(a5)                        ; -> CODE 7 JT92
  000216  2d40ffec             move.l   d0, -$14(a6)
  00021A  486d0302             pea.l    $302(a5)
  00021E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000220  4efa0046             jmp      loc_0268(pc)
  000224  4ead0442             jsr      $442(a5)                        ; -> CODE 11 JT132
  000228  2d40ffec             move.l   d0, -$14(a6)
  00022C  486d0442             pea.l    $442(a5)
  000230  a9f1                 _UnloadSeg                               ; trap $A9F1
  000232  4efa0034             jmp      loc_0268(pc)
  000236  4efa0030             jmp      loc_0268(pc)

loc_023A:
  00023A  0640ffff             addi.w   #$ffff, d0
  00023E  0c40000b             cmpi.w   #$b, d0
  000242  62000024             bhi.w    loc_0268
  000246  e348                 lsl.w    #$1, d0
  000248  303b0006             move.w   $250(pc, d0.w), d0
  00024C  4efb0002             jmp      $250(pc, d0.w)
  000250  fef6                 dc.w     $fef6
  000252  ff1c                 dc.w     $ff1c
  000254  ff2e                 dc.w     $ff2e
  000256  ff40                 dc.w     $ff40
  000258  ff66                 dc.w     $ff66
  00025A  0018ff8c             ori.b    #$8c, (a0)+
  00025E  ff9e                 dc.w     $ff9e
  000260  ffb0                 dc.w     $ffb0
  000262  ffc2                 dc.w     $ffc2
  000264  0018ffd4             ori.b    #$d4, (a0)+

loc_0268:
  000268  4efa0224             jmp      loc_048E(pc)

loc_026C:
  00026C  0c6e0008fff0         cmpi.w   #$8, -$10(a6)
  000272  66000026             bne.w    loc_029A
  000276  2e2dee36             move.l   -$11ca(a5), d7
  00027A  67000010             beq.w    loc_028C
  00027E  4ead04ba             jsr      $4ba(a5)                        ; -> CODE 13 JT147
  000282  486d04ba             pea.l    $4ba(a5)
  000286  a9f1                 _UnloadSeg                               ; trap $A9F1
  000288  4efa000c             jmp      loc_0296(pc)

loc_028C:
  00028C  4ead04d2             jsr      $4d2(a5)                        ; -> CODE 13 JT150
  000290  486d04d2             pea.l    $4d2(a5)
  000294  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_0296:
  000296  4efa011a             jmp      loc_03B2(pc)

loc_029A:
  00029A  0c6e000afff0         cmpi.w   #$a, -$10(a6)
  0002A0  6600001e             bne.w    loc_02C0
  0002A4  42a7                 clr.l    -(a7)
  0002A6  a924                 _FrontWindow                             ; trap $A924
  0002A8  205f                 movea.l  (a7)+, a0
  0002AA  2b48ed9c             move.l   a0, -$1264(a5)
  0002AE  2e08                 move.l   a0, d7
  0002B0  6700000a             beq.w    loc_02BC
  0002B4  2f2ded9c             move.l   -$1264(a5), -(a7)
  0002B8  42a7                 clr.l    -(a7)
  0002BA  a921                 _SendBehind                              ; trap $A921

loc_02BC:
  0002BC  4efa00f4             jmp      loc_03B2(pc)

loc_02C0:
  0002C0  42a7                 clr.l    -(a7)
  0002C2  a924                 _FrontWindow                             ; trap $A924
  0002C4  205f                 movea.l  (a7)+, a0
  0002C6  3e28006c             move.w   $6c(a0), d7
  0002CA  6c000072             bge.w    loc_033E
  0002CE  302dee2a             move.w   -$11d6(a5), d0
  0002D2  4efa0042             jmp      loc_0316(pc)

loc_02D6:
  0002D6  42a7                 clr.l    -(a7)
  0002D8  a9fc                 _ZeroScrap                               ; trap $A9FC
  0002DA  201f                 move.l   (a7)+, d0
  0002DC  4ead037a             jsr      $37a(a5)                        ; -> CODE 9 JT107
  0002E0  426dee2a             clr.w    -$11d6(a5)
  0002E4  4efa003c             jmp      loc_0322(pc)

loc_02E8:
  0002E8  206dee26             movea.l  -$11da(a5), a0
  0002EC  a029                 _HLock                                   ; trap $A029
  0002EE  42a7                 clr.l    -(a7)
  0002F0  a9fc                 _ZeroScrap                               ; trap $A9FC
  0002F2  201f                 move.l   (a7)+, d0
  0002F4  42a7                 clr.l    -(a7)
  0002F6  206dee26             movea.l  -$11da(a5), a0
  0002FA  a025                 _GetHandleSize                           ; trap $A025
  0002FC  2f00                 move.l   d0, -(a7)
  0002FE  2f3c50494354         move.l   #$50494354, -(a7)
  000304  206dee26             movea.l  -$11da(a5), a0
  000308  2f10                 move.l   (a0), -(a7)
  00030A  a9fe                 _PutScrap                                ; trap $A9FE
  00030C  201f                 move.l   (a7)+, d0
  00030E  426dee2a             clr.w    -$11d6(a5)
  000312  4efa000e             jmp      loc_0322(pc)

loc_0316:
  000316  0c400001             cmpi.w   #$1, d0
  00031A  67ba                 beq.b    loc_02D6
  00031C  0c400002             cmpi.w   #$2, d0
  000320  67c6                 beq.b    loc_02E8

loc_0322:
  000322  4227                 clr.b    -(a7)
  000324  302efff0             move.w   -$10(a6), d0
  000328  5340                 subq.w   #$1, d0
  00032A  3f00                 move.w   d0, -(a7)
  00032C  a9c2                 _SystemEdit                              ; trap $A9C2
  00032E  101f                 move.b   (a7)+, d0
  000330  4a00                 tst.b    d0
  000332  6700000a             beq.w    loc_033E
  000336  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149
  00033A  4efa0152             jmp      loc_048E(pc)

loc_033E:
  00033E  302efff0             move.w   -$10(a6), d0
  000342  4efa004c             jmp      loc_0390(pc)
  000346  4ead04e2             jsr      $4e2(a5)                        ; -> CODE 13 JT152
  00034A  486d04e2             pea.l    $4e2(a5)
  00034E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000350  4efa0060             jmp      loc_03B2(pc)
  000354  4ead04f2             jsr      $4f2(a5)                        ; -> CODE 13 JT154
  000358  486d04f2             pea.l    $4f2(a5)
  00035C  a9f1                 _UnloadSeg                               ; trap $A9F1
  00035E  4efa0052             jmp      loc_03B2(pc)
  000362  4ead04ea             jsr      $4ea(a5)                        ; -> CODE 13 JT153
  000366  486d04ea             pea.l    $4ea(a5)
  00036A  a9f1                 _UnloadSeg                               ; trap $A9F1
  00036C  4efa0044             jmp      loc_03B2(pc)
  000370  4ead04da             jsr      $4da(a5)                        ; -> CODE 13 JT151
  000374  486d04da             pea.l    $4da(a5)
  000378  a9f1                 _UnloadSeg                               ; trap $A9F1
  00037A  4efa0036             jmp      loc_03B2(pc)
  00037E  4ead04c2             jsr      $4c2(a5)                        ; -> CODE 13 JT148
  000382  486d04c2             pea.l    $4c2(a5)
  000386  a9f1                 _UnloadSeg                               ; trap $A9F1
  000388  4efa0028             jmp      loc_03B2(pc)
  00038C  4efa0024             jmp      loc_03B2(pc)

loc_0390:
  000390  0640ffff             addi.w   #$ffff, d0
  000394  0c400005             cmpi.w   #$5, d0
  000398  62000018             bhi.w    loc_03B2
  00039C  e348                 lsl.w    #$1, d0
  00039E  303b0006             move.w   $3a6(pc, d0.w), d0
  0003A2  4efb0002             jmp      $3a6(pc, d0.w)
  0003A6  ffa0                 dc.w     $ffa0
  0003A8  000c                 dc.w $000C
  0003AA  ffae                 dc.w     $ffae
  0003AC  ffbc                 dc.w     $ffbc
  0003AE  ffca                 dc.w     $ffca
  0003B0  ffd8                 dc.w     $ffd8

loc_03B2:
  0003B2  4efa00da             jmp      loc_048E(pc)

loc_03B6:
  0003B6  302efff0             move.w   -$10(a6), d0
  0003BA  4efa008a             jmp      loc_0446(pc)
  0003BE  41edf130             lea.l    -$ed0(a5), a0
  0003C2  302df12e             move.w   -$ed2(a5), d0
  0003C6  c1fc019a             muls.w   #$19a, d0
  0003CA  d1c0                 adda.l   d0, a0
  0003CC  2e28012e             move.l   $12e(a0), d7
  0003D0  67000010             beq.w    loc_03E2
  0003D4  4ead053a             jsr      $53a(a5)                        ; -> CODE 14 JT163
  0003D8  486d053a             pea.l    $53a(a5)
  0003DC  a9f1                 _UnloadSeg                               ; trap $A9F1
  0003DE  4efa000c             jmp      loc_03EC(pc)

loc_03E2:
  0003E2  4ead0502             jsr      $502(a5)                        ; -> CODE 14 JT156
  0003E6  486d0502             pea.l    $502(a5)
  0003EA  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_03EC:
  0003EC  4efa007e             jmp      loc_046C(pc)
  0003F0  2d7c0000000dffec     move.l   #$d, -$14(a6)
  0003F8  4efa0072             jmp      loc_046C(pc)
  0003FC  4ead04fa             jsr      $4fa(a5)                        ; -> CODE 14 JT155
  000400  486d04fa             pea.l    $4fa(a5)
  000404  a9f1                 _UnloadSeg                               ; trap $A9F1
  000406  4efa0064             jmp      loc_046C(pc)
  00040A  4ead0542             jsr      $542(a5)                        ; -> CODE 14 JT164
  00040E  486d0542             pea.l    $542(a5)
  000412  a9f1                 _UnloadSeg                               ; trap $A9F1
  000414  4efa0056             jmp      loc_046C(pc)
  000418  4ead0522             jsr      $522(a5)                        ; -> CODE 14 JT160
  00041C  486d0522             pea.l    $522(a5)
  000420  a9f1                 _UnloadSeg                               ; trap $A9F1
  000422  4efa0048             jmp      loc_046C(pc)
  000426  4ead052a             jsr      $52a(a5)                        ; -> CODE 14 JT161
  00042A  486d052a             pea.l    $52a(a5)
  00042E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000430  4efa003a             jmp      loc_046C(pc)
  000434  4ead050a             jsr      $50a(a5)                        ; -> CODE 14 JT157
  000438  486d050a             pea.l    $50a(a5)
  00043C  a9f1                 _UnloadSeg                               ; trap $A9F1
  00043E  4efa002c             jmp      loc_046C(pc)
  000442  4efa0028             jmp      loc_046C(pc)

loc_0446:
  000446  0640ffff             addi.w   #$ffff, d0
  00044A  0c400007             cmpi.w   #$7, d0
  00044E  6200001c             bhi.w    loc_046C
  000452  e348                 lsl.w    #$1, d0
  000454  303b0006             move.w   $45c(pc, d0.w), d0
  000458  4efb0002             jmp      $45c(pc, d0.w)
  00045C  ff62                 dc.w     $ff62
  00045E  ff94                 dc.w     $ff94
  000460  0010ffa0             ori.b    #$a0, (a0)
  000464  ffae                 dc.w     $ffae
  000466  ffbc                 dc.w     $ffbc
  000468  ffca                 dc.w     $ffca
  00046A  ffd8                 dc.w     $ffd8

loc_046C:
  00046C  4efa0020             jmp      loc_048E(pc)
  000470  4efa001c             jmp      loc_048E(pc)

loc_0474:
  000474  0640fec3             addi.w   #$fec3, d0
  000478  6700fbc2             beq.w    loc_003C
  00047C  5340                 subq.w   #$1, d0
  00047E  6700fcbe             beq.w    loc_013E
  000482  5340                 subq.w   #$1, d0
  000484  6700fde6             beq.w    loc_026C
  000488  5340                 subq.w   #$1, d0
  00048A  6700ff2a             beq.w    loc_03B6

loc_048E:
  00048E  4267                 clr.w    -(a7)
  000490  a938                 _HiliteMenu                              ; trap $A938
  000492  202effec             move.l   -$14(a6), d0
  000496  6000fb90             bra.w    loc_0028

JT59:
  00049A  4e56ffb0             link.w   a6, #$ffb0
  00049E  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  0004A4  2f2efff0             move.l   -$10(a6), -(a7)
  0004A8  a873                 _SetPort                                 ; trap $A873
  0004AA  206efff0             movea.l  -$10(a6), a0
  0004AE  2d680010ffe4         move.l   $10(a0), -$1c(a6)
  0004B4  2d680014ffe8         move.l   $14(a0), -$18(a6)
  0004BA  486effe4             pea.l    -$1c(a6)
  0004BE  a8a3                 _EraseRect                               ; trap $A8A3
  0004C0  486effe4             pea.l    -$1c(a6)
  0004C4  a928                 _InvalRect                               ; trap $A928
  0004C6  2e2efff4             move.l   -$c(a6), d7
  0004CA  67000024             beq.w    loc_04F0
  0004CE  2f2efff0             move.l   -$10(a6), -(a7)
  0004D2  4267                 clr.w    -(a7)
  0004D4  2f2efff4             move.l   -$c(a6), -(a7)
  0004D8  a86b                 _LoWord                                  ; trap $A86B
  0004DA  301f                 move.w   (a7)+, d0
  0004DC  3f00                 move.w   d0, -(a7)
  0004DE  4267                 clr.w    -(a7)
  0004E0  2f2efff4             move.l   -$c(a6), -(a7)
  0004E4  a86a                 _HiWord                                  ; trap $A86A
  0004E6  301f                 move.w   (a7)+, d0
  0004E8  3f00                 move.w   d0, -(a7)
  0004EA  1f3cffff             move.b   #$ff, -(a7)
  0004EE  a91d                 _SizeWindow                              ; trap $A91D

loc_04F0:
  0004F0  206efff0             movea.l  -$10(a6), a0
  0004F4  2d680010ffe4         move.l   $10(a0), -$1c(a6)
  0004FA  2d680014ffe8         move.l   $14(a0), -$18(a6)
  000500  206efff0             movea.l  -$10(a6), a0
  000504  3028006c             move.w   $6c(a0), d0
  000508  4efa026c             jmp      loc_0776(pc)
  00050C  42a7                 clr.l    -(a7)
  00050E  2f2efff0             move.l   -$10(a6), -(a7)
  000512  a917                 _GetWRefCon                              ; trap $A917
  000514  201f                 move.l   (a7)+, d0
  000516  3d40ffee             move.w   d0, -$12(a6)
  00051A  41edf130             lea.l    -$ed0(a5), a0
  00051E  302effee             move.w   -$12(a6), d0
  000522  c1fc019a             muls.w   #$19a, d0
  000526  d1c0                 adda.l   d0, a0
  000528  08a800050198         bclr.b   #$5, $198(a0)
  00052E  41edf130             lea.l    -$ed0(a5), a0
  000532  322effee             move.w   -$12(a6), d1
  000536  c3fc019a             muls.w   #$19a, d1
  00053A  d1c1                 adda.l   d1, a0
  00053C  202efff0             move.l   -$10(a6), d0
  000540  2228013a             move.l   $13a(a0), d1
  000544  4eba025c             jsr      sub_07A2(pc)
  000548  41edf130             lea.l    -$ed0(a5), a0
  00054C  322effee             move.w   -$12(a6), d1
  000550  c3fc019a             muls.w   #$19a, d1
  000554  d1c1                 adda.l   d1, a0
  000556  202efff0             move.l   -$10(a6), d0
  00055A  22280136             move.l   $136(a0), d1
  00055E  4eba029c             jsr      sub_07FC(pc)
  000562  41edf130             lea.l    -$ed0(a5), a0
  000566  322effee             move.w   -$12(a6), d1
  00056A  c3fc019a             muls.w   #$19a, d1
  00056E  d1c1                 adda.l   d1, a0
  000570  202efff0             move.l   -$10(a6), d0
  000574  222800a4             move.l   $a4(a0), d1
  000578  4eba099e             jsr      sub_0F18(pc)
  00057C  4267                 clr.w    -(a7)
  00057E  41edf130             lea.l    -$ed0(a5), a0
  000582  302effee             move.w   -$12(a6), d0
  000586  c1fc019a             muls.w   #$19a, d0
  00058A  d1c0                 adda.l   d0, a0
  00058C  2f280136             move.l   $136(a0), -(a7)
  000590  a960                 _GetControlValue                         ; trap $A960
  000592  301f                 move.w   (a7)+, d0
  000594  4440                 neg.w    d0
  000596  48c0                 ext.l    d0
  000598  2d40ffdc             move.l   d0, -$24(a6)
  00059C  4267                 clr.w    -(a7)
  00059E  41edf130             lea.l    -$ed0(a5), a0
  0005A2  302effee             move.w   -$12(a6), d0
  0005A6  c1fc019a             muls.w   #$19a, d0
  0005AA  d1c0                 adda.l   d0, a0
  0005AC  2f28013a             move.l   $13a(a0), -(a7)
  0005B0  a960                 _GetControlValue                         ; trap $A960
  0005B2  301f                 move.w   (a7)+, d0
  0005B4  4440                 neg.w    d0
  0005B6  48c0                 ext.l    d0
  0005B8  2d40ffd8             move.l   d0, -$28(a6)
  0005BC  2e2effdc             move.l   -$24(a6), d7
  0005C0  6604                 bne.b    loc_05C6
  0005C2  2e2effd8             move.l   -$28(a6), d7

loc_05C6:
  0005C6  6700001e             beq.w    loc_05E6
  0005CA  3f2effde             move.w   -$22(a6), -(a7)
  0005CE  3f2effda             move.w   -$26(a6), -(a7)
  0005D2  41edf130             lea.l    -$ed0(a5), a0
  0005D6  302effee             move.w   -$12(a6), d0
  0005DA  c1fc019a             muls.w   #$19a, d0
  0005DE  d1c0                 adda.l   d0, a0
  0005E0  2f2800a4             move.l   $a4(a0), -(a7)
  0005E4  a9dd                 _TEScroll                                ; trap $A9DD

loc_05E6:
  0005E6  4efa01b0             jmp      loc_0798(pc)
  0005EA  42a7                 clr.l    -(a7)
  0005EC  2f2efff0             move.l   -$10(a6), -(a7)
  0005F0  a917                 _GetWRefCon                              ; trap $A917
  0005F2  201f                 move.l   (a7)+, d0
  0005F4  3d40ffec             move.w   d0, -$14(a6)
  0005F8  41edf79e             lea.l    -$862(a5), a0
  0005FC  302effec             move.w   -$14(a6), d0
  000600  c1fc00d2             muls.w   #$d2, d0
  000604  d1c0                 adda.l   d0, a0
  000606  08a8000600d0         bclr.b   #$6, $d0(a0)
  00060C  41edf79e             lea.l    -$862(a5), a0
  000610  322effec             move.w   -$14(a6), d1
  000614  c3fc00d2             muls.w   #$d2, d1
  000618  d1c1                 adda.l   d1, a0
  00061A  202efff0             move.l   -$10(a6), d0
  00061E  222800cc             move.l   $cc(a0), d1
  000622  4eba017e             jsr      sub_07A2(pc)
  000626  41edf79e             lea.l    -$862(a5), a0
  00062A  322effec             move.w   -$14(a6), d1
  00062E  c3fc00d2             muls.w   #$d2, d1
  000632  d1c1                 adda.l   d1, a0
  000634  202efff0             move.l   -$10(a6), d0
  000638  222800c8             move.l   $c8(a0), d1
  00063C  4eba01be             jsr      sub_07FC(pc)
  000640  41edf79e             lea.l    -$862(a5), a0
  000644  322effec             move.w   -$14(a6), d1
  000648  c3fc00d2             muls.w   #$d2, d1
  00064C  d1c1                 adda.l   d1, a0
  00064E  202efff0             move.l   -$10(a6), d0
  000652  222800b4             move.l   $b4(a0), d1
  000656  4eba08c0             jsr      sub_0F18(pc)
  00065A  4267                 clr.w    -(a7)
  00065C  41edf79e             lea.l    -$862(a5), a0
  000660  302effec             move.w   -$14(a6), d0
  000664  c1fc00d2             muls.w   #$d2, d0
  000668  d1c0                 adda.l   d0, a0
  00066A  2f2800c8             move.l   $c8(a0), -(a7)
  00066E  a960                 _GetControlValue                         ; trap $A960
  000670  301f                 move.w   (a7)+, d0
  000672  4440                 neg.w    d0
  000674  48c0                 ext.l    d0
  000676  2d40ffdc             move.l   d0, -$24(a6)
  00067A  4267                 clr.w    -(a7)
  00067C  41edf79e             lea.l    -$862(a5), a0
  000680  302effec             move.w   -$14(a6), d0
  000684  c1fc00d2             muls.w   #$d2, d0
  000688  d1c0                 adda.l   d0, a0
  00068A  2f2800cc             move.l   $cc(a0), -(a7)
  00068E  a960                 _GetControlValue                         ; trap $A960
  000690  301f                 move.w   (a7)+, d0
  000692  4440                 neg.w    d0
  000694  48c0                 ext.l    d0
  000696  2d40ffd8             move.l   d0, -$28(a6)
  00069A  2e2effdc             move.l   -$24(a6), d7
  00069E  6604                 bne.b    loc_06A4
  0006A0  2e2effd8             move.l   -$28(a6), d7

loc_06A4:
  0006A4  6700001e             beq.w    loc_06C4
  0006A8  3f2effde             move.w   -$22(a6), -(a7)
  0006AC  3f2effda             move.w   -$26(a6), -(a7)
  0006B0  41edf79e             lea.l    -$862(a5), a0
  0006B4  302effec             move.w   -$14(a6), d0
  0006B8  c1fc00d2             muls.w   #$d2, d0
  0006BC  d1c0                 adda.l   d0, a0
  0006BE  2f2800b4             move.l   $b4(a0), -(a7)
  0006C2  a9dd                 _TEScroll                                ; trap $A9DD

loc_06C4:
  0006C4  4efa00d2             jmp      loc_0798(pc)
  0006C8  422dee2c             clr.b    -$11d4(a5)
  0006CC  202efff0             move.l   -$10(a6), d0
  0006D0  222dee46             move.l   -$11ba(a5), d1
  0006D4  4eba00cc             jsr      sub_07A2(pc)
  0006D8  202efff0             move.l   -$10(a6), d0
  0006DC  222dee42             move.l   -$11be(a5), d1
  0006E0  4eba011a             jsr      sub_07FC(pc)
  0006E4  202efff0             move.l   -$10(a6), d0
  0006E8  222dee4a             move.l   -$11b6(a5), d1
  0006EC  4eba082a             jsr      sub_0F18(pc)
  0006F0  4267                 clr.w    -(a7)
  0006F2  2f2dee42             move.l   -$11be(a5), -(a7)
  0006F6  a960                 _GetControlValue                         ; trap $A960
  0006F8  301f                 move.w   (a7)+, d0
  0006FA  4440                 neg.w    d0
  0006FC  48c0                 ext.l    d0
  0006FE  2d40ffdc             move.l   d0, -$24(a6)
  000702  4267                 clr.w    -(a7)
  000704  2f2dee46             move.l   -$11ba(a5), -(a7)
  000708  a960                 _GetControlValue                         ; trap $A960
  00070A  301f                 move.w   (a7)+, d0
  00070C  4440                 neg.w    d0
  00070E  48c0                 ext.l    d0
  000710  2d40ffd8             move.l   d0, -$28(a6)
  000714  2e2effdc             move.l   -$24(a6), d7
  000718  6604                 bne.b    loc_071E
  00071A  2e2effd8             move.l   -$28(a6), d7

loc_071E:
  00071E  67000010             beq.w    loc_0730
  000722  3f2effde             move.w   -$22(a6), -(a7)
  000726  3f2effda             move.w   -$26(a6), -(a7)
  00072A  2f2dee4a             move.l   -$11b6(a5), -(a7)
  00072E  a9dd                 _TEScroll                                ; trap $A9DD

loc_0730:
  000730  4efa0066             jmp      loc_0798(pc)
  000734  202efff0             move.l   -$10(a6), d0
  000738  222dfaee             move.l   -$512(a5), d1
  00073C  4eba0064             jsr      sub_07A2(pc)
  000740  202efff0             move.l   -$10(a6), d0
  000744  222dfaf2             move.l   -$50e(a5), d1
  000748  4eba07ce             jsr      sub_0F18(pc)
  00074C  4267                 clr.w    -(a7)
  00074E  2f2dfaee             move.l   -$512(a5), -(a7)
  000752  a960                 _GetControlValue                         ; trap $A960
  000754  301f                 move.w   (a7)+, d0
  000756  4440                 neg.w    d0
  000758  48c0                 ext.l    d0
  00075A  2d40ffd8             move.l   d0, -$28(a6)
  00075E  2e2effd8             move.l   -$28(a6), d7
  000762  6700000e             beq.w    loc_0772
  000766  4267                 clr.w    -(a7)
  000768  3f2effda             move.w   -$26(a6), -(a7)
  00076C  2f2dfaf2             move.l   -$50e(a5), -(a7)
  000770  a9dd                 _TEScroll                                ; trap $A9DD

loc_0772:
  000772  4efa0024             jmp      loc_0798(pc)

loc_0776:
  000776  0640ff80             addi.w   #$ff80, d0
  00077A  0c400005             cmpi.w   #$5, d0
  00077E  62000018             bhi.w    loc_0798
  000782  e348                 lsl.w    #$1, d0
  000784  303b0006             move.w   $78c(pc, d0.w), d0
  000788  4efb0002             jmp      $78c(pc, d0.w)
  00078C  fd80                 dc.w     $fd80
  00078E  ff3c                 dc.w     $ff3c
  000790  000c                 dc.w $000C
  000792  ffa8                 dc.w     $ffa8
  000794  fe5e                 dc.w     $fe5e
  000796  fe5e                 dc.w     $fe5e

loc_0798:
  000798  2f2efff0             move.l   -$10(a6), -(a7)
  00079C  a904                 _DrawGrowIcon                            ; trap $A904
  00079E  4e5e                 unlk     a6
  0007A0  4e75                 rts

sub_07A2:
  0007A2  4e56ffc0             link.w   a6, #$ffc0
  0007A6  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  0007AC  206efff0             movea.l  -$10(a6), a0
  0007B0  2d680010ffe8         move.l   $10(a0), -$18(a6)
  0007B6  2d680014ffec         move.l   $14(a0), -$14(a6)
  0007BC  2f2efff4             move.l   -$c(a6), -(a7)
  0007C0  a958                 _HideControl                             ; trap $A958
  0007C2  2f2efff4             move.l   -$c(a6), -(a7)
  0007C6  302effee             move.w   -$12(a6), d0
  0007CA  0440000f             subi.w   #$f, d0
  0007CE  3f00                 move.w   d0, -(a7)
  0007D0  302effe8             move.w   -$18(a6), d0
  0007D4  5340                 subq.w   #$1, d0
  0007D6  3f00                 move.w   d0, -(a7)
  0007D8  a959                 _MoveControl                             ; trap $A959
  0007DA  2f2efff4             move.l   -$c(a6), -(a7)
  0007DE  3f3c0010             move.w   #$10, -(a7)
  0007E2  302effec             move.w   -$14(a6), d0
  0007E6  906effe8             sub.w    -$18(a6), d0
  0007EA  0440000d             subi.w   #$d, d0
  0007EE  3f00                 move.w   d0, -(a7)
  0007F0  a95c                 _SizeControl                             ; trap $A95C
  0007F2  2f2efff4             move.l   -$c(a6), -(a7)
  0007F6  a957                 _ShowControl                             ; trap $A957
  0007F8  4e5e                 unlk     a6
  0007FA  4e75                 rts

sub_07FC:
  0007FC  4e56ffc0             link.w   a6, #$ffc0
  000800  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000806  206efff0             movea.l  -$10(a6), a0
  00080A  d1fc00000010         adda.l   #$10, a0
  000810  43eeffe8             lea.l    -$18(a6), a1
  000814  7008                 moveq    #$8, d0
  000816  a02e                 _BlockMove                               ; trap $A02E
  000818  2f2efff4             move.l   -$c(a6), -(a7)
  00081C  a958                 _HideControl                             ; trap $A958
  00081E  2f2efff4             move.l   -$c(a6), -(a7)
  000822  302effea             move.w   -$16(a6), d0
  000826  5340                 subq.w   #$1, d0
  000828  3f00                 move.w   d0, -(a7)
  00082A  302effec             move.w   -$14(a6), d0
  00082E  0440000f             subi.w   #$f, d0
  000832  3f00                 move.w   d0, -(a7)
  000834  a959                 _MoveControl                             ; trap $A959
  000836  2f2efff4             move.l   -$c(a6), -(a7)
  00083A  302effee             move.w   -$12(a6), d0
  00083E  906effea             sub.w    -$16(a6), d0
  000842  0440000d             subi.w   #$d, d0
  000846  3f00                 move.w   d0, -(a7)
  000848  3f3c0010             move.w   #$10, -(a7)
  00084C  a95c                 _SizeControl                             ; trap $A95C
  00084E  2f2efff4             move.l   -$c(a6), -(a7)
  000852  a957                 _ShowControl                             ; trap $A957
  000854  4e5e                 unlk     a6
  000856  4e75                 rts

JT52:
  000858  4e56ffa8             link.w   a6, #$ffa8
  00085C  2d4efffc             move.l   a6, -$4(a6)
  000860  2f2ded9c             move.l   -$1264(a5), -(a7)
  000864  a873                 _SetPort                                 ; trap $A873
  000866  426efff6             clr.w    -$a(a6)

loc_086A:
  00086A  0c6e0004fff6         cmpi.w   #$4, -$a(a6)
  000870  6c000288             bge.w    loc_0AFA
  000874  41edf130             lea.l    -$ed0(a5), a0
  000878  302efff6             move.w   -$a(a6), d0
  00087C  c1fc019a             muls.w   #$19a, d0
  000880  d1c0                 adda.l   d0, a0
  000882  2e10                 move.l   (a0), d7
  000884  66000006             bne.w    loc_088C
  000888  4efa0268             jmp      loc_0AF2(pc)

loc_088C:
  00088C  41edf130             lea.l    -$ed0(a5), a0
  000890  302efff6             move.w   -$a(a6), d0
  000894  c1fc019a             muls.w   #$19a, d0
  000898  d1c0                 adda.l   d0, a0
  00089A  20680004             movea.l  $4(a0), a0
  00089E  b1eded9c             cmpa.l   -$1264(a5), a0
  0008A2  6600024e             bne.w    loc_0AF2
  0008A6  2f2ded9c             move.l   -$1264(a5), -(a7)
  0008AA  4227                 clr.b    -(a7)
  0008AC  a908                 _ShowHide                                ; trap $A908
  0008AE  206ded9c             movea.l  -$1264(a5), a0
  0008B2  2d680010ffe0         move.l   $10(a0), -$20(a6)
  0008B8  2d680014ffe4         move.l   $14(a0), -$1c(a6)
  0008BE  41edf130             lea.l    -$ed0(a5), a0
  0008C2  302efff6             move.w   -$a(a6), d0
  0008C6  c1fc019a             muls.w   #$19a, d0
  0008CA  d1c0                 adda.l   d0, a0
  0008CC  082800050198         btst.b   #$5, $198(a0)
  0008D2  67000074             beq.w    loc_0948
  0008D6  2f2ded9c             move.l   -$1264(a5), -(a7)
  0008DA  41edf130             lea.l    -$ed0(a5), a0
  0008DE  302efff6             move.w   -$a(a6), d0
  0008E2  c1fc019a             muls.w   #$19a, d0
  0008E6  d1c0                 adda.l   d0, a0
  0008E8  3f280120             move.w   $120(a0), -(a7)
  0008EC  41edf130             lea.l    -$ed0(a5), a0
  0008F0  302efff6             move.w   -$a(a6), d0
  0008F4  c1fc019a             muls.w   #$19a, d0
  0008F8  d1c0                 adda.l   d0, a0
  0008FA  3f28011e             move.w   $11e(a0), -(a7)
  0008FE  4227                 clr.b    -(a7)
  000900  a91b                 _MoveWindow                              ; trap $A91B
  000902  2f2ded9c             move.l   -$1264(a5), -(a7)
  000906  41edf130             lea.l    -$ed0(a5), a0
  00090A  302efff6             move.w   -$a(a6), d0
  00090E  c1fc019a             muls.w   #$19a, d0
  000912  d1c0                 adda.l   d0, a0
  000914  3f280124             move.w   $124(a0), -(a7)
  000918  41edf130             lea.l    -$ed0(a5), a0
  00091C  302efff6             move.w   -$a(a6), d0
  000920  c1fc019a             muls.w   #$19a, d0
  000924  d1c0                 adda.l   d0, a0
  000926  3f280128             move.w   $128(a0), -(a7)
  00092A  1f3cffff             move.b   #$ff, -(a7)
  00092E  a91d                 _SizeWindow                              ; trap $A91D
  000930  41edf130             lea.l    -$ed0(a5), a0
  000934  302efff6             move.w   -$a(a6), d0
  000938  c1fc019a             muls.w   #$19a, d0
  00093C  d1c0                 adda.l   d0, a0
  00093E  08a800050198         bclr.b   #$5, $198(a0)
  000944  4efa00e4             jmp      loc_0A2A(pc)

loc_0948:
  000948  206ded9c             movea.l  -$1264(a5), a0
  00094C  43edf130             lea.l    -$ed0(a5), a1
  000950  302efff6             move.w   -$a(a6), d0
  000954  c1fc019a             muls.w   #$19a, d0
  000958  d3c0                 adda.l   d0, a1
  00095A  336800120120         move.w   $12(a0), $120(a1)
  000960  206ded9c             movea.l  -$1264(a5), a0
  000964  43edf130             lea.l    -$ed0(a5), a1
  000968  302efff6             move.w   -$a(a6), d0
  00096C  c1fc019a             muls.w   #$19a, d0
  000970  d3c0                 adda.l   d0, a1
  000972  33680010011e         move.w   $10(a0), $11e(a1)
  000978  41edf130             lea.l    -$ed0(a5), a0
  00097C  302efff6             move.w   -$a(a6), d0
  000980  c1fc019a             muls.w   #$19a, d0
  000984  d1c0                 adda.l   d0, a0
  000986  d1fc0000011e         adda.l   #$11e, a0
  00098C  2f08                 move.l   a0, -(a7)
  00098E  a870                 _LocalToGlobal                           ; trap $A870
  000990  206ded9c             movea.l  -$1264(a5), a0
  000994  226ded9c             movea.l  -$1264(a5), a1
  000998  30280016             move.w   $16(a0), d0
  00099C  90690012             sub.w    $12(a1), d0
  0009A0  41edf130             lea.l    -$ed0(a5), a0
  0009A4  322efff6             move.w   -$a(a6), d1
  0009A8  c3fc019a             muls.w   #$19a, d1
  0009AC  d1c1                 adda.l   d1, a0
  0009AE  48c0                 ext.l    d0
  0009B0  21400122             move.l   d0, $122(a0)
  0009B4  206ded9c             movea.l  -$1264(a5), a0
  0009B8  226ded9c             movea.l  -$1264(a5), a1
  0009BC  30280014             move.w   $14(a0), d0
  0009C0  90690010             sub.w    $10(a1), d0
  0009C4  41edf130             lea.l    -$ed0(a5), a0
  0009C8  322efff6             move.w   -$a(a6), d1
  0009CC  c3fc019a             muls.w   #$19a, d1
  0009D0  d1c1                 adda.l   d1, a0
  0009D2  48c0                 ext.l    d0
  0009D4  21400126             move.l   d0, $126(a0)
  0009D8  302dedfc             move.w   -$1204(a5), d0
  0009DC  906dedf8             sub.w    -$1208(a5), d0
  0009E0  48c0                 ext.l    d0
  0009E2  2d40fff0             move.l   d0, -$10(a6)
  0009E6  302dedfa             move.w   -$1206(a5), d0
  0009EA  906dedf6             sub.w    -$120a(a5), d0
  0009EE  48c0                 ext.l    d0
  0009F0  2d40ffec             move.l   d0, -$14(a6)
  0009F4  2f2ded9c             move.l   -$1264(a5), -(a7)
  0009F8  3f2dedf8             move.w   -$1208(a5), -(a7)
  0009FC  3f2dedf6             move.w   -$120a(a5), -(a7)
  000A00  4227                 clr.b    -(a7)
  000A02  a91b                 _MoveWindow                              ; trap $A91B
  000A04  2f2ded9c             move.l   -$1264(a5), -(a7)
  000A08  3f2efff2             move.w   -$e(a6), -(a7)
  000A0C  3f2effee             move.w   -$12(a6), -(a7)
  000A10  1f3cffff             move.b   #$ff, -(a7)
  000A14  a91d                 _SizeWindow                              ; trap $A91D
  000A16  41edf130             lea.l    -$ed0(a5), a0
  000A1A  302efff6             move.w   -$a(a6), d0
  000A1E  c1fc019a             muls.w   #$19a, d0
  000A22  d1c0                 adda.l   d0, a0
  000A24  08e800050198         bset.b   #$5, $198(a0)

loc_0A2A:
  000A2A  41edf130             lea.l    -$ed0(a5), a0
  000A2E  322efff6             move.w   -$a(a6), d1
  000A32  c3fc019a             muls.w   #$19a, d1
  000A36  d1c1                 adda.l   d1, a0
  000A38  202ded9c             move.l   -$1264(a5), d0
  000A3C  22280136             move.l   $136(a0), d1
  000A40  4ebafdba             jsr      sub_07FC(pc)
  000A44  41edf130             lea.l    -$ed0(a5), a0
  000A48  322efff6             move.w   -$a(a6), d1
  000A4C  c3fc019a             muls.w   #$19a, d1
  000A50  d1c1                 adda.l   d1, a0
  000A52  202ded9c             move.l   -$1264(a5), d0
  000A56  2228013a             move.l   $13a(a0), d1
  000A5A  4ebafd46             jsr      sub_07A2(pc)
  000A5E  41edf130             lea.l    -$ed0(a5), a0
  000A62  322efff6             move.w   -$a(a6), d1
  000A66  c3fc019a             muls.w   #$19a, d1
  000A6A  d1c1                 adda.l   d1, a0
  000A6C  202ded9c             move.l   -$1264(a5), d0
  000A70  222800a4             move.l   $a4(a0), d1
  000A74  4eba04a2             jsr      sub_0F18(pc)
  000A78  4267                 clr.w    -(a7)
  000A7A  41edf130             lea.l    -$ed0(a5), a0
  000A7E  302efff6             move.w   -$a(a6), d0
  000A82  c1fc019a             muls.w   #$19a, d0
  000A86  d1c0                 adda.l   d0, a0
  000A88  2f280136             move.l   $136(a0), -(a7)
  000A8C  a960                 _GetControlValue                         ; trap $A960
  000A8E  301f                 move.w   (a7)+, d0
  000A90  4440                 neg.w    d0
  000A92  48c0                 ext.l    d0
  000A94  2d40fff0             move.l   d0, -$10(a6)
  000A98  4267                 clr.w    -(a7)
  000A9A  41edf130             lea.l    -$ed0(a5), a0
  000A9E  302efff6             move.w   -$a(a6), d0
  000AA2  c1fc019a             muls.w   #$19a, d0
  000AA6  d1c0                 adda.l   d0, a0
  000AA8  2f28013a             move.l   $13a(a0), -(a7)
  000AAC  a960                 _GetControlValue                         ; trap $A960
  000AAE  301f                 move.w   (a7)+, d0
  000AB0  4440                 neg.w    d0
  000AB2  48c0                 ext.l    d0
  000AB4  2d40ffec             move.l   d0, -$14(a6)
  000AB8  2e2efff0             move.l   -$10(a6), d7
  000ABC  6604                 bne.b    loc_0AC2
  000ABE  2e2effec             move.l   -$14(a6), d7

loc_0AC2:
  000AC2  6700001e             beq.w    loc_0AE2
  000AC6  3f2efff2             move.w   -$e(a6), -(a7)
  000ACA  3f2effee             move.w   -$12(a6), -(a7)
  000ACE  41edf130             lea.l    -$ed0(a5), a0
  000AD2  302efff6             move.w   -$a(a6), d0
  000AD6  c1fc019a             muls.w   #$19a, d0
  000ADA  d1c0                 adda.l   d0, a0
  000ADC  2f2800a4             move.l   $a4(a0), -(a7)
  000AE0  a9dd                 _TEScroll                                ; trap $A9DD

loc_0AE2:
  000AE2  2f2ded9c             move.l   -$1264(a5), -(a7)
  000AE6  1f3cffff             move.b   #$ff, -(a7)
  000AEA  a908                 _ShowHide                                ; trap $A908
  000AEC  70ff                 moveq    #$ff, d0

loc_0AEE:
  000AEE  4e5e                 unlk     a6
  000AF0  4e75                 rts

loc_0AF2:
  000AF2  526efff6             addq.w   #$1, -$a(a6)
  000AF6  6000fd72             bra.w    loc_086A

loc_0AFA:
  000AFA  426efff4             clr.w    -$c(a6)

loc_0AFE:
  000AFE  0c6e0004fff4         cmpi.w   #$4, -$c(a6)
  000B04  6c000288             bge.w    loc_0D8E
  000B08  41edf79e             lea.l    -$862(a5), a0
  000B0C  302efff4             move.w   -$c(a6), d0
  000B10  c1fc00d2             muls.w   #$d2, d0
  000B14  d1c0                 adda.l   d0, a0
  000B16  2e10                 move.l   (a0), d7
  000B18  66000006             bne.w    loc_0B20
  000B1C  4efa0268             jmp      loc_0D86(pc)

loc_0B20:
  000B20  41edf79e             lea.l    -$862(a5), a0
  000B24  302efff4             move.w   -$c(a6), d0
  000B28  c1fc00d2             muls.w   #$d2, d0
  000B2C  d1c0                 adda.l   d0, a0
  000B2E  20680014             movea.l  $14(a0), a0
  000B32  b1eded9c             cmpa.l   -$1264(a5), a0
  000B36  6600024e             bne.w    loc_0D86
  000B3A  2f2ded9c             move.l   -$1264(a5), -(a7)
  000B3E  4227                 clr.b    -(a7)
  000B40  a908                 _ShowHide                                ; trap $A908
  000B42  206ded9c             movea.l  -$1264(a5), a0
  000B46  2d680010ffe0         move.l   $10(a0), -$20(a6)
  000B4C  2d680014ffe4         move.l   $14(a0), -$1c(a6)
  000B52  41edf79e             lea.l    -$862(a5), a0
  000B56  302efff4             move.w   -$c(a6), d0
  000B5A  c1fc00d2             muls.w   #$d2, d0
  000B5E  d1c0                 adda.l   d0, a0
  000B60  0828000600d0         btst.b   #$6, $d0(a0)
  000B66  67000074             beq.w    loc_0BDC
  000B6A  2f2ded9c             move.l   -$1264(a5), -(a7)
  000B6E  41edf79e             lea.l    -$862(a5), a0
  000B72  302efff4             move.w   -$c(a6), d0
  000B76  c1fc00d2             muls.w   #$d2, d0
  000B7A  d1c0                 adda.l   d0, a0
  000B7C  3f2800ba             move.w   $ba(a0), -(a7)
  000B80  41edf79e             lea.l    -$862(a5), a0
  000B84  302efff4             move.w   -$c(a6), d0
  000B88  c1fc00d2             muls.w   #$d2, d0
  000B8C  d1c0                 adda.l   d0, a0
  000B8E  3f2800b8             move.w   $b8(a0), -(a7)
  000B92  4227                 clr.b    -(a7)
  000B94  a91b                 _MoveWindow                              ; trap $A91B
  000B96  2f2ded9c             move.l   -$1264(a5), -(a7)
  000B9A  41edf79e             lea.l    -$862(a5), a0
  000B9E  302efff4             move.w   -$c(a6), d0
  000BA2  c1fc00d2             muls.w   #$d2, d0
  000BA6  d1c0                 adda.l   d0, a0
  000BA8  3f2800be             move.w   $be(a0), -(a7)
  000BAC  41edf79e             lea.l    -$862(a5), a0
  000BB0  302efff4             move.w   -$c(a6), d0
  000BB4  c1fc00d2             muls.w   #$d2, d0
  000BB8  d1c0                 adda.l   d0, a0
  000BBA  3f2800c2             move.w   $c2(a0), -(a7)
  000BBE  1f3cffff             move.b   #$ff, -(a7)
  000BC2  a91d                 _SizeWindow                              ; trap $A91D
  000BC4  41edf79e             lea.l    -$862(a5), a0
  000BC8  302efff4             move.w   -$c(a6), d0
  000BCC  c1fc00d2             muls.w   #$d2, d0
  000BD0  d1c0                 adda.l   d0, a0
  000BD2  08a8000600d0         bclr.b   #$6, $d0(a0)
  000BD8  4efa00e4             jmp      loc_0CBE(pc)

loc_0BDC:
  000BDC  206ded9c             movea.l  -$1264(a5), a0
  000BE0  43edf79e             lea.l    -$862(a5), a1
  000BE4  302efff4             move.w   -$c(a6), d0
  000BE8  c1fc00d2             muls.w   #$d2, d0
  000BEC  d3c0                 adda.l   d0, a1
  000BEE  3368001200ba         move.w   $12(a0), $ba(a1)
  000BF4  206ded9c             movea.l  -$1264(a5), a0
  000BF8  43edf79e             lea.l    -$862(a5), a1
  000BFC  302efff4             move.w   -$c(a6), d0
  000C00  c1fc00d2             muls.w   #$d2, d0
  000C04  d3c0                 adda.l   d0, a1
  000C06  3368001000b8         move.w   $10(a0), $b8(a1)
  000C0C  41edf79e             lea.l    -$862(a5), a0
  000C10  302efff4             move.w   -$c(a6), d0
  000C14  c1fc00d2             muls.w   #$d2, d0
  000C18  d1c0                 adda.l   d0, a0
  000C1A  d1fc000000b8         adda.l   #$b8, a0
  000C20  2f08                 move.l   a0, -(a7)
  000C22  a870                 _LocalToGlobal                           ; trap $A870
  000C24  206ded9c             movea.l  -$1264(a5), a0
  000C28  226ded9c             movea.l  -$1264(a5), a1
  000C2C  30280016             move.w   $16(a0), d0
  000C30  90690012             sub.w    $12(a1), d0
  000C34  41edf79e             lea.l    -$862(a5), a0
  000C38  322efff4             move.w   -$c(a6), d1
  000C3C  c3fc00d2             muls.w   #$d2, d1
  000C40  d1c1                 adda.l   d1, a0
  000C42  48c0                 ext.l    d0
  000C44  214000bc             move.l   d0, $bc(a0)
  000C48  206ded9c             movea.l  -$1264(a5), a0
  000C4C  226ded9c             movea.l  -$1264(a5), a1
  000C50  30280014             move.w   $14(a0), d0
  000C54  90690010             sub.w    $10(a1), d0
  000C58  41edf79e             lea.l    -$862(a5), a0
  000C5C  322efff4             move.w   -$c(a6), d1
  000C60  c3fc00d2             muls.w   #$d2, d1
  000C64  d1c1                 adda.l   d1, a0
  000C66  48c0                 ext.l    d0
  000C68  214000c0             move.l   d0, $c0(a0)
  000C6C  302dedfc             move.w   -$1204(a5), d0
  000C70  906dedf8             sub.w    -$1208(a5), d0
  000C74  48c0                 ext.l    d0
  000C76  2d40fff0             move.l   d0, -$10(a6)
  000C7A  302dedfa             move.w   -$1206(a5), d0
  000C7E  906dedf6             sub.w    -$120a(a5), d0
  000C82  48c0                 ext.l    d0
  000C84  2d40ffec             move.l   d0, -$14(a6)
  000C88  2f2ded9c             move.l   -$1264(a5), -(a7)
  000C8C  3f2dedf8             move.w   -$1208(a5), -(a7)
  000C90  3f2dedf6             move.w   -$120a(a5), -(a7)
  000C94  4227                 clr.b    -(a7)
  000C96  a91b                 _MoveWindow                              ; trap $A91B
  000C98  2f2ded9c             move.l   -$1264(a5), -(a7)
  000C9C  3f2efff2             move.w   -$e(a6), -(a7)
  000CA0  3f2effee             move.w   -$12(a6), -(a7)
  000CA4  1f3cffff             move.b   #$ff, -(a7)
  000CA8  a91d                 _SizeWindow                              ; trap $A91D
  000CAA  41edf79e             lea.l    -$862(a5), a0
  000CAE  302efff4             move.w   -$c(a6), d0
  000CB2  c1fc00d2             muls.w   #$d2, d0
  000CB6  d1c0                 adda.l   d0, a0
  000CB8  08e8000600d0         bset.b   #$6, $d0(a0)

loc_0CBE:
  000CBE  41edf79e             lea.l    -$862(a5), a0
  000CC2  322efff4             move.w   -$c(a6), d1
  000CC6  c3fc00d2             muls.w   #$d2, d1
  000CCA  d1c1                 adda.l   d1, a0
  000CCC  202ded9c             move.l   -$1264(a5), d0
  000CD0  222800c8             move.l   $c8(a0), d1
  000CD4  4ebafb26             jsr      sub_07FC(pc)
  000CD8  41edf79e             lea.l    -$862(a5), a0
  000CDC  322efff4             move.w   -$c(a6), d1
  000CE0  c3fc00d2             muls.w   #$d2, d1
  000CE4  d1c1                 adda.l   d1, a0
  000CE6  202ded9c             move.l   -$1264(a5), d0
  000CEA  222800cc             move.l   $cc(a0), d1
  000CEE  4ebafab2             jsr      sub_07A2(pc)
  000CF2  41edf79e             lea.l    -$862(a5), a0
  000CF6  322efff4             move.w   -$c(a6), d1
  000CFA  c3fc00d2             muls.w   #$d2, d1
  000CFE  d1c1                 adda.l   d1, a0
  000D00  202ded9c             move.l   -$1264(a5), d0
  000D04  222800b4             move.l   $b4(a0), d1
  000D08  4eba020e             jsr      sub_0F18(pc)
  000D0C  4267                 clr.w    -(a7)
  000D0E  41edf79e             lea.l    -$862(a5), a0
  000D12  302efff4             move.w   -$c(a6), d0
  000D16  c1fc00d2             muls.w   #$d2, d0
  000D1A  d1c0                 adda.l   d0, a0
  000D1C  2f2800c8             move.l   $c8(a0), -(a7)
  000D20  a960                 _GetControlValue                         ; trap $A960
  000D22  301f                 move.w   (a7)+, d0
  000D24  4440                 neg.w    d0
  000D26  48c0                 ext.l    d0
  000D28  2d40fff0             move.l   d0, -$10(a6)
  000D2C  4267                 clr.w    -(a7)
  000D2E  41edf79e             lea.l    -$862(a5), a0
  000D32  302efff4             move.w   -$c(a6), d0
  000D36  c1fc00d2             muls.w   #$d2, d0
  000D3A  d1c0                 adda.l   d0, a0
  000D3C  2f2800cc             move.l   $cc(a0), -(a7)
  000D40  a960                 _GetControlValue                         ; trap $A960
  000D42  301f                 move.w   (a7)+, d0
  000D44  4440                 neg.w    d0
  000D46  48c0                 ext.l    d0
  000D48  2d40ffec             move.l   d0, -$14(a6)
  000D4C  2e2efff0             move.l   -$10(a6), d7
  000D50  6604                 bne.b    loc_0D56
  000D52  2e2effec             move.l   -$14(a6), d7

loc_0D56:
  000D56  6700001e             beq.w    loc_0D76
  000D5A  3f2efff2             move.w   -$e(a6), -(a7)
  000D5E  3f2effee             move.w   -$12(a6), -(a7)
  000D62  41edf79e             lea.l    -$862(a5), a0
  000D66  302efff4             move.w   -$c(a6), d0
  000D6A  c1fc00d2             muls.w   #$d2, d0
  000D6E  d1c0                 adda.l   d0, a0
  000D70  2f2800b4             move.l   $b4(a0), -(a7)
  000D74  a9dd                 _TEScroll                                ; trap $A9DD

loc_0D76:
  000D76  2f2ded9c             move.l   -$1264(a5), -(a7)
  000D7A  1f3cffff             move.b   #$ff, -(a7)
  000D7E  a908                 _ShowHide                                ; trap $A908
  000D80  70ff                 moveq    #$ff, d0
  000D82  6000fd6a             bra.w    loc_0AEE

loc_0D86:
  000D86  526efff4             addq.w   #$1, -$c(a6)
  000D8A  6000fd72             bra.w    loc_0AFE

loc_0D8E:
  000D8E  4280                 clr.l    d0
  000D90  6000fd5c             bra.w    loc_0AEE

JT60:
  000D94  4e56ffaa             link.w   a6, #$ffaa
  000D98  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000D9E  206efff4             movea.l  -$c(a6), a0
  000DA2  2050                 movea.l  (a0), a0
  000DA4  20680052             movea.l  $52(a0), a0
  000DA8  2d680010ffd6         move.l   $10(a0), -$2a(a6)
  000DAE  2d680014ffda         move.l   $14(a0), -$26(a6)
  000DB4  302effd8             move.w   -$28(a6), d0
  000DB8  06400020             addi.w   #$20, d0
  000DBC  3d40ffdc             move.w   d0, -$24(a6)
  000DC0  046e000fffda         subi.w   #$f, -$26(a6)
  000DC6  486effd6             pea.l    -$2a(a6)
  000DCA  a8a3                 _EraseRect                               ; trap $A8A3
  000DCC  486effd6             pea.l    -$2a(a6)
  000DD0  a92a                 _ValidRect                               ; trap $A92A
  000DD2  206efff4             movea.l  -$c(a6), a0
  000DD6  2d50ffd2             move.l   (a0), -$2e(a6)
  000DDA  206effd2             movea.l  -$2e(a6), a0
  000DDE  2d50ffd6             move.l   (a0), -$2a(a6)
  000DE2  2d680004ffda         move.l   $4(a0), -$26(a6)
  000DE8  206effd2             movea.l  -$2e(a6), a0
  000DEC  3d68005effea         move.w   $5e(a0), -$16(a6)
  000DF2  206effd2             movea.l  -$2e(a6), a0
  000DF6  2068003e             movea.l  $3e(a0), a0
  000DFA  226effd2             movea.l  -$2e(a6), a1
  000DFE  3029003c             move.w   $3c(a1), d0
  000E02  5340                 subq.w   #$1, d0
  000E04  2050                 movea.l  (a0), a0
  000E06  d0c0                 adda.w   d0, a0
  000E08  0c10000d             cmpi.b   #$d, (a0)
  000E0C  66000006             bne.w    loc_0E14
  000E10  526effea             addq.w   #$1, -$16(a6)

loc_0E14:
  000E14  206effd2             movea.l  -$2e(a6), a0
  000E18  30280018             move.w   $18(a0), d0
  000E1C  48c0                 ext.l    d0
  000E1E  2d40ffec             move.l   d0, -$14(a6)
  000E22  42aefff0             clr.l    -$10(a6)
  000E26  3d7c0004ffe8         move.w   #$4, -$18(a6)
  000E2C  302effd6             move.w   -$2a(a6), d0
  000E30  5540                 subq.w   #$2, d0
  000E32  3d40ffe6             move.w   d0, -$1a(a6)

loc_0E36:
  000E36  302effee             move.w   -$12(a6), d0
  000E3A  d16effe6             add.w    d0, -$1a(a6)
  000E3E  3f2effe8             move.w   -$18(a6), -(a7)
  000E42  3f2effe6             move.w   -$1a(a6), -(a7)
  000E46  a893                 _MoveTo                                  ; trap $A893
  000E48  302effea             move.w   -$16(a6), d0
  000E4C  48c0                 ext.l    d0
  000E4E  b0aefff0             cmp.l    -$10(a6), d0
  000E52  6e000014             bgt.w    loc_0E68
  000E56  3f3c0010             move.w   #$10, -(a7)
  000E5A  4267                 clr.w    -(a7)
  000E5C  a894                 _Move                                    ; trap $A894
  000E5E  3f3c00a9             move.w   #$a9, -(a7)
  000E62  a883                 _DrawChar                                ; trap $A883
  000E64  4efa0042             jmp      loc_0EA8(pc)

loc_0E68:
  000E68  2e2efff0             move.l   -$10(a6), d7
  000E6C  66000014             bne.w    loc_0E82
  000E70  3f3c0010             move.w   #$10, -(a7)
  000E74  4267                 clr.w    -(a7)
  000E76  a894                 _Move                                    ; trap $A894
  000E78  3f3c00a9             move.w   #$a9, -(a7)
  000E7C  a883                 _DrawChar                                ; trap $A883
  000E7E  4efa0022             jmp      loc_0EA2(pc)

loc_0E82:
  000E82  3f3c005b             move.w   #$5b, -(a7)
  000E86  a883                 _DrawChar                                ; trap $A883
  000E88  202efff0             move.l   -$10(a6), d0
  000E8C  486effde             pea.l    -$22(a6)
  000E90  221f                 move.l   (a7)+, d1
  000E92  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  000E96  486effde             pea.l    -$22(a6)
  000E9A  a884                 _DrawString                              ; trap $A884
  000E9C  3f3c005d             move.w   #$5d, -(a7)
  000EA0  a883                 _DrawChar                                ; trap $A883

loc_0EA2:
  000EA2  52aefff0             addq.l   #$1, -$10(a6)
  000EA6  608e                 bra.b    loc_0E36

loc_0EA8:
  000EA8  4e5e                 unlk     a6
  000EAA  4e75                 rts

sub_0EAC:
  000EAC  4e56ffc8             link.w   a6, #$ffc8
  000EB0  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000EB6  206efff0             movea.l  -$10(a6), a0
  000EBA  d1fc00000010         adda.l   #$10, a0
  000EC0  2d48fff4             move.l   a0, -$c(a6)
  000EC4  206efff4             movea.l  -$c(a6), a0
  000EC8  0468000f0006         subi.w   #$f, $6(a0)
  000ECE  206efff4             movea.l  -$c(a6), a0
  000ED2  0468000f0004         subi.w   #$f, $4(a0)
  000ED8  4e5e                 unlk     a6
  000EDA  4e75                 rts
  000EDC  4e56ffb8             link.w   a6, #$ffb8
  000EE0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000EE6  202efff4             move.l   -$c(a6), d0
  000EEA  486effe4             pea.l    -$1c(a6)
  000EEE  221f                 move.l   (a7)+, d1
  000EF0  4ebaffba             jsr      sub_0EAC(pc)
  000EF4  202efff4             move.l   -$c(a6), d0
  000EF8  486effec             pea.l    -$14(a6)
  000EFC  221f                 move.l   (a7)+, d1
  000EFE  4ebaffac             jsr      sub_0EAC(pc)
  000F02  586effee             addq.w   #$4, -$12(a6)
  000F06  42a7                 clr.l    -(a7)
  000F08  486effec             pea.l    -$14(a6)
  000F0C  486effe4             pea.l    -$1c(a6)
  000F10  a9d2                 _TENew                                   ; trap $A9D2
  000F12  205f                 movea.l  (a7)+, a0
  000F14  4e5e                 unlk     a6
  000F16  4e75                 rts

sub_0F18:
  000F18  4e56ffc0             link.w   a6, #$ffc0
  000F1C  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000F22  206efff0             movea.l  -$10(a6), a0
  000F26  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000F2C  2d680014ffec         move.l   $14(a0), -$14(a6)
  000F32  046e000fffee         subi.w   #$f, -$12(a6)
  000F38  046e000fffec         subi.w   #$f, -$14(a6)
  000F3E  206efff4             movea.l  -$c(a6), a0
  000F42  2050                 movea.l  (a0), a0
  000F44  216effe80008         move.l   -$18(a6), $8(a0)
  000F4A  216effec000c         move.l   -$14(a6), $c(a0)
  000F50  206efff0             movea.l  -$10(a6), a0
  000F54  0c680084006c         cmpi.w   #$84, $6c(a0)
  000F5A  66000014             bne.w    loc_0F70
  000F5E  206efff4             movea.l  -$c(a6), a0
  000F62  2050                 movea.l  (a0), a0
  000F64  06680020000a         addi.w   #$20, $a(a0)
  000F6A  066e0020ffea         addi.w   #$20, -$16(a6)

loc_0F70:
  000F70  586effea             addq.w   #$4, -$16(a6)
  000F74  206efff4             movea.l  -$c(a6), a0
  000F78  2050                 movea.l  (a0), a0
  000F7A  20aeffe8             move.l   -$18(a6), (a0)
  000F7E  216effec0004         move.l   -$14(a6), $4(a0)
  000F84  2f2efff4             move.l   -$c(a6), -(a7)
  000F88  a9d0                 _TECalText                               ; trap $A9D0
  000F8A  4e5e                 unlk     a6
  000F8C  4e75                 rts

JT54:
  000F8E  4e56fea8             link.w   a6, #$fea8
  000F92  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  000F98  4267                 clr.w    -(a7)
  000F9A  a938                 _HiliteMenu                              ; trap $A938
  000F9C  a850                 _InitCursor                              ; trap $A850

loc_0F9E:
  000F9E  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000FA2  4a80                 tst.l    d0
  000FA4  66000004             bne.w    loc_0FAA
  000FA8  60f4                 bra.b    loc_0F9E

loc_0FAA:
  000FAA  4280                 clr.l    d0
  000FAC  41fa0b5f             lea.l    $1b0d(pc), a0
  000FB0  2208                 move.l   a0, d1
  000FB2  7403                 moveq    #$3, d2
  000FB4  486efed4             pea.l    -$12c(a6)
  000FB8  261f                 move.l   (a7)+, d3
  000FBA  4284                 clr.l    d4
  000FBC  4285                 clr.l    d5
  000FBE  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000FC2  2d40fee8             move.l   d0, -$118(a6)
  000FC6  2e2efee8             move.l   -$118(a6), d7
  000FCA  6600000e             bne.w    loc_0FDA
  000FCE  206efed4             movea.l  -$12c(a6), a0
  000FD2  2050                 movea.l  (a0), a0
  000FD4  216effec0010         move.l   -$14(a6), $10(a0)

loc_0FDA:
  000FDA  4280                 clr.l    d0
  000FDC  41fa0b33             lea.l    $1b11(pc), a0
  000FE0  2208                 move.l   a0, d1
  000FE2  7403                 moveq    #$3, d2
  000FE4  486efed4             pea.l    -$12c(a6)
  000FE8  261f                 move.l   (a7)+, d3
  000FEA  4284                 clr.l    d4
  000FEC  4285                 clr.l    d5
  000FEE  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000FF2  2d40fee8             move.l   d0, -$118(a6)
  000FF6  206efed4             movea.l  -$12c(a6), a0
  000FFA  7014                 moveq    #$14, d0
  000FFC  a024                 _SetHandleSize                           ; trap $A024
  000FFE  206efed4             movea.l  -$12c(a6), a0
  001002  2050                 movea.l  (a0), a0
  001004  20bc00000014         move.l   #$14, (a0)
  00100A  206efed4             movea.l  -$12c(a6), a0
  00100E  2050                 movea.l  (a0), a0
  001010  42a80010             clr.l    $10(a0)
  001014  41edf130             lea.l    -$ed0(a5), a0
  001018  302df12e             move.w   -$ed2(a5), d0
  00101C  c1fc019a             muls.w   #$19a, d0
  001020  d1c0                 adda.l   d0, a0
  001022  2d6800acfee0         move.l   $ac(a0), -$120(a6)
  001028  41edf130             lea.l    -$ed0(a5), a0
  00102C  302df12e             move.w   -$ed2(a5), d0
  001030  c1fc019a             muls.w   #$19a, d0
  001034  d1c0                 adda.l   d0, a0
  001036  2d6800d0fed8         move.l   $d0(a0), -$128(a6)
  00103C  41edf130             lea.l    -$ed0(a5), a0
  001040  302df12e             move.w   -$ed2(a5), d0
  001044  c1fc019a             muls.w   #$19a, d0
  001048  d1c0                 adda.l   d0, a0
  00104A  217c0000000600ac     move.l   #$6, $ac(a0)
  001052  41edf130             lea.l    -$ed0(a5), a0
  001056  302df12e             move.w   -$ed2(a5), d0
  00105A  c1fc019a             muls.w   #$19a, d0
  00105E  d1c0                 adda.l   d0, a0
  001060  216efed400d0         move.l   -$12c(a6), $d0(a0)

loc_1066:
  001066  42aefedc             clr.l    -$124(a6)
  00106A  42aefff4             clr.l    -$c(a6)
  00106E  42aefff0             clr.l    -$10(a6)
  001072  2d7cfffffffffee4     move.l   #$ffffffff, -$11c(a6)

loc_107A:
  00107A  486deda8             pea.l    -$1258(a5)
  00107E  201f                 move.l   (a7)+, d0
  001080  4281                 clr.l    d1
  001082  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  001086  2d40fee8             move.l   d0, -$118(a6)
  00108A  2e2efee8             move.l   -$118(a6), d7
  00108E  67000024             beq.w    loc_10B4

loc_1092:
  001092  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001096  4a80                 tst.l    d0
  001098  66000004             bne.w    loc_109E
  00109C  60f4                 bra.b    loc_1092

loc_109E:
  00109E  41edf130             lea.l    -$ed0(a5), a0
  0010A2  302df12e             move.w   -$ed2(a5), d0
  0010A6  c1fc019a             muls.w   #$19a, d0
  0010AA  d1c0                 adda.l   d0, a0
  0010AC  4268017e             clr.w    $17e(a0)
  0010B0  4efa0146             jmp      loc_11F8(pc)

loc_10B4:
  0010B4  0c6dffffedac         cmpi.w   #$ffff, -$1254(a5)
  0010BA  66000016             bne.w    loc_10D2
  0010BE  2d7cfffffffffee4     move.l   #$ffffffff, -$11c(a6)
  0010C6  2d6deda8fff0         move.l   -$1258(a5), -$10(a6)
  0010CC  2d6dedaefff4         move.l   -$1252(a5), -$c(a6)

loc_10D2:
  0010D2  0c6dfffaedac         cmpi.w   #$fffa, -$1254(a5)
  0010D8  66000016             bne.w    loc_10F0
  0010DC  2d7cfffffffffee4     move.l   #$ffffffff, -$11c(a6)
  0010E4  42aefff0             clr.l    -$10(a6)
  0010E8  42aefff4             clr.l    -$c(a6)
  0010EC  4efa010a             jmp      loc_11F8(pc)

loc_10F0:
  0010F0  3e2dedac             move.w   -$1254(a5), d7
  0010F4  6c000014             bge.w    loc_110A
  0010F8  486deda8             pea.l    -$1258(a5)
  0010FC  201f                 move.l   (a7)+, d0
  0010FE  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001102  2d40fee8             move.l   d0, -$118(a6)
  001106  6000ff72             bra.w    loc_107A

loc_110A:
  00110A  2e2efff0             move.l   -$10(a6), d7
  00110E  6600004c             bne.w    loc_115C
  001112  2d6dedaefff4         move.l   -$1252(a5), -$c(a6)
  001118  2d6deda8fff0         move.l   -$1258(a5), -$10(a6)
  00111E  206efff0             movea.l  -$10(a6), a0
  001122  2050                 movea.l  (a0), a0
  001124  082800050004         btst.b   #$5, $4(a0)
  00112A  67000026             beq.w    loc_1152
  00112E  486deda8             pea.l    -$1258(a5)
  001132  201f                 move.l   (a7)+, d0
  001134  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  001138  206efff0             movea.l  -$10(a6), a0
  00113C  2050                 movea.l  (a0), a0
  00113E  3e28000e             move.w   $e(a0), d7
  001142  6600000a             bne.w    loc_114E
  001146  2d7c0000000cffec     move.l   #$c, -$14(a6)

loc_114E:
  00114E  6000ff16             bra.w    loc_1066

loc_1152:
  001152  302dedac             move.w   -$1254(a5), d0
  001156  48c0                 ext.l    d0
  001158  2d40fee4             move.l   d0, -$11c(a6)

loc_115C:
  00115C  2b7cffffffffedae     move.l   #$ffffffff, -$1252(a5)
  001164  486deda8             pea.l    -$1258(a5)
  001168  201f                 move.l   (a7)+, d0
  00116A  4281                 clr.l    d1
  00116C  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  001170  2d40fee8             move.l   d0, -$118(a6)
  001174  2e2efee8             move.l   -$118(a6), d7
  001178  67000006             beq.w    loc_1180
  00117C  4efa007a             jmp      loc_11F8(pc)

loc_1180:
  001180  486deda8             pea.l    -$1258(a5)
  001184  201f                 move.l   (a7)+, d0
  001186  7201                 moveq    #$1, d1
  001188  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  00118C  2d40fee8             move.l   d0, -$118(a6)
  001190  2e2efee8             move.l   -$118(a6), d7
  001194  67000006             beq.w    loc_119C
  001198  4efa005e             jmp      loc_11F8(pc)

loc_119C:
  00119C  3e2dedac             move.w   -$1254(a5), d7
  0011A0  67000014             beq.w    loc_11B6
  0011A4  486deda8             pea.l    -$1258(a5)
  0011A8  201f                 move.l   (a7)+, d0
  0011AA  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0011AE  2d40fee8             move.l   d0, -$118(a6)
  0011B2  6000feb2             bra.w    loc_1066

loc_11B6:
  0011B6  206deda8             movea.l  -$1258(a5), a0
  0011BA  2050                 movea.l  (a0), a0
  0011BC  2d680008fedc         move.l   $8(a0), -$124(a6)

loc_11C2:
  0011C2  41edf130             lea.l    -$ed0(a5), a0
  0011C6  302df12e             move.w   -$ed2(a5), d0
  0011CA  c1fc019a             muls.w   #$19a, d0
  0011CE  d1c0                 adda.l   d0, a0
  0011D0  102dedb2             move.b   -$124e(a5), d0
  0011D4  4880                 ext.w    d0
  0011D6  b068017e             cmp.w    $17e(a0), d0
  0011DA  6c000018             bge.w    loc_11F4
  0011DE  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0011E2  2d40fee8             move.l   d0, -$118(a6)
  0011E6  2e2efee8             move.l   -$118(a6), d7
  0011EA  67000006             beq.w    loc_11F2
  0011EE  4efa0004             jmp      loc_11F4(pc)

loc_11F2:
  0011F2  60ce                 bra.b    loc_11C2

loc_11F4:
  0011F4  4efa0002             jmp      loc_11F8(pc)

loc_11F8:
  0011F8  0cae00000001ffec     cmpi.l   #$1, -$14(a6)
  001200  6d0a                 blt.b    loc_120C
  001202  0cae00000024ffec     cmpi.l   #$24, -$14(a6)
  00120A  6f06                 ble.b    loc_1212

loc_120C:
  00120C  103c0001             move.b   #$1, d0
  001210  6002                 bra.b    loc_1214

loc_1212:
  001212  4200                 clr.b    d0

loc_1214:
  001214  4a00                 tst.b    d0
  001216  6700000a             beq.w    loc_1222
  00121A  2d7c00000001ffec     move.l   #$1, -$14(a6)

loc_1222:
  001222  486efeec             pea.l    -$114(a6)
  001226  201f                 move.l   (a7)+, d0
  001228  223c00000153         move.l   #$153, d1
  00122E  242effec             move.l   -$14(a6), d2
  001232  4ead0392             jsr      $392(a5)                        ; -> CODE 9 JT110
  001236  486efeec             pea.l    -$114(a6)
  00123A  201f                 move.l   (a7)+, d0
  00123C  4ead0052             jsr      $52(a5)                         ; -> CODE 1 PtoCStr (JT6)
  001240  41edf130             lea.l    -$ed0(a5), a0
  001244  302df12e             move.w   -$ed2(a5), d0
  001248  c1fc019a             muls.w   #$19a, d0
  00124C  d1c0                 adda.l   d0, a0
  00124E  2050                 movea.l  (a0), a0
  001250  2050                 movea.l  (a0), a0
  001252  0c280009000c         cmpi.b   #$9, $c(a0)
  001258  660001a4             bne.w    loc_13FE
  00125C  0cae00000020ffec     cmpi.l   #$20, -$14(a6)
  001264  6700001e             beq.w    loc_1284
  001268  486efeec             pea.l    -$114(a6)
  00126C  201f                 move.l   (a7)+, d0
  00126E  4eba083a             jsr      JT58(pc)
  001272  2200                 move.l   d0, d1
  001274  486efeec             pea.l    -$114(a6)
  001278  201f                 move.l   (a7)+, d0
  00127A  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  00127E  700d                 moveq    #$d, d0
  001280  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69

loc_1284:
  001284  2e2efee4             move.l   -$11c(a6), d7
  001288  6f000068             ble.w    loc_12F2
  00128C  206efedc             movea.l  -$124(a6), a0
  001290  a029                 _HLock                                   ; trap $A029
  001292  206efedc             movea.l  -$124(a6), a0
  001296  a025                 _GetHandleSize                           ; trap $A025
  001298  2200                 move.l   d0, d1
  00129A  206efedc             movea.l  -$124(a6), a0
  00129E  2010                 move.l   (a0), d0
  0012A0  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0012A4  206efedc             movea.l  -$124(a6), a0
  0012A8  a02a                 _HUnlock                                 ; trap $A02A
  0012AA  41fa0869             lea.l    $1b15(pc), a0
  0012AE  2008                 move.l   a0, d0
  0012B0  7202                 moveq    #$2, d1
  0012B2  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0012B6  202efee4             move.l   -$11c(a6), d0
  0012BA  486efeec             pea.l    -$114(a6)
  0012BE  221f                 move.l   (a7)+, d1
  0012C0  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0012C4  122efeec             move.b   -$114(a6), d1
  0012C8  4881                 ext.w    d1
  0012CA  48c1                 ext.l    d1
  0012CC  486efeed             pea.l    -$113(a6)
  0012D0  201f                 move.l   (a7)+, d0
  0012D2  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0012D6  41fa0840             lea.l    $1b18(pc), a0
  0012DA  2008                 move.l   a0, d0
  0012DC  7202                 moveq    #$2, d1
  0012DE  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0012E2  206efedc             movea.l  -$124(a6), a0
  0012E6  a025                 _GetHandleSize                           ; trap $A025
  0012E8  5880                 addq.l   #$4, d0
  0012EA  d12efeec             add.b    d0, -$114(a6)
  0012EE  4efa0006             jmp      loc_12F6(pc)

loc_12F2:
  0012F2  422efeec             clr.b    -$114(a6)

loc_12F6:
  0012F6  2e2efff0             move.l   -$10(a6), d7
  0012FA  6708                 beq.b    loc_1304
  0012FC  0cae00000020ffec     cmpi.l   #$20, -$14(a6)

loc_1304:
  001304  670000e0             beq.w    loc_13E6
  001308  1e2efeec             move.b   -$114(a6), d7
  00130C  6600000e             bne.w    loc_131C
  001310  41fa0809             lea.l    $1b1b(pc), a0
  001314  2008                 move.l   a0, d0
  001316  7206                 moveq    #$6, d1
  001318  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80

loc_131C:
  00131C  206efff0             movea.l  -$10(a6), a0
  001320  a029                 _HLock                                   ; trap $A029
  001322  202efff0             move.l   -$10(a6), d0
  001326  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00132A  2200                 move.l   d0, d1
  00132C  206efff0             movea.l  -$10(a6), a0
  001330  2050                 movea.l  (a0), a0
  001332  226efff0             movea.l  -$10(a6), a1
  001336  2251                 movea.l  (a1), a1
  001338  1029000d             move.b   $d(a1), d0
  00133C  e508                 lsl.b    #$2, d0
  00133E  024000ff             andi.w   #$ff, d0
  001342  02800000ffff         andi.l   #$ffff, d0
  001348  d1c0                 adda.l   d0, a0
  00134A  d1fc00000010         adda.l   #$10, a0
  001350  2008                 move.l   a0, d0
  001352  242efff4             move.l   -$c(a6), d2
  001356  4ead0a62             jsr      $a62(a5)                        ; -> CODE 45 JT328
  00135A  2d40fff4             move.l   d0, -$c(a6)
  00135E  206efff0             movea.l  -$10(a6), a0
  001362  a02a                 _HUnlock                                 ; trap $A02A
  001364  700d                 moveq    #$d, d0
  001366  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00136A  2e2efff4             move.l   -$c(a6), d7
  00136E  6d10                 blt.b    loc_1380
  001370  0cae00000064fff4     cmpi.l   #$64, -$c(a6)
  001378  6c06                 bge.b    loc_1380
  00137A  103c0001             move.b   #$1, d0
  00137E  6002                 bra.b    loc_1382

loc_1380:
  001380  4200                 clr.b    d0

loc_1382:
  001382  4a00                 tst.b    d0
  001384  67000060             beq.w    loc_13E6
  001388  102efeec             move.b   -$114(a6), d0
  00138C  4880                 ext.w    d0
  00138E  48c0                 ext.l    d0
  001390  2d40fee4             move.l   d0, -$11c(a6)
  001394  4a80                 tst.l    d0
  001396  6700001e             beq.w    loc_13B6

loc_139A:
  00139A  53aefee4             subq.l   #$1, -$11c(a6)
  00139E  202efee4             move.l   -$11c(a6), d0
  0013A2  5280                 addq.l   #$1, d0
  0013A4  4a80                 tst.l    d0
  0013A6  6700000a             beq.w    loc_13B2
  0013AA  7020                 moveq    #$20, d0
  0013AC  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0013B0  60e8                 bra.b    loc_139A

loc_13B2:
  0013B2  4efa000e             jmp      loc_13C2(pc)

loc_13B6:
  0013B6  41fa0763             lea.l    $1b1b(pc), a0
  0013BA  2008                 move.l   a0, d0
  0013BC  7206                 moveq    #$6, d1
  0013BE  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80

loc_13C2:
  0013C2  53aefff4             subq.l   #$1, -$c(a6)
  0013C6  202efff4             move.l   -$c(a6), d0
  0013CA  5280                 addq.l   #$1, d0
  0013CC  4a80                 tst.l    d0
  0013CE  6700000a             beq.w    loc_13DA
  0013D2  7020                 moveq    #$20, d0
  0013D4  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0013D8  60e8                 bra.b    loc_13C2

loc_13DA:
  0013DA  41fa0746             lea.l    $1b22(pc), a0
  0013DE  2008                 move.l   a0, d0
  0013E0  7202                 moveq    #$2, d1
  0013E2  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80

loc_13E6:
  0013E6  41edf130             lea.l    -$ed0(a5), a0
  0013EA  302df12e             move.w   -$ed2(a5), d0
  0013EE  c1fc019a             muls.w   #$19a, d0
  0013F2  d1c0                 adda.l   d0, a0
  0013F4  08a800020198         bclr.b   #$2, $198(a0)
  0013FA  4efa000c             jmp      loc_1408(pc)

loc_13FE:
  0013FE  486efeec             pea.l    -$114(a6)
  001402  201f                 move.l   (a7)+, d0
  001404  4eba024e             jsr      sub_1654(pc)

loc_1408:
  001408  206efed4             movea.l  -$12c(a6), a0
  00140C  a025                 _GetHandleSize                           ; trap $A025
  00140E  5380                 subq.l   #$1, d0
  001410  206efed4             movea.l  -$12c(a6), a0
  001414  2050                 movea.l  (a0), a0
  001416  2080                 move.l   d0, (a0)
  001418  206efed4             movea.l  -$12c(a6), a0
  00141C  a025                 _GetHandleSize                           ; trap $A025
  00141E  048000000015         subi.l   #$15, d0
  001424  206efed4             movea.l  -$12c(a6), a0
  001428  2050                 movea.l  (a0), a0
  00142A  21400010             move.l   d0, $10(a0)
  00142E  41edf130             lea.l    -$ed0(a5), a0
  001432  302df12e             move.w   -$ed2(a5), d0
  001436  c1fc019a             muls.w   #$19a, d0
  00143A  d1c0                 adda.l   d0, a0
  00143C  216efee000ac         move.l   -$120(a6), $ac(a0)
  001442  41edf130             lea.l    -$ed0(a5), a0
  001446  302df12e             move.w   -$ed2(a5), d0
  00144A  c1fc019a             muls.w   #$19a, d0
  00144E  d1c0                 adda.l   d0, a0
  001450  216efed800d0         move.l   -$128(a6), $d0(a0)
  001456  0cae0000000dffec     cmpi.l   #$d, -$14(a6)
  00145E  66000054             bne.w    loc_14B4
  001462  4280                 clr.l    d0
  001464  41fa06bf             lea.l    $1b25(pc), a0
  001468  2208                 move.l   a0, d1
  00146A  7404                 moveq    #$4, d2
  00146C  486efed0             pea.l    -$130(a6)
  001470  261f                 move.l   (a7)+, d3
  001472  4284                 clr.l    d4
  001474  4285                 clr.l    d5
  001476  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00147A  2d40fee8             move.l   d0, -$118(a6)
  00147E  2e2efee8             move.l   -$118(a6), d7
  001482  6600002c             bne.w    loc_14B0
  001486  202efed0             move.l   -$130(a6), d0
  00148A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00148E  4a80                 tst.l    d0
  001490  6600001e             bne.w    loc_14B0
  001494  4280                 clr.l    d0
  001496  41fa0692             lea.l    $1b2a(pc), a0
  00149A  2208                 move.l   a0, d1
  00149C  7404                 moveq    #$4, d2
  00149E  486efed0             pea.l    -$130(a6)
  0014A2  261f                 move.l   (a7)+, d3
  0014A4  4284                 clr.l    d4
  0014A6  4285                 clr.l    d5
  0014A8  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0014AC  2d40fee8             move.l   d0, -$118(a6)

loc_14B0:
  0014B0  4efa001e             jmp      loc_14D0(pc)

loc_14B4:
  0014B4  4280                 clr.l    d0
  0014B6  41fa0672             lea.l    $1b2a(pc), a0
  0014BA  2208                 move.l   a0, d1
  0014BC  7404                 moveq    #$4, d2
  0014BE  486efed0             pea.l    -$130(a6)
  0014C2  261f                 move.l   (a7)+, d3
  0014C4  4284                 clr.l    d4
  0014C6  4285                 clr.l    d5
  0014C8  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0014CC  2d40fee8             move.l   d0, -$118(a6)

loc_14D0:
  0014D0  2e2efee8             move.l   -$118(a6), d7
  0014D4  660c                 bne.b    loc_14E2
  0014D6  202efed0             move.l   -$130(a6), d0
  0014DA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0014DE  4a80                 tst.l    d0
  0014E0  6606                 bne.b    loc_14E8

loc_14E2:
  0014E2  103c0001             move.b   #$1, d0
  0014E6  6002                 bra.b    loc_14EA

loc_14E8:
  0014E8  4200                 clr.b    d0

loc_14EA:
  0014EA  4a00                 tst.b    d0
  0014EC  67000042             beq.w    loc_1530
  0014F0  4ead023a             jsr      $23a(a5)                        ; -> CODE 5 JT67
  0014F4  41edf130             lea.l    -$ed0(a5), a0
  0014F8  302df12e             move.w   -$ed2(a5), d0
  0014FC  c1fc019a             muls.w   #$19a, d0
  001500  d1c0                 adda.l   d0, a0
  001502  202800a4             move.l   $a4(a0), d0
  001506  4ead025a             jsr      $25a(a5)                        ; -> CODE 5 JT71
  00150A  4a80                 tst.l    d0
  00150C  67000008             beq.w    loc_1516
  001510  700d                 moveq    #$d, d0
  001512  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69

loc_1516:
  001516  202efed4             move.l   -$12c(a6), d0
  00151A  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00151E  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  001522  486efed4             pea.l    -$12c(a6)
  001526  201f                 move.l   (a7)+, d0
  001528  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00152C  4efa011c             jmp      loc_164A(pc)

loc_1530:
  001530  486efed0             pea.l    -$130(a6)
  001534  201f                 move.l   (a7)+, d0
  001536  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  00153A  2d40fee8             move.l   d0, -$118(a6)
  00153E  2e2efee8             move.l   -$118(a6), d7
  001542  67000022             beq.w    loc_1566
  001546  202efed4             move.l   -$12c(a6), d0
  00154A  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00154E  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  001552  486efed4             pea.l    -$12c(a6)
  001556  201f                 move.l   (a7)+, d0
  001558  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00155C  1b7cffffedc0         move.b   #$ff, -$1240(a5)

loc_1562:
  001562  4e5e                 unlk     a6
  001564  4e75                 rts

loc_1566:
  001566  3b7cfffeedac         move.w   #$fffe, -$1254(a5)
  00156C  2b6efed0eda8         move.l   -$130(a6), -$1258(a5)
  001572  206efed0             movea.l  -$130(a6), a0
  001576  2050                 movea.l  (a0), a0
  001578  08a800070004         bclr.b   #$7, $4(a0)
  00157E  206efed0             movea.l  -$130(a6), a0
  001582  a029                 _HLock                                   ; trap $A029
  001584  206efed0             movea.l  -$130(a6), a0
  001588  2050                 movea.l  (a0), a0
  00158A  2b680010edae         move.l   $10(a0), -$1252(a5)
  001590  206efed0             movea.l  -$130(a6), a0
  001594  2050                 movea.l  (a0), a0
  001596  226efed0             movea.l  -$130(a6), a1
  00159A  2251                 movea.l  (a1), a1
  00159C  1029000d             move.b   $d(a1), d0
  0015A0  e508                 lsl.b    #$2, d0
  0015A2  024000ff             andi.w   #$ff, d0
  0015A6  02800000ffff         andi.l   #$ffff, d0
  0015AC  d1c0                 adda.l   d0, a0
  0015AE  43edf130             lea.l    -$ed0(a5), a1
  0015B2  302df12e             move.w   -$ed2(a5), d0
  0015B6  c1fc019a             muls.w   #$19a, d0
  0015BA  d3c0                 adda.l   d0, a1
  0015BC  d1fc00000010         adda.l   #$10, a0
  0015C2  23480194             move.l   a0, $194(a1)
  0015C6  41edf130             lea.l    -$ed0(a5), a0
  0015CA  302df12e             move.w   -$ed2(a5), d0
  0015CE  c1fc019a             muls.w   #$19a, d0
  0015D2  d1c0                 adda.l   d0, a0
  0015D4  20680194             movea.l  $194(a0), a0
  0015D8  d1ededae             adda.l   -$1252(a5), a0
  0015DC  43edf130             lea.l    -$ed0(a5), a1
  0015E0  302df12e             move.w   -$ed2(a5), d0
  0015E4  c1fc019a             muls.w   #$19a, d0
  0015E8  d3c0                 adda.l   d0, a1
  0015EA  5388                 subq.l   #$1, a0
  0015EC  23480190             move.l   a0, $190(a1)
  0015F0  422dedb2             clr.b    -$124e(a5)
  0015F4  486deda8             pea.l    -$1258(a5)
  0015F8  201f                 move.l   (a7)+, d0
  0015FA  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0015FE  2d40fee8             move.l   d0, -$118(a6)
  001602  41edf130             lea.l    -$ed0(a5), a0
  001606  302df12e             move.w   -$ed2(a5), d0
  00160A  c1fc019a             muls.w   #$19a, d0
  00160E  d1c0                 adda.l   d0, a0
  001610  08a800070198         bclr.b   #$7, $198(a0)
  001616  41edf130             lea.l    -$ed0(a5), a0
  00161A  302df12e             move.w   -$ed2(a5), d0
  00161E  c1fc019a             muls.w   #$19a, d0
  001622  d1c0                 adda.l   d0, a0
  001624  216deda80182         move.l   -$1258(a5), $182(a0)
  00162A  216dedac0186         move.l   -$1254(a5), $186(a0)
  001630  216dedb0018a         move.l   -$1250(a5), $18a(a0)
  001636  41edf130             lea.l    -$ed0(a5), a0
  00163A  302df12e             move.w   -$ed2(a5), d0
  00163E  c1fc019a             muls.w   #$19a, d0
  001642  d1c0                 adda.l   d0, a0
  001644  08e800020198         bset.b   #$2, $198(a0)

loc_164A:
  00164A  1b7cffffedc0         move.b   #$ff, -$1240(a5)
  001650  6000ff10             bra.w    loc_1562

sub_1654:
  001654  4e56fec8             link.w   a6, #$fec8
  001658  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00165E  486efef0             pea.l    -$110(a6)
  001662  a874                 _GetPort                                 ; trap $A874
  001664  a850                 _InitCursor                              ; trap $A850
  001666  202efff4             move.l   -$c(a6), d0
  00166A  4eba043e             jsr      JT58(pc)
  00166E  1d40fef4             move.b   d0, -$10c(a6)
  001672  206efff4             movea.l  -$c(a6), a0
  001676  43eefef5             lea.l    -$10b(a6), a1
  00167A  102efef4             move.b   -$10c(a6), d0
  00167E  4880                 ext.w    d0
  001680  48c0                 ext.l    d0
  001682  a02e                 _BlockMove                               ; trap $A02E
  001684  486efef4             pea.l    -$10c(a6)
  001688  487a0482             pea.l    $1b0c(pc)
  00168C  487a047e             pea.l    $1b0c(pc)
  001690  487a047a             pea.l    $1b0c(pc)
  001694  a98b                 _ParamText                               ; trap $A98B
  001696  4267                 clr.w    -(a7)
  001698  3f3c0151             move.w   #$151, -(a7)
  00169C  42a7                 clr.l    -(a7)
  00169E  a985                 _Alert                                   ; trap $A985
  0016A0  301f                 move.w   (a7)+, d0
  0016A2  2f2efef0             move.l   -$110(a6), -(a7)
  0016A6  a873                 _SetPort                                 ; trap $A873
  0016A8  4e5e                 unlk     a6
  0016AA  4e75                 rts

JT55:
  0016AC  4e56ffd0             link.w   a6, #$ffd0
  0016B0  2d4efffc             move.l   a6, -$4(a6)
  0016B4  2038029e             move.l   $29e.w, d0
  0016B8  5480                 addq.l   #$2, d0
  0016BA  2040                 movea.l  d0, a0
  0016BC  4210                 clr.b    (a0)
  0016BE  4e5e                 unlk     a6
  0016C0  4e75                 rts

JT53:
  0016C2  4e56ffbe             link.w   a6, #$ffbe
  0016C6  2d4efffc             move.l   a6, -$4(a6)
  0016CA  2b6ded7eed9c         move.l   -$1282(a5), -$1264(a5)
  0016D0  2f2ded9c             move.l   -$1264(a5), -(a7)
  0016D4  a873                 _SetPort                                 ; trap $A873
  0016D6  4ebaffd4             jsr      JT55(pc)
  0016DA  42aeffec             clr.l    -$14(a6)
  0016DE  42aefff0             clr.l    -$10(a6)
  0016E2  42aefff4             clr.l    -$c(a6)
  0016E6  206ded9c             movea.l  -$1264(a5), a0
  0016EA  3028006c             move.w   $6c(a0), d0
  0016EE  4efa01b0             jmp      loc_18A0(pc)

loc_16F2:
  0016F2  4efa01da             jmp      loc_18CE(pc)

loc_16F6:
  0016F6  42a7                 clr.l    -(a7)
  0016F8  2f2ded9c             move.l   -$1264(a5), -(a7)
  0016FC  a917                 _GetWRefCon                              ; trap $A917
  0016FE  201f                 move.l   (a7)+, d0
  001700  3b40f12e             move.w   d0, -$ed2(a5)
  001704  41edf130             lea.l    -$ed0(a5), a0
  001708  302df12e             move.w   -$ed2(a5), d0
  00170C  c1fc019a             muls.w   #$19a, d0
  001710  d1c0                 adda.l   d0, a0
  001712  2d680136fff0         move.l   $136(a0), -$10(a6)
  001718  41edf130             lea.l    -$ed0(a5), a0
  00171C  302df12e             move.w   -$ed2(a5), d0
  001720  c1fc019a             muls.w   #$19a, d0
  001724  d1c0                 adda.l   d0, a0
  001726  2d68013affec         move.l   $13a(a0), -$14(a6)
  00172C  41edf130             lea.l    -$ed0(a5), a0
  001730  302df12e             move.w   -$ed2(a5), d0
  001734  c1fc019a             muls.w   #$19a, d0
  001738  d1c0                 adda.l   d0, a0
  00173A  2d6800a4fff4         move.l   $a4(a0), -$c(a6)
  001740  2f2dee12             move.l   -$11ee(a5), -(a7)
  001744  4267                 clr.w    -(a7)
  001746  a939                 _EnableItem                              ; trap $A939
  001748  41edf130             lea.l    -$ed0(a5), a0
  00174C  302df12e             move.w   -$ed2(a5), d0
  001750  c1fc019a             muls.w   #$19a, d0
  001754  d1c0                 adda.l   d0, a0
  001756  2e28012e             move.l   $12e(a0), d7
  00175A  6706                 beq.b    loc_1762
  00175C  303c0149             move.w   #$149, d0
  001760  6004                 bra.b    loc_1766

loc_1762:
  001762  303c0148             move.w   #$148, d0

loc_1766:
  001766  3d40ffea             move.w   d0, -$16(a6)
  00176A  42a7                 clr.l    -(a7)
  00176C  3f2effea             move.w   -$16(a6), -(a7)
  001770  a9ba                 _GetString                               ; trap $A9BA
  001772  205f                 movea.l  (a7)+, a0
  001774  2d48ffe6             move.l   a0, -$1a(a6)
  001778  206effe6             movea.l  -$1a(a6), a0
  00177C  a029                 _HLock                                   ; trap $A029
  00177E  2f2dee12             move.l   -$11ee(a5), -(a7)
  001782  3f3c0001             move.w   #$1, -(a7)
  001786  206effe6             movea.l  -$1a(a6), a0
  00178A  2f10                 move.l   (a0), -(a7)
  00178C  a947                 _SetMenuItemText                         ; trap $A947
  00178E  206effe6             movea.l  -$1a(a6), a0
  001792  a02a                 _HUnlock                                 ; trap $A02A
  001794  2f2effe6             move.l   -$1a(a6), -(a7)
  001798  a9a3                 _ReleaseResource                         ; trap $A9A3
  00179A  a937                 _DrawMenuBar                             ; trap $A937
  00179C  2f2ded9c             move.l   -$1264(a5), -(a7)
  0017A0  a904                 _DrawGrowIcon                            ; trap $A904
  0017A2  4efa012a             jmp      loc_18CE(pc)

loc_17A6:
  0017A6  41edf79e             lea.l    -$862(a5), a0
  0017AA  302df79c             move.w   -$864(a5), d0
  0017AE  c1fc00d2             muls.w   #$d2, d0
  0017B2  d1c0                 adda.l   d0, a0
  0017B4  2d6800c8fff0         move.l   $c8(a0), -$10(a6)
  0017BA  41edf79e             lea.l    -$862(a5), a0
  0017BE  302df79c             move.w   -$864(a5), d0
  0017C2  c1fc00d2             muls.w   #$d2, d0
  0017C6  d1c0                 adda.l   d0, a0
  0017C8  2d6800ccffec         move.l   $cc(a0), -$14(a6)
  0017CE  41edf79e             lea.l    -$862(a5), a0
  0017D2  302df79c             move.w   -$864(a5), d0
  0017D6  c1fc00d2             muls.w   #$d2, d0
  0017DA  d1c0                 adda.l   d0, a0
  0017DC  2d6800b4fff4         move.l   $b4(a0), -$c(a6)
  0017E2  2f2dee12             move.l   -$11ee(a5), -(a7)
  0017E6  4267                 clr.w    -(a7)
  0017E8  a93a                 _DisableItem                             ; trap $A93A
  0017EA  a937                 _DrawMenuBar                             ; trap $A937
  0017EC  2f2ded9c             move.l   -$1264(a5), -(a7)
  0017F0  a904                 _DrawGrowIcon                            ; trap $A904
  0017F2  4efa00da             jmp      loc_18CE(pc)

loc_17F6:
  0017F6  2d6dee42fff0         move.l   -$11be(a5), -$10(a6)
  0017FC  2d6dee46ffec         move.l   -$11ba(a5), -$14(a6)
  001802  2f2dee12             move.l   -$11ee(a5), -(a7)
  001806  4267                 clr.w    -(a7)
  001808  a93a                 _DisableItem                             ; trap $A93A
  00180A  a937                 _DrawMenuBar                             ; trap $A937
  00180C  2f2ded9c             move.l   -$1264(a5), -(a7)
  001810  a904                 _DrawGrowIcon                            ; trap $A904
  001812  4efa00ba             jmp      loc_18CE(pc)

loc_1816:
  001816  42a7                 clr.l    -(a7)
  001818  2f2ded9c             move.l   -$1264(a5), -(a7)
  00181C  a917                 _GetWRefCon                              ; trap $A917
  00181E  201f                 move.l   (a7)+, d0
  001820  41edf130             lea.l    -$ed0(a5), a0
  001824  223c0000019a         move.l   #$19a, d1
  00182A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00182E  d1c1                 adda.l   d1, a0
  001830  2d680132fff0         move.l   $132(a0), -$10(a6)
  001836  2f2dee12             move.l   -$11ee(a5), -(a7)
  00183A  4267                 clr.w    -(a7)
  00183C  a939                 _EnableItem                              ; trap $A939
  00183E  42a7                 clr.l    -(a7)
  001840  3f3c0149             move.w   #$149, -(a7)
  001844  a9ba                 _GetString                               ; trap $A9BA
  001846  205f                 movea.l  (a7)+, a0
  001848  2d48ffe6             move.l   a0, -$1a(a6)
  00184C  206effe6             movea.l  -$1a(a6), a0
  001850  a029                 _HLock                                   ; trap $A029
  001852  2f2dee12             move.l   -$11ee(a5), -(a7)
  001856  3f3c0001             move.w   #$1, -(a7)
  00185A  206effe6             movea.l  -$1a(a6), a0
  00185E  2f10                 move.l   (a0), -(a7)
  001860  a947                 _SetMenuItemText                         ; trap $A947
  001862  206effe6             movea.l  -$1a(a6), a0
  001866  a02a                 _HUnlock                                 ; trap $A02A
  001868  2f2effe6             move.l   -$1a(a6), -(a7)
  00186C  a9a3                 _ReleaseResource                         ; trap $A9A3
  00186E  a937                 _DrawMenuBar                             ; trap $A937
  001870  4efa005c             jmp      loc_18CE(pc)

loc_1874:
  001874  2d6dfaeeffec         move.l   -$512(a5), -$14(a6)
  00187A  2f2dee12             move.l   -$11ee(a5), -(a7)
  00187E  4267                 clr.w    -(a7)
  001880  a93a                 _DisableItem                             ; trap $A93A
  001882  a937                 _DrawMenuBar                             ; trap $A937
  001884  2f2ded9c             move.l   -$1264(a5), -(a7)
  001888  a904                 _DrawGrowIcon                            ; trap $A904
  00188A  4efa0042             jmp      loc_18CE(pc)

loc_188E:
  00188E  2f2dee12             move.l   -$11ee(a5), -(a7)
  001892  4267                 clr.w    -(a7)
  001894  a93a                 _DisableItem                             ; trap $A93A
  001896  a937                 _DrawMenuBar                             ; trap $A937
  001898  4efa0034             jmp      loc_18CE(pc)
  00189C  4efa0030             jmp      loc_18CE(pc)

loc_18A0:
  0018A0  0640fffe             addi.w   #$fffe, d0
  0018A4  6700fe4c             beq.w    loc_16F2
  0018A8  0440007e             subi.w   #$7e, d0
  0018AC  6700fe48             beq.w    loc_16F6
  0018B0  5340                 subq.w   #$1, d0
  0018B2  6700ff42             beq.w    loc_17F6
  0018B6  5340                 subq.w   #$1, d0
  0018B8  6700ff5c             beq.w    loc_1816
  0018BC  5340                 subq.w   #$1, d0
  0018BE  67b4                 beq.b    loc_1874
  0018C0  5340                 subq.w   #$1, d0
  0018C2  6700fee2             beq.w    loc_17A6
  0018C6  5340                 subq.w   #$1, d0
  0018C8  6700fedc             beq.w    loc_17A6
  0018CC  60c0                 bra.b    loc_188E

loc_18CE:
  0018CE  2e2efff4             move.l   -$c(a6), d7
  0018D2  67000008             beq.w    loc_18DC
  0018D6  2f2efff4             move.l   -$c(a6), -(a7)
  0018DA  a9d8                 _TEActivate                              ; trap $A9D8

loc_18DC:
  0018DC  2e2effec             move.l   -$14(a6), d7
  0018E0  6700000a             beq.w    loc_18EC
  0018E4  2f2effec             move.l   -$14(a6), -(a7)
  0018E8  4267                 clr.w    -(a7)
  0018EA  a95d                 _HiliteControl                           ; trap $A95D

loc_18EC:
  0018EC  2e2efff0             move.l   -$10(a6), d7
  0018F0  6700000a             beq.w    loc_18FC
  0018F4  2f2efff0             move.l   -$10(a6), -(a7)
  0018F8  4267                 clr.w    -(a7)
  0018FA  a95d                 _HiliteControl                           ; trap $A95D

loc_18FC:
  0018FC  4e5e                 unlk     a6
  0018FE  4e75                 rts

JT56:
  001900  4e56ffbc             link.w   a6, #$ffbc
  001904  2d4efffc             move.l   a6, -$4(a6)
  001908  2b6ded7eed9c         move.l   -$1282(a5), -$1264(a5)
  00190E  2f2ded9c             move.l   -$1264(a5), -(a7)
  001912  a873                 _SetPort                                 ; trap $A873
  001914  42aeffec             clr.l    -$14(a6)
  001918  42aefff0             clr.l    -$10(a6)
  00191C  42aefff4             clr.l    -$c(a6)
  001920  206ded9c             movea.l  -$1264(a5), a0
  001924  3028006c             move.w   $6c(a0), d0
  001928  4efa011c             jmp      loc_1A46(pc)

loc_192C:
  00192C  4efa0146             jmp      loc_1A74(pc)

loc_1930:
  001930  42a7                 clr.l    -(a7)
  001932  2f2ded9c             move.l   -$1264(a5), -(a7)
  001936  a917                 _GetWRefCon                              ; trap $A917
  001938  201f                 move.l   (a7)+, d0
  00193A  3b40f12e             move.w   d0, -$ed2(a5)
  00193E  41edf130             lea.l    -$ed0(a5), a0
  001942  302df12e             move.w   -$ed2(a5), d0
  001946  c1fc019a             muls.w   #$19a, d0
  00194A  d1c0                 adda.l   d0, a0
  00194C  2d680136fff0         move.l   $136(a0), -$10(a6)
  001952  41edf130             lea.l    -$ed0(a5), a0
  001956  302df12e             move.w   -$ed2(a5), d0
  00195A  c1fc019a             muls.w   #$19a, d0
  00195E  d1c0                 adda.l   d0, a0
  001960  2d68013affec         move.l   $13a(a0), -$14(a6)
  001966  41edf130             lea.l    -$ed0(a5), a0
  00196A  302df12e             move.w   -$ed2(a5), d0
  00196E  c1fc019a             muls.w   #$19a, d0
  001972  d1c0                 adda.l   d0, a0
  001974  2d6800a4fff4         move.l   $a4(a0), -$c(a6)
  00197A  2f2ded9c             move.l   -$1264(a5), -(a7)
  00197E  a904                 _DrawGrowIcon                            ; trap $A904
  001980  4efa00f2             jmp      loc_1A74(pc)

loc_1984:
  001984  41edf79e             lea.l    -$862(a5), a0
  001988  302df79c             move.w   -$864(a5), d0
  00198C  c1fc00d2             muls.w   #$d2, d0
  001990  d1c0                 adda.l   d0, a0
  001992  2d6800c8fff0         move.l   $c8(a0), -$10(a6)
  001998  41edf79e             lea.l    -$862(a5), a0
  00199C  302df79c             move.w   -$864(a5), d0
  0019A0  c1fc00d2             muls.w   #$d2, d0
  0019A4  d1c0                 adda.l   d0, a0
  0019A6  2d6800ccffec         move.l   $cc(a0), -$14(a6)
  0019AC  41edf79e             lea.l    -$862(a5), a0
  0019B0  302df79c             move.w   -$864(a5), d0
  0019B4  c1fc00d2             muls.w   #$d2, d0
  0019B8  d1c0                 adda.l   d0, a0
  0019BA  2d6800b4fff4         move.l   $b4(a0), -$c(a6)
  0019C0  2f2ded9c             move.l   -$1264(a5), -(a7)
  0019C4  a904                 _DrawGrowIcon                            ; trap $A904
  0019C6  4efa00ac             jmp      loc_1A74(pc)

loc_19CA:
  0019CA  2d6dee42fff0         move.l   -$11be(a5), -$10(a6)
  0019D0  2d6dee46ffec         move.l   -$11ba(a5), -$14(a6)
  0019D6  2f2ded9c             move.l   -$1264(a5), -(a7)
  0019DA  a904                 _DrawGrowIcon                            ; trap $A904
  0019DC  4efa0096             jmp      loc_1A74(pc)

loc_19E0:
  0019E0  2d6dfaeeffec         move.l   -$512(a5), -$14(a6)
  0019E6  2f2ded9c             move.l   -$1264(a5), -(a7)
  0019EA  a904                 _DrawGrowIcon                            ; trap $A904
  0019EC  206ded9c             movea.l  -$1264(a5), a0
  0019F0  2d680010ffe4         move.l   $10(a0), -$1c(a6)
  0019F6  2d680014ffe8         move.l   $14(a0), -$18(a6)
  0019FC  302effe8             move.w   -$18(a6), d0
  001A00  04400010             subi.w   #$10, d0
  001A04  3d40ffe4             move.w   d0, -$1c(a6)
  001A08  046e0010ffea         subi.w   #$10, -$16(a6)
  001A0E  486effe4             pea.l    -$1c(a6)
  001A12  a8a3                 _EraseRect                               ; trap $A8A3
  001A14  486effe4             pea.l    -$1c(a6)
  001A18  a92a                 _ValidRect                               ; trap $A92A
  001A1A  4efa0058             jmp      loc_1A74(pc)

loc_1A1E:
  001A1E  42a7                 clr.l    -(a7)
  001A20  2f2ded9c             move.l   -$1264(a5), -(a7)
  001A24  a917                 _GetWRefCon                              ; trap $A917
  001A26  201f                 move.l   (a7)+, d0
  001A28  41edf130             lea.l    -$ed0(a5), a0
  001A2C  223c0000019a         move.l   #$19a, d1
  001A32  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001A36  d1c1                 adda.l   d1, a0
  001A38  2d680132fff0         move.l   $132(a0), -$10(a6)

loc_1A3E:
  001A3E  4efa0034             jmp      loc_1A74(pc)
  001A42  4efa0030             jmp      loc_1A74(pc)

loc_1A46:
  001A46  0640fffe             addi.w   #$fffe, d0
  001A4A  6700fee0             beq.w    loc_192C
  001A4E  0440007e             subi.w   #$7e, d0
  001A52  6700fedc             beq.w    loc_1930
  001A56  5340                 subq.w   #$1, d0
  001A58  6700ff70             beq.w    loc_19CA
  001A5C  5340                 subq.w   #$1, d0
  001A5E  67be                 beq.b    loc_1A1E
  001A60  5340                 subq.w   #$1, d0
  001A62  6700ff7c             beq.w    loc_19E0
  001A66  5340                 subq.w   #$1, d0
  001A68  6700ff1a             beq.w    loc_1984
  001A6C  5340                 subq.w   #$1, d0
  001A6E  6700ff14             beq.w    loc_1984
  001A72  60ca                 bra.b    loc_1A3E

loc_1A74:
  001A74  2e2efff4             move.l   -$c(a6), d7
  001A78  67000008             beq.w    loc_1A82
  001A7C  2f2efff4             move.l   -$c(a6), -(a7)
  001A80  a9d9                 _TEDeactivate                            ; trap $A9D9

loc_1A82:
  001A82  2e2effec             move.l   -$14(a6), d7
  001A86  6700000c             beq.w    loc_1A94
  001A8A  2f2effec             move.l   -$14(a6), -(a7)
  001A8E  3f3c00ff             move.w   #$ff, -(a7)
  001A92  a95d                 _HiliteControl                           ; trap $A95D

loc_1A94:
  001A94  2e2efff0             move.l   -$10(a6), d7
  001A98  6700000c             beq.w    loc_1AA6
  001A9C  2f2efff0             move.l   -$10(a6), -(a7)
  001AA0  3f3c00ff             move.w   #$ff, -(a7)
  001AA4  a95d                 _HiliteControl                           ; trap $A95D

loc_1AA6:
  001AA6  4e5e                 unlk     a6
  001AA8  4e75                 rts

JT58:
  001AAA  4e56ffc8             link.w   a6, #$ffc8
  001AAE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001AB4  42aefff0             clr.l    -$10(a6)

loc_1AB8:
  001AB8  52aefff4             addq.l   #$1, -$c(a6)
  001ABC  206efff4             movea.l  -$c(a6), a0
  001AC0  1e28ffff             move.b   -$1(a0), d7
  001AC4  67000008             beq.w    loc_1ACE
  001AC8  52aefff0             addq.l   #$1, -$10(a6)
  001ACC  60ea                 bra.b    loc_1AB8

loc_1ACE:
  001ACE  202efff0             move.l   -$10(a6), d0
  001AD2  4e5e                 unlk     a6
  001AD4  4e75                 rts

JT61:
  001AD6  4e56ffcc             link.w   a6, #$ffcc
  001ADA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001AE0  0c2e0061fff7         cmpi.b   #$61, -$9(a6)
  001AE6  6d0e                 blt.b    loc_1AF6
  001AE8  0c2e007afff7         cmpi.b   #$7a, -$9(a6)
  001AEE  6e06                 bgt.b    loc_1AF6
  001AF0  103c0001             move.b   #$1, d0
  001AF4  6002                 bra.b    loc_1AF8

loc_1AF6:
  001AF6  4200                 clr.b    d0

loc_1AF8:
  001AF8  4a00                 tst.b    d0
  001AFA  67000008             beq.w    loc_1B04
  001AFE  042e0020fff7         subi.b   #$20, -$9(a6)

loc_1B04:
  001B04  102efff7             move.b   -$9(a6), d0
  001B08  4e5e                 unlk     a6
  001B0A  4e75                 rts
  001B0C  00c2                 dc.w $00C2
  001B0E  454e                 dc.w $454E
  001B10  00c2                 dc.w $00C2
  001B12  444d                 dc.w $444D
  001B14  00205b00             ori.b    #$0, -(a0)
  001B18  5d20                 subq.b   #$6, -(a0)
  001B1A  00202020             ori.b    #$20, -(a0)
  001B1E  2020                 move.l   -(a0), d0
  001B20  2000                 move.l   d0, d0
  001B22  bc0d                 dc.w $BC0D
  001B24  00c2                 dc.w $00C2
  001B26  414c                 dc.w $414C
  001B28  5800                 addq.b   #$4, d0
  001B2A  c245                 and.w    d5, d1
  001B2C  4c58                 dc.w     $4c58
  001B2E  0000                 ori.b    #$aa, d0
