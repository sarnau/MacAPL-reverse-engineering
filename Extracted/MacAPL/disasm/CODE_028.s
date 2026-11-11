; CODE 28  (3150 bytes; first jump-table entry at A5+$0988, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT301:
  000000  4e56ff6c             link.w   a6, #$ff6c
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  42aeffa8             clr.l    -$58(a6)
  00000C  486efff4             pea.l    -$c(a6)
  000010  201f                 move.l   (a7)+, d0
  000012  4281                 clr.l    d1
  000014  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000018  2d40ffe0             move.l   d0, -$20(a6)
  00001C  2e2effe0             move.l   -$20(a6), d7
  000020  6700000a             beq.w    loc_002C
  000024  202effe0             move.l   -$20(a6), d0

loc_0028:
  000028  4e5e                 unlk     a6
  00002A  4e75                 rts

loc_002C:
  00002C  486efff0             pea.l    -$10(a6)
  000030  201f                 move.l   (a7)+, d0
  000032  7201                 moveq    #$1, d1
  000034  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000038  2d40ffe0             move.l   d0, -$20(a6)
  00003C  2e2effe0             move.l   -$20(a6), d7
  000040  67000008             beq.w    loc_004A
  000044  202effe0             move.l   -$20(a6), d0
  000048  60de                 bra.b    loc_0028

loc_004A:
  00004A  206efff4             movea.l  -$c(a6), a0
  00004E  2050                 movea.l  (a0), a0
  000050  0c280001000d         cmpi.b   #$1, $d(a0)
  000056  63000006             bls.w    loc_005E
  00005A  7008                 moveq    #$8, d0
  00005C  60ca                 bra.b    loc_0028

loc_005E:
  00005E  206efff0             movea.l  -$10(a6), a0
  000062  2050                 movea.l  (a0), a0
  000064  1028000d             move.b   $d(a0), d0
  000068  0280000000ff         andi.l   #$ff, d0
  00006E  2d40ffac             move.l   d0, -$54(a6)
  000072  202efff0             move.l   -$10(a6), d0
  000076  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00007A  0c8000000001         cmpi.l   #$1, d0
  000080  6f000016             ble.w    loc_0098
  000084  202efff4             move.l   -$c(a6), d0
  000088  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00008C  b0aeffac             cmp.l    -$54(a6), d0
  000090  67000006             beq.w    loc_0098
  000094  7008                 moveq    #$8, d0
  000096  6090                 bra.b    loc_0028

loc_0098:
  000098  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  00009E  486efff4             pea.l    -$c(a6)
  0000A2  201f                 move.l   (a7)+, d0
  0000A4  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0000A8  2d40ffe0             move.l   d0, -$20(a6)
  0000AC  2e2effe0             move.l   -$20(a6), d7
  0000B0  6700000a             beq.w    loc_00BC
  0000B4  202effe0             move.l   -$20(a6), d0
  0000B8  6000ff6e             bra.w    loc_0028

loc_00BC:
  0000BC  206efff4             movea.l  -$c(a6), a0
  0000C0  a029                 _HLock                                   ; trap $A029
  0000C2  206efff4             movea.l  -$c(a6), a0
  0000C6  2050                 movea.l  (a0), a0
  0000C8  226efff4             movea.l  -$c(a6), a1
  0000CC  2251                 movea.l  (a1), a1
  0000CE  1029000d             move.b   $d(a1), d0
  0000D2  e508                 lsl.b    #$2, d0
  0000D4  024000ff             andi.w   #$ff, d0
  0000D8  02800000ffff         andi.l   #$ffff, d0
  0000DE  d1c0                 adda.l   d0, a0
  0000E0  d1fc00000010         adda.l   #$10, a0
  0000E6  2d48ff94             move.l   a0, -$6c(a6)
  0000EA  2d7c00000001ffdc     move.l   #$1, -$24(a6)
  0000F2  202efff4             move.l   -$c(a6), d0
  0000F6  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0000FA  2d40ffc4             move.l   d0, -$3c(a6)
  0000FE  42aeffd0             clr.l    -$30(a6)

loc_0102:
  000102  202effd0             move.l   -$30(a6), d0
  000106  b0aeffc4             cmp.l    -$3c(a6), d0
  00010A  6c00003a             bge.w    loc_0146
  00010E  206eff94             movea.l  -$6c(a6), a0
  000112  202effd0             move.l   -$30(a6), d0
  000116  e588                 lsl.l    #$2, d0
  000118  d1c0                 adda.l   d0, a0
  00011A  2d50ffcc             move.l   (a0), -$34(a6)
  00011E  2e2effcc             move.l   -$34(a6), d7
  000122  6c00000c             bge.w    loc_0130
  000126  202effcc             move.l   -$34(a6), d0
  00012A  4480                 neg.l    d0
  00012C  2d40ffcc             move.l   d0, -$34(a6)

loc_0130:
  000130  202effcc             move.l   -$34(a6), d0
  000134  222effdc             move.l   -$24(a6), d1
  000138  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00013C  2d41ffdc             move.l   d1, -$24(a6)
  000140  52aeffd0             addq.l   #$1, -$30(a6)
  000144  60bc                 bra.b    loc_0102

loc_0146:
  000146  2d7c00000001ffb0     move.l   #$1, -$50(a6)
  00014E  42aeffd0             clr.l    -$30(a6)

loc_0152:
  000152  202effac             move.l   -$54(a6), d0
  000156  5380                 subq.l   #$1, d0
  000158  b0aeffd0             cmp.l    -$30(a6), d0
  00015C  6f000070             ble.w    loc_01CE
  000160  206eff94             movea.l  -$6c(a6), a0
  000164  202effd0             move.l   -$30(a6), d0
  000168  e588                 lsl.l    #$2, d0
  00016A  d1c0                 adda.l   d0, a0
  00016C  2d50ffcc             move.l   (a0), -$34(a6)
  000170  2e2effcc             move.l   -$34(a6), d7
  000174  6c00000c             bge.w    loc_0182
  000178  202effcc             move.l   -$34(a6), d0
  00017C  4480                 neg.l    d0
  00017E  2d40ffcc             move.l   d0, -$34(a6)

loc_0182:
  000182  206efff0             movea.l  -$10(a6), a0
  000186  2050                 movea.l  (a0), a0
  000188  1e28000d             move.b   $d(a0), d7
  00018C  6714                 beq.b    loc_01A2
  00018E  206efff0             movea.l  -$10(a6), a0
  000192  2050                 movea.l  (a0), a0
  000194  202effd0             move.l   -$30(a6), d0
  000198  e588                 lsl.l    #$2, d0
  00019A  d1c0                 adda.l   d0, a0
  00019C  20280010             move.l   $10(a0), d0
  0001A0  6002                 bra.b    loc_01A4

loc_01A2:
  0001A2  7001                 moveq    #$1, d0

loc_01A4:
  0001A4  2d40ffc8             move.l   d0, -$38(a6)
  0001A8  202effcc             move.l   -$34(a6), d0
  0001AC  b0aeffc8             cmp.l    -$38(a6), d0
  0001B0  6f06                 ble.b    loc_01B8
  0001B2  202effc8             move.l   -$38(a6), d0
  0001B6  6004                 bra.b    loc_01BC

loc_01B8:
  0001B8  202effcc             move.l   -$34(a6), d0

loc_01BC:
  0001BC  222effb0             move.l   -$50(a6), d1
  0001C0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001C4  2d41ffb0             move.l   d1, -$50(a6)
  0001C8  52aeffd0             addq.l   #$1, -$30(a6)
  0001CC  6084                 bra.b    loc_0152

loc_01CE:
  0001CE  202efff4             move.l   -$c(a6), d0
  0001D2  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0001D6  2d40ffbc             move.l   d0, -$44(a6)
  0001DA  2e2effbc             move.l   -$44(a6), d7
  0001DE  6600000e             bne.w    loc_01EE
  0001E2  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  0001EA  4efa0026             jmp      loc_0212(pc)

loc_01EE:
  0001EE  202effbc             move.l   -$44(a6), d0
  0001F2  5380                 subq.l   #$1, d0
  0001F4  206eff94             movea.l  -$6c(a6), a0
  0001F8  e588                 lsl.l    #$2, d0
  0001FA  d1c0                 adda.l   d0, a0
  0001FC  2b50edcc             move.l   (a0), -$1234(a5)
  000200  2e2dedcc             move.l   -$1234(a5), d7
  000204  6c00000c             bge.w    loc_0212
  000208  202dedcc             move.l   -$1234(a5), d0
  00020C  4480                 neg.l    d0
  00020E  2b40edcc             move.l   d0, -$1234(a5)

loc_0212:
  000212  206efff0             movea.l  -$10(a6), a0
  000216  2050                 movea.l  (a0), a0
  000218  1428000c             move.b   $c(a0), d2
  00021C  0282000000ff         andi.l   #$ff, d2
  000222  486effe4             pea.l    -$1c(a6)
  000226  201f                 move.l   (a7)+, d0
  000228  4281                 clr.l    d1
  00022A  262effbc             move.l   -$44(a6), d3
  00022E  282effdc             move.l   -$24(a6), d4
  000232  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000236  2d40ffe0             move.l   d0, -$20(a6)
  00023A  2e2effe0             move.l   -$20(a6), d7
  00023E  67000006             beq.w    loc_0246
  000242  4efa048c             jmp      loc_06D0(pc)

loc_0246:
  000246  206efff0             movea.l  -$10(a6), a0
  00024A  a029                 _HLock                                   ; trap $A029
  00024C  206effe4             movea.l  -$1c(a6), a0
  000250  a029                 _HLock                                   ; trap $A029
  000252  42aeffd0             clr.l    -$30(a6)

loc_0256:
  000256  202effd0             move.l   -$30(a6), d0
  00025A  b0aeffbc             cmp.l    -$44(a6), d0
  00025E  6c00003e             bge.w    loc_029E
  000262  206eff94             movea.l  -$6c(a6), a0
  000266  202effd0             move.l   -$30(a6), d0
  00026A  e588                 lsl.l    #$2, d0
  00026C  d1c0                 adda.l   d0, a0
  00026E  2d50ffcc             move.l   (a0), -$34(a6)
  000272  2e2effcc             move.l   -$34(a6), d7
  000276  6c00000c             bge.w    loc_0284
  00027A  202effcc             move.l   -$34(a6), d0
  00027E  4480                 neg.l    d0
  000280  2d40ffcc             move.l   d0, -$34(a6)

loc_0284:
  000284  206effe4             movea.l  -$1c(a6), a0
  000288  2050                 movea.l  (a0), a0
  00028A  202effd0             move.l   -$30(a6), d0
  00028E  e588                 lsl.l    #$2, d0
  000290  d1c0                 adda.l   d0, a0
  000292  216effcc0010         move.l   -$34(a6), $10(a0)
  000298  52aeffd0             addq.l   #$1, -$30(a6)
  00029C  60b8                 bra.b    loc_0256

loc_029E:
  00029E  2e2effdc             move.l   -$24(a6), d7
  0002A2  66000006             bne.w    loc_02AA
  0002A6  4efa0428             jmp      loc_06D0(pc)

loc_02AA:
  0002AA  206effe4             movea.l  -$1c(a6), a0
  0002AE  2050                 movea.l  (a0), a0
  0002B0  1028000c             move.b   $c(a0), d0
  0002B4  024000ff             andi.w   #$ff, d0
  0002B8  41edfba2             lea.l    -$45e(a5), a0
  0002BC  02800000ffff         andi.l   #$ffff, d0
  0002C2  d1c0                 adda.l   d0, a0
  0002C4  1010                 move.b   (a0), d0
  0002C6  4880                 ext.w    d0
  0002C8  48c0                 ext.l    d0
  0002CA  2d40ffc0             move.l   d0, -$40(a6)
  0002CE  2d6effdcffd0         move.l   -$24(a6), -$30(a6)
  0002D4  206effe4             movea.l  -$1c(a6), a0
  0002D8  2050                 movea.l  (a0), a0
  0002DA  226effe4             movea.l  -$1c(a6), a1
  0002DE  2251                 movea.l  (a1), a1
  0002E0  1029000d             move.b   $d(a1), d0
  0002E4  e508                 lsl.b    #$2, d0
  0002E6  024000ff             andi.w   #$ff, d0
  0002EA  02800000ffff         andi.l   #$ffff, d0
  0002F0  d1c0                 adda.l   d0, a0
  0002F2  d1fc00000010         adda.l   #$10, a0
  0002F8  2d48ff98             move.l   a0, -$68(a6)
  0002FC  206efff0             movea.l  -$10(a6), a0
  000300  2050                 movea.l  (a0), a0
  000302  1028000c             move.b   $c(a0), d0
  000306  4efa00ee             jmp      loc_03F6(pc)

loc_030A:
  00030A  53aeffd0             subq.l   #$1, -$30(a6)
  00030E  202effd0             move.l   -$30(a6), d0
  000312  5280                 addq.l   #$1, d0
  000314  4a80                 tst.l    d0
  000316  6700000e             beq.w    loc_0326
  00031A  206eff98             movea.l  -$68(a6), a0
  00031E  4290                 clr.l    (a0)
  000320  58aeff98             addq.l   #$4, -$68(a6)
  000324  60e4                 bra.b    loc_030A

loc_0326:
  000326  4efa0104             jmp      loc_042C(pc)

loc_032A:
  00032A  53aeffd0             subq.l   #$1, -$30(a6)
  00032E  202effd0             move.l   -$30(a6), d0
  000332  5280                 addq.l   #$1, d0
  000334  4a80                 tst.l    d0
  000336  6700000e             beq.w    loc_0346
  00033A  206eff98             movea.l  -$68(a6), a0
  00033E  4210                 clr.b    (a0)
  000340  52aeff98             addq.l   #$1, -$68(a6)
  000344  60e4                 bra.b    loc_032A

loc_0346:
  000346  4efa00e4             jmp      loc_042C(pc)

loc_034A:
  00034A  53aeffd0             subq.l   #$1, -$30(a6)
  00034E  202effd0             move.l   -$30(a6), d0
  000352  5280                 addq.l   #$1, d0
  000354  4a80                 tst.l    d0
  000356  67000020             beq.w    loc_0378
  00035A  206eff98             movea.l  -$68(a6), a0
  00035E  20ba08e4             move.l   $c44(pc), (a0)
  000362  217a08e40004         move.l   $c48(pc), $4(a0)
  000368  317a08e20008         move.w   $c4c(pc), $8(a0)
  00036E  06ae0000000aff98     addi.l   #$a, -$68(a6)
  000376  60d2                 bra.b    loc_034A

loc_0378:
  000378  4efa00b2             jmp      loc_042C(pc)

loc_037C:
  00037C  53aeffd0             subq.l   #$1, -$30(a6)
  000380  202effd0             move.l   -$30(a6), d0
  000384  5280                 addq.l   #$1, d0
  000386  4a80                 tst.l    d0
  000388  67000010             beq.w    loc_039A
  00038C  206eff98             movea.l  -$68(a6), a0
  000390  10bc0020             move.b   #$20, (a0)
  000394  52aeff98             addq.l   #$1, -$68(a6)
  000398  60e2                 bra.b    loc_037C

loc_039A:
  00039A  4efa0090             jmp      loc_042C(pc)
  00039E  defcff94             adda.w   #$ff94, a7
  0003A2  2d7cffffffffffa8     move.l   #$ffffffff, -$58(a6)
  0003AA  206eff98             movea.l  -$68(a6), a0
  0003AE  226eff98             movea.l  -$68(a6), a1
  0003B2  d1fc0000000e         adda.l   #$e, a0
  0003B8  2288                 move.l   a0, (a1)
  0003BA  486eff00             pea.l    -$100(a6)
  0003BE  a86f                 _OpenPort                                ; trap $A86F
  0003C0  2f2eff98             move.l   -$68(a6), -(a7)
  0003C4  a875                 _SetPortBits                             ; trap $A875
  0003C6  486eff10             pea.l    -$f0(a6)
  0003CA  a8a3                 _EraseRect                               ; trap $A8A3
  0003CC  486eff00             pea.l    -$100(a6)
  0003D0  a87d                 _ClosePort                               ; trap $A87D
  0003D2  defc006c             adda.w   #$6c, a7
  0003D6  4efa0054             jmp      loc_042C(pc)
  0003DA  2d7c00000011ffe0     move.l   #$11, -$20(a6)
  0003E2  4efa02ec             jmp      loc_06D0(pc)

loc_03E6:
  0003E6  2d7c0000000cffe0     move.l   #$c, -$20(a6)
  0003EE  4efa02e0             jmp      loc_06D0(pc)
  0003F2  4efa0038             jmp      loc_042C(pc)

loc_03F6:
  0003F6  024000ff             andi.w   #$ff, d0
  0003FA  0640ffff             addi.w   #$ffff, d0
  0003FE  0c40000d             cmpi.w   #$d, d0
  000402  62e2                 bhi.b    loc_03E6
  000404  e348                 lsl.w    #$1, d0
  000406  303b0006             move.w   $40e(pc, d0.w), d0
  00040A  4efb0002             jmp      $40e(pc, d0.w)
  00040E  ff6e                 dc.w     $ff6e
  000410  fefc                 dc.w     $fefc
  000412  ff3c                 dc.w     $ff3c
  000414  ff1c                 dc.w     $ff1c
  000416  ffd8                 dc.w     $ffd8
  000418  ffcc                 dc.w     $ffcc
  00041A  ffd8                 dc.w     $ffd8
  00041C  ffd8                 dc.w     $ffd8
  00041E  ffd8                 dc.w     $ffd8
  000420  ffd8                 dc.w     $ffd8
  000422  ffd8                 dc.w     $ffd8
  000424  ffd8                 dc.w     $ffd8
  000426  ff90                 dc.w     $ff90
  000428  ff90                 dc.w     $ff90
  00042A  60ba                 bra.b    loc_03E6

loc_042C:
  00042C  42aeffc8             clr.l    -$38(a6)
  000430  42aeffcc             clr.l    -$34(a6)

loc_0434:
  000434  202effcc             move.l   -$34(a6), d0
  000438  b0aeffbc             cmp.l    -$44(a6), d0
  00043C  6c00009e             bge.w    loc_04DC
  000440  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  000448  202effcc             move.l   -$34(a6), d0
  00044C  5280                 addq.l   #$1, d0
  00044E  2d40ffd0             move.l   d0, -$30(a6)

loc_0452:
  000452  202effd0             move.l   -$30(a6), d0
  000456  b0aeffbc             cmp.l    -$44(a6), d0
  00045A  6c000026             bge.w    loc_0482
  00045E  206efff0             movea.l  -$10(a6), a0
  000462  2050                 movea.l  (a0), a0
  000464  202effd0             move.l   -$30(a6), d0
  000468  e588                 lsl.l    #$2, d0
  00046A  d1c0                 adda.l   d0, a0
  00046C  20280010             move.l   $10(a0), d0
  000470  222effd4             move.l   -$2c(a6), d1
  000474  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000478  2d41ffd4             move.l   d1, -$2c(a6)
  00047C  52aeffd0             addq.l   #$1, -$30(a6)
  000480  60d0                 bra.b    loc_0452

loc_0482:
  000482  206eff94             movea.l  -$6c(a6), a0
  000486  202effcc             move.l   -$34(a6), d0
  00048A  e588                 lsl.l    #$2, d0
  00048C  d1c0                 adda.l   d0, a0
  00048E  2d50ffd0             move.l   (a0), -$30(a6)
  000492  2e2effd0             move.l   -$30(a6), d7
  000496  6d000006             blt.w    loc_049E
  00049A  4efa0038             jmp      loc_04D4(pc)

loc_049E:
  00049E  206efff0             movea.l  -$10(a6), a0
  0004A2  2050                 movea.l  (a0), a0
  0004A4  1e28000d             move.b   $d(a0), d7
  0004A8  6714                 beq.b    loc_04BE
  0004AA  206efff0             movea.l  -$10(a6), a0
  0004AE  2050                 movea.l  (a0), a0
  0004B0  202effcc             move.l   -$34(a6), d0
  0004B4  e588                 lsl.l    #$2, d0
  0004B6  d1c0                 adda.l   d0, a0
  0004B8  20280010             move.l   $10(a0), d0
  0004BC  6002                 bra.b    loc_04C0

loc_04BE:
  0004BE  7001                 moveq    #$1, d0

loc_04C0:
  0004C0  222effd0             move.l   -$30(a6), d1
  0004C4  d280                 add.l    d0, d1
  0004C6  202effd4             move.l   -$2c(a6), d0
  0004CA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0004CE  2001                 move.l   d1, d0
  0004D0  d1aeffc8             add.l    d0, -$38(a6)

loc_04D4:
  0004D4  52aeffcc             addq.l   #$1, -$34(a6)
  0004D8  6000ff5a             bra.w    loc_0434

loc_04DC:
  0004DC  206effe4             movea.l  -$1c(a6), a0
  0004E0  2050                 movea.l  (a0), a0
  0004E2  202effbc             move.l   -$44(a6), d0
  0004E6  5380                 subq.l   #$1, d0
  0004E8  e588                 lsl.l    #$2, d0
  0004EA  d1c0                 adda.l   d0, a0
  0004EC  2d680010ffb8         move.l   $10(a0), -$48(a6)
  0004F2  206efff0             movea.l  -$10(a6), a0
  0004F6  2050                 movea.l  (a0), a0
  0004F8  1e28000d             move.b   $d(a0), d7
  0004FC  6716                 beq.b    loc_0514
  0004FE  206efff0             movea.l  -$10(a6), a0
  000502  2050                 movea.l  (a0), a0
  000504  202effbc             move.l   -$44(a6), d0
  000508  5380                 subq.l   #$1, d0
  00050A  e588                 lsl.l    #$2, d0
  00050C  d1c0                 adda.l   d0, a0
  00050E  20280010             move.l   $10(a0), d0
  000512  6002                 bra.b    loc_0516

loc_0514:
  000514  7001                 moveq    #$1, d0

loc_0516:
  000516  2d40ffd0             move.l   d0, -$30(a6)
  00051A  202effd0             move.l   -$30(a6), d0
  00051E  90aeffb8             sub.l    -$48(a6), d0
  000522  2d40ffb4             move.l   d0, -$4c(a6)
  000526  202effb8             move.l   -$48(a6), d0
  00052A  b0aeffd0             cmp.l    -$30(a6), d0
  00052E  6f000008             ble.w    loc_0538
  000532  2d6effd0ffb8         move.l   -$30(a6), -$48(a6)

loc_0538:
  000538  202effc0             move.l   -$40(a6), d0
  00053C  222effb8             move.l   -$48(a6), d1
  000540  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000544  2d41ffb8             move.l   d1, -$48(a6)
  000548  202effc0             move.l   -$40(a6), d0
  00054C  222effb4             move.l   -$4c(a6), d1
  000550  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000554  2d41ffb4             move.l   d1, -$4c(a6)
  000558  206effe4             movea.l  -$1c(a6), a0
  00055C  2050                 movea.l  (a0), a0
  00055E  226effe4             movea.l  -$1c(a6), a1
  000562  2251                 movea.l  (a1), a1
  000564  1029000d             move.b   $d(a1), d0
  000568  e508                 lsl.b    #$2, d0
  00056A  024000ff             andi.w   #$ff, d0
  00056E  02800000ffff         andi.l   #$ffff, d0
  000574  d1c0                 adda.l   d0, a0
  000576  d1fc00000010         adda.l   #$10, a0
  00057C  2d48ff98             move.l   a0, -$68(a6)
  000580  206efff0             movea.l  -$10(a6), a0
  000584  2050                 movea.l  (a0), a0
  000586  226efff0             movea.l  -$10(a6), a1
  00058A  2251                 movea.l  (a1), a1
  00058C  1029000d             move.b   $d(a1), d0
  000590  e508                 lsl.b    #$2, d0
  000592  024000ff             andi.w   #$ff, d0
  000596  02800000ffff         andi.l   #$ffff, d0
  00059C  d1c0                 adda.l   d0, a0
  00059E  d1fc00000010         adda.l   #$10, a0
  0005A4  2d48ff9c             move.l   a0, -$64(a6)
  0005A8  2e2effa8             move.l   -$58(a6), d7
  0005AC  66000080             bne.w    loc_062E
  0005B0  2e2effc8             move.l   -$38(a6), d7
  0005B4  6c000018             bge.w    loc_05CE
  0005B8  202effc8             move.l   -$38(a6), d0
  0005BC  4480                 neg.l    d0
  0005BE  222effc0             move.l   -$40(a6), d1
  0005C2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005C6  d3aeff98             add.l    d1, -$68(a6)
  0005CA  42aeffc8             clr.l    -$38(a6)

loc_05CE:
  0005CE  202effc0             move.l   -$40(a6), d0
  0005D2  222effc8             move.l   -$38(a6), d1
  0005D6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005DA  d3aeff9c             add.l    d1, -$64(a6)

loc_05DE:
  0005DE  53aeffb0             subq.l   #$1, -$50(a6)
  0005E2  202effb0             move.l   -$50(a6), d0
  0005E6  5280                 addq.l   #$1, d0
  0005E8  4a80                 tst.l    d0
  0005EA  6700003e             beq.w    loc_062A
  0005EE  206eff9c             movea.l  -$64(a6), a0
  0005F2  226eff98             movea.l  -$68(a6), a1
  0005F6  202effb8             move.l   -$48(a6), d0
  0005FA  a02e                 _BlockMove                               ; trap $A02E
  0005FC  202effb8             move.l   -$48(a6), d0
  000600  d1aeff9c             add.l    d0, -$64(a6)
  000604  202effb8             move.l   -$48(a6), d0
  000608  d1aeff98             add.l    d0, -$68(a6)
  00060C  2e2effb4             move.l   -$4c(a6), d7
  000610  6f00000e             ble.w    loc_0620
  000614  202effb4             move.l   -$4c(a6), d0
  000618  d1aeff9c             add.l    d0, -$64(a6)
  00061C  4efa000a             jmp      loc_0628(pc)

loc_0620:
  000620  202effb4             move.l   -$4c(a6), d0
  000624  91aeff98             sub.l    d0, -$68(a6)

loc_0628:
  000628  60b4                 bra.b    loc_05DE

loc_062A:
  00062A  4efa00a4             jmp      loc_06D0(pc)

loc_062E:
  00062E  2e2effc8             move.l   -$38(a6), d7
  000632  6c00001c             bge.w    loc_0650
  000636  202effc8             move.l   -$38(a6), d0
  00063A  4480                 neg.l    d0
  00063C  222effc0             move.l   -$40(a6), d1
  000640  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000644  2d41ffa4             move.l   d1, -$5c(a6)
  000648  42aeffc8             clr.l    -$38(a6)
  00064C  4efa0006             jmp      loc_0654(pc)

loc_0650:
  000650  42aeffa4             clr.l    -$5c(a6)

loc_0654:
  000654  202effc0             move.l   -$40(a6), d0
  000658  222effc8             move.l   -$38(a6), d1
  00065C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000660  2d41ffa0             move.l   d1, -$60(a6)

loc_0664:
  000664  53aeffb0             subq.l   #$1, -$50(a6)
  000668  202effb0             move.l   -$50(a6), d0
  00066C  5280                 addq.l   #$1, d0
  00066E  4a80                 tst.l    d0
  000670  6700005e             beq.w    loc_06D0
  000674  2d6effb8ffd4         move.l   -$48(a6), -$2c(a6)

loc_067A:
  00067A  53aeffd4             subq.l   #$1, -$2c(a6)
  00067E  202effd4             move.l   -$2c(a6), d0
  000682  5280                 addq.l   #$1, d0
  000684  4a80                 tst.l    d0
  000686  6700002a             beq.w    loc_06B2
  00068A  52aeffa0             addq.l   #$1, -$60(a6)
  00068E  222effa0             move.l   -$60(a6), d1
  000692  5381                 subq.l   #$1, d1
  000694  202eff9c             move.l   -$64(a6), d0
  000698  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00069C  2400                 move.l   d0, d2
  00069E  52aeffa4             addq.l   #$1, -$5c(a6)
  0006A2  222effa4             move.l   -$5c(a6), d1
  0006A6  5381                 subq.l   #$1, d1
  0006A8  202eff98             move.l   -$68(a6), d0
  0006AC  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  0006B0  60c8                 bra.b    loc_067A

loc_06B2:
  0006B2  2e2effb4             move.l   -$4c(a6), d7
  0006B6  6f00000e             ble.w    loc_06C6
  0006BA  202effb4             move.l   -$4c(a6), d0
  0006BE  d1aeffa0             add.l    d0, -$60(a6)
  0006C2  4efa000a             jmp      loc_06CE(pc)

loc_06C6:
  0006C6  202effb4             move.l   -$4c(a6), d0
  0006CA  91aeffa4             sub.l    d0, -$5c(a6)

loc_06CE:
  0006CE  6094                 bra.b    loc_0664

loc_06D0:
  0006D0  206efff4             movea.l  -$c(a6), a0
  0006D4  a02a                 _HUnlock                                 ; trap $A02A
  0006D6  206efff0             movea.l  -$10(a6), a0
  0006DA  a02a                 _HUnlock                                 ; trap $A02A
  0006DC  206effe4             movea.l  -$1c(a6), a0
  0006E0  a02a                 _HUnlock                                 ; trap $A02A
  0006E2  206efff4             movea.l  -$c(a6), a0
  0006E6  b1eeffec             cmpa.l   -$14(a6), a0
  0006EA  6700000a             beq.w    loc_06F6
  0006EE  202efff4             move.l   -$c(a6), d0
  0006F2  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_06F6:
  0006F6  2e2effe0             move.l   -$20(a6), d7
  0006FA  660c                 bne.b    loc_0708
  0006FC  2e2effe4             move.l   -$1c(a6), d7
  000700  6706                 beq.b    loc_0708
  000702  103c0001             move.b   #$1, d0
  000706  6002                 bra.b    loc_070A

loc_0708:
  000708  4200                 clr.b    d0

loc_070A:
  00070A  4a00                 tst.b    d0
  00070C  67000016             beq.w    loc_0724
  000710  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000714  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000718  202effe4             move.l   -$1c(a6), d0
  00071C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000720  2d40ffe0             move.l   d0, -$20(a6)

loc_0724:
  000724  202effe0             move.l   -$20(a6), d0
  000728  6000f8fe             bra.w    loc_0028

JT302:
  00072C  4e56ff70             link.w   a6, #$ff70
  000730  2d4efffc             move.l   a6, -$4(a6)
  000734  486efff4             pea.l    -$c(a6)
  000738  201f                 move.l   (a7)+, d0
  00073A  4281                 clr.l    d1
  00073C  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000740  2d40ffe0             move.l   d0, -$20(a6)
  000744  2e2effe0             move.l   -$20(a6), d7
  000748  6700000a             beq.w    loc_0754
  00074C  202effe0             move.l   -$20(a6), d0

loc_0750:
  000750  4e5e                 unlk     a6
  000752  4e75                 rts

loc_0754:
  000754  486efff0             pea.l    -$10(a6)
  000758  201f                 move.l   (a7)+, d0
  00075A  7201                 moveq    #$1, d1
  00075C  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000760  2d40ffe0             move.l   d0, -$20(a6)
  000764  2e2effe0             move.l   -$20(a6), d7
  000768  67000008             beq.w    loc_0772
  00076C  202effe0             move.l   -$20(a6), d0
  000770  60de                 bra.b    loc_0750

loc_0772:
  000772  206efff4             movea.l  -$c(a6), a0
  000776  2050                 movea.l  (a0), a0
  000778  0c280001000d         cmpi.b   #$1, $d(a0)
  00077E  63000006             bls.w    loc_0786
  000782  7008                 moveq    #$8, d0
  000784  60ca                 bra.b    loc_0750

loc_0786:
  000786  202efff4             move.l   -$c(a6), d0
  00078A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00078E  206efff0             movea.l  -$10(a6), a0
  000792  2050                 movea.l  (a0), a0
  000794  1228000d             move.b   $d(a0), d1
  000798  0281000000ff         andi.l   #$ff, d1
  00079E  b280                 cmp.l    d0, d1
  0007A0  67000006             beq.w    loc_07A8
  0007A4  7008                 moveq    #$8, d0
  0007A6  60a8                 bra.b    loc_0750

loc_07A8:
  0007A8  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  0007AE  486efff4             pea.l    -$c(a6)
  0007B2  201f                 move.l   (a7)+, d0
  0007B4  4ead0562             jsr      $562(a5)                        ; -> CODE 16 JT168
  0007B8  2d40ffe0             move.l   d0, -$20(a6)
  0007BC  2e2effe0             move.l   -$20(a6), d7
  0007C0  67000008             beq.w    loc_07CA
  0007C4  202effe0             move.l   -$20(a6), d0
  0007C8  6086                 bra.b    loc_0750

loc_07CA:
  0007CA  206efff4             movea.l  -$c(a6), a0
  0007CE  a029                 _HLock                                   ; trap $A029
  0007D0  206efff4             movea.l  -$c(a6), a0
  0007D4  2050                 movea.l  (a0), a0
  0007D6  226efff4             movea.l  -$c(a6), a1
  0007DA  2251                 movea.l  (a1), a1
  0007DC  1029000d             move.b   $d(a1), d0
  0007E0  e508                 lsl.b    #$2, d0
  0007E2  024000ff             andi.w   #$ff, d0
  0007E6  02800000ffff         andi.l   #$ffff, d0
  0007EC  d1c0                 adda.l   d0, a0
  0007EE  d1fc00000010         adda.l   #$10, a0
  0007F4  2d48ffa4             move.l   a0, -$5c(a6)
  0007F8  2d7c00000001ffdc     move.l   #$1, -$24(a6)
  000800  202efff4             move.l   -$c(a6), d0
  000804  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000808  2d40ffc4             move.l   d0, -$3c(a6)
  00080C  42aeffd0             clr.l    -$30(a6)

loc_0810:
  000810  202effd0             move.l   -$30(a6), d0
  000814  b0aeffc4             cmp.l    -$3c(a6), d0
  000818  6c00005e             bge.w    loc_0878
  00081C  58aeffa4             addq.l   #$4, -$5c(a6)
  000820  206effa4             movea.l  -$5c(a6), a0
  000824  2d68fffcffcc         move.l   -$4(a0), -$34(a6)
  00082A  2e2effcc             move.l   -$34(a6), d7
  00082E  6c00000c             bge.w    loc_083C
  000832  202effcc             move.l   -$34(a6), d0
  000836  4480                 neg.l    d0
  000838  2d40ffcc             move.l   d0, -$34(a6)

loc_083C:
  00083C  206efff0             movea.l  -$10(a6), a0
  000840  2050                 movea.l  (a0), a0
  000842  202effd0             move.l   -$30(a6), d0
  000846  e588                 lsl.l    #$2, d0
  000848  d1c0                 adda.l   d0, a0
  00084A  20280010             move.l   $10(a0), d0
  00084E  90aeffcc             sub.l    -$34(a6), d0
  000852  2d40ffcc             move.l   d0, -$34(a6)
  000856  2e2effcc             move.l   -$34(a6), d7
  00085A  6c000006             bge.w    loc_0862
  00085E  42aeffcc             clr.l    -$34(a6)

loc_0862:
  000862  202effcc             move.l   -$34(a6), d0
  000866  222effdc             move.l   -$24(a6), d1
  00086A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00086E  2d41ffdc             move.l   d1, -$24(a6)
  000872  52aeffd0             addq.l   #$1, -$30(a6)
  000876  6098                 bra.b    loc_0810

loc_0878:
  000878  206efff0             movea.l  -$10(a6), a0
  00087C  2050                 movea.l  (a0), a0
  00087E  1028000d             move.b   $d(a0), d0
  000882  0280000000ff         andi.l   #$ff, d0
  000888  2d40ffbc             move.l   d0, -$44(a6)
  00088C  2e2effbc             move.l   -$44(a6), d7
  000890  6600000e             bne.w    loc_08A0
  000894  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  00089C  4efa0008             jmp      loc_08A6(pc)

loc_08A0:
  0008A0  2b6effccedcc         move.l   -$34(a6), -$1234(a5)

loc_08A6:
  0008A6  206efff0             movea.l  -$10(a6), a0
  0008AA  2050                 movea.l  (a0), a0
  0008AC  1428000c             move.b   $c(a0), d2
  0008B0  0282000000ff         andi.l   #$ff, d2
  0008B6  486effe4             pea.l    -$1c(a6)
  0008BA  201f                 move.l   (a7)+, d0
  0008BC  4281                 clr.l    d1
  0008BE  262effbc             move.l   -$44(a6), d3
  0008C2  282effdc             move.l   -$24(a6), d4
  0008C6  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0008CA  2d40ffe0             move.l   d0, -$20(a6)
  0008CE  2e2effe0             move.l   -$20(a6), d7
  0008D2  67000006             beq.w    loc_08DA
  0008D6  4efa0310             jmp      loc_0BE8(pc)

loc_08DA:
  0008DA  206efff0             movea.l  -$10(a6), a0
  0008DE  a029                 _HLock                                   ; trap $A029
  0008E0  206effe4             movea.l  -$1c(a6), a0
  0008E4  a029                 _HLock                                   ; trap $A029
  0008E6  206efff4             movea.l  -$c(a6), a0
  0008EA  2050                 movea.l  (a0), a0
  0008EC  226efff4             movea.l  -$c(a6), a1
  0008F0  2251                 movea.l  (a1), a1
  0008F2  1029000d             move.b   $d(a1), d0
  0008F6  e508                 lsl.b    #$2, d0
  0008F8  024000ff             andi.w   #$ff, d0
  0008FC  02800000ffff         andi.l   #$ffff, d0
  000902  d1c0                 adda.l   d0, a0
  000904  d1fc00000010         adda.l   #$10, a0
  00090A  2d48ffa4             move.l   a0, -$5c(a6)
  00090E  42aeffd0             clr.l    -$30(a6)

loc_0912:
  000912  202effd0             move.l   -$30(a6), d0
  000916  b0aeffc4             cmp.l    -$3c(a6), d0
  00091A  6c000062             bge.w    loc_097E
  00091E  58aeffa4             addq.l   #$4, -$5c(a6)
  000922  206effa4             movea.l  -$5c(a6), a0
  000926  2d68fffcffcc         move.l   -$4(a0), -$34(a6)
  00092C  2e2effcc             move.l   -$34(a6), d7
  000930  6c00000c             bge.w    loc_093E
  000934  202effcc             move.l   -$34(a6), d0
  000938  4480                 neg.l    d0
  00093A  2d40ffcc             move.l   d0, -$34(a6)

loc_093E:
  00093E  206efff0             movea.l  -$10(a6), a0
  000942  2050                 movea.l  (a0), a0
  000944  202effd0             move.l   -$30(a6), d0
  000948  e588                 lsl.l    #$2, d0
  00094A  d1c0                 adda.l   d0, a0
  00094C  20280010             move.l   $10(a0), d0
  000950  90aeffcc             sub.l    -$34(a6), d0
  000954  2d40ffcc             move.l   d0, -$34(a6)
  000958  2e2effcc             move.l   -$34(a6), d7
  00095C  6c000006             bge.w    loc_0964
  000960  42aeffcc             clr.l    -$34(a6)

loc_0964:
  000964  206effe4             movea.l  -$1c(a6), a0
  000968  2050                 movea.l  (a0), a0
  00096A  202effd0             move.l   -$30(a6), d0
  00096E  e588                 lsl.l    #$2, d0
  000970  d1c0                 adda.l   d0, a0
  000972  216effcc0010         move.l   -$34(a6), $10(a0)
  000978  52aeffd0             addq.l   #$1, -$30(a6)
  00097C  6094                 bra.b    loc_0912

loc_097E:
  00097E  2e2effdc             move.l   -$24(a6), d7
  000982  66000006             bne.w    loc_098A
  000986  4efa0260             jmp      loc_0BE8(pc)

loc_098A:
  00098A  206efff4             movea.l  -$c(a6), a0
  00098E  2050                 movea.l  (a0), a0
  000990  226efff4             movea.l  -$c(a6), a1
  000994  2251                 movea.l  (a1), a1
  000996  1029000d             move.b   $d(a1), d0
  00099A  e508                 lsl.b    #$2, d0
  00099C  024000ff             andi.w   #$ff, d0
  0009A0  02800000ffff         andi.l   #$ffff, d0
  0009A6  d1c0                 adda.l   d0, a0
  0009A8  d1fc00000010         adda.l   #$10, a0
  0009AE  2d48ffa4             move.l   a0, -$5c(a6)
  0009B2  42aeffc8             clr.l    -$38(a6)
  0009B6  42aeffcc             clr.l    -$34(a6)

loc_09BA:
  0009BA  202effcc             move.l   -$34(a6), d0
  0009BE  b0aeffbc             cmp.l    -$44(a6), d0
  0009C2  6c00007c             bge.w    loc_0A40
  0009C6  2d7c00000001ffd4     move.l   #$1, -$2c(a6)
  0009CE  202effcc             move.l   -$34(a6), d0
  0009D2  5280                 addq.l   #$1, d0
  0009D4  2d40ffd0             move.l   d0, -$30(a6)

loc_09D8:
  0009D8  202effd0             move.l   -$30(a6), d0
  0009DC  b0aeffbc             cmp.l    -$44(a6), d0
  0009E0  6c000026             bge.w    loc_0A08
  0009E4  206efff0             movea.l  -$10(a6), a0
  0009E8  2050                 movea.l  (a0), a0
  0009EA  202effd0             move.l   -$30(a6), d0
  0009EE  e588                 lsl.l    #$2, d0
  0009F0  d1c0                 adda.l   d0, a0
  0009F2  20280010             move.l   $10(a0), d0
  0009F6  222effd4             move.l   -$2c(a6), d1
  0009FA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0009FE  2d41ffd4             move.l   d1, -$2c(a6)
  000A02  52aeffd0             addq.l   #$1, -$30(a6)
  000A06  60d0                 bra.b    loc_09D8

loc_0A08:
  000A08  206effa4             movea.l  -$5c(a6), a0
  000A0C  202effcc             move.l   -$34(a6), d0
  000A10  e588                 lsl.l    #$2, d0
  000A12  d1c0                 adda.l   d0, a0
  000A14  2e10                 move.l   (a0), d7
  000A16  6f04                 ble.b    loc_0A1C
  000A18  4280                 clr.l    d0
  000A1A  600e                 bra.b    loc_0A2A

loc_0A1C:
  000A1C  206effa4             movea.l  -$5c(a6), a0
  000A20  202effcc             move.l   -$34(a6), d0
  000A24  e588                 lsl.l    #$2, d0
  000A26  d1c0                 adda.l   d0, a0
  000A28  2010                 move.l   (a0), d0

loc_0A2A:
  000A2A  222effd4             move.l   -$2c(a6), d1
  000A2E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000A32  2001                 move.l   d1, d0
  000A34  d1aeffc8             add.l    d0, -$38(a6)
  000A38  52aeffcc             addq.l   #$1, -$34(a6)
  000A3C  6000ff7c             bra.w    loc_09BA

loc_0A40:
  000A40  206effe4             movea.l  -$1c(a6), a0
  000A44  2050                 movea.l  (a0), a0
  000A46  1028000c             move.b   $c(a0), d0
  000A4A  024000ff             andi.w   #$ff, d0
  000A4E  41edfba2             lea.l    -$45e(a5), a0
  000A52  02800000ffff         andi.l   #$ffff, d0
  000A58  d1c0                 adda.l   d0, a0
  000A5A  1010                 move.b   (a0), d0
  000A5C  4880                 ext.w    d0
  000A5E  48c0                 ext.l    d0
  000A60  2d40ffc0             move.l   d0, -$40(a6)
  000A64  206effe4             movea.l  -$1c(a6), a0
  000A68  2050                 movea.l  (a0), a0
  000A6A  202effbc             move.l   -$44(a6), d0
  000A6E  5380                 subq.l   #$1, d0
  000A70  e588                 lsl.l    #$2, d0
  000A72  d1c0                 adda.l   d0, a0
  000A74  2d680010ffb8         move.l   $10(a0), -$48(a6)
  000A7A  202effb8             move.l   -$48(a6), d0
  000A7E  222effdc             move.l   -$24(a6), d1
  000A82  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000A86  2d41ffb0             move.l   d1, -$50(a6)
  000A8A  202effc0             move.l   -$40(a6), d0
  000A8E  222effb8             move.l   -$48(a6), d1
  000A92  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000A96  2d41ffb8             move.l   d1, -$48(a6)
  000A9A  0cae00000001ffbc     cmpi.l   #$1, -$44(a6)
  000AA2  6f000022             ble.w    loc_0AC6
  000AA6  206effe4             movea.l  -$1c(a6), a0
  000AAA  2050                 movea.l  (a0), a0
  000AAC  202effbc             move.l   -$44(a6), d0
  000AB0  5580                 subq.l   #$2, d0
  000AB2  e588                 lsl.l    #$2, d0
  000AB4  d1c0                 adda.l   d0, a0
  000AB6  20280010             move.l   $10(a0), d0
  000ABA  222effc0             move.l   -$40(a6), d1
  000ABE  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  000AC2  2d41ffb4             move.l   d1, -$4c(a6)

loc_0AC6:
  000AC6  206efff0             movea.l  -$10(a6), a0
  000ACA  2050                 movea.l  (a0), a0
  000ACC  226efff0             movea.l  -$10(a6), a1
  000AD0  2251                 movea.l  (a1), a1
  000AD2  1029000d             move.b   $d(a1), d0
  000AD6  e508                 lsl.b    #$2, d0
  000AD8  024000ff             andi.w   #$ff, d0
  000ADC  02800000ffff         andi.l   #$ffff, d0
  000AE2  d1c0                 adda.l   d0, a0
  000AE4  d1fc00000010         adda.l   #$10, a0
  000AEA  2d48ffac             move.l   a0, -$54(a6)
  000AEE  206effe4             movea.l  -$1c(a6), a0
  000AF2  2050                 movea.l  (a0), a0
  000AF4  226effe4             movea.l  -$1c(a6), a1
  000AF8  2251                 movea.l  (a1), a1
  000AFA  1029000d             move.b   $d(a1), d0
  000AFE  e508                 lsl.b    #$2, d0
  000B00  024000ff             andi.w   #$ff, d0
  000B04  02800000ffff         andi.l   #$ffff, d0
  000B0A  d1c0                 adda.l   d0, a0
  000B0C  d1fc00000010         adda.l   #$10, a0
  000B12  2d48ffa8             move.l   a0, -$58(a6)
  000B16  206effe4             movea.l  -$1c(a6), a0
  000B1A  2050                 movea.l  (a0), a0
  000B1C  1028000c             move.b   $c(a0), d0
  000B20  4efa00b6             jmp      loc_0BD8(pc)

loc_0B24:
  000B24  202effc0             move.l   -$40(a6), d0
  000B28  222effc8             move.l   -$38(a6), d1
  000B2C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000B30  d3aeffac             add.l    d1, -$54(a6)

loc_0B34:
  000B34  53aeffb0             subq.l   #$1, -$50(a6)
  000B38  202effb0             move.l   -$50(a6), d0
  000B3C  5280                 addq.l   #$1, d0
  000B3E  4a80                 tst.l    d0
  000B40  67000026             beq.w    loc_0B68
  000B44  206effac             movea.l  -$54(a6), a0
  000B48  226effa8             movea.l  -$58(a6), a1
  000B4C  202effb8             move.l   -$48(a6), d0
  000B50  a02e                 _BlockMove                               ; trap $A02E
  000B52  202effb8             move.l   -$48(a6), d0
  000B56  d0aeffb4             add.l    -$4c(a6), d0
  000B5A  d1aeffac             add.l    d0, -$54(a6)
  000B5E  202effb8             move.l   -$48(a6), d0
  000B62  d1aeffa8             add.l    d0, -$58(a6)
  000B66  60cc                 bra.b    loc_0B34

loc_0B68:
  000B68  4efa007e             jmp      loc_0BE8(pc)

loc_0B6C:
  000B6C  42aeff9c             clr.l    -$64(a6)
  000B70  202effc0             move.l   -$40(a6), d0
  000B74  222effc8             move.l   -$38(a6), d1
  000B78  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000B7C  2d41ffa0             move.l   d1, -$60(a6)

loc_0B80:
  000B80  53aeffb0             subq.l   #$1, -$50(a6)
  000B84  202effb0             move.l   -$50(a6), d0
  000B88  5280                 addq.l   #$1, d0
  000B8A  4a80                 tst.l    d0
  000B8C  67000042             beq.w    loc_0BD0
  000B90  2d6effb8ffd4         move.l   -$48(a6), -$2c(a6)

loc_0B96:
  000B96  53aeffd4             subq.l   #$1, -$2c(a6)
  000B9A  202effd4             move.l   -$2c(a6), d0
  000B9E  5280                 addq.l   #$1, d0
  000BA0  4a80                 tst.l    d0
  000BA2  6700002a             beq.w    loc_0BCE
  000BA6  52aeffa0             addq.l   #$1, -$60(a6)
  000BAA  222effa0             move.l   -$60(a6), d1
  000BAE  5381                 subq.l   #$1, d1
  000BB0  202effac             move.l   -$54(a6), d0
  000BB4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000BB8  2400                 move.l   d0, d2
  000BBA  52aeff9c             addq.l   #$1, -$64(a6)
  000BBE  222eff9c             move.l   -$64(a6), d1
  000BC2  5381                 subq.l   #$1, d1
  000BC4  202effa8             move.l   -$58(a6), d0
  000BC8  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000BCC  60c8                 bra.b    loc_0B96

loc_0BCE:
  000BCE  60b0                 bra.b    loc_0B80

loc_0BD0:
  000BD0  4efa0016             jmp      loc_0BE8(pc)
  000BD4  4efa0012             jmp      loc_0BE8(pc)

loc_0BD8:
  000BD8  0c00000d             cmpi.b   #$d, d0
  000BDC  678e                 beq.b    loc_0B6C
  000BDE  0c00000e             cmpi.b   #$e, d0
  000BE2  6788                 beq.b    loc_0B6C
  000BE4  6000ff3e             bra.w    loc_0B24

loc_0BE8:
  000BE8  206efff4             movea.l  -$c(a6), a0
  000BEC  a02a                 _HUnlock                                 ; trap $A02A
  000BEE  206efff0             movea.l  -$10(a6), a0
  000BF2  a02a                 _HUnlock                                 ; trap $A02A
  000BF4  206effe4             movea.l  -$1c(a6), a0
  000BF8  a02a                 _HUnlock                                 ; trap $A02A
  000BFA  206efff4             movea.l  -$c(a6), a0
  000BFE  b1eeffec             cmpa.l   -$14(a6), a0
  000C02  6700000a             beq.w    loc_0C0E
  000C06  202efff4             move.l   -$c(a6), d0
  000C0A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0C0E:
  000C0E  2e2effe0             move.l   -$20(a6), d7
  000C12  660c                 bne.b    loc_0C20
  000C14  2e2effe4             move.l   -$1c(a6), d7
  000C18  6706                 beq.b    loc_0C20
  000C1A  103c0001             move.b   #$1, d0
  000C1E  6002                 bra.b    loc_0C22

loc_0C20:
  000C20  4200                 clr.b    d0

loc_0C22:
  000C22  4a00                 tst.b    d0
  000C24  67000016             beq.w    loc_0C3C
  000C28  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000C2C  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000C30  202effe4             move.l   -$1c(a6), d0
  000C34  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000C38  2d40ffe0             move.l   d0, -$20(a6)

loc_0C3C:
  000C3C  202effe0             move.l   -$20(a6), d0
  000C40  6000fb0e             bra.w    loc_0750
  000C44  00000000             ori.b    #$0, d0
  000C48  00000000             ori.b    #$0, d0
  000C4C  0000                 ori.b    #$aa, d0
