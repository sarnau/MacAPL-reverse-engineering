; CODE 45  (5748 bytes; first jump-table entry at A5+$0A58, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


sub_0000:
  000000  4e56ffc4             link.w   a6, #$ffc4
  000004  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  00000A  2e2efff0             move.l   -$10(a6), d7
  00000E  6516                 bcs.b    loc_0026
  000010  302efff6             move.w   -$a(a6), d0
  000014  02800000ffff         andi.l   #$ffff, d0
  00001A  b0aefff0             cmp.l    -$10(a6), d0
  00001E  6306                 bls.b    loc_0026
  000020  103c0001             move.b   #$1, d0
  000024  6002                 bra.b    loc_0028

loc_0026:
  000026  4200                 clr.b    d0

loc_0028:
  000028  4a00                 tst.b    d0
  00002A  67000038             beq.w    loc_0064
  00002E  0cae0000000afff0     cmpi.l   #$a, -$10(a6)
  000036  640c                 bcc.b    loc_0044
  000038  202efff0             move.l   -$10(a6), d0
  00003C  068000000030         addi.l   #$30, d0
  000042  6010                 bra.b    loc_0054

loc_0044:
  000044  202efff0             move.l   -$10(a6), d0
  000048  04800000000a         subi.l   #$a, d0
  00004E  068000000041         addi.l   #$41, d0

loc_0054:
  000054  206effec             movea.l  -$14(a6), a0
  000058  1080                 move.b   d0, (a0)
  00005A  206effec             movea.l  -$14(a6), a0
  00005E  5288                 addq.l   #$1, a0

loc_0060:
  000060  4e5e                 unlk     a6
  000062  4e75                 rts

loc_0064:
  000064  342efff6             move.w   -$a(a6), d2
  000068  48c2                 ext.l    d2
  00006A  322efff6             move.w   -$a(a6), d1
  00006E  02810000ffff         andi.l   #$ffff, d1
  000074  202efff0             move.l   -$10(a6), d0
  000078  c141                 exg.l    d0, d1
  00007A  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  00007E  2001                 move.l   d1, d0
  000080  2200                 move.l   d0, d1
  000082  202effec             move.l   -$14(a6), d0
  000086  4ebaff78             jsr      sub_0000(pc)
  00008A  2d48ffec             move.l   a0, -$14(a6)
  00008E  342efff6             move.w   -$a(a6), d2
  000092  48c2                 ext.l    d2
  000094  322efff6             move.w   -$a(a6), d1
  000098  02810000ffff         andi.l   #$ffff, d1
  00009E  202efff0             move.l   -$10(a6), d0
  0000A2  c141                 exg.l    d0, d1
  0000A4  4ead016a             jsr      $16a(a5)                        ; -> CODE 1 LDIVU (JT44)
  0000A8  2200                 move.l   d0, d1
  0000AA  202effec             move.l   -$14(a6), d0
  0000AE  4ebaff50             jsr      sub_0000(pc)
  0000B2  60ac                 bra.b    loc_0060

sub_00B4:
  0000B4  2f02                 move.l   d2, -(a7)
  0000B6  2f00                 move.l   d0, -(a7)
  0000B8  2f01                 move.l   d1, -(a7)
  0000BA  3f3c000b             move.w   #$b, -(a7)
  0000BE  a9eb                 _Pack4                                   ; trap $A9EB  FOB2D.ext
  0000C0  4e75                 rts

sub_00C2:
  0000C2  2240                 movea.l  d0, a1
  0000C4  2041                 movea.l  d1, a0
  0000C6  02427fff             andi.w   #$7fff, d2

loc_00CA:
  0000CA  5342                 subq.w   #$1, d2
  0000CC  6d00000a             blt.w    loc_00D8
  0000D0  12d0                 move.b   (a0), (a1)+
  0000D2  67f6                 beq.b    loc_00CA
  0000D4  5248                 addq.w   #$1, a0
  0000D6  60f2                 bra.b    loc_00CA

loc_00D8:
  0000D8  2040                 movea.l  d0, a0
  0000DA  4e75                 rts

sub_00DC:
  0000DC  4e56ff84             link.w   a6, #$ff84
  0000E0  48ee607fffdc         movem.l  d0-d6/a5-a6, -$24(a6)
  0000E6  2d6effdcffd0         move.l   -$24(a6), -$30(a6)
  0000EC  206effdc             movea.l  -$24(a6), a0
  0000F0  2d50ffd4             move.l   (a0), -$2c(a6)
  0000F4  1e2effe7             move.b   -$19(a6), d7
  0000F8  67000014             beq.w    loc_010E
  0000FC  422effac             clr.b    -$54(a6)
  000100  302effee             move.w   -$12(a6), d0
  000104  5240                 addq.w   #$1, d0
  000106  3d40ffae             move.w   d0, -$52(a6)
  00010A  4efa000e             jmp      loc_011A(pc)

loc_010E:
  00010E  1d7c0001ffac         move.b   #$1, -$54(a6)
  000114  3d6effeeffae         move.w   -$12(a6), -$52(a6)

loc_011A:
  00011A  202effe0             move.l   -$20(a6), d0
  00011E  486effb0             pea.l    -$50(a6)
  000122  221f                 move.l   (a7)+, d1
  000124  486effac             pea.l    -$54(a6)
  000128  241f                 move.l   (a7)+, d2
  00012A  4ebaff88             jsr      sub_00B4(pc)
  00012E  422effce             clr.b    -$32(a6)
  000132  302effb0             move.w   -$50(a6), d0
  000136  0240ff00             andi.w   #$ff00, d0
  00013A  4a40                 tst.w    d0
  00013C  6700000c             beq.w    loc_014A
  000140  1d7c002dffce         move.b   #$2d, -$32(a6)
  000146  4efa0022             jmp      loc_016A(pc)

loc_014A:
  00014A  3e2efff2             move.w   -$e(a6), d7
  00014E  6700000c             beq.w    loc_015C
  000152  1d7c002bffce         move.b   #$2b, -$32(a6)
  000158  4efa0010             jmp      loc_016A(pc)

loc_015C:
  00015C  3e2efff6             move.w   -$a(a6), d7
  000160  67000008             beq.w    loc_016A
  000164  1d7c0020ffce         move.b   #$20, -$32(a6)

loc_016A:
  00016A  102effb5             move.b   -$4b(a6), d0
  00016E  4efa02f6             jmp      loc_0466(pc)

loc_0172:
  000172  52aeffd4             addq.l   #$1, -$2c(a6)
  000176  206effd4             movea.l  -$2c(a6), a0
  00017A  117c003fffff         move.b   #$3f, -$1(a0)
  000180  4efa0318             jmp      loc_049A(pc)

loc_0184:
  000184  202effd4             move.l   -$2c(a6), d0
  000188  41fa14aa             lea.l    $1634(pc), a0
  00018C  2208                 move.l   a0, d1
  00018E  7404                 moveq    #$4, d2
  000190  4ebaff30             jsr      sub_00C2(pc)
  000194  58aeffd4             addq.l   #$4, -$2c(a6)
  000198  206effe0             movea.l  -$20(a6), a0
  00019C  12280003             move.b   $3(a0), d1
  0001A0  0281000000ff         andi.l   #$ff, d1
  0001A6  202effd4             move.l   -$2c(a6), d0
  0001AA  740a                 moveq    #$a, d2
  0001AC  4ebafe52             jsr      sub_0000(pc)
  0001B0  2d48ffd4             move.l   a0, -$2c(a6)
  0001B4  52aeffd4             addq.l   #$1, -$2c(a6)
  0001B8  206effd4             movea.l  -$2c(a6), a0
  0001BC  117c0029ffff         move.b   #$29, -$1(a0)
  0001C2  4efa02d6             jmp      loc_049A(pc)

loc_01C6:
  0001C6  202effd4             move.l   -$2c(a6), d0
  0001CA  41fa146d             lea.l    $1639(pc), a0
  0001CE  2208                 move.l   a0, d1
  0001D0  7403                 moveq    #$3, d2
  0001D2  4ebafeee             jsr      sub_00C2(pc)
  0001D6  56aeffd4             addq.l   #$3, -$2c(a6)
  0001DA  4efa02be             jmp      loc_049A(pc)

loc_01DE:
  0001DE  426effb2             clr.w    -$4e(a6)
  0001E2  1d7c0001ffb4         move.b   #$1, -$4c(a6)

loc_01E8:
  0001E8  42aeffd8             clr.l    -$28(a6)
  0001EC  1e2effe7             move.b   -$19(a6), d7
  0001F0  67000090             beq.w    loc_0282
  0001F4  102effb4             move.b   -$4c(a6), d0
  0001F8  4880                 ext.w    d0
  0001FA  3d40ffc8             move.w   d0, -$38(a6)
  0001FE  302effc8             move.w   -$38(a6), d0
  000202  5340                 subq.w   #$1, d0
  000204  d16effb2             add.w    d0, -$4e(a6)
  000208  1e2effeb             move.b   -$15(a6), d7
  00020C  6700005c             beq.w    loc_026A
  000210  302effb2             move.w   -$4e(a6), d0
  000214  b06effee             cmp.w    -$12(a6), d0
  000218  6e0e                 bgt.b    loc_0228
  00021A  0c6efffdffb2         cmpi.w   #$fffd, -$4e(a6)
  000220  6d06                 blt.b    loc_0228
  000222  103c0001             move.b   #$1, d0
  000226  6002                 bra.b    loc_022A

loc_0228:
  000228  4200                 clr.b    d0

loc_022A:
  00022A  4a00                 tst.b    d0
  00022C  6700003c             beq.w    loc_026A
  000230  302e000a             move.w   $a(a6), d0
  000234  48c0                 ext.l    d0
  000236  2f00                 move.l   d0, -(a7)
  000238  3c2efff6             move.w   -$a(a6), d6
  00023C  48c6                 ext.l    d6
  00023E  3a2efff2             move.w   -$e(a6), d5
  000242  48c5                 ext.l    d5
  000244  382effee             move.w   -$12(a6), d4
  000248  986effb2             sub.w    -$4e(a6), d4
  00024C  48c4                 ext.l    d4
  00024E  162effeb             move.b   -$15(a6), d3
  000252  4883                 ext.w    d3
  000254  48c3                 ext.l    d3
  000256  202effd0             move.l   -$30(a6), d0
  00025A  222effe0             move.l   -$20(a6), d1
  00025E  4282                 clr.l    d2
  000260  4ebafe7a             jsr      sub_00DC(pc)
  000264  584f                 addq.w   #$4, a7

loc_0266:
  000266  4e5e                 unlk     a6
  000268  4e75                 rts

loc_026A:
  00026A  52aeffd4             addq.l   #$1, -$2c(a6)
  00026E  206effd4             movea.l  -$2c(a6), a0
  000272  116effb5ffff         move.b   -$4b(a6), -$1(a0)
  000278  3d7c0001ffcc         move.w   #$1, -$34(a6)
  00027E  4efa0064             jmp      loc_02E4(pc)

loc_0282:
  000282  302effb2             move.w   -$4e(a6), d0
  000286  4440                 neg.w    d0
  000288  3d40ffc8             move.w   d0, -$38(a6)
  00028C  122effb4             move.b   -$4c(a6), d1
  000290  4881                 ext.w    d1
  000292  b240                 cmp.w    d0, d1
  000294  6e00004a             bgt.w    loc_02E0
  000298  52aeffd4             addq.l   #$1, -$2c(a6)
  00029C  206effd4             movea.l  -$2c(a6), a0
  0002A0  117c0030ffff         move.b   #$30, -$1(a0)
  0002A6  52aeffd4             addq.l   #$1, -$2c(a6)
  0002AA  206effd4             movea.l  -$2c(a6), a0
  0002AE  117c002effff         move.b   #$2e, -$1(a0)
  0002B4  2d6effd4ffd8         move.l   -$2c(a6), -$28(a6)

loc_02BA:
  0002BA  102effb4             move.b   -$4c(a6), d0
  0002BE  4880                 ext.w    d0
  0002C0  b06effc8             cmp.w    -$38(a6), d0
  0002C4  6c000016             bge.w    loc_02DC
  0002C8  52aeffd4             addq.l   #$1, -$2c(a6)
  0002CC  206effd4             movea.l  -$2c(a6), a0
  0002D0  117c0030ffff         move.b   #$30, -$1(a0)
  0002D6  536effc8             subq.w   #$1, -$38(a6)
  0002DA  60de                 bra.b    loc_02BA

loc_02DC:
  0002DC  526effc8             addq.w   #$1, -$38(a6)

loc_02E0:
  0002E0  426effcc             clr.w    -$34(a6)

loc_02E4:
  0002E4  102effb4             move.b   -$4c(a6), d0
  0002E8  4880                 ext.w    d0
  0002EA  3d40ffca             move.w   d0, -$36(a6)

loc_02EE:
  0002EE  302effca             move.w   -$36(a6), d0
  0002F2  b06effc8             cmp.w    -$38(a6), d0
  0002F6  66000016             bne.w    loc_030E
  0002FA  52aeffd4             addq.l   #$1, -$2c(a6)
  0002FE  206effd4             movea.l  -$2c(a6), a0
  000302  117c002effff         move.b   #$2e, -$1(a0)
  000308  2d6effd4ffd8         move.l   -$2c(a6), -$28(a6)

loc_030E:
  00030E  102effb4             move.b   -$4c(a6), d0
  000312  4880                 ext.w    d0
  000314  b06effcc             cmp.w    -$34(a6), d0
  000318  6e000006             bgt.w    loc_0320
  00031C  4efa0020             jmp      loc_033E(pc)

loc_0320:
  000320  41eeffb5             lea.l    -$4b(a6), a0
  000324  d0eeffcc             adda.w   -$34(a6), a0
  000328  52aeffd4             addq.l   #$1, -$2c(a6)
  00032C  226effd4             movea.l  -$2c(a6), a1
  000330  1350ffff             move.b   (a0), -$1(a1)
  000334  526effcc             addq.w   #$1, -$34(a6)
  000338  536effca             subq.w   #$1, -$36(a6)
  00033C  60b0                 bra.b    loc_02EE

loc_033E:
  00033E  2e2effd8             move.l   -$28(a6), d7
  000342  66000016             bne.w    loc_035A
  000346  52aeffd4             addq.l   #$1, -$2c(a6)
  00034A  206effd4             movea.l  -$2c(a6), a0
  00034E  117c002effff         move.b   #$2e, -$1(a0)
  000354  2d6effd4ffd8         move.l   -$2c(a6), -$28(a6)

loc_035A:
  00035A  1e2effeb             move.b   -$15(a6), d7
  00035E  670c                 beq.b    loc_036C
  000360  3e2e000a             move.w   $a(a6), d7
  000364  6606                 bne.b    loc_036C
  000366  103c0001             move.b   #$1, d0
  00036A  6002                 bra.b    loc_036E

loc_036C:
  00036C  4200                 clr.b    d0

loc_036E:
  00036E  4a00                 tst.b    d0
  000370  6700002c             beq.w    loc_039E

loc_0374:
  000374  206effd4             movea.l  -$2c(a6), a0
  000378  0c280030ffff         cmpi.b   #$30, -$1(a0)
  00037E  66000008             bne.w    loc_0388
  000382  53aeffd4             subq.l   #$1, -$2c(a6)
  000386  60ec                 bra.b    loc_0374

loc_0388:
  000388  206effd4             movea.l  -$2c(a6), a0
  00038C  0c28002effff         cmpi.b   #$2e, -$1(a0)
  000392  66000006             bne.w    loc_039A
  000396  53aeffd4             subq.l   #$1, -$2c(a6)

loc_039A:
  00039A  4efa0052             jmp      loc_03EE(pc)

loc_039E:
  00039E  3e2effee             move.w   -$12(a6), d7
  0003A2  66000012             bne.w    loc_03B6
  0003A6  3e2e000a             move.w   $a(a6), d7
  0003AA  66000006             bne.w    loc_03B2
  0003AE  53aeffd8             subq.l   #$1, -$28(a6)

loc_03B2:
  0003B2  4efa0026             jmp      loc_03DA(pc)

loc_03B6:
  0003B6  202effd4             move.l   -$2c(a6), d0
  0003BA  90aeffd8             sub.l    -$28(a6), d0
  0003BE  322effee             move.w   -$12(a6), d1
  0003C2  48c1                 ext.l    d1
  0003C4  b280                 cmp.l    d0, d1
  0003C6  6f000012             ble.w    loc_03DA
  0003CA  52aeffd4             addq.l   #$1, -$2c(a6)
  0003CE  206effd4             movea.l  -$2c(a6), a0
  0003D2  117c0030ffff         move.b   #$30, -$1(a0)
  0003D8  60dc                 bra.b    loc_03B6

loc_03DA:
  0003DA  2e2effd8             move.l   -$28(a6), d7
  0003DE  6700000e             beq.w    loc_03EE
  0003E2  206effd8             movea.l  -$28(a6), a0
  0003E6  d0eeffee             adda.w   -$12(a6), a0
  0003EA  2d48ffd4             move.l   a0, -$2c(a6)

loc_03EE:
  0003EE  1e2effe7             move.b   -$19(a6), d7
  0003F2  6700006e             beq.w    loc_0462
  0003F6  52aeffd4             addq.l   #$1, -$2c(a6)
  0003FA  206effd4             movea.l  -$2c(a6), a0
  0003FE  116effe7ffff         move.b   -$19(a6), -$1(a0)
  000404  3e2effb2             move.w   -$4e(a6), d7
  000408  6d000014             blt.w    loc_041E
  00040C  52aeffd4             addq.l   #$1, -$2c(a6)
  000410  206effd4             movea.l  -$2c(a6), a0
  000414  117c002bffff         move.b   #$2b, -$1(a0)
  00041A  4efa001a             jmp      loc_0436(pc)

loc_041E:
  00041E  52aeffd4             addq.l   #$1, -$2c(a6)
  000422  206effd4             movea.l  -$2c(a6), a0
  000426  117c002dffff         move.b   #$2d, -$1(a0)
  00042C  302effb2             move.w   -$4e(a6), d0
  000430  4440                 neg.w    d0
  000432  3d40ffb2             move.w   d0, -$4e(a6)

loc_0436:
  000436  0c6e0009ffb2         cmpi.w   #$9, -$4e(a6)
  00043C  6e000010             bgt.w    loc_044E
  000440  52aeffd4             addq.l   #$1, -$2c(a6)
  000444  206effd4             movea.l  -$2c(a6), a0
  000448  117c0030ffff         move.b   #$30, -$1(a0)

loc_044E:
  00044E  322effb2             move.w   -$4e(a6), d1
  000452  48c1                 ext.l    d1
  000454  202effd4             move.l   -$2c(a6), d0
  000458  740a                 moveq    #$a, d2
  00045A  4ebafba4             jsr      sub_0000(pc)
  00045E  2d48ffd4             move.l   a0, -$2c(a6)

loc_0462:
  000462  4efa0036             jmp      loc_049A(pc)

loc_0466:
  000466  0c000030             cmpi.b   #$30, d0
  00046A  6700fd72             beq.w    loc_01DE
  00046E  0c00003f             cmpi.b   #$3f, d0
  000472  6700fcfe             beq.w    loc_0172
  000476  0c000049             cmpi.b   #$49, d0
  00047A  6700fd4a             beq.w    loc_01C6
  00047E  0c00004e             cmpi.b   #$4e, d0
  000482  6700fd00             beq.w    loc_0184
  000486  0c000069             cmpi.b   #$69, d0
  00048A  6700fd3a             beq.w    loc_01C6
  00048E  0c00006e             cmpi.b   #$6e, d0
  000492  6700fcf0             beq.w    loc_0184
  000496  6000fd50             bra.w    loc_01E8

loc_049A:
  00049A  206effdc             movea.l  -$24(a6), a0
  00049E  20aeffd4             move.l   -$2c(a6), (a0)
  0004A2  102effce             move.b   -$32(a6), d0
  0004A6  6000fdbe             bra.w    loc_0266

JT329:
  0004AA  4e56ff24             link.w   a6, #$ff24
  0004AE  2d4efffc             move.l   a6, -$4(a6)
  0004B2  2f0c                 move.l   a4, -(a7)
  0004B4  486efff4             pea.l    -$c(a6)
  0004B8  201f                 move.l   (a7)+, d0
  0004BA  4281                 clr.l    d1
  0004BC  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0004C0  285f                 movea.l  (a7)+, a4
  0004C2  2d40ffe8             move.l   d0, -$18(a6)
  0004C6  2e2effe8             move.l   -$18(a6), d7
  0004CA  6700000a             beq.w    loc_04D6
  0004CE  202effe8             move.l   -$18(a6), d0

loc_04D2:
  0004D2  4e5e                 unlk     a6
  0004D4  4e75                 rts

loc_04D6:
  0004D6  3b7cffffeda4         move.w   #$ffff, -$125c(a5)
  0004DC  2f0c                 move.l   a4, -(a7)
  0004DE  206efff4             movea.l  -$c(a6), a0
  0004E2  a029                 _HLock                                   ; trap $A029
  0004E4  285f                 movea.l  (a7)+, a4
  0004E6  206efff4             movea.l  -$c(a6), a0
  0004EA  2d50ffec             move.l   (a0), -$14(a6)
  0004EE  206effec             movea.l  -$14(a6), a0
  0004F2  1028000c             move.b   $c(a0), d0
  0004F6  0280000000ff         andi.l   #$ff, d0
  0004FC  2d40ffe4             move.l   d0, -$1c(a6)
  000500  206effec             movea.l  -$14(a6), a0
  000504  1028000d             move.b   $d(a0), d0
  000508  0280000000ff         andi.l   #$ff, d0
  00050E  2d40ffe0             move.l   d0, -$20(a6)
  000512  2e2effe0             move.l   -$20(a6), d7
  000516  66000016             bne.w    loc_052E
  00051A  2d7c00000001ff68     move.l   #$1, -$98(a6)
  000522  2d7c00000001ff6c     move.l   #$1, -$94(a6)
  00052A  4efa0042             jmp      loc_056E(pc)

loc_052E:
  00052E  206effec             movea.l  -$14(a6), a0
  000532  202effe0             move.l   -$20(a6), d0
  000536  5380                 subq.l   #$1, d0
  000538  e588                 lsl.l    #$2, d0
  00053A  d1c0                 adda.l   d0, a0
  00053C  2d680010ff6c         move.l   $10(a0), -$94(a6)
  000542  0cae00000001ffe0     cmpi.l   #$1, -$20(a6)
  00054A  6600000e             bne.w    loc_055A
  00054E  2d7c00000001ff68     move.l   #$1, -$98(a6)
  000556  4efa0016             jmp      loc_056E(pc)

loc_055A:
  00055A  206effec             movea.l  -$14(a6), a0
  00055E  202effe0             move.l   -$20(a6), d0
  000562  5580                 subq.l   #$2, d0
  000564  e588                 lsl.l    #$2, d0
  000566  d1c0                 adda.l   d0, a0
  000568  2d680010ff68         move.l   $10(a0), -$98(a6)

loc_056E:
  00056E  41edfba2             lea.l    -$45e(a5), a0
  000572  d1eeffe4             adda.l   -$1c(a6), a0
  000576  1010                 move.b   (a0), d0
  000578  4880                 ext.w    d0
  00057A  48c0                 ext.l    d0
  00057C  2d40ffd4             move.l   d0, -$2c(a6)
  000580  2f0c                 move.l   a4, -(a7)
  000582  202efff4             move.l   -$c(a6), d0
  000586  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00058A  285f                 movea.l  (a7)+, a4
  00058C  2d40ffd0             move.l   d0, -$30(a6)
  000590  286effec             movea.l  -$14(a6), a4
  000594  206effec             movea.l  -$14(a6), a0
  000598  1028000d             move.b   $d(a0), d0
  00059C  e508                 lsl.b    #$2, d0
  00059E  024000ff             andi.w   #$ff, d0
  0005A2  02800000ffff         andi.l   #$ffff, d0
  0005A8  d9c0                 adda.l   d0, a4
  0005AA  204c                 movea.l  a4, a0
  0005AC  d1fc00000010         adda.l   #$10, a0
  0005B2  2848                 movea.l  a0, a4
  0005B4  202effe4             move.l   -$1c(a6), d0
  0005B8  4efa0c9c             jmp      loc_1256(pc)
  0005BC  2e2effd0             move.l   -$30(a6), d7
  0005C0  66000006             bne.w    loc_05C8
  0005C4  4efa0cc6             jmp      loc_128C(pc)

loc_05C8:
  0005C8  42aeff54             clr.l    -$ac(a6)
  0005CC  42aeff60             clr.l    -$a0(a6)

loc_05D0:
  0005D0  2d6eff6cff64         move.l   -$94(a6), -$9c(a6)

loc_05D6:
  0005D6  53aeff64             subq.l   #$1, -$9c(a6)
  0005DA  202eff64             move.l   -$9c(a6), d0
  0005DE  5280                 addq.l   #$1, d0
  0005E0  4a80                 tst.l    d0
  0005E2  6700005c             beq.w    loc_0640
  0005E6  2f0c                 move.l   a4, -(a7)
  0005E8  52aeff54             addq.l   #$1, -$ac(a6)
  0005EC  222eff54             move.l   -$ac(a6), d1
  0005F0  5381                 subq.l   #$1, d1
  0005F2  202eff20             move.l   -$e0(a6), d0
  0005F6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0005FA  4a80                 tst.l    d0
  0005FC  6706                 beq.b    loc_0604
  0005FE  41fa103d             lea.l    $163d(pc), a0
  000602  6004                 bra.b    loc_0608

loc_0604:
  000604  41fa103a             lea.l    $1640(pc), a0

loc_0608:
  000608  2008                 move.l   a0, d0
  00060A  7202                 moveq    #$2, d1
  00060C  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000610  285f                 movea.l  (a7)+, a4
  000612  2f0c                 move.l   a4, -(a7)
  000614  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000618  285f                 movea.l  (a7)+, a4
  00061A  2d40ffe8             move.l   d0, -$18(a6)
  00061E  1e2dedc0             move.b   -$1240(a5), d7
  000622  6700000e             beq.w    loc_0632
  000626  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  00062E  4efa0c5c             jmp      loc_128C(pc)

loc_0632:
  000632  2e2effe8             move.l   -$18(a6), d7
  000636  67000006             beq.w    loc_063E
  00063A  4efa0c50             jmp      loc_128C(pc)

loc_063E:
  00063E  6096                 bra.b    loc_05D6

loc_0640:
  000640  202eff6c             move.l   -$94(a6), d0
  000644  91aeffd0             sub.l    d0, -$30(a6)
  000648  2e2effd0             move.l   -$30(a6), d7
  00064C  6e000006             bgt.w    loc_0654
  000650  4efa0036             jmp      loc_0688(pc)

loc_0654:
  000654  2f0c                 move.l   a4, -(a7)
  000656  700d                 moveq    #$d, d0
  000658  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00065C  285f                 movea.l  (a7)+, a4
  00065E  2d40ffe8             move.l   d0, -$18(a6)
  000662  52aeff60             addq.l   #$1, -$a0(a6)
  000666  202eff60             move.l   -$a0(a6), d0
  00066A  b0aeff68             cmp.l    -$98(a6), d0
  00066E  65000014             bcs.w    loc_0684
  000672  42aeff60             clr.l    -$a0(a6)
  000676  2f0c                 move.l   a4, -(a7)
  000678  700d                 moveq    #$d, d0
  00067A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00067E  285f                 movea.l  (a7)+, a4
  000680  2d40ffe8             move.l   d0, -$18(a6)

loc_0684:
  000684  6000ff4a             bra.w    loc_05D0

loc_0688:
  000688  4efa0c02             jmp      loc_128C(pc)

loc_068C:
  00068C  53aeffd0             subq.l   #$1, -$30(a6)
  000690  202effd0             move.l   -$30(a6), d0
  000694  5280                 addq.l   #$1, d0
  000696  4a80                 tst.l    d0
  000698  67000096             beq.w    loc_0730
  00069C  2d54fff0             move.l   (a4), -$10(a6)
  0006A0  202effd4             move.l   -$2c(a6), d0
  0006A4  d9c0                 adda.l   d0, a4
  0006A6  2e2efff0             move.l   -$10(a6), d7
  0006AA  67000054             beq.w    loc_0700
  0006AE  2f0c                 move.l   a4, -(a7)
  0006B0  202efff0             move.l   -$10(a6), d0
  0006B4  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0006B8  285f                 movea.l  (a7)+, a4
  0006BA  2d40ffe8             move.l   d0, -$18(a6)
  0006BE  2e2effe8             move.l   -$18(a6), d7
  0006C2  67000006             beq.w    loc_06CA
  0006C6  4efa0bc4             jmp      loc_128C(pc)

loc_06CA:
  0006CA  2f0c                 move.l   a4, -(a7)
  0006CC  4ebafddc             jsr      JT329(pc)
  0006D0  285f                 movea.l  (a7)+, a4
  0006D2  2d40ffe8             move.l   d0, -$18(a6)
  0006D6  2e2effe8             move.l   -$18(a6), d7
  0006DA  67000006             beq.w    loc_06E2
  0006DE  4efa0bac             jmp      loc_128C(pc)

loc_06E2:
  0006E2  2f0c                 move.l   a4, -(a7)
  0006E4  486efff0             pea.l    -$10(a6)
  0006E8  201f                 move.l   (a7)+, d0
  0006EA  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  0006EE  285f                 movea.l  (a7)+, a4
  0006F0  2d40ffe8             move.l   d0, -$18(a6)
  0006F4  2e2effe8             move.l   -$18(a6), d7
  0006F8  67000006             beq.w    loc_0700
  0006FC  4efa0b8e             jmp      loc_128C(pc)

loc_0700:
  000700  2f0c                 move.l   a4, -(a7)
  000702  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000706  285f                 movea.l  (a7)+, a4
  000708  2d40ffe8             move.l   d0, -$18(a6)
  00070C  1e2dedc0             move.b   -$1240(a5), d7
  000710  6700000e             beq.w    loc_0720
  000714  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  00071C  4efa0b6e             jmp      loc_128C(pc)

loc_0720:
  000720  2e2effe8             move.l   -$18(a6), d7
  000724  67000006             beq.w    loc_072C
  000728  4efa0b62             jmp      loc_128C(pc)

loc_072C:
  00072C  6000ff5e             bra.w    loc_068C

loc_0730:
  000730  4efa0b5a             jmp      loc_128C(pc)
  000734  2e2effd0             move.l   -$30(a6), d7
  000738  66000006             bne.w    loc_0740
  00073C  4efa0b4e             jmp      loc_128C(pc)

loc_0740:
  000740  42aeff60             clr.l    -$a0(a6)

loc_0744:
  000744  2f0c                 move.l   a4, -(a7)
  000746  222effd0             move.l   -$30(a6), d1
  00074A  b2aeff6c             cmp.l    -$94(a6), d1
  00074E  6406                 bcc.b    loc_0756
  000750  202effd0             move.l   -$30(a6), d0
  000754  6004                 bra.b    loc_075A

loc_0756:
  000756  202eff6c             move.l   -$94(a6), d0

loc_075A:
  00075A  2200                 move.l   d0, d1
  00075C  202eff20             move.l   -$e0(a6), d0
  000760  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000764  285f                 movea.l  (a7)+, a4
  000766  2d40ffe8             move.l   d0, -$18(a6)
  00076A  202eff6c             move.l   -$94(a6), d0
  00076E  91aeffd0             sub.l    d0, -$30(a6)
  000772  2e2effd0             move.l   -$30(a6), d7
  000776  6e000006             bgt.w    loc_077E
  00077A  4efa0068             jmp      loc_07E4(pc)

loc_077E:
  00077E  202eff6c             move.l   -$94(a6), d0
  000782  d9c0                 adda.l   d0, a4
  000784  2f0c                 move.l   a4, -(a7)
  000786  700d                 moveq    #$d, d0
  000788  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00078C  285f                 movea.l  (a7)+, a4
  00078E  2d40ffe8             move.l   d0, -$18(a6)
  000792  52aeff60             addq.l   #$1, -$a0(a6)
  000796  202eff60             move.l   -$a0(a6), d0
  00079A  b0aeff68             cmp.l    -$98(a6), d0
  00079E  65000014             bcs.w    loc_07B4
  0007A2  42aeff60             clr.l    -$a0(a6)
  0007A6  2f0c                 move.l   a4, -(a7)
  0007A8  700d                 moveq    #$d, d0
  0007AA  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0007AE  285f                 movea.l  (a7)+, a4
  0007B0  2d40ffe8             move.l   d0, -$18(a6)

loc_07B4:
  0007B4  2f0c                 move.l   a4, -(a7)
  0007B6  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  0007BA  285f                 movea.l  (a7)+, a4
  0007BC  2d40ffe8             move.l   d0, -$18(a6)
  0007C0  2e2effe8             move.l   -$18(a6), d7
  0007C4  67000006             beq.w    loc_07CC
  0007C8  4efa0ac2             jmp      loc_128C(pc)

loc_07CC:
  0007CC  1e2dedc0             move.b   -$1240(a5), d7
  0007D0  6700000e             beq.w    loc_07E0
  0007D4  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  0007DC  4efa0aae             jmp      loc_128C(pc)

loc_07E0:
  0007E0  6000ff62             bra.w    loc_0744

loc_07E4:
  0007E4  4efa0aa6             jmp      loc_128C(pc)
  0007E8  2e2effd0             move.l   -$30(a6), d7
  0007EC  66000006             bne.w    loc_07F4
  0007F0  4efa0a9a             jmp      loc_128C(pc)

loc_07F4:
  0007F4  2f0c                 move.l   a4, -(a7)
  0007F6  202eff20             move.l   -$e0(a6), d0
  0007FA  222effd0             move.l   -$30(a6), d1
  0007FE  4282                 clr.l    d2
  000800  4eba0ace             jsr      JT328(pc)
  000804  285f                 movea.l  (a7)+, a4
  000806  4efa0a84             jmp      loc_128C(pc)
  00080A  2e2effd0             move.l   -$30(a6), d7
  00080E  66000006             bne.w    loc_0816
  000812  4efa0a78             jmp      loc_128C(pc)

loc_0816:
  000816  2d7c00000001ff5c     move.l   #$1, -$a4(a6)
  00081E  0cae00000001ffe0     cmpi.l   #$1, -$20(a6)
  000826  6f000070             ble.w    loc_0898
  00082A  42aeff60             clr.l    -$a0(a6)

loc_082E:
  00082E  202eff60             move.l   -$a0(a6), d0
  000832  b0aeffd0             cmp.l    -$30(a6), d0
  000836  6c000060             bge.w    loc_0898
  00083A  2d54ff54             move.l   (a4), -$ac(a6)
  00083E  2e2eff54             move.l   -$ac(a6), d7
  000842  6c00000c             bge.w    loc_0850
  000846  202eff54             move.l   -$ac(a6), d0
  00084A  4480                 neg.l    d0
  00084C  2d40ff54             move.l   d0, -$ac(a6)

loc_0850:
  000850  588c                 addq.l   #$4, a4
  000852  2d7c00000001ff64     move.l   #$1, -$9c(a6)
  00085A  2e2eff54             move.l   -$ac(a6), d7
  00085E  6c000006             bge.w    loc_0866
  000862  52aeff64             addq.l   #$1, -$9c(a6)

loc_0866:
  000866  700a                 moveq    #$a, d0
  000868  222eff54             move.l   -$ac(a6), d1
  00086C  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000870  2d41ff54             move.l   d1, -$ac(a6)
  000874  4a81                 tst.l    d1
  000876  67000008             beq.w    loc_0880
  00087A  52aeff64             addq.l   #$1, -$9c(a6)
  00087E  60e6                 bra.b    loc_0866

loc_0880:
  000880  202eff64             move.l   -$9c(a6), d0
  000884  b0aeff5c             cmp.l    -$a4(a6), d0
  000888  6f000008             ble.w    loc_0892
  00088C  2d6eff64ff5c         move.l   -$9c(a6), -$a4(a6)

loc_0892:
  000892  52aeff60             addq.l   #$1, -$a0(a6)
  000896  6096                 bra.b    loc_082E

loc_0898:
  000898  286efff4             movea.l  -$c(a6), a4
  00089C  2854                 movea.l  (a4), a4
  00089E  206efff4             movea.l  -$c(a6), a0
  0008A2  2050                 movea.l  (a0), a0
  0008A4  1028000d             move.b   $d(a0), d0
  0008A8  e508                 lsl.b    #$2, d0
  0008AA  024000ff             andi.w   #$ff, d0
  0008AE  02800000ffff         andi.l   #$ffff, d0
  0008B4  d9c0                 adda.l   d0, a4
  0008B6  204c                 movea.l  a4, a0
  0008B8  d1fc00000010         adda.l   #$10, a0
  0008BE  2848                 movea.l  a0, a4
  0008C0  42aeff60             clr.l    -$a0(a6)

loc_08C4:
  0008C4  2d6eff6cff64         move.l   -$94(a6), -$9c(a6)

loc_08CA:
  0008CA  2e2eff64             move.l   -$9c(a6), d7
  0008CE  670000b2             beq.w    loc_0982
  0008D2  2f0c                 move.l   a4, -(a7)
  0008D4  206eff20             movea.l  -$e0(a6), a0
  0008D8  2010                 move.l   (a0), d0
  0008DA  486eff94             pea.l    -$6c(a6)
  0008DE  221f                 move.l   (a7)+, d1
  0008E0  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  0008E4  285f                 movea.l  (a7)+, a4
  0008E6  588c                 addq.l   #$4, a4
  0008E8  0c2e002dff95         cmpi.b   #$2d, -$6b(a6)
  0008EE  66000008             bne.w    loc_08F8
  0008F2  1d7c00aaff95         move.b   #$aa, -$6b(a6)

loc_08F8:
  0008F8  2d6eff5cff58         move.l   -$a4(a6), -$a8(a6)

loc_08FE:
  0008FE  102eff94             move.b   -$6c(a6), d0
  000902  0280000000ff         andi.l   #$ff, d0
  000908  b0aeff58             cmp.l    -$a8(a6), d0
  00090C  64000012             bcc.w    loc_0920
  000910  2f0c                 move.l   a4, -(a7)
  000912  7020                 moveq    #$20, d0
  000914  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000918  285f                 movea.l  (a7)+, a4
  00091A  53aeff58             subq.l   #$1, -$a8(a6)
  00091E  60de                 bra.b    loc_08FE

loc_0920:
  000920  2f0c                 move.l   a4, -(a7)
  000922  122eff94             move.b   -$6c(a6), d1
  000926  0281000000ff         andi.l   #$ff, d1
  00092C  486eff95             pea.l    -$6b(a6)
  000930  201f                 move.l   (a7)+, d0
  000932  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000936  285f                 movea.l  (a7)+, a4
  000938  53aeff64             subq.l   #$1, -$9c(a6)
  00093C  2e2eff64             move.l   -$9c(a6), d7
  000940  66000006             bne.w    loc_0948
  000944  4efa003c             jmp      loc_0982(pc)

loc_0948:
  000948  2f0c                 move.l   a4, -(a7)
  00094A  7020                 moveq    #$20, d0
  00094C  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000950  285f                 movea.l  (a7)+, a4
  000952  2f0c                 move.l   a4, -(a7)
  000954  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000958  285f                 movea.l  (a7)+, a4
  00095A  2d40ffe8             move.l   d0, -$18(a6)
  00095E  2e2effe8             move.l   -$18(a6), d7
  000962  67000006             beq.w    loc_096A
  000966  4efa0924             jmp      loc_128C(pc)

loc_096A:
  00096A  1e2dedc0             move.b   -$1240(a5), d7
  00096E  6700000e             beq.w    loc_097E
  000972  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  00097A  4efa0910             jmp      loc_128C(pc)

loc_097E:
  00097E  6000ff4a             bra.w    loc_08CA

loc_0982:
  000982  202eff6c             move.l   -$94(a6), d0
  000986  91aeffd0             sub.l    d0, -$30(a6)
  00098A  2e2effd0             move.l   -$30(a6), d7
  00098E  6e000006             bgt.w    loc_0996
  000992  4efa0036             jmp      loc_09CA(pc)

loc_0996:
  000996  2f0c                 move.l   a4, -(a7)
  000998  700d                 moveq    #$d, d0
  00099A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00099E  285f                 movea.l  (a7)+, a4
  0009A0  2d40ffe8             move.l   d0, -$18(a6)
  0009A4  52aeff60             addq.l   #$1, -$a0(a6)
  0009A8  202eff60             move.l   -$a0(a6), d0
  0009AC  b0aeff68             cmp.l    -$98(a6), d0
  0009B0  65000014             bcs.w    loc_09C6
  0009B4  42aeff60             clr.l    -$a0(a6)
  0009B8  2f0c                 move.l   a4, -(a7)
  0009BA  700d                 moveq    #$d, d0
  0009BC  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0009C0  285f                 movea.l  (a7)+, a4
  0009C2  2d40ffe8             move.l   d0, -$18(a6)

loc_09C6:
  0009C6  6000fefc             bra.w    loc_08C4

loc_09CA:
  0009CA  4efa08c0             jmp      loc_128C(pc)
  0009CE  2e2effd0             move.l   -$30(a6), d7
  0009D2  66000006             bne.w    loc_09DA
  0009D6  4efa08b4             jmp      loc_128C(pc)

loc_09DA:
  0009DA  42aeff60             clr.l    -$a0(a6)

loc_09DE:
  0009DE  2d6eff6cff64         move.l   -$94(a6), -$9c(a6)

loc_09E4:
  0009E4  53aeff64             subq.l   #$1, -$9c(a6)
  0009E8  202eff64             move.l   -$9c(a6), d0
  0009EC  5280                 addq.l   #$1, d0
  0009EE  4a80                 tst.l    d0
  0009F0  67000050             beq.w    loc_0A42
  0009F4  2f0c                 move.l   a4, -(a7)
  0009F6  206eff20             movea.l  -$e0(a6), a0
  0009FA  1e10                 move.b   (a0), d7
  0009FC  6706                 beq.b    loc_0A04
  0009FE  41fa0c3d             lea.l    $163d(pc), a0
  000A02  6004                 bra.b    loc_0A08

loc_0A04:
  000A04  41fa0c3a             lea.l    $1640(pc), a0

loc_0A08:
  000A08  2008                 move.l   a0, d0
  000A0A  7202                 moveq    #$2, d1
  000A0C  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000A10  285f                 movea.l  (a7)+, a4
  000A12  528c                 addq.l   #$1, a4
  000A14  2f0c                 move.l   a4, -(a7)
  000A16  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000A1A  285f                 movea.l  (a7)+, a4
  000A1C  2d40ffe8             move.l   d0, -$18(a6)
  000A20  1e2dedc0             move.b   -$1240(a5), d7
  000A24  6700000e             beq.w    loc_0A34
  000A28  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  000A30  4efa085a             jmp      loc_128C(pc)

loc_0A34:
  000A34  2e2effe8             move.l   -$18(a6), d7
  000A38  67000006             beq.w    loc_0A40
  000A3C  4efa084e             jmp      loc_128C(pc)

loc_0A40:
  000A40  60a2                 bra.b    loc_09E4

loc_0A42:
  000A42  202eff6c             move.l   -$94(a6), d0
  000A46  91aeffd0             sub.l    d0, -$30(a6)
  000A4A  2e2effd0             move.l   -$30(a6), d7
  000A4E  6e000006             bgt.w    loc_0A56
  000A52  4efa0036             jmp      loc_0A8A(pc)

loc_0A56:
  000A56  2f0c                 move.l   a4, -(a7)
  000A58  700d                 moveq    #$d, d0
  000A5A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000A5E  285f                 movea.l  (a7)+, a4
  000A60  2d40ffe8             move.l   d0, -$18(a6)
  000A64  52aeff60             addq.l   #$1, -$a0(a6)
  000A68  202eff60             move.l   -$a0(a6), d0
  000A6C  b0aeff68             cmp.l    -$98(a6), d0
  000A70  65000014             bcs.w    loc_0A86
  000A74  42aeff60             clr.l    -$a0(a6)
  000A78  2f0c                 move.l   a4, -(a7)
  000A7A  700d                 moveq    #$d, d0
  000A7C  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000A80  285f                 movea.l  (a7)+, a4
  000A82  2d40ffe8             move.l   d0, -$18(a6)

loc_0A86:
  000A86  6000ff56             bra.w    loc_09DE

loc_0A8A:
  000A8A  4efa0800             jmp      loc_128C(pc)
  000A8E  2e2effd0             move.l   -$30(a6), d7
  000A92  66000006             bne.w    loc_0A9A
  000A96  4efa07f4             jmp      loc_128C(pc)

loc_0A9A:
  000A9A  41edf130             lea.l    -$ed0(a5), a0
  000A9E  302df12e             move.w   -$ed2(a5), d0
  000AA2  c1fc019a             muls.w   #$19a, d0
  000AA6  d1c0                 adda.l   d0, a0
  000AA8  2028014c             move.l   $14c(a0), d0
  000AAC  5380                 subq.l   #$1, d0
  000AAE  3d40ffca             move.w   d0, -$36(a6)
  000AB2  2d7c00000001ff5c     move.l   #$1, -$a4(a6)
  000ABA  0cae00000001ffe0     cmpi.l   #$1, -$20(a6)
  000AC2  6f0000aa             ble.w    loc_0B6E
  000AC6  42aeff60             clr.l    -$a0(a6)

loc_0ACA:
  000ACA  202eff60             move.l   -$a0(a6), d0
  000ACE  b0aeffd0             cmp.l    -$30(a6), d0
  000AD2  6c00009a             bge.w    loc_0B6E
  000AD6  41eeff94             lea.l    -$6c(a6), a0
  000ADA  2d48ff90             move.l   a0, -$70(a6)
  000ADE  2f0c                 move.l   a4, -(a7)
  000AE0  42a7                 clr.l    -(a7)
  000AE2  382effca             move.w   -$36(a6), d4
  000AE6  48c4                 ext.l    d4
  000AE8  486eff90             pea.l    -$70(a6)
  000AEC  201f                 move.l   (a7)+, d0
  000AEE  222eff20             move.l   -$e0(a6), d1
  000AF2  7445                 moveq    #$45, d2
  000AF4  76ff                 moveq    #$ff, d3
  000AF6  4285                 clr.l    d5
  000AF8  4286                 clr.l    d6
  000AFA  4ebaf5e0             jsr      sub_00DC(pc)
  000AFE  584f                 addq.w   #$4, a7
  000B00  285f                 movea.l  (a7)+, a4
  000B02  1d40ff8e             move.b   d0, -$72(a6)
  000B06  202eff90             move.l   -$70(a6), d0
  000B0A  41eeff94             lea.l    -$6c(a6), a0
  000B0E  9088                 sub.l    a0, d0
  000B10  2d40ff64             move.l   d0, -$9c(a6)
  000B14  0c2e0020ff8e         cmpi.b   #$20, -$72(a6)
  000B1A  67000006             beq.w    loc_0B22
  000B1E  52aeff64             addq.l   #$1, -$9c(a6)

loc_0B22:
  000B22  202eff64             move.l   -$9c(a6), d0
  000B26  b0aeff5c             cmp.l    -$a4(a6), d0
  000B2A  6f000008             ble.w    loc_0B34
  000B2E  2d6eff64ff5c         move.l   -$9c(a6), -$a4(a6)

loc_0B34:
  000B34  d9fc0000000a         adda.l   #$a, a4
  000B3A  2f0c                 move.l   a4, -(a7)
  000B3C  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000B40  285f                 movea.l  (a7)+, a4
  000B42  2d40ffe8             move.l   d0, -$18(a6)
  000B46  1e2dedc0             move.b   -$1240(a5), d7
  000B4A  6700000e             beq.w    loc_0B5A
  000B4E  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  000B56  4efa0734             jmp      loc_128C(pc)

loc_0B5A:
  000B5A  2e2effe8             move.l   -$18(a6), d7
  000B5E  67000006             beq.w    loc_0B66
  000B62  4efa0728             jmp      loc_128C(pc)

loc_0B66:
  000B66  52aeff60             addq.l   #$1, -$a0(a6)
  000B6A  6000ff5e             bra.w    loc_0ACA

loc_0B6E:
  000B6E  286efff4             movea.l  -$c(a6), a4
  000B72  2854                 movea.l  (a4), a4
  000B74  206efff4             movea.l  -$c(a6), a0
  000B78  2050                 movea.l  (a0), a0
  000B7A  1028000d             move.b   $d(a0), d0
  000B7E  e508                 lsl.b    #$2, d0
  000B80  024000ff             andi.w   #$ff, d0
  000B84  02800000ffff         andi.l   #$ffff, d0
  000B8A  d9c0                 adda.l   d0, a4
  000B8C  204c                 movea.l  a4, a0
  000B8E  d1fc00000010         adda.l   #$10, a0
  000B94  2848                 movea.l  a0, a4
  000B96  42aeff60             clr.l    -$a0(a6)

loc_0B9A:
  000B9A  2d6eff6cff64         move.l   -$94(a6), -$9c(a6)

loc_0BA0:
  000BA0  2e2eff64             move.l   -$9c(a6), d7
  000BA4  6700012e             beq.w    loc_0CD4
  000BA8  41eeff94             lea.l    -$6c(a6), a0
  000BAC  2d48ff90             move.l   a0, -$70(a6)
  000BB0  2f0c                 move.l   a4, -(a7)
  000BB2  42a7                 clr.l    -(a7)
  000BB4  382effca             move.w   -$36(a6), d4
  000BB8  48c4                 ext.l    d4
  000BBA  486eff90             pea.l    -$70(a6)
  000BBE  201f                 move.l   (a7)+, d0
  000BC0  222eff20             move.l   -$e0(a6), d1
  000BC4  7445                 moveq    #$45, d2
  000BC6  76ff                 moveq    #$ff, d3
  000BC8  4285                 clr.l    d5
  000BCA  4286                 clr.l    d6
  000BCC  4ebaf50e             jsr      sub_00DC(pc)
  000BD0  584f                 addq.w   #$4, a7
  000BD2  285f                 movea.l  (a7)+, a4
  000BD4  1d40ff8e             move.b   d0, -$72(a6)
  000BD8  0c2e002dff8e         cmpi.b   #$2d, -$72(a6)
  000BDE  66000010             bne.w    loc_0BF0
  000BE2  2f0c                 move.l   a4, -(a7)
  000BE4  203c000000aa         move.l   #$aa, d0
  000BEA  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000BEE  285f                 movea.l  (a7)+, a4

loc_0BF0:
  000BF0  206eff90             movea.l  -$70(a6), a0
  000BF4  4210                 clr.b    (a0)
  000BF6  d9fc0000000a         adda.l   #$a, a4
  000BFC  0c2e002dff8e         cmpi.b   #$2d, -$72(a6)
  000C02  6606                 bne.b    loc_0C0A
  000C04  103c0001             move.b   #$1, d0
  000C08  6002                 bra.b    loc_0C0C

loc_0C0A:
  000C0A  4200                 clr.b    d0

loc_0C0C:
  000C0C  4880                 ext.w    d0
  000C0E  48c0                 ext.l    d0
  000C10  222eff5c             move.l   -$a4(a6), d1
  000C14  9280                 sub.l    d0, d1
  000C16  2d41ff58             move.l   d1, -$a8(a6)
  000C1A  2f0c                 move.l   a4, -(a7)
  000C1C  486eff94             pea.l    -$6c(a6)
  000C20  201f                 move.l   (a7)+, d0
  000C22  4ead01f2             jsr      $1f2(a5)                        ; -> CODE 4 JT58
  000C26  285f                 movea.l  (a7)+, a4
  000C28  91aeff58             sub.l    d0, -$a8(a6)

loc_0C2C:
  000C2C  2e2eff58             move.l   -$a8(a6), d7
  000C30  6f000012             ble.w    loc_0C44
  000C34  2f0c                 move.l   a4, -(a7)
  000C36  7020                 moveq    #$20, d0
  000C38  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000C3C  285f                 movea.l  (a7)+, a4
  000C3E  53aeff58             subq.l   #$1, -$a8(a6)
  000C42  60e8                 bra.b    loc_0C2C

loc_0C44:
  000C44  41eeff94             lea.l    -$6c(a6), a0
  000C48  2d48ff90             move.l   a0, -$70(a6)

loc_0C4C:
  000C4C  206eff90             movea.l  -$70(a6), a0
  000C50  1e10                 move.b   (a0), d7
  000C52  6700001c             beq.w    loc_0C70
  000C56  206eff90             movea.l  -$70(a6), a0
  000C5A  0c10002d             cmpi.b   #$2d, (a0)
  000C5E  6600000a             bne.w    loc_0C6A
  000C62  206eff90             movea.l  -$70(a6), a0
  000C66  10bc00aa             move.b   #$aa, (a0)

loc_0C6A:
  000C6A  52aeff90             addq.l   #$1, -$70(a6)
  000C6E  60dc                 bra.b    loc_0C4C

loc_0C70:
  000C70  2f0c                 move.l   a4, -(a7)
  000C72  486eff94             pea.l    -$6c(a6)
  000C76  201f                 move.l   (a7)+, d0
  000C78  4ead01f2             jsr      $1f2(a5)                        ; -> CODE 4 JT58
  000C7C  2200                 move.l   d0, d1
  000C7E  486eff94             pea.l    -$6c(a6)
  000C82  201f                 move.l   (a7)+, d0
  000C84  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000C88  285f                 movea.l  (a7)+, a4
  000C8A  53aeff64             subq.l   #$1, -$9c(a6)
  000C8E  2e2eff64             move.l   -$9c(a6), d7
  000C92  66000006             bne.w    loc_0C9A
  000C96  4efa003c             jmp      loc_0CD4(pc)

loc_0C9A:
  000C9A  2f0c                 move.l   a4, -(a7)
  000C9C  7020                 moveq    #$20, d0
  000C9E  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000CA2  285f                 movea.l  (a7)+, a4
  000CA4  2f0c                 move.l   a4, -(a7)
  000CA6  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  000CAA  285f                 movea.l  (a7)+, a4
  000CAC  2d40ffe8             move.l   d0, -$18(a6)
  000CB0  1e2dedc0             move.b   -$1240(a5), d7
  000CB4  6700000e             beq.w    loc_0CC4
  000CB8  2d7c0000000dffe8     move.l   #$d, -$18(a6)
  000CC0  4efa05ca             jmp      loc_128C(pc)

loc_0CC4:
  000CC4  2e2effe8             move.l   -$18(a6), d7
  000CC8  67000006             beq.w    loc_0CD0
  000CCC  4efa05be             jmp      loc_128C(pc)

loc_0CD0:
  000CD0  6000fece             bra.w    loc_0BA0

loc_0CD4:
  000CD4  202eff6c             move.l   -$94(a6), d0
  000CD8  91aeffd0             sub.l    d0, -$30(a6)
  000CDC  2e2effd0             move.l   -$30(a6), d7
  000CE0  6e000006             bgt.w    loc_0CE8
  000CE4  4efa0036             jmp      loc_0D1C(pc)

loc_0CE8:
  000CE8  2f0c                 move.l   a4, -(a7)
  000CEA  700d                 moveq    #$d, d0
  000CEC  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000CF0  285f                 movea.l  (a7)+, a4
  000CF2  2d40ffe8             move.l   d0, -$18(a6)
  000CF6  52aeff60             addq.l   #$1, -$a0(a6)
  000CFA  202eff60             move.l   -$a0(a6), d0
  000CFE  b0aeff68             cmp.l    -$98(a6), d0
  000D02  65000014             bcs.w    loc_0D18
  000D06  42aeff60             clr.l    -$a0(a6)
  000D0A  2f0c                 move.l   a4, -(a7)
  000D0C  700d                 moveq    #$d, d0
  000D0E  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000D12  285f                 movea.l  (a7)+, a4
  000D14  2d40ffe8             move.l   d0, -$18(a6)

loc_0D18:
  000D18  6000fe80             bra.w    loc_0B9A

loc_0D1C:
  000D1C  4efa056e             jmp      loc_128C(pc)
  000D20  2e2dedd6             move.l   -$122a(a5), d7
  000D24  6706                 beq.b    loc_0D2C
  000D26  103c0001             move.b   #$1, d0
  000D2A  6002                 bra.b    loc_0D2E

loc_0D2C:
  000D2C  4200                 clr.b    d0

loc_0D2E:
  000D2E  4880                 ext.w    d0
  000D30  48c0                 ext.l    d0
  000D32  2d40ffcc             move.l   d0, -$34(a6)
  000D36  2e2effcc             move.l   -$34(a6), d7
  000D3A  67000012             beq.w    loc_0D4E
  000D3E  2f0c                 move.l   a4, -(a7)
  000D40  41fa0901             lea.l    $1643(pc), a0
  000D44  2008                 move.l   a0, d0
  000D46  7205                 moveq    #$5, d1
  000D48  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000D4C  285f                 movea.l  (a7)+, a4

loc_0D4E:
  000D4E  206effec             movea.l  -$14(a6), a0
  000D52  082800020004         btst.b   #$2, $4(a0)
  000D58  67000050             beq.w    loc_0DAA
  000D5C  206effec             movea.l  -$14(a6), a0
  000D60  2d680018fff0         move.l   $18(a0), -$10(a6)
  000D66  2f0c                 move.l   a4, -(a7)
  000D68  206efff0             movea.l  -$10(a6), a0
  000D6C  a029                 _HLock                                   ; trap $A029
  000D6E  285f                 movea.l  (a7)+, a4
  000D70  286efff0             movea.l  -$10(a6), a4
  000D74  2854                 movea.l  (a4), a4
  000D76  2f0c                 move.l   a4, -(a7)
  000D78  206eff20             movea.l  -$e0(a6), a0
  000D7C  1210                 move.b   (a0), d1
  000D7E  0281000000ff         andi.l   #$ff, d1
  000D84  206eff20             movea.l  -$e0(a6), a0
  000D88  5288                 addq.l   #$1, a0
  000D8A  2008                 move.l   a0, d0
  000D8C  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000D90  285f                 movea.l  (a7)+, a4
  000D92  2f0c                 move.l   a4, -(a7)
  000D94  203c000000d2         move.l   #$d2, d0
  000D9A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000D9E  285f                 movea.l  (a7)+, a4
  000DA0  2f0c                 move.l   a4, -(a7)
  000DA2  206efff0             movea.l  -$10(a6), a0
  000DA6  a02a                 _HUnlock                                 ; trap $A02A
  000DA8  285f                 movea.l  (a7)+, a4

loc_0DAA:
  000DAA  206effec             movea.l  -$14(a6), a0
  000DAE  082800000004         btst.b   #$0, $4(a0)
  000DB4  6700005c             beq.w    loc_0E12
  000DB8  206effec             movea.l  -$14(a6), a0
  000DBC  2d680018fff0         move.l   $18(a0), -$10(a6)
  000DC2  2f0c                 move.l   a4, -(a7)
  000DC4  206efff0             movea.l  -$10(a6), a0
  000DC8  a029                 _HLock                                   ; trap $A029
  000DCA  285f                 movea.l  (a7)+, a4
  000DCC  286efff0             movea.l  -$10(a6), a4
  000DD0  2854                 movea.l  (a4), a4
  000DD2  1014                 move.b   (a4), d0
  000DD4  5200                 addq.b   #$1, d0
  000DD6  024000ff             andi.w   #$ff, d0
  000DDA  02800000ffff         andi.l   #$ffff, d0
  000DE0  d9c0                 adda.l   d0, a4
  000DE2  2f0c                 move.l   a4, -(a7)
  000DE4  206eff20             movea.l  -$e0(a6), a0
  000DE8  1210                 move.b   (a0), d1
  000DEA  0281000000ff         andi.l   #$ff, d1
  000DF0  206eff20             movea.l  -$e0(a6), a0
  000DF4  5288                 addq.l   #$1, a0
  000DF6  2008                 move.l   a0, d0
  000DF8  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000DFC  285f                 movea.l  (a7)+, a4
  000DFE  2f0c                 move.l   a4, -(a7)
  000E00  7020                 moveq    #$20, d0
  000E02  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000E06  285f                 movea.l  (a7)+, a4
  000E08  2f0c                 move.l   a4, -(a7)
  000E0A  206efff0             movea.l  -$10(a6), a0
  000E0E  a02a                 _HUnlock                                 ; trap $A02A
  000E10  285f                 movea.l  (a7)+, a4

loc_0E12:
  000E12  206effec             movea.l  -$14(a6), a0
  000E16  2d680008fff0         move.l   $8(a0), -$10(a6)
  000E1C  2f0c                 move.l   a4, -(a7)
  000E1E  206efff0             movea.l  -$10(a6), a0
  000E22  a029                 _HLock                                   ; trap $A029
  000E24  285f                 movea.l  (a7)+, a4
  000E26  2f0c                 move.l   a4, -(a7)
  000E28  206efff0             movea.l  -$10(a6), a0
  000E2C  a025                 _GetHandleSize                           ; trap $A025
  000E2E  2200                 move.l   d0, d1
  000E30  206efff0             movea.l  -$10(a6), a0
  000E34  2010                 move.l   (a0), d0
  000E36  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000E3A  285f                 movea.l  (a7)+, a4
  000E3C  2f0c                 move.l   a4, -(a7)
  000E3E  206efff0             movea.l  -$10(a6), a0
  000E42  a02a                 _HUnlock                                 ; trap $A02A
  000E44  285f                 movea.l  (a7)+, a4
  000E46  2e2effd0             move.l   -$30(a6), d7
  000E4A  66000006             bne.w    loc_0E52
  000E4E  4efa043c             jmp      loc_128C(pc)

loc_0E52:
  000E52  206effec             movea.l  -$14(a6), a0
  000E56  2d680018fff0         move.l   $18(a0), -$10(a6)
  000E5C  2f0c                 move.l   a4, -(a7)
  000E5E  206efff0             movea.l  -$10(a6), a0
  000E62  a029                 _HLock                                   ; trap $A029
  000E64  285f                 movea.l  (a7)+, a4
  000E66  206effec             movea.l  -$14(a6), a0
  000E6A  082800010004         btst.b   #$1, $4(a0)
  000E70  6700004e             beq.w    loc_0EC0
  000E74  2f0c                 move.l   a4, -(a7)
  000E76  7020                 moveq    #$20, d0
  000E78  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000E7C  285f                 movea.l  (a7)+, a4
  000E7E  286efff0             movea.l  -$10(a6), a4
  000E82  2854                 movea.l  (a4), a4
  000E84  1014                 move.b   (a4), d0
  000E86  5200                 addq.b   #$1, d0
  000E88  024000ff             andi.w   #$ff, d0
  000E8C  02800000ffff         andi.l   #$ffff, d0
  000E92  d9c0                 adda.l   d0, a4
  000E94  1014                 move.b   (a4), d0
  000E96  5200                 addq.b   #$1, d0
  000E98  024000ff             andi.w   #$ff, d0
  000E9C  02800000ffff         andi.l   #$ffff, d0
  000EA2  d9c0                 adda.l   d0, a4
  000EA4  2f0c                 move.l   a4, -(a7)
  000EA6  206eff20             movea.l  -$e0(a6), a0
  000EAA  1210                 move.b   (a0), d1
  000EAC  0281000000ff         andi.l   #$ff, d1
  000EB2  206eff20             movea.l  -$e0(a6), a0
  000EB6  5288                 addq.l   #$1, a0
  000EB8  2008                 move.l   a0, d0
  000EBA  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000EBE  285f                 movea.l  (a7)+, a4

loc_0EC0:
  000EC0  286efff0             movea.l  -$10(a6), a4
  000EC4  2854                 movea.l  (a4), a4
  000EC6  1014                 move.b   (a4), d0
  000EC8  5200                 addq.b   #$1, d0
  000ECA  024000ff             andi.w   #$ff, d0
  000ECE  02800000ffff         andi.l   #$ffff, d0
  000ED4  d9c0                 adda.l   d0, a4
  000ED6  1014                 move.b   (a4), d0
  000ED8  5200                 addq.b   #$1, d0
  000EDA  024000ff             andi.w   #$ff, d0
  000EDE  02800000ffff         andi.l   #$ffff, d0
  000EE4  d9c0                 adda.l   d0, a4
  000EE6  1014                 move.b   (a4), d0
  000EE8  5200                 addq.b   #$1, d0
  000EEA  024000ff             andi.w   #$ff, d0
  000EEE  02800000ffff         andi.l   #$ffff, d0
  000EF4  d9c0                 adda.l   d0, a4
  000EF6  206efff0             movea.l  -$10(a6), a0
  000EFA  200c                 move.l   a4, d0
  000EFC  9090                 sub.l    (a0), d0
  000EFE  2d40ff54             move.l   d0, -$ac(a6)
  000F02  2f0c                 move.l   a4, -(a7)
  000F04  206efff0             movea.l  -$10(a6), a0
  000F08  a025                 _GetHandleSize                           ; trap $A025
  000F0A  285f                 movea.l  (a7)+, a4
  000F0C  90aeff54             sub.l    -$ac(a6), d0
  000F10  2d40ff54             move.l   d0, -$ac(a6)
  000F14  2f0c                 move.l   a4, -(a7)
  000F16  202eff20             move.l   -$e0(a6), d0
  000F1A  222eff54             move.l   -$ac(a6), d1
  000F1E  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000F22  285f                 movea.l  (a7)+, a4
  000F24  2f0c                 move.l   a4, -(a7)
  000F26  206efff0             movea.l  -$10(a6), a0
  000F2A  a02a                 _HUnlock                                 ; trap $A02A
  000F2C  285f                 movea.l  (a7)+, a4
  000F2E  286efff4             movea.l  -$c(a6), a4
  000F32  2854                 movea.l  (a4), a4
  000F34  206efff4             movea.l  -$c(a6), a0
  000F38  2050                 movea.l  (a0), a0
  000F3A  1028000d             move.b   $d(a0), d0
  000F3E  e508                 lsl.b    #$2, d0
  000F40  024000ff             andi.w   #$ff, d0
  000F44  02800000ffff         andi.l   #$ffff, d0
  000F4A  d9c0                 adda.l   d0, a4
  000F4C  204c                 movea.l  a4, a0
  000F4E  d1fc00000010         adda.l   #$10, a0
  000F54  2848                 movea.l  a0, a4
  000F56  55aeffd0             subq.l   #$2, -$30(a6)
  000F5A  508c                 addq.l   #$8, a4
  000F5C  2d7c00000001ffd8     move.l   #$1, -$28(a6)

loc_0F64:
  000F64  53aeffd0             subq.l   #$1, -$30(a6)
  000F68  202effd0             move.l   -$30(a6), d0
  000F6C  5280                 addq.l   #$1, d0
  000F6E  4a80                 tst.l    d0
  000F70  670000cc             beq.w    loc_103E
  000F74  2f0c                 move.l   a4, -(a7)
  000F76  700d                 moveq    #$d, d0
  000F78  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000F7C  285f                 movea.l  (a7)+, a4
  000F7E  2e2effcc             move.l   -$34(a6), d7
  000F82  67000062             beq.w    loc_0FE6
  000F86  2f0c                 move.l   a4, -(a7)
  000F88  705b                 moveq    #$5b, d0
  000F8A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000F8E  285f                 movea.l  (a7)+, a4
  000F90  2f0c                 move.l   a4, -(a7)
  000F92  52aeffd8             addq.l   #$1, -$28(a6)
  000F96  202effd8             move.l   -$28(a6), d0
  000F9A  5380                 subq.l   #$1, d0
  000F9C  486eff94             pea.l    -$6c(a6)
  000FA0  221f                 move.l   (a7)+, d1
  000FA2  4ead03a2             jsr      $3a2(a5)                        ; -> CODE 9 JT112
  000FA6  285f                 movea.l  (a7)+, a4
  000FA8  2f0c                 move.l   a4, -(a7)
  000FAA  122eff94             move.b   -$6c(a6), d1
  000FAE  0281000000ff         andi.l   #$ff, d1
  000FB4  486eff95             pea.l    -$6b(a6)
  000FB8  201f                 move.l   (a7)+, d0
  000FBA  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000FBE  285f                 movea.l  (a7)+, a4
  000FC0  2f0c                 move.l   a4, -(a7)
  000FC2  705d                 moveq    #$5d, d0
  000FC4  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000FC8  285f                 movea.l  (a7)+, a4
  000FCA  2f0c                 move.l   a4, -(a7)
  000FCC  123c0003             move.b   #$3, d1
  000FD0  922eff94             sub.b    -$6c(a6), d1
  000FD4  0281000000ff         andi.l   #$ff, d1
  000FDA  41fa066d             lea.l    $1649(pc), a0
  000FDE  2008                 move.l   a0, d0
  000FE0  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000FE4  285f                 movea.l  (a7)+, a4

loc_0FE6:
  000FE6  2d54fff0             move.l   (a4), -$10(a6)
  000FEA  2f0c                 move.l   a4, -(a7)
  000FEC  206efff0             movea.l  -$10(a6), a0
  000FF0  a029                 _HLock                                   ; trap $A029
  000FF2  285f                 movea.l  (a7)+, a4
  000FF4  2f0c                 move.l   a4, -(a7)
  000FF6  202efff0             move.l   -$10(a6), d0
  000FFA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000FFE  2200                 move.l   d0, d1
  001000  206efff0             movea.l  -$10(a6), a0
  001004  2050                 movea.l  (a0), a0
  001006  226efff0             movea.l  -$10(a6), a1
  00100A  2251                 movea.l  (a1), a1
  00100C  1029000d             move.b   $d(a1), d0
  001010  e508                 lsl.b    #$2, d0
  001012  024000ff             andi.w   #$ff, d0
  001016  02800000ffff         andi.l   #$ffff, d0
  00101C  d1c0                 adda.l   d0, a0
  00101E  d1fc00000010         adda.l   #$10, a0
  001024  2008                 move.l   a0, d0
  001026  4282                 clr.l    d2
  001028  4eba02a6             jsr      JT328(pc)
  00102C  285f                 movea.l  (a7)+, a4
  00102E  2f0c                 move.l   a4, -(a7)
  001030  206efff0             movea.l  -$10(a6), a0
  001034  a02a                 _HUnlock                                 ; trap $A02A
  001036  285f                 movea.l  (a7)+, a4
  001038  588c                 addq.l   #$4, a4
  00103A  6000ff28             bra.w    loc_0F64

loc_103E:
  00103E  2e2effcc             move.l   -$34(a6), d7
  001042  67000012             beq.w    loc_1056
  001046  2f0c                 move.l   a4, -(a7)
  001048  41fa0603             lea.l    $164d(pc), a0
  00104C  2008                 move.l   a0, d0
  00104E  7206                 moveq    #$6, d1
  001050  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  001054  285f                 movea.l  (a7)+, a4

loc_1056:
  001056  4efa0234             jmp      loc_128C(pc)
  00105A  2f0c                 move.l   a4, -(a7)
  00105C  202efff4             move.l   -$c(a6), d0
  001060  4eba04fc             jsr      sub_155E(pc)
  001064  285f                 movea.l  (a7)+, a4
  001066  4efa0224             jmp      loc_128C(pc)
  00106A  426deda4             clr.w    -$125c(a5)
  00106E  2e2dfafe             move.l   -$502(a5), d7
  001072  66000058             bne.w    loc_10CC
  001076  2f0c                 move.l   a4, -(a7)
  001078  42a7                 clr.l    -(a7)
  00107A  3f3c0148             move.w   #$148, -(a7)
  00107E  486dfb02             pea.l    -$4fe(a5)
  001082  2f3cffffffff         move.l   #$ffffffff, -(a7)
  001088  a9bd                 _GetNewWindow                            ; trap $A9BD
  00108A  205f                 movea.l  (a7)+, a0
  00108C  285f                 movea.l  (a7)+, a4
  00108E  2b48fafe             move.l   a0, -$502(a5)
  001092  3b7c0086fb6e         move.w   #$86, -$492(a5)
  001098  2f0c                 move.l   a4, -(a7)
  00109A  2f2dfafe             move.l   -$502(a5), -(a7)
  00109E  41edf130             lea.l    -$ed0(a5), a0
  0010A2  302df12e             move.w   -$ed2(a5), d0
  0010A6  c1fc019a             muls.w   #$19a, d0
  0010AA  d1c0                 adda.l   d0, a0
  0010AC  3f280170             move.w   $170(a0), -(a7)
  0010B0  41edf130             lea.l    -$ed0(a5), a0
  0010B4  302df12e             move.w   -$ed2(a5), d0
  0010B8  c1fc019a             muls.w   #$19a, d0
  0010BC  d1c0                 adda.l   d0, a0
  0010BE  3f28016e             move.w   $16e(a0), -(a7)
  0010C2  4227                 clr.b    -(a7)
  0010C4  a91b                 _MoveWindow                              ; trap $A91B
  0010C6  285f                 movea.l  (a7)+, a4
  0010C8  4efa0026             jmp      loc_10F0(pc)

loc_10CC:
  0010CC  206dfb9e             movea.l  -$462(a5), a0
  0010D0  b1eefff4             cmpa.l   -$c(a6), a0
  0010D4  6600001a             bne.w    loc_10F0
  0010D8  2f0c                 move.l   a4, -(a7)
  0010DA  2f2dfafe             move.l   -$502(a5), -(a7)
  0010DE  a873                 _SetPort                                 ; trap $A873
  0010E0  285f                 movea.l  (a7)+, a4
  0010E2  2f0c                 move.l   a4, -(a7)
  0010E4  486dfb12             pea.l    -$4ee(a5)
  0010E8  a928                 _InvalRect                               ; trap $A928
  0010EA  285f                 movea.l  (a7)+, a4
  0010EC  4efa019e             jmp      loc_128C(pc)

loc_10F0:
  0010F0  2f0c                 move.l   a4, -(a7)
  0010F2  2f2dfafe             move.l   -$502(a5), -(a7)
  0010F6  a873                 _SetPort                                 ; trap $A873
  0010F8  285f                 movea.l  (a7)+, a4
  0010FA  2e2dfb9e             move.l   -$462(a5), d7
  0010FE  67000018             beq.w    loc_1118
  001102  2d6dfb9efff0         move.l   -$462(a5), -$10(a6)
  001108  42adfb9e             clr.l    -$462(a5)
  00110C  2f0c                 move.l   a4, -(a7)
  00110E  202efff0             move.l   -$10(a6), d0
  001112  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  001116  285f                 movea.l  (a7)+, a4

loc_1118:
  001118  2b6efff4fb9e         move.l   -$c(a6), -$462(a5)
  00111E  0cae0000000cffe4     cmpi.l   #$c, -$1c(a6)
  001126  6600001a             bne.w    loc_1142
  00112A  2f0c                 move.l   a4, -(a7)
  00112C  2f2dfafe             move.l   -$502(a5), -(a7)
  001130  206efff4             movea.l  -$c(a6), a0
  001134  2050                 movea.l  (a0), a0
  001136  2f280018             move.l   $18(a0), -(a7)
  00113A  a92e                 _SetWindowPic                            ; trap $A92E
  00113C  285f                 movea.l  (a7)+, a4
  00113E  4efa000e             jmp      loc_114E(pc)

loc_1142:
  001142  2f0c                 move.l   a4, -(a7)
  001144  2f2dfafe             move.l   -$502(a5), -(a7)
  001148  42a7                 clr.l    -(a7)
  00114A  a92e                 _SetWindowPic                            ; trap $A92E
  00114C  285f                 movea.l  (a7)+, a4

loc_114E:
  00114E  41edf130             lea.l    -$ed0(a5), a0
  001152  302df12e             move.w   -$ed2(a5), d0
  001156  c1fc019a             muls.w   #$19a, d0
  00115A  d1c0                 adda.l   d0, a0
  00115C  30280174             move.w   $174(a0), d0
  001160  48c0                 ext.l    d0
  001162  2d40ffcc             move.l   d0, -$34(a6)
  001166  2e2effcc             move.l   -$34(a6), d7
  00116A  6600000e             bne.w    loc_117A
  00116E  206efff4             movea.l  -$c(a6), a0
  001172  2050                 movea.l  (a0), a0
  001174  2d680014ffcc         move.l   $14(a0), -$34(a6)

loc_117A:
  00117A  0cae00000010ffcc     cmpi.l   #$10, -$34(a6)
  001182  6c00000a             bge.w    loc_118E
  001186  2d7c00000010ffcc     move.l   #$10, -$34(a6)

loc_118E:
  00118E  41edf130             lea.l    -$ed0(a5), a0
  001192  302df12e             move.w   -$ed2(a5), d0
  001196  c1fc019a             muls.w   #$19a, d0
  00119A  d1c0                 adda.l   d0, a0
  00119C  30280172             move.w   $172(a0), d0
  0011A0  48c0                 ext.l    d0
  0011A2  2d40ff54             move.l   d0, -$ac(a6)
  0011A6  2e2eff54             move.l   -$ac(a6), d7
  0011AA  6600000e             bne.w    loc_11BA
  0011AE  206efff4             movea.l  -$c(a6), a0
  0011B2  2050                 movea.l  (a0), a0
  0011B4  2d680010ff54         move.l   $10(a0), -$ac(a6)

loc_11BA:
  0011BA  0cae00000010ff54     cmpi.l   #$10, -$ac(a6)
  0011C2  6c00000a             bge.w    loc_11CE
  0011C6  2d7c00000010ff54     move.l   #$10, -$ac(a6)

loc_11CE:
  0011CE  2f0c                 move.l   a4, -(a7)
  0011D0  2f2dfafe             move.l   -$502(a5), -(a7)
  0011D4  3f2effce             move.w   -$32(a6), -(a7)
  0011D8  3f2eff56             move.w   -$aa(a6), -(a7)
  0011DC  4227                 clr.b    -(a7)
  0011DE  a91d                 _SizeWindow                              ; trap $A91D
  0011E0  285f                 movea.l  (a7)+, a4
  0011E2  206efff4             movea.l  -$c(a6), a0
  0011E6  2050                 movea.l  (a0), a0
  0011E8  2e280008             move.l   $8(a0), d7
  0011EC  67000044             beq.w    loc_1232
  0011F0  2f0c                 move.l   a4, -(a7)
  0011F2  206efff4             movea.l  -$c(a6), a0
  0011F6  2050                 movea.l  (a0), a0
  0011F8  20680008             movea.l  $8(a0), a0
  0011FC  a025                 _GetHandleSize                           ; trap $A025
  0011FE  285f                 movea.l  (a7)+, a4
  001200  1d40ff94             move.b   d0, -$6c(a6)
  001204  2f0c                 move.l   a4, -(a7)
  001206  206efff4             movea.l  -$c(a6), a0
  00120A  2050                 movea.l  (a0), a0
  00120C  20680008             movea.l  $8(a0), a0
  001210  2050                 movea.l  (a0), a0
  001212  43eeff95             lea.l    -$6b(a6), a1
  001216  102eff94             move.b   -$6c(a6), d0
  00121A  0280000000ff         andi.l   #$ff, d0
  001220  a02e                 _BlockMove                               ; trap $A02E
  001222  285f                 movea.l  (a7)+, a4
  001224  2f0c                 move.l   a4, -(a7)
  001226  2f2dfafe             move.l   -$502(a5), -(a7)
  00122A  486eff94             pea.l    -$6c(a6)
  00122E  a91a                 _SetWTitle                               ; trap $A91A
  001230  285f                 movea.l  (a7)+, a4

loc_1232:
  001232  2f0c                 move.l   a4, -(a7)
  001234  2f2dfafe             move.l   -$502(a5), -(a7)
  001238  a915                 _ShowWindow                              ; trap $A915
  00123A  285f                 movea.l  (a7)+, a4
  00123C  2f0c                 move.l   a4, -(a7)
  00123E  486dfb12             pea.l    -$4ee(a5)
  001242  a928                 _InvalRect                               ; trap $A928
  001244  285f                 movea.l  (a7)+, a4
  001246  4efa0044             jmp      loc_128C(pc)

loc_124A:
  00124A  2d7c00000011ffe8     move.l   #$11, -$18(a6)
  001252  4efa0038             jmp      loc_128C(pc)

loc_1256:
  001256  0680ffffffff         addi.l   #$ffffffff, d0
  00125C  0c800000000d         cmpi.l   #$d, d0
  001262  62e6                 bhi.b    loc_124A
  001264  e348                 lsl.w    #$1, d0
  001266  303b0006             move.w   $126e(pc, d0.w), d0
  00126A  4efb0002             jmp      $126e(pc, d0.w)
  00126E  f4c6                 dc.w     $f4c6
  001270  f59c                 dc.w     $f59c
  001272  f820                 dc.w     $f820
  001274  f760                 dc.w     $f760
  001276  f57a                 dc.w     $f57a
  001278  f41e                 dc.w     $f41e
  00127A  fdec                 dc.w     $fdec
  00127C  fab2                 dc.w     $fab2
  00127E  ffdc                 dc.w     $ffdc
  001280  ffdc                 dc.w     $ffdc
  001282  ffdc                 dc.w     $ffdc
  001284  fdfc                 dc.w     $fdfc
  001286  f34e                 dc.w     $f34e
  001288  fdfc                 dc.w     $fdfc
  00128A  60be                 bra.b    loc_124A

loc_128C:
  00128C  2f0c                 move.l   a4, -(a7)
  00128E  206efff4             movea.l  -$c(a6), a0
  001292  a02a                 _HUnlock                                 ; trap $A02A
  001294  285f                 movea.l  (a7)+, a4
  001296  202effe8             move.l   -$18(a6), d0
  00129A  6000f236             bra.w    loc_04D2

JT327:
  00129E  4e56ffcc             link.w   a6, #$ffcc
  0012A2  2d4efffc             move.l   a6, -$4(a6)
  0012A6  4ebaf202             jsr      JT329(pc)
  0012AA  2d40fff4             move.l   d0, -$c(a6)
  0012AE  2e2efff4             move.l   -$c(a6), d7
  0012B2  6700000a             beq.w    loc_12BE
  0012B6  202efff4             move.l   -$c(a6), d0

loc_12BA:
  0012BA  4e5e                 unlk     a6
  0012BC  4e75                 rts

loc_12BE:
  0012BE  3e2deda4             move.w   -$125c(a5), d7
  0012C2  67000008             beq.w    loc_12CC
  0012C6  700d                 moveq    #$d, d0
  0012C8  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69

loc_12CC:
  0012CC  4280                 clr.l    d0
  0012CE  60ea                 bra.b    loc_12BA

JT328:
  0012D0  4e56ffa4             link.w   a6, #$ffa4
  0012D4  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  0012DA  2f06                 move.l   d6, -(a7)
  0012DC  4280                 clr.l    d0
  0012DE  a122                 _NewHandle                               ; trap $A122
  0012E0  2c1f                 move.l   (a7)+, d6
  0012E2  2d48ffd0             move.l   a0, -$30(a6)
  0012E6  42aeffe0             clr.l    -$20(a6)
  0012EA  206effec             movea.l  -$14(a6), a0
  0012EE  d1eefff0             adda.l   -$10(a6), a0
  0012F2  2d48ffe8             move.l   a0, -$18(a6)

loc_12F6:
  0012F6  206effec             movea.l  -$14(a6), a0
  0012FA  b1eeffe8             cmpa.l   -$18(a6), a0
  0012FE  6400024c             bcc.w    loc_154C
  001302  52aeffec             addq.l   #$1, -$14(a6)
  001306  206effec             movea.l  -$14(a6), a0
  00130A  1028ffff             move.b   -$1(a0), d0
  00130E  0280000000ff         andi.l   #$ff, d0
  001314  2c00                 move.l   d0, d6
  001316  0c8600000026         cmpi.l   #$26, d6
  00131C  6706                 beq.b    loc_1324
  00131E  0c8600000025         cmpi.l   #$25, d6

loc_1324:
  001324  6600002e             bne.w    loc_1354
  001328  206effec             movea.l  -$14(a6), a0
  00132C  0c100026             cmpi.b   #$26, (a0)
  001330  6708                 beq.b    loc_133A
  001332  206effec             movea.l  -$14(a6), a0
  001336  0c100025             cmpi.b   #$25, (a0)

loc_133A:
  00133A  66000018             bne.w    loc_1354
  00133E  2f06                 move.l   d6, -(a7)
  001340  7020                 moveq    #$20, d0
  001342  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  001346  2c1f                 move.l   (a7)+, d6
  001348  2e2efff4             move.l   -$c(a6), d7
  00134C  6f000006             ble.w    loc_1354
  001350  52aeffe0             addq.l   #$1, -$20(a6)

loc_1354:
  001354  0c8600000040         cmpi.l   #$40, d6
  00135A  6706                 beq.b    loc_1362
  00135C  0c8600000026         cmpi.l   #$26, d6

loc_1362:
  001362  6706                 beq.b    loc_136A
  001364  0c8600000083         cmpi.l   #$83, d6

loc_136A:
  00136A  6706                 beq.b    loc_1372
  00136C  0c8600000084         cmpi.l   #$84, d6

loc_1372:
  001372  66000006             bne.w    loc_137A
  001376  6000ff7e             bra.w    loc_12F6

loc_137A:
  00137A  0c86000000c7         cmpi.l   #$c7, d6
  001380  66000028             bne.w    loc_13AA
  001384  206effec             movea.l  -$14(a6), a0
  001388  b1eeffe8             cmpa.l   -$18(a6), a0
  00138C  65000006             bcs.w    loc_1394
  001390  6000ff64             bra.w    loc_12F6

loc_1394:
  001394  2f06                 move.l   d6, -(a7)
  001396  7020                 moveq    #$20, d0
  001398  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00139C  2c1f                 move.l   (a7)+, d6
  00139E  2e2efff4             move.l   -$c(a6), d7
  0013A2  6f000006             ble.w    loc_13AA
  0013A6  52aeffe0             addq.l   #$1, -$20(a6)

loc_13AA:
  0013AA  0c8600000025         cmpi.l   #$25, d6
  0013B0  67000022             beq.w    loc_13D4
  0013B4  2f06                 move.l   d6, -(a7)
  0013B6  202effa0             move.l   -$60(a6), d0
  0013BA  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0013BE  2c1f                 move.l   (a7)+, d6
  0013C0  2e2efff4             move.l   -$c(a6), d7
  0013C4  6f00000a             ble.w    loc_13D0
  0013C8  53aefff4             subq.l   #$1, -$c(a6)
  0013CC  52aeffe0             addq.l   #$1, -$20(a6)

loc_13D0:
  0013D0  6000ff24             bra.w    loc_12F6

loc_13D4:
  0013D4  206effec             movea.l  -$14(a6), a0
  0013D8  2d50ffd4             move.l   (a0), -$2c(a6)
  0013DC  206effd4             movea.l  -$2c(a6), a0
  0013E0  2050                 movea.l  (a0), a0
  0013E2  0c280001000c         cmpi.b   #$1, $c(a0)
  0013E8  6606                 bne.b    loc_13F0
  0013EA  1c3c0001             move.b   #$1, d6
  0013EE  6002                 bra.b    loc_13F2

loc_13F0:
  0013F0  4206                 clr.b    d6

loc_13F2:
  0013F2  4886                 ext.w    d6
  0013F4  48c6                 ext.l    d6
  0013F6  2e06                 move.l   d6, d7
  0013F8  67000018             beq.w    loc_1412
  0013FC  2f06                 move.l   d6, -(a7)
  0013FE  7027                 moveq    #$27, d0
  001400  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  001404  2c1f                 move.l   (a7)+, d6
  001406  2e2efff4             move.l   -$c(a6), d7
  00140A  6f000006             ble.w    loc_1412
  00140E  52aeffe0             addq.l   #$1, -$20(a6)

loc_1412:
  001412  41edf130             lea.l    -$ed0(a5), a0
  001416  302df12e             move.w   -$ed2(a5), d0
  00141A  c1fc019a             muls.w   #$19a, d0
  00141E  d1c0                 adda.l   d0, a0
  001420  2d6800acffdc         move.l   $ac(a0), -$24(a6)
  001426  41edf130             lea.l    -$ed0(a5), a0
  00142A  302df12e             move.w   -$ed2(a5), d0
  00142E  c1fc019a             muls.w   #$19a, d0
  001432  d1c0                 adda.l   d0, a0
  001434  2d6800d0ffcc         move.l   $d0(a0), -$34(a6)
  00143A  41edf130             lea.l    -$ed0(a5), a0
  00143E  302df12e             move.w   -$ed2(a5), d0
  001442  c1fc019a             muls.w   #$19a, d0
  001446  d1c0                 adda.l   d0, a0
  001448  217c0000000600ac     move.l   #$6, $ac(a0)
  001450  41edf130             lea.l    -$ed0(a5), a0
  001454  302df12e             move.w   -$ed2(a5), d0
  001458  c1fc019a             muls.w   #$19a, d0
  00145C  d1c0                 adda.l   d0, a0
  00145E  216effd000d0         move.l   -$30(a6), $d0(a0)
  001464  2f06                 move.l   d6, -(a7)
  001466  202effd4             move.l   -$2c(a6), d0
  00146A  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  00146E  2c1f                 move.l   (a7)+, d6
  001470  2f06                 move.l   d6, -(a7)
  001472  4ebaf036             jsr      JT329(pc)
  001476  2c1f                 move.l   (a7)+, d6
  001478  2d40ffe4             move.l   d0, -$1c(a6)
  00147C  2f06                 move.l   d6, -(a7)
  00147E  486effd4             pea.l    -$2c(a6)
  001482  201f                 move.l   (a7)+, d0
  001484  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  001488  2c1f                 move.l   (a7)+, d6
  00148A  41edf130             lea.l    -$ed0(a5), a0
  00148E  302df12e             move.w   -$ed2(a5), d0
  001492  c1fc019a             muls.w   #$19a, d0
  001496  d1c0                 adda.l   d0, a0
  001498  216effdc00ac         move.l   -$24(a6), $ac(a0)
  00149E  41edf130             lea.l    -$ed0(a5), a0
  0014A2  302df12e             move.w   -$ed2(a5), d0
  0014A6  c1fc019a             muls.w   #$19a, d0
  0014AA  d1c0                 adda.l   d0, a0
  0014AC  216effcc00d0         move.l   -$34(a6), $d0(a0)
  0014B2  2e2effe4             move.l   -$1c(a6), d7
  0014B6  67000014             beq.w    loc_14CC
  0014BA  2f06                 move.l   d6, -(a7)
  0014BC  206effd0             movea.l  -$30(a6), a0
  0014C0  a023                 _DisposeHandle                           ; trap $A023
  0014C2  2c1f                 move.l   (a7)+, d6
  0014C4  202effe0             move.l   -$20(a6), d0

loc_14C8:
  0014C8  4e5e                 unlk     a6
  0014CA  4e75                 rts

loc_14CC:
  0014CC  2f06                 move.l   d6, -(a7)
  0014CE  206effd0             movea.l  -$30(a6), a0
  0014D2  a025                 _GetHandleSize                           ; trap $A025
  0014D4  2c1f                 move.l   (a7)+, d6
  0014D6  2d40ffd8             move.l   d0, -$28(a6)
  0014DA  2f06                 move.l   d6, -(a7)
  0014DC  206effd0             movea.l  -$30(a6), a0
  0014E0  a029                 _HLock                                   ; trap $A029
  0014E2  2c1f                 move.l   (a7)+, d6
  0014E4  2f06                 move.l   d6, -(a7)
  0014E6  206effd0             movea.l  -$30(a6), a0
  0014EA  2010                 move.l   (a0), d0
  0014EC  222effd8             move.l   -$28(a6), d1
  0014F0  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0014F4  2c1f                 move.l   (a7)+, d6
  0014F6  2f06                 move.l   d6, -(a7)
  0014F8  206effd0             movea.l  -$30(a6), a0
  0014FC  a02a                 _HUnlock                                 ; trap $A02A
  0014FE  2c1f                 move.l   (a7)+, d6
  001500  2f06                 move.l   d6, -(a7)
  001502  206effd0             movea.l  -$30(a6), a0
  001506  4280                 clr.l    d0
  001508  a024                 _SetHandleSize                           ; trap $A024
  00150A  2c1f                 move.l   (a7)+, d6
  00150C  2e2efff4             move.l   -$c(a6), d7
  001510  6f00000a             ble.w    loc_151C
  001514  202effd8             move.l   -$28(a6), d0
  001518  d1aeffe0             add.l    d0, -$20(a6)

loc_151C:
  00151C  2e06                 move.l   d6, d7
  00151E  67000018             beq.w    loc_1538
  001522  2f06                 move.l   d6, -(a7)
  001524  7027                 moveq    #$27, d0
  001526  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00152A  2c1f                 move.l   (a7)+, d6
  00152C  2e2efff4             move.l   -$c(a6), d7
  001530  6f000006             ble.w    loc_1538
  001534  52aeffe0             addq.l   #$1, -$20(a6)

loc_1538:
  001538  5aaeffec             addq.l   #$5, -$14(a6)
  00153C  2e2efff4             move.l   -$c(a6), d7
  001540  6f000006             ble.w    loc_1548
  001544  5daefff4             subq.l   #$6, -$c(a6)

loc_1548:
  001548  6000fdac             bra.w    loc_12F6

loc_154C:
  00154C  2f06                 move.l   d6, -(a7)
  00154E  206effd0             movea.l  -$30(a6), a0
  001552  a023                 _DisposeHandle                           ; trap $A023
  001554  2c1f                 move.l   (a7)+, d6
  001556  202effe0             move.l   -$20(a6), d0
  00155A  6000ff6c             bra.w    loc_14C8

sub_155E:
  00155E  4e56ffb8             link.w   a6, #$ffb8
  001562  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001568  41fa00ea             lea.l    $1654(pc), a0
  00156C  2008                 move.l   a0, d0
  00156E  720f                 moveq    #$f, d1
  001570  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  001574  206efff4             movea.l  -$c(a6), a0
  001578  a029                 _HLock                                   ; trap $A029
  00157A  206efff4             movea.l  -$c(a6), a0
  00157E  2d50fff0             move.l   (a0), -$10(a6)
  001582  206efff0             movea.l  -$10(a6), a0
  001586  2d680010ffec         move.l   $10(a0), -$14(a6)
  00158C  206efff0             movea.l  -$10(a6), a0
  001590  d1fc00000014         adda.l   #$14, a0
  001596  2d48ffe4             move.l   a0, -$1c(a6)

loc_159A:
  00159A  53aeffec             subq.l   #$1, -$14(a6)
  00159E  202effec             move.l   -$14(a6), d0
  0015A2  5280                 addq.l   #$1, d0
  0015A4  4a80                 tst.l    d0
  0015A6  67000076             beq.w    loc_161E
  0015AA  206effe4             movea.l  -$1c(a6), a0
  0015AE  2050                 movea.l  (a0), a0
  0015B0  a029                 _HLock                                   ; trap $A029
  0015B2  206effe4             movea.l  -$1c(a6), a0
  0015B6  2050                 movea.l  (a0), a0
  0015B8  2d50ffe0             move.l   (a0), -$20(a6)
  0015BC  206effe0             movea.l  -$20(a6), a0
  0015C0  20680008             movea.l  $8(a0), a0
  0015C4  a029                 _HLock                                   ; trap $A029
  0015C6  206effe0             movea.l  -$20(a6), a0
  0015CA  20680008             movea.l  $8(a0), a0
  0015CE  a025                 _GetHandleSize                           ; trap $A025
  0015D0  2200                 move.l   d0, d1
  0015D2  206effe0             movea.l  -$20(a6), a0
  0015D6  20680008             movea.l  $8(a0), a0
  0015DA  2010                 move.l   (a0), d0
  0015DC  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  0015E0  700d                 moveq    #$d, d0
  0015E2  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0015E6  206effe0             movea.l  -$20(a6), a0
  0015EA  20680008             movea.l  $8(a0), a0
  0015EE  a02a                 _HUnlock                                 ; trap $A02A
  0015F0  206effe4             movea.l  -$1c(a6), a0
  0015F4  2050                 movea.l  (a0), a0
  0015F6  a02a                 _HUnlock                                 ; trap $A02A
  0015F8  50aeffe4             addq.l   #$8, -$1c(a6)
  0015FC  4ead002a             jsr      $2a(a5)                         ; -> CODE 1 JT1
  001600  2d40ffe8             move.l   d0, -$18(a6)
  001604  2e2effe8             move.l   -$18(a6), d7
  001608  67000010             beq.w    loc_161A
  00160C  206efff4             movea.l  -$c(a6), a0
  001610  a02a                 _HUnlock                                 ; trap $A02A
  001612  202effe8             move.l   -$18(a6), d0

loc_1616:
  001616  4e5e                 unlk     a6
  001618  4e75                 rts

loc_161A:
  00161A  6000ff7e             bra.w    loc_159A

loc_161E:
  00161E  41fa0044             lea.l    $1664(pc), a0
  001622  2008                 move.l   a0, d0
  001624  720e                 moveq    #$e, d1
  001626  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  00162A  206efff4             movea.l  -$c(a6), a0
  00162E  a02a                 _HUnlock                                 ; trap $A02A
  001630  4280                 clr.l    d0
  001632  60e2                 bra.b    loc_1616
  001634  4e41                 trap     #$1
  001636  4e28                 dc.w $4E28
  001638  0049                 dc.w $0049
  00163A  4e46                 trap     #$6
  00163C  00203100             ori.b    #$0, -(a0)
  001640  20300020             move.l   $20(a0, d0.w), d0
  001644  2020                 move.l   -(a0), d0
  001646  20a90020             move.l   $20(a1), (a0)
  00164A  2020                 move.l   -(a0), d0
  00164C  000d                 dc.w $000D
  00164E  2020                 move.l   -(a0), d0
  001650  2020                 move.l   -(a0), d0
  001652  a900                 _GetFNum                                 ; trap $A900
  001654  5b53                 subq.w   #$5, (a3)
  001656  796d                 dc.w $796D
  001658  626f                 bhi.b    $16c9
  00165A  6c20                 bge.b    $167c
  00165C  7461                 moveq    #$61, d2
  00165E  626c                 bhi.b    $16cc
  001660  655d                 bcs.b    $16bf
  001662  0d00                 btst.l   d6, d0
  001664  5b45                 subq.w   #$5, d5
  001666  6e64                 bgt.b    $16cc
  001668  206f6620             movea.l  $6620(a7), a0
  00166C  7461                 moveq    #$61, d2
  00166E  626c                 bhi.b    $16dc
  001670  655d                 bcs.b    $16cf
  001672  0000                 ori.b    #$aa, d0
