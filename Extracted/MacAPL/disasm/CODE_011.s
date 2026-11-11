; CODE 11  (1274 bytes; first jump-table entry at A5+$0438, 5 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT131:
  000000  4e56ff74             link.w   a6, #$ff74
  000004  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00000A  202efff0             move.l   -$10(a6), d0
  00000E  7201                 moveq    #$1, d1
  000010  242efff4             move.l   -$c(a6), d2
  000014  4ead03ba             jsr      $3ba(a5)                        ; -> CODE 9 JT115
  000018  206efff4             movea.l  -$c(a6), a0
  00001C  226efff4             movea.l  -$c(a6), a1
  000020  1011                 move.b   (a1), d0
  000022  024000ff             andi.w   #$ff, d0
  000026  02800000ffff         andi.l   #$ffff, d0
  00002C  d1c0                 adda.l   d0, a0
  00002E  5288                 addq.l   #$1, a0
  000030  2d48ff9c             move.l   a0, -$64(a6)
  000034  52aeff9c             addq.l   #$1, -$64(a6)
  000038  206eff9c             movea.l  -$64(a6), a0
  00003C  117c0020ffff         move.b   #$20, -$1(a0)
  000042  206efff4             movea.l  -$c(a6), a0
  000046  5210                 addq.b   #$1, (a0)
  000048  202efff0             move.l   -$10(a6), d0
  00004C  4281                 clr.l    d1
  00004E  486effa0             pea.l    -$60(a6)
  000052  241f                 move.l   (a7)+, d2
  000054  4ead042a             jsr      $42a(a5)                        ; -> CODE 9 JT129
  000058  41eeffa1             lea.l    -$5f(a6), a0
  00005C  226eff9c             movea.l  -$64(a6), a1
  000060  102effa0             move.b   -$60(a6), d0
  000064  4880                 ext.w    d0
  000066  48c0                 ext.l    d0
  000068  a02e                 _BlockMove                               ; trap $A02E
  00006A  206efff4             movea.l  -$c(a6), a0
  00006E  102effa0             move.b   -$60(a6), d0
  000072  d110                 add.b    d0, (a0)
  000074  4280                 clr.l    d0
  000076  4e5e                 unlk     a6
  000078  4e75                 rts

JT135:
  00007A  4e56ffc8             link.w   a6, #$ffc8
  00007E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000084  42aefff0             clr.l    -$10(a6)
  000088  4280                 clr.l    d0
  00008A  486efff0             pea.l    -$10(a6)
  00008E  221f                 move.l   (a7)+, d1
  000090  242efff4             move.l   -$c(a6), d2
  000094  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  000098  4a40                 tst.w    d0
  00009A  67000008             beq.w    loc_00A4
  00009E  70ff                 moveq    #$ff, d0

loc_00A0:
  0000A0  4e5e                 unlk     a6
  0000A2  4e75                 rts

loc_00A4:
  0000A4  70ff                 moveq    #$ff, d0
  0000A6  486efff0             pea.l    -$10(a6)
  0000AA  221f                 move.l   (a7)+, d1
  0000AC  242efff4             move.l   -$c(a6), d2
  0000B0  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  0000B4  4a40                 tst.w    d0
  0000B6  67000006             beq.w    loc_00BE
  0000BA  70ff                 moveq    #$ff, d0
  0000BC  60e2                 bra.b    loc_00A0

loc_00BE:
  0000BE  4280                 clr.l    d0
  0000C0  60de                 bra.b    loc_00A0

JT133:
  0000C2  4e56ffd0             link.w   a6, #$ffd0
  0000C6  2d4efffc             move.l   a6, -$4(a6)
  0000CA  a850                 _InitCursor                              ; trap $A850
  0000CC  4ead04a2             jsr      $4a2(a5)                        ; -> CODE 12 JT144
  0000D0  3e380944             move.w   $944.w, d7
  0000D4  67000012             beq.w    loc_00E8
  0000D8  4267                 clr.w    -(a7)
  0000DA  3f3c015c             move.w   #$15c, -(a7)
  0000DE  42a7                 clr.l    -(a7)
  0000E0  a985                 _Alert                                   ; trap $A985
  0000E2  301f                 move.w   (a7)+, d0
  0000E4  4efa000a             jmp      loc_00F0(pc)

loc_00E8:
  0000E8  202dedd2             move.l   -$122e(a5), d0
  0000EC  4ead03c2             jsr      $3c2(a5)                        ; -> CODE 9 JT116

loc_00F0:
  0000F0  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0000F4  30380944             move.w   $944.w, d0
  0000F8  48c0                 ext.l    d0
  0000FA  4e5e                 unlk     a6
  0000FC  4e75                 rts

JT134:
  0000FE  4e56fe64             link.w   a6, #$fe64
  000102  2d4efffc             move.l   a6, -$4(a6)
  000106  42a7                 clr.l    -(a7)
  000108  3f3c0156             move.w   #$156, -(a7)
  00010C  42a7                 clr.l    -(a7)
  00010E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000114  a97c                 _GetNewDialog                            ; trap $A97C
  000116  205f                 movea.l  (a7)+, a0
  000118  2d48fff4             move.l   a0, -$c(a6)
  00011C  2f2efff4             move.l   -$c(a6), -(a7)
  000120  3f3c0003             move.w   #$3, -(a7)
  000124  486efff0             pea.l    -$10(a6)
  000128  486efeba             pea.l    -$146(a6)
  00012C  486efede             pea.l    -$122(a6)
  000130  a98d                 _GetDialogItem                           ; trap $A98D
  000132  2f2efff4             move.l   -$c(a6), -(a7)
  000136  3f3c0004             move.w   #$4, -(a7)
  00013A  486efff0             pea.l    -$10(a6)
  00013E  486efeb6             pea.l    -$14a(a6)
  000142  486efede             pea.l    -$122(a6)
  000146  a98d                 _GetDialogItem                           ; trap $A98D
  000148  2f2efff4             move.l   -$c(a6), -(a7)
  00014C  3f3c0005             move.w   #$5, -(a7)
  000150  486efff0             pea.l    -$10(a6)
  000154  486efec6             pea.l    -$13a(a6)
  000158  486efede             pea.l    -$122(a6)
  00015C  a98d                 _GetDialogItem                           ; trap $A98D
  00015E  2f2efff4             move.l   -$c(a6), -(a7)
  000162  3f3c0006             move.w   #$6, -(a7)
  000166  486efff0             pea.l    -$10(a6)
  00016A  486efec2             pea.l    -$13e(a6)
  00016E  486efede             pea.l    -$122(a6)
  000172  a98d                 _GetDialogItem                           ; trap $A98D
  000174  2f2efff4             move.l   -$c(a6), -(a7)
  000178  3f3c0007             move.w   #$7, -(a7)
  00017C  486efff0             pea.l    -$10(a6)
  000180  486efebe             pea.l    -$142(a6)
  000184  486efede             pea.l    -$122(a6)
  000188  a98d                 _GetDialogItem                           ; trap $A98D
  00018A  2f2efff4             move.l   -$c(a6), -(a7)
  00018E  3f3c0008             move.w   #$8, -(a7)
  000192  486efff0             pea.l    -$10(a6)
  000196  486efeaa             pea.l    -$156(a6)
  00019A  486efede             pea.l    -$122(a6)
  00019E  a98d                 _GetDialogItem                           ; trap $A98D
  0001A0  2f2efff4             move.l   -$c(a6), -(a7)
  0001A4  3f3c0009             move.w   #$9, -(a7)
  0001A8  486efff0             pea.l    -$10(a6)
  0001AC  486efeb2             pea.l    -$14e(a6)
  0001B0  486efede             pea.l    -$122(a6)
  0001B4  a98d                 _GetDialogItem                           ; trap $A98D
  0001B6  3d6dedecfe8c         move.w   -$1214(a5), -$174(a6)
  0001BC  2f2efec6             move.l   -$13a(a6), -(a7)
  0001C0  082e0007fe8c         btst.b   #$7, -$174(a6)
  0001C6  56c0                 sne.b    d0
  0001C8  4400                 neg.b    d0
  0001CA  4880                 ext.w    d0
  0001CC  3f00                 move.w   d0, -(a7)
  0001CE  a963                 _SetControlValue                         ; trap $A963
  0001D0  2f2efec2             move.l   -$13e(a6), -(a7)
  0001D4  082e0004fe8c         btst.b   #$4, -$174(a6)
  0001DA  56c0                 sne.b    d0
  0001DC  4400                 neg.b    d0
  0001DE  4880                 ext.w    d0
  0001E0  3f00                 move.w   d0, -(a7)
  0001E2  a963                 _SetControlValue                         ; trap $A963
  0001E4  2f2efeba             move.l   -$146(a6), -(a7)
  0001E8  082e0005fe8c         btst.b   #$5, -$174(a6)
  0001EE  56c0                 sne.b    d0
  0001F0  4400                 neg.b    d0
  0001F2  4880                 ext.w    d0
  0001F4  3f00                 move.w   d0, -(a7)
  0001F6  a963                 _SetControlValue                         ; trap $A963
  0001F8  2f2efeb6             move.l   -$14a(a6), -(a7)
  0001FC  082e0006fe8c         btst.b   #$6, -$174(a6)
  000202  56c0                 sne.b    d0
  000204  4400                 neg.b    d0
  000206  4880                 ext.w    d0
  000208  3f00                 move.w   d0, -(a7)
  00020A  a963                 _SetControlValue                         ; trap $A963
  00020C  2f2efebe             move.l   -$142(a6), -(a7)
  000210  082e0003fe8c         btst.b   #$3, -$174(a6)
  000216  56c0                 sne.b    d0
  000218  4400                 neg.b    d0
  00021A  4880                 ext.w    d0
  00021C  3f00                 move.w   d0, -(a7)
  00021E  a963                 _SetControlValue                         ; trap $A963
  000220  2f2efeaa             move.l   -$156(a6), -(a7)
  000224  082e0002fe8c         btst.b   #$2, -$174(a6)
  00022A  56c0                 sne.b    d0
  00022C  4400                 neg.b    d0
  00022E  4880                 ext.w    d0
  000230  3f00                 move.w   d0, -(a7)
  000232  a963                 _SetControlValue                         ; trap $A963
  000234  206dede8             movea.l  -$1218(a5), a0
  000238  a029                 _HLock                                   ; trap $A029
  00023A  2f2efeb2             move.l   -$14e(a6), -(a7)
  00023E  206dede8             movea.l  -$1218(a5), a0
  000242  2f10                 move.l   (a0), -(a7)
  000244  a98f                 _SetDialogItemText                       ; trap $A98F
  000246  206dede8             movea.l  -$1218(a5), a0
  00024A  a02a                 _HUnlock                                 ; trap $A02A
  00024C  2f2efff4             move.l   -$c(a6), -(a7)
  000250  3f3c0009             move.w   #$9, -(a7)
  000254  4267                 clr.w    -(a7)
  000256  3f3c270f             move.w   #$270f, -(a7)
  00025A  a97e                 _SelectDialogItemText                    ; trap $A97E
  00025C  a850                 _InitCursor                              ; trap $A850

loc_025E:
  00025E  42a7                 clr.l    -(a7)
  000260  486efff2             pea.l    -$e(a6)
  000264  a991                 _ModalDialog                             ; trap $A991
  000266  302efff2             move.w   -$e(a6), d0
  00026A  4efa016a             jmp      loc_03D6(pc)
  00026E  4efa018c             jmp      loc_03FC(pc)
  000272  2f2efff4             move.l   -$c(a6), -(a7)
  000276  a983                 _DisposeDialog                           ; trap $A983
  000278  4280                 clr.l    d0

loc_027A:
  00027A  4e5e                 unlk     a6
  00027C  4e75                 rts
  00027E  082e0003fe8c         btst.b   #$3, -$174(a6)
  000284  6704                 beq.b    loc_028A
  000286  4200                 clr.b    d0
  000288  6004                 bra.b    loc_028E

loc_028A:
  00028A  103c0001             move.b   #$1, d0

loc_028E:
  00028E  41eefe8c             lea.l    -$174(a6), a0
  000292  3e3c0401             move.w   #$401, d7
  000296  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  00029A  2f2efebe             move.l   -$142(a6), -(a7)
  00029E  082e0003fe8c         btst.b   #$3, -$174(a6)
  0002A4  56c0                 sne.b    d0
  0002A6  4400                 neg.b    d0
  0002A8  4880                 ext.w    d0
  0002AA  3f00                 move.w   d0, -(a7)
  0002AC  a963                 _SetControlValue                         ; trap $A963
  0002AE  426efff2             clr.w    -$e(a6)
  0002B2  4efa0148             jmp      loc_03FC(pc)
  0002B6  082e0007fe8c         btst.b   #$7, -$174(a6)
  0002BC  6704                 beq.b    loc_02C2
  0002BE  4200                 clr.b    d0
  0002C0  6004                 bra.b    loc_02C6

loc_02C2:
  0002C2  103c0001             move.b   #$1, d0

loc_02C6:
  0002C6  41eefe8c             lea.l    -$174(a6), a0
  0002CA  3e3c0001             move.w   #$1, d7
  0002CE  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  0002D2  2f2efec6             move.l   -$13a(a6), -(a7)
  0002D6  082e0007fe8c         btst.b   #$7, -$174(a6)
  0002DC  56c0                 sne.b    d0
  0002DE  4400                 neg.b    d0
  0002E0  4880                 ext.w    d0
  0002E2  3f00                 move.w   d0, -(a7)
  0002E4  a963                 _SetControlValue                         ; trap $A963
  0002E6  426efff2             clr.w    -$e(a6)
  0002EA  4efa0110             jmp      loc_03FC(pc)
  0002EE  082e0004fe8c         btst.b   #$4, -$174(a6)
  0002F4  6704                 beq.b    loc_02FA
  0002F6  4200                 clr.b    d0
  0002F8  6004                 bra.b    loc_02FE

loc_02FA:
  0002FA  103c0001             move.b   #$1, d0

loc_02FE:
  0002FE  41eefe8c             lea.l    -$174(a6), a0
  000302  3e3c0301             move.w   #$301, d7
  000306  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  00030A  2f2efec2             move.l   -$13e(a6), -(a7)
  00030E  082e0004fe8c         btst.b   #$4, -$174(a6)
  000314  56c0                 sne.b    d0
  000316  4400                 neg.b    d0
  000318  4880                 ext.w    d0
  00031A  3f00                 move.w   d0, -(a7)
  00031C  a963                 _SetControlValue                         ; trap $A963
  00031E  426efff2             clr.w    -$e(a6)
  000322  4efa00d8             jmp      loc_03FC(pc)
  000326  082e0005fe8c         btst.b   #$5, -$174(a6)
  00032C  6704                 beq.b    loc_0332
  00032E  4200                 clr.b    d0
  000330  6004                 bra.b    loc_0336

loc_0332:
  000332  103c0001             move.b   #$1, d0

loc_0336:
  000336  41eefe8c             lea.l    -$174(a6), a0
  00033A  3e3c0201             move.w   #$201, d7
  00033E  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000342  2f2efeba             move.l   -$146(a6), -(a7)
  000346  082e0005fe8c         btst.b   #$5, -$174(a6)
  00034C  56c0                 sne.b    d0
  00034E  4400                 neg.b    d0
  000350  4880                 ext.w    d0
  000352  3f00                 move.w   d0, -(a7)
  000354  a963                 _SetControlValue                         ; trap $A963
  000356  426efff2             clr.w    -$e(a6)
  00035A  4efa00a0             jmp      loc_03FC(pc)
  00035E  082e0006fe8c         btst.b   #$6, -$174(a6)
  000364  6704                 beq.b    loc_036A
  000366  4200                 clr.b    d0
  000368  6004                 bra.b    loc_036E

loc_036A:
  00036A  103c0001             move.b   #$1, d0

loc_036E:
  00036E  41eefe8c             lea.l    -$174(a6), a0
  000372  3e3c0101             move.w   #$101, d7
  000376  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  00037A  2f2efeb6             move.l   -$14a(a6), -(a7)
  00037E  082e0006fe8c         btst.b   #$6, -$174(a6)
  000384  56c0                 sne.b    d0
  000386  4400                 neg.b    d0
  000388  4880                 ext.w    d0
  00038A  3f00                 move.w   d0, -(a7)
  00038C  a963                 _SetControlValue                         ; trap $A963
  00038E  426efff2             clr.w    -$e(a6)
  000392  4efa0068             jmp      loc_03FC(pc)
  000396  082e0002fe8c         btst.b   #$2, -$174(a6)
  00039C  6704                 beq.b    loc_03A2
  00039E  4200                 clr.b    d0
  0003A0  6004                 bra.b    loc_03A6

loc_03A2:
  0003A2  103c0001             move.b   #$1, d0

loc_03A6:
  0003A6  41eefe8c             lea.l    -$174(a6), a0
  0003AA  3e3c0501             move.w   #$501, d7
  0003AE  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  0003B2  2f2efeaa             move.l   -$156(a6), -(a7)
  0003B6  082e0002fe8c         btst.b   #$2, -$174(a6)
  0003BC  56c0                 sne.b    d0
  0003BE  4400                 neg.b    d0
  0003C0  4880                 ext.w    d0
  0003C2  3f00                 move.w   d0, -(a7)
  0003C4  a963                 _SetControlValue                         ; trap $A963
  0003C6  426efff2             clr.w    -$e(a6)
  0003CA  4efa0030             jmp      loc_03FC(pc)

loc_03CE:
  0003CE  426efff2             clr.w    -$e(a6)
  0003D2  4efa0028             jmp      loc_03FC(pc)

loc_03D6:
  0003D6  0640ffff             addi.w   #$ffff, d0
  0003DA  0c400007             cmpi.w   #$7, d0
  0003DE  62ee                 bhi.b    loc_03CE
  0003E0  e348                 lsl.w    #$1, d0
  0003E2  303b0006             move.w   $3ea(pc, d0.w), d0
  0003E6  4efb0002             jmp      $3ea(pc, d0.w)
  0003EA  fe84                 dc.w     $fe84
  0003EC  fe88                 dc.w     $fe88
  0003EE  ff3c                 dc.w     $ff3c
  0003F0  ff74                 dc.w     $ff74
  0003F2  fecc                 dc.w     $fecc
  0003F4  ff04                 dc.w     $ff04
  0003F6  fe94                 dc.w     $fe94
  0003F8  ffac                 dc.w     $ffac
  0003FA  60d2                 bra.b    loc_03CE

loc_03FC:
  0003FC  3e2efff2             move.w   -$e(a6), d7
  000400  6700fe5c             beq.w    loc_025E
  000404  2f2efeb2             move.l   -$14e(a6), -(a7)
  000408  486efee6             pea.l    -$11a(a6)
  00040C  a990                 _GetDialogItemText                       ; trap $A990
  00040E  2f2efff4             move.l   -$c(a6), -(a7)
  000412  a983                 _DisposeDialog                           ; trap $A983
  000414  0c6e0002fff2         cmpi.w   #$2, -$e(a6)
  00041A  66000008             bne.w    loc_0424
  00041E  4280                 clr.l    d0
  000420  6000fe58             bra.w    loc_027A

loc_0424:
  000424  3b6efe8cedec         move.w   -$174(a6), -$1214(a5)
  00042A  41eefee6             lea.l    -$11a(a6), a0
  00042E  226dede8             movea.l  -$1218(a5), a1
  000432  102efee6             move.b   -$11a(a6), d0
  000436  5200                 addq.b   #$1, d0
  000438  4880                 ext.w    d0
  00043A  48c0                 ext.l    d0
  00043C  a9e2                 _PtrToXHand                              ; trap $A9E2
  00043E  4280                 clr.l    d0
  000440  6000fe38             bra.w    loc_027A

JT132:
  000444  4e56ffcc             link.w   a6, #$ffcc
  000448  2d4efffc             move.l   a6, -$4(a6)
  00044C  3e380100             move.w   $100.w, d7
  000450  6d000008             blt.w    loc_045A
  000454  4280                 clr.l    d0

loc_0456:
  000456  4e5e                 unlk     a6
  000458  4e75                 rts

loc_045A:
  00045A  2d7cfffffffffff4     move.l   #$ffffffff, -$c(a6)

loc_0462:
  000462  42a7                 clr.l    -(a7)
  000464  a924                 _FrontWindow                             ; trap $A924
  000466  205f                 movea.l  (a7)+, a0
  000468  2e08                 move.l   a0, d7
  00046A  67000030             beq.w    loc_049C
  00046E  42a7                 clr.l    -(a7)
  000470  a924                 _FrontWindow                             ; trap $A924
  000472  205f                 movea.l  (a7)+, a0
  000474  b1eefff4             cmpa.l   -$c(a6), a0
  000478  66000006             bne.w    loc_0480
  00047C  4efa001e             jmp      loc_049C(pc)

loc_0480:
  000480  42a7                 clr.l    -(a7)
  000482  a924                 _FrontWindow                             ; trap $A924
  000484  205f                 movea.l  (a7)+, a0
  000486  2d48fff4             move.l   a0, -$c(a6)
  00048A  4ead02ea             jsr      $2ea(a5)                        ; -> CODE 6 JT89
  00048E  1e2dedc0             move.b   -$1240(a5), d7
  000492  67000006             beq.w    loc_049A
  000496  4280                 clr.l    d0
  000498  60bc                 bra.b    loc_0456

loc_049A:
  00049A  60c6                 bra.b    loc_0462

loc_049C:
  00049C  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0004A0  302dee2a             move.w   -$11d6(a5), d0
  0004A4  4efa003a             jmp      loc_04E0(pc)

loc_04A8:
  0004A8  42a7                 clr.l    -(a7)
  0004AA  a9fc                 _ZeroScrap                               ; trap $A9FC
  0004AC  201f                 move.l   (a7)+, d0
  0004AE  4ead037a             jsr      $37a(a5)                        ; -> CODE 9 JT107
  0004B2  4efa0038             jmp      loc_04EC(pc)

loc_04B6:
  0004B6  42a7                 clr.l    -(a7)
  0004B8  a9fc                 _ZeroScrap                               ; trap $A9FC
  0004BA  201f                 move.l   (a7)+, d0
  0004BC  206dee26             movea.l  -$11da(a5), a0
  0004C0  a029                 _HLock                                   ; trap $A029
  0004C2  42a7                 clr.l    -(a7)
  0004C4  206dee26             movea.l  -$11da(a5), a0
  0004C8  a025                 _GetHandleSize                           ; trap $A025
  0004CA  2f00                 move.l   d0, -(a7)
  0004CC  2f3c50494354         move.l   #$50494354, -(a7)
  0004D2  206dee26             movea.l  -$11da(a5), a0
  0004D6  2f10                 move.l   (a0), -(a7)
  0004D8  a9fe                 _PutScrap                                ; trap $A9FE
  0004DA  201f                 move.l   (a7)+, d0
  0004DC  4efa000e             jmp      loc_04EC(pc)

loc_04E0:
  0004E0  0c400001             cmpi.w   #$1, d0
  0004E4  67c2                 beq.b    loc_04A8
  0004E6  0c400002             cmpi.w   #$2, d0
  0004EA  67ca                 beq.b    loc_04B6

loc_04EC:
  0004EC  4ead0a72             jsr      $a72(a5)                        ; -> CODE 46 JT330
  0004F0  4ead017a             jsr      $17a(a5)                        ; -> CODE 1 JT43
  0004F4  a9f4                 _ExitToShell                             ; trap $A9F4
  0004F6  6000ff5e             bra.w    loc_0456
