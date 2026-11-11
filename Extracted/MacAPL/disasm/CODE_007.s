; CODE 7  (3594 bytes; first jump-table entry at A5+$02F0, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


sub_0000:
  000000  4e56ffc8             link.w   a6, #$ffc8
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff0             pea.l    -$10(a6)
  00000C  a88b                 _GetFontInfo                             ; trap $A88B
  00000E  302efff0             move.w   -$10(a6), d0
  000012  d06efff2             add.w    -$e(a6), d0
  000016  d06efff6             add.w    -$a(a6), d0
  00001A  4e5e                 unlk     a6
  00001C  4e75                 rts

sub_001E:
  00001E  4e56ffc8             link.w   a6, #$ffc8
  000022  2d4efffc             move.l   a6, -$4(a6)
  000026  486efff0             pea.l    -$10(a6)
  00002A  a88b                 _GetFontInfo                             ; trap $A88B
  00002C  302efff4             move.w   -$c(a6), d0
  000030  4e5e                 unlk     a6
  000032  4e75                 rts
  000034  4e56ffcc             link.w   a6, #$ffcc
  000038  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00003E  302efff6             move.w   -$a(a6), d0
  000042  c1fc0048             muls.w   #$48, d0
  000046  7278                 moveq    #$78, d1
  000048  c141                 exg.l    d0, d1
  00004A  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  00004E  2001                 move.l   d1, d0
  000050  4e5e                 unlk     a6
  000052  4e75                 rts

sub_0054:
  000054  4e56ffce             link.w   a6, #$ffce
  000058  2d4efffc             move.l   a6, -$4(a6)
  00005C  42adedd6             clr.l    -$122a(a5)
  000060  4ead04a2             jsr      $4a2(a5)                        ; -> CODE 12 JT144
  000064  3e380944             move.w   $944.w, d7
  000068  67000022             beq.w    loc_008C
  00006C  3d780944fff6         move.w   $944.w, -$a(a6)
  000072  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  000076  4267                 clr.w    -(a7)
  000078  3f3c015c             move.w   #$15c, -(a7)
  00007C  42a7                 clr.l    -(a7)
  00007E  a985                 _Alert                                   ; trap $A985
  000080  301f                 move.w   (a7)+, d0
  000082  302efff6             move.w   -$a(a6), d0
  000086  48c0                 ext.l    d0

loc_0088:
  000088  4e5e                 unlk     a6
  00008A  4e75                 rts

loc_008C:
  00008C  202dedd2             move.l   -$122e(a5), d0
  000090  4ead035a             jsr      $35a(a5)                        ; -> CODE 9 JT103
  000094  4a80                 tst.l    d0
  000096  6600000a             bne.w    loc_00A2
  00009A  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  00009E  7001                 moveq    #$1, d0
  0000A0  60e6                 bra.b    loc_0088

loc_00A2:
  0000A2  3e380944             move.w   $944.w, d7
  0000A6  67000020             beq.w    loc_00C8
  0000AA  3d780944fff6         move.w   $944.w, -$a(a6)
  0000B0  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0000B4  4267                 clr.w    -(a7)
  0000B6  3f3c015c             move.w   #$15c, -(a7)
  0000BA  42a7                 clr.l    -(a7)
  0000BC  a985                 _Alert                                   ; trap $A985
  0000BE  301f                 move.w   (a7)+, d0
  0000C0  302efff6             move.w   -$a(a6), d0
  0000C4  48c0                 ext.l    d0
  0000C6  60c0                 bra.b    loc_0088

loc_00C8:
  0000C8  202dedd2             move.l   -$122e(a5), d0
  0000CC  4281                 clr.l    d1
  0000CE  4282                 clr.l    d2
  0000D0  4ead034a             jsr      $34a(a5)                        ; -> CODE 9 JT101
  0000D4  2b48edd6             move.l   a0, -$122a(a5)
  0000D8  3e380944             move.w   $944.w, d7
  0000DC  6700002e             beq.w    loc_010C
  0000E0  3d780944fff6         move.w   $944.w, -$a(a6)
  0000E6  202dedd6             move.l   -$122a(a5), d0
  0000EA  4ead03ea             jsr      $3ea(a5)                        ; -> CODE 9 JT121
  0000EE  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0000F2  4267                 clr.w    -(a7)
  0000F4  3f3c015c             move.w   #$15c, -(a7)
  0000F8  42a7                 clr.l    -(a7)
  0000FA  a985                 _Alert                                   ; trap $A985
  0000FC  301f                 move.w   (a7)+, d0
  0000FE  42adedd6             clr.l    -$122a(a5)
  000102  302efff6             move.w   -$a(a6), d0
  000106  48c0                 ext.l    d0
  000108  6000ff7e             bra.w    loc_0088

loc_010C:
  00010C  2f2dedd6             move.l   -$122a(a5), -(a7)
  000110  a873                 _SetPort                                 ; trap $A873
  000112  3f3c00f2             move.w   #$f2, -(a7)
  000116  a887                 _TextFont                                ; trap $A887
  000118  3f3c000c             move.w   #$c, -(a7)
  00011C  a88a                 _TextSize                                ; trap $A88A
  00011E  2b78020cede4         move.l   $20c.w, -$121c(a5)
  000124  426dedde             clr.w    -$1222(a5)
  000128  426deddc             clr.w    -$1224(a5)
  00012C  426dedda             clr.w    -$1226(a5)
  000130  4eba0084             jsr      sub_01B6(pc)
  000134  3e380944             move.w   $944.w, d7
  000138  6700000c             beq.w    loc_0146
  00013C  30380944             move.w   $944.w, d0
  000140  48c0                 ext.l    d0
  000142  6000ff44             bra.w    loc_0088

loc_0146:
  000146  42a7                 clr.l    -(a7)
  000148  3f3c0154             move.w   #$154, -(a7)
  00014C  42a7                 clr.l    -(a7)
  00014E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000154  a97c                 _GetNewDialog                            ; trap $A97C
  000156  205f                 movea.l  (a7)+, a0
  000158  2b48edc6             move.l   a0, -$123a(a5)
  00015C  2f2dedc6             move.l   -$123a(a5), -(a7)
  000160  a981                 _DrawDialog                              ; trap $A981
  000162  4280                 clr.l    d0
  000164  6000ff22             bra.w    loc_0088

sub_0168:
  000168  4e56ffb6             link.w   a6, #$ffb6
  00016C  2d4efffc             move.l   a6, -$4(a6)
  000170  4eba0188             jsr      sub_02FA(pc)
  000174  202dedd6             move.l   -$122a(a5), d0
  000178  4ead03ea             jsr      $3ea(a5)                        ; -> CODE 9 JT121
  00017C  206dedd2             movea.l  -$122e(a5), a0
  000180  2050                 movea.l  (a0), a0
  000182  1e280044             move.b   $44(a0), d7
  000186  67000016             beq.w    loc_019E
  00018A  202dedd2             move.l   -$122e(a5), d0
  00018E  4281                 clr.l    d1
  000190  4282                 clr.l    d2
  000192  4283                 clr.l    d3
  000194  486effde             pea.l    -$22(a6)
  000198  281f                 move.l   (a7)+, d4
  00019A  4ead036a             jsr      $36a(a5)                        ; -> CODE 9 JT105

loc_019E:
  00019E  42adedd6             clr.l    -$122a(a5)
  0001A2  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0001A6  2f2dedc6             move.l   -$123a(a5), -(a7)
  0001AA  a983                 _DisposeDialog                           ; trap $A983
  0001AC  30380944             move.w   $944.w, d0
  0001B0  48c0                 ext.l    d0
  0001B2  4e5e                 unlk     a6
  0001B4  4e75                 rts

sub_01B6:
  0001B6  4e56fece             link.w   a6, #$fece
  0001BA  2d4efffc             move.l   a6, -$4(a6)
  0001BE  202dedd6             move.l   -$122a(a5), d0
  0001C2  4281                 clr.l    d1
  0001C4  4ead041a             jsr      $41a(a5)                        ; -> CODE 9 JT127
  0001C8  3e380944             move.w   $944.w, d7
  0001CC  67000026             beq.w    loc_01F4
  0001D0  3d780944fef6         move.w   $944.w, -$10a(a6)
  0001D6  202dedd6             move.l   -$122a(a5), d0
  0001DA  4ead0372             jsr      $372(a5)                        ; -> CODE 9 JT106
  0001DE  202dedd6             move.l   -$122a(a5), d0
  0001E2  4ead03ea             jsr      $3ea(a5)                        ; -> CODE 9 JT121
  0001E6  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0001EA  302efef6             move.w   -$10a(a6), d0
  0001EE  48c0                 ext.l    d0

loc_01F0:
  0001F0  4e5e                 unlk     a6
  0001F2  4e75                 rts

loc_01F4:
  0001F4  2f2dedd6             move.l   -$122a(a5), -(a7)
  0001F8  a873                 _SetPort                                 ; trap $A873
  0001FA  3f3c00f2             move.w   #$f2, -(a7)
  0001FE  a887                 _TextFont                                ; trap $A887
  000200  3f3c000c             move.w   #$c, -(a7)
  000204  a88a                 _TextSize                                ; trap $A88A
  000206  4ebafe16             jsr      sub_001E(pc)
  00020A  206dedd6             movea.l  -$122a(a5), a0
  00020E  226dedd6             movea.l  -$122a(a5), a1
  000212  32280016             move.w   $16(a0), d1
  000216  92690012             sub.w    $12(a1), d1
  00021A  48c1                 ext.l    d1
  00021C  83c0                 divs.w   d0, d1
  00021E  3b41ede2             move.w   d1, -$121e(a5)
  000222  4ebafddc             jsr      sub_0000(pc)
  000226  5440                 addq.w   #$2, d0
  000228  206dedd6             movea.l  -$122a(a5), a0
  00022C  226dedd6             movea.l  -$122a(a5), a1
  000230  32280014             move.w   $14(a0), d1
  000234  92690010             sub.w    $10(a1), d1
  000238  48c1                 ext.l    d1
  00023A  83c0                 divs.w   d0, d1
  00023C  3b41ede0             move.w   d1, -$1220(a5)
  000240  596dede0             subq.w   #$4, -$1220(a5)
  000244  526dedda             addq.w   #$1, -$1226(a5)
  000248  3b7c0001eddc         move.w   #$1, -$1224(a5)
  00024E  3b7c0001edde         move.w   #$1, -$1222(a5)
  000254  4267                 clr.w    -(a7)
  000256  4ebafda8             jsr      sub_0000(pc)
  00025A  3f00                 move.w   d0, -(a7)
  00025C  a893                 _MoveTo                                  ; trap $A893
  00025E  206dede8             movea.l  -$1218(a5), a0
  000262  a029                 _HLock                                   ; trap $A029
  000264  206dede8             movea.l  -$1218(a5), a0
  000268  2f10                 move.l   (a0), -(a7)
  00026A  a884                 _DrawString                              ; trap $A884
  00026C  206dede8             movea.l  -$1218(a5), a0
  000270  a02a                 _HUnlock                                 ; trap $A02A
  000272  082d0007edec         btst.b   #$7, -$1214(a5)
  000278  6700004e             beq.w    loc_02C8
  00027C  4ebafda0             jsr      sub_001E(pc)
  000280  e748                 lsl.w    #$3, d0
  000282  206dedd6             movea.l  -$122a(a5), a0
  000286  32280016             move.w   $16(a0), d1
  00028A  9240                 sub.w    d0, d1
  00028C  3f01                 move.w   d1, -(a7)
  00028E  4267                 clr.w    -(a7)
  000290  a893                 _MoveTo                                  ; trap $A893
  000292  4267                 clr.w    -(a7)
  000294  4ebafd6a             jsr      sub_0000(pc)
  000298  3f00                 move.w   d0, -(a7)
  00029A  a894                 _Move                                    ; trap $A894
  00029C  487a0b5e             pea.l    $dfc(pc)
  0002A0  4267                 clr.w    -(a7)
  0002A2  3f3c0004             move.w   #$4, -(a7)
  0002A6  a885                 _DrawText                                ; trap $A885
  0002A8  4ebafd74             jsr      sub_001E(pc)
  0002AC  3f00                 move.w   d0, -(a7)
  0002AE  4267                 clr.w    -(a7)
  0002B0  a894                 _Move                                    ; trap $A894
  0002B2  302dedda             move.w   -$1226(a5), d0
  0002B6  48c0                 ext.l    d0
  0002B8  486efef8             pea.l    -$108(a6)
  0002BC  221f                 move.l   (a7)+, d1
  0002BE  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0002C2  486efef8             pea.l    -$108(a6)
  0002C6  a884                 _DrawString                              ; trap $A884

loc_02C8:
  0002C8  4267                 clr.w    -(a7)
  0002CA  4267                 clr.w    -(a7)
  0002CC  a893                 _MoveTo                                  ; trap $A893
  0002CE  4267                 clr.w    -(a7)
  0002D0  4ebafd2e             jsr      sub_0000(pc)
  0002D4  5840                 addq.w   #$4, d0
  0002D6  3f00                 move.w   d0, -(a7)
  0002D8  a894                 _Move                                    ; trap $A894
  0002DA  206dedd6             movea.l  -$122a(a5), a0
  0002DE  3f280016             move.w   $16(a0), -(a7)
  0002E2  4267                 clr.w    -(a7)
  0002E4  a892                 _Line                                    ; trap $A892
  0002E6  4267                 clr.w    -(a7)
  0002E8  4ebafd16             jsr      sub_0000(pc)
  0002EC  e348                 lsl.w    #$1, d0
  0002EE  5840                 addq.w   #$4, d0
  0002F0  3f00                 move.w   d0, -(a7)
  0002F2  a893                 _MoveTo                                  ; trap $A893
  0002F4  4280                 clr.l    d0
  0002F6  6000fef8             bra.w    loc_01F0

sub_02FA:
  0002FA  4e56fece             link.w   a6, #$fece
  0002FE  2d4efffc             move.l   a6, -$4(a6)
  000302  4267                 clr.w    -(a7)
  000304  206dedd6             movea.l  -$122a(a5), a0
  000308  30280014             move.w   $14(a0), d0
  00030C  0440000a             subi.w   #$a, d0
  000310  3f00                 move.w   d0, -(a7)
  000312  a893                 _MoveTo                                  ; trap $A893
  000314  4267                 clr.w    -(a7)
  000316  4ebafce8             jsr      sub_0000(pc)
  00031A  5840                 addq.w   #$4, d0
  00031C  4440                 neg.w    d0
  00031E  3f00                 move.w   d0, -(a7)
  000320  a894                 _Move                                    ; trap $A894
  000322  206dedd6             movea.l  -$122a(a5), a0
  000326  3f280016             move.w   $16(a0), -(a7)
  00032A  4267                 clr.w    -(a7)
  00032C  a892                 _Line                                    ; trap $A892
  00032E  082d0004edec         btst.b   #$4, -$1214(a5)
  000334  6700003c             beq.w    loc_0372
  000338  4ebafce4             jsr      sub_001E(pc)
  00033C  c1fc0014             muls.w   #$14, d0
  000340  206dedd6             movea.l  -$122a(a5), a0
  000344  32280016             move.w   $16(a0), d1
  000348  48c1                 ext.l    d1
  00034A  9280                 sub.l    d0, d1
  00034C  3f01                 move.w   d1, -(a7)
  00034E  206dedd6             movea.l  -$122a(a5), a0
  000352  30280014             move.w   $14(a0), d0
  000356  0440000a             subi.w   #$a, d0
  00035A  3f00                 move.w   d0, -(a7)
  00035C  a893                 _MoveTo                                  ; trap $A893
  00035E  202dede4             move.l   -$121c(a5), d0
  000362  486efef8             pea.l    -$108(a6)
  000366  221f                 move.l   (a7)+, d1
  000368  4ead043a             jsr      $43a(a5)                        ; -> CODE 11 JT131
  00036C  486efef8             pea.l    -$108(a6)
  000370  a884                 _DrawString                              ; trap $A884

loc_0372:
  000372  082d0002edec         btst.b   #$2, -$1214(a5)
  000378  67000044             beq.w    loc_03BE
  00037C  4267                 clr.w    -(a7)
  00037E  206dedd6             movea.l  -$122a(a5), a0
  000382  30280014             move.w   $14(a0), d0
  000386  0440000a             subi.w   #$a, d0
  00038A  3f00                 move.w   d0, -(a7)
  00038C  a893                 _MoveTo                                  ; trap $A893
  00038E  41edf130             lea.l    -$ed0(a5), a0
  000392  302df12e             move.w   -$ed2(a5), d0
  000396  c1fc019a             muls.w   #$19a, d0
  00039A  d1c0                 adda.l   d0, a0
  00039C  d1fc000000df         adda.l   #$df, a0
  0003A2  2f08                 move.l   a0, -(a7)
  0003A4  4267                 clr.w    -(a7)
  0003A6  41edf130             lea.l    -$ed0(a5), a0
  0003AA  302df12e             move.w   -$ed2(a5), d0
  0003AE  c1fc019a             muls.w   #$19a, d0
  0003B2  d1c0                 adda.l   d0, a0
  0003B4  102800de             move.b   $de(a0), d0
  0003B8  4880                 ext.w    d0
  0003BA  3f00                 move.w   d0, -(a7)
  0003BC  a885                 _DrawText                                ; trap $A885

loc_03BE:
  0003BE  202dedd6             move.l   -$122a(a5), d0
  0003C2  4ead0372             jsr      $372(a5)                        ; -> CODE 9 JT106
  0003C6  3e380944             move.w   $944.w, d7
  0003CA  6700001e             beq.w    loc_03EA
  0003CE  3d780944fef6         move.w   $944.w, -$10a(a6)
  0003D4  202dedd6             move.l   -$122a(a5), d0
  0003D8  4ead03ea             jsr      $3ea(a5)                        ; -> CODE 9 JT121
  0003DC  4ead0492             jsr      $492(a5)                        ; -> CODE 12 JT142
  0003E0  302efef6             move.w   -$10a(a6), d0
  0003E4  48c0                 ext.l    d0

loc_03E6:
  0003E6  4e5e                 unlk     a6
  0003E8  4e75                 rts

loc_03EA:
  0003EA  30380944             move.w   $944.w, d0
  0003EE  48c0                 ext.l    d0
  0003F0  60f4                 bra.b    loc_03E6

sub_03F2:
  0003F2  4e56ffd0             link.w   a6, #$ffd0
  0003F6  2d4efffc             move.l   a6, -$4(a6)
  0003FA  526deddc             addq.w   #$1, -$1224(a5)
  0003FE  302deddc             move.w   -$1224(a5), d0
  000402  5340                 subq.w   #$1, d0
  000404  b06dede0             cmp.w    -$1220(a5), d0
  000408  6f000024             ble.w    loc_042E
  00040C  4ebafeec             jsr      sub_02FA(pc)
  000410  3e380944             move.w   $944.w, d7
  000414  6700000c             beq.w    loc_0422
  000418  30380944             move.w   $944.w, d0
  00041C  48c0                 ext.l    d0

loc_041E:
  00041E  4e5e                 unlk     a6
  000420  4e75                 rts

loc_0422:
  000422  4ebafd92             jsr      sub_01B6(pc)
  000426  30380944             move.w   $944.w, d0
  00042A  48c0                 ext.l    d0
  00042C  60f0                 bra.b    loc_041E

loc_042E:
  00042E  206dedd6             movea.l  -$122a(a5), a0
  000432  30280032             move.w   $32(a0), d0
  000436  4440                 neg.w    d0
  000438  3f00                 move.w   d0, -(a7)
  00043A  4267                 clr.w    -(a7)
  00043C  a894                 _Move                                    ; trap $A894
  00043E  4267                 clr.w    -(a7)
  000440  3f3c000e             move.w   #$e, -(a7)
  000444  a894                 _Move                                    ; trap $A894
  000446  426dedde             clr.w    -$1222(a5)
  00044A  4280                 clr.l    d0
  00044C  60d0                 bra.b    loc_041E

JT91:
  00044E  4e56ffcc             link.w   a6, #$ffcc
  000452  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000458  0c2e000dfff7         cmpi.b   #$d, -$9(a6)
  00045E  6600000a             bne.w    loc_046A
  000462  4ebaff8e             jsr      sub_03F2(pc)

loc_0466:
  000466  4e5e                 unlk     a6
  000468  4e75                 rts

loc_046A:
  00046A  102efff7             move.b   -$9(a6), d0
  00046E  024000ff             andi.w   #$ff, d0
  000472  3f00                 move.w   d0, -(a7)
  000474  a883                 _DrawChar                                ; trap $A883
  000476  526dedde             addq.w   #$1, -$1222(a5)
  00047A  302dedde             move.w   -$1222(a5), d0
  00047E  5340                 subq.w   #$1, d0
  000480  b06dede2             cmp.w    -$121e(a5), d0
  000484  6f00000a             ble.w    loc_0490
  000488  487aff68             pea.l    $3f2(pc)
  00048C  201f                 move.l   (a7)+, d0
  00048E  60d6                 bra.b    loc_0466

loc_0490:
  000490  4280                 clr.l    d0
  000492  60d2                 bra.b    loc_0466

sub_0494:
  000494  4e56ffbe             link.w   a6, #$ffbe
  000498  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  00049E  206effec             movea.l  -$14(a6), a0
  0004A2  d1eefff0             adda.l   -$10(a6), a0
  0004A6  2d48ffe8             move.l   a0, -$18(a6)

loc_04AA:
  0004AA  53aefff4             subq.l   #$1, -$c(a6)
  0004AE  202efff4             move.l   -$c(a6), d0
  0004B2  5280                 addq.l   #$1, d0
  0004B4  4a80                 tst.l    d0
  0004B6  67000030             beq.w    loc_04E8
  0004BA  52aeffe8             addq.l   #$1, -$18(a6)
  0004BE  206effe8             movea.l  -$18(a6), a0
  0004C2  1028ffff             move.b   -$1(a0), d0
  0004C6  0280000000ff         andi.l   #$ff, d0
  0004CC  4ebaff80             jsr      JT91(pc)
  0004D0  3d40ffe6             move.w   d0, -$1a(a6)
  0004D4  3e2effe6             move.w   -$1a(a6), d7
  0004D8  6700000c             beq.w    loc_04E6
  0004DC  302effe6             move.w   -$1a(a6), d0
  0004E0  48c0                 ext.l    d0

loc_04E2:
  0004E2  4e5e                 unlk     a6
  0004E4  4e75                 rts

loc_04E6:
  0004E6  60c2                 bra.b    loc_04AA

loc_04E8:
  0004E8  4280                 clr.l    d0
  0004EA  60f6                 bra.b    loc_04E2

sub_04EC:
  0004EC  4e56ffb8             link.w   a6, #$ffb8
  0004F0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0004F6  4ebafb08             jsr      sub_0000(pc)
  0004FA  206efff4             movea.l  -$c(a6), a0
  0004FE  2050                 movea.l  (a0), a0
  000500  02800000ffff         andi.l   #$ffff, d0
  000506  22280010             move.l   $10(a0), d1
  00050A  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  00050E  5281                 addq.l   #$1, d1
  000510  2d41ffec             move.l   d1, -$14(a6)
  000514  302deddc             move.w   -$1224(a5), d0
  000518  48c0                 ext.l    d0
  00051A  d0aeffec             add.l    -$14(a6), d0
  00051E  322dede0             move.w   -$1220(a5), d1
  000522  48c1                 ext.l    d1
  000524  b280                 cmp.l    d0, d1
  000526  6c00002c             bge.w    loc_0554
  00052A  4ebafdce             jsr      sub_02FA(pc)
  00052E  3e380944             move.w   $944.w, d7
  000532  6700000c             beq.w    loc_0540
  000536  30380944             move.w   $944.w, d0
  00053A  48c0                 ext.l    d0

loc_053C:
  00053C  4e5e                 unlk     a6
  00053E  4e75                 rts

loc_0540:
  000540  4ebafc74             jsr      sub_01B6(pc)
  000544  3e380944             move.w   $944.w, d7
  000548  6700000a             beq.w    loc_0554
  00054C  30380944             move.w   $944.w, d0
  000550  48c0                 ext.l    d0
  000552  60e8                 bra.b    loc_053C

loc_0554:
  000554  206efff4             movea.l  -$c(a6), a0
  000558  a029                 _HLock                                   ; trap $A029
  00055A  206efff4             movea.l  -$c(a6), a0
  00055E  2050                 movea.l  (a0), a0
  000560  226efff4             movea.l  -$c(a6), a1
  000564  2251                 movea.l  (a1), a1
  000566  1029000d             move.b   $d(a1), d0
  00056A  e508                 lsl.b    #$2, d0
  00056C  024000ff             andi.w   #$ff, d0
  000570  02800000ffff         andi.l   #$ffff, d0
  000576  d1c0                 adda.l   d0, a0
  000578  d1fc00000010         adda.l   #$10, a0
  00057E  2d48ffe0             move.l   a0, -$20(a6)
  000582  206effe0             movea.l  -$20(a6), a0
  000586  226effe0             movea.l  -$20(a6), a1
  00058A  d1fc0000000e         adda.l   #$e, a0
  000590  2288                 move.l   a0, (a1)
  000592  206effe0             movea.l  -$20(a6), a0
  000596  2d680006ffe4         move.l   $6(a0), -$1c(a6)
  00059C  2d68000affe8         move.l   $a(a0), -$18(a6)
  0005A2  486effe4             pea.l    -$1c(a6)
  0005A6  3f3c0008             move.w   #$8, -(a7)
  0005AA  206dedd6             movea.l  -$122a(a5), a0
  0005AE  226dedd6             movea.l  -$122a(a5), a1
  0005B2  30280008             move.w   $8(a0), d0
  0005B6  d0690030             add.w    $30(a1), d0
  0005BA  3f00                 move.w   d0, -(a7)
  0005BC  a8a8                 _OffsetRect                              ; trap $A8A8
  0005BE  2f2effe0             move.l   -$20(a6), -(a7)
  0005C2  206dedd6             movea.l  -$122a(a5), a0
  0005C6  5488                 addq.l   #$2, a0
  0005C8  2f08                 move.l   a0, -(a7)
  0005CA  206effe0             movea.l  -$20(a6), a0
  0005CE  5c88                 addq.l   #$6, a0
  0005D0  2f08                 move.l   a0, -(a7)
  0005D2  486effe4             pea.l    -$1c(a6)
  0005D6  4267                 clr.w    -(a7)
  0005D8  42a7                 clr.l    -(a7)
  0005DA  a8ec                 _CopyBits                                ; trap $A8EC
  0005DC  206efff4             movea.l  -$c(a6), a0
  0005E0  a02a                 _HUnlock                                 ; trap $A02A

loc_05E2:
  0005E2  53aeffec             subq.l   #$1, -$14(a6)
  0005E6  202effec             move.l   -$14(a6), d0
  0005EA  5280                 addq.l   #$1, d0
  0005EC  4a80                 tst.l    d0
  0005EE  67000008             beq.w    loc_05F8
  0005F2  4ebafdfe             jsr      sub_03F2(pc)
  0005F6  60ea                 bra.b    loc_05E2

loc_05F8:
  0005F8  4280                 clr.l    d0
  0005FA  6000ff40             bra.w    loc_053C

JT90:
  0005FE  4e56ffc2             link.w   a6, #$ffc2
  000602  2d4efffc             move.l   a6, -$4(a6)
  000606  3e380100             move.w   $100.w, d7
  00060A  6d000008             blt.w    loc_0614
  00060E  4280                 clr.l    d0

loc_0610:
  000610  4e5e                 unlk     a6
  000612  4e75                 rts

loc_0614:
  000614  42a7                 clr.l    -(a7)
  000616  a924                 _FrontWindow                             ; trap $A924
  000618  205f                 movea.l  (a7)+, a0
  00061A  3028006c             move.w   $6c(a0), d0
  00061E  4efa0074             jmp      loc_0694(pc)
  000622  42a7                 clr.l    -(a7)
  000624  42a7                 clr.l    -(a7)
  000626  a924                 _FrontWindow                             ; trap $A924
  000628  205f                 movea.l  (a7)+, a0
  00062A  2f08                 move.l   a0, -(a7)
  00062C  a917                 _GetWRefCon                              ; trap $A917
  00062E  201f                 move.l   (a7)+, d0
  000630  41edf130             lea.l    -$ed0(a5), a0
  000634  223c0000019a         move.l   #$19a, d1
  00063A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00063E  d1c1                 adda.l   d1, a0
  000640  2b6800a4edbc         move.l   $a4(a0), -$1244(a5)
  000646  4efa006e             jmp      loc_06B6(pc)
  00064A  42a7                 clr.l    -(a7)
  00064C  42a7                 clr.l    -(a7)
  00064E  a924                 _FrontWindow                             ; trap $A924
  000650  205f                 movea.l  (a7)+, a0
  000652  2f08                 move.l   a0, -(a7)
  000654  a917                 _GetWRefCon                              ; trap $A917
  000656  201f                 move.l   (a7)+, d0
  000658  41edf79e             lea.l    -$862(a5), a0
  00065C  223c000000d2         move.l   #$d2, d1
  000662  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000666  d1c1                 adda.l   d1, a0
  000668  2b6800b4edbc         move.l   $b4(a0), -$1244(a5)
  00066E  4efa0046             jmp      loc_06B6(pc)
  000672  2b6dee4aedbc         move.l   -$11b6(a5), -$1244(a5)
  000678  4efa003c             jmp      loc_06B6(pc)
  00067C  2b6dfaf2edbc         move.l   -$50e(a5), -$1244(a5)
  000682  4efa0032             jmp      loc_06B6(pc)

loc_0686:
  000686  3f3c0001             move.w   #$1, -(a7)
  00068A  a9c8                 _SysBeep                                 ; trap $A9C8
  00068C  4280                 clr.l    d0
  00068E  6080                 bra.b    loc_0610
  000690  4efa0024             jmp      loc_06B6(pc)

loc_0694:
  000694  0640ff80             addi.w   #$ff80, d0
  000698  0c400005             cmpi.w   #$5, d0
  00069C  62e8                 bhi.b    loc_0686
  00069E  e348                 lsl.w    #$1, d0
  0006A0  303b0006             move.w   $6a8(pc, d0.w), d0
  0006A4  4efb0002             jmp      $6a8(pc, d0.w)
  0006A8  ff7a                 dc.w     $ff7a
  0006AA  ffca                 dc.w     $ffca
  0006AC  ffde                 dc.w     $ffde
  0006AE  ffd4                 dc.w     $ffd4
  0006B0  ffa2                 dc.w     $ffa2
  0006B2  ffa2                 dc.w     $ffa2
  0006B4  60d0                 bra.b    loc_0686

loc_06B6:
  0006B6  206dedbc             movea.l  -$1244(a5), a0
  0006BA  2050                 movea.l  (a0), a0
  0006BC  2d68003effec         move.l   $3e(a0), -$14(a6)
  0006C2  206dedbc             movea.l  -$1244(a5), a0
  0006C6  2050                 movea.l  (a0), a0
  0006C8  226dedbc             movea.l  -$1244(a5), a1
  0006CC  2251                 movea.l  (a1), a1
  0006CE  30280020             move.w   $20(a0), d0
  0006D2  b0690022             cmp.w    $22(a1), d0
  0006D6  6600001a             bne.w    loc_06F2
  0006DA  42aefff4             clr.l    -$c(a6)
  0006DE  206dedbc             movea.l  -$1244(a5), a0
  0006E2  2050                 movea.l  (a0), a0
  0006E4  3028003c             move.w   $3c(a0), d0
  0006E8  48c0                 ext.l    d0
  0006EA  2d40fff0             move.l   d0, -$10(a6)
  0006EE  4efa0026             jmp      loc_0716(pc)

loc_06F2:
  0006F2  206dedbc             movea.l  -$1244(a5), a0
  0006F6  2050                 movea.l  (a0), a0
  0006F8  30280020             move.w   $20(a0), d0
  0006FC  48c0                 ext.l    d0
  0006FE  2d40fff4             move.l   d0, -$c(a6)
  000702  206dedbc             movea.l  -$1244(a5), a0
  000706  2050                 movea.l  (a0), a0
  000708  30280022             move.w   $22(a0), d0
  00070C  48c0                 ext.l    d0
  00070E  90aefff4             sub.l    -$c(a6), d0
  000712  2d40fff0             move.l   d0, -$10(a6)

loc_0716:
  000716  4ebaf93c             jsr      sub_0054(pc)
  00071A  3d40ffea             move.w   d0, -$16(a6)
  00071E  4a40                 tst.w    d0
  000720  67000008             beq.w    loc_072A
  000724  4280                 clr.l    d0
  000726  6000fee8             bra.w    loc_0610

loc_072A:
  00072A  206effec             movea.l  -$14(a6), a0
  00072E  a029                 _HLock                                   ; trap $A029
  000730  206effec             movea.l  -$14(a6), a0
  000734  2010                 move.l   (a0), d0
  000736  222efff4             move.l   -$c(a6), d1
  00073A  242efff0             move.l   -$10(a6), d2
  00073E  4ebafd54             jsr      sub_0494(pc)
  000742  3d40ffea             move.w   d0, -$16(a6)
  000746  206effec             movea.l  -$14(a6), a0
  00074A  a02a                 _HUnlock                                 ; trap $A02A
  00074C  4ebafa1a             jsr      sub_0168(pc)
  000750  4280                 clr.l    d0
  000752  6000febc             bra.w    loc_0610

JT92:
  000756  4e56fe62             link.w   a6, #$fe62
  00075A  2d4efffc             move.l   a6, -$4(a6)
  00075E  42a7                 clr.l    -(a7)
  000760  a924                 _FrontWindow                             ; trap $A924
  000762  205f                 movea.l  (a7)+, a0
  000764  0c680080006c         cmpi.w   #$80, $6c(a0)
  00076A  6700000e             beq.w    loc_077A
  00076E  3f3c0001             move.w   #$1, -(a7)
  000772  a9c8                 _SysBeep                                 ; trap $A9C8
  000774  7001                 moveq    #$1, d0

loc_0776:
  000776  4e5e                 unlk     a6
  000778  4e75                 rts

loc_077A:
  00077A  42a7                 clr.l    -(a7)
  00077C  42a7                 clr.l    -(a7)
  00077E  a924                 _FrontWindow                             ; trap $A924
  000780  205f                 movea.l  (a7)+, a0
  000782  2f08                 move.l   a0, -(a7)
  000784  a917                 _GetWRefCon                              ; trap $A917
  000786  201f                 move.l   (a7)+, d0
  000788  3b40f12e             move.w   d0, -$ed2(a5)
  00078C  41edf130             lea.l    -$ed0(a5), a0
  000790  302df12e             move.w   -$ed2(a5), d0
  000794  c1fc019a             muls.w   #$19a, d0
  000798  d1c0                 adda.l   d0, a0
  00079A  2f280004             move.l   $4(a0), -(a7)
  00079E  486efee6             pea.l    -$11a(a6)
  0007A2  a919                 _GetWTitle                               ; trap $A919
  0007A4  486efee6             pea.l    -$11a(a6)
  0007A8  487a0657             pea.l    $e01(pc)
  0007AC  487a0653             pea.l    $e01(pc)
  0007B0  487a064f             pea.l    $e01(pc)
  0007B4  a98b                 _ParamText                               ; trap $A98B
  0007B6  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0007BA  42a7                 clr.l    -(a7)
  0007BC  3f3c0153             move.w   #$153, -(a7)
  0007C0  42a7                 clr.l    -(a7)
  0007C2  2f3cffffffff         move.l   #$ffffffff, -(a7)
  0007C8  a97c                 _GetNewDialog                            ; trap $A97C
  0007CA  205f                 movea.l  (a7)+, a0
  0007CC  2d48fff4             move.l   a0, -$c(a6)
  0007D0  2f2efff4             move.l   -$c(a6), -(a7)
  0007D4  3f3c0001             move.w   #$1, -(a7)
  0007D8  486efff0             pea.l    -$10(a6)
  0007DC  486efeaa             pea.l    -$156(a6)
  0007E0  486efede             pea.l    -$122(a6)
  0007E4  a98d                 _GetDialogItem                           ; trap $A98D
  0007E6  2f2efeaa             move.l   -$156(a6), -(a7)
  0007EA  3f3c00ff             move.w   #$ff, -(a7)
  0007EE  a95d                 _HiliteControl                           ; trap $A95D
  0007F0  2f2efff4             move.l   -$c(a6), -(a7)
  0007F4  a873                 _SetPort                                 ; trap $A873
  0007F6  2f2efff4             move.l   -$c(a6), -(a7)
  0007FA  3f3c0003             move.w   #$3, -(a7)
  0007FE  486efff0             pea.l    -$10(a6)
  000802  486efece             pea.l    -$132(a6)
  000806  486efede             pea.l    -$122(a6)
  00080A  a98d                 _GetDialogItem                           ; trap $A98D
  00080C  046e000ffee4         subi.w   #$f, -$11c(a6)
  000812  486efed6             pea.l    -$12a(a6)
  000816  4267                 clr.w    -(a7)
  000818  4267                 clr.w    -(a7)
  00081A  3f3c0001             move.w   #$1, -(a7)
  00081E  4267                 clr.w    -(a7)
  000820  a8a7                 _SetRect                                 ; trap $A8A7
  000822  3d7c00c8fea8         move.w   #$c8, -$158(a6)
  000828  3d7c0010fea6         move.w   #$10, -$15a(a6)
  00082E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000834  42a7                 clr.l    -(a7)
  000836  486efede             pea.l    -$122(a6)
  00083A  201f                 move.l   (a7)+, d0
  00083C  486efed6             pea.l    -$12a(a6)
  000840  221f                 move.l   (a7)+, d1
  000842  242efea6             move.l   -$15a(a6), d2
  000846  4283                 clr.l    d3
  000848  282efff4             move.l   -$c(a6), d4
  00084C  7aff                 moveq    #$ff, d5
  00084E  4286                 clr.l    d6
  000850  4ead038a             jsr      $38a(a5)                        ; -> CODE 9 JT109
  000854  504f                 addq.w   #$8, a7
  000856  2b48edc2             move.l   a0, -$123e(a5)
  00085A  206dedc2             movea.l  -$123e(a5), a0
  00085E  2050                 movea.l  (a0), a0
  000860  002800540024         ori.b    #$54, $24(a0)
  000866  2f2efff4             move.l   -$c(a6), -(a7)
  00086A  3f3c0003             move.w   #$3, -(a7)
  00086E  486efff0             pea.l    -$10(a6)
  000872  486efece             pea.l    -$132(a6)
  000876  486efede             pea.l    -$122(a6)
  00087A  a98d                 _GetDialogItem                           ; trap $A98D
  00087C  486efede             pea.l    -$122(a6)
  000880  3f3cffff             move.w   #$ffff, -(a7)
  000884  3f3cffff             move.w   #$ffff, -(a7)
  000888  a8a9                 _InsetRect                               ; trap $A8A9
  00088A  486efede             pea.l    -$122(a6)
  00088E  a8a1                 _FrameRect                               ; trap $A8A1
  000890  2f2efff4             move.l   -$c(a6), -(a7)
  000894  3f3c0001             move.w   #$1, -(a7)
  000898  486efff0             pea.l    -$10(a6)
  00089C  486efece             pea.l    -$132(a6)
  0008A0  486efede             pea.l    -$122(a6)
  0008A4  a98d                 _GetDialogItem                           ; trap $A98D
  0008A6  486efede             pea.l    -$122(a6)
  0008AA  3f3cfffc             move.w   #$fffc, -(a7)
  0008AE  3f3cfffc             move.w   #$fffc, -(a7)
  0008B2  a8a9                 _InsetRect                               ; trap $A8A9
  0008B4  3f3c0003             move.w   #$3, -(a7)
  0008B8  3f3c0003             move.w   #$3, -(a7)
  0008BC  a89b                 _PenSize                                 ; trap $A89B
  0008BE  486efede             pea.l    -$122(a6)
  0008C2  3f3c0010             move.w   #$10, -(a7)
  0008C6  3f3c0010             move.w   #$10, -(a7)
  0008CA  a8b0                 _FrameRoundRect                          ; trap $A8B0
  0008CC  a89e                 _PenNormal                               ; trap $A89E
  0008CE  2f2efff4             move.l   -$c(a6), -(a7)
  0008D2  3f3c0003             move.w   #$3, -(a7)
  0008D6  486efff0             pea.l    -$10(a6)
  0008DA  486efece             pea.l    -$132(a6)
  0008DE  486efede             pea.l    -$122(a6)
  0008E2  a98d                 _GetDialogItem                           ; trap $A98D
  0008E4  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0008E8  4280                 clr.l    d0
  0008EA  4281                 clr.l    d1
  0008EC  242dedc2             move.l   -$123e(a5), d2
  0008F0  4ead0362             jsr      $362(a5)                        ; -> CODE 9 JT104
  0008F4  4280                 clr.l    d0
  0008F6  222dedc2             move.l   -$123e(a5), d1
  0008FA  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  0008FE  202dedc2             move.l   -$123e(a5), d0
  000902  4281                 clr.l    d1
  000904  4ead0532             jsr      $532(a5)                        ; -> CODE 14 JT162
  000908  2d40fe96             move.l   d0, -$16a(a6)
  00090C  486d0532             pea.l    $532(a5)
  000910  a9f1                 _UnloadSeg                               ; trap $A9F1
  000912  70ff                 moveq    #$ff, d0
  000914  222dedc2             move.l   -$123e(a5), d1
  000918  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  00091C  486efede             pea.l    -$122(a6)
  000920  a928                 _InvalRect                               ; trap $A928
  000922  426efea6             clr.w    -$15a(a6)
  000926  426efea8             clr.w    -$158(a6)
  00092A  202efea6             move.l   -$15a(a6), d0
  00092E  222dedc2             move.l   -$123e(a5), d1
  000932  4ead0402             jsr      $402(a5)                        ; -> CODE 9 JT124
  000936  206efff4             movea.l  -$c(a6), a0
  00093A  2028007a             move.l   $7a(a0), d0
  00093E  222dedc2             move.l   -$123e(a5), d1
  000942  4ead03b2             jsr      $3b2(a5)                        ; -> CODE 9 JT114
  000946  2e2efe96             move.l   -$16a(a6), d7
  00094A  66000054             bne.w    loc_09A0
  00094E  2d6efedefed6         move.l   -$122(a6), -$12a(a6)
  000954  2d6efee2feda         move.l   -$11e(a6), -$126(a6)
  00095A  486efed6             pea.l    -$12a(a6)
  00095E  3f3c0004             move.w   #$4, -(a7)
  000962  3f3c0004             move.w   #$4, -(a7)
  000966  a8a9                 _InsetRect                               ; trap $A8A9
  000968  42a7                 clr.l    -(a7)
  00096A  3f3c0154             move.w   #$154, -(a7)
  00096E  a9ba                 _GetString                               ; trap $A9BA
  000970  205f                 movea.l  (a7)+, a0
  000972  2d48ffea             move.l   a0, -$16(a6)
  000976  206effea             movea.l  -$16(a6), a0
  00097A  a029                 _HLock                                   ; trap $A029
  00097C  206effea             movea.l  -$16(a6), a0
  000980  2050                 movea.l  (a0), a0
  000982  5288                 addq.l   #$1, a0
  000984  2f08                 move.l   a0, -(a7)
  000986  206effea             movea.l  -$16(a6), a0
  00098A  2f10                 move.l   (a0), -(a7)
  00098C  486efed6             pea.l    -$12a(a6)
  000990  4267                 clr.w    -(a7)
  000992  a9ce                 _TETextBox                               ; trap $A9CE
  000994  206effea             movea.l  -$16(a6), a0
  000998  a02a                 _HUnlock                                 ; trap $A02A
  00099A  206effea             movea.l  -$16(a6), a0
  00099E  a049                 _HPurge                                  ; trap $A049

loc_09A0:
  0009A0  a850                 _InitCursor                              ; trap $A850

loc_09A2:
  0009A2  487a0328             pea.l    $ccc(pc)
  0009A6  486efff2             pea.l    -$e(a6)
  0009AA  a991                 _ModalDialog                             ; trap $A991
  0009AC  302efff2             move.w   -$e(a6), d0
  0009B0  4efa0022             jmp      loc_09D4(pc)

loc_09B4:
  0009B4  4efa002c             jmp      loc_09E2(pc)

loc_09B8:
  0009B8  202dedc2             move.l   -$123e(a5), d0
  0009BC  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  0009C0  2f2efff4             move.l   -$c(a6), -(a7)
  0009C4  a983                 _DisposeDialog                           ; trap $A983
  0009C6  4280                 clr.l    d0
  0009C8  6000fdac             bra.w    loc_0776

loc_09CC:
  0009CC  426efff2             clr.w    -$e(a6)
  0009D0  4efa0010             jmp      loc_09E2(pc)

loc_09D4:
  0009D4  0c400001             cmpi.w   #$1, d0
  0009D8  67da                 beq.b    loc_09B4
  0009DA  0c400002             cmpi.w   #$2, d0
  0009DE  67d8                 beq.b    loc_09B8
  0009E0  60ea                 bra.b    loc_09CC

loc_09E2:
  0009E2  3e2efff2             move.w   -$e(a6), d7
  0009E6  67ba                 beq.b    loc_09A2
  0009E8  2f2efff4             move.l   -$c(a6), -(a7)
  0009EC  a916                 _HideWindow                              ; trap $A916
  0009EE  42aefece             clr.l    -$132(a6)
  0009F2  4ebaf660             jsr      sub_0054(pc)
  0009F6  2d40fece             move.l   d0, -$132(a6)
  0009FA  4a80                 tst.l    d0
  0009FC  67000006             beq.w    loc_0A04
  000A00  4efa028c             jmp      loc_0C8E(pc)

loc_0A04:
  000A04  41edf130             lea.l    -$ed0(a5), a0
  000A08  302df12e             move.w   -$ed2(a5), d0
  000A0C  c1fc019a             muls.w   #$19a, d0
  000A10  d1c0                 adda.l   d0, a0
  000A12  2d6800acfe9a         move.l   $ac(a0), -$166(a6)
  000A18  41edf130             lea.l    -$ed0(a5), a0
  000A1C  302df12e             move.w   -$ed2(a5), d0
  000A20  c1fc019a             muls.w   #$19a, d0
  000A24  d1c0                 adda.l   d0, a0
  000A26  2d6800d0ffe6         move.l   $d0(a0), -$1a(a6)
  000A2C  41edf130             lea.l    -$ed0(a5), a0
  000A30  302df12e             move.w   -$ed2(a5), d0
  000A34  c1fc019a             muls.w   #$19a, d0
  000A38  d1c0                 adda.l   d0, a0
  000A3A  217c0000000700ac     move.l   #$7, $ac(a0)
  000A42  41edf130             lea.l    -$ed0(a5), a0
  000A46  302df12e             move.w   -$ed2(a5), d0
  000A4A  c1fc019a             muls.w   #$19a, d0
  000A4E  d1c0                 adda.l   d0, a0
  000A50  216dedd600d0         move.l   -$122a(a5), $d0(a0)
  000A56  426efea6             clr.w    -$15a(a6)
  000A5A  426efea8             clr.w    -$158(a6)
  000A5E  4280                 clr.l    d0
  000A60  486efea6             pea.l    -$15a(a6)
  000A64  221f                 move.l   (a7)+, d1
  000A66  242dedc2             move.l   -$123e(a5), d2
  000A6A  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  000A6E  4a40                 tst.w    d0
  000A70  66000012             bne.w    loc_0A84
  000A74  70ff                 moveq    #$ff, d0
  000A76  486efea6             pea.l    -$15a(a6)
  000A7A  221f                 move.l   (a7)+, d1
  000A7C  242dedc2             move.l   -$123e(a5), d2
  000A80  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117

loc_0A84:
  000A84  486efff2             pea.l    -$e(a6)
  000A88  201f                 move.l   (a7)+, d0
  000A8A  486efff0             pea.l    -$10(a6)
  000A8E  221f                 move.l   (a7)+, d1
  000A90  242efea6             move.l   -$15a(a6), d2
  000A94  262dedc2             move.l   -$123e(a5), d3
  000A98  4ead03da             jsr      $3da(a5)                        ; -> CODE 9 JT119
  000A9C  206dedc2             movea.l  -$123e(a5), a0
  000AA0  2050                 movea.l  (a0), a0
  000AA2  20680050             movea.l  $50(a0), a0
  000AA6  a029                 _HLock                                   ; trap $A029
  000AA8  342efff0             move.w   -$10(a6), d2
  000AAC  5342                 subq.w   #$1, d2
  000AAE  48c2                 ext.l    d2
  000AB0  206dedc2             movea.l  -$123e(a5), a0
  000AB4  2050                 movea.l  (a0), a0
  000AB6  20680050             movea.l  $50(a0), a0
  000ABA  2050                 movea.l  (a0), a0
  000ABC  d0eefff2             adda.w   -$e(a6), a0
  000AC0  4280                 clr.l    d0
  000AC2  5288                 addq.l   #$1, a0
  000AC4  2208                 move.l   a0, d1
  000AC6  486efed2             pea.l    -$12e(a6)
  000ACA  261f                 move.l   (a7)+, d3
  000ACC  4284                 clr.l    d4
  000ACE  4285                 clr.l    d5
  000AD0  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000AD4  2d40fece             move.l   d0, -$132(a6)
  000AD8  2e2efece             move.l   -$132(a6), d7
  000ADC  67000012             beq.w    loc_0AF0
  000AE0  206dedc2             movea.l  -$123e(a5), a0
  000AE4  2050                 movea.l  (a0), a0
  000AE6  20680050             movea.l  $50(a0), a0
  000AEA  a02a                 _HUnlock                                 ; trap $A02A
  000AEC  4efa019c             jmp      loc_0C8A(pc)

loc_0AF0:
  000AF0  206efed2             movea.l  -$12e(a6), a0
  000AF4  2050                 movea.l  (a0), a0
  000AF6  3e28000e             move.w   $e(a0), d7
  000AFA  6700000c             beq.w    loc_0B08
  000AFE  202efed2             move.l   -$12e(a6), d0
  000B02  4281                 clr.l    d1
  000B04  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94

loc_0B08:
  000B08  206efed2             movea.l  -$12e(a6), a0
  000B0C  2050                 movea.l  (a0), a0
  000B0E  0c280008000c         cmpi.b   #$8, $c(a0)
  000B14  670000c2             beq.w    loc_0BD8
  000B18  41fa02e8             lea.l    $e02(pc), a0
  000B1C  2008                 move.l   a0, d0
  000B1E  7207                 moveq    #$7, d1
  000B20  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000B24  082d0005edec         btst.b   #$5, -$1214(a5)
  000B2A  67000090             beq.w    loc_0BBC
  000B2E  203c000000a8         move.l   #$a8, d0
  000B34  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000B38  322efff0             move.w   -$10(a6), d1
  000B3C  48c1                 ext.l    d1
  000B3E  206dedc2             movea.l  -$123e(a5), a0
  000B42  2050                 movea.l  (a0), a0
  000B44  20680050             movea.l  $50(a0), a0
  000B48  2050                 movea.l  (a0), a0
  000B4A  d0eefff2             adda.w   -$e(a6), a0
  000B4E  2008                 move.l   a0, d0
  000B50  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000B54  700d                 moveq    #$d, d0
  000B56  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000B5A  42aefec6             clr.l    -$13a(a6)

loc_0B5E:
  000B5E  206efed2             movea.l  -$12e(a6), a0
  000B62  2050                 movea.l  (a0), a0
  000B64  1028000d             move.b   $d(a0), d0
  000B68  0280000000ff         andi.l   #$ff, d0
  000B6E  b0aefec6             cmp.l    -$13a(a6), d0
  000B72  6300003c             bls.w    loc_0BB0
  000B76  206efed2             movea.l  -$12e(a6), a0
  000B7A  2050                 movea.l  (a0), a0
  000B7C  202efec6             move.l   -$13a(a6), d0
  000B80  e588                 lsl.l    #$2, d0
  000B82  d1c0                 adda.l   d0, a0
  000B84  20280010             move.l   $10(a0), d0
  000B88  486efee6             pea.l    -$11a(a6)
  000B8C  221f                 move.l   (a7)+, d1
  000B8E  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  000B92  122efee6             move.b   -$11a(a6), d1
  000B96  4881                 ext.w    d1
  000B98  48c1                 ext.l    d1
  000B9A  486efee7             pea.l    -$119(a6)
  000B9E  201f                 move.l   (a7)+, d0
  000BA0  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000BA4  7020                 moveq    #$20, d0
  000BA6  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000BAA  52aefec6             addq.l   #$1, -$13a(a6)
  000BAE  60ae                 bra.b    loc_0B5E

loc_0BB0:
  000BB0  41fa0250             lea.l    $e02(pc), a0
  000BB4  2008                 move.l   a0, d0
  000BB6  7207                 moveq    #$7, d1
  000BB8  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80

loc_0BBC:
  000BBC  322efff0             move.w   -$10(a6), d1
  000BC0  48c1                 ext.l    d1
  000BC2  206dedc2             movea.l  -$123e(a5), a0
  000BC6  2050                 movea.l  (a0), a0
  000BC8  20680050             movea.l  $50(a0), a0
  000BCC  2050                 movea.l  (a0), a0
  000BCE  d0eefff2             adda.w   -$e(a6), a0
  000BD2  2008                 move.l   a0, d0
  000BD4  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80

loc_0BD8:
  000BD8  206dedc2             movea.l  -$123e(a5), a0
  000BDC  2050                 movea.l  (a0), a0
  000BDE  20680050             movea.l  $50(a0), a0
  000BE2  a02a                 _HUnlock                                 ; trap $A02A
  000BE4  700d                 moveq    #$d, d0
  000BE6  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000BEA  082d0006edec         btst.b   #$6, -$1214(a5)
  000BF0  67000054             beq.w    loc_0C46
  000BF4  206efed2             movea.l  -$12e(a6), a0
  000BF8  2050                 movea.l  (a0), a0
  000BFA  1028000c             move.b   $c(a0), d0
  000BFE  4efa0038             jmp      loc_0C38(pc)

loc_0C02:
  000C02  202efed2             move.l   -$12e(a6), d0
  000C06  4ebaf8e4             jsr      sub_04EC(pc)
  000C0A  2d40fece             move.l   d0, -$132(a6)
  000C0E  4efa0036             jmp      loc_0C46(pc)

loc_0C12:
  000C12  202efed2             move.l   -$12e(a6), d0
  000C16  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000C1A  2d40fece             move.l   d0, -$132(a6)
  000C1E  4ead0a5a             jsr      $a5a(a5)                        ; -> CODE 45 JT327
  000C22  2d40fece             move.l   d0, -$132(a6)
  000C26  486efed2             pea.l    -$12e(a6)
  000C2A  201f                 move.l   (a7)+, d0
  000C2C  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000C30  2d40fece             move.l   d0, -$132(a6)
  000C34  4efa0010             jmp      loc_0C46(pc)

loc_0C38:
  000C38  0c00000c             cmpi.b   #$c, d0
  000C3C  67c4                 beq.b    loc_0C02
  000C3E  0c00000e             cmpi.b   #$e, d0
  000C42  67be                 beq.b    loc_0C02
  000C44  60cc                 bra.b    loc_0C12

loc_0C46:
  000C46  4280                 clr.l    d0
  000C48  72ff                 moveq    #$ff, d1
  000C4A  486efea6             pea.l    -$15a(a6)
  000C4E  241f                 move.l   (a7)+, d2
  000C50  262dedc2             move.l   -$123e(a5), d3
  000C54  4ead040a             jsr      $40a(a5)                        ; -> CODE 9 JT125
  000C58  4a40                 tst.w    d0
  000C5A  6700002e             beq.w    loc_0C8A
  000C5E  70ff                 moveq    #$ff, d0
  000C60  486efea6             pea.l    -$15a(a6)
  000C64  221f                 move.l   (a7)+, d1
  000C66  242dedc2             move.l   -$123e(a5), d2
  000C6A  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  000C6E  4a40                 tst.w    d0
  000C70  67000018             beq.w    loc_0C8A
  000C74  082d0003edec         btst.b   #$3, -$1214(a5)
  000C7A  6700000a             beq.w    loc_0C86
  000C7E  4ebaf67a             jsr      sub_02FA(pc)
  000C82  4ebaf532             jsr      sub_01B6(pc)

loc_0C86:
  000C86  6000fdfc             bra.w    loc_0A84

loc_0C8A:
  000C8A  4ebaf4dc             jsr      sub_0168(pc)

loc_0C8E:
  000C8E  202dedc2             move.l   -$123e(a5), d0
  000C92  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  000C96  2f2efff4             move.l   -$c(a6), -(a7)
  000C9A  a983                 _DisposeDialog                           ; trap $A983
  000C9C  41edf130             lea.l    -$ed0(a5), a0
  000CA0  302df12e             move.w   -$ed2(a5), d0
  000CA4  c1fc019a             muls.w   #$19a, d0
  000CA8  d1c0                 adda.l   d0, a0
  000CAA  216efe9a00ac         move.l   -$166(a6), $ac(a0)
  000CB0  41edf130             lea.l    -$ed0(a5), a0
  000CB4  302df12e             move.w   -$ed2(a5), d0
  000CB8  c1fc019a             muls.w   #$19a, d0
  000CBC  d1c0                 adda.l   d0, a0
  000CBE  216effe600d0         move.l   -$1a(a6), $d0(a0)
  000CC4  202efece             move.l   -$132(a6), d0
  000CC8  6000faac             bra.w    loc_0776
  000CCC  285f                 movea.l  (a7)+, a4
  000CCE  241f                 move.l   (a7)+, d2
  000CD0  221f                 move.l   (a7)+, d1
  000CD2  201f                 move.l   (a7)+, d0
  000CD4  2f0c                 move.l   a4, -(a7)
  000CD6  4eba000c             jsr      sub_0CE4(pc)
  000CDA  3f400004             move.w   d0, $4(a7)
  000CDE  4e75                 rts
  000CE0  6000fa94             bra.w    loc_0776

sub_0CE4:
  000CE4  4e56ffb2             link.w   a6, #$ffb2
  000CE8  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  000CEE  206efff0             movea.l  -$10(a6), a0
  000CF2  3010                 move.w   (a0), d0
  000CF4  4efa00f0             jmp      loc_0DE6(pc)

loc_0CF8:
  000CF8  206efff0             movea.l  -$10(a6), a0
  000CFC  20280002             move.l   $2(a0), d0
  000D00  0280000000ff         andi.l   #$ff, d0
  000D06  4efa003e             jmp      loc_0D46(pc)

loc_0D0A:
  000D0A  202dedc2             move.l   -$123e(a5), d0
  000D0E  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  000D12  4a80                 tst.l    d0
  000D14  66000012             bne.w    loc_0D28
  000D18  3f3c0001             move.w   #$1, -(a7)
  000D1C  a9c8                 _SysBeep                                 ; trap $A9C8
  000D1E  206efff4             movea.l  -$c(a6), a0
  000D22  4250                 clr.w    (a0)
  000D24  4efa000a             jmp      loc_0D30(pc)

loc_0D28:
  000D28  206efff4             movea.l  -$c(a6), a0
  000D2C  30bc0001             move.w   #$1, (a0)

loc_0D30:
  000D30  70ff                 moveq    #$ff, d0

loc_0D32:
  000D32  4e5e                 unlk     a6
  000D34  4e75                 rts

loc_0D36:
  000D36  206efff4             movea.l  -$c(a6), a0
  000D3A  30bc0028             move.w   #$28, (a0)
  000D3E  70ff                 moveq    #$ff, d0
  000D40  60f0                 bra.b    loc_0D32
  000D42  4efa0012             jmp      loc_0D56(pc)

loc_0D46:
  000D46  0680fffffffd         addi.l   #$fffffffd, d0
  000D4C  67bc                 beq.b    loc_0D0A
  000D4E  5d80                 subq.l   #$6, d0
  000D50  67e4                 beq.b    loc_0D36
  000D52  5980                 subq.l   #$4, d0
  000D54  67b4                 beq.b    loc_0D0A

loc_0D56:
  000D56  4efa009e             jmp      loc_0DF6(pc)

loc_0D5A:
  000D5A  206efff0             movea.l  -$10(a6), a0
  000D5E  2d68000affda         move.l   $a(a0), -$26(a6)
  000D64  486effda             pea.l    -$26(a6)
  000D68  a871                 _GlobalToLocal                           ; trap $A871
  000D6A  2f2effec             move.l   -$14(a6), -(a7)
  000D6E  3f3c0003             move.w   #$3, -(a7)
  000D72  486effea             pea.l    -$16(a6)
  000D76  486effe6             pea.l    -$1a(a6)
  000D7A  486effde             pea.l    -$22(a6)
  000D7E  a98d                 _GetDialogItem                           ; trap $A98D
  000D80  4227                 clr.b    -(a7)
  000D82  2f2effda             move.l   -$26(a6), -(a7)
  000D86  486effde             pea.l    -$22(a6)
  000D8A  a8ad                 _PtInRect                                ; trap $A8AD
  000D8C  101f                 move.b   (a7)+, d0
  000D8E  4a00                 tst.b    d0
  000D90  6700004c             beq.w    loc_0DDE
  000D94  206efff0             movea.l  -$10(a6), a0
  000D98  3228000e             move.w   $e(a0), d1
  000D9C  48c1                 ext.l    d1
  000D9E  202effda             move.l   -$26(a6), d0
  000DA2  242dedc2             move.l   -$123e(a5), d2
  000DA6  4ead03f2             jsr      $3f2(a5)                        ; -> CODE 9 JT122
  000DAA  2f2effec             move.l   -$14(a6), -(a7)
  000DAE  3f3c0001             move.w   #$1, -(a7)
  000DB2  486effea             pea.l    -$16(a6)
  000DB6  486effe6             pea.l    -$1a(a6)
  000DBA  486effde             pea.l    -$22(a6)
  000DBE  a98d                 _GetDialogItem                           ; trap $A98D
  000DC0  2f2effe6             move.l   -$1a(a6), -(a7)
  000DC4  202dedc2             move.l   -$123e(a5), d0
  000DC8  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  000DCC  4a80                 tst.l    d0
  000DCE  6704                 beq.b    loc_0DD4
  000DD0  4200                 clr.b    d0
  000DD2  6004                 bra.b    loc_0DD8

loc_0DD4:
  000DD4  103c00ff             move.b   #$ff, d0

loc_0DD8:
  000DD8  4880                 ext.w    d0
  000DDA  3f00                 move.w   d0, -(a7)
  000DDC  a95d                 _HiliteControl                           ; trap $A95D

loc_0DDE:
  000DDE  4efa0016             jmp      loc_0DF6(pc)
  000DE2  4efa0012             jmp      loc_0DF6(pc)

loc_0DE6:
  000DE6  0c400001             cmpi.w   #$1, d0
  000DEA  6700ff6e             beq.w    loc_0D5A
  000DEE  0c400003             cmpi.w   #$3, d0
  000DF2  6700ff04             beq.w    loc_0CF8

loc_0DF6:
  000DF6  4280                 clr.l    d0
  000DF8  6000ff38             bra.w    loc_0D32
  000DFC  5061                 addq.w   #$8, -(a1)
  000DFE  6765                 beq.b    $e65
  000E00  00000d20             ori.b    #$20, d0
  000E04  2020                 move.l   -(a0), d0
  000E06  2020                 move.l   -(a0), d0
  000E08  2000                 move.l   d0, d0
