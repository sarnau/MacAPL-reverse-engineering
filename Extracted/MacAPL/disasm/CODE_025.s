; CODE 25  (3294 bytes; first jump-table entry at A5+$0958, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT295:
  000000  4e56ff46             link.w   a6, #$ff46
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffda             move.l   d0, -$26(a6)
  000018  2e2effda             move.l   -$26(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effda             move.l   -$26(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  206efff4             movea.l  -$c(a6), a0
  00002C  a029                 _HLock                                   ; trap $A029
  00002E  206efff4             movea.l  -$c(a6), a0
  000032  2d50ffec             move.l   (a0), -$14(a6)
  000036  206effec             movea.l  -$14(a6), a0
  00003A  1e28000d             move.b   $d(a0), d7
  00003E  6600001e             bne.w    loc_005E
  000042  2d7c00000001ffce     move.l   #$1, -$32(a6)
  00004A  2d7c00000001ffd2     move.l   #$1, -$2e(a6)
  000052  42aeffde             clr.l    -$22(a6)
  000056  42aeffd6             clr.l    -$2a(a6)
  00005A  4efa006e             jmp      loc_00CA(pc)

loc_005E:
  00005E  202efff4             move.l   -$c(a6), d0
  000062  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000066  4a80                 tst.l    d0
  000068  6600001a             bne.w    loc_0084
  00006C  2d7c00000001ffd6     move.l   #$1, -$2a(a6)
  000074  42aeffce             clr.l    -$32(a6)
  000078  42aeffde             clr.l    -$22(a6)
  00007C  42aeffd2             clr.l    -$2e(a6)
  000080  4efa0048             jmp      loc_00CA(pc)

loc_0084:
  000084  206effec             movea.l  -$14(a6), a0
  000088  1028000d             move.b   $d(a0), d0
  00008C  0280000000ff         andi.l   #$ff, d0
  000092  2d40ffd6             move.l   d0, -$2a(a6)
  000096  206effec             movea.l  -$14(a6), a0
  00009A  202effd6             move.l   -$2a(a6), d0
  00009E  5380                 subq.l   #$1, d0
  0000A0  e588                 lsl.l    #$2, d0
  0000A2  d1c0                 adda.l   d0, a0
  0000A4  2d680010ffde         move.l   $10(a0), -$22(a6)
  0000AA  202efff4             move.l   -$c(a6), d0
  0000AE  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0000B2  2d40ffd2             move.l   d0, -$2e(a6)
  0000B6  202effde             move.l   -$22(a6), d0
  0000BA  222effd2             move.l   -$2e(a6), d1
  0000BE  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0000C2  2d41ffce             move.l   d1, -$32(a6)
  0000C6  53aeffde             subq.l   #$1, -$22(a6)

loc_00CA:
  0000CA  206effec             movea.l  -$14(a6), a0
  0000CE  1028000c             move.b   $c(a0), d0
  0000D2  0280000000ff         andi.l   #$ff, d0
  0000D8  2d40ff96             move.l   d0, -$6a(a6)
  0000DC  2d6eff96ff86         move.l   -$6a(a6), -$7a(a6)
  0000E2  486eff76             pea.l    -$8a(a6)
  0000E6  201f                 move.l   (a7)+, d0
  0000E8  486eff72             pea.l    -$8e(a6)
  0000EC  221f                 move.l   (a7)+, d1
  0000EE  486eff6e             pea.l    -$92(a6)
  0000F2  241f                 move.l   (a7)+, d2
  0000F4  262dedae             move.l   -$1252(a5), d3
  0000F8  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  0000FC  2d40ffda             move.l   d0, -$26(a6)
  000100  2e2effda             move.l   -$26(a6), d7
  000104  67000006             beq.w    loc_010C
  000108  4efa022e             jmp      loc_0338(pc)

loc_010C:
  00010C  2e2effd6             move.l   -$2a(a6), d7
  000110  6600000e             bne.w    loc_0120
  000114  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  00011C  4efa0016             jmp      loc_0134(pc)

loc_0120:
  000120  206effec             movea.l  -$14(a6), a0
  000124  202effd6             move.l   -$2a(a6), d0
  000128  5380                 subq.l   #$1, d0
  00012A  e588                 lsl.l    #$2, d0
  00012C  d1c0                 adda.l   d0, a0
  00012E  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_0134:
  000134  486efff0             pea.l    -$10(a6)
  000138  201f                 move.l   (a7)+, d0
  00013A  4281                 clr.l    d1
  00013C  242eff76             move.l   -$8a(a6), d2
  000140  262effd6             move.l   -$2a(a6), d3
  000144  282effd2             move.l   -$2e(a6), d4
  000148  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00014C  2d40ffda             move.l   d0, -$26(a6)
  000150  2e2effda             move.l   -$26(a6), d7
  000154  67000006             beq.w    loc_015C
  000158  4efa01de             jmp      loc_0338(pc)

loc_015C:
  00015C  42aeffc6             clr.l    -$3a(a6)

loc_0160:
  000160  202effc6             move.l   -$3a(a6), d0
  000164  b0aeffd6             cmp.l    -$2a(a6), d0
  000168  6c000028             bge.w    loc_0192
  00016C  206effec             movea.l  -$14(a6), a0
  000170  202effc6             move.l   -$3a(a6), d0
  000174  e588                 lsl.l    #$2, d0
  000176  d1c0                 adda.l   d0, a0
  000178  226efff0             movea.l  -$10(a6), a1
  00017C  2251                 movea.l  (a1), a1
  00017E  202effc6             move.l   -$3a(a6), d0
  000182  e588                 lsl.l    #$2, d0
  000184  d3c0                 adda.l   d0, a1
  000186  236800100010         move.l   $10(a0), $10(a1)
  00018C  52aeffc6             addq.l   #$1, -$3a(a6)
  000190  60ce                 bra.b    loc_0160

loc_0192:
  000192  206efff0             movea.l  -$10(a6), a0
  000196  a029                 _HLock                                   ; trap $A029
  000198  206efff0             movea.l  -$10(a6), a0
  00019C  2050                 movea.l  (a0), a0
  00019E  226efff0             movea.l  -$10(a6), a1
  0001A2  2251                 movea.l  (a1), a1
  0001A4  1029000d             move.b   $d(a1), d0
  0001A8  e508                 lsl.b    #$2, d0
  0001AA  024000ff             andi.w   #$ff, d0
  0001AE  02800000ffff         andi.l   #$ffff, d0
  0001B4  d1c0                 adda.l   d0, a0
  0001B6  d1fc00000010         adda.l   #$10, a0
  0001BC  2d48ff7a             move.l   a0, -$86(a6)
  0001C0  206effec             movea.l  -$14(a6), a0
  0001C4  226effec             movea.l  -$14(a6), a1
  0001C8  1029000d             move.b   $d(a1), d0
  0001CC  e508                 lsl.b    #$2, d0
  0001CE  024000ff             andi.w   #$ff, d0
  0001D2  02800000ffff         andi.l   #$ffff, d0
  0001D8  d1c0                 adda.l   d0, a0
  0001DA  d1fc00000010         adda.l   #$10, a0
  0001E0  2d48ff8a             move.l   a0, -$76(a6)
  0001E4  202effd2             move.l   -$2e(a6), d0
  0001E8  5380                 subq.l   #$1, d0
  0001EA  2d40ff7e             move.l   d0, -$82(a6)
  0001EE  202efff4             move.l   -$c(a6), d0
  0001F2  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0001F6  5380                 subq.l   #$1, d0
  0001F8  2d40ff8e             move.l   d0, -$72(a6)
  0001FC  42aeff82             clr.l    -$7e(a6)
  000200  42aeffa2             clr.l    -$5e(a6)
  000204  2d7cffffffffff92     move.l   #$ffffffff, -$6e(a6)

loc_020C:
  00020C  53aeffce             subq.l   #$1, -$32(a6)
  000210  202effce             move.l   -$32(a6), d0
  000214  5280                 addq.l   #$1, d0
  000216  4a80                 tst.l    d0
  000218  67000112             beq.w    loc_032C
  00021C  2d7c00000001ffa6     move.l   #$1, -$5a(a6)
  000224  2e2effde             move.l   -$22(a6), d7
  000228  6600003e             bne.w    loc_0268
  00022C  486eff76             pea.l    -$8a(a6)
  000230  201f                 move.l   (a7)+, d0
  000232  4eba0428             jsr      JT297(pc)
  000236  2d40ffda             move.l   d0, -$26(a6)
  00023A  2e2effda             move.l   -$26(a6), d7
  00023E  67000014             beq.w    loc_0254

loc_0242:
  000242  202efff0             move.l   -$10(a6), d0
  000246  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00024A  2f2eff72             move.l   -$8e(a6), -(a7)
  00024E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000250  4efa00e6             jmp      loc_0338(pc)

loc_0254:
  000254  53aeff8e             subq.l   #$1, -$72(a6)
  000258  53aeff7e             subq.l   #$1, -$82(a6)
  00025C  2d7c00000001ffc2     move.l   #$1, -$3e(a6)
  000264  4efa009c             jmp      loc_0302(pc)

loc_0268:
  000268  2d6effdeffc2         move.l   -$22(a6), -$3e(a6)

loc_026E:
  00026E  2e2effc2             move.l   -$3e(a6), d7
  000272  6f00008e             ble.w    loc_0302
  000276  2d6eff8aff9a         move.l   -$76(a6), -$66(a6)
  00027C  2d6eff86ff96         move.l   -$7a(a6), -$6a(a6)
  000282  2d6eff8eff9e         move.l   -$72(a6), -$62(a6)
  000288  53aeff8e             subq.l   #$1, -$72(a6)
  00028C  2d7c00000001ffa6     move.l   #$1, -$5a(a6)
  000294  486eff76             pea.l    -$8a(a6)
  000298  201f                 move.l   (a7)+, d0
  00029A  206eff72             movea.l  -$8e(a6), a0
  00029E  4e90                 jsr      (a0)
  0002A0  2d40ffda             move.l   d0, -$26(a6)
  0002A4  2e2effda             move.l   -$26(a6), d7
  0002A8  67000004             beq.w    loc_02AE
  0002AC  6094                 bra.b    loc_0242

loc_02AE:
  0002AE  202effc2             move.l   -$3e(a6), d0
  0002B2  5380                 subq.l   #$1, d0
  0002B4  2d40ffa6             move.l   d0, -$5a(a6)
  0002B8  2e2effa6             move.l   -$5a(a6), d7
  0002BC  6f000038             ble.w    loc_02F6
  0002C0  53aeff8e             subq.l   #$1, -$72(a6)
  0002C4  2d6eff76ff96         move.l   -$8a(a6), -$6a(a6)
  0002CA  2d6eff7aff9a         move.l   -$86(a6), -$66(a6)
  0002D0  2d6eff7eff9e         move.l   -$82(a6), -$62(a6)
  0002D6  486eff76             pea.l    -$8a(a6)
  0002DA  201f                 move.l   (a7)+, d0
  0002DC  206eff72             movea.l  -$8e(a6), a0
  0002E0  4e90                 jsr      (a0)
  0002E2  2d40ffda             move.l   d0, -$26(a6)
  0002E6  2e2effda             move.l   -$26(a6), d7
  0002EA  67000006             beq.w    loc_02F2
  0002EE  6000ff52             bra.w    loc_0242

loc_02F2:
  0002F2  52aeff8e             addq.l   #$1, -$72(a6)

loc_02F6:
  0002F6  53aeff7e             subq.l   #$1, -$82(a6)
  0002FA  53aeffc2             subq.l   #$1, -$3e(a6)
  0002FE  6000ff6e             bra.w    loc_026E

loc_0302:
  000302  2e2effc2             move.l   -$3e(a6), d7
  000306  66000020             bne.w    loc_0328
  00030A  2d7c00000001ffa6     move.l   #$1, -$5a(a6)
  000312  486eff76             pea.l    -$8a(a6)
  000316  201f                 move.l   (a7)+, d0
  000318  4eba0342             jsr      JT297(pc)
  00031C  2d40ffda             move.l   d0, -$26(a6)
  000320  53aeff8e             subq.l   #$1, -$72(a6)
  000324  53aeff7e             subq.l   #$1, -$82(a6)

loc_0328:
  000328  6000fee2             bra.w    loc_020C

loc_032C:
  00032C  2f2eff72             move.l   -$8e(a6), -(a7)
  000330  a9f1                 _UnloadSeg                               ; trap $A9F1
  000332  206efff0             movea.l  -$10(a6), a0
  000336  a02a                 _HUnlock                                 ; trap $A02A

loc_0338:
  000338  206efff4             movea.l  -$c(a6), a0
  00033C  a02a                 _HUnlock                                 ; trap $A02A
  00033E  2e2effda             move.l   -$26(a6), d7
  000342  66000012             bne.w    loc_0356
  000346  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  00034A  202efff0             move.l   -$10(a6), d0
  00034E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000352  2d40ffda             move.l   d0, -$26(a6)

loc_0356:
  000356  202effda             move.l   -$26(a6), d0
  00035A  6000fcc8             bra.w    loc_0024

JT296:
  00035E  4e56ff4a             link.w   a6, #$ff4a
  000362  2d4efffc             move.l   a6, -$4(a6)
  000366  486efff4             pea.l    -$c(a6)
  00036A  201f                 move.l   (a7)+, d0
  00036C  4281                 clr.l    d1
  00036E  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000372  2d40ffda             move.l   d0, -$26(a6)
  000376  2e2effda             move.l   -$26(a6), d7
  00037A  6700000a             beq.w    loc_0386
  00037E  202effda             move.l   -$26(a6), d0

loc_0382:
  000382  4e5e                 unlk     a6
  000384  4e75                 rts

loc_0386:
  000386  206efff4             movea.l  -$c(a6), a0
  00038A  a029                 _HLock                                   ; trap $A029
  00038C  206efff4             movea.l  -$c(a6), a0
  000390  2d50ffec             move.l   (a0), -$14(a6)
  000394  206effec             movea.l  -$14(a6), a0
  000398  1e28000d             move.b   $d(a0), d7
  00039C  66000016             bne.w    loc_03B4
  0003A0  2d7c00000001ffd2     move.l   #$1, -$2e(a6)
  0003A8  42aeffde             clr.l    -$22(a6)
  0003AC  42aeffd6             clr.l    -$2a(a6)
  0003B0  4efa0066             jmp      loc_0418(pc)

loc_03B4:
  0003B4  202efff4             move.l   -$c(a6), d0
  0003B8  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0003BC  4a80                 tst.l    d0
  0003BE  66000016             bne.w    loc_03D6
  0003C2  2d7c00000001ffd6     move.l   #$1, -$2a(a6)
  0003CA  42aeffde             clr.l    -$22(a6)
  0003CE  42aeffd2             clr.l    -$2e(a6)
  0003D2  4efa0044             jmp      loc_0418(pc)

loc_03D6:
  0003D6  206effec             movea.l  -$14(a6), a0
  0003DA  1028000d             move.b   $d(a0), d0
  0003DE  5300                 subq.b   #$1, d0
  0003E0  0280000000ff         andi.l   #$ff, d0
  0003E6  2d40ffd6             move.l   d0, -$2a(a6)
  0003EA  206effec             movea.l  -$14(a6), a0
  0003EE  202effd6             move.l   -$2a(a6), d0
  0003F2  e588                 lsl.l    #$2, d0
  0003F4  d1c0                 adda.l   d0, a0
  0003F6  2d680010ffde         move.l   $10(a0), -$22(a6)
  0003FC  202efff4             move.l   -$c(a6), d0
  000400  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000404  222effde             move.l   -$22(a6), d1
  000408  c141                 exg.l    d0, d1
  00040A  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  00040E  2001                 move.l   d1, d0
  000410  2d40ffd2             move.l   d0, -$2e(a6)
  000414  53aeffde             subq.l   #$1, -$22(a6)

loc_0418:
  000418  206effec             movea.l  -$14(a6), a0
  00041C  1028000c             move.b   $c(a0), d0
  000420  0280000000ff         andi.l   #$ff, d0
  000426  2d40ff9a             move.l   d0, -$66(a6)
  00042A  2d6eff9aff8a         move.l   -$66(a6), -$76(a6)
  000430  486eff7a             pea.l    -$86(a6)
  000434  201f                 move.l   (a7)+, d0
  000436  486eff76             pea.l    -$8a(a6)
  00043A  221f                 move.l   (a7)+, d1
  00043C  486eff72             pea.l    -$8e(a6)
  000440  241f                 move.l   (a7)+, d2
  000442  262dedae             move.l   -$1252(a5), d3
  000446  4ead033a             jsr      $33a(a5)                        ; -> CODE 8 JT99
  00044A  2d40ffda             move.l   d0, -$26(a6)
  00044E  2e2effda             move.l   -$26(a6), d7
  000452  67000006             beq.w    loc_045A
  000456  4efa01de             jmp      loc_0636(pc)

loc_045A:
  00045A  2e2effd6             move.l   -$2a(a6), d7
  00045E  6600000e             bne.w    loc_046E
  000462  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  00046A  4efa0016             jmp      loc_0482(pc)

loc_046E:
  00046E  206effec             movea.l  -$14(a6), a0
  000472  202effd6             move.l   -$2a(a6), d0
  000476  5380                 subq.l   #$1, d0
  000478  e588                 lsl.l    #$2, d0
  00047A  d1c0                 adda.l   d0, a0
  00047C  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_0482:
  000482  486efff0             pea.l    -$10(a6)
  000486  201f                 move.l   (a7)+, d0
  000488  4281                 clr.l    d1
  00048A  242eff7a             move.l   -$86(a6), d2
  00048E  262effd6             move.l   -$2a(a6), d3
  000492  282effd2             move.l   -$2e(a6), d4
  000496  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00049A  2d40ffda             move.l   d0, -$26(a6)
  00049E  2e2effda             move.l   -$26(a6), d7
  0004A2  67000006             beq.w    loc_04AA
  0004A6  4efa018e             jmp      loc_0636(pc)

loc_04AA:
  0004AA  42aeffc6             clr.l    -$3a(a6)

loc_04AE:
  0004AE  202effc6             move.l   -$3a(a6), d0
  0004B2  b0aeffd6             cmp.l    -$2a(a6), d0
  0004B6  6c000028             bge.w    loc_04E0
  0004BA  206effec             movea.l  -$14(a6), a0
  0004BE  202effc6             move.l   -$3a(a6), d0
  0004C2  e588                 lsl.l    #$2, d0
  0004C4  d1c0                 adda.l   d0, a0
  0004C6  226efff0             movea.l  -$10(a6), a1
  0004CA  2251                 movea.l  (a1), a1
  0004CC  202effc6             move.l   -$3a(a6), d0
  0004D0  e588                 lsl.l    #$2, d0
  0004D2  d3c0                 adda.l   d0, a1
  0004D4  236800100010         move.l   $10(a0), $10(a1)
  0004DA  52aeffc6             addq.l   #$1, -$3a(a6)
  0004DE  60ce                 bra.b    loc_04AE

loc_04E0:
  0004E0  206efff0             movea.l  -$10(a6), a0
  0004E4  a029                 _HLock                                   ; trap $A029
  0004E6  206efff0             movea.l  -$10(a6), a0
  0004EA  2050                 movea.l  (a0), a0
  0004EC  226efff0             movea.l  -$10(a6), a1
  0004F0  2251                 movea.l  (a1), a1
  0004F2  1029000d             move.b   $d(a1), d0
  0004F6  e508                 lsl.b    #$2, d0
  0004F8  024000ff             andi.w   #$ff, d0
  0004FC  02800000ffff         andi.l   #$ffff, d0
  000502  d1c0                 adda.l   d0, a0
  000504  d1fc00000010         adda.l   #$10, a0
  00050A  2d48ff7e             move.l   a0, -$82(a6)
  00050E  206effec             movea.l  -$14(a6), a0
  000512  226effec             movea.l  -$14(a6), a1
  000516  1029000d             move.b   $d(a1), d0
  00051A  e508                 lsl.b    #$2, d0
  00051C  024000ff             andi.w   #$ff, d0
  000520  02800000ffff         andi.l   #$ffff, d0
  000526  d1c0                 adda.l   d0, a0
  000528  d1fc00000010         adda.l   #$10, a0
  00052E  2d48ff8e             move.l   a0, -$72(a6)
  000532  202effd2             move.l   -$2e(a6), d0
  000536  5380                 subq.l   #$1, d0
  000538  2d40ff82             move.l   d0, -$7e(a6)
  00053C  202efff4             move.l   -$c(a6), d0
  000540  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000544  5380                 subq.l   #$1, d0
  000546  2d40ff92             move.l   d0, -$6e(a6)
  00054A  42aeff86             clr.l    -$7a(a6)
  00054E  42aeffa6             clr.l    -$5a(a6)
  000552  2d7cffffffffff96     move.l   #$ffffffff, -$6a(a6)

loc_055A:
  00055A  53aeffd2             subq.l   #$1, -$2e(a6)
  00055E  202effd2             move.l   -$2e(a6), d0
  000562  5280                 addq.l   #$1, d0
  000564  4a80                 tst.l    d0
  000566  670000c2             beq.w    loc_062A
  00056A  2d7c00000001ffaa     move.l   #$1, -$56(a6)
  000572  2e2effde             move.l   -$22(a6), d7
  000576  6600002e             bne.w    loc_05A6
  00057A  486eff7a             pea.l    -$86(a6)
  00057E  201f                 move.l   (a7)+, d0
  000580  4eba00da             jsr      JT297(pc)
  000584  2d40ffda             move.l   d0, -$26(a6)
  000588  2e2effda             move.l   -$26(a6), d7
  00058C  67000014             beq.w    loc_05A2

loc_0590:
  000590  202efff0             move.l   -$10(a6), d0
  000594  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000598  2f2eff76             move.l   -$8a(a6), -(a7)
  00059C  a9f1                 _UnloadSeg                               ; trap $A9F1
  00059E  4efa0096             jmp      loc_0636(pc)

loc_05A2:
  0005A2  4efa007e             jmp      loc_0622(pc)

loc_05A6:
  0005A6  2d6eff8eff9e         move.l   -$72(a6), -$62(a6)
  0005AC  2d6eff92ffa2         move.l   -$6e(a6), -$5e(a6)
  0005B2  2d6eff8aff9a         move.l   -$76(a6), -$66(a6)
  0005B8  53aeff92             subq.l   #$1, -$6e(a6)
  0005BC  486eff7a             pea.l    -$86(a6)
  0005C0  201f                 move.l   (a7)+, d0
  0005C2  206eff76             movea.l  -$8a(a6), a0
  0005C6  4e90                 jsr      (a0)
  0005C8  2d40ffda             move.l   d0, -$26(a6)
  0005CC  2e2effda             move.l   -$26(a6), d7
  0005D0  67000004             beq.w    loc_05D6
  0005D4  60ba                 bra.b    loc_0590

loc_05D6:
  0005D6  202effde             move.l   -$22(a6), d0
  0005DA  5380                 subq.l   #$1, d0
  0005DC  2d40ffaa             move.l   d0, -$56(a6)
  0005E0  2e2effaa             move.l   -$56(a6), d7
  0005E4  6700003c             beq.w    loc_0622
  0005E8  53aeff92             subq.l   #$1, -$6e(a6)
  0005EC  2d6eff7aff9a         move.l   -$86(a6), -$66(a6)
  0005F2  2d6eff7eff9e         move.l   -$82(a6), -$62(a6)
  0005F8  2d6eff82ffa2         move.l   -$7e(a6), -$5e(a6)
  0005FE  486eff7a             pea.l    -$86(a6)
  000602  201f                 move.l   (a7)+, d0
  000604  206eff76             movea.l  -$8a(a6), a0
  000608  4e90                 jsr      (a0)
  00060A  2d40ffda             move.l   d0, -$26(a6)
  00060E  2e2effda             move.l   -$26(a6), d7
  000612  67000006             beq.w    loc_061A
  000616  6000ff78             bra.w    loc_0590

loc_061A:
  00061A  202effaa             move.l   -$56(a6), d0
  00061E  91aeff92             sub.l    d0, -$6e(a6)

loc_0622:
  000622  53aeff82             subq.l   #$1, -$7e(a6)
  000626  6000ff32             bra.w    loc_055A

loc_062A:
  00062A  2f2eff76             move.l   -$8a(a6), -(a7)
  00062E  a9f1                 _UnloadSeg                               ; trap $A9F1
  000630  206efff0             movea.l  -$10(a6), a0
  000634  a02a                 _HUnlock                                 ; trap $A02A

loc_0636:
  000636  206efff4             movea.l  -$c(a6), a0
  00063A  a02a                 _HUnlock                                 ; trap $A02A
  00063C  2e2effda             move.l   -$26(a6), d7
  000640  66000012             bne.w    loc_0654
  000644  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000648  202efff0             move.l   -$10(a6), d0
  00064C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000650  2d40ffda             move.l   d0, -$26(a6)

loc_0654:
  000654  202effda             move.l   -$26(a6), d0
  000658  6000fd28             bra.w    loc_0382

JT297:
  00065C  4e56ffa0             link.w   a6, #$ffa0
  000660  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000666  41edf130             lea.l    -$ed0(a5), a0
  00066A  302df12e             move.w   -$ed2(a5), d0
  00066E  c1fc019a             muls.w   #$19a, d0
  000672  d1c0                 adda.l   d0, a0
  000674  2d680142ffc8         move.l   $142(a0), -$38(a6)
  00067A  2d680146ffcc         move.l   $146(a0), -$34(a6)
  000680  3d68014affd0         move.w   $14a(a0), -$30(a6)
  000686  206efff4             movea.l  -$c(a6), a0
  00068A  2d680030ffe8         move.l   $30(a0), -$18(a6)
  000690  206efff4             movea.l  -$c(a6), a0
  000694  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00069A  206efff4             movea.l  -$c(a6), a0
  00069E  2d680008ffe0         move.l   $8(a0), -$20(a6)

loc_06A4:
  0006A4  206efff4             movea.l  -$c(a6), a0
  0006A8  2010                 move.l   (a0), d0
  0006AA  4efa05d2             jmp      loc_0C7E(pc)

loc_06AE:
  0006AE  206efff4             movea.l  -$c(a6), a0
  0006B2  202effe0             move.l   -$20(a6), d0
  0006B6  e588                 lsl.l    #$2, d0
  0006B8  20680004             movea.l  $4(a0), a0
  0006BC  d1c0                 adda.l   d0, a0
  0006BE  2d48ffec             move.l   a0, -$14(a6)
  0006C2  206efff4             movea.l  -$c(a6), a0
  0006C6  20280010             move.l   $10(a0), d0
  0006CA  4efa0128             jmp      loc_07F4(pc)

loc_06CE:
  0006CE  206efff4             movea.l  -$c(a6), a0
  0006D2  202effe4             move.l   -$1c(a6), d0
  0006D6  e588                 lsl.l    #$2, d0
  0006D8  20680014             movea.l  $14(a0), a0
  0006DC  d1c0                 adda.l   d0, a0
  0006DE  2d48fff0             move.l   a0, -$10(a6)
  0006E2  206efff0             movea.l  -$10(a6), a0
  0006E6  226effec             movea.l  -$14(a6), a1
  0006EA  2290                 move.l   (a0), (a1)
  0006EC  4efa012a             jmp      loc_0818(pc)

loc_06F0:
  0006F0  206efff4             movea.l  -$c(a6), a0
  0006F4  20680014             movea.l  $14(a0), a0
  0006F8  d1eeffe4             adda.l   -$1c(a6), a0
  0006FC  2d48fff0             move.l   a0, -$10(a6)
  000700  206efff0             movea.l  -$10(a6), a0
  000704  226effec             movea.l  -$14(a6), a1
  000708  1010                 move.b   (a0), d0
  00070A  4880                 ext.w    d0
  00070C  48c0                 ext.l    d0
  00070E  2280                 move.l   d0, (a1)
  000710  4efa0106             jmp      loc_0818(pc)

loc_0714:
  000714  206efff4             movea.l  -$c(a6), a0
  000718  700a                 moveq    #$a, d0
  00071A  222effe4             move.l   -$1c(a6), d1
  00071E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000722  20680014             movea.l  $14(a0), a0
  000726  d1c1                 adda.l   d1, a0
  000728  2d48fff0             move.l   a0, -$10(a6)
  00072C  206efff0             movea.l  -$10(a6), a0
  000730  2d50ffd2             move.l   (a0), -$2e(a6)
  000734  2d680004ffd6         move.l   $4(a0), -$2a(a6)
  00073A  3d680008ffda         move.w   $8(a0), -$26(a6)
  000740  41eeffd2             lea.l    -$2e(a6), a0
  000744  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000748  2d40ffdc             move.l   d0, -$24(a6)
  00074C  2d6effd2ffa0         move.l   -$2e(a6), -$60(a6)
  000752  2d6effd6ffa4         move.l   -$2a(a6), -$5c(a6)
  000758  3d6effdaffa8         move.w   -$26(a6), -$58(a6)
  00075E  202effdc             move.l   -$24(a6), d0
  000762  41eeffaa             lea.l    -$56(a6), a0
  000766  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00076A  2f08                 move.l   a0, -(a7)
  00076C  486effa0             pea.l    -$60(a6)
  000770  3f3c0002             move.w   #$2, -(a7)
  000774  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000776  2d6effa0ffd2         move.l   -$60(a6), -$2e(a6)
  00077C  2d6effa4ffd6         move.l   -$5c(a6), -$2a(a6)
  000782  3d6effa8ffda         move.w   -$58(a6), -$26(a6)
  000788  486effc8             pea.l    -$38(a6)
  00078C  486effd2             pea.l    -$2e(a6)
  000790  3f3c000a             move.w   #$a, -(a7)
  000794  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000796  6e1a                 bgt.b    loc_07B2
  000798  41eeffc8             lea.l    -$38(a6), a0
  00079C  43eeffa0             lea.l    -$60(a6), a1
  0007A0  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  0007A4  2f09                 move.l   a1, -(a7)
  0007A6  486effd2             pea.l    -$2e(a6)
  0007AA  3f3c000a             move.w   #$a, -(a7)
  0007AE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0007B0  6406                 bcc.b    loc_07B8

loc_07B2:
  0007B2  103c0001             move.b   #$1, d0
  0007B6  6002                 bra.b    loc_07BA

loc_07B8:
  0007B8  4200                 clr.b    d0

loc_07BA:
  0007BA  4a00                 tst.b    d0
  0007BC  67000008             beq.w    loc_07C6
  0007C0  700c                 moveq    #$c, d0

loc_07C2:
  0007C2  4e5e                 unlk     a6
  0007C4  4e75                 rts

loc_07C6:
  0007C6  206effec             movea.l  -$14(a6), a0
  0007CA  20aeffdc             move.l   -$24(a6), (a0)
  0007CE  4efa0048             jmp      loc_0818(pc)

loc_07D2:
  0007D2  206efff4             movea.l  -$c(a6), a0
  0007D6  20280014             move.l   $14(a0), d0
  0007DA  222effe4             move.l   -$1c(a6), d1
  0007DE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0007E2  206effec             movea.l  -$14(a6), a0
  0007E6  2080                 move.l   d0, (a0)
  0007E8  4efa002e             jmp      loc_0818(pc)

loc_07EC:
  0007EC  700c                 moveq    #$c, d0
  0007EE  60d2                 bra.b    loc_07C2
  0007F0  4efa0026             jmp      loc_0818(pc)

loc_07F4:
  0007F4  0680fffffffe         addi.l   #$fffffffe, d0
  0007FA  6700fed2             beq.w    loc_06CE
  0007FE  5380                 subq.l   #$1, d0
  000800  6700ff12             beq.w    loc_0714
  000804  5380                 subq.l   #$1, d0
  000806  6700fee8             beq.w    loc_06F0
  00080A  048000000009         subi.l   #$9, d0
  000810  67c0                 beq.b    loc_07D2
  000812  5380                 subq.l   #$1, d0
  000814  67bc                 beq.b    loc_07D2
  000816  60d4                 bra.b    loc_07EC

loc_0818:
  000818  4efa048c             jmp      loc_0CA6(pc)

loc_081C:
  00081C  206efff4             movea.l  -$c(a6), a0
  000820  20680004             movea.l  $4(a0), a0
  000824  d1eeffe0             adda.l   -$20(a6), a0
  000828  2d48ffec             move.l   a0, -$14(a6)
  00082C  206efff4             movea.l  -$c(a6), a0
  000830  20280010             move.l   $10(a0), d0
  000834  4efa013e             jmp      loc_0974(pc)

loc_0838:
  000838  206efff4             movea.l  -$c(a6), a0
  00083C  202effe4             move.l   -$1c(a6), d0
  000840  e588                 lsl.l    #$2, d0
  000842  20680014             movea.l  $14(a0), a0
  000846  d1c0                 adda.l   d0, a0
  000848  2d48fff0             move.l   a0, -$10(a6)
  00084C  206efff0             movea.l  -$10(a6), a0
  000850  226effec             movea.l  -$14(a6), a1
  000854  12a80003             move.b   $3(a0), (a1)
  000858  4efa013e             jmp      loc_0998(pc)

loc_085C:
  00085C  206efff4             movea.l  -$c(a6), a0
  000860  20680014             movea.l  $14(a0), a0
  000864  d1eeffe4             adda.l   -$1c(a6), a0
  000868  2d48fff0             move.l   a0, -$10(a6)
  00086C  206efff0             movea.l  -$10(a6), a0
  000870  226effec             movea.l  -$14(a6), a1
  000874  1290                 move.b   (a0), (a1)
  000876  4efa0120             jmp      loc_0998(pc)

loc_087A:
  00087A  206efff4             movea.l  -$c(a6), a0
  00087E  700a                 moveq    #$a, d0
  000880  222effe4             move.l   -$1c(a6), d1
  000884  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000888  20680014             movea.l  $14(a0), a0
  00088C  d1c1                 adda.l   d1, a0
  00088E  2d48fff0             move.l   a0, -$10(a6)
  000892  206efff0             movea.l  -$10(a6), a0
  000896  2d50ffd2             move.l   (a0), -$2e(a6)
  00089A  2d680004ffd6         move.l   $4(a0), -$2a(a6)
  0008A0  3d680008ffda         move.w   $8(a0), -$26(a6)
  0008A6  41eeffd2             lea.l    -$2e(a6), a0
  0008AA  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0008AE  2d40ffdc             move.l   d0, -$24(a6)
  0008B2  2d6effd2ffa0         move.l   -$2e(a6), -$60(a6)
  0008B8  2d6effd6ffa4         move.l   -$2a(a6), -$5c(a6)
  0008BE  3d6effdaffa8         move.w   -$26(a6), -$58(a6)
  0008C4  202effdc             move.l   -$24(a6), d0
  0008C8  41eeffaa             lea.l    -$56(a6), a0
  0008CC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0008D0  2f08                 move.l   a0, -(a7)
  0008D2  486effa0             pea.l    -$60(a6)
  0008D6  3f3c0002             move.w   #$2, -(a7)
  0008DA  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0008DC  2d6effa0ffd2         move.l   -$60(a6), -$2e(a6)
  0008E2  2d6effa4ffd6         move.l   -$5c(a6), -$2a(a6)
  0008E8  3d6effa8ffda         move.w   -$58(a6), -$26(a6)
  0008EE  486effc8             pea.l    -$38(a6)
  0008F2  486effd2             pea.l    -$2e(a6)
  0008F6  3f3c000a             move.w   #$a, -(a7)
  0008FA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0008FC  6e1a                 bgt.b    loc_0918
  0008FE  41eeffc8             lea.l    -$38(a6), a0
  000902  43eeffa0             lea.l    -$60(a6), a1
  000906  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  00090A  2f09                 move.l   a1, -(a7)
  00090C  486effd2             pea.l    -$2e(a6)
  000910  3f3c000a             move.w   #$a, -(a7)
  000914  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000916  6406                 bcc.b    loc_091E

loc_0918:
  000918  103c0001             move.b   #$1, d0
  00091C  6002                 bra.b    loc_0920

loc_091E:
  00091E  4200                 clr.b    d0

loc_0920:
  000920  4a00                 tst.b    d0
  000922  67000008             beq.w    loc_092C
  000926  700c                 moveq    #$c, d0
  000928  6000fe98             bra.w    loc_07C2

loc_092C:
  00092C  2e2effdc             move.l   -$24(a6), d7
  000930  6708                 beq.b    loc_093A
  000932  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)

loc_093A:
  00093A  67000008             beq.w    loc_0944
  00093E  700c                 moveq    #$c, d0
  000940  6000fe80             bra.w    loc_07C2

loc_0944:
  000944  206effec             movea.l  -$14(a6), a0
  000948  10aeffdf             move.b   -$21(a6), (a0)
  00094C  4efa004a             jmp      loc_0998(pc)

loc_0950:
  000950  206efff4             movea.l  -$c(a6), a0
  000954  20280014             move.l   $14(a0), d0
  000958  222effe4             move.l   -$1c(a6), d1
  00095C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000960  206effec             movea.l  -$14(a6), a0
  000964  1080                 move.b   d0, (a0)
  000966  4efa0030             jmp      loc_0998(pc)

loc_096A:
  00096A  700c                 moveq    #$c, d0
  00096C  6000fe54             bra.w    loc_07C2
  000970  4efa0026             jmp      loc_0998(pc)

loc_0974:
  000974  0680fffffffe         addi.l   #$fffffffe, d0
  00097A  6700febc             beq.w    loc_0838
  00097E  5380                 subq.l   #$1, d0
  000980  6700fef8             beq.w    loc_087A
  000984  5380                 subq.l   #$1, d0
  000986  6700fed4             beq.w    loc_085C
  00098A  048000000009         subi.l   #$9, d0
  000990  67be                 beq.b    loc_0950
  000992  5380                 subq.l   #$1, d0
  000994  67ba                 beq.b    loc_0950
  000996  60d2                 bra.b    loc_096A

loc_0998:
  000998  4efa030c             jmp      loc_0CA6(pc)

loc_099C:
  00099C  206efff4             movea.l  -$c(a6), a0
  0009A0  700a                 moveq    #$a, d0
  0009A2  222effe0             move.l   -$20(a6), d1
  0009A6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0009AA  20680004             movea.l  $4(a0), a0
  0009AE  d1c1                 adda.l   d1, a0
  0009B0  2d48ffec             move.l   a0, -$14(a6)
  0009B4  206efff4             movea.l  -$c(a6), a0
  0009B8  20280010             move.l   $10(a0), d0
  0009BC  4efa00a6             jmp      loc_0A64(pc)

loc_09C0:
  0009C0  206efff4             movea.l  -$c(a6), a0
  0009C4  202effe4             move.l   -$1c(a6), d0
  0009C8  e588                 lsl.l    #$2, d0
  0009CA  20680014             movea.l  $14(a0), a0
  0009CE  d1c0                 adda.l   d0, a0
  0009D0  2d48fff0             move.l   a0, -$10(a6)
  0009D4  206efff0             movea.l  -$10(a6), a0
  0009D8  226effec             movea.l  -$14(a6), a1
  0009DC  2010                 move.l   (a0), d0
  0009DE  2049                 movea.l  a1, a0
  0009E0  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0009E4  4efa00a0             jmp      loc_0A86(pc)

loc_09E8:
  0009E8  206efff4             movea.l  -$c(a6), a0
  0009EC  20680014             movea.l  $14(a0), a0
  0009F0  d1eeffe4             adda.l   -$1c(a6), a0
  0009F4  2d48fff0             move.l   a0, -$10(a6)
  0009F8  206efff0             movea.l  -$10(a6), a0
  0009FC  226effec             movea.l  -$14(a6), a1
  000A00  1010                 move.b   (a0), d0
  000A02  2049                 movea.l  a1, a0
  000A04  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  000A08  4efa007c             jmp      loc_0A86(pc)

loc_0A0C:
  000A0C  206efff4             movea.l  -$c(a6), a0
  000A10  700a                 moveq    #$a, d0
  000A12  222effe4             move.l   -$1c(a6), d1
  000A16  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000A1A  20680014             movea.l  $14(a0), a0
  000A1E  d1c1                 adda.l   d1, a0
  000A20  2d48fff0             move.l   a0, -$10(a6)
  000A24  206efff0             movea.l  -$10(a6), a0
  000A28  226effec             movea.l  -$14(a6), a1
  000A2C  2290                 move.l   (a0), (a1)
  000A2E  236800040004         move.l   $4(a0), $4(a1)
  000A34  336800080008         move.w   $8(a0), $8(a1)
  000A3A  4efa004a             jmp      loc_0A86(pc)

loc_0A3E:
  000A3E  206efff4             movea.l  -$c(a6), a0
  000A42  20280014             move.l   $14(a0), d0
  000A46  222effe4             move.l   -$1c(a6), d1
  000A4A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000A4E  206effec             movea.l  -$14(a6), a0
  000A52  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000A56  4efa002e             jmp      loc_0A86(pc)

loc_0A5A:
  000A5A  700c                 moveq    #$c, d0
  000A5C  6000fd64             bra.w    loc_07C2
  000A60  4efa0024             jmp      loc_0A86(pc)

loc_0A64:
  000A64  0680fffffffe         addi.l   #$fffffffe, d0
  000A6A  6700ff54             beq.w    loc_09C0
  000A6E  5380                 subq.l   #$1, d0
  000A70  679a                 beq.b    loc_0A0C
  000A72  5380                 subq.l   #$1, d0
  000A74  6700ff72             beq.w    loc_09E8
  000A78  048000000009         subi.l   #$9, d0
  000A7E  67be                 beq.b    loc_0A3E
  000A80  5380                 subq.l   #$1, d0
  000A82  67ba                 beq.b    loc_0A3E
  000A84  60d4                 bra.b    loc_0A5A

loc_0A86:
  000A86  4efa021e             jmp      loc_0CA6(pc)

loc_0A8A:
  000A8A  206efff4             movea.l  -$c(a6), a0
  000A8E  20280010             move.l   $10(a0), d0
  000A92  4efa01b8             jmp      loc_0C4C(pc)

loc_0A96:
  000A96  206efff4             movea.l  -$c(a6), a0
  000A9A  202effe4             move.l   -$1c(a6), d0
  000A9E  e588                 lsl.l    #$2, d0
  000AA0  20680014             movea.l  $14(a0), a0
  000AA4  d1c0                 adda.l   d0, a0
  000AA6  2d50ffdc             move.l   (a0), -$24(a6)
  000AAA  2e2effdc             move.l   -$24(a6), d7
  000AAE  6708                 beq.b    loc_0AB8
  000AB0  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)

loc_0AB8:
  000AB8  67000008             beq.w    loc_0AC2
  000ABC  700c                 moveq    #$c, d0
  000ABE  6000fd02             bra.w    loc_07C2

loc_0AC2:
  000AC2  206efff4             movea.l  -$c(a6), a0
  000AC6  20280004             move.l   $4(a0), d0
  000ACA  222effe0             move.l   -$20(a6), d1
  000ACE  242effdc             move.l   -$24(a6), d2
  000AD2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000AD6  4efa0198             jmp      loc_0C70(pc)

loc_0ADA:
  000ADA  206efff4             movea.l  -$c(a6), a0
  000ADE  20680014             movea.l  $14(a0), a0
  000AE2  d1eeffe4             adda.l   -$1c(a6), a0
  000AE6  1010                 move.b   (a0), d0
  000AE8  0280000000ff         andi.l   #$ff, d0
  000AEE  2d40ffdc             move.l   d0, -$24(a6)
  000AF2  2e2effdc             move.l   -$24(a6), d7
  000AF6  6708                 beq.b    loc_0B00
  000AF8  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)

loc_0B00:
  000B00  67000008             beq.w    loc_0B0A
  000B04  700c                 moveq    #$c, d0
  000B06  6000fcba             bra.w    loc_07C2

loc_0B0A:
  000B0A  206efff4             movea.l  -$c(a6), a0
  000B0E  20280004             move.l   $4(a0), d0
  000B12  222effe0             move.l   -$20(a6), d1
  000B16  242effdc             move.l   -$24(a6), d2
  000B1A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000B1E  4efa0150             jmp      loc_0C70(pc)

loc_0B22:
  000B22  206efff4             movea.l  -$c(a6), a0
  000B26  700a                 moveq    #$a, d0
  000B28  222effe4             move.l   -$1c(a6), d1
  000B2C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000B30  20680014             movea.l  $14(a0), a0
  000B34  d1c1                 adda.l   d1, a0
  000B36  2d50ffd2             move.l   (a0), -$2e(a6)
  000B3A  2d680004ffd6         move.l   $4(a0), -$2a(a6)
  000B40  3d680008ffda         move.w   $8(a0), -$26(a6)
  000B46  41eeffc8             lea.l    -$38(a6), a0
  000B4A  43eeffa0             lea.l    -$60(a6), a1
  000B4E  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  000B52  2f09                 move.l   a1, -(a7)
  000B54  486effd2             pea.l    -$2e(a6)
  000B58  3f3c000a             move.w   #$a, -(a7)
  000B5C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000B5E  652e                 bcs.b    loc_0B8E
  000B60  2d7a0172ffa0         move.l   $cd4(pc), -$60(a6)
  000B66  2d7a0170ffa4         move.l   $cd8(pc), -$5c(a6)
  000B6C  3d7a016effa8         move.w   $cdc(pc), -$58(a6)
  000B72  486effc8             pea.l    -$38(a6)
  000B76  486effa0             pea.l    -$60(a6)
  000B7A  4267                 clr.w    -(a7)
  000B7C  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000B7E  486effa0             pea.l    -$60(a6)
  000B82  486effd2             pea.l    -$2e(a6)
  000B86  3f3c000a             move.w   #$a, -(a7)
  000B8A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000B8C  6f06                 ble.b    loc_0B94

loc_0B8E:
  000B8E  103c0001             move.b   #$1, d0
  000B92  6002                 bra.b    loc_0B96

loc_0B94:
  000B94  4200                 clr.b    d0

loc_0B96:
  000B96  4a00                 tst.b    d0
  000B98  67000008             beq.w    loc_0BA2
  000B9C  700c                 moveq    #$c, d0
  000B9E  6000fc22             bra.w    loc_07C2

loc_0BA2:
  000BA2  486effc8             pea.l    -$38(a6)
  000BA6  486effd2             pea.l    -$2e(a6)
  000BAA  3f3c000a             move.w   #$a, -(a7)
  000BAE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000BB0  6f36                 ble.b    loc_0BE8
  000BB2  2d7a0120ffa0         move.l   $cd4(pc), -$60(a6)
  000BB8  2d7a011effa4         move.l   $cd8(pc), -$5c(a6)
  000BBE  3d7a011cffa8         move.w   $cdc(pc), -$58(a6)
  000BC4  486effc8             pea.l    -$38(a6)
  000BC8  486effa0             pea.l    -$60(a6)
  000BCC  3f3c0002             move.w   #$2, -(a7)
  000BD0  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000BD2  486effa0             pea.l    -$60(a6)
  000BD6  486effd2             pea.l    -$2e(a6)
  000BDA  3f3c000a             move.w   #$a, -(a7)
  000BDE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000BE0  6406                 bcc.b    loc_0BE8
  000BE2  103c0001             move.b   #$1, d0
  000BE6  6002                 bra.b    loc_0BEA

loc_0BE8:
  000BE8  4200                 clr.b    d0

loc_0BEA:
  000BEA  4a00                 tst.b    d0
  000BEC  67000008             beq.w    loc_0BF6
  000BF0  700c                 moveq    #$c, d0
  000BF2  6000fbce             bra.w    loc_07C2

loc_0BF6:
  000BF6  486effc8             pea.l    -$38(a6)
  000BFA  486effd2             pea.l    -$2e(a6)
  000BFE  3f3c000a             move.w   #$a, -(a7)
  000C02  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000C04  5ec1                 sgt.b    d1
  000C06  4401                 neg.b    d1
  000C08  4881                 ext.w    d1
  000C0A  48c1                 ext.l    d1
  000C0C  206efff4             movea.l  -$c(a6), a0
  000C10  20280004             move.l   $4(a0), d0
  000C14  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000C18  4efa0056             jmp      loc_0C70(pc)

loc_0C1C:
  000C1C  206efff4             movea.l  -$c(a6), a0
  000C20  20280014             move.l   $14(a0), d0
  000C24  222effe4             move.l   -$1c(a6), d1
  000C28  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000C2C  2400                 move.l   d0, d2
  000C2E  206efff4             movea.l  -$c(a6), a0
  000C32  20280004             move.l   $4(a0), d0
  000C36  222effe0             move.l   -$20(a6), d1
  000C3A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  000C3E  4efa0030             jmp      loc_0C70(pc)

loc_0C42:
  000C42  700c                 moveq    #$c, d0
  000C44  6000fb7c             bra.w    loc_07C2
  000C48  4efa0026             jmp      loc_0C70(pc)

loc_0C4C:
  000C4C  0680fffffffe         addi.l   #$fffffffe, d0
  000C52  6700fe42             beq.w    loc_0A96
  000C56  5380                 subq.l   #$1, d0
  000C58  6700fec8             beq.w    loc_0B22
  000C5C  5380                 subq.l   #$1, d0
  000C5E  6700fe7a             beq.w    loc_0ADA
  000C62  048000000009         subi.l   #$9, d0
  000C68  67b2                 beq.b    loc_0C1C
  000C6A  5380                 subq.l   #$1, d0
  000C6C  67ae                 beq.b    loc_0C1C
  000C6E  60d2                 bra.b    loc_0C42

loc_0C70:
  000C70  4efa0034             jmp      loc_0CA6(pc)

loc_0C74:
  000C74  700c                 moveq    #$c, d0
  000C76  6000fb4a             bra.w    loc_07C2
  000C7A  4efa002a             jmp      loc_0CA6(pc)

loc_0C7E:
  000C7E  0680fffffffe         addi.l   #$fffffffe, d0
  000C84  6700fa28             beq.w    loc_06AE
  000C88  5380                 subq.l   #$1, d0
  000C8A  6700fd10             beq.w    loc_099C
  000C8E  5380                 subq.l   #$1, d0
  000C90  6700fb8a             beq.w    loc_081C
  000C94  048000000009         subi.l   #$9, d0
  000C9A  6700fdee             beq.w    loc_0A8A
  000C9E  5380                 subq.l   #$1, d0
  000CA0  6700fde8             beq.w    loc_0A8A
  000CA4  60ce                 bra.b    loc_0C74

loc_0CA6:
  000CA6  53aeffe8             subq.l   #$1, -$18(a6)
  000CAA  2e2effe8             move.l   -$18(a6), d7
  000CAE  6f00001e             ble.w    loc_0CCE
  000CB2  206efff4             movea.l  -$c(a6), a0
  000CB6  2028002c             move.l   $2c(a0), d0
  000CBA  d1aeffe4             add.l    d0, -$1c(a6)
  000CBE  206efff4             movea.l  -$c(a6), a0
  000CC2  2028000c             move.l   $c(a0), d0
  000CC6  d1aeffe0             add.l    d0, -$20(a6)
  000CCA  6000f9d8             bra.w    loc_06A4

loc_0CCE:
  000CCE  4280                 clr.l    d0
  000CD0  6000faf0             bra.w    loc_07C2
  000CD4  3fff                 dc.w $3FFF
  000CD6  8000                 or.b     d0, d0
  000CD8  00000000             ori.b    #$0, d0
  000CDC  0000                 ori.b    #$aa, d0
