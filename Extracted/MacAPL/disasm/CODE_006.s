; CODE 6  (1868 bytes; first jump-table entry at A5+$02E8, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT89:
  000000  4e56ffc4             link.w   a6, #$ffc4
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  422dedc0             clr.b    -$1240(a5)
  00000C  42a7                 clr.l    -(a7)
  00000E  a924                 _FrontWindow                             ; trap $A924
  000010  205f                 movea.l  (a7)+, a0
  000012  2d48fff4             move.l   a0, -$c(a6)
  000016  206efff4             movea.l  -$c(a6), a0
  00001A  b1edee36             cmpa.l   -$11ca(a5), a0
  00001E  6600000a             bne.w    loc_002A
  000022  4ead04ba             jsr      $4ba(a5)                        ; -> CODE 13 JT147
  000026  4efa0106             jmp      loc_012E(pc)

loc_002A:
  00002A  206efff4             movea.l  -$c(a6), a0
  00002E  3028006c             move.w   $6c(a0), d0
  000032  48c0                 ext.l    d0
  000034  2d40fff0             move.l   d0, -$10(a6)
  000038  2e2efff0             move.l   -$10(a6), d7
  00003C  6c00000c             bge.w    loc_004A
  000040  3f2efff2             move.w   -$e(a6), -(a7)
  000044  a9b7                 _CloseDeskAcc                            ; trap $A9B7
  000046  4efa00e6             jmp      loc_012E(pc)

loc_004A:
  00004A  202efff0             move.l   -$10(a6), d0
  00004E  4efa00b6             jmp      loc_0106(pc)
  000052  42a7                 clr.l    -(a7)
  000054  2f2efff4             move.l   -$c(a6), -(a7)
  000058  a917                 _GetWRefCon                              ; trap $A917
  00005A  201f                 move.l   (a7)+, d0
  00005C  3b40f12e             move.w   d0, -$ed2(a5)
  000060  302df12e             move.w   -$ed2(a5), d0
  000064  48c0                 ext.l    d0
  000066  4eba00cc             jsr      sub_0134(pc)
  00006A  1e2dedc0             move.b   -$1240(a5), d7
  00006E  67000008             beq.w    loc_0078
  000072  4280                 clr.l    d0

loc_0074:
  000074  4e5e                 unlk     a6
  000076  4e75                 rts

loc_0078:
  000078  4efa00b4             jmp      loc_012E(pc)
  00007C  42a7                 clr.l    -(a7)
  00007E  2f2efff4             move.l   -$c(a6), -(a7)
  000082  a917                 _GetWRefCon                              ; trap $A917
  000084  201f                 move.l   (a7)+, d0
  000086  4eba02e6             jsr      sub_036E(pc)
  00008A  2d40ffec             move.l   d0, -$14(a6)
  00008E  4efa009e             jmp      loc_012E(pc)
  000092  4ead053a             jsr      $53a(a5)                        ; -> CODE 14 JT163
  000096  4efa0096             jmp      loc_012E(pc)
  00009A  4ead094a             jsr      $94a(a5)                        ; -> CODE 24 JT293
  00009E  486d094a             pea.l    $94a(a5)
  0000A2  a9f1                 _UnloadSeg                               ; trap $A9F1
  0000A4  4efa0088             jmp      loc_012E(pc)
  0000A8  2f2dfafe             move.l   -$502(a5), -(a7)
  0000AC  a92d                 _CloseWindow                             ; trap $A92D
  0000AE  42adfafe             clr.l    -$502(a5)
  0000B2  2e2dfb9e             move.l   -$462(a5), d7
  0000B6  670c                 beq.b    loc_00C4
  0000B8  206dfb9e             movea.l  -$462(a5), a0
  0000BC  2050                 movea.l  (a0), a0
  0000BE  082800070004         btst.b   #$7, $4(a0)

loc_00C4:
  0000C4  6700002c             beq.w    loc_00F2
  0000C8  defcfffc             adda.w   #$fffc, a7
  0000CC  2d6dfb9effc0         move.l   -$462(a5), -$40(a6)
  0000D2  42adfb9e             clr.l    -$462(a5)
  0000D6  202effc0             move.l   -$40(a6), d0
  0000DA  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0000DE  2d40ffec             move.l   d0, -$14(a6)
  0000E2  2e2effec             move.l   -$14(a6), d7
  0000E6  67000008             beq.w    loc_00F0
  0000EA  202effec             move.l   -$14(a6), d0
  0000EE  6084                 bra.b    loc_0074

loc_00F0:
  0000F0  584f                 addq.w   #$4, a7

loc_00F2:
  0000F2  4efa003a             jmp      loc_012E(pc)

loc_00F6:
  0000F6  2f2efff4             move.l   -$c(a6), -(a7)
  0000FA  a916                 _HideWindow                              ; trap $A916
  0000FC  4280                 clr.l    d0
  0000FE  6000ff74             bra.w    loc_0074
  000102  4efa002a             jmp      loc_012E(pc)

loc_0106:
  000106  0680ffffff80         addi.l   #$ffffff80, d0
  00010C  0c8000000006         cmpi.l   #$6, d0
  000112  62e2                 bhi.b    loc_00F6
  000114  e348                 lsl.w    #$1, d0
  000116  303b0006             move.w   $11e(pc, d0.w), d0
  00011A  4efb0002             jmp      $11e(pc, d0.w)
  00011E  ff34                 dc.w     $ff34
  000120  ffd8                 dc.w     $ffd8
  000122  ff74                 dc.w     $ff74
  000124  ff7c                 dc.w     $ff7c
  000126  ff5e                 dc.w     $ff5e
  000128  ff5e                 dc.w     $ff5e
  00012A  ff8a                 dc.w     $ff8a
  00012C  60c8                 bra.b    loc_00F6

loc_012E:
  00012E  4280                 clr.l    d0
  000130  6000ff42             bra.w    loc_0074

sub_0134:
  000134  4e56fec4             link.w   a6, #$fec4
  000138  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00013E  41edf130             lea.l    -$ed0(a5), a0
  000142  202efff4             move.l   -$c(a6), d0
  000146  223c0000019a         move.l   #$19a, d1
  00014C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000150  d1c1                 adda.l   d1, a0
  000152  2e280004             move.l   $4(a0), d7
  000156  66000008             bne.w    loc_0160
  00015A  4280                 clr.l    d0

loc_015C:
  00015C  4e5e                 unlk     a6
  00015E  4e75                 rts

loc_0160:
  000160  41edf130             lea.l    -$ed0(a5), a0
  000164  202efff4             move.l   -$c(a6), d0
  000168  223c0000019a         move.l   #$19a, d1
  00016E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000172  d1c1                 adda.l   d1, a0
  000174  2e28012a             move.l   $12a(a0), d7
  000178  6d000022             blt.w    loc_019C
  00017C  41edf130             lea.l    -$ed0(a5), a0
  000180  202efff4             move.l   -$c(a6), d0
  000184  223c0000019a         move.l   #$19a, d1
  00018A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00018E  d1c1                 adda.l   d1, a0
  000190  2028012a             move.l   $12a(a0), d0
  000194  4eba01d8             jsr      sub_036E(pc)
  000198  2d40fef0             move.l   d0, -$110(a6)

loc_019C:
  00019C  41edf130             lea.l    -$ed0(a5), a0
  0001A0  202efff4             move.l   -$c(a6), d0
  0001A4  223c0000019a         move.l   #$19a, d1
  0001AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001AE  d1c1                 adda.l   d1, a0
  0001B0  2e28012e             move.l   $12e(a0), d7
  0001B4  67000006             beq.w    loc_01BC
  0001B8  4ead053a             jsr      $53a(a5)                        ; -> CODE 14 JT163

loc_01BC:
  0001BC  3e2ded7a             move.w   -$1286(a5), d7
  0001C0  6622                 bne.b    loc_01E4
  0001C2  41edf130             lea.l    -$ed0(a5), a0
  0001C6  202efff4             move.l   -$c(a6), d0
  0001CA  223c0000019a         move.l   #$19a, d1
  0001D0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001D4  d1c1                 adda.l   d1, a0
  0001D6  082800060198         btst.b   #$6, $198(a0)
  0001DC  6706                 beq.b    loc_01E4
  0001DE  103c0001             move.b   #$1, d0
  0001E2  6002                 bra.b    loc_01E6

loc_01E4:
  0001E4  4200                 clr.b    d0

loc_01E6:
  0001E6  4a00                 tst.b    d0
  0001E8  67000076             beq.w    loc_0260
  0001EC  41edf130             lea.l    -$ed0(a5), a0
  0001F0  202efff4             move.l   -$c(a6), d0
  0001F4  223c0000019a         move.l   #$19a, d1
  0001FA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001FE  d1c1                 adda.l   d1, a0
  000200  2f280004             move.l   $4(a0), -(a7)
  000204  486efef4             pea.l    -$10c(a6)
  000208  a919                 _GetWTitle                               ; trap $A919
  00020A  486efef4             pea.l    -$10c(a6)
  00020E  487a053a             pea.l    $74a(pc)
  000212  487a0536             pea.l    $74a(pc)
  000216  487a0532             pea.l    $74a(pc)
  00021A  a98b                 _ParamText                               ; trap $A98B
  00021C  a850                 _InitCursor                              ; trap $A850
  00021E  4267                 clr.w    -(a7)
  000220  3f3c0146             move.w   #$146, -(a7)
  000224  42a7                 clr.l    -(a7)
  000226  a985                 _Alert                                   ; trap $A985
  000228  301f                 move.w   (a7)+, d0
  00022A  4efa0028             jmp      loc_0254(pc)

loc_022E:
  00022E  4ead0a92             jsr      $a92(a5)                        ; -> CODE 47 JT334
  000232  1e2dedc0             move.b   -$1240(a5), d7
  000236  67000008             beq.w    loc_0240
  00023A  4280                 clr.l    d0
  00023C  6000ff1e             bra.w    loc_015C

loc_0240:
  000240  4efa001e             jmp      loc_0260(pc)

loc_0244:
  000244  1b7cffffedc0         move.b   #$ff, -$1240(a5)
  00024A  4280                 clr.l    d0
  00024C  6000ff0e             bra.w    loc_015C
  000250  4efa000e             jmp      loc_0260(pc)

loc_0254:
  000254  0c400001             cmpi.w   #$1, d0
  000258  67d4                 beq.b    loc_022E
  00025A  0c400003             cmpi.w   #$3, d0
  00025E  67e4                 beq.b    loc_0244

loc_0260:
  000260  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  000264  41edf130             lea.l    -$ed0(a5), a0
  000268  202efff4             move.l   -$c(a6), d0
  00026C  223c0000019a         move.l   #$19a, d1
  000272  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000276  d1c1                 adda.l   d1, a0
  000278  2010                 move.l   (a0), d0
  00027A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00027E  2d40fef0             move.l   d0, -$110(a6)
  000282  2e2efef0             move.l   -$110(a6), d7
  000286  6700000a             beq.w    loc_0292
  00028A  202efef0             move.l   -$110(a6), d0
  00028E  6000fecc             bra.w    loc_015C

loc_0292:
  000292  41edf130             lea.l    -$ed0(a5), a0
  000296  202efff4             move.l   -$c(a6), d0
  00029A  223c0000019a         move.l   #$19a, d1
  0002A0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002A4  d1c1                 adda.l   d1, a0
  0002A6  2f2800a4             move.l   $a4(a0), -(a7)
  0002AA  a9cd                 _TEDispose                               ; trap $A9CD
  0002AC  41edf130             lea.l    -$ed0(a5), a0
  0002B0  202efff4             move.l   -$c(a6), d0
  0002B4  223c0000019a         move.l   #$19a, d1
  0002BA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002BE  d1c1                 adda.l   d1, a0
  0002C0  2f280136             move.l   $136(a0), -(a7)
  0002C4  a955                 _DisposeControl                          ; trap $A955
  0002C6  41edf130             lea.l    -$ed0(a5), a0
  0002CA  202efff4             move.l   -$c(a6), d0
  0002CE  223c0000019a         move.l   #$19a, d1
  0002D4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002D8  d1c1                 adda.l   d1, a0
  0002DA  2f28013a             move.l   $13a(a0), -(a7)
  0002DE  a955                 _DisposeControl                          ; trap $A955
  0002E0  41edf130             lea.l    -$ed0(a5), a0
  0002E4  202efff4             move.l   -$c(a6), d0
  0002E8  223c0000019a         move.l   #$19a, d1
  0002EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002F2  d1c1                 adda.l   d1, a0
  0002F4  2f280004             move.l   $4(a0), -(a7)
  0002F8  a92d                 _CloseWindow                             ; trap $A92D
  0002FA  41edf130             lea.l    -$ed0(a5), a0
  0002FE  202efff4             move.l   -$c(a6), d0
  000302  223c0000019a         move.l   #$19a, d1
  000308  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00030C  d1c1                 adda.l   d1, a0
  00030E  206800b8             movea.l  $b8(a0), a0
  000312  a023                 _DisposeHandle                           ; trap $A023
  000314  41edf130             lea.l    -$ed0(a5), a0
  000318  202efff4             move.l   -$c(a6), d0
  00031C  223c0000019a         move.l   #$19a, d1
  000322  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000326  d1c1                 adda.l   d1, a0
  000328  42a800b8             clr.l    $b8(a0)
  00032C  41edf130             lea.l    -$ed0(a5), a0
  000330  202efff4             move.l   -$c(a6), d0
  000334  223c0000019a         move.l   #$19a, d1
  00033A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00033E  d1c1                 adda.l   d1, a0
  000340  42a80004             clr.l    $4(a0)
  000344  41edf130             lea.l    -$ed0(a5), a0
  000348  202efff4             move.l   -$c(a6), d0
  00034C  223c0000019a         move.l   #$19a, d1
  000352  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000356  d1c1                 adda.l   d1, a0
  000358  4290                 clr.l    (a0)
  00035A  53adf798             subq.l   #$1, -$868(a5)
  00035E  2f2dee12             move.l   -$11ee(a5), -(a7)
  000362  4267                 clr.w    -(a7)
  000364  a93a                 _DisableItem                             ; trap $A93A
  000366  a937                 _DrawMenuBar                             ; trap $A937
  000368  4280                 clr.l    d0
  00036A  6000fdf0             bra.w    loc_015C

sub_036E:
  00036E  4e56ffa8             link.w   a6, #$ffa8
  000372  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000378  41edf79e             lea.l    -$862(a5), a0
  00037C  202efff4             move.l   -$c(a6), d0
  000380  223c000000d2         move.l   #$d2, d1
  000386  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00038A  d1c1                 adda.l   d1, a0
  00038C  206800b4             movea.l  $b4(a0), a0
  000390  a029                 _HLock                                   ; trap $A029
  000392  41edf79e             lea.l    -$862(a5), a0
  000396  202efff4             move.l   -$c(a6), d0
  00039A  223c000000d2         move.l   #$d2, d1
  0003A0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003A4  d1c1                 adda.l   d1, a0
  0003A6  206800b4             movea.l  $b4(a0), a0
  0003AA  2d50ffd4             move.l   (a0), -$2c(a6)
  0003AE  41edf79e             lea.l    -$862(a5), a0
  0003B2  202efff4             move.l   -$c(a6), d0
  0003B6  223c000000d2         move.l   #$d2, d1
  0003BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003C0  d1c1                 adda.l   d1, a0
  0003C2  2d6800c4ffec         move.l   $c4(a0), -$14(a6)
  0003C8  486effd8             pea.l    -$28(a6)
  0003CC  201f                 move.l   (a7)+, d0
  0003CE  4281                 clr.l    d1
  0003D0  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  0003D4  2d40ffe8             move.l   d0, -$18(a6)
  0003D8  2e2effe8             move.l   -$18(a6), d7
  0003DC  6700000a             beq.w    loc_03E8
  0003E0  202effe8             move.l   -$18(a6), d0

loc_03E4:
  0003E4  4e5e                 unlk     a6
  0003E6  4e75                 rts

loc_03E8:
  0003E8  0c6effe9ffdc         cmpi.w   #$ffe9, -$24(a6)
  0003EE  6706                 beq.b    loc_03F6
  0003F0  0c6effeaffdc         cmpi.w   #$ffea, -$24(a6)

loc_03F6:
  0003F6  57c0                 seq.b    d0
  0003F8  4400                 neg.b    d0
  0003FA  4880                 ext.w    d0
  0003FC  4a40                 tst.w    d0
  0003FE  66000020             bne.w    loc_0420
  000402  41edf79e             lea.l    -$862(a5), a0
  000406  202efff4             move.l   -$c(a6), d0
  00040A  223c000000d2         move.l   #$d2, d1
  000410  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000414  d1c1                 adda.l   d1, a0
  000416  206800b4             movea.l  $b4(a0), a0
  00041A  a02a                 _HUnlock                                 ; trap $A02A
  00041C  7011                 moveq    #$11, d0
  00041E  60c4                 bra.b    loc_03E4

loc_0420:
  000420  0c6effe9ffdc         cmpi.w   #$ffe9, -$24(a6)
  000426  660000aa             bne.w    loc_04D2
  00042A  2d6effd8ffd0         move.l   -$28(a6), -$30(a6)
  000430  206effd4             movea.l  -$2c(a6), a0
  000434  3228003c             move.w   $3c(a0), d1
  000438  48c1                 ext.l    d1
  00043A  202effd0             move.l   -$30(a6), d0
  00043E  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000442  2d40ffe8             move.l   d0, -$18(a6)
  000446  2e2effe8             move.l   -$18(a6), d7
  00044A  67000024             beq.w    loc_0470
  00044E  41edf79e             lea.l    -$862(a5), a0
  000452  202efff4             move.l   -$c(a6), d0
  000456  223c000000d2         move.l   #$d2, d1
  00045C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000460  d1c1                 adda.l   d1, a0
  000462  206800b4             movea.l  $b4(a0), a0
  000466  a02a                 _HUnlock                                 ; trap $A02A
  000468  202effe8             move.l   -$18(a6), d0
  00046C  6000ff76             bra.w    loc_03E4

loc_0470:
  000470  206effd4             movea.l  -$2c(a6), a0
  000474  2068003e             movea.l  $3e(a0), a0
  000478  2050                 movea.l  (a0), a0
  00047A  226effd0             movea.l  -$30(a6), a1
  00047E  2251                 movea.l  (a1), a1
  000480  246effd0             movea.l  -$30(a6), a2
  000484  2452                 movea.l  (a2), a2
  000486  102a000d             move.b   $d(a2), d0
  00048A  e508                 lsl.b    #$2, d0
  00048C  024000ff             andi.w   #$ff, d0
  000490  02800000ffff         andi.l   #$ffff, d0
  000496  d3c0                 adda.l   d0, a1
  000498  d3fc00000010         adda.l   #$10, a1
  00049E  246effd4             movea.l  -$2c(a6), a2
  0004A2  302a003c             move.w   $3c(a2), d0
  0004A6  48c0                 ext.l    d0
  0004A8  a02e                 _BlockMove                               ; trap $A02E
  0004AA  206effd4             movea.l  -$2c(a6), a0
  0004AE  226effd0             movea.l  -$30(a6), a1
  0004B2  2251                 movea.l  (a1), a1
  0004B4  3028003c             move.w   $3c(a0), d0
  0004B8  02800000ffff         andi.l   #$ffff, d0
  0004BE  23400010             move.l   d0, $10(a1)
  0004C2  202effd0             move.l   -$30(a6), d0
  0004C6  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0004CA  2d40ffe8             move.l   d0, -$18(a6)
  0004CE  4efa01de             jmp      loc_06AE(pc)

loc_04D2:
  0004D2  206effd4             movea.l  -$2c(a6), a0
  0004D6  3828003c             move.w   $3c(a0), d4
  0004DA  48c4                 ext.l    d4
  0004DC  486effd0             pea.l    -$30(a6)
  0004E0  201f                 move.l   (a7)+, d0
  0004E2  4281                 clr.l    d1
  0004E4  7401                 moveq    #$1, d2
  0004E6  7601                 moveq    #$1, d3
  0004E8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0004EC  2d40ffe8             move.l   d0, -$18(a6)
  0004F0  2e2effe8             move.l   -$18(a6), d7
  0004F4  67000024             beq.w    loc_051A
  0004F8  41edf79e             lea.l    -$862(a5), a0
  0004FC  202efff4             move.l   -$c(a6), d0
  000500  223c000000d2         move.l   #$d2, d1
  000506  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00050A  d1c1                 adda.l   d1, a0
  00050C  206800b4             movea.l  $b4(a0), a0
  000510  a02a                 _HUnlock                                 ; trap $A02A
  000512  202effe8             move.l   -$18(a6), d0
  000516  6000fecc             bra.w    loc_03E4

loc_051A:
  00051A  206effd4             movea.l  -$2c(a6), a0
  00051E  2068003e             movea.l  $3e(a0), a0
  000522  2050                 movea.l  (a0), a0
  000524  226effd0             movea.l  -$30(a6), a1
  000528  2251                 movea.l  (a1), a1
  00052A  246effd0             movea.l  -$30(a6), a2
  00052E  2452                 movea.l  (a2), a2
  000530  102a000d             move.b   $d(a2), d0
  000534  e508                 lsl.b    #$2, d0
  000536  024000ff             andi.w   #$ff, d0
  00053A  02800000ffff         andi.l   #$ffff, d0
  000540  d3c0                 adda.l   d0, a1
  000542  d3fc00000010         adda.l   #$10, a1
  000548  246effd4             movea.l  -$2c(a6), a2
  00054C  302a003c             move.w   $3c(a2), d0
  000550  48c0                 ext.l    d0
  000552  a02e                 _BlockMove                               ; trap $A02E
  000554  206effd4             movea.l  -$2c(a6), a0
  000558  226effd0             movea.l  -$30(a6), a1
  00055C  2251                 movea.l  (a1), a1
  00055E  3028003c             move.w   $3c(a0), d0
  000562  02800000ffff         andi.l   #$ffff, d0
  000568  23400010             move.l   d0, $10(a1)
  00056C  202effd0             move.l   -$30(a6), d0
  000570  486effd8             pea.l    -$28(a6)
  000574  221f                 move.l   (a7)+, d1
  000576  486effe4             pea.l    -$1c(a6)
  00057A  241f                 move.l   (a7)+, d2
  00057C  4283                 clr.l    d3
  00057E  4ead0762             jsr      $762(a5)                        ; -> CODE 22 JT232
  000582  2d40ffe8             move.l   d0, -$18(a6)
  000586  2e2effe8             move.l   -$18(a6), d7
  00058A  670000da             beq.w    loc_0666
  00058E  defcfe00             adda.w   #$fe00, a7
  000592  206effd4             movea.l  -$2c(a6), a0
  000596  202effe4             move.l   -$1c(a6), d0
  00059A  e388                 lsl.l    #$1, d0
  00059C  d1c0                 adda.l   d0, a0
  00059E  30280060             move.w   $60(a0), d0
  0005A2  48c0                 ext.l    d0
  0005A4  2f00                 move.l   d0, -(a7)
  0005A6  206effd4             movea.l  -$2c(a6), a0
  0005AA  202effe4             move.l   -$1c(a6), d0
  0005AE  5280                 addq.l   #$1, d0
  0005B0  e388                 lsl.l    #$1, d0
  0005B2  d1c0                 adda.l   d0, a0
  0005B4  30280060             move.w   $60(a0), d0
  0005B8  48c0                 ext.l    d0
  0005BA  2f00                 move.l   d0, -(a7)
  0005BC  41edf79e             lea.l    -$862(a5), a0
  0005C0  202efff4             move.l   -$c(a6), d0
  0005C4  223c000000d2         move.l   #$d2, d1
  0005CA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005CE  d1c1                 adda.l   d1, a0
  0005D0  2f2800b4             move.l   $b4(a0), -(a7)
  0005D4  a9d1                 _TESetSelect                             ; trap $A9D1
  0005D6  41edf79e             lea.l    -$862(a5), a0
  0005DA  202efff4             move.l   -$c(a6), d0
  0005DE  223c000000d2         move.l   #$d2, d1
  0005E4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005E8  d1c1                 adda.l   d1, a0
  0005EA  206800b4             movea.l  $b4(a0), a0
  0005EE  a02a                 _HUnlock                                 ; trap $A02A
  0005F0  202effd0             move.l   -$30(a6), d0
  0005F4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0005F8  2e2effe8             move.l   -$18(a6), d7
  0005FC  6d0a                 blt.b    loc_0608
  0005FE  0cae00000024ffe8     cmpi.l   #$24, -$18(a6)
  000606  6f06                 ble.b    loc_060E

loc_0608:
  000608  103c0001             move.b   #$1, d0
  00060C  6002                 bra.b    loc_0610

loc_060E:
  00060E  4200                 clr.b    d0

loc_0610:
  000610  4a00                 tst.b    d0
  000612  6700000a             beq.w    loc_061E
  000616  2d7c00000001ffe8     move.l   #$1, -$18(a6)

loc_061E:
  00061E  486efea8             pea.l    -$158(a6)
  000622  201f                 move.l   (a7)+, d0
  000624  223c00000153         move.l   #$153, d1
  00062A  242effe8             move.l   -$18(a6), d2
  00062E  4ead0392             jsr      $392(a5)                        ; -> CODE 9 JT110
  000632  202effe4             move.l   -$1c(a6), d0
  000636  486efda8             pea.l    -$258(a6)
  00063A  221f                 move.l   (a7)+, d1
  00063C  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  000640  486efea8             pea.l    -$158(a6)
  000644  486efda8             pea.l    -$258(a6)
  000648  487a0100             pea.l    $74a(pc)
  00064C  487a00fc             pea.l    $74a(pc)
  000650  a98b                 _ParamText                               ; trap $A98B
  000652  4267                 clr.w    -(a7)
  000654  3f3c015d             move.w   #$15d, -(a7)
  000658  42a7                 clr.l    -(a7)
  00065A  a985                 _Alert                                   ; trap $A985
  00065C  301f                 move.w   (a7)+, d0
  00065E  202effe8             move.l   -$18(a6), d0
  000662  6000fd80             bra.w    loc_03E4

loc_0666:
  000666  202effd0             move.l   -$30(a6), d0
  00066A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00066E  2d40ffe8             move.l   d0, -$18(a6)
  000672  2e2effe8             move.l   -$18(a6), d7
  000676  67000024             beq.w    loc_069C
  00067A  41edf79e             lea.l    -$862(a5), a0
  00067E  202efff4             move.l   -$c(a6), d0
  000682  223c000000d2         move.l   #$d2, d1
  000688  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00068C  d1c1                 adda.l   d1, a0
  00068E  206800b4             movea.l  $b4(a0), a0
  000692  a02a                 _HUnlock                                 ; trap $A02A
  000694  202effe8             move.l   -$18(a6), d0
  000698  6000fd4a             bra.w    loc_03E4

loc_069C:
  00069C  4280                 clr.l    d0
  00069E  222effd8             move.l   -$28(a6), d1
  0006A2  4282                 clr.l    d2
  0006A4  4283                 clr.l    d3
  0006A6  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0006AA  2d40ffe8             move.l   d0, -$18(a6)

loc_06AE:
  0006AE  1d7cffffffe3         move.b   #$ff, -$1d(a6)
  0006B4  486effd8             pea.l    -$28(a6)
  0006B8  201f                 move.l   (a7)+, d0
  0006BA  4281                 clr.l    d1
  0006BC  4ead027a             jsr      $27a(a5)                        ; -> CODE 5 JT75
  0006C0  2d40ffe8             move.l   d0, -$18(a6)
  0006C4  41edf79e             lea.l    -$862(a5), a0
  0006C8  202efff4             move.l   -$c(a6), d0
  0006CC  223c000000d2         move.l   #$d2, d1
  0006D2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006D6  d1c1                 adda.l   d1, a0
  0006D8  2f280014             move.l   $14(a0), -(a7)
  0006DC  a92d                 _CloseWindow                             ; trap $A92D
  0006DE  41edf79e             lea.l    -$862(a5), a0
  0006E2  202efff4             move.l   -$c(a6), d0
  0006E6  223c000000d2         move.l   #$d2, d1
  0006EC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006F0  d1c1                 adda.l   d1, a0
  0006F2  206800b4             movea.l  $b4(a0), a0
  0006F6  a02a                 _HUnlock                                 ; trap $A02A
  0006F8  41edf79e             lea.l    -$862(a5), a0
  0006FC  202efff4             move.l   -$c(a6), d0
  000700  223c000000d2         move.l   #$d2, d1
  000706  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00070A  d1c1                 adda.l   d1, a0
  00070C  2f2800b4             move.l   $b4(a0), -(a7)
  000710  a9cd                 _TEDispose                               ; trap $A9CD
  000712  41edf79e             lea.l    -$862(a5), a0
  000716  202efff4             move.l   -$c(a6), d0
  00071A  223c000000d2         move.l   #$d2, d1
  000720  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000724  d1c1                 adda.l   d1, a0
  000726  4290                 clr.l    (a0)
  000728  41edf130             lea.l    -$ed0(a5), a0
  00072C  202effec             move.l   -$14(a6), d0
  000730  223c0000019a         move.l   #$19a, d1
  000736  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00073A  d1c1                 adda.l   d1, a0
  00073C  217cffffffff012a     move.l   #$ffffffff, $12a(a0)
  000744  4280                 clr.l    d0
  000746  6000fc9c             bra.w    loc_03E4
  00074A  0000                 ori.b    #$aa, d0
