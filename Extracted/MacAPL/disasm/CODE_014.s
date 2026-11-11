; CODE 14  (7756 bytes; first jump-table entry at A5+$04F8, 10 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT156:
  000000  4e56ffc8             link.w   a6, #$ffc8
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  41edf130             lea.l    -$ed0(a5), a0
  00000C  302df12e             move.w   -$ed2(a5), d0
  000010  c1fc019a             muls.w   #$19a, d0
  000014  d1c0                 adda.l   d0, a0
  000016  2d68012efff4         move.l   $12e(a0), -$c(a6)
  00001C  2e2efff4             move.l   -$c(a6), d7
  000020  6700000c             beq.w    loc_002E
  000024  2f2efff4             move.l   -$c(a6), -(a7)
  000028  a91f                 _SelectWindow                            ; trap $A91F

loc_002A:
  00002A  4e5e                 unlk     a6
  00002C  4e75                 rts

loc_002E:
  00002E  42a7                 clr.l    -(a7)
  000030  3f3c0146             move.w   #$146, -(a7)
  000034  42a7                 clr.l    -(a7)
  000036  2f3cffffffff         move.l   #$ffffffff, -(a7)
  00003C  a9bd                 _GetNewWindow                            ; trap $A9BD
  00003E  205f                 movea.l  (a7)+, a0
  000040  2d48fff4             move.l   a0, -$c(a6)
  000044  41edf130             lea.l    -$ed0(a5), a0
  000048  302df12e             move.w   -$ed2(a5), d0
  00004C  c1fc019a             muls.w   #$19a, d0
  000050  d1c0                 adda.l   d0, a0
  000052  216efff4012e         move.l   -$c(a6), $12e(a0)
  000058  206efff4             movea.l  -$c(a6), a0
  00005C  317c0082006c         move.w   #$82, $6c(a0)
  000062  2f2efff4             move.l   -$c(a6), -(a7)
  000066  302df12e             move.w   -$ed2(a5), d0
  00006A  48c0                 ext.l    d0
  00006C  2f00                 move.l   d0, -(a7)
  00006E  a918                 _SetWRefCon                              ; trap $A918
  000070  42a7                 clr.l    -(a7)
  000072  3f3c0141             move.w   #$141, -(a7)
  000076  2f2efff4             move.l   -$c(a6), -(a7)
  00007A  a9be                 _GetNewControl                           ; trap $A9BE
  00007C  205f                 movea.l  (a7)+, a0
  00007E  43edf130             lea.l    -$ed0(a5), a1
  000082  302df12e             move.w   -$ed2(a5), d0
  000086  c1fc019a             muls.w   #$19a, d0
  00008A  d3c0                 adda.l   d0, a1
  00008C  23480132             move.l   a0, $132(a1)
  000090  2f2efff4             move.l   -$c(a6), -(a7)
  000094  a873                 _SetPort                                 ; trap $A873
  000096  3f3c00f2             move.w   #$f2, -(a7)
  00009A  a887                 _TextFont                                ; trap $A887
  00009C  42a7                 clr.l    -(a7)
  00009E  3f3c0149             move.w   #$149, -(a7)
  0000A2  a9ba                 _GetString                               ; trap $A9BA
  0000A4  205f                 movea.l  (a7)+, a0
  0000A6  2d48fff0             move.l   a0, -$10(a6)
  0000AA  206efff0             movea.l  -$10(a6), a0
  0000AE  a029                 _HLock                                   ; trap $A029
  0000B0  2f2dee12             move.l   -$11ee(a5), -(a7)
  0000B4  3f3c0001             move.w   #$1, -(a7)
  0000B8  206efff0             movea.l  -$10(a6), a0
  0000BC  2f10                 move.l   (a0), -(a7)
  0000BE  a947                 _SetMenuItemText                         ; trap $A947
  0000C0  206efff0             movea.l  -$10(a6), a0
  0000C4  a02a                 _HUnlock                                 ; trap $A02A
  0000C6  2f2efff0             move.l   -$10(a6), -(a7)
  0000CA  a9a3                 _ReleaseResource                         ; trap $A9A3
  0000CC  6000ff5c             bra.w    loc_002A

JT158:
  0000D0  4e56ffb0             link.w   a6, #$ffb0
  0000D4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0000DA  486effe0             pea.l    -$20(a6)
  0000DE  a874                 _GetPort                                 ; trap $A874
  0000E0  2f2efff4             move.l   -$c(a6), -(a7)
  0000E4  a873                 _SetPort                                 ; trap $A873
  0000E6  302df12e             move.w   -$ed2(a5), d0
  0000EA  48c0                 ext.l    d0
  0000EC  2d40ffec             move.l   d0, -$14(a6)
  0000F0  42a7                 clr.l    -(a7)
  0000F2  2f2efff4             move.l   -$c(a6), -(a7)
  0000F6  a917                 _GetWRefCon                              ; trap $A917
  0000F8  201f                 move.l   (a7)+, d0
  0000FA  3b40f12e             move.w   d0, -$ed2(a5)
  0000FE  486effe8             pea.l    -$18(a6)
  000102  201f                 move.l   (a7)+, d0
  000104  4281                 clr.l    d1
  000106  7401                 moveq    #$1, d2
  000108  7601                 moveq    #$1, d3
  00010A  4284                 clr.l    d4
  00010C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000110  2d40fff0             move.l   d0, -$10(a6)
  000114  206effe8             movea.l  -$18(a6), a0
  000118  2050                 movea.l  (a0), a0
  00011A  42a80010             clr.l    $10(a0)
  00011E  202effe8             move.l   -$18(a6), d0
  000122  4ead083a             jsr      $83a(a5)                        ; -> CODE 23 JT259
  000126  206effe8             movea.l  -$18(a6), a0
  00012A  a029                 _HLock                                   ; trap $A029
  00012C  206effe8             movea.l  -$18(a6), a0
  000130  2050                 movea.l  (a0), a0
  000132  226effe8             movea.l  -$18(a6), a1
  000136  2251                 movea.l  (a1), a1
  000138  1029000d             move.b   $d(a1), d0
  00013C  e508                 lsl.b    #$2, d0
  00013E  024000ff             andi.w   #$ff, d0
  000142  02800000ffff         andi.l   #$ffff, d0
  000148  d1c0                 adda.l   d0, a0
  00014A  d1fc00000010         adda.l   #$10, a0
  000150  2d48ffe4             move.l   a0, -$1c(a6)
  000154  206efff4             movea.l  -$c(a6), a0
  000158  2d680010ffd8         move.l   $10(a0), -$28(a6)
  00015E  2d680014ffdc         move.l   $14(a0), -$24(a6)
  000164  066e0010ffd8         addi.w   #$10, -$28(a6)
  00016A  2f2effe4             move.l   -$1c(a6), -(a7)
  00016E  206effe8             movea.l  -$18(a6), a0
  000172  2050                 movea.l  (a0), a0
  000174  2f280010             move.l   $10(a0), -(a7)
  000178  486effd8             pea.l    -$28(a6)
  00017C  4267                 clr.w    -(a7)
  00017E  a9ce                 _TETextBox                               ; trap $A9CE
  000180  202effe8             move.l   -$18(a6), d0
  000184  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000188  4267                 clr.w    -(a7)
  00018A  41edf130             lea.l    -$ed0(a5), a0
  00018E  302df12e             move.w   -$ed2(a5), d0
  000192  c1fc019a             muls.w   #$19a, d0
  000196  d1c0                 adda.l   d0, a0
  000198  2f280132             move.l   $132(a0), -(a7)
  00019C  a960                 _GetControlValue                         ; trap $A960
  00019E  301f                 move.w   (a7)+, d0
  0001A0  48c0                 ext.l    d0
  0001A2  2040                 movea.l  d0, a0
  0001A4  a03b                 _Delay                                   ; trap $A03B
  0001A6  2f2effe0             move.l   -$20(a6), -(a7)
  0001AA  a873                 _SetPort                                 ; trap $A873
  0001AC  3b6effeef12e         move.w   -$12(a6), -$ed2(a5)
  0001B2  4e5e                 unlk     a6
  0001B4  4e75                 rts

JT163:
  0001B6  4e56ffc4             link.w   a6, #$ffc4
  0001BA  2d4efffc             move.l   a6, -$4(a6)
  0001BE  42a7                 clr.l    -(a7)
  0001C0  a924                 _FrontWindow                             ; trap $A924
  0001C2  205f                 movea.l  (a7)+, a0
  0001C4  2d48fff4             move.l   a0, -$c(a6)
  0001C8  206efff4             movea.l  -$c(a6), a0
  0001CC  3028006c             move.w   $6c(a0), d0
  0001D0  4efa0014             jmp      loc_01E6(pc)

loc_01D4:
  0001D4  4efa001e             jmp      loc_01F4(pc)

loc_01D8:
  0001D8  3f3c0001             move.w   #$1, -(a7)
  0001DC  a9c8                 _SysBeep                                 ; trap $A9C8

loc_01DE:
  0001DE  4e5e                 unlk     a6
  0001E0  4e75                 rts
  0001E2  4efa0010             jmp      loc_01F4(pc)

loc_01E6:
  0001E6  0c400080             cmpi.w   #$80, d0
  0001EA  67e8                 beq.b    loc_01D4
  0001EC  0c400082             cmpi.w   #$82, d0
  0001F0  67e2                 beq.b    loc_01D4
  0001F2  60e4                 bra.b    loc_01D8

loc_01F4:
  0001F4  42a7                 clr.l    -(a7)
  0001F6  2f2efff4             move.l   -$c(a6), -(a7)
  0001FA  a917                 _GetWRefCon                              ; trap $A917
  0001FC  201f                 move.l   (a7)+, d0
  0001FE  2d40fff0             move.l   d0, -$10(a6)
  000202  41edf130             lea.l    -$ed0(a5), a0
  000206  202efff0             move.l   -$10(a6), d0
  00020A  223c0000019a         move.l   #$19a, d1
  000210  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000214  d1c1                 adda.l   d1, a0
  000216  2d68012efff4         move.l   $12e(a0), -$c(a6)
  00021C  2e2efff4             move.l   -$c(a6), d7
  000220  66000004             bne.w    loc_0226
  000224  60b8                 bra.b    loc_01DE

loc_0226:
  000226  2f2efff4             move.l   -$c(a6), -(a7)
  00022A  a914                 _DisposeWindow                           ; trap $A914
  00022C  41edf130             lea.l    -$ed0(a5), a0
  000230  202efff0             move.l   -$10(a6), d0
  000234  223c0000019a         move.l   #$19a, d1
  00023A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00023E  d1c1                 adda.l   d1, a0
  000240  42a8012e             clr.l    $12e(a0)
  000244  42a7                 clr.l    -(a7)
  000246  3f3c0148             move.w   #$148, -(a7)
  00024A  a9ba                 _GetString                               ; trap $A9BA
  00024C  205f                 movea.l  (a7)+, a0
  00024E  2d48ffec             move.l   a0, -$14(a6)
  000252  206effec             movea.l  -$14(a6), a0
  000256  a029                 _HLock                                   ; trap $A029
  000258  2f2dee12             move.l   -$11ee(a5), -(a7)
  00025C  3f3c0001             move.w   #$1, -(a7)
  000260  206effec             movea.l  -$14(a6), a0
  000264  2f10                 move.l   (a0), -(a7)
  000266  a947                 _SetMenuItemText                         ; trap $A947
  000268  206effec             movea.l  -$14(a6), a0
  00026C  a02a                 _HUnlock                                 ; trap $A02A
  00026E  2f2effec             move.l   -$14(a6), -(a7)
  000272  a9a3                 _ReleaseResource                         ; trap $A9A3
  000274  6000ff68             bra.w    loc_01DE

JT160:
  000278  4e56ffd0             link.w   a6, #$ffd0
  00027C  2d4efffc             move.l   a6, -$4(a6)
  000280  7004                 moveq    #$4, d0
  000282  4eba1710             jsr      sub_1994(pc)
  000286  4e5e                 unlk     a6
  000288  4e75                 rts

JT157:
  00028A  4e56ffd0             link.w   a6, #$ffd0
  00028E  2d4efffc             move.l   a6, -$4(a6)
  000292  7003                 moveq    #$3, d0
  000294  4eba16fe             jsr      sub_1994(pc)
  000298  4e5e                 unlk     a6
  00029A  4e75                 rts

JT161:
  00029C  4e56ffd0             link.w   a6, #$ffd0
  0002A0  2d4efffc             move.l   a6, -$4(a6)
  0002A4  7005                 moveq    #$5, d0
  0002A6  4eba16ec             jsr      sub_1994(pc)
  0002AA  4e5e                 unlk     a6
  0002AC  4e75                 rts

JT155:
  0002AE  4e56fe7a             link.w   a6, #$fe7a
  0002B2  2d4efffc             move.l   a6, -$4(a6)
  0002B6  42a7                 clr.l    -(a7)
  0002B8  a924                 _FrontWindow                             ; trap $A924
  0002BA  205f                 movea.l  (a7)+, a0
  0002BC  2d48fff0             move.l   a0, -$10(a6)
  0002C0  206efff0             movea.l  -$10(a6), a0
  0002C4  0c680080006c         cmpi.w   #$80, $6c(a0)
  0002CA  6700000c             beq.w    loc_02D8
  0002CE  3f3c0001             move.w   #$1, -(a7)
  0002D2  a9c8                 _SysBeep                                 ; trap $A9C8

loc_02D4:
  0002D4  4e5e                 unlk     a6
  0002D6  4e75                 rts

loc_02D8:
  0002D8  41edf130             lea.l    -$ed0(a5), a0
  0002DC  302df12e             move.w   -$ed2(a5), d0
  0002E0  c1fc019a             muls.w   #$19a, d0
  0002E4  d1c0                 adda.l   d0, a0
  0002E6  2e28012a             move.l   $12a(a0), d7
  0002EA  6d00000a             blt.w    loc_02F6
  0002EE  3f3c0001             move.w   #$1, -(a7)
  0002F2  a9c8                 _SysBeep                                 ; trap $A9C8
  0002F4  60de                 bra.b    loc_02D4

loc_02F6:
  0002F6  42a7                 clr.l    -(a7)
  0002F8  2f2efff0             move.l   -$10(a6), -(a7)
  0002FC  a917                 _GetWRefCon                              ; trap $A917
  0002FE  201f                 move.l   (a7)+, d0
  000300  3b40f12e             move.w   d0, -$ed2(a5)
  000304  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  000308  41edf130             lea.l    -$ed0(a5), a0
  00030C  302df12e             move.w   -$ed2(a5), d0
  000310  c1fc019a             muls.w   #$19a, d0
  000314  d1c0                 adda.l   d0, a0
  000316  2f280004             move.l   $4(a0), -(a7)
  00031A  486efee6             pea.l    -$11a(a6)
  00031E  a919                 _GetWTitle                               ; trap $A919
  000320  486efee6             pea.l    -$11a(a6)
  000324  487a1b1e             pea.l    $1e44(pc)
  000328  487a1b1a             pea.l    $1e44(pc)
  00032C  487a1b16             pea.l    $1e44(pc)
  000330  a98b                 _ParamText                               ; trap $A98B
  000332  a850                 _InitCursor                              ; trap $A850
  000334  42a7                 clr.l    -(a7)
  000336  3f3c014b             move.w   #$14b, -(a7)
  00033A  42a7                 clr.l    -(a7)
  00033C  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000342  a97c                 _GetNewDialog                            ; trap $A97C
  000344  205f                 movea.l  (a7)+, a0
  000346  2d48fff4             move.l   a0, -$c(a6)
  00034A  2f2efff4             move.l   -$c(a6), -(a7)
  00034E  3f3c0007             move.w   #$7, -(a7)
  000352  486effec             pea.l    -$14(a6)
  000356  486efec6             pea.l    -$13a(a6)
  00035A  486efede             pea.l    -$122(a6)
  00035E  a98d                 _GetDialogItem                           ; trap $A98D
  000360  2f2efff4             move.l   -$c(a6), -(a7)
  000364  3f3c0008             move.w   #$8, -(a7)
  000368  486effec             pea.l    -$14(a6)
  00036C  486efec2             pea.l    -$13e(a6)
  000370  486efede             pea.l    -$122(a6)
  000374  a98d                 _GetDialogItem                           ; trap $A98D
  000376  2f2efff4             move.l   -$c(a6), -(a7)
  00037A  3f3c0001             move.w   #$1, -(a7)
  00037E  486effec             pea.l    -$14(a6)
  000382  486efebe             pea.l    -$142(a6)
  000386  486efede             pea.l    -$122(a6)
  00038A  a98d                 _GetDialogItem                           ; trap $A98D
  00038C  2f2efec6             move.l   -$13a(a6), -(a7)
  000390  3f3c0001             move.w   #$1, -(a7)
  000394  a963                 _SetControlValue                         ; trap $A963
  000396  2d7cfffffffffeca     move.l   #$ffffffff, -$136(a6)
  00039E  2f2efebe             move.l   -$142(a6), -(a7)
  0003A2  3f3c00ff             move.w   #$ff, -(a7)
  0003A6  a95d                 _HiliteControl                           ; trap $A95D
  0003A8  2f2efff4             move.l   -$c(a6), -(a7)
  0003AC  a873                 _SetPort                                 ; trap $A873
  0003AE  2f2efff4             move.l   -$c(a6), -(a7)
  0003B2  3f3c0005             move.w   #$5, -(a7)
  0003B6  486effec             pea.l    -$14(a6)
  0003BA  486efece             pea.l    -$132(a6)
  0003BE  486efede             pea.l    -$122(a6)
  0003C2  a98d                 _GetDialogItem                           ; trap $A98D
  0003C4  046e000ffee4         subi.w   #$f, -$11c(a6)
  0003CA  486efed6             pea.l    -$12a(a6)
  0003CE  4267                 clr.w    -(a7)
  0003D0  4267                 clr.w    -(a7)
  0003D2  3f3c0001             move.w   #$1, -(a7)
  0003D6  4267                 clr.w    -(a7)
  0003D8  a8a7                 _SetRect                                 ; trap $A8A7
  0003DA  3d7c00c8febc         move.w   #$c8, -$144(a6)
  0003E0  3d7c0010feba         move.w   #$10, -$146(a6)
  0003E6  2f3cffffffff         move.l   #$ffffffff, -(a7)
  0003EC  42a7                 clr.l    -(a7)
  0003EE  486efede             pea.l    -$122(a6)
  0003F2  201f                 move.l   (a7)+, d0
  0003F4  486efed6             pea.l    -$12a(a6)
  0003F8  221f                 move.l   (a7)+, d1
  0003FA  242efeba             move.l   -$146(a6), d2
  0003FE  4283                 clr.l    d3
  000400  282efff4             move.l   -$c(a6), d4
  000404  7aff                 moveq    #$ff, d5
  000406  4286                 clr.l    d6
  000408  4ead038a             jsr      $38a(a5)                        ; -> CODE 9 JT109
  00040C  504f                 addq.w   #$8, a7
  00040E  2b48edc2             move.l   a0, -$123e(a5)
  000412  206dedc2             movea.l  -$123e(a5), a0
  000416  2050                 movea.l  (a0), a0
  000418  002800800024         ori.b    #$80, $24(a0)
  00041E  2f2efff4             move.l   -$c(a6), -(a7)
  000422  3f3c0005             move.w   #$5, -(a7)
  000426  486effec             pea.l    -$14(a6)
  00042A  486efece             pea.l    -$132(a6)
  00042E  486efede             pea.l    -$122(a6)
  000432  a98d                 _GetDialogItem                           ; trap $A98D
  000434  486efede             pea.l    -$122(a6)
  000438  3f3cffff             move.w   #$ffff, -(a7)
  00043C  3f3cffff             move.w   #$ffff, -(a7)
  000440  a8a9                 _InsetRect                               ; trap $A8A9
  000442  486efede             pea.l    -$122(a6)
  000446  a8a1                 _FrameRect                               ; trap $A8A1
  000448  2f2efff4             move.l   -$c(a6), -(a7)
  00044C  3f3c0001             move.w   #$1, -(a7)
  000450  486effec             pea.l    -$14(a6)
  000454  486efece             pea.l    -$132(a6)
  000458  486efede             pea.l    -$122(a6)
  00045C  a98d                 _GetDialogItem                           ; trap $A98D
  00045E  486efede             pea.l    -$122(a6)
  000462  3f3cfffc             move.w   #$fffc, -(a7)
  000466  3f3cfffc             move.w   #$fffc, -(a7)
  00046A  a8a9                 _InsetRect                               ; trap $A8A9
  00046C  3f3c0003             move.w   #$3, -(a7)
  000470  3f3c0003             move.w   #$3, -(a7)
  000474  a89b                 _PenSize                                 ; trap $A89B
  000476  486efede             pea.l    -$122(a6)
  00047A  3f3c0010             move.w   #$10, -(a7)
  00047E  3f3c0010             move.w   #$10, -(a7)
  000482  a8b0                 _FrameRoundRect                          ; trap $A8B0
  000484  a89e                 _PenNormal                               ; trap $A89E
  000486  2f2efff4             move.l   -$c(a6), -(a7)
  00048A  3f3c0005             move.w   #$5, -(a7)
  00048E  486effec             pea.l    -$14(a6)
  000492  486efece             pea.l    -$132(a6)
  000496  486efede             pea.l    -$122(a6)
  00049A  a98d                 _GetDialogItem                           ; trap $A98D

loc_049C:
  00049C  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0004A0  4280                 clr.l    d0
  0004A2  4281                 clr.l    d1
  0004A4  242dedc2             move.l   -$123e(a5), d2
  0004A8  4ead0362             jsr      $362(a5)                        ; -> CODE 9 JT104
  0004AC  4280                 clr.l    d0
  0004AE  222dedc2             move.l   -$123e(a5), d1
  0004B2  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  0004B6  2e2efeca             move.l   -$136(a6), d7
  0004BA  6706                 beq.b    loc_04C2
  0004BC  123c0001             move.b   #$1, d1
  0004C0  6004                 bra.b    loc_04C6

loc_04C2:
  0004C2  123c0002             move.b   #$2, d1

loc_04C6:
  0004C6  4881                 ext.w    d1
  0004C8  48c1                 ext.l    d1
  0004CA  202dedc2             move.l   -$123e(a5), d0
  0004CE  4eba11b6             jsr      JT162(pc)
  0004D2  2d40feae             move.l   d0, -$152(a6)
  0004D6  70ff                 moveq    #$ff, d0
  0004D8  222dedc2             move.l   -$123e(a5), d1
  0004DC  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  0004E0  486efede             pea.l    -$122(a6)
  0004E4  a928                 _InvalRect                               ; trap $A928
  0004E6  426efeba             clr.w    -$146(a6)
  0004EA  426efebc             clr.w    -$144(a6)
  0004EE  202efeba             move.l   -$146(a6), d0
  0004F2  222dedc2             move.l   -$123e(a5), d1
  0004F6  4ead0402             jsr      $402(a5)                        ; -> CODE 9 JT124
  0004FA  206efff4             movea.l  -$c(a6), a0
  0004FE  20280076             move.l   $76(a0), d0
  000502  222dedc2             move.l   -$123e(a5), d1
  000506  4ead03b2             jsr      $3b2(a5)                        ; -> CODE 9 JT114
  00050A  70ff                 moveq    #$ff, d0
  00050C  4281                 clr.l    d1
  00050E  242dedc2             move.l   -$123e(a5), d2
  000512  4ead03e2             jsr      $3e2(a5)                        ; -> CODE 9 JT120
  000516  2e2efeae             move.l   -$152(a6), d7
  00051A  6600003e             bne.w    loc_055A
  00051E  42a7                 clr.l    -(a7)
  000520  3f3c0154             move.w   #$154, -(a7)
  000524  a9ba                 _GetString                               ; trap $A9BA
  000526  205f                 movea.l  (a7)+, a0
  000528  2d48ffe6             move.l   a0, -$1a(a6)
  00052C  206effe6             movea.l  -$1a(a6), a0
  000530  a029                 _HLock                                   ; trap $A029
  000532  302efee0             move.w   -$120(a6), d0
  000536  5840                 addq.w   #$4, d0
  000538  3f00                 move.w   d0, -(a7)
  00053A  302efede             move.w   -$122(a6), d0
  00053E  06400010             addi.w   #$10, d0
  000542  3f00                 move.w   d0, -(a7)
  000544  a893                 _MoveTo                                  ; trap $A893
  000546  206effe6             movea.l  -$1a(a6), a0
  00054A  2f10                 move.l   (a0), -(a7)
  00054C  a884                 _DrawString                              ; trap $A884
  00054E  206effe6             movea.l  -$1a(a6), a0
  000552  a02a                 _HUnlock                                 ; trap $A02A
  000554  206effe6             movea.l  -$1a(a6), a0
  000558  a049                 _HPurge                                  ; trap $A049

loc_055A:
  00055A  a850                 _InitCursor                              ; trap $A850

loc_055C:
  00055C  2e2efece             move.l   -$132(a6), d7
  000560  6700005a             beq.w    loc_05BC
  000564  2e2efece             move.l   -$132(a6), d7
  000568  6d0a                 blt.b    loc_0574
  00056A  0cae00000024fece     cmpi.l   #$24, -$132(a6)
  000572  6f06                 ble.b    loc_057A

loc_0574:
  000574  103c0001             move.b   #$1, d0
  000578  6002                 bra.b    loc_057C

loc_057A:
  00057A  4200                 clr.b    d0

loc_057C:
  00057C  4a00                 tst.b    d0
  00057E  6700000a             beq.w    loc_058A
  000582  2d7c00000001fece     move.l   #$1, -$132(a6)

loc_058A:
  00058A  486efee6             pea.l    -$11a(a6)
  00058E  201f                 move.l   (a7)+, d0
  000590  223c00000153         move.l   #$153, d1
  000596  242efece             move.l   -$132(a6), d2
  00059A  4ead0392             jsr      $392(a5)                        ; -> CODE 9 JT110
  00059E  486efee6             pea.l    -$11a(a6)
  0005A2  487a18a0             pea.l    $1e44(pc)
  0005A6  487a189c             pea.l    $1e44(pc)
  0005AA  487a1898             pea.l    $1e44(pc)
  0005AE  a98b                 _ParamText                               ; trap $A98B
  0005B0  4267                 clr.w    -(a7)
  0005B2  3f3c0158             move.w   #$158, -(a7)
  0005B6  42a7                 clr.l    -(a7)
  0005B8  a985                 _Alert                                   ; trap $A985
  0005BA  301f                 move.w   (a7)+, d0

loc_05BC:
  0005BC  487a02ec             pea.l    $8aa(pc)
  0005C0  486effee             pea.l    -$12(a6)
  0005C4  a991                 _ModalDialog                             ; trap $A991
  0005C6  302effee             move.w   -$12(a6), d0
  0005CA  4efa00b4             jmp      loc_0680(pc)

loc_05CE:
  0005CE  4efa00d6             jmp      loc_06A6(pc)

loc_05D2:
  0005D2  202dedc2             move.l   -$123e(a5), d0
  0005D6  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  0005DA  2f2efff4             move.l   -$c(a6), -(a7)
  0005DE  a983                 _DisposeDialog                           ; trap $A983
  0005E0  6000fcf2             bra.w    loc_02D4

loc_05E4:
  0005E4  2e2efeca             move.l   -$136(a6), d7
  0005E8  66000020             bne.w    loc_060A
  0005EC  2d7cfffffffffeca     move.l   #$ffffffff, -$136(a6)
  0005F4  2f2efec6             move.l   -$13a(a6), -(a7)
  0005F8  3f3c0001             move.w   #$1, -(a7)
  0005FC  a963                 _SetControlValue                         ; trap $A963
  0005FE  2f2efec2             move.l   -$13e(a6), -(a7)
  000602  4267                 clr.w    -(a7)
  000604  a963                 _SetControlValue                         ; trap $A963
  000606  6000fe94             bra.w    loc_049C

loc_060A:
  00060A  426effee             clr.w    -$12(a6)
  00060E  4efa0096             jmp      loc_06A6(pc)

loc_0612:
  000612  2e2efeca             move.l   -$136(a6), d7
  000616  6700001c             beq.w    loc_0634
  00061A  42aefeca             clr.l    -$136(a6)
  00061E  2f2efec6             move.l   -$13a(a6), -(a7)
  000622  4267                 clr.w    -(a7)
  000624  a963                 _SetControlValue                         ; trap $A963
  000626  2f2efec2             move.l   -$13e(a6), -(a7)
  00062A  3f3c0001             move.w   #$1, -(a7)
  00062E  a963                 _SetControlValue                         ; trap $A963
  000630  6000fe6a             bra.w    loc_049C

loc_0634:
  000634  2d7cfffffffffeca     move.l   #$ffffffff, -$136(a6)
  00063C  2f2efec6             move.l   -$13a(a6), -(a7)
  000640  3f3c0001             move.w   #$1, -(a7)
  000644  a963                 _SetControlValue                         ; trap $A963
  000646  2f2efec2             move.l   -$13e(a6), -(a7)
  00064A  4267                 clr.w    -(a7)
  00064C  a963                 _SetControlValue                         ; trap $A963
  00064E  6000fe4c             bra.w    loc_049C

loc_0652:
  000652  2e2efeca             move.l   -$136(a6), d7
  000656  6700001c             beq.w    loc_0674
  00065A  42aefeca             clr.l    -$136(a6)
  00065E  2f2efec6             move.l   -$13a(a6), -(a7)
  000662  4267                 clr.w    -(a7)
  000664  a963                 _SetControlValue                         ; trap $A963
  000666  2f2efec2             move.l   -$13e(a6), -(a7)
  00066A  3f3c0001             move.w   #$1, -(a7)
  00066E  a963                 _SetControlValue                         ; trap $A963
  000670  6000fe2a             bra.w    loc_049C

loc_0674:
  000674  426effee             clr.w    -$12(a6)
  000678  4efa002c             jmp      loc_06A6(pc)
  00067C  4efa0028             jmp      loc_06A6(pc)

loc_0680:
  000680  0640ffff             addi.w   #$ffff, d0
  000684  6700ff48             beq.w    loc_05CE
  000688  5340                 subq.w   #$1, d0
  00068A  6700ff46             beq.w    loc_05D2
  00068E  5740                 subq.w   #$3, d0
  000690  6700ff3c             beq.w    loc_05CE
  000694  5540                 subq.w   #$2, d0
  000696  6700ff4c             beq.w    loc_05E4
  00069A  5340                 subq.w   #$1, d0
  00069C  67b4                 beq.b    loc_0652
  00069E  04400020             subi.w   #$20, d0
  0006A2  6700ff6e             beq.w    loc_0612

loc_06A6:
  0006A6  3e2effee             move.w   -$12(a6), d7
  0006AA  6700ff10             beq.w    loc_05BC
  0006AE  426efeba             clr.w    -$146(a6)
  0006B2  426efebc             clr.w    -$144(a6)
  0006B6  70ff                 moveq    #$ff, d0
  0006B8  486efeba             pea.l    -$146(a6)
  0006BC  221f                 move.l   (a7)+, d1
  0006BE  242dedc2             move.l   -$123e(a5), d2
  0006C2  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  0006C6  4a40                 tst.w    d0
  0006C8  6700002a             beq.w    loc_06F4
  0006CC  3d7c00ffffec         move.w   #$ff, -$14(a6)
  0006D2  486efee7             pea.l    -$119(a6)
  0006D6  201f                 move.l   (a7)+, d0
  0006D8  486effec             pea.l    -$14(a6)
  0006DC  221f                 move.l   (a7)+, d1
  0006DE  242efeba             move.l   -$146(a6), d2
  0006E2  262dedc2             move.l   -$123e(a5), d3
  0006E6  4ead03fa             jsr      $3fa(a5)                        ; -> CODE 9 JT123
  0006EA  1d6effedfee6         move.b   -$13(a6), -$11a(a6)
  0006F0  4efa0022             jmp      loc_0714(pc)

loc_06F4:
  0006F4  2f2efff4             move.l   -$c(a6), -(a7)
  0006F8  3f3c0003             move.w   #$3, -(a7)
  0006FC  486effec             pea.l    -$14(a6)
  000700  486effe6             pea.l    -$1a(a6)
  000704  486efede             pea.l    -$122(a6)
  000708  a98d                 _GetDialogItem                           ; trap $A98D
  00070A  2f2effe6             move.l   -$1a(a6), -(a7)
  00070E  486efee6             pea.l    -$11a(a6)
  000712  a990                 _GetDialogItemText                       ; trap $A990

loc_0714:
  000714  4267                 clr.w    -(a7)
  000716  2f2efec6             move.l   -$13a(a6), -(a7)
  00071A  a960                 _GetControlValue                         ; trap $A960
  00071C  301f                 move.w   (a7)+, d0
  00071E  3d40ffec             move.w   d0, -$14(a6)
  000722  142efee6             move.b   -$11a(a6), d2
  000726  4882                 ext.w    d2
  000728  48c2                 ext.l    d2
  00072A  4280                 clr.l    d0
  00072C  486efee7             pea.l    -$119(a6)
  000730  221f                 move.l   (a7)+, d1
  000732  486efed2             pea.l    -$12e(a6)
  000736  261f                 move.l   (a7)+, d3
  000738  4284                 clr.l    d4
  00073A  4285                 clr.l    d5
  00073C  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000740  2d40fece             move.l   d0, -$132(a6)
  000744  0cae0000000afece     cmpi.l   #$a, -$132(a6)
  00074C  6600006e             bne.w    loc_07BC
  000750  122efee6             move.b   -$11a(a6), d1
  000754  4881                 ext.w    d1
  000756  48c1                 ext.l    d1
  000758  486efee7             pea.l    -$119(a6)
  00075C  201f                 move.l   (a7)+, d0
  00075E  4ead059a             jsr      $59a(a5)                        ; -> CODE 16 JT175
  000762  4a80                 tst.l    d0
  000764  6600000e             bne.w    loc_0774
  000768  2d7c00000017fece     move.l   #$17, -$132(a6)
  000770  6000fdea             bra.w    loc_055C

loc_0774:
  000774  486efee6             pea.l    -$11a(a6)
  000778  201f                 move.l   (a7)+, d0
  00077A  4ead0052             jsr      $52(a5)                         ; -> CODE 1 PtoCStr (JT6)
  00077E  3e2effec             move.w   -$14(a6), d7
  000782  6706                 beq.b    loc_078A
  000784  143c0008             move.b   #$8, d2
  000788  6004                 bra.b    loc_078E

loc_078A:
  00078A  143c0001             move.b   #$1, d2

loc_078E:
  00078E  4882                 ext.w    d2
  000790  48c2                 ext.l    d2
  000792  486efed2             pea.l    -$12e(a6)
  000796  201f                 move.l   (a7)+, d0
  000798  486efee6             pea.l    -$11a(a6)
  00079C  221f                 move.l   (a7)+, d1
  00079E  7601                 moveq    #$1, d3
  0007A0  4284                 clr.l    d4
  0007A2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0007A6  2d40fece             move.l   d0, -$132(a6)
  0007AA  4280                 clr.l    d0
  0007AC  222efed2             move.l   -$12e(a6), d1
  0007B0  4282                 clr.l    d2
  0007B2  4283                 clr.l    d3
  0007B4  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0007B8  2d40fece             move.l   d0, -$132(a6)

loc_07BC:
  0007BC  2e2efece             move.l   -$132(a6), d7
  0007C0  67000020             beq.w    loc_07E2
  0007C4  202dedc2             move.l   -$123e(a5), d0
  0007C8  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  0007CC  2f2efff4             move.l   -$c(a6), -(a7)
  0007D0  a983                 _DisposeDialog                           ; trap $A983
  0007D2  202efece             move.l   -$132(a6), d0
  0007D6  4281                 clr.l    d1
  0007D8  4282                 clr.l    d2
  0007DA  4ead01d2             jsr      $1d2(a5)                        ; -> CODE 4 JT54
  0007DE  6000faf4             bra.w    loc_02D4

loc_07E2:
  0007E2  206efed2             movea.l  -$12e(a6), a0
  0007E6  2050                 movea.l  (a0), a0
  0007E8  1028000c             move.b   $c(a0), d0
  0007EC  4efa0052             jmp      loc_0840(pc)

loc_07F0:
  0007F0  206efed2             movea.l  -$12e(a6), a0
  0007F4  2050                 movea.l  (a0), a0
  0007F6  082800050004         btst.b   #$5, $4(a0)
  0007FC  6700000e             beq.w    loc_080C
  000800  2d7c00000019fece     move.l   #$19, -$132(a6)
  000808  6000fd52             bra.w    loc_055C

loc_080C:
  00080C  4efa0040             jmp      loc_084E(pc)

loc_0810:
  000810  206efed2             movea.l  -$12e(a6), a0
  000814  2050                 movea.l  (a0), a0
  000816  0c280001000d         cmpi.b   #$1, $d(a0)
  00081C  6700000e             beq.w    loc_082C
  000820  2d7c00000008fece     move.l   #$8, -$132(a6)
  000828  6000fd32             bra.w    loc_055C

loc_082C:
  00082C  4efa0020             jmp      loc_084E(pc)

loc_0830:
  000830  2d7c0000000cfece     move.l   #$c, -$132(a6)
  000838  6000fd22             bra.w    loc_055C
  00083C  4efa0010             jmp      loc_084E(pc)

loc_0840:
  000840  0c000001             cmpi.b   #$1, d0
  000844  67ca                 beq.b    loc_0810
  000846  0c000008             cmpi.b   #$8, d0
  00084A  67a4                 beq.b    loc_07F0
  00084C  60e2                 bra.b    loc_0830

loc_084E:
  00084E  206efed2             movea.l  -$12e(a6), a0
  000852  2050                 movea.l  (a0), a0
  000854  3e28000e             move.w   $e(a0), d7
  000858  67000020             beq.w    loc_087A
  00085C  202efed2             move.l   -$12e(a6), d0
  000860  4281                 clr.l    d1
  000862  4ead0312             jsr      $312(a5)                        ; -> CODE 8 JT94
  000866  2d40fece             move.l   d0, -$132(a6)
  00086A  2e2efece             move.l   -$132(a6), d7
  00086E  6700000a             beq.w    loc_087A
  000872  202efece             move.l   -$132(a6), d0
  000876  6000fa5c             bra.w    loc_02D4

loc_087A:
  00087A  4267                 clr.w    -(a7)
  00087C  a938                 _HiliteMenu                              ; trap $A938
  00087E  202efed2             move.l   -$12e(a6), d0
  000882  4eba026c             jsr      JT159(pc)
  000886  2d40fece             move.l   d0, -$132(a6)
  00088A  2e2efece             move.l   -$132(a6), d7
  00088E  67000006             beq.w    loc_0896
  000892  6000fcc8             bra.w    loc_055C

loc_0896:
  000896  202dedc2             move.l   -$123e(a5), d0
  00089A  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  00089E  2f2efff4             move.l   -$c(a6), -(a7)
  0008A2  a983                 _DisposeDialog                           ; trap $A983
  0008A4  4280                 clr.l    d0
  0008A6  6000fa2c             bra.w    loc_02D4
  0008AA  285f                 movea.l  (a7)+, a4
  0008AC  241f                 move.l   (a7)+, d2
  0008AE  221f                 move.l   (a7)+, d1
  0008B0  201f                 move.l   (a7)+, d0
  0008B2  2f0c                 move.l   a4, -(a7)
  0008B4  4eba000c             jsr      sub_08C2(pc)
  0008B8  3f400004             move.w   d0, $4(a7)
  0008BC  4e75                 rts
  0008BE  6000fa14             bra.w    loc_02D4

sub_08C2:
  0008C2  4e56ff7c             link.w   a6, #$ff7c
  0008C6  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  0008CC  206efff0             movea.l  -$10(a6), a0
  0008D0  3010                 move.w   (a0), d0
  0008D2  4efa019c             jmp      loc_0A70(pc)

loc_08D6:
  0008D6  206efff0             movea.l  -$10(a6), a0
  0008DA  20280002             move.l   $2(a0), d0
  0008DE  0280000000ff         andi.l   #$ff, d0
  0008E4  4efa00a6             jmp      loc_098C(pc)

loc_08E8:
  0008E8  202dedc2             move.l   -$123e(a5), d0
  0008EC  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  0008F0  4a80                 tst.l    d0
  0008F2  6600007c             bne.w    loc_0970
  0008F6  2f2effec             move.l   -$14(a6), -(a7)
  0008FA  3f3c0003             move.w   #$3, -(a7)
  0008FE  486effde             pea.l    -$22(a6)
  000902  486effe6             pea.l    -$1a(a6)
  000906  486effde             pea.l    -$22(a6)
  00090A  a98d                 _GetDialogItem                           ; trap $A98D
  00090C  2f2effe6             move.l   -$1a(a6), -(a7)
  000910  486effa4             pea.l    -$5c(a6)
  000914  a990                 _GetDialogItemText                       ; trap $A990
  000916  1e2effa4             move.b   -$5c(a6), d7
  00091A  6704                 beq.b    loc_0920
  00091C  4200                 clr.b    d0
  00091E  6004                 bra.b    loc_0924

loc_0920:
  000920  103c00ff             move.b   #$ff, d0

loc_0924:
  000924  4880                 ext.w    d0
  000926  3d40ffea             move.w   d0, -$16(a6)
  00092A  2f2effec             move.l   -$14(a6), -(a7)
  00092E  3f3c0001             move.w   #$1, -(a7)
  000932  486effde             pea.l    -$22(a6)
  000936  486effe6             pea.l    -$1a(a6)
  00093A  486effde             pea.l    -$22(a6)
  00093E  a98d                 _GetDialogItem                           ; trap $A98D
  000940  2f2effe6             move.l   -$1a(a6), -(a7)
  000944  3f2effea             move.w   -$16(a6), -(a7)
  000948  a95d                 _HiliteControl                           ; trap $A95D
  00094A  3e2effea             move.w   -$16(a6), d7
  00094E  66000010             bne.w    loc_0960
  000952  206efff4             movea.l  -$c(a6), a0
  000956  30bc0001             move.w   #$1, (a0)
  00095A  70ff                 moveq    #$ff, d0

loc_095C:
  00095C  4e5e                 unlk     a6
  00095E  4e75                 rts

loc_0960:
  000960  3f3c0001             move.w   #$1, -(a7)
  000964  a9c8                 _SysBeep                                 ; trap $A9C8
  000966  206efff4             movea.l  -$c(a6), a0
  00096A  4250                 clr.w    (a0)
  00096C  4efa000a             jmp      loc_0978(pc)

loc_0970:
  000970  206efff4             movea.l  -$c(a6), a0
  000974  30bc0001             move.w   #$1, (a0)

loc_0978:
  000978  70ff                 moveq    #$ff, d0
  00097A  60e0                 bra.b    loc_095C

loc_097C:
  00097C  206efff4             movea.l  -$c(a6), a0
  000980  30bc0028             move.w   #$28, (a0)
  000984  70ff                 moveq    #$ff, d0
  000986  60d4                 bra.b    loc_095C
  000988  4efa0016             jmp      loc_09A0(pc)

loc_098C:
  00098C  0680fffffffd         addi.l   #$fffffffd, d0
  000992  6700ff54             beq.w    loc_08E8
  000996  5d80                 subq.l   #$6, d0
  000998  67e2                 beq.b    loc_097C
  00099A  5980                 subq.l   #$4, d0
  00099C  6700ff4a             beq.w    loc_08E8

loc_09A0:
  0009A0  426effda             clr.w    -$26(a6)
  0009A4  426effdc             clr.w    -$24(a6)
  0009A8  70ff                 moveq    #$ff, d0
  0009AA  486effda             pea.l    -$26(a6)
  0009AE  221f                 move.l   (a7)+, d1
  0009B0  242dedc2             move.l   -$123e(a5), d2
  0009B4  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  0009B8  4a40                 tst.w    d0
  0009BA  67000010             beq.w    loc_09CC
  0009BE  4280                 clr.l    d0
  0009C0  222effda             move.l   -$26(a6), d1
  0009C4  242dedc2             move.l   -$123e(a5), d2
  0009C8  4ead03e2             jsr      $3e2(a5)                        ; -> CODE 9 JT120

loc_09CC:
  0009CC  4efa00b2             jmp      loc_0A80(pc)

loc_09D0:
  0009D0  206efff0             movea.l  -$10(a6), a0
  0009D4  2d68000affda         move.l   $a(a0), -$26(a6)
  0009DA  486effda             pea.l    -$26(a6)
  0009DE  a871                 _GlobalToLocal                           ; trap $A871
  0009E0  2f2effec             move.l   -$14(a6), -(a7)
  0009E4  3f3c0005             move.w   #$5, -(a7)
  0009E8  486effea             pea.l    -$16(a6)
  0009EC  486effe6             pea.l    -$1a(a6)
  0009F0  486effde             pea.l    -$22(a6)
  0009F4  a98d                 _GetDialogItem                           ; trap $A98D
  0009F6  4227                 clr.b    -(a7)
  0009F8  2f2effda             move.l   -$26(a6), -(a7)
  0009FC  486effde             pea.l    -$22(a6)
  000A00  a8ad                 _PtInRect                                ; trap $A8AD
  000A02  101f                 move.b   (a7)+, d0
  000A04  4a00                 tst.b    d0
  000A06  67000060             beq.w    loc_0A68
  000A0A  206efff0             movea.l  -$10(a6), a0
  000A0E  3228000e             move.w   $e(a0), d1
  000A12  48c1                 ext.l    d1
  000A14  202effda             move.l   -$26(a6), d0
  000A18  242dedc2             move.l   -$123e(a5), d2
  000A1C  4ead03f2             jsr      $3f2(a5)                        ; -> CODE 9 JT122
  000A20  3d40ffea             move.w   d0, -$16(a6)
  000A24  70ff                 moveq    #$ff, d0
  000A26  486effe6             pea.l    -$1a(a6)
  000A2A  221f                 move.l   (a7)+, d1
  000A2C  242dedc2             move.l   -$123e(a5), d2
  000A30  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  000A34  4a40                 tst.w    d0
  000A36  67000022             beq.w    loc_0A5A
  000A3A  2f2effec             move.l   -$14(a6), -(a7)
  000A3E  3f3c0003             move.w   #$3, -(a7)
  000A42  486effde             pea.l    -$22(a6)
  000A46  486effe6             pea.l    -$1a(a6)
  000A4A  486effde             pea.l    -$22(a6)
  000A4E  a98d                 _GetDialogItem                           ; trap $A98D
  000A50  2f2effe6             move.l   -$1a(a6), -(a7)
  000A54  487a13ee             pea.l    $1e44(pc)
  000A58  a98f                 _SetDialogItemText                       ; trap $A98F

loc_0A5A:
  000A5A  3e2effea             move.w   -$16(a6), d7
  000A5E  67000008             beq.w    loc_0A68
  000A62  70ff                 moveq    #$ff, d0
  000A64  6000fef6             bra.w    loc_095C

loc_0A68:
  000A68  4efa0016             jmp      loc_0A80(pc)
  000A6C  4efa0012             jmp      loc_0A80(pc)

loc_0A70:
  000A70  0c400001             cmpi.w   #$1, d0
  000A74  6700ff5a             beq.w    loc_09D0
  000A78  0c400003             cmpi.w   #$3, d0
  000A7C  6700fe58             beq.w    loc_08D6

loc_0A80:
  000A80  202dedc2             move.l   -$123e(a5), d0
  000A84  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  000A88  4a80                 tst.l    d0
  000A8A  6700000a             beq.w    loc_0A96
  000A8E  426effea             clr.w    -$16(a6)
  000A92  4efa0036             jmp      loc_0ACA(pc)

loc_0A96:
  000A96  2f2effec             move.l   -$14(a6), -(a7)
  000A9A  3f3c0003             move.w   #$3, -(a7)
  000A9E  486effde             pea.l    -$22(a6)
  000AA2  486effe6             pea.l    -$1a(a6)
  000AA6  486effde             pea.l    -$22(a6)
  000AAA  a98d                 _GetDialogItem                           ; trap $A98D
  000AAC  2f2effe6             move.l   -$1a(a6), -(a7)
  000AB0  486effa4             pea.l    -$5c(a6)
  000AB4  a990                 _GetDialogItemText                       ; trap $A990
  000AB6  1e2effa4             move.b   -$5c(a6), d7
  000ABA  6704                 beq.b    loc_0AC0
  000ABC  4200                 clr.b    d0
  000ABE  6004                 bra.b    loc_0AC4

loc_0AC0:
  000AC0  103c00ff             move.b   #$ff, d0

loc_0AC4:
  000AC4  4880                 ext.w    d0
  000AC6  3d40ffea             move.w   d0, -$16(a6)

loc_0ACA:
  000ACA  2f2effec             move.l   -$14(a6), -(a7)
  000ACE  3f3c0001             move.w   #$1, -(a7)
  000AD2  486effde             pea.l    -$22(a6)
  000AD6  486effe6             pea.l    -$1a(a6)
  000ADA  486effde             pea.l    -$22(a6)
  000ADE  a98d                 _GetDialogItem                           ; trap $A98D
  000AE0  2f2effe6             move.l   -$1a(a6), -(a7)
  000AE4  3f2effea             move.w   -$16(a6), -(a7)
  000AE8  a95d                 _HiliteControl                           ; trap $A95D
  000AEA  4280                 clr.l    d0
  000AEC  6000fe6e             bra.w    loc_095C

JT159:
  000AF0  4e56fe9c             link.w   a6, #$fe9c
  000AF4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000AFA  206efff4             movea.l  -$c(a6), a0
  000AFE  2d50ffd0             move.l   (a0), -$30(a6)
  000B02  206effd0             movea.l  -$30(a6), a0
  000B06  0c280001000c         cmpi.b   #$1, $c(a0)
  000B0C  6600001a             bne.w    loc_0B28
  000B10  206effd0             movea.l  -$30(a6), a0
  000B14  0c280001000d         cmpi.b   #$1, $d(a0)
  000B1A  63000008             bls.w    loc_0B24
  000B1E  7008                 moveq    #$8, d0

loc_0B20:
  000B20  4e5e                 unlk     a6
  000B22  4e75                 rts

loc_0B24:
  000B24  4efa005a             jmp      loc_0B80(pc)

loc_0B28:
  000B28  206effd0             movea.l  -$30(a6), a0
  000B2C  0c280008000c         cmpi.b   #$8, $c(a0)
  000B32  67000006             beq.w    loc_0B3A
  000B36  700c                 moveq    #$c, d0
  000B38  60e6                 bra.b    loc_0B20

loc_0B3A:
  000B3A  42aeffc8             clr.l    -$38(a6)

loc_0B3E:
  000B3E  52aeffc8             addq.l   #$1, -$38(a6)
  000B42  222effc8             move.l   -$38(a6), d1
  000B46  5381                 subq.l   #$1, d1
  000B48  486effd4             pea.l    -$2c(a6)
  000B4C  201f                 move.l   (a7)+, d0
  000B4E  4ead0232             jsr      $232(a5)                        ; -> CODE 5 JT66
  000B52  4a80                 tst.l    d0
  000B54  6600002a             bne.w    loc_0B80
  000B58  2e2effd4             move.l   -$2c(a6), d7
  000B5C  67000020             beq.w    loc_0B7E
  000B60  202efff4             move.l   -$c(a6), d0
  000B64  028000ffffff         andi.l   #$ffffff, d0
  000B6A  222effd4             move.l   -$2c(a6), d1
  000B6E  028100ffffff         andi.l   #$ffffff, d1
  000B74  b280                 cmp.l    d0, d1
  000B76  66000006             bne.w    loc_0B7E
  000B7A  701a                 moveq    #$1a, d0
  000B7C  60a2                 bra.b    loc_0B20

loc_0B7E:
  000B7E  60be                 bra.b    loc_0B3E

loc_0B80:
  000B80  426df79c             clr.w    -$864(a5)

loc_0B84:
  000B84  0c6d0004f79c         cmpi.w   #$4, -$864(a5)
  000B8A  66000006             bne.w    loc_0B92
  000B8E  7014                 moveq    #$14, d0
  000B90  608e                 bra.b    loc_0B20

loc_0B92:
  000B92  41edf79e             lea.l    -$862(a5), a0
  000B96  302df79c             move.w   -$864(a5), d0
  000B9A  c1fc00d2             muls.w   #$d2, d0
  000B9E  d1c0                 adda.l   d0, a0
  000BA0  2e10                 move.l   (a0), d7
  000BA2  66000006             bne.w    loc_0BAA
  000BA6  4efa0008             jmp      loc_0BB0(pc)

loc_0BAA:
  000BAA  526df79c             addq.w   #$1, -$864(a5)
  000BAE  60d4                 bra.b    loc_0B84

loc_0BB0:
  000BB0  41edf79e             lea.l    -$862(a5), a0
  000BB4  302df79c             move.w   -$864(a5), d0
  000BB8  c1fc00d2             muls.w   #$d2, d0
  000BBC  d1c0                 adda.l   d0, a0
  000BBE  20aefff4             move.l   -$c(a6), (a0)
  000BC2  41edf130             lea.l    -$ed0(a5), a0
  000BC6  302df12e             move.w   -$ed2(a5), d0
  000BCA  c1fc019a             muls.w   #$19a, d0
  000BCE  d1c0                 adda.l   d0, a0
  000BD0  302df79c             move.w   -$864(a5), d0
  000BD4  48c0                 ext.l    d0
  000BD6  2140012a             move.l   d0, $12a(a0)
  000BDA  41edf79e             lea.l    -$862(a5), a0
  000BDE  302df79c             move.w   -$864(a5), d0
  000BE2  c1fc00d2             muls.w   #$d2, d0
  000BE6  d1c0                 adda.l   d0, a0
  000BE8  302df12e             move.w   -$ed2(a5), d0
  000BEC  48c0                 ext.l    d0
  000BEE  214000c4             move.l   d0, $c4(a0)
  000BF2  42a7                 clr.l    -(a7)
  000BF4  3f3c0144             move.w   #$144, -(a7)
  000BF8  41edf79e             lea.l    -$862(a5), a0
  000BFC  302df79c             move.w   -$864(a5), d0
  000C00  c1fc00d2             muls.w   #$d2, d0
  000C04  d1c0                 adda.l   d0, a0
  000C06  d1fc00000018         adda.l   #$18, a0
  000C0C  2f08                 move.l   a0, -(a7)
  000C0E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000C14  a9bd                 _GetNewWindow                            ; trap $A9BD
  000C16  205f                 movea.l  (a7)+, a0
  000C18  2d48fff0             move.l   a0, -$10(a6)
  000C1C  41edf79e             lea.l    -$862(a5), a0
  000C20  302df79c             move.w   -$864(a5), d0
  000C24  c1fc00d2             muls.w   #$d2, d0
  000C28  d1c0                 adda.l   d0, a0
  000C2A  216efff00014         move.l   -$10(a6), $14(a0)
  000C30  206efff4             movea.l  -$c(a6), a0
  000C34  2050                 movea.l  (a0), a0
  000C36  0c280008000c         cmpi.b   #$8, $c(a0)
  000C3C  66000010             bne.w    loc_0C4E
  000C40  206efff0             movea.l  -$10(a6), a0
  000C44  317c0084006c         move.w   #$84, $6c(a0)
  000C4A  4efa000c             jmp      loc_0C58(pc)

loc_0C4E:
  000C4E  206efff0             movea.l  -$10(a6), a0
  000C52  317c0085006c         move.w   #$85, $6c(a0)

loc_0C58:
  000C58  2f2efff0             move.l   -$10(a6), -(a7)
  000C5C  302df79c             move.w   -$864(a5), d0
  000C60  48c0                 ext.l    d0
  000C62  2f00                 move.l   d0, -(a7)
  000C64  a918                 _SetWRefCon                              ; trap $A918
  000C66  3e2df79c             move.w   -$864(a5), d7
  000C6A  6700003e             beq.w    loc_0CAA
  000C6E  206efff0             movea.l  -$10(a6), a0
  000C72  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000C78  2d680014ffec         move.l   $14(a0), -$14(a6)
  000C7E  486effe8             pea.l    -$18(a6)
  000C82  a870                 _LocalToGlobal                           ; trap $A870
  000C84  302df79c             move.w   -$864(a5), d0
  000C88  c1fc0014             muls.w   #$14, d0
  000C8C  d16effe8             add.w    d0, -$18(a6)
  000C90  302df79c             move.w   -$864(a5), d0
  000C94  e748                 lsl.w    #$3, d0
  000C96  d16effea             add.w    d0, -$16(a6)
  000C9A  2f2efff0             move.l   -$10(a6), -(a7)
  000C9E  3f2effea             move.w   -$16(a6), -(a7)
  000CA2  3f2effe8             move.w   -$18(a6), -(a7)
  000CA6  4227                 clr.b    -(a7)
  000CA8  a91b                 _MoveWindow                              ; trap $A91B

loc_0CAA:
  000CAA  2f2efff0             move.l   -$10(a6), -(a7)
  000CAE  a873                 _SetPort                                 ; trap $A873
  000CB0  3f3c00f2             move.w   #$f2, -(a7)
  000CB4  a887                 _TextFont                                ; trap $A887
  000CB6  3f3c000c             move.w   #$c, -(a7)
  000CBA  a88a                 _TextSize                                ; trap $A88A
  000CBC  206efff0             movea.l  -$10(a6), a0
  000CC0  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000CC6  2d680014ffec         move.l   $14(a0), -$14(a6)
  000CCC  046e000fffee         subi.w   #$f, -$12(a6)
  000CD2  046e000fffec         subi.w   #$f, -$14(a6)
  000CD8  206efff4             movea.l  -$c(a6), a0
  000CDC  2050                 movea.l  (a0), a0
  000CDE  0c280008000c         cmpi.b   #$8, $c(a0)
  000CE4  6606                 bne.b    loc_0CEC
  000CE6  103c0020             move.b   #$20, d0
  000CEA  6002                 bra.b    loc_0CEE

loc_0CEC:
  000CEC  4200                 clr.b    d0

loc_0CEE:
  000CEE  4880                 ext.w    d0
  000CF0  d16effea             add.w    d0, -$16(a6)
  000CF4  2d6effe8ffe0         move.l   -$18(a6), -$20(a6)
  000CFA  2d6effecffe4         move.l   -$14(a6), -$1c(a6)
  000D00  586effe2             addq.w   #$4, -$1e(a6)
  000D04  42a7                 clr.l    -(a7)
  000D06  486effe0             pea.l    -$20(a6)
  000D0A  486effe8             pea.l    -$18(a6)
  000D0E  a9d2                 _TENew                                   ; trap $A9D2
  000D10  205f                 movea.l  (a7)+, a0
  000D12  43edf79e             lea.l    -$862(a5), a1
  000D16  302df79c             move.w   -$864(a5), d0
  000D1A  c1fc00d2             muls.w   #$d2, d0
  000D1E  d3c0                 adda.l   d0, a1
  000D20  234800b4             move.l   a0, $b4(a1)
  000D24  41edf79e             lea.l    -$862(a5), a0
  000D28  302df79c             move.w   -$864(a5), d0
  000D2C  c1fc00d2             muls.w   #$d2, d0
  000D30  d1c0                 adda.l   d0, a0
  000D32  206800b4             movea.l  $b4(a0), a0
  000D36  2050                 movea.l  (a0), a0
  000D38  317cffff0048         move.w   #$ffff, $48(a0)
  000D3E  206efff0             movea.l  -$10(a6), a0
  000D42  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000D48  2d680014ffec         move.l   $14(a0), -$14(a6)
  000D4E  302effee             move.w   -$12(a6), d0
  000D52  0440000f             subi.w   #$f, d0
  000D56  3d40ffea             move.w   d0, -$16(a6)
  000D5A  526effee             addq.w   #$1, -$12(a6)
  000D5E  046e000effec         subi.w   #$e, -$14(a6)
  000D64  536effe8             subq.w   #$1, -$18(a6)
  000D68  42a7                 clr.l    -(a7)
  000D6A  2f2efff0             move.l   -$10(a6), -(a7)
  000D6E  486effe8             pea.l    -$18(a6)
  000D72  487a10d0             pea.l    $1e44(pc)
  000D76  1f3cffff             move.b   #$ff, -(a7)
  000D7A  4267                 clr.w    -(a7)
  000D7C  4267                 clr.w    -(a7)
  000D7E  3f3c0708             move.w   #$708, -(a7)
  000D82  3f3c0010             move.w   #$10, -(a7)
  000D86  42a7                 clr.l    -(a7)
  000D88  a954                 _NewControl                              ; trap $A954
  000D8A  205f                 movea.l  (a7)+, a0
  000D8C  43edf79e             lea.l    -$862(a5), a1
  000D90  302df79c             move.w   -$864(a5), d0
  000D94  c1fc00d2             muls.w   #$d2, d0
  000D98  d3c0                 adda.l   d0, a1
  000D9A  234800cc             move.l   a0, $cc(a1)
  000D9E  206efff0             movea.l  -$10(a6), a0
  000DA2  2d680010ffe8         move.l   $10(a0), -$18(a6)
  000DA8  2d680014ffec         move.l   $14(a0), -$14(a6)
  000DAE  302effec             move.w   -$14(a6), d0
  000DB2  0440000f             subi.w   #$f, d0
  000DB6  3d40ffe8             move.w   d0, -$18(a6)
  000DBA  536effea             subq.w   #$1, -$16(a6)
  000DBE  046e000effee         subi.w   #$e, -$12(a6)
  000DC4  526effec             addq.w   #$1, -$14(a6)
  000DC8  42a7                 clr.l    -(a7)
  000DCA  2f2efff0             move.l   -$10(a6), -(a7)
  000DCE  486effe8             pea.l    -$18(a6)
  000DD2  487a1070             pea.l    $1e44(pc)
  000DD6  1f3cffff             move.b   #$ff, -(a7)
  000DDA  4267                 clr.w    -(a7)
  000DDC  4267                 clr.w    -(a7)
  000DDE  302effe6             move.w   -$1a(a6), d0
  000DE2  5f40                 subq.w   #$7, d0
  000DE4  3f00                 move.w   d0, -(a7)
  000DE6  3f3c0010             move.w   #$10, -(a7)
  000DEA  42a7                 clr.l    -(a7)
  000DEC  a954                 _NewControl                              ; trap $A954
  000DEE  205f                 movea.l  (a7)+, a0
  000DF0  43edf79e             lea.l    -$862(a5), a1
  000DF4  302df79c             move.w   -$864(a5), d0
  000DF8  c1fc00d2             muls.w   #$d2, d0
  000DFC  d3c0                 adda.l   d0, a1
  000DFE  234800c8             move.l   a0, $c8(a1)
  000E02  41edf79e             lea.l    -$862(a5), a0
  000E06  302df79c             move.w   -$864(a5), d0
  000E0A  c1fc00d2             muls.w   #$d2, d0
  000E0E  d1c0                 adda.l   d0, a0
  000E10  08a8000600d0         bclr.b   #$6, $d0(a0)
  000E16  206efff4             movea.l  -$c(a6), a0
  000E1A  2050                 movea.l  (a0), a0
  000E1C  2d680008fec4         move.l   $8(a0), -$13c(a6)
  000E22  2e2efec4             move.l   -$13c(a6), d7
  000E26  67000036             beq.w    loc_0E5E
  000E2A  206efec4             movea.l  -$13c(a6), a0
  000E2E  a025                 _GetHandleSize                           ; trap $A025
  000E30  1d40fec8             move.b   d0, -$138(a6)
  000E34  206efec4             movea.l  -$13c(a6), a0
  000E38  a029                 _HLock                                   ; trap $A029
  000E3A  206efec4             movea.l  -$13c(a6), a0
  000E3E  2050                 movea.l  (a0), a0
  000E40  43eefec9             lea.l    -$137(a6), a1
  000E44  102efec8             move.b   -$138(a6), d0
  000E48  4880                 ext.w    d0
  000E4A  48c0                 ext.l    d0
  000E4C  a02e                 _BlockMove                               ; trap $A02E
  000E4E  206efec4             movea.l  -$13c(a6), a0
  000E52  a02a                 _HUnlock                                 ; trap $A02A
  000E54  2f2efff0             move.l   -$10(a6), -(a7)
  000E58  486efec8             pea.l    -$138(a6)
  000E5C  a91a                 _SetWTitle                               ; trap $A91A

loc_0E5E:
  000E5E  41edf130             lea.l    -$ed0(a5), a0
  000E62  302df12e             move.w   -$ed2(a5), d0
  000E66  c1fc019a             muls.w   #$19a, d0
  000E6A  d1c0                 adda.l   d0, a0
  000E6C  2d6800acffcc         move.l   $ac(a0), -$34(a6)
  000E72  41edf130             lea.l    -$ed0(a5), a0
  000E76  302df12e             move.w   -$ed2(a5), d0
  000E7A  c1fc019a             muls.w   #$19a, d0
  000E7E  d1c0                 adda.l   d0, a0
  000E80  2d6800d0fec4         move.l   $d0(a0), -$13c(a6)
  000E86  41edf130             lea.l    -$ed0(a5), a0
  000E8A  302df12e             move.w   -$ed2(a5), d0
  000E8E  c1fc019a             muls.w   #$19a, d0
  000E92  d1c0                 adda.l   d0, a0
  000E94  217c0000000600ac     move.l   #$6, $ac(a0)
  000E9C  41edf79e             lea.l    -$862(a5), a0
  000EA0  302df79c             move.w   -$864(a5), d0
  000EA4  c1fc00d2             muls.w   #$d2, d0
  000EA8  d1c0                 adda.l   d0, a0
  000EAA  206800b4             movea.l  $b4(a0), a0
  000EAE  2050                 movea.l  (a0), a0
  000EB0  43edf130             lea.l    -$ed0(a5), a1
  000EB4  302df12e             move.w   -$ed2(a5), d0
  000EB8  c1fc019a             muls.w   #$19a, d0
  000EBC  d3c0                 adda.l   d0, a1
  000EBE  2368003e00d0         move.l   $3e(a0), $d0(a1)
  000EC4  202efff4             move.l   -$c(a6), d0
  000EC8  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000ECC  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  000ED0  486efff4             pea.l    -$c(a6)
  000ED4  201f                 move.l   (a7)+, d0
  000ED6  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000EDA  41edf130             lea.l    -$ed0(a5), a0
  000EDE  302df12e             move.w   -$ed2(a5), d0
  000EE2  c1fc019a             muls.w   #$19a, d0
  000EE6  d1c0                 adda.l   d0, a0
  000EE8  206800d0             movea.l  $d0(a0), a0
  000EEC  a025                 _GetHandleSize                           ; trap $A025
  000EEE  41edf79e             lea.l    -$862(a5), a0
  000EF2  322df79c             move.w   -$864(a5), d1
  000EF6  c3fc00d2             muls.w   #$d2, d1
  000EFA  d1c1                 adda.l   d1, a0
  000EFC  206800b4             movea.l  $b4(a0), a0
  000F00  2050                 movea.l  (a0), a0
  000F02  3140003c             move.w   d0, $3c(a0)
  000F06  41edf79e             lea.l    -$862(a5), a0
  000F0A  302df79c             move.w   -$864(a5), d0
  000F0E  c1fc00d2             muls.w   #$d2, d0
  000F12  d1c0                 adda.l   d0, a0
  000F14  2f2800b4             move.l   $b4(a0), -(a7)
  000F18  a9d0                 _TECalText                               ; trap $A9D0
  000F1A  41edf130             lea.l    -$ed0(a5), a0
  000F1E  302df12e             move.w   -$ed2(a5), d0
  000F22  c1fc019a             muls.w   #$19a, d0
  000F26  d1c0                 adda.l   d0, a0
  000F28  216effcc00ac         move.l   -$34(a6), $ac(a0)
  000F2E  41edf130             lea.l    -$ed0(a5), a0
  000F32  302df12e             move.w   -$ed2(a5), d0
  000F36  c1fc019a             muls.w   #$19a, d0
  000F3A  d1c0                 adda.l   d0, a0
  000F3C  216efec400d0         move.l   -$13c(a6), $d0(a0)
  000F42  206efff4             movea.l  -$c(a6), a0
  000F46  2050                 movea.l  (a0), a0
  000F48  0c280008000c         cmpi.b   #$8, $c(a0)
  000F4E  66000034             bne.w    loc_0F84
  000F52  206efff4             movea.l  -$c(a6), a0
  000F56  2050                 movea.l  (a0), a0
  000F58  0ca8000000030010     cmpi.l   #$3, $10(a0)
  000F60  64000022             bcc.w    loc_0F84
  000F64  2f3c00007d00         move.l   #$7d00, -(a7)
  000F6A  2f3c00007d00         move.l   #$7d00, -(a7)
  000F70  41edf79e             lea.l    -$862(a5), a0
  000F74  302df79c             move.w   -$864(a5), d0
  000F78  c1fc00d2             muls.w   #$d2, d0
  000F7C  d1c0                 adda.l   d0, a0
  000F7E  2f2800b4             move.l   $b4(a0), -(a7)
  000F82  a9d1                 _TESetSelect                             ; trap $A9D1

loc_0F84:
  000F84  2d6efff4ffd4         move.l   -$c(a6), -$2c(a6)
  000F8A  206efff4             movea.l  -$c(a6), a0
  000F8E  2050                 movea.l  (a0), a0
  000F90  0c280008000c         cmpi.b   #$8, $c(a0)
  000F96  6604                 bne.b    loc_0F9C
  000F98  70ea                 moveq    #$ea, d0
  000F9A  6002                 bra.b    loc_0F9E

loc_0F9C:
  000F9C  70e9                 moveq    #$e9, d0

loc_0F9E:
  000F9E  3d40ffd8             move.w   d0, -$28(a6)
  000FA2  422effdf             clr.b    -$21(a6)
  000FA6  422effde             clr.b    -$22(a6)
  000FAA  486effd4             pea.l    -$2c(a6)
  000FAE  201f                 move.l   (a7)+, d0
  000FB0  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  000FB4  4280                 clr.l    d0
  000FB6  6000fb68             bra.w    loc_0B20

JT164:
  000FBA  4e56fe30             link.w   a6, #$fe30
  000FBE  2d4efffc             move.l   a6, -$4(a6)
  000FC2  42a7                 clr.l    -(a7)
  000FC4  a924                 _FrontWindow                             ; trap $A924
  000FC6  205f                 movea.l  (a7)+, a0
  000FC8  2d48fff0             move.l   a0, -$10(a6)
  000FCC  206efff0             movea.l  -$10(a6), a0
  000FD0  0c680080006c         cmpi.w   #$80, $6c(a0)
  000FD6  6700000c             beq.w    loc_0FE4
  000FDA  3f3c0001             move.w   #$1, -(a7)
  000FDE  a9c8                 _SysBeep                                 ; trap $A9C8

loc_0FE0:
  000FE0  4e5e                 unlk     a6
  000FE2  4e75                 rts

loc_0FE4:
  000FE4  a850                 _InitCursor                              ; trap $A850
  000FE6  3d7c003cfe5a         move.w   #$3c, -$1a6(a6)
  000FEC  3d7c0050fe58         move.w   #$50, -$1a8(a6)
  000FF2  2d7c41504c77feb2     move.l   #$41504c77, -$14e(a6)
  000FFA  42a7                 clr.l    -(a7)
  000FFC  3f3c015a             move.w   #$15a, -(a7)
  001000  42a7                 clr.l    -(a7)
  001002  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001008  a97c                 _GetNewDialog                            ; trap $A97C
  00100A  205f                 movea.l  (a7)+, a0
  00100C  2d48fff4             move.l   a0, -$c(a6)
  001010  2f2efff4             move.l   -$c(a6), -(a7)
  001014  a981                 _DrawDialog                              ; trap $A981
  001016  486efe58             pea.l    -$1a8(a6)
  00101A  201f                 move.l   (a7)+, d0
  00101C  4281                 clr.l    d1
  00101E  4282                 clr.l    d2
  001020  7601                 moveq    #$1, d3
  001022  486efeb2             pea.l    -$14e(a6)
  001026  281f                 move.l   (a7)+, d4
  001028  4285                 clr.l    d5
  00102A  486efe5c             pea.l    -$1a4(a6)
  00102E  2c1f                 move.l   (a7)+, d6
  001030  4ead0342             jsr      $342(a5)                        ; -> CODE 9 SFGetFile (JT100)
  001034  2f2efff4             move.l   -$c(a6), -(a7)
  001038  a983                 _DisposeDialog                           ; trap $A983
  00103A  1e2efe5c             move.b   -$1a4(a6), d7
  00103E  66000006             bne.w    loc_1046
  001042  4280                 clr.l    d0
  001044  609a                 bra.b    loc_0FE0

loc_1046:
  001046  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  00104A  41edf130             lea.l    -$ed0(a5), a0
  00104E  302df12e             move.w   -$ed2(a5), d0
  001052  c1fc019a             muls.w   #$19a, d0
  001056  d1c0                 adda.l   d0, a0
  001058  2f280004             move.l   $4(a0), -(a7)
  00105C  486efee6             pea.l    -$11a(a6)
  001060  a919                 _GetWTitle                               ; trap $A919
  001062  486efe66             pea.l    -$19a(a6)
  001066  486efee6             pea.l    -$11a(a6)
  00106A  487a0dd8             pea.l    $1e44(pc)
  00106E  487a0dd4             pea.l    $1e44(pc)
  001072  a98b                 _ParamText                               ; trap $A98B
  001074  a850                 _InitCursor                              ; trap $A850
  001076  42a7                 clr.l    -(a7)
  001078  3f3c0159             move.w   #$159, -(a7)
  00107C  42a7                 clr.l    -(a7)
  00107E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001084  a97c                 _GetNewDialog                            ; trap $A97C
  001086  205f                 movea.l  (a7)+, a0
  001088  2d48fff4             move.l   a0, -$c(a6)
  00108C  2f2efff4             move.l   -$c(a6), -(a7)
  001090  3f3c0003             move.w   #$3, -(a7)
  001094  486effec             pea.l    -$14(a6)
  001098  486efec6             pea.l    -$13a(a6)
  00109C  486efede             pea.l    -$122(a6)
  0010A0  a98d                 _GetDialogItem                           ; trap $A98D
  0010A2  2f2efff4             move.l   -$c(a6), -(a7)
  0010A6  3f3c0001             move.w   #$1, -(a7)
  0010AA  486effec             pea.l    -$14(a6)
  0010AE  486efec2             pea.l    -$13e(a6)
  0010B2  486efede             pea.l    -$122(a6)
  0010B6  a98d                 _GetDialogItem                           ; trap $A98D
  0010B8  4267                 clr.w    -(a7)
  0010BA  2f2efec6             move.l   -$13a(a6), -(a7)
  0010BE  a960                 _GetControlValue                         ; trap $A960
  0010C0  301f                 move.w   (a7)+, d0
  0010C2  4a40                 tst.w    d0
  0010C4  6704                 beq.b    loc_10CA
  0010C6  70ff                 moveq    #$ff, d0
  0010C8  6002                 bra.b    loc_10CC

loc_10CA:
  0010CA  4280                 clr.l    d0

loc_10CC:
  0010CC  2d40feca             move.l   d0, -$136(a6)
  0010D0  2f2efff4             move.l   -$c(a6), -(a7)
  0010D4  a873                 _SetPort                                 ; trap $A873
  0010D6  2f2efff4             move.l   -$c(a6), -(a7)
  0010DA  3f3c0004             move.w   #$4, -(a7)
  0010DE  486effec             pea.l    -$14(a6)
  0010E2  486efece             pea.l    -$132(a6)
  0010E6  486efede             pea.l    -$122(a6)
  0010EA  a98d                 _GetDialogItem                           ; trap $A98D
  0010EC  046e000ffee4         subi.w   #$f, -$11c(a6)
  0010F2  486efed6             pea.l    -$12a(a6)
  0010F6  4267                 clr.w    -(a7)
  0010F8  4267                 clr.w    -(a7)
  0010FA  3f3c0001             move.w   #$1, -(a7)
  0010FE  4267                 clr.w    -(a7)
  001100  a8a7                 _SetRect                                 ; trap $A8A7
  001102  3d7c00c8fec0         move.w   #$c8, -$140(a6)
  001108  3d7c0010febe         move.w   #$10, -$142(a6)
  00110E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001114  42a7                 clr.l    -(a7)
  001116  486efede             pea.l    -$122(a6)
  00111A  201f                 move.l   (a7)+, d0
  00111C  486efed6             pea.l    -$12a(a6)
  001120  221f                 move.l   (a7)+, d1
  001122  242efebe             move.l   -$142(a6), d2
  001126  4283                 clr.l    d3
  001128  282efff4             move.l   -$c(a6), d4
  00112C  7aff                 moveq    #$ff, d5
  00112E  4286                 clr.l    d6
  001130  4ead038a             jsr      $38a(a5)                        ; -> CODE 9 JT109
  001134  504f                 addq.w   #$8, a7
  001136  2b48edc2             move.l   a0, -$123e(a5)
  00113A  206dedc2             movea.l  -$123e(a5), a0
  00113E  2050                 movea.l  (a0), a0
  001140  002800540024         ori.b    #$54, $24(a0)
  001146  2f2efff4             move.l   -$c(a6), -(a7)
  00114A  3f3c0001             move.w   #$1, -(a7)
  00114E  486effec             pea.l    -$14(a6)
  001152  486efece             pea.l    -$132(a6)
  001156  486efede             pea.l    -$122(a6)
  00115A  a98d                 _GetDialogItem                           ; trap $A98D
  00115C  486efede             pea.l    -$122(a6)
  001160  3f3cfffc             move.w   #$fffc, -(a7)
  001164  3f3cfffc             move.w   #$fffc, -(a7)
  001168  a8a9                 _InsetRect                               ; trap $A8A9
  00116A  3f3c0003             move.w   #$3, -(a7)
  00116E  3f3c0003             move.w   #$3, -(a7)
  001172  a89b                 _PenSize                                 ; trap $A89B
  001174  486efede             pea.l    -$122(a6)
  001178  3f3c0010             move.w   #$10, -(a7)
  00117C  3f3c0010             move.w   #$10, -(a7)
  001180  a8b0                 _FrameRoundRect                          ; trap $A8B0
  001182  a89e                 _PenNormal                               ; trap $A89E
  001184  2f2efff4             move.l   -$c(a6), -(a7)
  001188  3f3c0004             move.w   #$4, -(a7)
  00118C  486effec             pea.l    -$14(a6)
  001190  486efece             pea.l    -$132(a6)
  001194  486efede             pea.l    -$122(a6)
  001198  a98d                 _GetDialogItem                           ; trap $A98D
  00119A  486efede             pea.l    -$122(a6)
  00119E  3f3cffff             move.w   #$ffff, -(a7)
  0011A2  3f3cffff             move.w   #$ffff, -(a7)
  0011A6  a8a9                 _InsetRect                               ; trap $A8A9
  0011A8  486efede             pea.l    -$122(a6)
  0011AC  a8a1                 _FrameRect                               ; trap $A8A1
  0011AE  2f2efec2             move.l   -$13e(a6), -(a7)
  0011B2  3f3c00ff             move.w   #$ff, -(a7)
  0011B6  a95d                 _HiliteControl                           ; trap $A95D
  0011B8  2f2efff4             move.l   -$c(a6), -(a7)
  0011BC  3f3c0004             move.w   #$4, -(a7)
  0011C0  486effec             pea.l    -$14(a6)
  0011C4  486efece             pea.l    -$132(a6)
  0011C8  486efede             pea.l    -$122(a6)
  0011CC  a98d                 _GetDialogItem                           ; trap $A98D
  0011CE  2f2efff4             move.l   -$c(a6), -(a7)
  0011D2  3f3c0004             move.w   #$4, -(a7)
  0011D6  486effec             pea.l    -$14(a6)
  0011DA  486efece             pea.l    -$132(a6)
  0011DE  486efede             pea.l    -$122(a6)
  0011E2  a98d                 _GetDialogItem                           ; trap $A98D

loc_11E4:
  0011E4  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0011E8  4280                 clr.l    d0
  0011EA  4281                 clr.l    d1
  0011EC  242dedc2             move.l   -$123e(a5), d2
  0011F0  4ead0362             jsr      $362(a5)                        ; -> CODE 9 JT104
  0011F4  4280                 clr.l    d0
  0011F6  222dedc2             move.l   -$123e(a5), d1
  0011FA  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  0011FE  41edf130             lea.l    -$ed0(a5), a0
  001202  302df12e             move.w   -$ed2(a5), d0
  001206  c1fc019a             muls.w   #$19a, d0
  00120A  d1c0                 adda.l   d0, a0
  00120C  2050                 movea.l  (a0), a0
  00120E  2050                 movea.l  (a0), a0
  001210  2d680014feae         move.l   $14(a0), -$152(a6)
  001216  202efeae             move.l   -$152(a6), d0
  00121A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00121E  2d40feba             move.l   d0, -$146(a6)
  001222  206efeae             movea.l  -$152(a6), a0
  001226  a029                 _HLock                                   ; trap $A029
  001228  206efeae             movea.l  -$152(a6), a0
  00122C  2050                 movea.l  (a0), a0
  00122E  226efeae             movea.l  -$152(a6), a1
  001232  2251                 movea.l  (a1), a1
  001234  1029000d             move.b   $d(a1), d0
  001238  e508                 lsl.b    #$2, d0
  00123A  024000ff             andi.w   #$ff, d0
  00123E  02800000ffff         andi.l   #$ffff, d0
  001244  d1c0                 adda.l   d0, a0
  001246  d1fc00000010         adda.l   #$10, a0
  00124C  2d48feaa             move.l   a0, -$156(a6)
  001250  426efebe             clr.w    -$142(a6)
  001254  426efec0             clr.w    -$140(a6)
  001258  42aefeb6             clr.l    -$14a(a6)

loc_125C:
  00125C  202efeb6             move.l   -$14a(a6), d0
  001260  b0aefeba             cmp.l    -$146(a6), d0
  001264  6c000140             bge.w    loc_13A6
  001268  206efeaa             movea.l  -$156(a6), a0
  00126C  2050                 movea.l  (a0), a0
  00126E  2d50fea6             move.l   (a0), -$15a(a6)
  001272  206efea6             movea.l  -$15a(a6), a0
  001276  082800040004         btst.b   #$4, $4(a0)
  00127C  67000006             beq.w    loc_1284
  001280  4efa0118             jmp      loc_139A(pc)

loc_1284:
  001284  206efea6             movea.l  -$15a(a6), a0
  001288  082800010005         btst.b   #$1, $5(a0)
  00128E  67000006             beq.w    loc_1296
  001292  4efa0106             jmp      loc_139A(pc)

loc_1296:
  001296  206efea6             movea.l  -$15a(a6), a0
  00129A  0c280008000c         cmpi.b   #$8, $c(a0)
  0012A0  66000012             bne.w    loc_12B4
  0012A4  206efea6             movea.l  -$15a(a6), a0
  0012A8  3e28000e             move.w   $e(a0), d7
  0012AC  67000006             beq.w    loc_12B4
  0012B0  4efa00e8             jmp      loc_139A(pc)

loc_12B4:
  0012B4  2e2efeca             move.l   -$136(a6), d7
  0012B8  6700004c             beq.w    loc_1306
  0012BC  206efea6             movea.l  -$15a(a6), a0
  0012C0  20680008             movea.l  $8(a0), a0
  0012C4  a029                 _HLock                                   ; trap $A029
  0012C6  206efea6             movea.l  -$15a(a6), a0
  0012CA  20680008             movea.l  $8(a0), a0
  0012CE  a025                 _GetHandleSize                           ; trap $A025
  0012D0  2400                 move.l   d0, d2
  0012D2  206efea6             movea.l  -$15a(a6), a0
  0012D6  20680008             movea.l  $8(a0), a0
  0012DA  4280                 clr.l    d0
  0012DC  2210                 move.l   (a0), d1
  0012DE  4283                 clr.l    d3
  0012E0  4284                 clr.l    d4
  0012E2  4285                 clr.l    d5
  0012E4  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0012E8  4a80                 tst.l    d0
  0012EA  66000010             bne.w    loc_12FC
  0012EE  206efea6             movea.l  -$15a(a6), a0
  0012F2  20680008             movea.l  $8(a0), a0
  0012F6  a02a                 _HUnlock                                 ; trap $A02A
  0012F8  4efa00a0             jmp      loc_139A(pc)

loc_12FC:
  0012FC  206efea6             movea.l  -$15a(a6), a0
  001300  20680008             movea.l  $8(a0), a0
  001304  a02a                 _HUnlock                                 ; trap $A02A

loc_1306:
  001306  206efeaa             movea.l  -$156(a6), a0
  00130A  2050                 movea.l  (a0), a0
  00130C  a029                 _HLock                                   ; trap $A029
  00130E  322efebe             move.w   -$142(a6), d1
  001312  48c1                 ext.l    d1
  001314  7001                 moveq    #$1, d0
  001316  242dedc2             move.l   -$123e(a5), d2
  00131A  4ead039a             jsr      $39a(a5)                        ; -> CODE 9 JT111
  00131E  206efea6             movea.l  -$15a(a6), a0
  001322  20680008             movea.l  $8(a0), a0
  001326  a029                 _HLock                                   ; trap $A029
  001328  206efea6             movea.l  -$15a(a6), a0
  00132C  0c280008000c         cmpi.b   #$8, $c(a0)
  001332  6600001a             bne.w    loc_134E
  001336  41fa0b0d             lea.l    $1e45(pc), a0
  00133A  2008                 move.l   a0, d0
  00133C  7201                 moveq    #$1, d1
  00133E  242efebe             move.l   -$142(a6), d2
  001342  262dedc2             move.l   -$123e(a5), d3
  001346  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118
  00134A  4efa0016             jmp      loc_1362(pc)

loc_134E:
  00134E  41fa0af7             lea.l    $1e47(pc), a0
  001352  2008                 move.l   a0, d0
  001354  7202                 moveq    #$2, d1
  001356  242efebe             move.l   -$142(a6), d2
  00135A  262dedc2             move.l   -$123e(a5), d3
  00135E  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118

loc_1362:
  001362  206efea6             movea.l  -$15a(a6), a0
  001366  20680008             movea.l  $8(a0), a0
  00136A  a025                 _GetHandleSize                           ; trap $A025
  00136C  2200                 move.l   d0, d1
  00136E  206efea6             movea.l  -$15a(a6), a0
  001372  20680008             movea.l  $8(a0), a0
  001376  2010                 move.l   (a0), d0
  001378  242efebe             move.l   -$142(a6), d2
  00137C  262dedc2             move.l   -$123e(a5), d3
  001380  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118
  001384  206efea6             movea.l  -$15a(a6), a0
  001388  20680008             movea.l  $8(a0), a0
  00138C  a02a                 _HUnlock                                 ; trap $A02A
  00138E  526efebe             addq.w   #$1, -$142(a6)
  001392  206efeaa             movea.l  -$156(a6), a0
  001396  2050                 movea.l  (a0), a0
  001398  a02a                 _HUnlock                                 ; trap $A02A

loc_139A:
  00139A  50aefeaa             addq.l   #$8, -$156(a6)
  00139E  52aefeb6             addq.l   #$1, -$14a(a6)
  0013A2  6000feb8             bra.w    loc_125C

loc_13A6:
  0013A6  206efeae             movea.l  -$152(a6), a0
  0013AA  a02a                 _HUnlock                                 ; trap $A02A
  0013AC  70ff                 moveq    #$ff, d0
  0013AE  222dedc2             move.l   -$123e(a5), d1
  0013B2  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  0013B6  486efede             pea.l    -$122(a6)
  0013BA  a928                 _InvalRect                               ; trap $A928
  0013BC  426efebe             clr.w    -$142(a6)
  0013C0  426efec0             clr.w    -$140(a6)
  0013C4  202efebe             move.l   -$142(a6), d0
  0013C8  222dedc2             move.l   -$123e(a5), d1
  0013CC  4ead0402             jsr      $402(a5)                        ; -> CODE 9 JT124
  0013D0  206efff4             movea.l  -$c(a6), a0
  0013D4  20280076             move.l   $76(a0), d0
  0013D8  222dedc2             move.l   -$123e(a5), d1
  0013DC  4ead03b2             jsr      $3b2(a5)                        ; -> CODE 9 JT114
  0013E0  3e2efebe             move.w   -$142(a6), d7
  0013E4  6600003e             bne.w    loc_1424
  0013E8  42a7                 clr.l    -(a7)
  0013EA  3f3c0154             move.w   #$154, -(a7)
  0013EE  a9ba                 _GetString                               ; trap $A9BA
  0013F0  205f                 movea.l  (a7)+, a0
  0013F2  2d48ffe6             move.l   a0, -$1a(a6)
  0013F6  206effe6             movea.l  -$1a(a6), a0
  0013FA  a029                 _HLock                                   ; trap $A029
  0013FC  302efee0             move.w   -$120(a6), d0
  001400  5840                 addq.w   #$4, d0
  001402  3f00                 move.w   d0, -(a7)
  001404  302efede             move.w   -$122(a6), d0
  001408  06400010             addi.w   #$10, d0
  00140C  3f00                 move.w   d0, -(a7)
  00140E  a893                 _MoveTo                                  ; trap $A893
  001410  206effe6             movea.l  -$1a(a6), a0
  001414  2f10                 move.l   (a0), -(a7)
  001416  a884                 _DrawString                              ; trap $A884
  001418  206effe6             movea.l  -$1a(a6), a0
  00141C  a02a                 _HUnlock                                 ; trap $A02A
  00141E  206effe6             movea.l  -$1a(a6), a0
  001422  a049                 _HPurge                                  ; trap $A049

loc_1424:
  001424  a850                 _InitCursor                              ; trap $A850

loc_1426:
  001426  487a0124             pea.l    $154c(pc)
  00142A  486effee             pea.l    -$12(a6)
  00142E  a991                 _ModalDialog                             ; trap $A991
  001430  302effee             move.w   -$12(a6), d0
  001434  4efa0088             jmp      loc_14BE(pc)

loc_1438:
  001438  4efa00a4             jmp      loc_14DE(pc)

loc_143C:
  00143C  202dedc2             move.l   -$123e(a5), d0
  001440  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  001444  2f2efff4             move.l   -$c(a6), -(a7)
  001448  a983                 _DisposeDialog                           ; trap $A983
  00144A  6000fb94             bra.w    loc_0FE0

loc_144E:
  00144E  4267                 clr.w    -(a7)
  001450  2f2efec6             move.l   -$13a(a6), -(a7)
  001454  a960                 _GetControlValue                         ; trap $A960
  001456  301f                 move.w   (a7)+, d0
  001458  4a40                 tst.w    d0
  00145A  66000018             bne.w    loc_1474
  00145E  2d7cfffffffffeca     move.l   #$ffffffff, -$136(a6)
  001466  2f2efec6             move.l   -$13a(a6), -(a7)
  00146A  3f3c0001             move.w   #$1, -(a7)
  00146E  a963                 _SetControlValue                         ; trap $A963
  001470  6000fd72             bra.w    loc_11E4

loc_1474:
  001474  42aefeca             clr.l    -$136(a6)
  001478  2f2efec6             move.l   -$13a(a6), -(a7)
  00147C  4267                 clr.w    -(a7)
  00147E  a963                 _SetControlValue                         ; trap $A963
  001480  6000fd62             bra.w    loc_11E4
  001484  426effee             clr.w    -$12(a6)
  001488  4efa0054             jmp      loc_14DE(pc)

loc_148C:
  00148C  2e2efeca             move.l   -$136(a6), d7
  001490  67000012             beq.w    loc_14A4
  001494  42aefeca             clr.l    -$136(a6)
  001498  2f2efec6             move.l   -$13a(a6), -(a7)
  00149C  4267                 clr.w    -(a7)
  00149E  a963                 _SetControlValue                         ; trap $A963
  0014A0  6000fd42             bra.w    loc_11E4

loc_14A4:
  0014A4  2d7cfffffffffeca     move.l   #$ffffffff, -$136(a6)
  0014AC  2f2efec6             move.l   -$13a(a6), -(a7)
  0014B0  3f3c0001             move.w   #$1, -(a7)
  0014B4  a963                 _SetControlValue                         ; trap $A963
  0014B6  6000fd2c             bra.w    loc_11E4
  0014BA  4efa0022             jmp      loc_14DE(pc)

loc_14BE:
  0014BE  0640ffff             addi.w   #$ffff, d0
  0014C2  6700ff74             beq.w    loc_1438
  0014C6  5340                 subq.w   #$1, d0
  0014C8  6700ff72             beq.w    loc_143C
  0014CC  5340                 subq.w   #$1, d0
  0014CE  6700ff7e             beq.w    loc_144E
  0014D2  5540                 subq.w   #$2, d0
  0014D4  6700ff62             beq.w    loc_1438
  0014D8  04400023             subi.w   #$23, d0
  0014DC  67ae                 beq.b    loc_148C

loc_14DE:
  0014DE  3e2effee             move.w   -$12(a6), d7
  0014E2  6700ff42             beq.w    loc_1426
  0014E6  426efebe             clr.w    -$142(a6)
  0014EA  426efec0             clr.w    -$140(a6)
  0014EE  422efee6             clr.b    -$11a(a6)
  0014F2  70ff                 moveq    #$ff, d0
  0014F4  486efebe             pea.l    -$142(a6)
  0014F8  221f                 move.l   (a7)+, d1
  0014FA  242dedc2             move.l   -$123e(a5), d2
  0014FE  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  001502  4a40                 tst.w    d0
  001504  67000024             beq.w    loc_152A
  001508  426effec             clr.w    -$14(a6)
  00150C  486efee7             pea.l    -$119(a6)
  001510  201f                 move.l   (a7)+, d0
  001512  486effec             pea.l    -$14(a6)
  001516  221f                 move.l   (a7)+, d1
  001518  242efebe             move.l   -$142(a6), d2
  00151C  262dedc2             move.l   -$123e(a5), d3
  001520  4ead03fa             jsr      $3fa(a5)                        ; -> CODE 9 JT123
  001524  1d6effedfee6         move.b   -$13(a6), -$11a(a6)

loc_152A:
  00152A  4267                 clr.w    -(a7)
  00152C  2f2efec6             move.l   -$13a(a6), -(a7)
  001530  a960                 _GetControlValue                         ; trap $A960
  001532  301f                 move.w   (a7)+, d0
  001534  3d40ffec             move.w   d0, -$14(a6)
  001538  202dedc2             move.l   -$123e(a5), d0
  00153C  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  001540  2f2efff4             move.l   -$c(a6), -(a7)
  001544  a983                 _DisposeDialog                           ; trap $A983
  001546  4280                 clr.l    d0
  001548  6000fa96             bra.w    loc_0FE0
  00154C  285f                 movea.l  (a7)+, a4
  00154E  241f                 move.l   (a7)+, d2
  001550  221f                 move.l   (a7)+, d1
  001552  201f                 move.l   (a7)+, d0
  001554  2f0c                 move.l   a4, -(a7)
  001556  4eba000c             jsr      sub_1564(pc)
  00155A  3f400004             move.w   d0, $4(a7)
  00155E  4e75                 rts
  001560  6000fa7e             bra.w    loc_0FE0

sub_1564:
  001564  4e56ffb2             link.w   a6, #$ffb2
  001568  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  00156E  206efff0             movea.l  -$10(a6), a0
  001572  3010                 move.w   (a0), d0
  001574  4efa00fa             jmp      loc_1670(pc)

loc_1578:
  001578  206efff0             movea.l  -$10(a6), a0
  00157C  20280002             move.l   $2(a0), d0
  001580  0280000000ff         andi.l   #$ff, d0
  001586  4efa003e             jmp      loc_15C6(pc)

loc_158A:
  00158A  202dedc2             move.l   -$123e(a5), d0
  00158E  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  001592  4a80                 tst.l    d0
  001594  66000012             bne.w    loc_15A8
  001598  3f3c0001             move.w   #$1, -(a7)
  00159C  a9c8                 _SysBeep                                 ; trap $A9C8
  00159E  206efff4             movea.l  -$c(a6), a0
  0015A2  4250                 clr.w    (a0)
  0015A4  4efa000a             jmp      loc_15B0(pc)

loc_15A8:
  0015A8  206efff4             movea.l  -$c(a6), a0
  0015AC  30bc0001             move.w   #$1, (a0)

loc_15B0:
  0015B0  70ff                 moveq    #$ff, d0

loc_15B2:
  0015B2  4e5e                 unlk     a6
  0015B4  4e75                 rts

loc_15B6:
  0015B6  206efff4             movea.l  -$c(a6), a0
  0015BA  30bc0028             move.w   #$28, (a0)
  0015BE  70ff                 moveq    #$ff, d0
  0015C0  60f0                 bra.b    loc_15B2
  0015C2  4efa0012             jmp      loc_15D6(pc)

loc_15C6:
  0015C6  0680fffffffd         addi.l   #$fffffffd, d0
  0015CC  67bc                 beq.b    loc_158A
  0015CE  5d80                 subq.l   #$6, d0
  0015D0  67e4                 beq.b    loc_15B6
  0015D2  5980                 subq.l   #$4, d0
  0015D4  67b4                 beq.b    loc_158A

loc_15D6:
  0015D6  3f3c0001             move.w   #$1, -(a7)
  0015DA  a9c8                 _SysBeep                                 ; trap $A9C8
  0015DC  4efa00a2             jmp      loc_1680(pc)

loc_15E0:
  0015E0  206efff0             movea.l  -$10(a6), a0
  0015E4  2d68000affda         move.l   $a(a0), -$26(a6)
  0015EA  486effda             pea.l    -$26(a6)
  0015EE  a871                 _GlobalToLocal                           ; trap $A871
  0015F0  2f2effec             move.l   -$14(a6), -(a7)
  0015F4  3f3c0004             move.w   #$4, -(a7)
  0015F8  486effea             pea.l    -$16(a6)
  0015FC  486effe6             pea.l    -$1a(a6)
  001600  486effde             pea.l    -$22(a6)
  001604  a98d                 _GetDialogItem                           ; trap $A98D
  001606  4227                 clr.b    -(a7)
  001608  2f2effda             move.l   -$26(a6), -(a7)
  00160C  486effde             pea.l    -$22(a6)
  001610  a8ad                 _PtInRect                                ; trap $A8AD
  001612  101f                 move.b   (a7)+, d0
  001614  4a00                 tst.b    d0
  001616  67000050             beq.w    loc_1668
  00161A  206efff0             movea.l  -$10(a6), a0
  00161E  3228000e             move.w   $e(a0), d1
  001622  48c1                 ext.l    d1
  001624  202effda             move.l   -$26(a6), d0
  001628  242dedc2             move.l   -$123e(a5), d2
  00162C  4ead03f2             jsr      $3f2(a5)                        ; -> CODE 9 JT122
  001630  3d40ffea             move.w   d0, -$16(a6)
  001634  2f2effec             move.l   -$14(a6), -(a7)
  001638  3f3c0001             move.w   #$1, -(a7)
  00163C  486effea             pea.l    -$16(a6)
  001640  486effe6             pea.l    -$1a(a6)
  001644  486effde             pea.l    -$22(a6)
  001648  a98d                 _GetDialogItem                           ; trap $A98D
  00164A  2f2effe6             move.l   -$1a(a6), -(a7)
  00164E  202dedc2             move.l   -$123e(a5), d0
  001652  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  001656  4a80                 tst.l    d0
  001658  6704                 beq.b    loc_165E
  00165A  4200                 clr.b    d0
  00165C  6004                 bra.b    loc_1662

loc_165E:
  00165E  103c00ff             move.b   #$ff, d0

loc_1662:
  001662  4880                 ext.w    d0
  001664  3f00                 move.w   d0, -(a7)
  001666  a95d                 _HiliteControl                           ; trap $A95D

loc_1668:
  001668  4efa0016             jmp      loc_1680(pc)
  00166C  4efa0012             jmp      loc_1680(pc)

loc_1670:
  001670  0c400001             cmpi.w   #$1, d0
  001674  6700ff6a             beq.w    loc_15E0
  001678  0c400003             cmpi.w   #$3, d0
  00167C  6700fefa             beq.w    loc_1578

loc_1680:
  001680  4280                 clr.l    d0
  001682  6000ff2e             bra.w    loc_15B2

JT162:
  001686  4e56feac             link.w   a6, #$feac
  00168A  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  001690  4280                 clr.l    d0
  001692  4281                 clr.l    d1
  001694  242efff0             move.l   -$10(a6), d2
  001698  4ead0362             jsr      $362(a5)                        ; -> CODE 9 JT104
  00169C  41edf130             lea.l    -$ed0(a5), a0
  0016A0  302df12e             move.w   -$ed2(a5), d0
  0016A4  c1fc019a             muls.w   #$19a, d0
  0016A8  d1c0                 adda.l   d0, a0
  0016AA  2050                 movea.l  (a0), a0
  0016AC  2050                 movea.l  (a0), a0
  0016AE  2d680014ffdc         move.l   $14(a0), -$24(a6)
  0016B4  202effdc             move.l   -$24(a6), d0
  0016B8  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0016BC  2d40ffe8             move.l   d0, -$18(a6)
  0016C0  206effdc             movea.l  -$24(a6), a0
  0016C4  a029                 _HLock                                   ; trap $A029
  0016C6  206effdc             movea.l  -$24(a6), a0
  0016CA  2050                 movea.l  (a0), a0
  0016CC  226effdc             movea.l  -$24(a6), a1
  0016D0  2251                 movea.l  (a1), a1
  0016D2  1029000d             move.b   $d(a1), d0
  0016D6  e508                 lsl.b    #$2, d0
  0016D8  024000ff             andi.w   #$ff, d0
  0016DC  02800000ffff         andi.l   #$ffff, d0
  0016E2  d1c0                 adda.l   d0, a0
  0016E4  d1fc00000010         adda.l   #$10, a0
  0016EA  2d48ffd8             move.l   a0, -$28(a6)
  0016EE  426effec             clr.w    -$14(a6)
  0016F2  426effee             clr.w    -$12(a6)
  0016F6  42aeffe4             clr.l    -$1c(a6)

loc_16FA:
  0016FA  202effe4             move.l   -$1c(a6), d0
  0016FE  b0aeffe8             cmp.l    -$18(a6), d0
  001702  6c000280             bge.w    loc_1984
  001706  206effd8             movea.l  -$28(a6), a0
  00170A  2050                 movea.l  (a0), a0
  00170C  2d50ffd4             move.l   (a0), -$2c(a6)
  001710  206effd4             movea.l  -$2c(a6), a0
  001714  082800010005         btst.b   #$1, $5(a0)
  00171A  67000006             beq.w    loc_1722
  00171E  4efa0258             jmp      loc_1978(pc)

loc_1722:
  001722  202efff4             move.l   -$c(a6), d0
  001726  4efa0194             jmp      loc_18BC(pc)
  00172A  206effd4             movea.l  -$2c(a6), a0
  00172E  3e28000e             move.w   $e(a0), d7
  001732  66000014             bne.w    loc_1748
  001736  206effd4             movea.l  -$2c(a6), a0
  00173A  082800040004         btst.b   #$4, $4(a0)
  001740  67000006             beq.w    loc_1748
  001744  4efa0232             jmp      loc_1978(pc)

loc_1748:
  001748  206effd4             movea.l  -$2c(a6), a0
  00174C  082800000005         btst.b   #$0, $5(a0)
  001752  67000006             beq.w    loc_175A
  001756  4efa0220             jmp      loc_1978(pc)

loc_175A:
  00175A  2d7cffffffffffe0     move.l   #$ffffffff, -$20(a6)
  001762  4efa0178             jmp      loc_18DC(pc)
  001766  206effd4             movea.l  -$2c(a6), a0
  00176A  082800040004         btst.b   #$4, $4(a0)
  001770  67000006             beq.w    loc_1778
  001774  4efa0202             jmp      loc_1978(pc)

loc_1778:
  001778  206effd4             movea.l  -$2c(a6), a0
  00177C  0c280008000c         cmpi.b   #$8, $c(a0)
  001782  67000006             beq.w    loc_178A
  001786  4efa01f0             jmp      loc_1978(pc)

loc_178A:
  00178A  206effd4             movea.l  -$2c(a6), a0
  00178E  3e28000e             move.w   $e(a0), d7
  001792  67000006             beq.w    loc_179A
  001796  4efa01e0             jmp      loc_1978(pc)

loc_179A:
  00179A  206effd4             movea.l  -$2c(a6), a0
  00179E  082800050004         btst.b   #$5, $4(a0)
  0017A4  67000006             beq.w    loc_17AC
  0017A8  4efa01ce             jmp      loc_1978(pc)

loc_17AC:
  0017AC  42aeffe0             clr.l    -$20(a6)
  0017B0  4efa012a             jmp      loc_18DC(pc)
  0017B4  206effd4             movea.l  -$2c(a6), a0
  0017B8  082800040004         btst.b   #$4, $4(a0)
  0017BE  67000006             beq.w    loc_17C6
  0017C2  4efa01b4             jmp      loc_1978(pc)

loc_17C6:
  0017C6  206effd4             movea.l  -$2c(a6), a0
  0017CA  0c280001000c         cmpi.b   #$1, $c(a0)
  0017D0  67000006             beq.w    loc_17D8
  0017D4  4efa01a2             jmp      loc_1978(pc)

loc_17D8:
  0017D8  206effd4             movea.l  -$2c(a6), a0
  0017DC  0c280001000d         cmpi.b   #$1, $d(a0)
  0017E2  63000006             bls.w    loc_17EA
  0017E6  4efa0190             jmp      loc_1978(pc)

loc_17EA:
  0017EA  206effd4             movea.l  -$2c(a6), a0
  0017EE  082800050004         btst.b   #$5, $4(a0)
  0017F4  67000006             beq.w    loc_17FC
  0017F8  4efa017e             jmp      loc_1978(pc)

loc_17FC:
  0017FC  42aeffe0             clr.l    -$20(a6)
  001800  4efa00da             jmp      loc_18DC(pc)
  001804  206effd4             movea.l  -$2c(a6), a0
  001808  082800040004         btst.b   #$4, $4(a0)
  00180E  67000006             beq.w    loc_1816
  001812  4efa0164             jmp      loc_1978(pc)

loc_1816:
  001816  206effd4             movea.l  -$2c(a6), a0
  00181A  082800030004         btst.b   #$3, $4(a0)
  001820  67000006             beq.w    loc_1828
  001824  4efa0152             jmp      loc_1978(pc)

loc_1828:
  001828  206effd4             movea.l  -$2c(a6), a0
  00182C  3e28000e             move.w   $e(a0), d7
  001830  67000006             beq.w    loc_1838
  001834  4efa0142             jmp      loc_1978(pc)

loc_1838:
  001838  2d7cffffffffffe0     move.l   #$ffffffff, -$20(a6)
  001840  4efa009a             jmp      loc_18DC(pc)
  001844  206effd4             movea.l  -$2c(a6), a0
  001848  082800040004         btst.b   #$4, $4(a0)
  00184E  67000006             beq.w    loc_1856
  001852  4efa0124             jmp      loc_1978(pc)

loc_1856:
  001856  206effd4             movea.l  -$2c(a6), a0
  00185A  082800050004         btst.b   #$5, $4(a0)
  001860  67000006             beq.w    loc_1868
  001864  4efa0112             jmp      loc_1978(pc)

loc_1868:
  001868  206effd4             movea.l  -$2c(a6), a0
  00186C  3e28000e             move.w   $e(a0), d7
  001870  67000006             beq.w    loc_1878
  001874  4efa0102             jmp      loc_1978(pc)

loc_1878:
  001878  2d7cffffffffffe0     move.l   #$ffffffff, -$20(a6)
  001880  4efa005a             jmp      loc_18DC(pc)
  001884  206effd4             movea.l  -$2c(a6), a0
  001888  082800040004         btst.b   #$4, $4(a0)
  00188E  67000006             beq.w    loc_1896
  001892  4efa00e4             jmp      loc_1978(pc)

loc_1896:
  001896  206effd4             movea.l  -$2c(a6), a0
  00189A  3e28000e             move.w   $e(a0), d7
  00189E  67000006             beq.w    loc_18A6
  0018A2  4efa00d4             jmp      loc_1978(pc)

loc_18A6:
  0018A6  2d7cffffffffffe0     move.l   #$ffffffff, -$20(a6)
  0018AE  4efa002c             jmp      loc_18DC(pc)

loc_18B2:
  0018B2  4280                 clr.l    d0

loc_18B4:
  0018B4  4e5e                 unlk     a6
  0018B6  4e75                 rts
  0018B8  4efa0022             jmp      loc_18DC(pc)

loc_18BC:
  0018BC  0c8000000005         cmpi.l   #$5, d0
  0018C2  62ee                 bhi.b    loc_18B2
  0018C4  e348                 lsl.w    #$1, d0
  0018C6  303b0006             move.w   $18ce(pc, d0.w), d0
  0018CA  4efb0002             jmp      $18ce(pc, d0.w)
  0018CE  fe5c                 dc.w     $fe5c
  0018D0  fe98                 dc.w     $fe98
  0018D2  fee6                 dc.w     $fee6
  0018D4  ff36                 dc.w     $ff36
  0018D6  ff76                 dc.w     $ff76
  0018D8  ffb6                 dc.w     $ffb6
  0018DA  60d6                 bra.b    loc_18B2

loc_18DC:
  0018DC  206effd8             movea.l  -$28(a6), a0
  0018E0  2050                 movea.l  (a0), a0
  0018E2  a029                 _HLock                                   ; trap $A029
  0018E4  322effec             move.w   -$14(a6), d1
  0018E8  48c1                 ext.l    d1
  0018EA  7001                 moveq    #$1, d0
  0018EC  242efff0             move.l   -$10(a6), d2
  0018F0  4ead039a             jsr      $39a(a5)                        ; -> CODE 9 JT111
  0018F4  2e2effe0             move.l   -$20(a6), d7
  0018F8  6700003c             beq.w    loc_1936
  0018FC  206effd4             movea.l  -$2c(a6), a0
  001900  0c280008000c         cmpi.b   #$8, $c(a0)
  001906  6600001a             bne.w    loc_1922
  00190A  41fa0539             lea.l    $1e45(pc), a0
  00190E  2008                 move.l   a0, d0
  001910  7201                 moveq    #$1, d1
  001912  242effec             move.l   -$14(a6), d2
  001916  262efff0             move.l   -$10(a6), d3
  00191A  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118
  00191E  4efa0016             jmp      loc_1936(pc)

loc_1922:
  001922  41fa0526             lea.l    $1e4a(pc), a0
  001926  2008                 move.l   a0, d0
  001928  7201                 moveq    #$1, d1
  00192A  242effec             move.l   -$14(a6), d2
  00192E  262efff0             move.l   -$10(a6), d3
  001932  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118

loc_1936:
  001936  206effd4             movea.l  -$2c(a6), a0
  00193A  20680008             movea.l  $8(a0), a0
  00193E  a029                 _HLock                                   ; trap $A029
  001940  206effd4             movea.l  -$2c(a6), a0
  001944  20680008             movea.l  $8(a0), a0
  001948  a025                 _GetHandleSize                           ; trap $A025
  00194A  2200                 move.l   d0, d1
  00194C  206effd4             movea.l  -$2c(a6), a0
  001950  20680008             movea.l  $8(a0), a0
  001954  2010                 move.l   (a0), d0
  001956  242effec             move.l   -$14(a6), d2
  00195A  262efff0             move.l   -$10(a6), d3
  00195E  4ead03d2             jsr      $3d2(a5)                        ; -> CODE 9 JT118
  001962  206effd4             movea.l  -$2c(a6), a0
  001966  20680008             movea.l  $8(a0), a0
  00196A  a02a                 _HUnlock                                 ; trap $A02A
  00196C  526effec             addq.w   #$1, -$14(a6)
  001970  206effd8             movea.l  -$28(a6), a0
  001974  2050                 movea.l  (a0), a0
  001976  a02a                 _HUnlock                                 ; trap $A02A

loc_1978:
  001978  50aeffd8             addq.l   #$8, -$28(a6)
  00197C  52aeffe4             addq.l   #$1, -$1c(a6)
  001980  6000fd78             bra.w    loc_16FA

loc_1984:
  001984  206effdc             movea.l  -$24(a6), a0
  001988  a02a                 _HUnlock                                 ; trap $A02A
  00198A  302effec             move.w   -$14(a6), d0
  00198E  48c0                 ext.l    d0
  001990  6000ff22             bra.w    loc_18B4

sub_1994:
  001994  4e56fd28             link.w   a6, #$fd28
  001998  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00199E  42a7                 clr.l    -(a7)
  0019A0  a924                 _FrontWindow                             ; trap $A924
  0019A2  205f                 movea.l  (a7)+, a0
  0019A4  2d48ffec             move.l   a0, -$14(a6)
  0019A8  206effec             movea.l  -$14(a6), a0
  0019AC  0c680080006c         cmpi.w   #$80, $6c(a0)
  0019B2  6700000c             beq.w    loc_19C0
  0019B6  3f3c0001             move.w   #$1, -(a7)
  0019BA  a9c8                 _SysBeep                                 ; trap $A9C8

loc_19BC:
  0019BC  4e5e                 unlk     a6
  0019BE  4e75                 rts

loc_19C0:
  0019C0  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  0019C4  486efee2             pea.l    -$11e(a6)
  0019C8  201f                 move.l   (a7)+, d0
  0019CA  223c00000154         move.l   #$154, d1
  0019D0  242efff4             move.l   -$c(a6), d2
  0019D4  4ead0392             jsr      $392(a5)                        ; -> CODE 9 JT110
  0019D8  2f2effec             move.l   -$14(a6), -(a7)
  0019DC  486efde2             pea.l    -$21e(a6)
  0019E0  a919                 _GetWTitle                               ; trap $A919
  0019E2  486efee2             pea.l    -$11e(a6)
  0019E6  486efde2             pea.l    -$21e(a6)
  0019EA  487a0458             pea.l    $1e44(pc)
  0019EE  487a0454             pea.l    $1e44(pc)
  0019F2  a98b                 _ParamText                               ; trap $A98B
  0019F4  42a7                 clr.l    -(a7)
  0019F6  3f3c015b             move.w   #$15b, -(a7)
  0019FA  42a7                 clr.l    -(a7)
  0019FC  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001A02  a97c                 _GetNewDialog                            ; trap $A97C
  001A04  205f                 movea.l  (a7)+, a0
  001A06  2d48fff0             move.l   a0, -$10(a6)
  001A0A  2f2efff0             move.l   -$10(a6), -(a7)
  001A0E  3f3c0001             move.w   #$1, -(a7)
  001A12  486effe8             pea.l    -$18(a6)
  001A16  486efdbe             pea.l    -$242(a6)
  001A1A  486efdda             pea.l    -$226(a6)
  001A1E  a98d                 _GetDialogItem                           ; trap $A98D
  001A20  2f2efff0             move.l   -$10(a6), -(a7)
  001A24  a873                 _SetPort                                 ; trap $A873
  001A26  2f2efff0             move.l   -$10(a6), -(a7)
  001A2A  3f3c0003             move.w   #$3, -(a7)
  001A2E  486effe8             pea.l    -$18(a6)
  001A32  486efdca             pea.l    -$236(a6)
  001A36  486efdda             pea.l    -$226(a6)
  001A3A  a98d                 _GetDialogItem                           ; trap $A98D
  001A3C  046e000ffde0         subi.w   #$f, -$220(a6)
  001A42  486efdd2             pea.l    -$22e(a6)
  001A46  4267                 clr.w    -(a7)
  001A48  4267                 clr.w    -(a7)
  001A4A  3f3c0001             move.w   #$1, -(a7)
  001A4E  4267                 clr.w    -(a7)
  001A50  a8a7                 _SetRect                                 ; trap $A8A7
  001A52  3d7c00c8fdbc         move.w   #$c8, -$244(a6)
  001A58  3d7c0010fdba         move.w   #$10, -$246(a6)
  001A5E  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001A64  42a7                 clr.l    -(a7)
  001A66  486efdda             pea.l    -$226(a6)
  001A6A  201f                 move.l   (a7)+, d0
  001A6C  486efdd2             pea.l    -$22e(a6)
  001A70  221f                 move.l   (a7)+, d1
  001A72  242efdba             move.l   -$246(a6), d2
  001A76  4283                 clr.l    d3
  001A78  282efff0             move.l   -$10(a6), d4
  001A7C  7aff                 moveq    #$ff, d5
  001A7E  4286                 clr.l    d6
  001A80  4ead038a             jsr      $38a(a5)                        ; -> CODE 9 JT109
  001A84  504f                 addq.w   #$8, a7
  001A86  2b48edc2             move.l   a0, -$123e(a5)
  001A8A  206dedc2             movea.l  -$123e(a5), a0
  001A8E  2050                 movea.l  (a0), a0
  001A90  002800540024         ori.b    #$54, $24(a0)
  001A96  2f2efff0             move.l   -$10(a6), -(a7)
  001A9A  3f3c0001             move.w   #$1, -(a7)
  001A9E  486effe8             pea.l    -$18(a6)
  001AA2  486efdca             pea.l    -$236(a6)
  001AA6  486efdda             pea.l    -$226(a6)
  001AAA  a98d                 _GetDialogItem                           ; trap $A98D
  001AAC  486efdda             pea.l    -$226(a6)
  001AB0  3f3cfffc             move.w   #$fffc, -(a7)
  001AB4  3f3cfffc             move.w   #$fffc, -(a7)
  001AB8  a8a9                 _InsetRect                               ; trap $A8A9
  001ABA  3f3c0003             move.w   #$3, -(a7)
  001ABE  3f3c0003             move.w   #$3, -(a7)
  001AC2  a89b                 _PenSize                                 ; trap $A89B
  001AC4  486efdda             pea.l    -$226(a6)
  001AC8  3f3c0010             move.w   #$10, -(a7)
  001ACC  3f3c0010             move.w   #$10, -(a7)
  001AD0  a8b0                 _FrameRoundRect                          ; trap $A8B0
  001AD2  a89e                 _PenNormal                               ; trap $A89E
  001AD4  2f2efff0             move.l   -$10(a6), -(a7)
  001AD8  3f3c0003             move.w   #$3, -(a7)
  001ADC  486effe8             pea.l    -$18(a6)
  001AE0  486efdca             pea.l    -$236(a6)
  001AE4  486efdda             pea.l    -$226(a6)
  001AE8  a98d                 _GetDialogItem                           ; trap $A98D
  001AEA  486efdda             pea.l    -$226(a6)
  001AEE  3f3cffff             move.w   #$ffff, -(a7)
  001AF2  3f3cffff             move.w   #$ffff, -(a7)
  001AF6  a8a9                 _InsetRect                               ; trap $A8A9
  001AF8  486efdda             pea.l    -$226(a6)
  001AFC  a8a1                 _FrameRect                               ; trap $A8A1
  001AFE  2f2efdbe             move.l   -$242(a6), -(a7)
  001B02  3f3c00ff             move.w   #$ff, -(a7)
  001B06  a95d                 _HiliteControl                           ; trap $A95D
  001B08  2f2efff0             move.l   -$10(a6), -(a7)
  001B0C  3f3c0003             move.w   #$3, -(a7)
  001B10  486effe8             pea.l    -$18(a6)
  001B14  486efdca             pea.l    -$236(a6)
  001B18  486efdda             pea.l    -$226(a6)
  001B1C  a98d                 _GetDialogItem                           ; trap $A98D
  001B1E  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  001B22  4280                 clr.l    d0
  001B24  4281                 clr.l    d1
  001B26  242dedc2             move.l   -$123e(a5), d2
  001B2A  4ead0362             jsr      $362(a5)                        ; -> CODE 9 JT104
  001B2E  4280                 clr.l    d0
  001B30  222dedc2             move.l   -$123e(a5), d1
  001B34  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  001B38  202dedc2             move.l   -$123e(a5), d0
  001B3C  222efff4             move.l   -$c(a6), d1
  001B40  4ebafb44             jsr      JT162(pc)
  001B44  2d40fdaa             move.l   d0, -$256(a6)
  001B48  70ff                 moveq    #$ff, d0
  001B4A  222dedc2             move.l   -$123e(a5), d1
  001B4E  4ead0382             jsr      $382(a5)                        ; -> CODE 9 JT108
  001B52  486efdda             pea.l    -$226(a6)
  001B56  a928                 _InvalRect                               ; trap $A928
  001B58  426efdba             clr.w    -$246(a6)
  001B5C  426efdbc             clr.w    -$244(a6)
  001B60  202efdba             move.l   -$246(a6), d0
  001B64  222dedc2             move.l   -$123e(a5), d1
  001B68  4ead0402             jsr      $402(a5)                        ; -> CODE 9 JT124
  001B6C  206efff0             movea.l  -$10(a6), a0
  001B70  20280076             move.l   $76(a0), d0
  001B74  222dedc2             move.l   -$123e(a5), d1
  001B78  4ead03b2             jsr      $3b2(a5)                        ; -> CODE 9 JT114
  001B7C  2e2efdaa             move.l   -$256(a6), d7
  001B80  6600003e             bne.w    loc_1BC0
  001B84  42a7                 clr.l    -(a7)
  001B86  3f3c0154             move.w   #$154, -(a7)
  001B8A  a9ba                 _GetString                               ; trap $A9BA
  001B8C  205f                 movea.l  (a7)+, a0
  001B8E  2d48ffe2             move.l   a0, -$1e(a6)
  001B92  206effe2             movea.l  -$1e(a6), a0
  001B96  a029                 _HLock                                   ; trap $A029
  001B98  302efddc             move.w   -$224(a6), d0
  001B9C  5840                 addq.w   #$4, d0
  001B9E  3f00                 move.w   d0, -(a7)
  001BA0  302efdda             move.w   -$226(a6), d0
  001BA4  06400010             addi.w   #$10, d0
  001BA8  3f00                 move.w   d0, -(a7)
  001BAA  a893                 _MoveTo                                  ; trap $A893
  001BAC  206effe2             movea.l  -$1e(a6), a0
  001BB0  2f10                 move.l   (a0), -(a7)
  001BB2  a884                 _DrawString                              ; trap $A884
  001BB4  206effe2             movea.l  -$1e(a6), a0
  001BB8  a02a                 _HUnlock                                 ; trap $A02A
  001BBA  206effe2             movea.l  -$1e(a6), a0
  001BBE  a049                 _HPurge                                  ; trap $A049

loc_1BC0:
  001BC0  a850                 _InitCursor                              ; trap $A850

loc_1BC2:
  001BC2  487a0146             pea.l    $1d0a(pc)
  001BC6  486effea             pea.l    -$16(a6)
  001BCA  a991                 _ModalDialog                             ; trap $A991
  001BCC  302effea             move.w   -$16(a6), d0
  001BD0  4efa001c             jmp      loc_1BEE(pc)

loc_1BD4:
  001BD4  4efa0024             jmp      loc_1BFA(pc)

loc_1BD8:
  001BD8  202dedc2             move.l   -$123e(a5), d0
  001BDC  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  001BE0  2f2efff0             move.l   -$10(a6), -(a7)
  001BE4  a983                 _DisposeDialog                           ; trap $A983
  001BE6  6000fdd4             bra.w    loc_19BC
  001BEA  4efa000e             jmp      loc_1BFA(pc)

loc_1BEE:
  001BEE  0c400001             cmpi.w   #$1, d0
  001BF2  67e0                 beq.b    loc_1BD4
  001BF4  0c400002             cmpi.w   #$2, d0
  001BF8  67de                 beq.b    loc_1BD8

loc_1BFA:
  001BFA  3e2effea             move.w   -$16(a6), d7
  001BFE  67c2                 beq.b    loc_1BC2
  001C00  426efdba             clr.w    -$246(a6)
  001C04  426efdbc             clr.w    -$244(a6)

loc_1C08:
  001C08  70ff                 moveq    #$ff, d0
  001C0A  486efdba             pea.l    -$246(a6)
  001C0E  221f                 move.l   (a7)+, d1
  001C10  242dedc2             move.l   -$123e(a5), d2
  001C14  4ead03ca             jsr      $3ca(a5)                        ; -> CODE 9 JT117
  001C18  4a40                 tst.w    d0
  001C1A  66000006             bne.w    loc_1C22
  001C1E  4efa00d6             jmp      loc_1CF6(pc)

loc_1C22:
  001C22  486effea             pea.l    -$16(a6)
  001C26  201f                 move.l   (a7)+, d0
  001C28  486effe8             pea.l    -$18(a6)
  001C2C  221f                 move.l   (a7)+, d1
  001C2E  242efdba             move.l   -$246(a6), d2
  001C32  262dedc2             move.l   -$123e(a5), d3
  001C36  4ead03da             jsr      $3da(a5)                        ; -> CODE 9 JT119
  001C3A  206dedc2             movea.l  -$123e(a5), a0
  001C3E  2050                 movea.l  (a0), a0
  001C40  20680050             movea.l  $50(a0), a0
  001C44  a029                 _HLock                                   ; trap $A029
  001C46  342effe8             move.w   -$18(a6), d2
  001C4A  5342                 subq.w   #$1, d2
  001C4C  48c2                 ext.l    d2
  001C4E  206dedc2             movea.l  -$123e(a5), a0
  001C52  2050                 movea.l  (a0), a0
  001C54  20680050             movea.l  $50(a0), a0
  001C58  2050                 movea.l  (a0), a0
  001C5A  d0eeffea             adda.w   -$16(a6), a0
  001C5E  4280                 clr.l    d0
  001C60  5288                 addq.l   #$1, a0
  001C62  2208                 move.l   a0, d1
  001C64  486efdce             pea.l    -$232(a6)
  001C68  261f                 move.l   (a7)+, d3
  001C6A  4284                 clr.l    d4
  001C6C  4285                 clr.l    d5
  001C6E  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  001C72  2d40fdca             move.l   d0, -$236(a6)
  001C76  206dedc2             movea.l  -$123e(a5), a0
  001C7A  2050                 movea.l  (a0), a0
  001C7C  20680050             movea.l  $50(a0), a0
  001C80  a02a                 _HUnlock                                 ; trap $A02A
  001C82  202efff4             move.l   -$c(a6), d0
  001C86  4efa0046             jmp      loc_1CCE(pc)

loc_1C8A:
  001C8A  4280                 clr.l    d0
  001C8C  222efdce             move.l   -$232(a6), d1
  001C90  4282                 clr.l    d2
  001C92  4ead028a             jsr      $28a(a5)                        ; -> CODE 5 JT77
  001C96  2d40fdca             move.l   d0, -$236(a6)
  001C9A  2e2efdca             move.l   -$236(a6), d7
  001C9E  6600000e             bne.w    loc_1CAE
  001CA2  202efdce             move.l   -$232(a6), d0
  001CA6  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001CAA  2d40fdca             move.l   d0, -$236(a6)

loc_1CAE:
  001CAE  4efa002e             jmp      loc_1CDE(pc)

loc_1CB2:
  001CB2  206efdce             movea.l  -$232(a6), a0
  001CB6  2050                 movea.l  (a0), a0
  001CB8  08e800050004         bset.b   #$5, $4(a0)

loc_1CBE:
  001CBE  206efdce             movea.l  -$232(a6), a0
  001CC2  2050                 movea.l  (a0), a0
  001CC4  08e800040004         bset.b   #$4, $4(a0)
  001CCA  4efa0012             jmp      loc_1CDE(pc)

loc_1CCE:
  001CCE  0680fffffffd         addi.l   #$fffffffd, d0
  001CD4  67b4                 beq.b    loc_1C8A
  001CD6  5380                 subq.l   #$1, d0
  001CD8  67d8                 beq.b    loc_1CB2
  001CDA  5380                 subq.l   #$1, d0
  001CDC  67e0                 beq.b    loc_1CBE

loc_1CDE:
  001CDE  70ff                 moveq    #$ff, d0
  001CE0  72ff                 moveq    #$ff, d1
  001CE2  486efdba             pea.l    -$246(a6)
  001CE6  241f                 move.l   (a7)+, d2
  001CE8  262dedc2             move.l   -$123e(a5), d3
  001CEC  4ead040a             jsr      $40a(a5)                        ; -> CODE 9 JT125
  001CF0  4a40                 tst.w    d0
  001CF2  6600ff14             bne.w    loc_1C08

loc_1CF6:
  001CF6  202dedc2             move.l   -$123e(a5), d0
  001CFA  4ead0422             jsr      $422(a5)                        ; -> CODE 9 JT128
  001CFE  2f2efff0             move.l   -$10(a6), -(a7)
  001D02  a983                 _DisposeDialog                           ; trap $A983
  001D04  4280                 clr.l    d0
  001D06  6000fcb4             bra.w    loc_19BC
  001D0A  285f                 movea.l  (a7)+, a4
  001D0C  241f                 move.l   (a7)+, d2
  001D0E  221f                 move.l   (a7)+, d1
  001D10  201f                 move.l   (a7)+, d0
  001D12  2f0c                 move.l   a4, -(a7)
  001D14  4eba000c             jsr      sub_1D22(pc)
  001D18  3f400004             move.w   d0, $4(a7)
  001D1C  4e75                 rts
  001D1E  6000fc9c             bra.w    loc_19BC

sub_1D22:
  001D22  4e56ffb2             link.w   a6, #$ffb2
  001D26  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  001D2C  206efff0             movea.l  -$10(a6), a0
  001D30  3010                 move.w   (a0), d0
  001D32  4efa00fa             jmp      loc_1E2E(pc)

loc_1D36:
  001D36  206efff0             movea.l  -$10(a6), a0
  001D3A  20280002             move.l   $2(a0), d0
  001D3E  0280000000ff         andi.l   #$ff, d0
  001D44  4efa003e             jmp      loc_1D84(pc)

loc_1D48:
  001D48  202dedc2             move.l   -$123e(a5), d0
  001D4C  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  001D50  4a80                 tst.l    d0
  001D52  66000012             bne.w    loc_1D66
  001D56  3f3c0001             move.w   #$1, -(a7)
  001D5A  a9c8                 _SysBeep                                 ; trap $A9C8
  001D5C  206efff4             movea.l  -$c(a6), a0
  001D60  4250                 clr.w    (a0)
  001D62  4efa000a             jmp      loc_1D6E(pc)

loc_1D66:
  001D66  206efff4             movea.l  -$c(a6), a0
  001D6A  30bc0001             move.w   #$1, (a0)

loc_1D6E:
  001D6E  70ff                 moveq    #$ff, d0

loc_1D70:
  001D70  4e5e                 unlk     a6
  001D72  4e75                 rts

loc_1D74:
  001D74  206efff4             movea.l  -$c(a6), a0
  001D78  30bc0028             move.w   #$28, (a0)
  001D7C  70ff                 moveq    #$ff, d0
  001D7E  60f0                 bra.b    loc_1D70
  001D80  4efa0012             jmp      loc_1D94(pc)

loc_1D84:
  001D84  0680fffffffd         addi.l   #$fffffffd, d0
  001D8A  67bc                 beq.b    loc_1D48
  001D8C  5d80                 subq.l   #$6, d0
  001D8E  67e4                 beq.b    loc_1D74
  001D90  5980                 subq.l   #$4, d0
  001D92  67b4                 beq.b    loc_1D48

loc_1D94:
  001D94  3f3c0001             move.w   #$1, -(a7)
  001D98  a9c8                 _SysBeep                                 ; trap $A9C8
  001D9A  4efa00a2             jmp      loc_1E3E(pc)

loc_1D9E:
  001D9E  206efff0             movea.l  -$10(a6), a0
  001DA2  2d68000affda         move.l   $a(a0), -$26(a6)
  001DA8  486effda             pea.l    -$26(a6)
  001DAC  a871                 _GlobalToLocal                           ; trap $A871
  001DAE  2f2effec             move.l   -$14(a6), -(a7)
  001DB2  3f3c0003             move.w   #$3, -(a7)
  001DB6  486effea             pea.l    -$16(a6)
  001DBA  486effe6             pea.l    -$1a(a6)
  001DBE  486effde             pea.l    -$22(a6)
  001DC2  a98d                 _GetDialogItem                           ; trap $A98D
  001DC4  4227                 clr.b    -(a7)
  001DC6  2f2effda             move.l   -$26(a6), -(a7)
  001DCA  486effde             pea.l    -$22(a6)
  001DCE  a8ad                 _PtInRect                                ; trap $A8AD
  001DD0  101f                 move.b   (a7)+, d0
  001DD2  4a00                 tst.b    d0
  001DD4  67000050             beq.w    loc_1E26
  001DD8  206efff0             movea.l  -$10(a6), a0
  001DDC  3228000e             move.w   $e(a0), d1
  001DE0  48c1                 ext.l    d1
  001DE2  202effda             move.l   -$26(a6), d0
  001DE6  242dedc2             move.l   -$123e(a5), d2
  001DEA  4ead03f2             jsr      $3f2(a5)                        ; -> CODE 9 JT122
  001DEE  3d40ffea             move.w   d0, -$16(a6)
  001DF2  2f2effec             move.l   -$14(a6), -(a7)
  001DF6  3f3c0001             move.w   #$1, -(a7)
  001DFA  486effea             pea.l    -$16(a6)
  001DFE  486effe6             pea.l    -$1a(a6)
  001E02  486effde             pea.l    -$22(a6)
  001E06  a98d                 _GetDialogItem                           ; trap $A98D
  001E08  2f2effe6             move.l   -$1a(a6), -(a7)
  001E0C  202dedc2             move.l   -$123e(a5), d0
  001E10  4ead045a             jsr      $45a(a5)                        ; -> CODE 11 JT135
  001E14  4a80                 tst.l    d0
  001E16  6704                 beq.b    loc_1E1C
  001E18  4200                 clr.b    d0
  001E1A  6004                 bra.b    loc_1E20

loc_1E1C:
  001E1C  103c00ff             move.b   #$ff, d0

loc_1E20:
  001E20  4880                 ext.w    d0
  001E22  3f00                 move.w   d0, -(a7)
  001E24  a95d                 _HiliteControl                           ; trap $A95D

loc_1E26:
  001E26  4efa0016             jmp      loc_1E3E(pc)
  001E2A  4efa0012             jmp      loc_1E3E(pc)

loc_1E2E:
  001E2E  0c400001             cmpi.w   #$1, d0
  001E32  6700ff6a             beq.w    loc_1D9E
  001E36  0c400003             cmpi.w   #$3, d0
  001E3A  6700fefa             beq.w    loc_1D36

loc_1E3E:
  001E3E  4280                 clr.l    d0
  001E40  6000ff2e             bra.w    loc_1D70
  001E44  00a9002020002000     ori.l    #$202000, $2000(a1)
