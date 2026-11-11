; CODE 22  (9870 bytes; first jump-table entry at A5+$0730, 20 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT232:
  000000  4e56ff5a             link.w   a6, #$ff5a
  000004  48ee600fffe8         movem.l  d0-d3/a5-a6, -$18(a6)
  00000A  08ae0003ffbc         bclr.b   #$3, -$44(a6)
  000010  08ae0004ffbc         bclr.b   #$4, -$44(a6)
  000016  08ae0005ffbc         bclr.b   #$5, -$44(a6)
  00001C  08ae0006ffbc         bclr.b   #$6, -$44(a6)
  000022  08ae0007ffbc         bclr.b   #$7, -$44(a6)
  000028  422eff9e             clr.b    -$62(a6)
  00002C  422effa0             clr.b    -$60(a6)
  000030  422effa2             clr.b    -$5e(a6)
  000034  422effa4             clr.b    -$5c(a6)
  000038  422effa6             clr.b    -$5a(a6)
  00003C  4280                 clr.l    d0
  00003E  a122                 _NewHandle                               ; trap $A122
  000040  2d48ff82             move.l   a0, -$7e(a6)
  000044  2e2eff82             move.l   -$7e(a6), d7
  000048  66000008             bne.w    loc_0052
  00004C  7003                 moveq    #$3, d0

loc_004E:
  00004E  4e5e                 unlk     a6
  000050  4e75                 rts

loc_0052:
  000052  486effe4             pea.l    -$1c(a6)
  000056  201f                 move.l   (a7)+, d0
  000058  4281                 clr.l    d1
  00005A  7408                 moveq    #$8, d2
  00005C  7601                 moveq    #$1, d3
  00005E  7802                 moveq    #$2, d4
  000060  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000064  2d40ffca             move.l   d0, -$36(a6)
  000068  2e2effca             move.l   -$36(a6), d7
  00006C  6700000e             beq.w    loc_007C
  000070  206eff82             movea.l  -$7e(a6), a0
  000074  a023                 _DisposeHandle                           ; trap $A023
  000076  202effca             move.l   -$36(a6), d0
  00007A  60d2                 bra.b    loc_004E

loc_007C:
  00007C  206effe8             movea.l  -$18(a6), a0
  000080  a029                 _HLock                                   ; trap $A029
  000082  206effe8             movea.l  -$18(a6), a0
  000086  2d50ffe0             move.l   (a0), -$20(a6)
  00008A  206effe0             movea.l  -$20(a6), a0
  00008E  0c280002000d         cmpi.b   #$2, $d(a0)
  000094  6604                 bne.b    loc_009A
  000096  70ff                 moveq    #$ff, d0
  000098  6002                 bra.b    loc_009C

loc_009A:
  00009A  4280                 clr.l    d0

loc_009C:
  00009C  2d40ff8e             move.l   d0, -$72(a6)
  0000A0  2e2eff8e             move.l   -$72(a6), d7
  0000A4  67000010             beq.w    loc_00B6
  0000A8  206effe0             movea.l  -$20(a6), a0
  0000AC  2d680014ff8a         move.l   $14(a0), -$76(a6)
  0000B2  4efa000a             jmp      loc_00BE(pc)

loc_00B6:
  0000B6  2d7c7fffffffff8a     move.l   #$7fffffff, -$76(a6)

loc_00BE:
  0000BE  206effe4             movea.l  -$1c(a6), a0
  0000C2  2050                 movea.l  (a0), a0
  0000C4  2d680014ff92         move.l   $14(a0), -$6e(a6)
  0000CA  206effe0             movea.l  -$20(a6), a0
  0000CE  226effe0             movea.l  -$20(a6), a1
  0000D2  d3d0                 adda.l   (a0), a1
  0000D4  2d49ffda             move.l   a1, -$26(a6)
  0000D8  42aeffc6             clr.l    -$3a(a6)
  0000DC  206effe0             movea.l  -$20(a6), a0
  0000E0  226effe0             movea.l  -$20(a6), a1
  0000E4  1029000d             move.b   $d(a1), d0
  0000E8  e508                 lsl.b    #$2, d0
  0000EA  024000ff             andi.w   #$ff, d0
  0000EE  02800000ffff         andi.l   #$ffff, d0
  0000F4  d1c0                 adda.l   d0, a0
  0000F6  d1fc00000010         adda.l   #$10, a0
  0000FC  2d48ffd6             move.l   a0, -$2a(a6)
  000100  42aeffbe             clr.l    -$42(a6)
  000104  42aeffc2             clr.l    -$3e(a6)
  000108  2d6effd6ffd2         move.l   -$2a(a6), -$2e(a6)
  00010E  2d6eff8aff86         move.l   -$76(a6), -$7a(a6)

loc_0114:
  000114  2e2eff86             move.l   -$7a(a6), d7
  000118  6710                 beq.b    loc_012A
  00011A  206effd6             movea.l  -$2a(a6), a0
  00011E  b1eeffda             cmpa.l   -$26(a6), a0
  000122  6406                 bcc.b    loc_012A
  000124  103c0001             move.b   #$1, d0
  000128  6002                 bra.b    loc_012C

loc_012A:
  00012A  4200                 clr.b    d0

loc_012C:
  00012C  4a00                 tst.b    d0
  00012E  670002c4             beq.w    loc_03F4

loc_0132:
  000132  206effd6             movea.l  -$2a(a6), a0
  000136  1010                 move.b   (a0), d0
  000138  024000ff             andi.w   #$ff, d0
  00013C  41edfbb2             lea.l    -$44e(a5), a0
  000140  02800000ffff         andi.l   #$ffff, d0
  000146  e388                 lsl.l    #$1, d0
  000148  d1c0                 adda.l   d0, a0
  00014A  3010                 move.w   (a0), d0
  00014C  02400080             andi.w   #$80, d0
  000150  4a40                 tst.w    d0
  000152  6700000c             beq.w    loc_0160
  000156  52aeffd6             addq.l   #$1, -$2a(a6)
  00015A  53aeff86             subq.l   #$1, -$7a(a6)
  00015E  60d2                 bra.b    loc_0132

loc_0160:
  000160  206effd6             movea.l  -$2a(a6), a0
  000164  1d50ffde             move.b   (a0), -$22(a6)
  000168  0c2e000dffde         cmpi.b   #$d, -$22(a6)
  00016E  66000006             bne.w    loc_0176
  000172  4efa0280             jmp      loc_03F4(pc)

loc_0176:
  000176  2e2eff86             move.l   -$7a(a6), d7
  00017A  66000006             bne.w    loc_0182
  00017E  4efa0274             jmp      loc_03F4(pc)

loc_0182:
  000182  102effde             move.b   -$22(a6), d0
  000186  024000ff             andi.w   #$ff, d0
  00018A  41edfbb2             lea.l    -$44e(a5), a0
  00018E  02800000ffff         andi.l   #$ffff, d0
  000194  e388                 lsl.l    #$1, d0
  000196  d1c0                 adda.l   d0, a0
  000198  3010                 move.w   (a0), d0
  00019A  02400001             andi.w   #$1, d0
  00019E  4a40                 tst.w    d0
  0001A0  67000246             beq.w    loc_03E8
  0001A4  52aeffd6             addq.l   #$1, -$2a(a6)
  0001A8  206effd6             movea.l  -$2a(a6), a0
  0001AC  5388                 subq.l   #$1, a0
  0001AE  2d48ffd2             move.l   a0, -$2e(a6)
  0001B2  53aeff86             subq.l   #$1, -$7a(a6)
  0001B6  2d7c00000001ffc2     move.l   #$1, -$3e(a6)

loc_01BE:
  0001BE  2e2eff86             move.l   -$7a(a6), d7
  0001C2  6710                 beq.b    loc_01D4
  0001C4  206effd6             movea.l  -$2a(a6), a0
  0001C8  b1eeffda             cmpa.l   -$26(a6), a0
  0001CC  6406                 bcc.b    loc_01D4
  0001CE  103c0001             move.b   #$1, d0
  0001D2  6002                 bra.b    loc_01D6

loc_01D4:
  0001D4  4200                 clr.b    d0

loc_01D6:
  0001D6  4a00                 tst.b    d0
  0001D8  67000038             beq.w    loc_0212
  0001DC  206effd6             movea.l  -$2a(a6), a0
  0001E0  1010                 move.b   (a0), d0
  0001E2  024000ff             andi.w   #$ff, d0
  0001E6  41edfbb2             lea.l    -$44e(a5), a0
  0001EA  02800000ffff         andi.l   #$ffff, d0
  0001F0  e388                 lsl.l    #$1, d0
  0001F2  d1c0                 adda.l   d0, a0
  0001F4  3010                 move.w   (a0), d0
  0001F6  02400002             andi.w   #$2, d0
  0001FA  4a40                 tst.w    d0
  0001FC  66000006             bne.w    loc_0204
  000200  4efa0010             jmp      loc_0212(pc)

loc_0204:
  000204  52aeffc2             addq.l   #$1, -$3e(a6)
  000208  52aeffd6             addq.l   #$1, -$2a(a6)
  00020C  53aeff86             subq.l   #$1, -$7a(a6)
  000210  60ac                 bra.b    loc_01BE

loc_0212:
  000212  206effd6             movea.l  -$2a(a6), a0
  000216  1010                 move.b   (a0), d0
  000218  024000ff             andi.w   #$ff, d0
  00021C  41edfbb2             lea.l    -$44e(a5), a0
  000220  02800000ffff         andi.l   #$ffff, d0
  000226  e388                 lsl.l    #$1, d0
  000228  d1c0                 adda.l   d0, a0
  00022A  3010                 move.w   (a0), d0
  00022C  02400080             andi.w   #$80, d0
  000230  4a40                 tst.w    d0
  000232  6700000c             beq.w    loc_0240
  000236  52aeffd6             addq.l   #$1, -$2a(a6)
  00023A  53aeff86             subq.l   #$1, -$7a(a6)
  00023E  60d2                 bra.b    loc_0212

loc_0240:
  000240  2e2eff86             move.l   -$7a(a6), d7
  000244  6600000c             bne.w    loc_0252
  000248  1d7c000dffde         move.b   #$d, -$22(a6)
  00024E  4efa000a             jmp      loc_025A(pc)

loc_0252:
  000252  206effd6             movea.l  -$2a(a6), a0
  000256  1d50ffde             move.b   (a0), -$22(a6)

loc_025A:
  00025A  0c2e00d2ffde         cmpi.b   #$d2, -$22(a6)
  000260  66000058             bne.w    loc_02BA
  000264  1e2effa6             move.b   -$5a(a6), d7
  000268  6604                 bne.b    loc_026E
  00026A  1e2effa4             move.b   -$5c(a6), d7

loc_026E:
  00026E  6604                 bne.b    loc_0274
  000270  1e2effa2             move.b   -$5e(a6), d7

loc_0274:
  000274  6604                 bne.b    loc_027A
  000276  1e2effa0             move.b   -$60(a6), d7

loc_027A:
  00027A  6604                 bne.b    loc_0280
  00027C  1e2eff9e             move.b   -$62(a6), d7

loc_0280:
  000280  6700000e             beq.w    loc_0290
  000284  2d7c00000006ffca     move.l   #$6, -$36(a6)
  00028C  4efa088e             jmp      loc_0B1C(pc)

loc_0290:
  000290  206effe4             movea.l  -$1c(a6), a0
  000294  2050                 movea.l  (a0), a0
  000296  08e800020004         bset.b   #$2, $4(a0)
  00029C  08ee0007ffbc         bset.b   #$7, -$44(a6)
  0002A2  2d6effd2ffb8         move.l   -$2e(a6), -$48(a6)
  0002A8  1d6effc5ffa6         move.b   -$3b(a6), -$5a(a6)
  0002AE  52aeffd6             addq.l   #$1, -$2a(a6)
  0002B2  53aeff86             subq.l   #$1, -$7a(a6)
  0002B6  6000fe5c             bra.w    loc_0114

loc_02BA:
  0002BA  082e0003ffbc         btst.b   #$3, -$44(a6)
  0002C0  670000b6             beq.w    loc_0378
  0002C4  2d6effd2ffa8         move.l   -$2e(a6), -$58(a6)
  0002CA  1d6effc5ff9e         move.b   -$3b(a6), -$62(a6)
  0002D0  41fa23ac             lea.l    $267e(pc), a0
  0002D4  226eff82             movea.l  -$7e(a6), a1
  0002D8  7001                 moveq    #$1, d0
  0002DA  a9ef                 _PtrAndHand                              ; trap $A9EF
  0002DC  48c0                 ext.l    d0
  0002DE  2d40ffca             move.l   d0, -$36(a6)
  0002E2  206effd2             movea.l  -$2e(a6), a0
  0002E6  226eff82             movea.l  -$7e(a6), a1
  0002EA  202effc2             move.l   -$3e(a6), d0
  0002EE  a9ef                 _PtrAndHand                              ; trap $A9EF
  0002F0  48c0                 ext.l    d0
  0002F2  2d40ffca             move.l   d0, -$36(a6)
  0002F6  206effd6             movea.l  -$2a(a6), a0
  0002FA  1d50ffde             move.b   (a0), -$22(a6)
  0002FE  206effd6             movea.l  -$2a(a6), a0
  000302  4210                 clr.b    (a0)
  000304  486eff96             pea.l    -$6a(a6)
  000308  201f                 move.l   (a7)+, d0
  00030A  222effd2             move.l   -$2e(a6), d1
  00030E  7401                 moveq    #$1, d2
  000310  4283                 clr.l    d3
  000312  7801                 moveq    #$1, d4
  000314  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000318  2d40ffca             move.l   d0, -$36(a6)
  00031C  206effd6             movea.l  -$2a(a6), a0
  000320  10aeffde             move.b   -$22(a6), (a0)
  000324  2e2eff86             move.l   -$7a(a6), d7
  000328  6706                 beq.b    loc_0330
  00032A  0c2e000dffde         cmpi.b   #$d, -$22(a6)

loc_0330:
  000330  6700000a             beq.w    loc_033C
  000334  52aeffd6             addq.l   #$1, -$2a(a6)
  000338  53aeff86             subq.l   #$1, -$7a(a6)

loc_033C:
  00033C  202eff92             move.l   -$6e(a6), d0
  000340  222eff96             move.l   -$6a(a6), d1
  000344  4282                 clr.l    d2
  000346  4283                 clr.l    d3
  000348  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00034C  2d40ffca             move.l   d0, -$36(a6)
  000350  2e2effca             move.l   -$36(a6), d7
  000354  67000006             beq.w    loc_035C
  000358  4efa07c2             jmp      loc_0B1C(pc)

loc_035C:
  00035C  206eff96             movea.l  -$6a(a6), a0
  000360  2050                 movea.l  (a0), a0
  000362  08e800010005         bset.b   #$1, $5(a0)
  000368  206eff96             movea.l  -$6a(a6), a0
  00036C  2050                 movea.l  (a0), a0
  00036E  08e800030004         bset.b   #$3, $4(a0)
  000374  6000fd9e             bra.w    loc_0114

loc_0378:
  000378  0c2e003bffde         cmpi.b   #$3b, -$22(a6)
  00037E  66000010             bne.w    loc_0390
  000382  08ee0003ffbc         bset.b   #$3, -$44(a6)
  000388  52aeffd6             addq.l   #$1, -$2a(a6)
  00038C  53aeff86             subq.l   #$1, -$7a(a6)

loc_0390:
  000390  1e2effa2             move.b   -$5e(a6), d7
  000394  66000012             bne.w    loc_03A8
  000398  2d6effd2ffb0         move.l   -$2e(a6), -$50(a6)
  00039E  1d6effc5ffa2         move.b   -$3b(a6), -$5e(a6)
  0003A4  6000fd6e             bra.w    loc_0114

loc_03A8:
  0003A8  1e2effa0             move.b   -$60(a6), d7
  0003AC  6700002a             beq.w    loc_03D8
  0003B0  2d6effb0ffb4         move.l   -$50(a6), -$4c(a6)
  0003B6  1d6effa2ffa4         move.b   -$5e(a6), -$5c(a6)
  0003BC  2d6effacffb0         move.l   -$54(a6), -$50(a6)
  0003C2  1d6effa0ffa2         move.b   -$60(a6), -$5e(a6)
  0003C8  2d6effd2ffac         move.l   -$2e(a6), -$54(a6)
  0003CE  1d6effc5ffa0         move.b   -$3b(a6), -$60(a6)
  0003D4  6000fd3e             bra.w    loc_0114

loc_03D8:
  0003D8  2d6effd2ffac         move.l   -$2e(a6), -$54(a6)
  0003DE  1d6effc5ffa0         move.b   -$3b(a6), -$60(a6)
  0003E4  6000fd2e             bra.w    loc_0114

loc_03E8:
  0003E8  2d7c00000006ffca     move.l   #$6, -$36(a6)
  0003F0  4efa072a             jmp      loc_0B1C(pc)

loc_03F4:
  0003F4  2e2eff8e             move.l   -$72(a6), d7
  0003F8  6700000e             beq.w    loc_0408
  0003FC  202eff86             move.l   -$7a(a6), d0
  000400  d1aeffd6             add.l    d0, -$2a(a6)
  000404  4efa0006             jmp      loc_040C(pc)

loc_0408:
  000408  52aeffd6             addq.l   #$1, -$2a(a6)

loc_040C:
  00040C  1e2effa2             move.b   -$5e(a6), d7
  000410  6600000e             bne.w    loc_0420
  000414  2d7c00000006ffca     move.l   #$6, -$36(a6)
  00041C  4efa06fe             jmp      loc_0B1C(pc)

loc_0420:
  000420  206effb0             movea.l  -$50(a6), a0
  000424  102effa2             move.b   -$5e(a6), d0
  000428  0280000000ff         andi.l   #$ff, d0
  00042E  a9e3                 _PtrToHand                               ; trap $A9E3
  000430  226effe4             movea.l  -$1c(a6), a1
  000434  2251                 movea.l  (a1), a1
  000436  23480008             move.l   a0, $8(a1)
  00043A  206effe4             movea.l  -$1c(a6), a0
  00043E  2050                 movea.l  (a0), a0
  000440  08a800070004         bclr.b   #$7, $4(a0)
  000446  4280                 clr.l    d0
  000448  a122                 _NewHandle                               ; trap $A122
  00044A  2d48ff96             move.l   a0, -$6a(a6)
  00044E  2e2eff96             move.l   -$6a(a6), d7
  000452  6600000e             bne.w    loc_0462
  000456  2d7c00000003ffca     move.l   #$3, -$36(a6)
  00045E  4efa06bc             jmp      loc_0B1C(pc)

loc_0462:
  000462  206effe4             movea.l  -$1c(a6), a0
  000466  2050                 movea.l  (a0), a0
  000468  216eff960018         move.l   -$6a(a6), $18(a0)
  00046E  1e2effa6             move.b   -$5a(a6), d7
  000472  67000120             beq.w    loc_0594
  000476  206effe4             movea.l  -$1c(a6), a0
  00047A  2050                 movea.l  (a0), a0
  00047C  08e800020004         bset.b   #$2, $4(a0)
  000482  102effa6             move.b   -$5a(a6), d0
  000486  024000ff             andi.w   #$ff, d0
  00048A  206effb8             movea.l  -$48(a6), a0
  00048E  02800000ffff         andi.l   #$ffff, d0
  000494  d1c0                 adda.l   d0, a0
  000496  1d50ffde             move.b   (a0), -$22(a6)
  00049A  102effa6             move.b   -$5a(a6), d0
  00049E  024000ff             andi.w   #$ff, d0
  0004A2  206effb8             movea.l  -$48(a6), a0
  0004A6  02800000ffff         andi.l   #$ffff, d0
  0004AC  d1c0                 adda.l   d0, a0
  0004AE  4210                 clr.b    (a0)
  0004B0  486eff96             pea.l    -$6a(a6)
  0004B4  201f                 move.l   (a7)+, d0
  0004B6  222effb8             move.l   -$48(a6), d1
  0004BA  7401                 moveq    #$1, d2
  0004BC  4283                 clr.l    d3
  0004BE  7801                 moveq    #$1, d4
  0004C0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0004C4  2d40ffca             move.l   d0, -$36(a6)
  0004C8  102effa6             move.b   -$5a(a6), d0
  0004CC  024000ff             andi.w   #$ff, d0
  0004D0  206effb8             movea.l  -$48(a6), a0
  0004D4  02800000ffff         andi.l   #$ffff, d0
  0004DA  d1c0                 adda.l   d0, a0
  0004DC  10aeffde             move.b   -$22(a6), (a0)
  0004E0  2e2effca             move.l   -$36(a6), d7
  0004E4  67000006             beq.w    loc_04EC
  0004E8  4efa0632             jmp      loc_0B1C(pc)

loc_04EC:
  0004EC  202eff92             move.l   -$6e(a6), d0
  0004F0  222eff96             move.l   -$6a(a6), d1
  0004F4  4282                 clr.l    d2
  0004F6  4283                 clr.l    d3
  0004F8  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0004FC  2d40ffca             move.l   d0, -$36(a6)
  000500  2e2effca             move.l   -$36(a6), d7
  000504  67000006             beq.w    loc_050C
  000508  4efa0612             jmp      loc_0B1C(pc)

loc_050C:
  00050C  206eff96             movea.l  -$6a(a6), a0
  000510  2050                 movea.l  (a0), a0
  000512  08e800010005         bset.b   #$1, $5(a0)
  000518  206eff96             movea.l  -$6a(a6), a0
  00051C  2050                 movea.l  (a0), a0
  00051E  08e800030004         bset.b   #$3, $4(a0)
  000524  206eff96             movea.l  -$6a(a6), a0
  000528  2050                 movea.l  (a0), a0
  00052A  08e800020004         bset.b   #$2, $4(a0)
  000530  41eeffa6             lea.l    -$5a(a6), a0
  000534  226effe4             movea.l  -$1c(a6), a1
  000538  2251                 movea.l  (a1), a1
  00053A  22690018             movea.l  $18(a1), a1
  00053E  7001                 moveq    #$1, d0
  000540  a9ef                 _PtrAndHand                              ; trap $A9EF
  000542  48c0                 ext.l    d0
  000544  2d40ffca             move.l   d0, -$36(a6)
  000548  2e2effca             move.l   -$36(a6), d7
  00054C  6700000e             beq.w    loc_055C
  000550  2d7c00000003ffca     move.l   #$3, -$36(a6)
  000558  4efa05c2             jmp      loc_0B1C(pc)

loc_055C:
  00055C  206effb8             movea.l  -$48(a6), a0
  000560  226effe4             movea.l  -$1c(a6), a1
  000564  2251                 movea.l  (a1), a1
  000566  22690018             movea.l  $18(a1), a1
  00056A  102effa6             move.b   -$5a(a6), d0
  00056E  0280000000ff         andi.l   #$ff, d0
  000574  a9ef                 _PtrAndHand                              ; trap $A9EF
  000576  48c0                 ext.l    d0
  000578  2d40ffca             move.l   d0, -$36(a6)
  00057C  2e2effca             move.l   -$36(a6), d7
  000580  6700000e             beq.w    loc_0590
  000584  2d7c00000003ffca     move.l   #$3, -$36(a6)
  00058C  4efa058e             jmp      loc_0B1C(pc)

loc_0590:
  000590  4efa002e             jmp      loc_05C0(pc)

loc_0594:
  000594  41fa20ea             lea.l    $2680(pc), a0
  000598  226effe4             movea.l  -$1c(a6), a1
  00059C  2251                 movea.l  (a1), a1
  00059E  22690018             movea.l  $18(a1), a1
  0005A2  7001                 moveq    #$1, d0
  0005A4  a9ef                 _PtrAndHand                              ; trap $A9EF
  0005A6  48c0                 ext.l    d0
  0005A8  2d40ffca             move.l   d0, -$36(a6)
  0005AC  2e2effca             move.l   -$36(a6), d7
  0005B0  6700000e             beq.w    loc_05C0
  0005B4  2d7c00000003ffca     move.l   #$3, -$36(a6)
  0005BC  4efa055e             jmp      loc_0B1C(pc)

loc_05C0:
  0005C0  1e2effa4             move.b   -$5c(a6), d7
  0005C4  67000120             beq.w    loc_06E6
  0005C8  206effe4             movea.l  -$1c(a6), a0
  0005CC  2050                 movea.l  (a0), a0
  0005CE  08e800000004         bset.b   #$0, $4(a0)
  0005D4  102effa4             move.b   -$5c(a6), d0
  0005D8  024000ff             andi.w   #$ff, d0
  0005DC  206effb4             movea.l  -$4c(a6), a0
  0005E0  02800000ffff         andi.l   #$ffff, d0
  0005E6  d1c0                 adda.l   d0, a0
  0005E8  1d50ffde             move.b   (a0), -$22(a6)
  0005EC  102effa4             move.b   -$5c(a6), d0
  0005F0  024000ff             andi.w   #$ff, d0
  0005F4  206effb4             movea.l  -$4c(a6), a0
  0005F8  02800000ffff         andi.l   #$ffff, d0
  0005FE  d1c0                 adda.l   d0, a0
  000600  4210                 clr.b    (a0)
  000602  486eff96             pea.l    -$6a(a6)
  000606  201f                 move.l   (a7)+, d0
  000608  222effb4             move.l   -$4c(a6), d1
  00060C  7401                 moveq    #$1, d2
  00060E  4283                 clr.l    d3
  000610  7801                 moveq    #$1, d4
  000612  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000616  2d40ffca             move.l   d0, -$36(a6)
  00061A  102effa4             move.b   -$5c(a6), d0
  00061E  024000ff             andi.w   #$ff, d0
  000622  206effb4             movea.l  -$4c(a6), a0
  000626  02800000ffff         andi.l   #$ffff, d0
  00062C  d1c0                 adda.l   d0, a0
  00062E  10aeffde             move.b   -$22(a6), (a0)
  000632  2e2effca             move.l   -$36(a6), d7
  000636  67000006             beq.w    loc_063E
  00063A  4efa04e0             jmp      loc_0B1C(pc)

loc_063E:
  00063E  202eff92             move.l   -$6e(a6), d0
  000642  222eff96             move.l   -$6a(a6), d1
  000646  4282                 clr.l    d2
  000648  4283                 clr.l    d3
  00064A  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00064E  2d40ffca             move.l   d0, -$36(a6)
  000652  2e2effca             move.l   -$36(a6), d7
  000656  67000006             beq.w    loc_065E
  00065A  4efa04c0             jmp      loc_0B1C(pc)

loc_065E:
  00065E  206eff96             movea.l  -$6a(a6), a0
  000662  2050                 movea.l  (a0), a0
  000664  08e800010005         bset.b   #$1, $5(a0)
  00066A  206eff96             movea.l  -$6a(a6), a0
  00066E  2050                 movea.l  (a0), a0
  000670  08e800030004         bset.b   #$3, $4(a0)
  000676  206eff96             movea.l  -$6a(a6), a0
  00067A  2050                 movea.l  (a0), a0
  00067C  08e800000004         bset.b   #$0, $4(a0)
  000682  41eeffa4             lea.l    -$5c(a6), a0
  000686  226effe4             movea.l  -$1c(a6), a1
  00068A  2251                 movea.l  (a1), a1
  00068C  22690018             movea.l  $18(a1), a1
  000690  7001                 moveq    #$1, d0
  000692  a9ef                 _PtrAndHand                              ; trap $A9EF
  000694  48c0                 ext.l    d0
  000696  2d40ffca             move.l   d0, -$36(a6)
  00069A  2e2effca             move.l   -$36(a6), d7
  00069E  6700000e             beq.w    loc_06AE
  0006A2  2d7c00000003ffca     move.l   #$3, -$36(a6)
  0006AA  4efa0470             jmp      loc_0B1C(pc)

loc_06AE:
  0006AE  206effb4             movea.l  -$4c(a6), a0
  0006B2  226effe4             movea.l  -$1c(a6), a1
  0006B6  2251                 movea.l  (a1), a1
  0006B8  22690018             movea.l  $18(a1), a1
  0006BC  102effa4             move.b   -$5c(a6), d0
  0006C0  0280000000ff         andi.l   #$ff, d0
  0006C6  a9ef                 _PtrAndHand                              ; trap $A9EF
  0006C8  48c0                 ext.l    d0
  0006CA  2d40ffca             move.l   d0, -$36(a6)
  0006CE  2e2effca             move.l   -$36(a6), d7
  0006D2  6700000e             beq.w    loc_06E2
  0006D6  2d7c00000003ffca     move.l   #$3, -$36(a6)
  0006DE  4efa043c             jmp      loc_0B1C(pc)

loc_06E2:
  0006E2  4efa002e             jmp      loc_0712(pc)

loc_06E6:
  0006E6  41fa1f98             lea.l    $2680(pc), a0
  0006EA  226effe4             movea.l  -$1c(a6), a1
  0006EE  2251                 movea.l  (a1), a1
  0006F0  22690018             movea.l  $18(a1), a1
  0006F4  7001                 moveq    #$1, d0
  0006F6  a9ef                 _PtrAndHand                              ; trap $A9EF
  0006F8  48c0                 ext.l    d0
  0006FA  2d40ffca             move.l   d0, -$36(a6)
  0006FE  2e2effca             move.l   -$36(a6), d7
  000702  6700000e             beq.w    loc_0712
  000706  2d7c00000003ffca     move.l   #$3, -$36(a6)
  00070E  4efa040c             jmp      loc_0B1C(pc)

loc_0712:
  000712  1e2effa0             move.b   -$60(a6), d7
  000716  67000120             beq.w    loc_0838
  00071A  206effe4             movea.l  -$1c(a6), a0
  00071E  2050                 movea.l  (a0), a0
  000720  08e800010004         bset.b   #$1, $4(a0)
  000726  102effa0             move.b   -$60(a6), d0
  00072A  024000ff             andi.w   #$ff, d0
  00072E  206effac             movea.l  -$54(a6), a0
  000732  02800000ffff         andi.l   #$ffff, d0
  000738  d1c0                 adda.l   d0, a0
  00073A  1d50ffde             move.b   (a0), -$22(a6)
  00073E  102effa0             move.b   -$60(a6), d0
  000742  024000ff             andi.w   #$ff, d0
  000746  206effac             movea.l  -$54(a6), a0
  00074A  02800000ffff         andi.l   #$ffff, d0
  000750  d1c0                 adda.l   d0, a0
  000752  4210                 clr.b    (a0)
  000754  486eff96             pea.l    -$6a(a6)
  000758  201f                 move.l   (a7)+, d0
  00075A  222effac             move.l   -$54(a6), d1
  00075E  7401                 moveq    #$1, d2
  000760  4283                 clr.l    d3
  000762  7801                 moveq    #$1, d4
  000764  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000768  2d40ffca             move.l   d0, -$36(a6)
  00076C  102effa0             move.b   -$60(a6), d0
  000770  024000ff             andi.w   #$ff, d0
  000774  206effac             movea.l  -$54(a6), a0
  000778  02800000ffff         andi.l   #$ffff, d0
  00077E  d1c0                 adda.l   d0, a0
  000780  10aeffde             move.b   -$22(a6), (a0)
  000784  2e2effca             move.l   -$36(a6), d7
  000788  67000006             beq.w    loc_0790
  00078C  4efa038e             jmp      loc_0B1C(pc)

loc_0790:
  000790  202eff92             move.l   -$6e(a6), d0
  000794  222eff96             move.l   -$6a(a6), d1
  000798  4282                 clr.l    d2
  00079A  4283                 clr.l    d3
  00079C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0007A0  2d40ffca             move.l   d0, -$36(a6)
  0007A4  2e2effca             move.l   -$36(a6), d7
  0007A8  67000006             beq.w    loc_07B0
  0007AC  4efa036e             jmp      loc_0B1C(pc)

loc_07B0:
  0007B0  206eff96             movea.l  -$6a(a6), a0
  0007B4  2050                 movea.l  (a0), a0
  0007B6  08e800010005         bset.b   #$1, $5(a0)
  0007BC  206eff96             movea.l  -$6a(a6), a0
  0007C0  2050                 movea.l  (a0), a0
  0007C2  08e800030004         bset.b   #$3, $4(a0)
  0007C8  206eff96             movea.l  -$6a(a6), a0
  0007CC  2050                 movea.l  (a0), a0
  0007CE  08e800010004         bset.b   #$1, $4(a0)
  0007D4  41eeffa0             lea.l    -$60(a6), a0
  0007D8  226effe4             movea.l  -$1c(a6), a1
  0007DC  2251                 movea.l  (a1), a1
  0007DE  22690018             movea.l  $18(a1), a1
  0007E2  7001                 moveq    #$1, d0
  0007E4  a9ef                 _PtrAndHand                              ; trap $A9EF
  0007E6  48c0                 ext.l    d0
  0007E8  2d40ffca             move.l   d0, -$36(a6)
  0007EC  2e2effca             move.l   -$36(a6), d7
  0007F0  6700000e             beq.w    loc_0800
  0007F4  2d7c00000003ffca     move.l   #$3, -$36(a6)
  0007FC  4efa031e             jmp      loc_0B1C(pc)

loc_0800:
  000800  206effac             movea.l  -$54(a6), a0
  000804  226effe4             movea.l  -$1c(a6), a1
  000808  2251                 movea.l  (a1), a1
  00080A  22690018             movea.l  $18(a1), a1
  00080E  102effa0             move.b   -$60(a6), d0
  000812  0280000000ff         andi.l   #$ff, d0
  000818  a9ef                 _PtrAndHand                              ; trap $A9EF
  00081A  48c0                 ext.l    d0
  00081C  2d40ffca             move.l   d0, -$36(a6)
  000820  2e2effca             move.l   -$36(a6), d7
  000824  6700000e             beq.w    loc_0834
  000828  2d7c00000003ffca     move.l   #$3, -$36(a6)
  000830  4efa02ea             jmp      loc_0B1C(pc)

loc_0834:
  000834  4efa002e             jmp      loc_0864(pc)

loc_0838:
  000838  41fa1e46             lea.l    $2680(pc), a0
  00083C  226effe4             movea.l  -$1c(a6), a1
  000840  2251                 movea.l  (a1), a1
  000842  22690018             movea.l  $18(a1), a1
  000846  7001                 moveq    #$1, d0
  000848  a9ef                 _PtrAndHand                              ; trap $A9EF
  00084A  48c0                 ext.l    d0
  00084C  2d40ffca             move.l   d0, -$36(a6)
  000850  2e2effca             move.l   -$36(a6), d7
  000854  6700000e             beq.w    loc_0864
  000858  2d7c00000003ffca     move.l   #$3, -$36(a6)
  000860  4efa02ba             jmp      loc_0B1C(pc)

loc_0864:
  000864  206eff82             movea.l  -$7e(a6), a0
  000868  a029                 _HLock                                   ; trap $A029
  00086A  206eff82             movea.l  -$7e(a6), a0
  00086E  2050                 movea.l  (a0), a0
  000870  226effe4             movea.l  -$1c(a6), a1
  000874  2251                 movea.l  (a1), a1
  000876  22690018             movea.l  $18(a1), a1
  00087A  2f08                 move.l   a0, -(a7)
  00087C  2f09                 move.l   a1, -(a7)
  00087E  206eff82             movea.l  -$7e(a6), a0
  000882  a025                 _GetHandleSize                           ; trap $A025
  000884  225f                 movea.l  (a7)+, a1
  000886  205f                 movea.l  (a7)+, a0
  000888  a9ef                 _PtrAndHand                              ; trap $A9EF
  00088A  48c0                 ext.l    d0
  00088C  2d40ffca             move.l   d0, -$36(a6)
  000890  206eff82             movea.l  -$7e(a6), a0
  000894  a02a                 _HUnlock                                 ; trap $A02A
  000896  2e2effca             move.l   -$36(a6), d7
  00089A  6700000e             beq.w    loc_08AA
  00089E  2d7c00000003ffca     move.l   #$3, -$36(a6)
  0008A6  4efa0274             jmp      loc_0B1C(pc)

loc_08AA:
  0008AA  206effd6             movea.l  -$2a(a6), a0
  0008AE  b1eeffda             cmpa.l   -$26(a6), a0
  0008B2  64000254             bcc.w    loc_0B08
  0008B6  2d6eff8aff86         move.l   -$76(a6), -$7a(a6)
  0008BC  52aeffc6             addq.l   #$1, -$3a(a6)

loc_08C0:
  0008C0  206effd6             movea.l  -$2a(a6), a0
  0008C4  1010                 move.b   (a0), d0
  0008C6  024000ff             andi.w   #$ff, d0
  0008CA  41edfbb2             lea.l    -$44e(a5), a0
  0008CE  02800000ffff         andi.l   #$ffff, d0
  0008D4  e388                 lsl.l    #$1, d0
  0008D6  d1c0                 adda.l   d0, a0
  0008D8  3010                 move.w   (a0), d0
  0008DA  02400080             andi.w   #$80, d0
  0008DE  4a40                 tst.w    d0
  0008E0  6700000c             beq.w    loc_08EE
  0008E4  52aeffd6             addq.l   #$1, -$2a(a6)
  0008E8  53aeff86             subq.l   #$1, -$7a(a6)
  0008EC  60d2                 bra.b    loc_08C0

loc_08EE:
  0008EE  206effd6             movea.l  -$2a(a6), a0
  0008F2  b1eeffda             cmpa.l   -$26(a6), a0
  0008F6  65000006             bcs.w    loc_08FE
  0008FA  4efa020c             jmp      loc_0B08(pc)

loc_08FE:
  0008FE  2d6effd6ffd2         move.l   -$2a(a6), -$2e(a6)
  000904  42aeffc2             clr.l    -$3e(a6)
  000908  1d7cffffff9e         move.b   #$ff, -$62(a6)

loc_090E:
  00090E  206effd6             movea.l  -$2a(a6), a0
  000912  1d50ffde             move.b   (a0), -$22(a6)
  000916  0c2e000dffde         cmpi.b   #$d, -$22(a6)
  00091C  66000006             bne.w    loc_0924
  000920  4efa00fc             jmp      loc_0A1E(pc)

loc_0924:
  000924  206effd6             movea.l  -$2a(a6), a0
  000928  b1eeffda             cmpa.l   -$26(a6), a0
  00092C  65000006             bcs.w    loc_0934
  000930  4efa00ec             jmp      loc_0A1E(pc)

loc_0934:
  000934  2e2eff86             move.l   -$7a(a6), d7
  000938  66000006             bne.w    loc_0940
  00093C  4efa00e0             jmp      loc_0A1E(pc)

loc_0940:
  000940  1e2eff9e             move.b   -$62(a6), d7
  000944  670e                 beq.b    loc_0954
  000946  0c2e003affde         cmpi.b   #$3a, -$22(a6)
  00094C  6606                 bne.b    loc_0954
  00094E  103c0001             move.b   #$1, d0
  000952  6002                 bra.b    loc_0956

loc_0954:
  000954  4200                 clr.b    d0

loc_0956:
  000956  4a00                 tst.b    d0
  000958  6700007c             beq.w    loc_09D6
  00095C  422eff9e             clr.b    -$62(a6)
  000960  206effd6             movea.l  -$2a(a6), a0
  000964  4210                 clr.b    (a0)
  000966  486eff9a             pea.l    -$66(a6)
  00096A  201f                 move.l   (a7)+, d0
  00096C  222effd2             move.l   -$2e(a6), d1
  000970  7402                 moveq    #$2, d2
  000972  4283                 clr.l    d3
  000974  7801                 moveq    #$1, d4
  000976  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00097A  2d40ffca             move.l   d0, -$36(a6)
  00097E  206effd6             movea.l  -$2a(a6), a0
  000982  10aeffde             move.b   -$22(a6), (a0)
  000986  2e2effca             move.l   -$36(a6), d7
  00098A  67000006             beq.w    loc_0992
  00098E  4efa018c             jmp      loc_0B1C(pc)

loc_0992:
  000992  206eff9a             movea.l  -$66(a6), a0
  000996  2050                 movea.l  (a0), a0
  000998  216effc60010         move.l   -$3a(a6), $10(a0)
  00099E  202eff92             move.l   -$6e(a6), d0
  0009A2  222eff9a             move.l   -$66(a6), d1
  0009A6  4282                 clr.l    d2
  0009A8  4283                 clr.l    d3
  0009AA  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0009AE  2d40ffca             move.l   d0, -$36(a6)
  0009B2  2e2effca             move.l   -$36(a6), d7
  0009B6  67000006             beq.w    loc_09BE
  0009BA  4efa0160             jmp      loc_0B1C(pc)

loc_09BE:
  0009BE  206eff9a             movea.l  -$66(a6), a0
  0009C2  2050                 movea.l  (a0), a0
  0009C4  08e800050004         bset.b   #$5, $4(a0)
  0009CA  206eff9a             movea.l  -$66(a6), a0
  0009CE  2050                 movea.l  (a0), a0
  0009D0  08e800030004         bset.b   #$3, $4(a0)

loc_09D6:
  0009D6  1e2eff9e             move.b   -$62(a6), d7
  0009DA  6726                 beq.b    loc_0A02
  0009DC  102effde             move.b   -$22(a6), d0
  0009E0  024000ff             andi.w   #$ff, d0
  0009E4  41edfbb2             lea.l    -$44e(a5), a0
  0009E8  02800000ffff         andi.l   #$ffff, d0
  0009EE  e388                 lsl.l    #$1, d0
  0009F0  d1c0                 adda.l   d0, a0
  0009F2  3010                 move.w   (a0), d0
  0009F4  02400002             andi.w   #$2, d0
  0009F8  4a40                 tst.w    d0
  0009FA  6606                 bne.b    loc_0A02
  0009FC  103c0001             move.b   #$1, d0
  000A00  6002                 bra.b    loc_0A04

loc_0A02:
  000A02  4200                 clr.b    d0

loc_0A04:
  000A04  4a00                 tst.b    d0
  000A06  67000006             beq.w    loc_0A0E
  000A0A  422eff9e             clr.b    -$62(a6)

loc_0A0E:
  000A0E  52aeffd6             addq.l   #$1, -$2a(a6)
  000A12  52aeffc2             addq.l   #$1, -$3e(a6)
  000A16  53aeff86             subq.l   #$1, -$7a(a6)
  000A1A  6000fef2             bra.w    loc_090E

loc_0A1E:
  000A1E  2e2eff8e             move.l   -$72(a6), d7
  000A22  6700000e             beq.w    loc_0A32
  000A26  202eff86             move.l   -$7a(a6), d0
  000A2A  d1aeffd6             add.l    d0, -$2a(a6)
  000A2E  4efa0006             jmp      loc_0A36(pc)

loc_0A32:
  000A32  52aeffd6             addq.l   #$1, -$2a(a6)

loc_0A36:
  000A36  486eff9a             pea.l    -$66(a6)
  000A3A  201f                 move.l   (a7)+, d0
  000A3C  4281                 clr.l    d1
  000A3E  7401                 moveq    #$1, d2
  000A40  7601                 moveq    #$1, d3
  000A42  282effc2             move.l   -$3e(a6), d4
  000A46  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000A4A  2d40ffca             move.l   d0, -$36(a6)
  000A4E  2e2effca             move.l   -$36(a6), d7
  000A52  67000006             beq.w    loc_0A5A
  000A56  4efa00c4             jmp      loc_0B1C(pc)

loc_0A5A:
  000A5A  206eff9a             movea.l  -$66(a6), a0
  000A5E  a029                 _HLock                                   ; trap $A029
  000A60  206effd2             movea.l  -$2e(a6), a0
  000A64  226eff9a             movea.l  -$66(a6), a1
  000A68  2251                 movea.l  (a1), a1
  000A6A  246eff9a             movea.l  -$66(a6), a2
  000A6E  2452                 movea.l  (a2), a2
  000A70  102a000d             move.b   $d(a2), d0
  000A74  e508                 lsl.b    #$2, d0
  000A76  024000ff             andi.w   #$ff, d0
  000A7A  02800000ffff         andi.l   #$ffff, d0
  000A80  d3c0                 adda.l   d0, a1
  000A82  d3fc00000010         adda.l   #$10, a1
  000A88  202effc2             move.l   -$3e(a6), d0
  000A8C  a02e                 _BlockMove                               ; trap $A02E
  000A8E  206eff9a             movea.l  -$66(a6), a0
  000A92  2050                 movea.l  (a0), a0
  000A94  216effc20010         move.l   -$3e(a6), $10(a0)
  000A9A  206eff9a             movea.l  -$66(a6), a0
  000A9E  a02a                 _HUnlock                                 ; trap $A02A
  000AA0  2d6eff9aff96         move.l   -$66(a6), -$6a(a6)
  000AA6  486eff96             pea.l    -$6a(a6)
  000AAA  201f                 move.l   (a7)+, d0
  000AAC  4ead0572             jsr      $572(a5)                        ; -> CODE 16 JT170
  000AB0  2d40ffca             move.l   d0, -$36(a6)
  000AB4  2e2effca             move.l   -$36(a6), d7
  000AB8  67000006             beq.w    loc_0AC0
  000ABC  4efa005e             jmp      loc_0B1C(pc)

loc_0AC0:
  000AC0  202eff9a             move.l   -$66(a6), d0
  000AC4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000AC8  2d40ffca             move.l   d0, -$36(a6)
  000ACC  2e2effca             move.l   -$36(a6), d7
  000AD0  67000006             beq.w    loc_0AD8
  000AD4  4efa0046             jmp      loc_0B1C(pc)

loc_0AD8:
  000AD8  202effe4             move.l   -$1c(a6), d0
  000ADC  486eff96             pea.l    -$6a(a6)
  000AE0  221f                 move.l   (a7)+, d1
  000AE2  7404                 moveq    #$4, d2
  000AE4  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000AE8  2d40ffca             move.l   d0, -$36(a6)
  000AEC  2e2effca             move.l   -$36(a6), d7
  000AF0  67000006             beq.w    loc_0AF8
  000AF4  4efa0026             jmp      loc_0B1C(pc)

loc_0AF8:
  000AF8  206eff96             movea.l  -$6a(a6), a0
  000AFC  2050                 movea.l  (a0), a0
  000AFE  08a800070004         bclr.b   #$7, $4(a0)
  000B04  6000fda4             bra.w    loc_08AA

loc_0B08:
  000B08  41edf130             lea.l    -$ed0(a5), a0
  000B0C  302df12e             move.w   -$ed2(a5), d0
  000B10  c1fc019a             muls.w   #$19a, d0
  000B14  d1c0                 adda.l   d0, a0
  000B16  08e800060198         bset.b   #$6, $198(a0)

loc_0B1C:
  000B1C  206effe8             movea.l  -$18(a6), a0
  000B20  a02a                 _HUnlock                                 ; trap $A02A
  000B22  206eff82             movea.l  -$7e(a6), a0
  000B26  a023                 _DisposeHandle                           ; trap $A023
  000B28  2e2effca             move.l   -$36(a6), d7
  000B2C  66000012             bne.w    loc_0B40
  000B30  2e2effec             move.l   -$14(a6), d7
  000B34  6700000a             beq.w    loc_0B40
  000B38  206effec             movea.l  -$14(a6), a0
  000B3C  20aeffe4             move.l   -$1c(a6), (a0)

loc_0B40:
  000B40  2e2efff0             move.l   -$10(a6), d7
  000B44  6700000a             beq.w    loc_0B50
  000B48  206efff0             movea.l  -$10(a6), a0
  000B4C  20aeffc6             move.l   -$3a(a6), (a0)

loc_0B50:
  000B50  2e2efff4             move.l   -$c(a6), d7
  000B54  67000008             beq.w    loc_0B5E
  000B58  206efff4             movea.l  -$c(a6), a0
  000B5C  4290                 clr.l    (a0)

loc_0B5E:
  000B5E  202effca             move.l   -$36(a6), d0
  000B62  6000f4ea             bra.w    loc_004E

JT244:
  000B66  4e56ffb4             link.w   a6, #$ffb4
  000B6A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000B70  486efff0             pea.l    -$10(a6)
  000B74  201f                 move.l   (a7)+, d0
  000B76  4281                 clr.l    d1
  000B78  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000B7C  2d40ffe4             move.l   d0, -$1c(a6)
  000B80  2e2effe4             move.l   -$1c(a6), d7
  000B84  6700000a             beq.w    loc_0B90
  000B88  202effe4             move.l   -$1c(a6), d0

loc_0B8C:
  000B8C  4e5e                 unlk     a6
  000B8E  4e75                 rts

loc_0B90:
  000B90  206efff0             movea.l  -$10(a6), a0
  000B94  2050                 movea.l  (a0), a0
  000B96  0c280001000c         cmpi.b   #$1, $c(a0)
  000B9C  67000006             beq.w    loc_0BA4
  000BA0  700c                 moveq    #$c, d0
  000BA2  60e8                 bra.b    loc_0B8C

loc_0BA4:
  000BA4  206efff0             movea.l  -$10(a6), a0
  000BA8  2050                 movea.l  (a0), a0
  000BAA  0c280002000d         cmpi.b   #$2, $d(a0)
  000BB0  67000006             beq.w    loc_0BB8
  000BB4  7008                 moveq    #$8, d0
  000BB6  60d4                 bra.b    loc_0B8C

loc_0BB8:
  000BB8  202efff0             move.l   -$10(a6), d0
  000BBC  486effe8             pea.l    -$18(a6)
  000BC0  221f                 move.l   (a7)+, d1
  000BC2  486effe0             pea.l    -$20(a6)
  000BC6  241f                 move.l   (a7)+, d2
  000BC8  486effdc             pea.l    -$24(a6)
  000BCC  261f                 move.l   (a7)+, d3
  000BCE  4ebaf430             jsr      JT232(pc)
  000BD2  2d40ffe4             move.l   d0, -$1c(a6)
  000BD6  202effe4             move.l   -$1c(a6), d0
  000BDA  4efa0124             jmp      loc_0D00(pc)

loc_0BDE:
  000BDE  41edf130             lea.l    -$ed0(a5), a0
  000BE2  302df12e             move.w   -$ed2(a5), d0
  000BE6  c1fc019a             muls.w   #$19a, d0
  000BEA  d1c0                 adda.l   d0, a0
  000BEC  2050                 movea.l  (a0), a0
  000BEE  2050                 movea.l  (a0), a0
  000BF0  20280014             move.l   $14(a0), d0
  000BF4  222effe8             move.l   -$18(a6), d1
  000BF8  4282                 clr.l    d2
  000BFA  4283                 clr.l    d3
  000BFC  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000C00  2d40ffe4             move.l   d0, -$1c(a6)
  000C04  2e2effe4             move.l   -$1c(a6), d7
  000C08  67000012             beq.w    loc_0C1C
  000C0C  202effe8             move.l   -$18(a6), d0
  000C10  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000C14  202effe4             move.l   -$1c(a6), d0
  000C18  6000ff72             bra.w    loc_0B8C

loc_0C1C:
  000C1C  206effe8             movea.l  -$18(a6), a0
  000C20  2050                 movea.l  (a0), a0
  000C22  20680008             movea.l  $8(a0), a0
  000C26  a025                 _GetHandleSize                           ; trap $A025
  000C28  2d40ffdc             move.l   d0, -$24(a6)
  000C2C  486effec             pea.l    -$14(a6)
  000C30  201f                 move.l   (a7)+, d0
  000C32  4281                 clr.l    d1
  000C34  7401                 moveq    #$1, d2
  000C36  7601                 moveq    #$1, d3
  000C38  282effdc             move.l   -$24(a6), d4
  000C3C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000C40  2d40ffe4             move.l   d0, -$1c(a6)
  000C44  2e2effe4             move.l   -$1c(a6), d7
  000C48  6700000a             beq.w    loc_0C54
  000C4C  202effe4             move.l   -$1c(a6), d0
  000C50  6000ff3a             bra.w    loc_0B8C

loc_0C54:
  000C54  206effec             movea.l  -$14(a6), a0
  000C58  2050                 movea.l  (a0), a0
  000C5A  216effdc0010         move.l   -$24(a6), $10(a0)
  000C60  206effec             movea.l  -$14(a6), a0
  000C64  a029                 _HLock                                   ; trap $A029
  000C66  206effe8             movea.l  -$18(a6), a0
  000C6A  2050                 movea.l  (a0), a0
  000C6C  20680008             movea.l  $8(a0), a0
  000C70  a029                 _HLock                                   ; trap $A029
  000C72  206effe8             movea.l  -$18(a6), a0
  000C76  2050                 movea.l  (a0), a0
  000C78  20680008             movea.l  $8(a0), a0
  000C7C  2050                 movea.l  (a0), a0
  000C7E  226effec             movea.l  -$14(a6), a1
  000C82  2251                 movea.l  (a1), a1
  000C84  246effec             movea.l  -$14(a6), a2
  000C88  2452                 movea.l  (a2), a2
  000C8A  102a000d             move.b   $d(a2), d0
  000C8E  e508                 lsl.b    #$2, d0
  000C90  024000ff             andi.w   #$ff, d0
  000C94  02800000ffff         andi.l   #$ffff, d0
  000C9A  d3c0                 adda.l   d0, a1
  000C9C  d3fc00000010         adda.l   #$10, a1
  000CA2  202effdc             move.l   -$24(a6), d0
  000CA6  a02e                 _BlockMove                               ; trap $A02E
  000CA8  206effec             movea.l  -$14(a6), a0
  000CAC  a02a                 _HUnlock                                 ; trap $A02A
  000CAE  206effe8             movea.l  -$18(a6), a0
  000CB2  2050                 movea.l  (a0), a0
  000CB4  20680008             movea.l  $8(a0), a0
  000CB8  a02a                 _HUnlock                                 ; trap $A02A
  000CBA  4efa0060             jmp      loc_0D1C(pc)

loc_0CBE:
  000CBE  486effec             pea.l    -$14(a6)
  000CC2  201f                 move.l   (a7)+, d0
  000CC4  4281                 clr.l    d1
  000CC6  7402                 moveq    #$2, d2
  000CC8  4283                 clr.l    d3
  000CCA  7801                 moveq    #$1, d4
  000CCC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000CD0  2d40ffe4             move.l   d0, -$1c(a6)
  000CD4  2e2effe4             move.l   -$1c(a6), d7
  000CD8  6700000a             beq.w    loc_0CE4
  000CDC  202effe4             move.l   -$1c(a6), d0
  000CE0  6000feaa             bra.w    loc_0B8C

loc_0CE4:
  000CE4  206effec             movea.l  -$14(a6), a0
  000CE8  2050                 movea.l  (a0), a0
  000CEA  216effe00010         move.l   -$20(a6), $10(a0)
  000CF0  4efa002a             jmp      loc_0D1C(pc)

loc_0CF4:
  000CF4  202effe4             move.l   -$1c(a6), d0
  000CF8  6000fe92             bra.w    loc_0B8C
  000CFC  4efa001e             jmp      loc_0D1C(pc)

loc_0D00:
  000D00  4a80                 tst.l    d0
  000D02  6700feda             beq.w    loc_0BDE
  000D06  5980                 subq.l   #$4, d0
  000D08  67b4                 beq.b    loc_0CBE
  000D0A  5380                 subq.l   #$1, d0
  000D0C  67b0                 beq.b    loc_0CBE
  000D0E  5380                 subq.l   #$1, d0
  000D10  67ac                 beq.b    loc_0CBE
  000D12  048000000010         subi.l   #$10, d0
  000D18  67a4                 beq.b    loc_0CBE
  000D1A  60d8                 bra.b    loc_0CF4

loc_0D1C:
  000D1C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000D20  202effec             move.l   -$14(a6), d0
  000D24  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000D28  4280                 clr.l    d0
  000D2A  6000fe60             bra.w    loc_0B8C

JT242:
  000D2E  4e56ffb4             link.w   a6, #$ffb4
  000D32  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000D38  486efff0             pea.l    -$10(a6)
  000D3C  201f                 move.l   (a7)+, d0
  000D3E  4281                 clr.l    d1
  000D40  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000D44  2d40ffe0             move.l   d0, -$20(a6)
  000D48  206efff0             movea.l  -$10(a6), a0
  000D4C  2050                 movea.l  (a0), a0
  000D4E  0c280001000c         cmpi.b   #$1, $c(a0)
  000D54  67000008             beq.w    loc_0D5E
  000D58  700c                 moveq    #$c, d0

loc_0D5A:
  000D5A  4e5e                 unlk     a6
  000D5C  4e75                 rts

loc_0D5E:
  000D5E  206efff0             movea.l  -$10(a6), a0
  000D62  2050                 movea.l  (a0), a0
  000D64  0c280001000d         cmpi.b   #$1, $d(a0)
  000D6A  67000006             beq.w    loc_0D72
  000D6E  7011                 moveq    #$11, d0
  000D70  60e8                 bra.b    loc_0D5A

loc_0D72:
  000D72  486effe8             pea.l    -$18(a6)
  000D76  201f                 move.l   (a7)+, d0
  000D78  4281                 clr.l    d1
  000D7A  7402                 moveq    #$2, d2
  000D7C  4283                 clr.l    d3
  000D7E  7801                 moveq    #$1, d4
  000D80  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000D84  2d40ffe0             move.l   d0, -$20(a6)
  000D88  2e2effe0             move.l   -$20(a6), d7
  000D8C  67000008             beq.w    loc_0D96
  000D90  202effe0             move.l   -$20(a6), d0
  000D94  60c4                 bra.b    loc_0D5A

loc_0D96:
  000D96  206efff0             movea.l  -$10(a6), a0
  000D9A  a029                 _HLock                                   ; trap $A029
  000D9C  206efff0             movea.l  -$10(a6), a0
  000DA0  2d50ffe4             move.l   (a0), -$1c(a6)
  000DA4  206effe4             movea.l  -$1c(a6), a0
  000DA8  226effe4             movea.l  -$1c(a6), a1
  000DAC  246effe4             movea.l  -$1c(a6), a2
  000DB0  122a000d             move.b   $d(a2), d1
  000DB4  e509                 lsl.b    #$2, d1
  000DB6  024100ff             andi.w   #$ff, d1
  000DBA  02810000ffff         andi.l   #$ffff, d1
  000DC0  d3c1                 adda.l   d1, a1
  000DC2  4280                 clr.l    d0
  000DC4  d3fc00000010         adda.l   #$10, a1
  000DCA  2209                 move.l   a1, d1
  000DCC  24280010             move.l   $10(a0), d2
  000DD0  486effec             pea.l    -$14(a6)
  000DD4  261f                 move.l   (a7)+, d3
  000DD6  4284                 clr.l    d4
  000DD8  4285                 clr.l    d5
  000DDA  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000DDE  2d40ffe0             move.l   d0, -$20(a6)
  000DE2  0cae0000000affe0     cmpi.l   #$a, -$20(a6)
  000DEA  6600000a             bne.w    loc_0DF6
  000DEE  42aeffdc             clr.l    -$24(a6)
  000DF2  4efa0046             jmp      loc_0E3A(pc)

loc_0DF6:
  000DF6  2e2effe0             move.l   -$20(a6), d7
  000DFA  67000010             beq.w    loc_0E0C
  000DFE  206efff0             movea.l  -$10(a6), a0
  000E02  a02a                 _HUnlock                                 ; trap $A02A
  000E04  202effe0             move.l   -$20(a6), d0
  000E08  6000ff50             bra.w    loc_0D5A

loc_0E0C:
  000E0C  206effec             movea.l  -$14(a6), a0
  000E10  2050                 movea.l  (a0), a0
  000E12  1028000c             move.b   $c(a0), d0
  000E16  4efa001a             jmp      loc_0E32(pc)

loc_0E1A:
  000E1A  2d7c00000003ffdc     move.l   #$3, -$24(a6)
  000E22  4efa0016             jmp      loc_0E3A(pc)

loc_0E26:
  000E26  2d7c00000002ffdc     move.l   #$2, -$24(a6)
  000E2E  4efa000a             jmp      loc_0E3A(pc)

loc_0E32:
  000E32  0c000008             cmpi.b   #$8, d0
  000E36  67e2                 beq.b    loc_0E1A
  000E38  60ec                 bra.b    loc_0E26

loc_0E3A:
  000E3A  206effe8             movea.l  -$18(a6), a0
  000E3E  2050                 movea.l  (a0), a0
  000E40  216effdc0010         move.l   -$24(a6), $10(a0)
  000E46  206efff0             movea.l  -$10(a6), a0
  000E4A  a02a                 _HUnlock                                 ; trap $A02A
  000E4C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000E50  2d40ffe0             move.l   d0, -$20(a6)
  000E54  202effe8             move.l   -$18(a6), d0
  000E58  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000E5C  2d40ffe0             move.l   d0, -$20(a6)
  000E60  4280                 clr.l    d0
  000E62  6000fef6             bra.w    loc_0D5A

JT229:
  000E66  4e56fec0             link.w   a6, #$fec0
  000E6A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000E70  486efff0             pea.l    -$10(a6)
  000E74  201f                 move.l   (a7)+, d0
  000E76  7201                 moveq    #$1, d1
  000E78  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000E7C  2d40ffe8             move.l   d0, -$18(a6)
  000E80  2e2effe8             move.l   -$18(a6), d7
  000E84  6700000a             beq.w    loc_0E90
  000E88  202effe8             move.l   -$18(a6), d0

loc_0E8C:
  000E8C  4e5e                 unlk     a6
  000E8E  4e75                 rts

loc_0E90:
  000E90  486effec             pea.l    -$14(a6)
  000E94  201f                 move.l   (a7)+, d0
  000E96  4281                 clr.l    d1
  000E98  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000E9C  2d40ffe8             move.l   d0, -$18(a6)
  000EA0  2e2effe8             move.l   -$18(a6), d7
  000EA4  67000008             beq.w    loc_0EAE
  000EA8  202effe8             move.l   -$18(a6), d0
  000EAC  60de                 bra.b    loc_0E8C

loc_0EAE:
  000EAE  206efff0             movea.l  -$10(a6), a0
  000EB2  2050                 movea.l  (a0), a0
  000EB4  0c280001000c         cmpi.b   #$1, $c(a0)
  000EBA  67000006             beq.w    loc_0EC2
  000EBE  700c                 moveq    #$c, d0
  000EC0  60ca                 bra.b    loc_0E8C

loc_0EC2:
  000EC2  206efff0             movea.l  -$10(a6), a0
  000EC6  2050                 movea.l  (a0), a0
  000EC8  0c280001000d         cmpi.b   #$1, $d(a0)
  000ECE  63000006             bls.w    loc_0ED6
  000ED2  7011                 moveq    #$11, d0
  000ED4  60b6                 bra.b    loc_0E8C

loc_0ED6:
  000ED6  202efff0             move.l   -$10(a6), d0
  000EDA  4ead051a             jsr      $51a(a5)                        ; -> CODE 14 JT159
  000EDE  2d40ffe8             move.l   d0, -$18(a6)
  000EE2  2e2effe8             move.l   -$18(a6), d7
  000EE6  67000008             beq.w    loc_0EF0
  000EEA  202effe8             move.l   -$18(a6), d0
  000EEE  609c                 bra.b    loc_0E8C

loc_0EF0:
  000EF0  206effec             movea.l  -$14(a6), a0
  000EF4  a029                 _HLock                                   ; trap $A029
  000EF6  202effec             move.l   -$14(a6), d0
  000EFA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000EFE  1d40fee8             move.b   d0, -$118(a6)
  000F02  206effec             movea.l  -$14(a6), a0
  000F06  2050                 movea.l  (a0), a0
  000F08  226effec             movea.l  -$14(a6), a1
  000F0C  2251                 movea.l  (a1), a1
  000F0E  1029000d             move.b   $d(a1), d0
  000F12  e508                 lsl.b    #$2, d0
  000F14  024000ff             andi.w   #$ff, d0
  000F18  02800000ffff         andi.l   #$ffff, d0
  000F1E  d1c0                 adda.l   d0, a0
  000F20  d1fc00000010         adda.l   #$10, a0
  000F26  43eefee9             lea.l    -$117(a6), a1
  000F2A  102efee8             move.b   -$118(a6), d0
  000F2E  0280000000ff         andi.l   #$ff, d0
  000F34  a02e                 _BlockMove                               ; trap $A02E
  000F36  42a7                 clr.l    -(a7)
  000F38  a924                 _FrontWindow                             ; trap $A924
  000F3A  205f                 movea.l  (a7)+, a0
  000F3C  2f08                 move.l   a0, -(a7)
  000F3E  486efee8             pea.l    -$118(a6)
  000F42  a91a                 _SetWTitle                               ; trap $A91A
  000F44  206effec             movea.l  -$14(a6), a0
  000F48  a02a                 _HUnlock                                 ; trap $A02A
  000F4A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000F4E  2d40ffe8             move.l   d0, -$18(a6)
  000F52  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000F56  2d40ffe8             move.l   d0, -$18(a6)
  000F5A  202effe8             move.l   -$18(a6), d0
  000F5E  6000ff2c             bra.w    loc_0E8C

JT231:
  000F62  4e56ffc0             link.w   a6, #$ffc0
  000F66  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000F6C  486efff0             pea.l    -$10(a6)
  000F70  201f                 move.l   (a7)+, d0
  000F72  4281                 clr.l    d1
  000F74  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000F78  2d40ffe8             move.l   d0, -$18(a6)
  000F7C  2e2effe8             move.l   -$18(a6), d7
  000F80  6700000a             beq.w    loc_0F8C
  000F84  202effe8             move.l   -$18(a6), d0

loc_0F88:
  000F88  4e5e                 unlk     a6
  000F8A  4e75                 rts

loc_0F8C:
  000F8C  206efff0             movea.l  -$10(a6), a0
  000F90  2050                 movea.l  (a0), a0
  000F92  0c280001000c         cmpi.b   #$1, $c(a0)
  000F98  66000064             bne.w    loc_0FFE
  000F9C  206efff0             movea.l  -$10(a6), a0
  000FA0  a029                 _HLock                                   ; trap $A029
  000FA2  202efff0             move.l   -$10(a6), d0
  000FA6  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000FAA  2400                 move.l   d0, d2
  000FAC  206efff0             movea.l  -$10(a6), a0
  000FB0  2050                 movea.l  (a0), a0
  000FB2  226efff0             movea.l  -$10(a6), a1
  000FB6  2251                 movea.l  (a1), a1
  000FB8  1229000d             move.b   $d(a1), d1
  000FBC  e509                 lsl.b    #$2, d1
  000FBE  024100ff             andi.w   #$ff, d1
  000FC2  02810000ffff         andi.l   #$ffff, d1
  000FC8  d1c1                 adda.l   d1, a0
  000FCA  4280                 clr.l    d0
  000FCC  d1fc00000010         adda.l   #$10, a0
  000FD2  2208                 move.l   a0, d1
  000FD4  486effec             pea.l    -$14(a6)
  000FD8  261f                 move.l   (a7)+, d3
  000FDA  4284                 clr.l    d4
  000FDC  4285                 clr.l    d5
  000FDE  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  000FE2  2d40ffe8             move.l   d0, -$18(a6)
  000FE6  206efff0             movea.l  -$10(a6), a0
  000FEA  a02a                 _HUnlock                                 ; trap $A02A
  000FEC  2e2effe8             move.l   -$18(a6), d7
  000FF0  66000008             bne.w    loc_0FFA
  000FF4  2d6effecfff0         move.l   -$14(a6), -$10(a6)

loc_0FFA:
  000FFA  4efa0056             jmp      loc_1052(pc)

loc_0FFE:
  000FFE  206efff0             movea.l  -$10(a6), a0
  001002  2050                 movea.l  (a0), a0
  001004  0c280002000c         cmpi.b   #$2, $c(a0)
  00100A  66000046             bne.w    loc_1052
  00100E  206efff0             movea.l  -$10(a6), a0
  001012  2050                 movea.l  (a0), a0
  001014  1e28000d             move.b   $d(a0), d7
  001018  66000038             bne.w    loc_1052
  00101C  206efff0             movea.l  -$10(a6), a0
  001020  2050                 movea.l  (a0), a0
  001022  20280010             move.l   $10(a0), d0
  001026  4efa0022             jmp      loc_104A(pc)

loc_102A:
  00102A  41edf130             lea.l    -$ed0(a5), a0
  00102E  302df12e             move.w   -$ed2(a5), d0
  001032  c1fc019a             muls.w   #$19a, d0
  001036  d1c0                 adda.l   d0, a0
  001038  2050                 movea.l  (a0), a0
  00103A  2050                 movea.l  (a0), a0
  00103C  2d680014fff0         move.l   $14(a0), -$10(a6)
  001042  4efa000e             jmp      loc_1052(pc)
  001046  4efa000a             jmp      loc_1052(pc)

loc_104A:
  00104A  0c8000000001         cmpi.l   #$1, d0
  001050  67d8                 beq.b    loc_102A

loc_1052:
  001052  7017                 moveq    #$17, d0
  001054  6000ff32             bra.w    loc_0F88
  001058  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00105C  2d40ffe8             move.l   d0, -$18(a6)
  001060  202effe8             move.l   -$18(a6), d0
  001064  6000ff22             bra.w    loc_0F88

JT230:
  001068  4e56ffc4             link.w   a6, #$ffc4
  00106C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001072  48e70018             movem.l  a3-a4, -(a7)
  001076  486effc0             pea.l    -$40(a6)
  00107A  201f                 move.l   (a7)+, d0
  00107C  4281                 clr.l    d1
  00107E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001082  4cdf1800             movem.l  (a7)+, a3-a4
  001086  2d40ffec             move.l   d0, -$14(a6)
  00108A  2e2effec             move.l   -$14(a6), d7
  00108E  6700000a             beq.w    loc_109A
  001092  202effec             move.l   -$14(a6), d0

loc_1096:
  001096  4e5e                 unlk     a6
  001098  4e75                 rts

loc_109A:
  00109A  48e70018             movem.l  a3-a4, -(a7)
  00109E  206effc0             movea.l  -$40(a6), a0
  0010A2  a029                 _HLock                                   ; trap $A029
  0010A4  4cdf1800             movem.l  (a7)+, a3-a4
  0010A8  2054                 movea.l  (a4), a0
  0010AA  2254                 movea.l  (a4), a1
  0010AC  1029000d             move.b   $d(a1), d0
  0010B0  e508                 lsl.b    #$2, d0
  0010B2  024000ff             andi.w   #$ff, d0
  0010B6  02800000ffff         andi.l   #$ffff, d0
  0010BC  d1c0                 adda.l   d0, a0
  0010BE  d1fc00000010         adda.l   #$10, a0
  0010C4  2d48fff0             move.l   a0, -$10(a6)
  0010C8  4e71                 nop
  0010CA  48e77ffe             movem.l  d1-d7/a0-a6, -(a7)
  0010CE  2d48fff0             move.l   a0, -$10(a6)
  0010D2  4e90                 jsr      (a0)
  0010D4  4cdf7ffe             movem.l  (a7)+, d1-d7/a0-a6
  0010D8  2d40fff0             move.l   d0, -$10(a6)
  0010DC  48e70018             movem.l  a3-a4, -(a7)
  0010E0  206effc0             movea.l  -$40(a6), a0
  0010E4  a02a                 _HUnlock                                 ; trap $A02A
  0010E6  4cdf1800             movem.l  (a7)+, a3-a4
  0010EA  48e70018             movem.l  a3-a4, -(a7)
  0010EE  486effbc             pea.l    -$44(a6)
  0010F2  201f                 move.l   (a7)+, d0
  0010F4  4281                 clr.l    d1
  0010F6  7402                 moveq    #$2, d2
  0010F8  4283                 clr.l    d3
  0010FA  7801                 moveq    #$1, d4
  0010FC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001100  4cdf1800             movem.l  (a7)+, a3-a4
  001104  2d40ffec             move.l   d0, -$14(a6)
  001108  2e2effec             move.l   -$14(a6), d7
  00110C  67000008             beq.w    loc_1116
  001110  202effec             move.l   -$14(a6), d0
  001114  6080                 bra.b    loc_1096

loc_1116:
  001116  2053                 movea.l  (a3), a0
  001118  216efff00010         move.l   -$10(a6), $10(a0)
  00111E  48e70018             movem.l  a3-a4, -(a7)
  001122  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001126  4cdf1800             movem.l  (a7)+, a3-a4
  00112A  48e70018             movem.l  a3-a4, -(a7)
  00112E  202effbc             move.l   -$44(a6), d0
  001132  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001136  4cdf1800             movem.l  (a7)+, a3-a4
  00113A  2d40ffec             move.l   d0, -$14(a6)
  00113E  202effec             move.l   -$14(a6), d0
  001142  6000ff52             bra.w    loc_1096

JT234:
  001146  4e56ffb0             link.w   a6, #$ffb0
  00114A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001150  486effec             pea.l    -$14(a6)
  001154  201f                 move.l   (a7)+, d0
  001156  4281                 clr.l    d1
  001158  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00115C  2d40fff0             move.l   d0, -$10(a6)
  001160  2e2efff0             move.l   -$10(a6), d7
  001164  6700000a             beq.w    loc_1170
  001168  202efff0             move.l   -$10(a6), d0

loc_116C:
  00116C  4e5e                 unlk     a6
  00116E  4e75                 rts

loc_1170:
  001170  202effec             move.l   -$14(a6), d0
  001174  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001178  0c8000000001         cmpi.l   #$1, d0
  00117E  67000006             beq.w    loc_1186
  001182  7009                 moveq    #$9, d0
  001184  60e6                 bra.b    loc_116C

loc_1186:
  001186  206effec             movea.l  -$14(a6), a0
  00118A  a029                 _HLock                                   ; trap $A029
  00118C  206effec             movea.l  -$14(a6), a0
  001190  2050                 movea.l  (a0), a0
  001192  226effec             movea.l  -$14(a6), a1
  001196  2251                 movea.l  (a1), a1
  001198  1029000d             move.b   $d(a1), d0
  00119C  e508                 lsl.b    #$2, d0
  00119E  024000ff             andi.w   #$ff, d0
  0011A2  02800000ffff         andi.l   #$ffff, d0
  0011A8  d1c0                 adda.l   d0, a0
  0011AA  d1fc00000010         adda.l   #$10, a0
  0011B0  2d48ffe8             move.l   a0, -$18(a6)
  0011B4  206effec             movea.l  -$14(a6), a0
  0011B8  2050                 movea.l  (a0), a0
  0011BA  1028000c             move.b   $c(a0), d0
  0011BE  4efa008c             jmp      loc_124C(pc)

loc_11C2:
  0011C2  206effe8             movea.l  -$18(a6), a0
  0011C6  703c                 moveq    #$3c, d0
  0011C8  2210                 move.l   (a0), d1
  0011CA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011CE  2d41ffe4             move.l   d1, -$1c(a6)
  0011D2  4efa0090             jmp      loc_1264(pc)

loc_11D6:
  0011D6  206effe8             movea.l  -$18(a6), a0
  0011DA  1010                 move.b   (a0), d0
  0011DC  4880                 ext.w    d0
  0011DE  c1fc003c             muls.w   #$3c, d0
  0011E2  2d40ffe4             move.l   d0, -$1c(a6)
  0011E6  4efa007c             jmp      loc_1264(pc)

loc_11EA:
  0011EA  defcffd8             adda.w   #$ffd8, a7
  0011EE  486effb0             pea.l    -$50(a6)
  0011F2  defcfff6             adda.w   #$fff6, a7
  0011F6  206effe8             movea.l  -$18(a6), a0
  0011FA  2d7a1488ff88         move.l   $2684(pc), -$78(a6)
  001200  2d7a1486ff8c         move.l   $2688(pc), -$74(a6)
  001206  3d7a1484ff90         move.w   $268c(pc), -$70(a6)
  00120C  4850                 pea.l    (a0)
  00120E  486eff88             pea.l    -$78(a6)
  001212  3f3c0004             move.w   #$4, -(a7)
  001216  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  001218  2d6eff88ff7a         move.l   -$78(a6), -$86(a6)
  00121E  2d6eff8cff7e         move.l   -$74(a6), -$82(a6)
  001224  3d6eff90ff82         move.w   -$70(a6), -$7e(a6)
  00122A  4ead0032             jsr      $32(a5)                         ; -> CODE 1 JT2
  00122E  defc0036             adda.w   #$36, a7
  001232  41eeffb0             lea.l    -$50(a6), a0
  001236  4ead0132             jsr      $132(a5)                        ; -> CODE 1 _X2U (JT34)
  00123A  2d40ffe4             move.l   d0, -$1c(a6)
  00123E  4efa0024             jmp      loc_1264(pc)

loc_1242:
  001242  700c                 moveq    #$c, d0
  001244  6000ff26             bra.w    loc_116C
  001248  4efa001a             jmp      loc_1264(pc)

loc_124C:
  00124C  0c000002             cmpi.b   #$2, d0
  001250  6700ff70             beq.w    loc_11C2
  001254  0c000003             cmpi.b   #$3, d0
  001258  6790                 beq.b    loc_11EA
  00125A  0c000004             cmpi.b   #$4, d0
  00125E  6700ff76             beq.w    loc_11D6
  001262  60de                 bra.b    loc_1242

loc_1264:
  001264  206effec             movea.l  -$14(a6), a0
  001268  a02a                 _HUnlock                                 ; trap $A02A
  00126A  2e2effe4             move.l   -$1c(a6), d7
  00126E  64000008             bcc.w    loc_1278
  001272  700c                 moveq    #$c, d0
  001274  6000fef6             bra.w    loc_116C

loc_1278:
  001278  2e2effe4             move.l   -$1c(a6), d7
  00127C  66000008             bne.w    loc_1286
  001280  4280                 clr.l    d0
  001282  6000fee8             bra.w    loc_116C

loc_1286:
  001286  3d7cffc4ffdc         move.w   #$ffc4, -$24(a6)
  00128C  42aeffd8             clr.l    -$28(a6)
  001290  2038016a             move.l   $16a.w, d0
  001294  d0aeffe4             add.l    -$1c(a6), d0
  001298  2d40ffde             move.l   d0, -$22(a6)
  00129C  486effd8             pea.l    -$28(a6)
  0012A0  201f                 move.l   (a7)+, d0
  0012A2  4ead02ba             jsr      $2ba(a5)                        ; -> CODE 5 JT83
  0012A6  6000fec4             bra.w    loc_116C

JT235:
  0012AA  4e56ffbc             link.w   a6, #$ffbc
  0012AE  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)

loc_12B4:
  0012B4  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0012B8  4a80                 tst.l    d0
  0012BA  66000004             bne.w    loc_12C0
  0012BE  60f4                 bra.b    loc_12B4

loc_12C0:
  0012C0  486effe4             pea.l    -$1c(a6)
  0012C4  201f                 move.l   (a7)+, d0
  0012C6  4ead0282             jsr      $282(a5)                        ; -> CODE 5 JT76
  0012CA  4a80                 tst.l    d0
  0012CC  66000004             bne.w    loc_12D2
  0012D0  60ee                 bra.b    loc_12C0

loc_12D2:
  0012D2  41edf130             lea.l    -$ed0(a5), a0
  0012D6  302df12e             move.w   -$ed2(a5), d0
  0012DA  c1fc019a             muls.w   #$19a, d0
  0012DE  d1c0                 adda.l   d0, a0
  0012E0  08a800020198         bclr.b   #$2, $198(a0)
  0012E6  4280                 clr.l    d0
  0012E8  4e5e                 unlk     a6
  0012EA  4e75                 rts

JT227:
  0012EC  4e56ff98             link.w   a6, #$ff98
  0012F0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0012F6  486efff0             pea.l    -$10(a6)
  0012FA  201f                 move.l   (a7)+, d0
  0012FC  4281                 clr.l    d1
  0012FE  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001302  2d40ffd8             move.l   d0, -$28(a6)
  001306  2e2effd8             move.l   -$28(a6), d7
  00130A  6700000a             beq.w    loc_1316
  00130E  202effd8             move.l   -$28(a6), d0

loc_1312:
  001312  4e5e                 unlk     a6
  001314  4e75                 rts

loc_1316:
  001316  486effec             pea.l    -$14(a6)
  00131A  201f                 move.l   (a7)+, d0
  00131C  7201                 moveq    #$1, d1
  00131E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001322  2d40ffd8             move.l   d0, -$28(a6)
  001326  2e2effd8             move.l   -$28(a6), d7
  00132A  67000008             beq.w    loc_1334
  00132E  202effd8             move.l   -$28(a6), d0
  001332  60de                 bra.b    loc_1312

loc_1334:
  001334  206effec             movea.l  -$14(a6), a0
  001338  2050                 movea.l  (a0), a0
  00133A  0c280001000c         cmpi.b   #$1, $c(a0)
  001340  67000006             beq.w    loc_1348
  001344  700c                 moveq    #$c, d0
  001346  60ca                 bra.b    loc_1312

loc_1348:
  001348  206effec             movea.l  -$14(a6), a0
  00134C  2050                 movea.l  (a0), a0
  00134E  0c280001000d         cmpi.b   #$1, $d(a0)
  001354  63000006             bls.w    loc_135C
  001358  7008                 moveq    #$8, d0
  00135A  60b6                 bra.b    loc_1312

loc_135C:
  00135C  206efff0             movea.l  -$10(a6), a0
  001360  2050                 movea.l  (a0), a0
  001362  0c280001000d         cmpi.b   #$1, $d(a0)
  001368  63000006             bls.w    loc_1370
  00136C  7008                 moveq    #$8, d0
  00136E  60a2                 bra.b    loc_1312

loc_1370:
  001370  202efff0             move.l   -$10(a6), d0
  001374  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001378  2d40ffd4             move.l   d0, -$2c(a6)
  00137C  2e2effd4             move.l   -$2c(a6), d7
  001380  67000026             beq.w    loc_13A8
  001384  2d6efff0ffe4         move.l   -$10(a6), -$1c(a6)
  00138A  486efff0             pea.l    -$10(a6)
  00138E  201f                 move.l   (a7)+, d0
  001390  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  001394  2d40ffd8             move.l   d0, -$28(a6)
  001398  2e2effd8             move.l   -$28(a6), d7
  00139C  6700000a             beq.w    loc_13A8
  0013A0  202effd8             move.l   -$28(a6), d0
  0013A4  6000ff6c             bra.w    loc_1312

loc_13A8:
  0013A8  2e2effd4             move.l   -$2c(a6), d7
  0013AC  6706                 beq.b    loc_13B4
  0013AE  282effd4             move.l   -$2c(a6), d4
  0013B2  6002                 bra.b    loc_13B6

loc_13B4:
  0013B4  7801                 moveq    #$1, d4

loc_13B6:
  0013B6  2e2effd4             move.l   -$2c(a6), d7
  0013BA  6706                 beq.b    loc_13C2
  0013BC  163c0001             move.b   #$1, d3
  0013C0  6002                 bra.b    loc_13C4

loc_13C2:
  0013C2  4203                 clr.b    d3

loc_13C4:
  0013C4  4883                 ext.w    d3
  0013C6  48c3                 ext.l    d3
  0013C8  486effe8             pea.l    -$18(a6)
  0013CC  201f                 move.l   (a7)+, d0
  0013CE  4281                 clr.l    d1
  0013D0  7404                 moveq    #$4, d2
  0013D2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0013D6  2d40ffd8             move.l   d0, -$28(a6)
  0013DA  2e2effd8             move.l   -$28(a6), d7
  0013DE  6700000a             beq.w    loc_13EA
  0013E2  202effd8             move.l   -$28(a6), d0
  0013E6  6000ff2a             bra.w    loc_1312

loc_13EA:
  0013EA  2e2effd4             move.l   -$2c(a6), d7
  0013EE  6700000e             beq.w    loc_13FE
  0013F2  206effe8             movea.l  -$18(a6), a0
  0013F6  2050                 movea.l  (a0), a0
  0013F8  216effd40010         move.l   -$2c(a6), $10(a0)

loc_13FE:
  0013FE  206effe8             movea.l  -$18(a6), a0
  001402  a029                 _HLock                                   ; trap $A029
  001404  206effe8             movea.l  -$18(a6), a0
  001408  226effe8             movea.l  -$18(a6), a1
  00140C  1029000d             move.b   $d(a1), d0
  001410  e508                 lsl.b    #$2, d0
  001412  024000ff             andi.w   #$ff, d0
  001416  02800000ffff         andi.l   #$ffff, d0
  00141C  d1c0                 adda.l   d0, a0
  00141E  d1fc00000010         adda.l   #$10, a0
  001424  2d48ffc4             move.l   a0, -$3c(a6)
  001428  42aeffc8             clr.l    -$38(a6)

loc_142C:
  00142C  202effc8             move.l   -$38(a6), d0
  001430  b0aeffd4             cmp.l    -$2c(a6), d0
  001434  6c000012             bge.w    loc_1448
  001438  206effc4             movea.l  -$3c(a6), a0
  00143C  d1eeffc8             adda.l   -$38(a6), a0
  001440  4210                 clr.b    (a0)
  001442  52aeffc8             addq.l   #$1, -$38(a6)
  001446  60e4                 bra.b    loc_142C

loc_1448:
  001448  2e2effd4             move.l   -$2c(a6), d7
  00144C  6600000a             bne.w    loc_1458
  001450  206effc4             movea.l  -$3c(a6), a0
  001454  10bcffff             move.b   #$ff, (a0)

loc_1458:
  001458  206effec             movea.l  -$14(a6), a0
  00145C  a029                 _HLock                                   ; trap $A029
  00145E  202effec             move.l   -$14(a6), d0
  001462  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001466  2400                 move.l   d0, d2
  001468  206effec             movea.l  -$14(a6), a0
  00146C  2050                 movea.l  (a0), a0
  00146E  226effec             movea.l  -$14(a6), a1
  001472  2251                 movea.l  (a1), a1
  001474  1229000d             move.b   $d(a1), d1
  001478  e509                 lsl.b    #$2, d1
  00147A  024100ff             andi.w   #$ff, d1
  00147E  02810000ffff         andi.l   #$ffff, d1
  001484  d1c1                 adda.l   d1, a0
  001486  4280                 clr.l    d0
  001488  d1fc00000010         adda.l   #$10, a0
  00148E  2208                 move.l   a0, d1
  001490  486effe0             pea.l    -$20(a6)
  001494  261f                 move.l   (a7)+, d3
  001496  4284                 clr.l    d4
  001498  4285                 clr.l    d5
  00149A  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  00149E  2d40ffd8             move.l   d0, -$28(a6)
  0014A2  206efff0             movea.l  -$10(a6), a0
  0014A6  a02a                 _HUnlock                                 ; trap $A02A
  0014A8  0cae0000000affd8     cmpi.l   #$a, -$28(a6)
  0014B0  66000006             bne.w    loc_14B8
  0014B4  4efa011e             jmp      loc_15D4(pc)

loc_14B8:
  0014B8  2e2effd8             move.l   -$28(a6), d7
  0014BC  67000012             beq.w    loc_14D0
  0014C0  202effe8             move.l   -$18(a6), d0
  0014C4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0014C8  202effd8             move.l   -$28(a6), d0
  0014CC  6000fe44             bra.w    loc_1312

loc_14D0:
  0014D0  206effe0             movea.l  -$20(a6), a0
  0014D4  2050                 movea.l  (a0), a0
  0014D6  082800050004         btst.b   #$5, $4(a0)
  0014DC  67000010             beq.w    loc_14EE
  0014E0  202effe8             move.l   -$18(a6), d0
  0014E4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0014E8  7019                 moveq    #$19, d0
  0014EA  6000fe26             bra.w    loc_1312

loc_14EE:
  0014EE  206efff0             movea.l  -$10(a6), a0
  0014F2  a029                 _HLock                                   ; trap $A029
  0014F4  206effe8             movea.l  -$18(a6), a0
  0014F8  226effe8             movea.l  -$18(a6), a1
  0014FC  1029000d             move.b   $d(a1), d0
  001500  e508                 lsl.b    #$2, d0
  001502  024000ff             andi.w   #$ff, d0
  001506  02800000ffff         andi.l   #$ffff, d0
  00150C  d1c0                 adda.l   d0, a0
  00150E  d1fc00000010         adda.l   #$10, a0
  001514  2d48ffc4             move.l   a0, -$3c(a6)
  001518  206effe0             movea.l  -$20(a6), a0
  00151C  2050                 movea.l  (a0), a0
  00151E  20280010             move.l   $10(a0), d0
  001522  5580                 subq.l   #$2, d0
  001524  2d40ffd0             move.l   d0, -$30(a6)
  001528  206efff0             movea.l  -$10(a6), a0
  00152C  2050                 movea.l  (a0), a0
  00152E  226efff0             movea.l  -$10(a6), a1
  001532  2251                 movea.l  (a1), a1
  001534  1029000d             move.b   $d(a1), d0
  001538  e508                 lsl.b    #$2, d0
  00153A  024000ff             andi.w   #$ff, d0
  00153E  02800000ffff         andi.l   #$ffff, d0
  001544  d1c0                 adda.l   d0, a0
  001546  d1fc00000010         adda.l   #$10, a0
  00154C  2d48ffc0             move.l   a0, -$40(a6)
  001550  2d7c00000001ffcc     move.l   #$1, -$34(a6)

loc_1558:
  001558  202effcc             move.l   -$34(a6), d0
  00155C  b0aeffd0             cmp.l    -$30(a6), d0
  001560  6e000072             bgt.w    loc_15D4
  001564  206effe0             movea.l  -$20(a6), a0
  001568  2050                 movea.l  (a0), a0
  00156A  202effcc             move.l   -$34(a6), d0
  00156E  5480                 addq.l   #$2, d0
  001570  e588                 lsl.l    #$2, d0
  001572  d1c0                 adda.l   d0, a0
  001574  2d680010ffdc         move.l   $10(a0), -$24(a6)
  00157A  206effdc             movea.l  -$24(a6), a0
  00157E  2050                 movea.l  (a0), a0
  001580  08a800030005         bclr.b   #$3, $5(a0)
  001586  42aeffc8             clr.l    -$38(a6)

loc_158A:
  00158A  202effc8             move.l   -$38(a6), d0
  00158E  b0aeffd4             cmp.l    -$2c(a6), d0
  001592  6c00003a             bge.w    loc_15CE
  001596  206effc0             movea.l  -$40(a6), a0
  00159A  202effc8             move.l   -$38(a6), d0
  00159E  e588                 lsl.l    #$2, d0
  0015A0  d1c0                 adda.l   d0, a0
  0015A2  202effcc             move.l   -$34(a6), d0
  0015A6  b090                 cmp.l    (a0), d0
  0015A8  6600001e             bne.w    loc_15C8
  0015AC  206effdc             movea.l  -$24(a6), a0
  0015B0  2050                 movea.l  (a0), a0
  0015B2  08e800030005         bset.b   #$3, $5(a0)
  0015B8  206effc4             movea.l  -$3c(a6), a0
  0015BC  d1eeffc8             adda.l   -$38(a6), a0
  0015C0  10bcffff             move.b   #$ff, (a0)
  0015C4  4efa0008             jmp      loc_15CE(pc)

loc_15C8:
  0015C8  52aeffc8             addq.l   #$1, -$38(a6)
  0015CC  60bc                 bra.b    loc_158A

loc_15CE:
  0015CE  52aeffcc             addq.l   #$1, -$34(a6)
  0015D2  6084                 bra.b    loc_1558

loc_15D4:
  0015D4  206effe8             movea.l  -$18(a6), a0
  0015D8  a02a                 _HUnlock                                 ; trap $A02A
  0015DA  206efff0             movea.l  -$10(a6), a0
  0015DE  a02a                 _HUnlock                                 ; trap $A02A
  0015E0  206effe4             movea.l  -$1c(a6), a0
  0015E4  b1eefff0             cmpa.l   -$10(a6), a0
  0015E8  6700000a             beq.w    loc_15F4
  0015EC  202efff0             move.l   -$10(a6), d0
  0015F0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_15F4:
  0015F4  486efff0             pea.l    -$10(a6)
  0015F8  201f                 move.l   (a7)+, d0
  0015FA  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  0015FE  486effec             pea.l    -$14(a6)
  001602  201f                 move.l   (a7)+, d0
  001604  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001608  202effe8             move.l   -$18(a6), d0
  00160C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001610  202effd8             move.l   -$28(a6), d0
  001614  6000fcfc             bra.w    loc_1312

JT228:
  001618  4e56ff98             link.w   a6, #$ff98
  00161C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001622  486efff0             pea.l    -$10(a6)
  001626  201f                 move.l   (a7)+, d0
  001628  4281                 clr.l    d1
  00162A  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00162E  2d40ffd8             move.l   d0, -$28(a6)
  001632  2e2effd8             move.l   -$28(a6), d7
  001636  6700000a             beq.w    loc_1642
  00163A  202effd8             move.l   -$28(a6), d0

loc_163E:
  00163E  4e5e                 unlk     a6
  001640  4e75                 rts

loc_1642:
  001642  486effec             pea.l    -$14(a6)
  001646  201f                 move.l   (a7)+, d0
  001648  7201                 moveq    #$1, d1
  00164A  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00164E  2d40ffd8             move.l   d0, -$28(a6)
  001652  2e2effd8             move.l   -$28(a6), d7
  001656  67000008             beq.w    loc_1660
  00165A  202effd8             move.l   -$28(a6), d0
  00165E  60de                 bra.b    loc_163E

loc_1660:
  001660  206effec             movea.l  -$14(a6), a0
  001664  2050                 movea.l  (a0), a0
  001666  0c280001000c         cmpi.b   #$1, $c(a0)
  00166C  67000006             beq.w    loc_1674
  001670  700c                 moveq    #$c, d0
  001672  60ca                 bra.b    loc_163E

loc_1674:
  001674  206effec             movea.l  -$14(a6), a0
  001678  2050                 movea.l  (a0), a0
  00167A  0c280001000d         cmpi.b   #$1, $d(a0)
  001680  63000006             bls.w    loc_1688
  001684  7008                 moveq    #$8, d0
  001686  60b6                 bra.b    loc_163E

loc_1688:
  001688  206efff0             movea.l  -$10(a6), a0
  00168C  2050                 movea.l  (a0), a0
  00168E  0c280001000d         cmpi.b   #$1, $d(a0)
  001694  63000006             bls.w    loc_169C
  001698  7008                 moveq    #$8, d0
  00169A  60a2                 bra.b    loc_163E

loc_169C:
  00169C  202efff0             move.l   -$10(a6), d0
  0016A0  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0016A4  2d40ffd4             move.l   d0, -$2c(a6)
  0016A8  2e2effd4             move.l   -$2c(a6), d7
  0016AC  67000026             beq.w    loc_16D4
  0016B0  2d6efff0ffe4         move.l   -$10(a6), -$1c(a6)
  0016B6  486efff0             pea.l    -$10(a6)
  0016BA  201f                 move.l   (a7)+, d0
  0016BC  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0016C0  2d40ffd8             move.l   d0, -$28(a6)
  0016C4  2e2effd8             move.l   -$28(a6), d7
  0016C8  6700000a             beq.w    loc_16D4
  0016CC  202effd8             move.l   -$28(a6), d0
  0016D0  6000ff6c             bra.w    loc_163E

loc_16D4:
  0016D4  2e2effd4             move.l   -$2c(a6), d7
  0016D8  6706                 beq.b    loc_16E0
  0016DA  282effd4             move.l   -$2c(a6), d4
  0016DE  6002                 bra.b    loc_16E2

loc_16E0:
  0016E0  7801                 moveq    #$1, d4

loc_16E2:
  0016E2  2e2effd4             move.l   -$2c(a6), d7
  0016E6  6706                 beq.b    loc_16EE
  0016E8  163c0001             move.b   #$1, d3
  0016EC  6002                 bra.b    loc_16F0

loc_16EE:
  0016EE  4203                 clr.b    d3

loc_16F0:
  0016F0  4883                 ext.w    d3
  0016F2  48c3                 ext.l    d3
  0016F4  486effe8             pea.l    -$18(a6)
  0016F8  201f                 move.l   (a7)+, d0
  0016FA  4281                 clr.l    d1
  0016FC  7404                 moveq    #$4, d2
  0016FE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001702  2d40ffd8             move.l   d0, -$28(a6)
  001706  2e2effd8             move.l   -$28(a6), d7
  00170A  6700000a             beq.w    loc_1716
  00170E  202effd8             move.l   -$28(a6), d0
  001712  6000ff2a             bra.w    loc_163E

loc_1716:
  001716  2e2effd4             move.l   -$2c(a6), d7
  00171A  6700000e             beq.w    loc_172A
  00171E  206effe8             movea.l  -$18(a6), a0
  001722  2050                 movea.l  (a0), a0
  001724  216effd40010         move.l   -$2c(a6), $10(a0)

loc_172A:
  00172A  206effe8             movea.l  -$18(a6), a0
  00172E  a029                 _HLock                                   ; trap $A029
  001730  206effe8             movea.l  -$18(a6), a0
  001734  226effe8             movea.l  -$18(a6), a1
  001738  1029000d             move.b   $d(a1), d0
  00173C  e508                 lsl.b    #$2, d0
  00173E  024000ff             andi.w   #$ff, d0
  001742  02800000ffff         andi.l   #$ffff, d0
  001748  d1c0                 adda.l   d0, a0
  00174A  d1fc00000010         adda.l   #$10, a0
  001750  2d48ffc4             move.l   a0, -$3c(a6)
  001754  42aeffc8             clr.l    -$38(a6)

loc_1758:
  001758  202effc8             move.l   -$38(a6), d0
  00175C  b0aeffd4             cmp.l    -$2c(a6), d0
  001760  6c000012             bge.w    loc_1774
  001764  206effc4             movea.l  -$3c(a6), a0
  001768  d1eeffc8             adda.l   -$38(a6), a0
  00176C  4210                 clr.b    (a0)
  00176E  52aeffc8             addq.l   #$1, -$38(a6)
  001772  60e4                 bra.b    loc_1758

loc_1774:
  001774  2e2effd4             move.l   -$2c(a6), d7
  001778  6600000a             bne.w    loc_1784
  00177C  206effc4             movea.l  -$3c(a6), a0
  001780  10bcffff             move.b   #$ff, (a0)

loc_1784:
  001784  206effec             movea.l  -$14(a6), a0
  001788  a029                 _HLock                                   ; trap $A029
  00178A  202effec             move.l   -$14(a6), d0
  00178E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001792  2400                 move.l   d0, d2
  001794  206effec             movea.l  -$14(a6), a0
  001798  2050                 movea.l  (a0), a0
  00179A  226effec             movea.l  -$14(a6), a1
  00179E  2251                 movea.l  (a1), a1
  0017A0  1229000d             move.b   $d(a1), d1
  0017A4  e509                 lsl.b    #$2, d1
  0017A6  024100ff             andi.w   #$ff, d1
  0017AA  02810000ffff         andi.l   #$ffff, d1
  0017B0  d1c1                 adda.l   d1, a0
  0017B2  4280                 clr.l    d0
  0017B4  d1fc00000010         adda.l   #$10, a0
  0017BA  2208                 move.l   a0, d1
  0017BC  486effe0             pea.l    -$20(a6)
  0017C0  261f                 move.l   (a7)+, d3
  0017C2  4284                 clr.l    d4
  0017C4  4285                 clr.l    d5
  0017C6  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0017CA  2d40ffd8             move.l   d0, -$28(a6)
  0017CE  206efff0             movea.l  -$10(a6), a0
  0017D2  a02a                 _HUnlock                                 ; trap $A02A
  0017D4  0cae0000000affd8     cmpi.l   #$a, -$28(a6)
  0017DC  66000006             bne.w    loc_17E4
  0017E0  4efa011e             jmp      loc_1900(pc)

loc_17E4:
  0017E4  2e2effd8             move.l   -$28(a6), d7
  0017E8  67000012             beq.w    loc_17FC
  0017EC  202effe8             move.l   -$18(a6), d0
  0017F0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0017F4  202effd8             move.l   -$28(a6), d0
  0017F8  6000fe44             bra.w    loc_163E

loc_17FC:
  0017FC  206effe0             movea.l  -$20(a6), a0
  001800  2050                 movea.l  (a0), a0
  001802  082800050004         btst.b   #$5, $4(a0)
  001808  67000010             beq.w    loc_181A
  00180C  202effe8             move.l   -$18(a6), d0
  001810  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001814  7019                 moveq    #$19, d0
  001816  6000fe26             bra.w    loc_163E

loc_181A:
  00181A  206efff0             movea.l  -$10(a6), a0
  00181E  a029                 _HLock                                   ; trap $A029
  001820  206effe8             movea.l  -$18(a6), a0
  001824  226effe8             movea.l  -$18(a6), a1
  001828  1029000d             move.b   $d(a1), d0
  00182C  e508                 lsl.b    #$2, d0
  00182E  024000ff             andi.w   #$ff, d0
  001832  02800000ffff         andi.l   #$ffff, d0
  001838  d1c0                 adda.l   d0, a0
  00183A  d1fc00000010         adda.l   #$10, a0
  001840  2d48ffc4             move.l   a0, -$3c(a6)
  001844  206effe0             movea.l  -$20(a6), a0
  001848  2050                 movea.l  (a0), a0
  00184A  20280010             move.l   $10(a0), d0
  00184E  5580                 subq.l   #$2, d0
  001850  2d40ffd0             move.l   d0, -$30(a6)
  001854  206efff0             movea.l  -$10(a6), a0
  001858  2050                 movea.l  (a0), a0
  00185A  226efff0             movea.l  -$10(a6), a1
  00185E  2251                 movea.l  (a1), a1
  001860  1029000d             move.b   $d(a1), d0
  001864  e508                 lsl.b    #$2, d0
  001866  024000ff             andi.w   #$ff, d0
  00186A  02800000ffff         andi.l   #$ffff, d0
  001870  d1c0                 adda.l   d0, a0
  001872  d1fc00000010         adda.l   #$10, a0
  001878  2d48ffc0             move.l   a0, -$40(a6)
  00187C  2d7c00000001ffcc     move.l   #$1, -$34(a6)

loc_1884:
  001884  202effcc             move.l   -$34(a6), d0
  001888  b0aeffd0             cmp.l    -$30(a6), d0
  00188C  6e000072             bgt.w    loc_1900
  001890  206effe0             movea.l  -$20(a6), a0
  001894  2050                 movea.l  (a0), a0
  001896  202effcc             move.l   -$34(a6), d0
  00189A  5480                 addq.l   #$2, d0
  00189C  e588                 lsl.l    #$2, d0
  00189E  d1c0                 adda.l   d0, a0
  0018A0  2d680010ffdc         move.l   $10(a0), -$24(a6)
  0018A6  206effdc             movea.l  -$24(a6), a0
  0018AA  2050                 movea.l  (a0), a0
  0018AC  08a800050005         bclr.b   #$5, $5(a0)
  0018B2  42aeffc8             clr.l    -$38(a6)

loc_18B6:
  0018B6  202effc8             move.l   -$38(a6), d0
  0018BA  b0aeffd4             cmp.l    -$2c(a6), d0
  0018BE  6c00003a             bge.w    loc_18FA
  0018C2  206effc0             movea.l  -$40(a6), a0
  0018C6  202effc8             move.l   -$38(a6), d0
  0018CA  e588                 lsl.l    #$2, d0
  0018CC  d1c0                 adda.l   d0, a0
  0018CE  202effcc             move.l   -$34(a6), d0
  0018D2  b090                 cmp.l    (a0), d0
  0018D4  6600001e             bne.w    loc_18F4
  0018D8  206effdc             movea.l  -$24(a6), a0
  0018DC  2050                 movea.l  (a0), a0
  0018DE  08e800050005         bset.b   #$5, $5(a0)
  0018E4  206effc4             movea.l  -$3c(a6), a0
  0018E8  d1eeffc8             adda.l   -$38(a6), a0
  0018EC  10bcffff             move.b   #$ff, (a0)
  0018F0  4efa0008             jmp      loc_18FA(pc)

loc_18F4:
  0018F4  52aeffc8             addq.l   #$1, -$38(a6)
  0018F8  60bc                 bra.b    loc_18B6

loc_18FA:
  0018FA  52aeffcc             addq.l   #$1, -$34(a6)
  0018FE  6084                 bra.b    loc_1884

loc_1900:
  001900  206effe8             movea.l  -$18(a6), a0
  001904  a02a                 _HUnlock                                 ; trap $A02A
  001906  206efff0             movea.l  -$10(a6), a0
  00190A  a02a                 _HUnlock                                 ; trap $A02A
  00190C  206effe4             movea.l  -$1c(a6), a0
  001910  b1eefff0             cmpa.l   -$10(a6), a0
  001914  6700000a             beq.w    loc_1920
  001918  202efff0             move.l   -$10(a6), d0
  00191C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_1920:
  001920  486efff0             pea.l    -$10(a6)
  001924  201f                 move.l   (a7)+, d0
  001926  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  00192A  486effec             pea.l    -$14(a6)
  00192E  201f                 move.l   (a7)+, d0
  001930  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001934  202effe8             move.l   -$18(a6), d0
  001938  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00193C  202effd8             move.l   -$28(a6), d0
  001940  6000fcfc             bra.w    loc_163E

JT237:
  001944  4e56ffb6             link.w   a6, #$ffb6
  001948  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00194E  486efff0             pea.l    -$10(a6)
  001952  201f                 move.l   (a7)+, d0
  001954  4281                 clr.l    d1
  001956  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  00195A  2d40ffe0             move.l   d0, -$20(a6)
  00195E  206efff0             movea.l  -$10(a6), a0
  001962  2050                 movea.l  (a0), a0
  001964  0c280001000c         cmpi.b   #$1, $c(a0)
  00196A  67000008             beq.w    loc_1974
  00196E  700c                 moveq    #$c, d0

loc_1970:
  001970  4e5e                 unlk     a6
  001972  4e75                 rts

loc_1974:
  001974  206efff0             movea.l  -$10(a6), a0
  001978  2050                 movea.l  (a0), a0
  00197A  0c280001000d         cmpi.b   #$1, $d(a0)
  001980  63000006             bls.w    loc_1988
  001984  7011                 moveq    #$11, d0
  001986  60e8                 bra.b    loc_1970

loc_1988:
  001988  486effe8             pea.l    -$18(a6)
  00198C  201f                 move.l   (a7)+, d0
  00198E  4281                 clr.l    d1
  001990  7404                 moveq    #$4, d2
  001992  4283                 clr.l    d3
  001994  7801                 moveq    #$1, d4
  001996  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00199A  2d40ffe0             move.l   d0, -$20(a6)
  00199E  2e2effe0             move.l   -$20(a6), d7
  0019A2  67000008             beq.w    loc_19AC
  0019A6  202effe0             move.l   -$20(a6), d0
  0019AA  60c4                 bra.b    loc_1970

loc_19AC:
  0019AC  206efff0             movea.l  -$10(a6), a0
  0019B0  a029                 _HLock                                   ; trap $A029
  0019B2  206efff0             movea.l  -$10(a6), a0
  0019B6  2d50ffe4             move.l   (a0), -$1c(a6)
  0019BA  202efff0             move.l   -$10(a6), d0
  0019BE  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0019C2  2400                 move.l   d0, d2
  0019C4  206effe4             movea.l  -$1c(a6), a0
  0019C8  226effe4             movea.l  -$1c(a6), a1
  0019CC  1229000d             move.b   $d(a1), d1
  0019D0  e509                 lsl.b    #$2, d1
  0019D2  024100ff             andi.w   #$ff, d1
  0019D6  02810000ffff         andi.l   #$ffff, d1
  0019DC  d1c1                 adda.l   d1, a0
  0019DE  4280                 clr.l    d0
  0019E0  d1fc00000010         adda.l   #$10, a0
  0019E6  2208                 move.l   a0, d1
  0019E8  486effec             pea.l    -$14(a6)
  0019EC  261f                 move.l   (a7)+, d3
  0019EE  4284                 clr.l    d4
  0019F0  4285                 clr.l    d5
  0019F2  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  0019F6  2d40ffe0             move.l   d0, -$20(a6)
  0019FA  0cae0000000affe0     cmpi.l   #$a, -$20(a6)
  001A02  6600000a             bne.w    loc_1A0E
  001A06  422effde             clr.b    -$22(a6)
  001A0A  4efa002a             jmp      loc_1A36(pc)

loc_1A0E:
  001A0E  2e2effe0             move.l   -$20(a6), d7
  001A12  67000010             beq.w    loc_1A24
  001A16  206efff0             movea.l  -$10(a6), a0
  001A1A  a02a                 _HUnlock                                 ; trap $A02A
  001A1C  202effe0             move.l   -$20(a6), d0
  001A20  6000ff4e             bra.w    loc_1970

loc_1A24:
  001A24  1d7cffffffde         move.b   #$ff, -$22(a6)
  001A2A  206effec             movea.l  -$14(a6), a0
  001A2E  2050                 movea.l  (a0), a0
  001A30  08e800050004         bset.b   #$5, $4(a0)

loc_1A36:
  001A36  206effe8             movea.l  -$18(a6), a0
  001A3A  2050                 movea.l  (a0), a0
  001A3C  116effde0010         move.b   -$22(a6), $10(a0)
  001A42  206efff0             movea.l  -$10(a6), a0
  001A46  a02a                 _HUnlock                                 ; trap $A02A
  001A48  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001A4C  2d40ffe0             move.l   d0, -$20(a6)
  001A50  202effe8             move.l   -$18(a6), d0
  001A54  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001A58  2d40ffe0             move.l   d0, -$20(a6)
  001A5C  4280                 clr.l    d0
  001A5E  6000ff10             bra.w    loc_1970

JT241:
  001A62  4e56ffb6             link.w   a6, #$ffb6
  001A66  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001A6C  486efff0             pea.l    -$10(a6)
  001A70  201f                 move.l   (a7)+, d0
  001A72  4281                 clr.l    d1
  001A74  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001A78  2d40ffe0             move.l   d0, -$20(a6)
  001A7C  206efff0             movea.l  -$10(a6), a0
  001A80  2050                 movea.l  (a0), a0
  001A82  0c280001000c         cmpi.b   #$1, $c(a0)
  001A88  67000008             beq.w    loc_1A92
  001A8C  700c                 moveq    #$c, d0

loc_1A8E:
  001A8E  4e5e                 unlk     a6
  001A90  4e75                 rts

loc_1A92:
  001A92  206efff0             movea.l  -$10(a6), a0
  001A96  2050                 movea.l  (a0), a0
  001A98  0c280001000d         cmpi.b   #$1, $d(a0)
  001A9E  63000006             bls.w    loc_1AA6
  001AA2  7011                 moveq    #$11, d0
  001AA4  60e8                 bra.b    loc_1A8E

loc_1AA6:
  001AA6  486effe8             pea.l    -$18(a6)
  001AAA  201f                 move.l   (a7)+, d0
  001AAC  4281                 clr.l    d1
  001AAE  7404                 moveq    #$4, d2
  001AB0  4283                 clr.l    d3
  001AB2  7801                 moveq    #$1, d4
  001AB4  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001AB8  2d40ffe0             move.l   d0, -$20(a6)
  001ABC  2e2effe0             move.l   -$20(a6), d7
  001AC0  67000008             beq.w    loc_1ACA
  001AC4  202effe0             move.l   -$20(a6), d0
  001AC8  60c4                 bra.b    loc_1A8E

loc_1ACA:
  001ACA  206efff0             movea.l  -$10(a6), a0
  001ACE  a029                 _HLock                                   ; trap $A029
  001AD0  206efff0             movea.l  -$10(a6), a0
  001AD4  2d50ffe4             move.l   (a0), -$1c(a6)
  001AD8  202efff0             move.l   -$10(a6), d0
  001ADC  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001AE0  2400                 move.l   d0, d2
  001AE2  206effe4             movea.l  -$1c(a6), a0
  001AE6  226effe4             movea.l  -$1c(a6), a1
  001AEA  1229000d             move.b   $d(a1), d1
  001AEE  e509                 lsl.b    #$2, d1
  001AF0  024100ff             andi.w   #$ff, d1
  001AF4  02810000ffff         andi.l   #$ffff, d1
  001AFA  d1c1                 adda.l   d1, a0
  001AFC  4280                 clr.l    d0
  001AFE  d1fc00000010         adda.l   #$10, a0
  001B04  2208                 move.l   a0, d1
  001B06  486effec             pea.l    -$14(a6)
  001B0A  261f                 move.l   (a7)+, d3
  001B0C  4284                 clr.l    d4
  001B0E  4285                 clr.l    d5
  001B10  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  001B14  2d40ffe0             move.l   d0, -$20(a6)
  001B18  0cae0000000affe0     cmpi.l   #$a, -$20(a6)
  001B20  6600000a             bne.w    loc_1B2C
  001B24  422effde             clr.b    -$22(a6)
  001B28  4efa002a             jmp      loc_1B54(pc)

loc_1B2C:
  001B2C  2e2effe0             move.l   -$20(a6), d7
  001B30  67000010             beq.w    loc_1B42
  001B34  206efff0             movea.l  -$10(a6), a0
  001B38  a02a                 _HUnlock                                 ; trap $A02A
  001B3A  202effe0             move.l   -$20(a6), d0
  001B3E  6000ff4e             bra.w    loc_1A8E

loc_1B42:
  001B42  1d7cffffffde         move.b   #$ff, -$22(a6)
  001B48  206effec             movea.l  -$14(a6), a0
  001B4C  2050                 movea.l  (a0), a0
  001B4E  08e800040004         bset.b   #$4, $4(a0)

loc_1B54:
  001B54  206effe8             movea.l  -$18(a6), a0
  001B58  2050                 movea.l  (a0), a0
  001B5A  116effde0010         move.b   -$22(a6), $10(a0)
  001B60  206efff0             movea.l  -$10(a6), a0
  001B64  a02a                 _HUnlock                                 ; trap $A02A
  001B66  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001B6A  2d40ffe0             move.l   d0, -$20(a6)
  001B6E  202effe8             move.l   -$18(a6), d0
  001B72  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001B76  2d40ffe0             move.l   d0, -$20(a6)
  001B7A  4280                 clr.l    d0
  001B7C  6000ff10             bra.w    loc_1A8E

JT243:
  001B80  4e56ffb2             link.w   a6, #$ffb2
  001B84  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001B8A  486efff0             pea.l    -$10(a6)
  001B8E  201f                 move.l   (a7)+, d0
  001B90  4281                 clr.l    d1
  001B92  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001B96  2d40ffe0             move.l   d0, -$20(a6)
  001B9A  206efff0             movea.l  -$10(a6), a0
  001B9E  2050                 movea.l  (a0), a0
  001BA0  0c280001000c         cmpi.b   #$1, $c(a0)
  001BA6  67000008             beq.w    loc_1BB0
  001BAA  700c                 moveq    #$c, d0

loc_1BAC:
  001BAC  4e5e                 unlk     a6
  001BAE  4e75                 rts

loc_1BB0:
  001BB0  206efff0             movea.l  -$10(a6), a0
  001BB4  2050                 movea.l  (a0), a0
  001BB6  0c280001000d         cmpi.b   #$1, $d(a0)
  001BBC  63000006             bls.w    loc_1BC4
  001BC0  7011                 moveq    #$11, d0
  001BC2  60e8                 bra.b    loc_1BAC

loc_1BC4:
  001BC4  486effe8             pea.l    -$18(a6)
  001BC8  201f                 move.l   (a7)+, d0
  001BCA  4281                 clr.l    d1
  001BCC  7404                 moveq    #$4, d2
  001BCE  4283                 clr.l    d3
  001BD0  7801                 moveq    #$1, d4
  001BD2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001BD6  2d40ffe0             move.l   d0, -$20(a6)
  001BDA  2e2effe0             move.l   -$20(a6), d7
  001BDE  67000008             beq.w    loc_1BE8
  001BE2  202effe0             move.l   -$20(a6), d0
  001BE6  60c4                 bra.b    loc_1BAC

loc_1BE8:
  001BE8  206efff0             movea.l  -$10(a6), a0
  001BEC  a029                 _HLock                                   ; trap $A029
  001BEE  206efff0             movea.l  -$10(a6), a0
  001BF2  2d50ffe4             move.l   (a0), -$1c(a6)
  001BF6  202efff0             move.l   -$10(a6), d0
  001BFA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001BFE  2400                 move.l   d0, d2
  001C00  206effe4             movea.l  -$1c(a6), a0
  001C04  226effe4             movea.l  -$1c(a6), a1
  001C08  1229000d             move.b   $d(a1), d1
  001C0C  e509                 lsl.b    #$2, d1
  001C0E  024100ff             andi.w   #$ff, d1
  001C12  02810000ffff         andi.l   #$ffff, d1
  001C18  d1c1                 adda.l   d1, a0
  001C1A  4280                 clr.l    d0
  001C1C  d1fc00000010         adda.l   #$10, a0
  001C22  2208                 move.l   a0, d1
  001C24  486effec             pea.l    -$14(a6)
  001C28  261f                 move.l   (a7)+, d3
  001C2A  486effda             pea.l    -$26(a6)
  001C2E  281f                 move.l   (a7)+, d4
  001C30  4285                 clr.l    d5
  001C32  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  001C36  2d40ffe0             move.l   d0, -$20(a6)
  001C3A  0cae0000000affe0     cmpi.l   #$a, -$20(a6)
  001C42  6600000a             bne.w    loc_1C4E
  001C46  422effde             clr.b    -$22(a6)
  001C4A  4efa0082             jmp      loc_1CCE(pc)

loc_1C4E:
  001C4E  2e2effe0             move.l   -$20(a6), d7
  001C52  67000010             beq.w    loc_1C64
  001C56  206efff0             movea.l  -$10(a6), a0
  001C5A  a02a                 _HUnlock                                 ; trap $A02A
  001C5C  202effe0             move.l   -$20(a6), d0
  001C60  6000ff4a             bra.w    loc_1BAC

loc_1C64:
  001C64  206effec             movea.l  -$14(a6), a0
  001C68  2050                 movea.l  (a0), a0
  001C6A  082800030004         btst.b   #$3, $4(a0)
  001C70  6700000a             beq.w    loc_1C7C
  001C74  422effde             clr.b    -$22(a6)
  001C78  4efa0054             jmp      loc_1CCE(pc)

loc_1C7C:
  001C7C  206effec             movea.l  -$14(a6), a0
  001C80  2050                 movea.l  (a0), a0
  001C82  3e28000e             move.w   $e(a0), d7
  001C86  6700000a             beq.w    loc_1C92
  001C8A  422effde             clr.b    -$22(a6)
  001C8E  4efa003e             jmp      loc_1CCE(pc)

loc_1C92:
  001C92  202effda             move.l   -$26(a6), d0
  001C96  222effec             move.l   -$14(a6), d1
  001C9A  4282                 clr.l    d2
  001C9C  4ead028a             jsr      $28a(a5)                        ; -> CODE 5 JT77
  001CA0  2d40ffe0             move.l   d0, -$20(a6)
  001CA4  4a80                 tst.l    d0
  001CA6  6700000a             beq.w    loc_1CB2
  001CAA  422effde             clr.b    -$22(a6)
  001CAE  4efa001e             jmp      loc_1CCE(pc)

loc_1CB2:
  001CB2  202effec             move.l   -$14(a6), d0
  001CB6  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001CBA  2d40ffe0             move.l   d0, -$20(a6)
  001CBE  2e2effe0             move.l   -$20(a6), d7
  001CC2  6704                 beq.b    loc_1CC8
  001CC4  4280                 clr.l    d0
  001CC6  6002                 bra.b    loc_1CCA

loc_1CC8:
  001CC8  70ff                 moveq    #$ff, d0

loc_1CCA:
  001CCA  1d40ffde             move.b   d0, -$22(a6)

loc_1CCE:
  001CCE  206effe8             movea.l  -$18(a6), a0
  001CD2  2050                 movea.l  (a0), a0
  001CD4  116effde0010         move.b   -$22(a6), $10(a0)
  001CDA  206efff0             movea.l  -$10(a6), a0
  001CDE  a02a                 _HUnlock                                 ; trap $A02A
  001CE0  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001CE4  2d40ffe0             move.l   d0, -$20(a6)
  001CE8  202effe8             move.l   -$18(a6), d0
  001CEC  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001CF0  2d40ffe0             move.l   d0, -$20(a6)
  001CF4  202effe0             move.l   -$20(a6), d0
  001CF8  6000feb2             bra.w    loc_1BAC

JT238:
  001CFC  4e56ffb0             link.w   a6, #$ffb0
  001D00  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001D06  486efff0             pea.l    -$10(a6)
  001D0A  201f                 move.l   (a7)+, d0
  001D0C  4281                 clr.l    d1
  001D0E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001D12  2d40ffe4             move.l   d0, -$1c(a6)
  001D16  2e2effe4             move.l   -$1c(a6), d7
  001D1A  6700000a             beq.w    loc_1D26
  001D1E  202effe4             move.l   -$1c(a6), d0

loc_1D22:
  001D22  4e5e                 unlk     a6
  001D24  4e75                 rts

loc_1D26:
  001D26  206efff0             movea.l  -$10(a6), a0
  001D2A  2050                 movea.l  (a0), a0
  001D2C  0c280001000c         cmpi.b   #$1, $c(a0)
  001D32  67000006             beq.w    loc_1D3A
  001D36  700c                 moveq    #$c, d0
  001D38  60e8                 bra.b    loc_1D22

loc_1D3A:
  001D3A  206efff0             movea.l  -$10(a6), a0
  001D3E  2050                 movea.l  (a0), a0
  001D40  0c280001000d         cmpi.b   #$1, $d(a0)
  001D46  63000006             bls.w    loc_1D4E
  001D4A  7008                 moveq    #$8, d0
  001D4C  60d4                 bra.b    loc_1D22

loc_1D4E:
  001D4E  206efff0             movea.l  -$10(a6), a0
  001D52  a029                 _HLock                                   ; trap $A029
  001D54  202efff0             move.l   -$10(a6), d0
  001D58  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001D5C  2400                 move.l   d0, d2
  001D5E  206efff0             movea.l  -$10(a6), a0
  001D62  2050                 movea.l  (a0), a0
  001D64  226efff0             movea.l  -$10(a6), a1
  001D68  2251                 movea.l  (a1), a1
  001D6A  1229000d             move.b   $d(a1), d1
  001D6E  e509                 lsl.b    #$2, d1
  001D70  024100ff             andi.w   #$ff, d1
  001D74  02810000ffff         andi.l   #$ffff, d1
  001D7A  d1c1                 adda.l   d1, a0
  001D7C  4280                 clr.l    d0
  001D7E  d1fc00000010         adda.l   #$10, a0
  001D84  2208                 move.l   a0, d1
  001D86  486effe8             pea.l    -$18(a6)
  001D8A  261f                 move.l   (a7)+, d3
  001D8C  4284                 clr.l    d4
  001D8E  4285                 clr.l    d5
  001D90  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  001D94  2d40ffe4             move.l   d0, -$1c(a6)
  001D98  206efff0             movea.l  -$10(a6), a0
  001D9C  a02a                 _HUnlock                                 ; trap $A02A
  001D9E  0cae0000000affe4     cmpi.l   #$a, -$1c(a6)
  001DA6  66000054             bne.w    loc_1DFC

loc_1DAA:
  001DAA  486effec             pea.l    -$14(a6)
  001DAE  201f                 move.l   (a7)+, d0
  001DB0  4281                 clr.l    d1
  001DB2  7401                 moveq    #$1, d2
  001DB4  7602                 moveq    #$2, d3
  001DB6  4284                 clr.l    d4
  001DB8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001DBC  2d40ffe4             move.l   d0, -$1c(a6)
  001DC0  2e2effe4             move.l   -$1c(a6), d7
  001DC4  6700000a             beq.w    loc_1DD0
  001DC8  202effe4             move.l   -$1c(a6), d0
  001DCC  6000ff54             bra.w    loc_1D22

loc_1DD0:
  001DD0  206effec             movea.l  -$14(a6), a0
  001DD4  2050                 movea.l  (a0), a0
  001DD6  42a80014             clr.l    $14(a0)
  001DDA  206effec             movea.l  -$14(a6), a0
  001DDE  2050                 movea.l  (a0), a0
  001DE0  42a80010             clr.l    $10(a0)
  001DE4  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001DE8  202effec             move.l   -$14(a6), d0
  001DEC  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001DF0  2d40ffe4             move.l   d0, -$1c(a6)
  001DF4  202effe4             move.l   -$1c(a6), d0
  001DF8  6000ff28             bra.w    loc_1D22

loc_1DFC:
  001DFC  2e2effe4             move.l   -$1c(a6), d7
  001E00  6700000a             beq.w    loc_1E0C
  001E04  202effe4             move.l   -$1c(a6), d0
  001E08  6000ff18             bra.w    loc_1D22

loc_1E0C:
  001E0C  206effe8             movea.l  -$18(a6), a0
  001E10  2050                 movea.l  (a0), a0
  001E12  0c280008000c         cmpi.b   #$8, $c(a0)
  001E18  67000004             beq.w    loc_1E1E
  001E1C  608c                 bra.b    loc_1DAA

loc_1E1E:
  001E1E  206effe8             movea.l  -$18(a6), a0
  001E22  2050                 movea.l  (a0), a0
  001E24  082800050004         btst.b   #$5, $4(a0)
  001E2A  67000006             beq.w    loc_1E32
  001E2E  6000ff7a             bra.w    loc_1DAA

loc_1E32:
  001E32  206effe8             movea.l  -$18(a6), a0
  001E36  2050                 movea.l  (a0), a0
  001E38  082800010005         btst.b   #$1, $5(a0)
  001E3E  67000006             beq.w    loc_1E46
  001E42  6000ff66             bra.w    loc_1DAA

loc_1E46:
  001E46  206effe8             movea.l  -$18(a6), a0
  001E4A  2050                 movea.l  (a0), a0
  001E4C  3e28000e             move.w   $e(a0), d7
  001E50  67000006             beq.w    loc_1E58
  001E54  6000ff54             bra.w    loc_1DAA

loc_1E58:
  001E58  486effec             pea.l    -$14(a6)
  001E5C  201f                 move.l   (a7)+, d0
  001E5E  4281                 clr.l    d1
  001E60  7401                 moveq    #$1, d2
  001E62  7601                 moveq    #$1, d3
  001E64  4284                 clr.l    d4
  001E66  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001E6A  2d40ffe4             move.l   d0, -$1c(a6)
  001E6E  2e2effe4             move.l   -$1c(a6), d7
  001E72  6700000a             beq.w    loc_1E7E
  001E76  202effe4             move.l   -$1c(a6), d0
  001E7A  6000fea6             bra.w    loc_1D22

loc_1E7E:
  001E7E  41edf130             lea.l    -$ed0(a5), a0
  001E82  302df12e             move.w   -$ed2(a5), d0
  001E86  c1fc019a             muls.w   #$19a, d0
  001E8A  d1c0                 adda.l   d0, a0
  001E8C  2d6800acffdc         move.l   $ac(a0), -$24(a6)
  001E92  41edf130             lea.l    -$ed0(a5), a0
  001E96  302df12e             move.w   -$ed2(a5), d0
  001E9A  c1fc019a             muls.w   #$19a, d0
  001E9E  d1c0                 adda.l   d0, a0
  001EA0  2d6800d0ffd8         move.l   $d0(a0), -$28(a6)
  001EA6  41edf130             lea.l    -$ed0(a5), a0
  001EAA  302df12e             move.w   -$ed2(a5), d0
  001EAE  c1fc019a             muls.w   #$19a, d0
  001EB2  d1c0                 adda.l   d0, a0
  001EB4  217c0000000600ac     move.l   #$6, $ac(a0)
  001EBC  41edf130             lea.l    -$ed0(a5), a0
  001EC0  302df12e             move.w   -$ed2(a5), d0
  001EC4  c1fc019a             muls.w   #$19a, d0
  001EC8  d1c0                 adda.l   d0, a0
  001ECA  216effec00d0         move.l   -$14(a6), $d0(a0)
  001ED0  202effe8             move.l   -$18(a6), d0
  001ED4  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001ED8  2d40ffe4             move.l   d0, -$1c(a6)
  001EDC  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  001EE0  2d40ffe4             move.l   d0, -$1c(a6)
  001EE4  486effe8             pea.l    -$18(a6)
  001EE8  201f                 move.l   (a7)+, d0
  001EEA  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001EEE  2d40ffe4             move.l   d0, -$1c(a6)
  001EF2  41edf130             lea.l    -$ed0(a5), a0
  001EF6  302df12e             move.w   -$ed2(a5), d0
  001EFA  c1fc019a             muls.w   #$19a, d0
  001EFE  d1c0                 adda.l   d0, a0
  001F00  216effdc00ac         move.l   -$24(a6), $ac(a0)
  001F06  41edf130             lea.l    -$ed0(a5), a0
  001F0A  302df12e             move.w   -$ed2(a5), d0
  001F0E  c1fc019a             muls.w   #$19a, d0
  001F12  d1c0                 adda.l   d0, a0
  001F14  216effd800d0         move.l   -$28(a6), $d0(a0)
  001F1A  206effec             movea.l  -$14(a6), a0
  001F1E  a025                 _GetHandleSize                           ; trap $A025
  001F20  206effec             movea.l  -$14(a6), a0
  001F24  2050                 movea.l  (a0), a0
  001F26  2080                 move.l   d0, (a0)
  001F28  206effec             movea.l  -$14(a6), a0
  001F2C  a025                 _GetHandleSize                           ; trap $A025
  001F2E  048000000014         subi.l   #$14, d0
  001F34  206effec             movea.l  -$14(a6), a0
  001F38  2050                 movea.l  (a0), a0
  001F3A  21400010             move.l   d0, $10(a0)
  001F3E  202effec             move.l   -$14(a6), d0
  001F42  4ead057a             jsr      $57a(a5)                        ; -> CODE 16 JT171
  001F46  2d40ffe4             move.l   d0, -$1c(a6)
  001F4A  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  001F4E  202effec             move.l   -$14(a6), d0
  001F52  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001F56  2d40ffe4             move.l   d0, -$1c(a6)
  001F5A  202effe4             move.l   -$1c(a6), d0
  001F5E  6000fdc2             bra.w    loc_1D22

JT226:
  001F62  4e56ffac             link.w   a6, #$ffac
  001F66  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001F6C  486efff0             pea.l    -$10(a6)
  001F70  201f                 move.l   (a7)+, d0
  001F72  4281                 clr.l    d1
  001F74  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  001F78  2d40ffe4             move.l   d0, -$1c(a6)
  001F7C  2e2effe4             move.l   -$1c(a6), d7
  001F80  6700000a             beq.w    loc_1F8C
  001F84  202effe4             move.l   -$1c(a6), d0

loc_1F88:
  001F88  4e5e                 unlk     a6
  001F8A  4e75                 rts

loc_1F8C:
  001F8C  206efff0             movea.l  -$10(a6), a0
  001F90  2050                 movea.l  (a0), a0
  001F92  0c280001000c         cmpi.b   #$1, $c(a0)
  001F98  67000006             beq.w    loc_1FA0
  001F9C  700c                 moveq    #$c, d0
  001F9E  60e8                 bra.b    loc_1F88

loc_1FA0:
  001FA0  206efff0             movea.l  -$10(a6), a0
  001FA4  2050                 movea.l  (a0), a0
  001FA6  0c280001000d         cmpi.b   #$1, $d(a0)
  001FAC  63000006             bls.w    loc_1FB4
  001FB0  7008                 moveq    #$8, d0
  001FB2  60d4                 bra.b    loc_1F88

loc_1FB4:
  001FB4  206efff0             movea.l  -$10(a6), a0
  001FB8  a029                 _HLock                                   ; trap $A029
  001FBA  202efff0             move.l   -$10(a6), d0
  001FBE  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001FC2  2400                 move.l   d0, d2
  001FC4  206efff0             movea.l  -$10(a6), a0
  001FC8  2050                 movea.l  (a0), a0
  001FCA  226efff0             movea.l  -$10(a6), a1
  001FCE  2251                 movea.l  (a1), a1
  001FD0  1229000d             move.b   $d(a1), d1
  001FD4  e509                 lsl.b    #$2, d1
  001FD6  024100ff             andi.w   #$ff, d1
  001FDA  02810000ffff         andi.l   #$ffff, d1
  001FE0  d1c1                 adda.l   d1, a0
  001FE2  4280                 clr.l    d0
  001FE4  d1fc00000010         adda.l   #$10, a0
  001FEA  2208                 move.l   a0, d1
  001FEC  486effe8             pea.l    -$18(a6)
  001FF0  261f                 move.l   (a7)+, d3
  001FF2  4284                 clr.l    d4
  001FF4  4285                 clr.l    d5
  001FF6  4ead022a             jsr      $22a(a5)                        ; -> CODE 5 JT65
  001FFA  2d40ffe4             move.l   d0, -$1c(a6)
  001FFE  206efff0             movea.l  -$10(a6), a0
  002002  a02a                 _HUnlock                                 ; trap $A02A
  002004  0cae0000000affe4     cmpi.l   #$a, -$1c(a6)
  00200C  6600004a             bne.w    loc_2058

loc_2010:
  002010  486effec             pea.l    -$14(a6)
  002014  201f                 move.l   (a7)+, d0
  002016  4281                 clr.l    d1
  002018  7401                 moveq    #$1, d2
  00201A  7601                 moveq    #$1, d3
  00201C  4284                 clr.l    d4
  00201E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  002022  2d40ffe4             move.l   d0, -$1c(a6)
  002026  2e2effe4             move.l   -$1c(a6), d7
  00202A  6700000a             beq.w    loc_2036
  00202E  202effe4             move.l   -$1c(a6), d0
  002032  6000ff54             bra.w    loc_1F88

loc_2036:
  002036  206effec             movea.l  -$14(a6), a0
  00203A  2050                 movea.l  (a0), a0
  00203C  42a80010             clr.l    $10(a0)
  002040  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  002044  202effec             move.l   -$14(a6), d0
  002048  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00204C  2d40ffe4             move.l   d0, -$1c(a6)
  002050  202effe4             move.l   -$1c(a6), d0
  002054  6000ff32             bra.w    loc_1F88

loc_2058:
  002058  2e2effe4             move.l   -$1c(a6), d7
  00205C  6700000a             beq.w    loc_2068
  002060  202effe4             move.l   -$1c(a6), d0
  002064  6000ff22             bra.w    loc_1F88

loc_2068:
  002068  206effe8             movea.l  -$18(a6), a0
  00206C  2050                 movea.l  (a0), a0
  00206E  0c280008000c         cmpi.b   #$8, $c(a0)
  002074  67000004             beq.w    loc_207A
  002078  6096                 bra.b    loc_2010

loc_207A:
  00207A  206effe8             movea.l  -$18(a6), a0
  00207E  2050                 movea.l  (a0), a0
  002080  082800050004         btst.b   #$5, $4(a0)
  002086  67000004             beq.w    loc_208C
  00208A  6084                 bra.b    loc_2010

loc_208C:
  00208C  206effe8             movea.l  -$18(a6), a0
  002090  2050                 movea.l  (a0), a0
  002092  082800010005         btst.b   #$1, $5(a0)
  002098  67000006             beq.w    loc_20A0
  00209C  6000ff72             bra.w    loc_2010

loc_20A0:
  0020A0  206effe8             movea.l  -$18(a6), a0
  0020A4  2050                 movea.l  (a0), a0
  0020A6  3e28000e             move.w   $e(a0), d7
  0020AA  67000006             beq.w    loc_20B2
  0020AE  6000ff60             bra.w    loc_2010

loc_20B2:
  0020B2  486effec             pea.l    -$14(a6)
  0020B6  201f                 move.l   (a7)+, d0
  0020B8  4281                 clr.l    d1
  0020BA  7401                 moveq    #$1, d2
  0020BC  7601                 moveq    #$1, d3
  0020BE  4284                 clr.l    d4
  0020C0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0020C4  2d40ffe4             move.l   d0, -$1c(a6)
  0020C8  2e2effe4             move.l   -$1c(a6), d7
  0020CC  6700000a             beq.w    loc_20D8
  0020D0  202effe4             move.l   -$1c(a6), d0
  0020D4  6000feb2             bra.w    loc_1F88

loc_20D8:
  0020D8  41edf130             lea.l    -$ed0(a5), a0
  0020DC  302df12e             move.w   -$ed2(a5), d0
  0020E0  c1fc019a             muls.w   #$19a, d0
  0020E4  d1c0                 adda.l   d0, a0
  0020E6  2d6800acffdc         move.l   $ac(a0), -$24(a6)
  0020EC  41edf130             lea.l    -$ed0(a5), a0
  0020F0  302df12e             move.w   -$ed2(a5), d0
  0020F4  c1fc019a             muls.w   #$19a, d0
  0020F8  d1c0                 adda.l   d0, a0
  0020FA  2d6800d0ffd4         move.l   $d0(a0), -$2c(a6)
  002100  2d6dedd6ffd8         move.l   -$122a(a5), -$28(a6)
  002106  41edf130             lea.l    -$ed0(a5), a0
  00210A  302df12e             move.w   -$ed2(a5), d0
  00210E  c1fc019a             muls.w   #$19a, d0
  002112  d1c0                 adda.l   d0, a0
  002114  217c0000000600ac     move.l   #$6, $ac(a0)
  00211C  41edf130             lea.l    -$ed0(a5), a0
  002120  302df12e             move.w   -$ed2(a5), d0
  002124  c1fc019a             muls.w   #$19a, d0
  002128  d1c0                 adda.l   d0, a0
  00212A  216effec00d0         move.l   -$14(a6), $d0(a0)
  002130  2b7c00000001edd6     move.l   #$1, -$122a(a5)
  002138  202effe8             move.l   -$18(a6), d0
  00213C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  002140  2d40ffe4             move.l   d0, -$1c(a6)
  002144  4ead0a6a             jsr      $a6a(a5)                        ; -> CODE 45 JT329
  002148  2d40ffe4             move.l   d0, -$1c(a6)
  00214C  486effe8             pea.l    -$18(a6)
  002150  201f                 move.l   (a7)+, d0
  002152  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  002156  2d40ffe4             move.l   d0, -$1c(a6)
  00215A  41edf130             lea.l    -$ed0(a5), a0
  00215E  302df12e             move.w   -$ed2(a5), d0
  002162  c1fc019a             muls.w   #$19a, d0
  002166  d1c0                 adda.l   d0, a0
  002168  216effdc00ac         move.l   -$24(a6), $ac(a0)
  00216E  41edf130             lea.l    -$ed0(a5), a0
  002172  302df12e             move.w   -$ed2(a5), d0
  002176  c1fc019a             muls.w   #$19a, d0
  00217A  d1c0                 adda.l   d0, a0
  00217C  216effd400d0         move.l   -$2c(a6), $d0(a0)
  002182  2b6effd8edd6         move.l   -$28(a6), -$122a(a5)
  002188  206effec             movea.l  -$14(a6), a0
  00218C  a025                 _GetHandleSize                           ; trap $A025
  00218E  206effec             movea.l  -$14(a6), a0
  002192  2050                 movea.l  (a0), a0
  002194  2080                 move.l   d0, (a0)
  002196  206effec             movea.l  -$14(a6), a0
  00219A  a025                 _GetHandleSize                           ; trap $A025
  00219C  048000000014         subi.l   #$14, d0
  0021A2  206effec             movea.l  -$14(a6), a0
  0021A6  2050                 movea.l  (a0), a0
  0021A8  21400010             move.l   d0, $10(a0)
  0021AC  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0021B0  202effec             move.l   -$14(a6), d0
  0021B4  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0021B8  2d40ffe4             move.l   d0, -$1c(a6)
  0021BC  202effe4             move.l   -$1c(a6), d0
  0021C0  6000fdc6             bra.w    loc_1F88

JT245:
  0021C4  4e56ffa0             link.w   a6, #$ffa0
  0021C8  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0021CE  486efff0             pea.l    -$10(a6)
  0021D2  201f                 move.l   (a7)+, d0
  0021D4  4281                 clr.l    d1
  0021D6  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0021DA  2d40ffdc             move.l   d0, -$24(a6)
  0021DE  2e2effdc             move.l   -$24(a6), d7
  0021E2  6700000a             beq.w    loc_21EE
  0021E6  202effdc             move.l   -$24(a6), d0

loc_21EA:
  0021EA  4e5e                 unlk     a6
  0021EC  4e75                 rts

loc_21EE:
  0021EE  2d6efff0ffec         move.l   -$10(a6), -$14(a6)
  0021F4  486efff0             pea.l    -$10(a6)
  0021F8  201f                 move.l   (a7)+, d0
  0021FA  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0021FE  2d40ffdc             move.l   d0, -$24(a6)
  002202  2e2effdc             move.l   -$24(a6), d7
  002206  67000008             beq.w    loc_2210
  00220A  202effdc             move.l   -$24(a6), d0
  00220E  60da                 bra.b    loc_21EA

loc_2210:
  002210  202efff0             move.l   -$10(a6), d0
  002214  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  002218  2d40ffd8             move.l   d0, -$28(a6)
  00221C  2e2effd8             move.l   -$28(a6), d7
  002220  6600000e             bne.w    loc_2230
  002224  2d7c00000009ffdc     move.l   #$9, -$24(a6)
  00222C  4efa01ee             jmp      loc_241C(pc)

loc_2230:
  002230  206efff0             movea.l  -$10(a6), a0
  002234  a029                 _HLock                                   ; trap $A029
  002236  206efff0             movea.l  -$10(a6), a0
  00223A  2050                 movea.l  (a0), a0
  00223C  226efff0             movea.l  -$10(a6), a1
  002240  2251                 movea.l  (a1), a1
  002242  1029000d             move.b   $d(a1), d0
  002246  e508                 lsl.b    #$2, d0
  002248  024000ff             andi.w   #$ff, d0
  00224C  02800000ffff         andi.l   #$ffff, d0
  002252  d1c0                 adda.l   d0, a0
  002254  d1fc00000010         adda.l   #$10, a0
  00225A  2d48ffe0             move.l   a0, -$20(a6)
  00225E  2d6effd8ffd4         move.l   -$28(a6), -$2c(a6)

loc_2264:
  002264  53aeffd4             subq.l   #$1, -$2c(a6)
  002268  202effd4             move.l   -$2c(a6), d0
  00226C  5280                 addq.l   #$1, d0
  00226E  4a80                 tst.l    d0
  002270  67000046             beq.w    loc_22B8
  002274  58aeffe0             addq.l   #$4, -$20(a6)
  002278  206effe0             movea.l  -$20(a6), a0
  00227C  2d68fffcffdc         move.l   -$4(a0), -$24(a6)
  002282  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)
  00228A  6d0a                 blt.b    loc_2296
  00228C  0cae00000003ffdc     cmpi.l   #$3, -$24(a6)
  002294  6f06                 ble.b    loc_229C

loc_2296:
  002296  103c0001             move.b   #$1, d0
  00229A  6002                 bra.b    loc_229E

loc_229C:
  00229C  4200                 clr.b    d0

loc_229E:
  00229E  4a00                 tst.b    d0
  0022A0  67000014             beq.w    loc_22B6
  0022A4  2d7c0000000cffdc     move.l   #$c, -$24(a6)
  0022AC  206efff0             movea.l  -$10(a6), a0
  0022B0  a02a                 _HUnlock                                 ; trap $A02A
  0022B2  4efa0168             jmp      loc_241C(pc)

loc_22B6:
  0022B6  60ac                 bra.b    loc_2264

loc_22B8:
  0022B8  206efff0             movea.l  -$10(a6), a0
  0022BC  a02a                 _HUnlock                                 ; trap $A02A
  0022BE  486effe8             pea.l    -$18(a6)
  0022C2  201f                 move.l   (a7)+, d0
  0022C4  4281                 clr.l    d1
  0022C6  7401                 moveq    #$1, d2
  0022C8  7601                 moveq    #$1, d3
  0022CA  4284                 clr.l    d4
  0022CC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0022D0  2d40ffdc             move.l   d0, -$24(a6)
  0022D4  2e2effdc             move.l   -$24(a6), d7
  0022D8  67000006             beq.w    loc_22E0
  0022DC  4efa013e             jmp      loc_241C(pc)

loc_22E0:
  0022E0  206effe8             movea.l  -$18(a6), a0
  0022E4  2050                 movea.l  (a0), a0
  0022E6  42a80010             clr.l    $10(a0)
  0022EA  41edf130             lea.l    -$ed0(a5), a0
  0022EE  302df12e             move.w   -$ed2(a5), d0
  0022F2  c1fc019a             muls.w   #$19a, d0
  0022F6  d1c0                 adda.l   d0, a0
  0022F8  2050                 movea.l  (a0), a0
  0022FA  2050                 movea.l  (a0), a0
  0022FC  2d680018ffd0         move.l   $18(a0), -$30(a6)
  002302  206effd0             movea.l  -$30(a6), a0
  002306  a029                 _HLock                                   ; trap $A029
  002308  202effd0             move.l   -$30(a6), d0
  00230C  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  002310  2d40ffd4             move.l   d0, -$2c(a6)
  002314  242effd4             move.l   -$2c(a6), d2
  002318  5382                 subq.l   #$1, d2
  00231A  206effd0             movea.l  -$30(a6), a0
  00231E  2010                 move.l   (a0), d0
  002320  486effcc             pea.l    -$34(a6)
  002324  221f                 move.l   (a7)+, d1
  002326  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70

loc_232A:
  00232A  53aeffd4             subq.l   #$1, -$2c(a6)
  00232E  202effd4             move.l   -$2c(a6), d0
  002332  5280                 addq.l   #$1, d0
  002334  4a80                 tst.l    d0
  002336  67000056             beq.w    loc_238E
  00233A  206effcc             movea.l  -$34(a6), a0
  00233E  2d50ffe4             move.l   (a0), -$1c(a6)
  002342  206effe4             movea.l  -$1c(a6), a0
  002346  2050                 movea.l  (a0), a0
  002348  082800060004         btst.b   #$6, $4(a0)
  00234E  67000034             beq.w    loc_2384
  002352  206effe4             movea.l  -$1c(a6), a0
  002356  2050                 movea.l  (a0), a0
  002358  2d680014ffc8         move.l   $14(a0), -$38(a6)
  00235E  202effe8             move.l   -$18(a6), d0
  002362  222effc8             move.l   -$38(a6), d1
  002366  242efff0             move.l   -$10(a6), d2
  00236A  4eba00cc             jsr      sub_2438(pc)
  00236E  2d40ffdc             move.l   d0, -$24(a6)
  002372  2e2effdc             move.l   -$24(a6), d7
  002376  6700000c             beq.w    loc_2384
  00237A  206effd0             movea.l  -$30(a6), a0
  00237E  a02a                 _HUnlock                                 ; trap $A02A
  002380  4efa009a             jmp      loc_241C(pc)

loc_2384:
  002384  04ae0000000cffcc     subi.l   #$c, -$34(a6)
  00238C  609c                 bra.b    loc_232A

loc_238E:
  00238E  206effd0             movea.l  -$30(a6), a0
  002392  a02a                 _HUnlock                                 ; trap $A02A
  002394  41edf130             lea.l    -$ed0(a5), a0
  002398  322df12e             move.w   -$ed2(a5), d1
  00239C  c3fc019a             muls.w   #$19a, d1
  0023A0  d1c1                 adda.l   d1, a0
  0023A2  2050                 movea.l  (a0), a0
  0023A4  2050                 movea.l  (a0), a0
  0023A6  202effe8             move.l   -$18(a6), d0
  0023AA  22280014             move.l   $14(a0), d1
  0023AE  242efff0             move.l   -$10(a6), d2
  0023B2  4eba0084             jsr      sub_2438(pc)
  0023B6  2d40ffdc             move.l   d0, -$24(a6)
  0023BA  2e2effdc             move.l   -$24(a6), d7
  0023BE  67000006             beq.w    loc_23C6
  0023C2  4efa0058             jmp      loc_241C(pc)

loc_23C6:
  0023C6  206effe8             movea.l  -$18(a6), a0
  0023CA  2050                 movea.l  (a0), a0
  0023CC  2e280010             move.l   $10(a0), d7
  0023D0  67000022             beq.w    loc_23F4
  0023D4  206effe8             movea.l  -$18(a6), a0
  0023D8  2050                 movea.l  (a0), a0
  0023DA  53a80010             subq.l   #$1, $10(a0)
  0023DE  206effe8             movea.l  -$18(a6), a0
  0023E2  2050                 movea.l  (a0), a0
  0023E4  5390                 subq.l   #$1, (a0)
  0023E6  2d50ffd4             move.l   (a0), -$2c(a6)
  0023EA  206effe8             movea.l  -$18(a6), a0
  0023EE  202effd4             move.l   -$2c(a6), d0
  0023F2  a024                 _SetHandleSize                           ; trap $A024

loc_23F4:
  0023F4  202effe8             move.l   -$18(a6), d0
  0023F8  4ead057a             jsr      $57a(a5)                        ; -> CODE 16 JT171
  0023FC  2d40ffdc             move.l   d0, -$24(a6)
  002400  2e2effdc             move.l   -$24(a6), d7
  002404  67000006             beq.w    loc_240C
  002408  4efa0012             jmp      loc_241C(pc)

loc_240C:
  00240C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  002410  202effe8             move.l   -$18(a6), d0
  002414  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  002418  2d40ffdc             move.l   d0, -$24(a6)

loc_241C:
  00241C  206efff0             movea.l  -$10(a6), a0
  002420  b1eeffec             cmpa.l   -$14(a6), a0
  002424  6700000a             beq.w    loc_2430
  002428  202efff0             move.l   -$10(a6), d0
  00242C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_2430:
  002430  202effdc             move.l   -$24(a6), d0
  002434  6000fdb4             bra.w    loc_21EA

sub_2438:
  002438  4e56ffa0             link.w   a6, #$ffa0
  00243C  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  002442  206efff4             movea.l  -$c(a6), a0
  002446  a029                 _HLock                                   ; trap $A029
  002448  206efff4             movea.l  -$c(a6), a0
  00244C  2050                 movea.l  (a0), a0
  00244E  226efff4             movea.l  -$c(a6), a1
  002452  2251                 movea.l  (a1), a1
  002454  1029000d             move.b   $d(a1), d0
  002458  e508                 lsl.b    #$2, d0
  00245A  024000ff             andi.w   #$ff, d0
  00245E  02800000ffff         andi.l   #$ffff, d0
  002464  d1c0                 adda.l   d0, a0
  002466  d1fc00000010         adda.l   #$10, a0
  00246C  2d48ffe8             move.l   a0, -$18(a6)
  002470  202efff4             move.l   -$c(a6), d0
  002474  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  002478  2d40ffdc             move.l   d0, -$24(a6)
  00247C  206efff0             movea.l  -$10(a6), a0
  002480  a029                 _HLock                                   ; trap $A029
  002482  206efff0             movea.l  -$10(a6), a0
  002486  2050                 movea.l  (a0), a0
  002488  226efff0             movea.l  -$10(a6), a1
  00248C  2251                 movea.l  (a1), a1
  00248E  1029000d             move.b   $d(a1), d0
  002492  e508                 lsl.b    #$2, d0
  002494  024000ff             andi.w   #$ff, d0
  002498  02800000ffff         andi.l   #$ffff, d0
  00249E  d1c0                 adda.l   d0, a0
  0024A0  d1fc00000010         adda.l   #$10, a0
  0024A6  2d48ffe4             move.l   a0, -$1c(a6)
  0024AA  202efff0             move.l   -$10(a6), d0
  0024AE  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0024B2  2d40ffd0             move.l   d0, -$30(a6)

loc_24B6:
  0024B6  53aeffd0             subq.l   #$1, -$30(a6)
  0024BA  202effd0             move.l   -$30(a6), d0
  0024BE  5280                 addq.l   #$1, d0
  0024C0  4a80                 tst.l    d0
  0024C2  67000168             beq.w    loc_262C
  0024C6  50aeffe4             addq.l   #$8, -$1c(a6)
  0024CA  206effe4             movea.l  -$1c(a6), a0
  0024CE  2d68fff8ffc8         move.l   -$8(a0), -$38(a6)
  0024D4  206effc8             movea.l  -$38(a6), a0
  0024D8  2050                 movea.l  (a0), a0
  0024DA  082800040004         btst.b   #$4, $4(a0)
  0024E0  67000004             beq.w    loc_24E6
  0024E4  60d0                 bra.b    loc_24B6

loc_24E6:
  0024E6  206effc8             movea.l  -$38(a6), a0
  0024EA  2050                 movea.l  (a0), a0
  0024EC  082800010005         btst.b   #$1, $5(a0)
  0024F2  67000004             beq.w    loc_24F8
  0024F6  60be                 bra.b    loc_24B6

loc_24F8:
  0024F8  206effc8             movea.l  -$38(a6), a0
  0024FC  2050                 movea.l  (a0), a0
  0024FE  1028000c             move.b   $c(a0), d0
  002502  4efa0056             jmp      loc_255A(pc)

loc_2506:
  002506  2d7c00000003ffd8     move.l   #$3, -$28(a6)
  00250E  4efa0066             jmp      loc_2576(pc)

loc_2512:
  002512  206effc8             movea.l  -$38(a6), a0
  002516  2050                 movea.l  (a0), a0
  002518  3e28000e             move.w   $e(a0), d7
  00251C  6614                 bne.b    loc_2532
  00251E  206effc8             movea.l  -$38(a6), a0
  002522  2050                 movea.l  (a0), a0
  002524  082800030004         btst.b   #$3, $4(a0)
  00252A  6706                 beq.b    loc_2532
  00252C  103c0001             move.b   #$1, d0
  002530  6002                 bra.b    loc_2534

loc_2532:
  002532  4200                 clr.b    d0

loc_2534:
  002534  4a00                 tst.b    d0
  002536  6700000e             beq.w    loc_2546
  00253A  2d7c00000001ffd8     move.l   #$1, -$28(a6)
  002542  4efa0032             jmp      loc_2576(pc)

loc_2546:
  002546  2d7c00000002ffd8     move.l   #$2, -$28(a6)
  00254E  4efa0026             jmp      loc_2576(pc)

loc_2552:
  002552  42aeffd8             clr.l    -$28(a6)
  002556  4efa001e             jmp      loc_2576(pc)

loc_255A:
  00255A  024000ff             andi.w   #$ff, d0
  00255E  0640ffff             addi.w   #$ffff, d0
  002562  67e2                 beq.b    loc_2546
  002564  5340                 subq.w   #$1, d0
  002566  67aa                 beq.b    loc_2512
  002568  5340                 subq.w   #$1, d0
  00256A  67da                 beq.b    loc_2546
  00256C  5340                 subq.w   #$1, d0
  00256E  67d6                 beq.b    loc_2546
  002570  5940                 subq.w   #$4, d0
  002572  6792                 beq.b    loc_2506
  002574  60dc                 bra.b    loc_2552

loc_2576:
  002576  42aeffd4             clr.l    -$2c(a6)

loc_257A:
  00257A  202effd4             move.l   -$2c(a6), d0
  00257E  b0aeffdc             cmp.l    -$24(a6), d0
  002582  6c00002a             bge.w    loc_25AE
  002586  206effe8             movea.l  -$18(a6), a0
  00258A  202effd4             move.l   -$2c(a6), d0
  00258E  e588                 lsl.l    #$2, d0
  002590  d1c0                 adda.l   d0, a0
  002592  202effd8             move.l   -$28(a6), d0
  002596  b090                 cmp.l    (a0), d0
  002598  6600000e             bne.w    loc_25A8
  00259C  2d7c00000063ffd8     move.l   #$63, -$28(a6)
  0025A4  4efa0008             jmp      loc_25AE(pc)

loc_25A8:
  0025A8  52aeffd4             addq.l   #$1, -$2c(a6)
  0025AC  60cc                 bra.b    loc_257A

loc_25AE:
  0025AE  0cae00000063ffd8     cmpi.l   #$63, -$28(a6)
  0025B6  67000006             beq.w    loc_25BE
  0025BA  6000fefa             bra.w    loc_24B6

loc_25BE:
  0025BE  206effc8             movea.l  -$38(a6), a0
  0025C2  2050                 movea.l  (a0), a0
  0025C4  2d680008ffcc         move.l   $8(a0), -$34(a6)
  0025CA  2e2effcc             move.l   -$34(a6), d7
  0025CE  66000006             bne.w    loc_25D6
  0025D2  6000fee2             bra.w    loc_24B6

loc_25D6:
  0025D6  206effcc             movea.l  -$34(a6), a0
  0025DA  a029                 _HLock                                   ; trap $A029
  0025DC  206effcc             movea.l  -$34(a6), a0
  0025E0  a025                 _GetHandleSize                           ; trap $A025
  0025E2  2400                 move.l   d0, d2
  0025E4  206effcc             movea.l  -$34(a6), a0
  0025E8  202effec             move.l   -$14(a6), d0
  0025EC  2210                 move.l   (a0), d1
  0025EE  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0025F2  2d40ffe0             move.l   d0, -$20(a6)
  0025F6  206effcc             movea.l  -$34(a6), a0
  0025FA  a02a                 _HUnlock                                 ; trap $A02A
  0025FC  2e2effe0             move.l   -$20(a6), d7
  002600  67000006             beq.w    loc_2608
  002604  4efa0026             jmp      loc_262C(pc)

loc_2608:
  002608  202effec             move.l   -$14(a6), d0
  00260C  41fa0074             lea.l    $2682(pc), a0
  002610  2208                 move.l   a0, d1
  002612  7401                 moveq    #$1, d2
  002614  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  002618  2d40ffe0             move.l   d0, -$20(a6)
  00261C  2e2effe0             move.l   -$20(a6), d7
  002620  67000006             beq.w    loc_2628
  002624  4efa0006             jmp      loc_262C(pc)

loc_2628:
  002628  6000fe8c             bra.w    loc_24B6

loc_262C:
  00262C  206efff4             movea.l  -$c(a6), a0
  002630  a02a                 _HUnlock                                 ; trap $A02A
  002632  206efff0             movea.l  -$10(a6), a0
  002636  a02a                 _HUnlock                                 ; trap $A02A
  002638  4280                 clr.l    d0
  00263A  4e5e                 unlk     a6
  00263C  4e75                 rts

JT236:
  00263E  4e56ffcc             link.w   a6, #$ffcc
  002642  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002648  7011                 moveq    #$11, d0
  00264A  4e5e                 unlk     a6
  00264C  4e75                 rts

JT233:
  00264E  4e56ffcc             link.w   a6, #$ffcc
  002652  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002658  7011                 moveq    #$11, d0
  00265A  4e5e                 unlk     a6
  00265C  4e75                 rts

JT240:
  00265E  4e56ffcc             link.w   a6, #$ffcc
  002662  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002668  7011                 moveq    #$11, d0
  00266A  4e5e                 unlk     a6
  00266C  4e75                 rts

JT239:
  00266E  4e56ffcc             link.w   a6, #$ffcc
  002672  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002678  7011                 moveq    #$11, d0
  00267A  4e5e                 unlk     a6
  00267C  4e75                 rts
  00267E  3b00                 move.w   d0, -(a5)
  002680  00000d00             ori.b    #$0, d0
  002684  4004                 negx.b   d4
  002686  f000                 dc.w     $f000
  002688  00000000             ori.b    #$0, d0
  00268C  0000                 ori.b    #$aa, d0
