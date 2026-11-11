; CODE 18  (14770 bytes; first jump-table entry at A5+$0640, 6 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


sub_0000:
  000000  4e56ffc8             link.w   a6, #$ffc8
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  2d7c00000001fff0     move.l   #$1, -$10(a6)

loc_0012:
  000012  0cae00000001fff4     cmpi.l   #$1, -$c(a6)
  00001A  6f00001a             ble.w    loc_0036
  00001E  53aefff4             subq.l   #$1, -$c(a6)
  000022  202efff4             move.l   -$c(a6), d0
  000026  5280                 addq.l   #$1, d0
  000028  222efff0             move.l   -$10(a6), d1
  00002C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000030  2d41fff0             move.l   d1, -$10(a6)
  000034  60dc                 bra.b    loc_0012

loc_0036:
  000036  202efff0             move.l   -$10(a6), d0
  00003A  4e5e                 unlk     a6
  00003C  4e75                 rts

JT200:
  00003E  4e56ffa4             link.w   a6, #$ffa4
  000042  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000048  41edf130             lea.l    -$ed0(a5), a0
  00004C  302df12e             move.w   -$ed2(a5), d0
  000050  c1fc019a             muls.w   #$19a, d0
  000054  d1c0                 adda.l   d0, a0
  000056  d1fc00000142         adda.l   #$142, a0
  00005C  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000060  2d40ffcc             move.l   d0, -$34(a6)
  000064  206efff4             movea.l  -$c(a6), a0
  000068  2d680030ffd8         move.l   $30(a0), -$28(a6)
  00006E  206efff4             movea.l  -$c(a6), a0
  000072  2010                 move.l   (a0), d0
  000074  4efa09a4             jmp      loc_0A1A(pc)

loc_0078:
  000078  206efff4             movea.l  -$c(a6), a0
  00007C  226efff4             movea.l  -$c(a6), a1
  000080  20290008             move.l   $8(a1), d0
  000084  e588                 lsl.l    #$2, d0
  000086  20680004             movea.l  $4(a0), a0
  00008A  d1c0                 adda.l   d0, a0
  00008C  2d48ffe8             move.l   a0, -$18(a6)
  000090  206efff4             movea.l  -$c(a6), a0
  000094  20280010             move.l   $10(a0), d0
  000098  4efa0950             jmp      loc_09EA(pc)

loc_009C:
  00009C  206efff4             movea.l  -$c(a6), a0
  0000A0  226efff4             movea.l  -$c(a6), a1
  0000A4  20290018             move.l   $18(a1), d0
  0000A8  e588                 lsl.l    #$2, d0
  0000AA  20680014             movea.l  $14(a0), a0
  0000AE  d1c0                 adda.l   d0, a0
  0000B0  2d48fff0             move.l   a0, -$10(a6)
  0000B4  206efff4             movea.l  -$c(a6), a0
  0000B8  20280020             move.l   $20(a0), d0
  0000BC  4efa0258             jmp      loc_0316(pc)

loc_00C0:
  0000C0  206efff4             movea.l  -$c(a6), a0
  0000C4  226efff4             movea.l  -$c(a6), a1
  0000C8  20290028             move.l   $28(a1), d0
  0000CC  e588                 lsl.l    #$2, d0
  0000CE  20680024             movea.l  $24(a0), a0
  0000D2  d1c0                 adda.l   d0, a0
  0000D4  2d48ffec             move.l   a0, -$14(a6)

loc_00D8:
  0000D8  53aeffd8             subq.l   #$1, -$28(a6)
  0000DC  202effd8             move.l   -$28(a6), d0
  0000E0  5280                 addq.l   #$1, d0
  0000E2  4a80                 tst.l    d0
  0000E4  67000078             beq.w    loc_015E
  0000E8  206efff0             movea.l  -$10(a6), a0
  0000EC  2d50ffd4             move.l   (a0), -$2c(a6)
  0000F0  206effec             movea.l  -$14(a6), a0
  0000F4  2d50ffd0             move.l   (a0), -$30(a6)
  0000F8  202effd0             move.l   -$30(a6), d0
  0000FC  90aeffd4             sub.l    -$2c(a6), d0
  000100  4ebafefe             jsr      sub_0000(pc)
  000104  2f00                 move.l   d0, -(a7)
  000106  202effd4             move.l   -$2c(a6), d0
  00010A  4ebafef4             jsr      sub_0000(pc)
  00010E  221f                 move.l   (a7)+, d1
  000110  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000114  2001                 move.l   d1, d0
  000116  2f00                 move.l   d0, -(a7)
  000118  202effd0             move.l   -$30(a6), d0
  00011C  4ebafee2             jsr      sub_0000(pc)
  000120  221f                 move.l   (a7)+, d1
  000122  c141                 exg.l    d0, d1
  000124  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000128  2001                 move.l   d1, d0
  00012A  206effe8             movea.l  -$18(a6), a0
  00012E  2080                 move.l   d0, (a0)
  000130  206efff4             movea.l  -$c(a6), a0
  000134  2028000c             move.l   $c(a0), d0
  000138  e588                 lsl.l    #$2, d0
  00013A  d1aeffe8             add.l    d0, -$18(a6)
  00013E  206efff4             movea.l  -$c(a6), a0
  000142  2028001c             move.l   $1c(a0), d0
  000146  e588                 lsl.l    #$2, d0
  000148  d1aefff0             add.l    d0, -$10(a6)
  00014C  206efff4             movea.l  -$c(a6), a0
  000150  2028002c             move.l   $2c(a0), d0
  000154  e588                 lsl.l    #$2, d0
  000156  d1aeffec             add.l    d0, -$14(a6)
  00015A  6000ff7c             bra.w    loc_00D8

loc_015E:
  00015E  4efa01d8             jmp      loc_0338(pc)

loc_0162:
  000162  206efff4             movea.l  -$c(a6), a0
  000166  226efff4             movea.l  -$c(a6), a1
  00016A  700a                 moveq    #$a, d0
  00016C  22290028             move.l   $28(a1), d1
  000170  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000174  20680024             movea.l  $24(a0), a0
  000178  d1c1                 adda.l   d1, a0
  00017A  2d48ffec             move.l   a0, -$14(a6)

loc_017E:
  00017E  53aeffd8             subq.l   #$1, -$28(a6)
  000182  202effd8             move.l   -$28(a6), d0
  000186  5280                 addq.l   #$1, d0
  000188  4a80                 tst.l    d0
  00018A  670000d8             beq.w    loc_0264
  00018E  206efff0             movea.l  -$10(a6), a0
  000192  2d50ffd4             move.l   (a0), -$2c(a6)
  000196  206effec             movea.l  -$14(a6), a0
  00019A  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  00019E  2d40ffd0             move.l   d0, -$30(a6)
  0001A2  202effd0             move.l   -$30(a6), d0
  0001A6  d0aeffcc             add.l    -$34(a6), d0
  0001AA  206effec             movea.l  -$14(a6), a0
  0001AE  2248                 movea.l  a0, a1
  0001B0  41eeffa4             lea.l    -$5c(a6), a0
  0001B4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0001B8  2f08                 move.l   a0, -(a7)
  0001BA  4851                 pea.l    (a1)
  0001BC  3f3c000a             move.w   #$a, -(a7)
  0001C0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001C2  6e22                 bgt.b    loc_01E6
  0001C4  202effd0             move.l   -$30(a6), d0
  0001C8  90aeffcc             sub.l    -$34(a6), d0
  0001CC  206effec             movea.l  -$14(a6), a0
  0001D0  2248                 movea.l  a0, a1
  0001D2  41eeffa4             lea.l    -$5c(a6), a0
  0001D6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0001DA  2f08                 move.l   a0, -(a7)
  0001DC  4851                 pea.l    (a1)
  0001DE  3f3c000a             move.w   #$a, -(a7)
  0001E2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0001E4  6406                 bcc.b    loc_01EC

loc_01E6:
  0001E6  103c0001             move.b   #$1, d0
  0001EA  6002                 bra.b    loc_01EE

loc_01EC:
  0001EC  4200                 clr.b    d0

loc_01EE:
  0001EE  4a00                 tst.b    d0
  0001F0  67000008             beq.w    loc_01FA
  0001F4  700c                 moveq    #$c, d0

loc_01F6:
  0001F6  4e5e                 unlk     a6
  0001F8  4e75                 rts

loc_01FA:
  0001FA  202effd0             move.l   -$30(a6), d0
  0001FE  90aeffd4             sub.l    -$2c(a6), d0
  000202  4ebafdfc             jsr      sub_0000(pc)
  000206  2f00                 move.l   d0, -(a7)
  000208  202effd4             move.l   -$2c(a6), d0
  00020C  4ebafdf2             jsr      sub_0000(pc)
  000210  221f                 move.l   (a7)+, d1
  000212  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000216  2001                 move.l   d1, d0
  000218  2f00                 move.l   d0, -(a7)
  00021A  202effd0             move.l   -$30(a6), d0
  00021E  4ebafde0             jsr      sub_0000(pc)
  000222  221f                 move.l   (a7)+, d1
  000224  c141                 exg.l    d0, d1
  000226  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  00022A  2001                 move.l   d1, d0
  00022C  206effe8             movea.l  -$18(a6), a0
  000230  2080                 move.l   d0, (a0)
  000232  206efff4             movea.l  -$c(a6), a0
  000236  2028000c             move.l   $c(a0), d0
  00023A  e588                 lsl.l    #$2, d0
  00023C  d1aeffe8             add.l    d0, -$18(a6)
  000240  206efff4             movea.l  -$c(a6), a0
  000244  2028001c             move.l   $1c(a0), d0
  000248  e588                 lsl.l    #$2, d0
  00024A  d1aefff0             add.l    d0, -$10(a6)
  00024E  206efff4             movea.l  -$c(a6), a0
  000252  700a                 moveq    #$a, d0
  000254  2228002c             move.l   $2c(a0), d1
  000258  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00025C  d3aeffec             add.l    d1, -$14(a6)
  000260  6000ff1c             bra.w    loc_017E

loc_0264:
  000264  4efa00d2             jmp      loc_0338(pc)

loc_0268:
  000268  206efff4             movea.l  -$c(a6), a0
  00026C  2d680024ffec         move.l   $24(a0), -$14(a6)
  000272  206efff4             movea.l  -$c(a6), a0
  000276  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_027C:
  00027C  53aeffd8             subq.l   #$1, -$28(a6)
  000280  202effd8             move.l   -$28(a6), d0
  000284  5280                 addq.l   #$1, d0
  000286  4a80                 tst.l    d0
  000288  6700007e             beq.w    loc_0308
  00028C  206efff0             movea.l  -$10(a6), a0
  000290  2d50ffd4             move.l   (a0), -$2c(a6)
  000294  202effec             move.l   -$14(a6), d0
  000298  222effe0             move.l   -$20(a6), d1
  00029C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0002A0  2d40ffd0             move.l   d0, -$30(a6)
  0002A4  202effd0             move.l   -$30(a6), d0
  0002A8  90aeffd4             sub.l    -$2c(a6), d0
  0002AC  4ebafd52             jsr      sub_0000(pc)
  0002B0  2f00                 move.l   d0, -(a7)
  0002B2  202effd4             move.l   -$2c(a6), d0
  0002B6  4ebafd48             jsr      sub_0000(pc)
  0002BA  221f                 move.l   (a7)+, d1
  0002BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002C0  2001                 move.l   d1, d0
  0002C2  2f00                 move.l   d0, -(a7)
  0002C4  202effd0             move.l   -$30(a6), d0
  0002C8  4ebafd36             jsr      sub_0000(pc)
  0002CC  221f                 move.l   (a7)+, d1
  0002CE  c141                 exg.l    d0, d1
  0002D0  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0002D4  2001                 move.l   d1, d0
  0002D6  206effe8             movea.l  -$18(a6), a0
  0002DA  2080                 move.l   d0, (a0)
  0002DC  206efff4             movea.l  -$c(a6), a0
  0002E0  2028000c             move.l   $c(a0), d0
  0002E4  e588                 lsl.l    #$2, d0
  0002E6  d1aeffe8             add.l    d0, -$18(a6)
  0002EA  206efff4             movea.l  -$c(a6), a0
  0002EE  2028001c             move.l   $1c(a0), d0
  0002F2  e588                 lsl.l    #$2, d0
  0002F4  d1aefff0             add.l    d0, -$10(a6)
  0002F8  206efff4             movea.l  -$c(a6), a0
  0002FC  2028002c             move.l   $2c(a0), d0
  000300  d1aeffe0             add.l    d0, -$20(a6)
  000304  6000ff76             bra.w    loc_027C

loc_0308:
  000308  4efa002e             jmp      loc_0338(pc)

loc_030C:
  00030C  700c                 moveq    #$c, d0
  00030E  6000fee6             bra.w    loc_01F6
  000312  4efa0024             jmp      loc_0338(pc)

loc_0316:
  000316  0680fffffffe         addi.l   #$fffffffe, d0
  00031C  6700fda2             beq.w    loc_00C0
  000320  5380                 subq.l   #$1, d0
  000322  6700fe3e             beq.w    loc_0162
  000326  04800000000a         subi.l   #$a, d0
  00032C  6700ff3a             beq.w    loc_0268
  000330  5380                 subq.l   #$1, d0
  000332  6700ff34             beq.w    loc_0268
  000336  60d4                 bra.b    loc_030C

loc_0338:
  000338  4efa06d2             jmp      loc_0A0C(pc)

loc_033C:
  00033C  206efff4             movea.l  -$c(a6), a0
  000340  226efff4             movea.l  -$c(a6), a1
  000344  700a                 moveq    #$a, d0
  000346  22290018             move.l   $18(a1), d1
  00034A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00034E  20680014             movea.l  $14(a0), a0
  000352  d1c1                 adda.l   d1, a0
  000354  2d48fff0             move.l   a0, -$10(a6)
  000358  206efff4             movea.l  -$c(a6), a0
  00035C  20280020             move.l   $20(a0), d0
  000360  4efa03aa             jmp      loc_070C(pc)

loc_0364:
  000364  206efff4             movea.l  -$c(a6), a0
  000368  226efff4             movea.l  -$c(a6), a1
  00036C  20290028             move.l   $28(a1), d0
  000370  e588                 lsl.l    #$2, d0
  000372  20680024             movea.l  $24(a0), a0
  000376  d1c0                 adda.l   d0, a0
  000378  2d48ffec             move.l   a0, -$14(a6)

loc_037C:
  00037C  53aeffd8             subq.l   #$1, -$28(a6)
  000380  202effd8             move.l   -$28(a6), d0
  000384  5280                 addq.l   #$1, d0
  000386  4a80                 tst.l    d0
  000388  670000d8             beq.w    loc_0462
  00038C  206efff0             movea.l  -$10(a6), a0
  000390  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000394  2d40ffd4             move.l   d0, -$2c(a6)
  000398  202effd4             move.l   -$2c(a6), d0
  00039C  d0aeffcc             add.l    -$34(a6), d0
  0003A0  206efff0             movea.l  -$10(a6), a0
  0003A4  2248                 movea.l  a0, a1
  0003A6  41eeffa4             lea.l    -$5c(a6), a0
  0003AA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0003AE  2f08                 move.l   a0, -(a7)
  0003B0  4851                 pea.l    (a1)
  0003B2  3f3c000a             move.w   #$a, -(a7)
  0003B6  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003B8  6e22                 bgt.b    loc_03DC
  0003BA  202effd4             move.l   -$2c(a6), d0
  0003BE  90aeffcc             sub.l    -$34(a6), d0
  0003C2  206efff0             movea.l  -$10(a6), a0
  0003C6  2248                 movea.l  a0, a1
  0003C8  41eeffa4             lea.l    -$5c(a6), a0
  0003CC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0003D0  2f08                 move.l   a0, -(a7)
  0003D2  4851                 pea.l    (a1)
  0003D4  3f3c000a             move.w   #$a, -(a7)
  0003D8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0003DA  6406                 bcc.b    loc_03E2

loc_03DC:
  0003DC  103c0001             move.b   #$1, d0
  0003E0  6002                 bra.b    loc_03E4

loc_03E2:
  0003E2  4200                 clr.b    d0

loc_03E4:
  0003E4  4a00                 tst.b    d0
  0003E6  67000008             beq.w    loc_03F0
  0003EA  700c                 moveq    #$c, d0
  0003EC  6000fe08             bra.w    loc_01F6

loc_03F0:
  0003F0  206effec             movea.l  -$14(a6), a0
  0003F4  2d50ffd0             move.l   (a0), -$30(a6)
  0003F8  202effd0             move.l   -$30(a6), d0
  0003FC  90aeffd4             sub.l    -$2c(a6), d0
  000400  4ebafbfe             jsr      sub_0000(pc)
  000404  2f00                 move.l   d0, -(a7)
  000406  202effd4             move.l   -$2c(a6), d0
  00040A  4ebafbf4             jsr      sub_0000(pc)
  00040E  221f                 move.l   (a7)+, d1
  000410  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000414  2001                 move.l   d1, d0
  000416  2f00                 move.l   d0, -(a7)
  000418  202effd0             move.l   -$30(a6), d0
  00041C  4ebafbe2             jsr      sub_0000(pc)
  000420  221f                 move.l   (a7)+, d1
  000422  c141                 exg.l    d0, d1
  000424  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000428  2001                 move.l   d1, d0
  00042A  206effe8             movea.l  -$18(a6), a0
  00042E  2080                 move.l   d0, (a0)
  000430  206efff4             movea.l  -$c(a6), a0
  000434  2028000c             move.l   $c(a0), d0
  000438  e588                 lsl.l    #$2, d0
  00043A  d1aeffe8             add.l    d0, -$18(a6)
  00043E  206efff4             movea.l  -$c(a6), a0
  000442  700a                 moveq    #$a, d0
  000444  2228001c             move.l   $1c(a0), d1
  000448  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00044C  d3aefff0             add.l    d1, -$10(a6)
  000450  206efff4             movea.l  -$c(a6), a0
  000454  2028002c             move.l   $2c(a0), d0
  000458  e588                 lsl.l    #$2, d0
  00045A  d1aeffec             add.l    d0, -$14(a6)
  00045E  6000ff1c             bra.w    loc_037C

loc_0462:
  000462  4efa02ca             jmp      loc_072E(pc)

loc_0466:
  000466  206efff4             movea.l  -$c(a6), a0
  00046A  226efff4             movea.l  -$c(a6), a1
  00046E  700a                 moveq    #$a, d0
  000470  22290028             move.l   $28(a1), d1
  000474  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000478  20680024             movea.l  $24(a0), a0
  00047C  d1c1                 adda.l   d1, a0
  00047E  2d48ffec             move.l   a0, -$14(a6)

loc_0482:
  000482  53aeffd8             subq.l   #$1, -$28(a6)
  000486  202effd8             move.l   -$28(a6), d0
  00048A  5280                 addq.l   #$1, d0
  00048C  4a80                 tst.l    d0
  00048E  6700016a             beq.w    loc_05FA
  000492  206efff0             movea.l  -$10(a6), a0
  000496  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  00049A  2d40ffd4             move.l   d0, -$2c(a6)
  00049E  202effd4             move.l   -$2c(a6), d0
  0004A2  d0aeffcc             add.l    -$34(a6), d0
  0004A6  206efff0             movea.l  -$10(a6), a0
  0004AA  2248                 movea.l  a0, a1
  0004AC  41eeffa4             lea.l    -$5c(a6), a0
  0004B0  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0004B4  2f08                 move.l   a0, -(a7)
  0004B6  4851                 pea.l    (a1)
  0004B8  3f3c000a             move.w   #$a, -(a7)
  0004BC  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0004BE  6e22                 bgt.b    loc_04E2
  0004C0  202effd4             move.l   -$2c(a6), d0
  0004C4  90aeffcc             sub.l    -$34(a6), d0
  0004C8  206efff0             movea.l  -$10(a6), a0
  0004CC  2248                 movea.l  a0, a1
  0004CE  41eeffa4             lea.l    -$5c(a6), a0
  0004D2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0004D6  2f08                 move.l   a0, -(a7)
  0004D8  4851                 pea.l    (a1)
  0004DA  3f3c000a             move.w   #$a, -(a7)
  0004DE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0004E0  6406                 bcc.b    loc_04E8

loc_04E2:
  0004E2  103c0001             move.b   #$1, d0
  0004E6  6002                 bra.b    loc_04EA

loc_04E8:
  0004E8  4200                 clr.b    d0

loc_04EA:
  0004EA  4a00                 tst.b    d0
  0004EC  67000008             beq.w    loc_04F6
  0004F0  700c                 moveq    #$c, d0
  0004F2  6000fd02             bra.w    loc_01F6

loc_04F6:
  0004F6  206effec             movea.l  -$14(a6), a0
  0004FA  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0004FE  2d40ffd0             move.l   d0, -$30(a6)
  000502  202effd0             move.l   -$30(a6), d0
  000506  d0aeffcc             add.l    -$34(a6), d0
  00050A  206effec             movea.l  -$14(a6), a0
  00050E  2248                 movea.l  a0, a1
  000510  41eeffa4             lea.l    -$5c(a6), a0
  000514  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000518  2f08                 move.l   a0, -(a7)
  00051A  4851                 pea.l    (a1)
  00051C  3f3c000a             move.w   #$a, -(a7)
  000520  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000522  6e22                 bgt.b    loc_0546
  000524  202effd0             move.l   -$30(a6), d0
  000528  90aeffcc             sub.l    -$34(a6), d0
  00052C  206effec             movea.l  -$14(a6), a0
  000530  2248                 movea.l  a0, a1
  000532  41eeffa4             lea.l    -$5c(a6), a0
  000536  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00053A  2f08                 move.l   a0, -(a7)
  00053C  4851                 pea.l    (a1)
  00053E  3f3c000a             move.w   #$a, -(a7)
  000542  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000544  6406                 bcc.b    loc_054C

loc_0546:
  000546  103c0001             move.b   #$1, d0
  00054A  6002                 bra.b    loc_054E

loc_054C:
  00054C  4200                 clr.b    d0

loc_054E:
  00054E  4a00                 tst.b    d0
  000550  67000008             beq.w    loc_055A
  000554  700c                 moveq    #$c, d0
  000556  6000fc9e             bra.w    loc_01F6

loc_055A:
  00055A  202effd0             move.l   -$30(a6), d0
  00055E  90aeffd4             sub.l    -$2c(a6), d0
  000562  4ebafa9c             jsr      sub_0000(pc)
  000566  2f00                 move.l   d0, -(a7)
  000568  202effd4             move.l   -$2c(a6), d0
  00056C  4ebafa92             jsr      sub_0000(pc)
  000570  221f                 move.l   (a7)+, d1
  000572  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000576  2001                 move.l   d1, d0
  000578  2f00                 move.l   d0, -(a7)
  00057A  202effd0             move.l   -$30(a6), d0
  00057E  4ebafa80             jsr      sub_0000(pc)
  000582  221f                 move.l   (a7)+, d1
  000584  c141                 exg.l    d0, d1
  000586  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  00058A  2001                 move.l   d1, d0
  00058C  206effe8             movea.l  -$18(a6), a0
  000590  2080                 move.l   d0, (a0)
  000592  206efff0             movea.l  -$10(a6), a0
  000596  226effec             movea.l  -$14(a6), a1
  00059A  2d50ffa4             move.l   (a0), -$5c(a6)
  00059E  2d680004ffa8         move.l   $4(a0), -$58(a6)
  0005A4  3d680008ffac         move.w   $8(a0), -$54(a6)
  0005AA  4851                 pea.l    (a1)
  0005AC  486effa4             pea.l    -$5c(a6)
  0005B0  4267                 clr.w    -(a7)
  0005B2  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0005B4  206effe8             movea.l  -$18(a6), a0
  0005B8  2248                 movea.l  a0, a1
  0005BA  41eeffa4             lea.l    -$5c(a6), a0
  0005BE  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0005C2  2280                 move.l   d0, (a1)
  0005C4  206efff4             movea.l  -$c(a6), a0
  0005C8  2028000c             move.l   $c(a0), d0
  0005CC  e588                 lsl.l    #$2, d0
  0005CE  d1aeffe8             add.l    d0, -$18(a6)
  0005D2  206efff4             movea.l  -$c(a6), a0
  0005D6  700a                 moveq    #$a, d0
  0005D8  2228001c             move.l   $1c(a0), d1
  0005DC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005E0  d3aefff0             add.l    d1, -$10(a6)
  0005E4  206efff4             movea.l  -$c(a6), a0
  0005E8  700a                 moveq    #$a, d0
  0005EA  2228002c             move.l   $2c(a0), d1
  0005EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005F2  d3aeffec             add.l    d1, -$14(a6)
  0005F6  6000fe8a             bra.w    loc_0482

loc_05FA:
  0005FA  4efa0132             jmp      loc_072E(pc)

loc_05FE:
  0005FE  206efff4             movea.l  -$c(a6), a0
  000602  2d680024ffec         move.l   $24(a0), -$14(a6)
  000608  206efff4             movea.l  -$c(a6), a0
  00060C  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0612:
  000612  53aeffd8             subq.l   #$1, -$28(a6)
  000616  202effd8             move.l   -$28(a6), d0
  00061A  5280                 addq.l   #$1, d0
  00061C  4a80                 tst.l    d0
  00061E  670000de             beq.w    loc_06FE
  000622  206efff0             movea.l  -$10(a6), a0
  000626  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  00062A  2d40ffd4             move.l   d0, -$2c(a6)
  00062E  202effd4             move.l   -$2c(a6), d0
  000632  d0aeffcc             add.l    -$34(a6), d0
  000636  206efff0             movea.l  -$10(a6), a0
  00063A  2248                 movea.l  a0, a1
  00063C  41eeffa4             lea.l    -$5c(a6), a0
  000640  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000644  2f08                 move.l   a0, -(a7)
  000646  4851                 pea.l    (a1)
  000648  3f3c000a             move.w   #$a, -(a7)
  00064C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00064E  6e22                 bgt.b    loc_0672
  000650  202effd4             move.l   -$2c(a6), d0
  000654  90aeffcc             sub.l    -$34(a6), d0
  000658  206efff0             movea.l  -$10(a6), a0
  00065C  2248                 movea.l  a0, a1
  00065E  41eeffa4             lea.l    -$5c(a6), a0
  000662  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000666  2f08                 move.l   a0, -(a7)
  000668  4851                 pea.l    (a1)
  00066A  3f3c000a             move.w   #$a, -(a7)
  00066E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000670  6406                 bcc.b    loc_0678

loc_0672:
  000672  103c0001             move.b   #$1, d0
  000676  6002                 bra.b    loc_067A

loc_0678:
  000678  4200                 clr.b    d0

loc_067A:
  00067A  4a00                 tst.b    d0
  00067C  67000008             beq.w    loc_0686
  000680  700c                 moveq    #$c, d0
  000682  6000fb72             bra.w    loc_01F6

loc_0686:
  000686  202effec             move.l   -$14(a6), d0
  00068A  222effe0             move.l   -$20(a6), d1
  00068E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000692  2d40ffd0             move.l   d0, -$30(a6)
  000696  202effd0             move.l   -$30(a6), d0
  00069A  90aeffd4             sub.l    -$2c(a6), d0
  00069E  4ebaf960             jsr      sub_0000(pc)
  0006A2  2f00                 move.l   d0, -(a7)
  0006A4  202effd4             move.l   -$2c(a6), d0
  0006A8  4ebaf956             jsr      sub_0000(pc)
  0006AC  221f                 move.l   (a7)+, d1
  0006AE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006B2  2001                 move.l   d1, d0
  0006B4  2f00                 move.l   d0, -(a7)
  0006B6  202effd0             move.l   -$30(a6), d0
  0006BA  4ebaf944             jsr      sub_0000(pc)
  0006BE  221f                 move.l   (a7)+, d1
  0006C0  c141                 exg.l    d0, d1
  0006C2  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0006C6  2001                 move.l   d1, d0
  0006C8  206effe8             movea.l  -$18(a6), a0
  0006CC  2080                 move.l   d0, (a0)
  0006CE  206efff4             movea.l  -$c(a6), a0
  0006D2  2028000c             move.l   $c(a0), d0
  0006D6  e588                 lsl.l    #$2, d0
  0006D8  d1aeffe8             add.l    d0, -$18(a6)
  0006DC  206efff4             movea.l  -$c(a6), a0
  0006E0  700a                 moveq    #$a, d0
  0006E2  2228001c             move.l   $1c(a0), d1
  0006E6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006EA  d3aefff0             add.l    d1, -$10(a6)
  0006EE  206efff4             movea.l  -$c(a6), a0
  0006F2  2028002c             move.l   $2c(a0), d0
  0006F6  d1aeffe0             add.l    d0, -$20(a6)
  0006FA  6000ff16             bra.w    loc_0612

loc_06FE:
  0006FE  4efa002e             jmp      loc_072E(pc)

loc_0702:
  000702  700c                 moveq    #$c, d0
  000704  6000faf0             bra.w    loc_01F6
  000708  4efa0024             jmp      loc_072E(pc)

loc_070C:
  00070C  0680fffffffe         addi.l   #$fffffffe, d0
  000712  6700fc50             beq.w    loc_0364
  000716  5380                 subq.l   #$1, d0
  000718  6700fd4c             beq.w    loc_0466
  00071C  04800000000a         subi.l   #$a, d0
  000722  6700feda             beq.w    loc_05FE
  000726  5380                 subq.l   #$1, d0
  000728  6700fed4             beq.w    loc_05FE
  00072C  60d4                 bra.b    loc_0702

loc_072E:
  00072E  4efa02dc             jmp      loc_0A0C(pc)

loc_0732:
  000732  206efff4             movea.l  -$c(a6), a0
  000736  2d680014fff0         move.l   $14(a0), -$10(a6)
  00073C  206efff4             movea.l  -$c(a6), a0
  000740  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000746  206efff4             movea.l  -$c(a6), a0
  00074A  20280020             move.l   $20(a0), d0
  00074E  4efa026a             jmp      loc_09BA(pc)

loc_0752:
  000752  206efff4             movea.l  -$c(a6), a0
  000756  226efff4             movea.l  -$c(a6), a1
  00075A  20290028             move.l   $28(a1), d0
  00075E  e588                 lsl.l    #$2, d0
  000760  20680024             movea.l  $24(a0), a0
  000764  d1c0                 adda.l   d0, a0
  000766  2d48ffec             move.l   a0, -$14(a6)

loc_076A:
  00076A  53aeffd8             subq.l   #$1, -$28(a6)
  00076E  202effd8             move.l   -$28(a6), d0
  000772  5280                 addq.l   #$1, d0
  000774  4a80                 tst.l    d0
  000776  6700007e             beq.w    loc_07F6
  00077A  202efff0             move.l   -$10(a6), d0
  00077E  222effe4             move.l   -$1c(a6), d1
  000782  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000786  2d40ffd4             move.l   d0, -$2c(a6)
  00078A  206effec             movea.l  -$14(a6), a0
  00078E  2d50ffd0             move.l   (a0), -$30(a6)
  000792  202effd0             move.l   -$30(a6), d0
  000796  90aeffd4             sub.l    -$2c(a6), d0
  00079A  4ebaf864             jsr      sub_0000(pc)
  00079E  2f00                 move.l   d0, -(a7)
  0007A0  202effd4             move.l   -$2c(a6), d0
  0007A4  4ebaf85a             jsr      sub_0000(pc)
  0007A8  221f                 move.l   (a7)+, d1
  0007AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0007AE  2001                 move.l   d1, d0
  0007B0  2f00                 move.l   d0, -(a7)
  0007B2  202effd0             move.l   -$30(a6), d0
  0007B6  4ebaf848             jsr      sub_0000(pc)
  0007BA  221f                 move.l   (a7)+, d1
  0007BC  c141                 exg.l    d0, d1
  0007BE  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0007C2  2001                 move.l   d1, d0
  0007C4  206effe8             movea.l  -$18(a6), a0
  0007C8  2080                 move.l   d0, (a0)
  0007CA  206efff4             movea.l  -$c(a6), a0
  0007CE  2028000c             move.l   $c(a0), d0
  0007D2  e588                 lsl.l    #$2, d0
  0007D4  d1aeffe8             add.l    d0, -$18(a6)
  0007D8  206efff4             movea.l  -$c(a6), a0
  0007DC  2028001c             move.l   $1c(a0), d0
  0007E0  d1aeffe4             add.l    d0, -$1c(a6)
  0007E4  206efff4             movea.l  -$c(a6), a0
  0007E8  2028002c             move.l   $2c(a0), d0
  0007EC  e588                 lsl.l    #$2, d0
  0007EE  d1aeffec             add.l    d0, -$14(a6)
  0007F2  6000ff76             bra.w    loc_076A

loc_07F6:
  0007F6  4efa01e4             jmp      loc_09DC(pc)

loc_07FA:
  0007FA  206efff4             movea.l  -$c(a6), a0
  0007FE  226efff4             movea.l  -$c(a6), a1
  000802  700a                 moveq    #$a, d0
  000804  22290028             move.l   $28(a1), d1
  000808  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00080C  20680024             movea.l  $24(a0), a0
  000810  d1c1                 adda.l   d1, a0
  000812  2d48ffec             move.l   a0, -$14(a6)

loc_0816:
  000816  53aeffd8             subq.l   #$1, -$28(a6)
  00081A  202effd8             move.l   -$28(a6), d0
  00081E  5280                 addq.l   #$1, d0
  000820  4a80                 tst.l    d0
  000822  670000de             beq.w    loc_0902
  000826  202efff0             move.l   -$10(a6), d0
  00082A  222effe4             move.l   -$1c(a6), d1
  00082E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000832  2d40ffd4             move.l   d0, -$2c(a6)
  000836  206effec             movea.l  -$14(a6), a0
  00083A  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  00083E  2d40ffd0             move.l   d0, -$30(a6)
  000842  202effd0             move.l   -$30(a6), d0
  000846  d0aeffcc             add.l    -$34(a6), d0
  00084A  206effec             movea.l  -$14(a6), a0
  00084E  2248                 movea.l  a0, a1
  000850  41eeffa4             lea.l    -$5c(a6), a0
  000854  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000858  2f08                 move.l   a0, -(a7)
  00085A  4851                 pea.l    (a1)
  00085C  3f3c000a             move.w   #$a, -(a7)
  000860  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000862  6e22                 bgt.b    loc_0886
  000864  202effd0             move.l   -$30(a6), d0
  000868  90aeffcc             sub.l    -$34(a6), d0
  00086C  206effec             movea.l  -$14(a6), a0
  000870  2248                 movea.l  a0, a1
  000872  41eeffa4             lea.l    -$5c(a6), a0
  000876  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00087A  2f08                 move.l   a0, -(a7)
  00087C  4851                 pea.l    (a1)
  00087E  3f3c000a             move.w   #$a, -(a7)
  000882  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000884  6406                 bcc.b    loc_088C

loc_0886:
  000886  103c0001             move.b   #$1, d0
  00088A  6002                 bra.b    loc_088E

loc_088C:
  00088C  4200                 clr.b    d0

loc_088E:
  00088E  4a00                 tst.b    d0
  000890  67000008             beq.w    loc_089A
  000894  700c                 moveq    #$c, d0
  000896  6000f95e             bra.w    loc_01F6

loc_089A:
  00089A  202effd0             move.l   -$30(a6), d0
  00089E  90aeffd4             sub.l    -$2c(a6), d0
  0008A2  4ebaf75c             jsr      sub_0000(pc)
  0008A6  2f00                 move.l   d0, -(a7)
  0008A8  202effd4             move.l   -$2c(a6), d0
  0008AC  4ebaf752             jsr      sub_0000(pc)
  0008B0  221f                 move.l   (a7)+, d1
  0008B2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0008B6  2001                 move.l   d1, d0
  0008B8  2f00                 move.l   d0, -(a7)
  0008BA  202effd0             move.l   -$30(a6), d0
  0008BE  4ebaf740             jsr      sub_0000(pc)
  0008C2  221f                 move.l   (a7)+, d1
  0008C4  c141                 exg.l    d0, d1
  0008C6  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0008CA  2001                 move.l   d1, d0
  0008CC  206effe8             movea.l  -$18(a6), a0
  0008D0  2080                 move.l   d0, (a0)
  0008D2  206efff4             movea.l  -$c(a6), a0
  0008D6  2028000c             move.l   $c(a0), d0
  0008DA  e588                 lsl.l    #$2, d0
  0008DC  d1aeffe8             add.l    d0, -$18(a6)
  0008E0  206efff4             movea.l  -$c(a6), a0
  0008E4  2028001c             move.l   $1c(a0), d0
  0008E8  d1aeffe4             add.l    d0, -$1c(a6)
  0008EC  206efff4             movea.l  -$c(a6), a0
  0008F0  700a                 moveq    #$a, d0
  0008F2  2228002c             move.l   $2c(a0), d1
  0008F6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0008FA  d3aeffec             add.l    d1, -$14(a6)
  0008FE  6000ff16             bra.w    loc_0816

loc_0902:
  000902  4efa00d8             jmp      loc_09DC(pc)

loc_0906:
  000906  206efff4             movea.l  -$c(a6), a0
  00090A  2d680024ffec         move.l   $24(a0), -$14(a6)
  000910  206efff4             movea.l  -$c(a6), a0
  000914  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_091A:
  00091A  53aeffd8             subq.l   #$1, -$28(a6)
  00091E  202effd8             move.l   -$28(a6), d0
  000922  5280                 addq.l   #$1, d0
  000924  4a80                 tst.l    d0
  000926  67000084             beq.w    loc_09AC
  00092A  202efff0             move.l   -$10(a6), d0
  00092E  222effe4             move.l   -$1c(a6), d1
  000932  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000936  2d40ffd4             move.l   d0, -$2c(a6)
  00093A  202effec             move.l   -$14(a6), d0
  00093E  222effe0             move.l   -$20(a6), d1
  000942  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000946  2d40ffd0             move.l   d0, -$30(a6)
  00094A  202effd0             move.l   -$30(a6), d0
  00094E  90aeffd4             sub.l    -$2c(a6), d0
  000952  4ebaf6ac             jsr      sub_0000(pc)
  000956  2f00                 move.l   d0, -(a7)
  000958  202effd4             move.l   -$2c(a6), d0
  00095C  4ebaf6a2             jsr      sub_0000(pc)
  000960  221f                 move.l   (a7)+, d1
  000962  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000966  2001                 move.l   d1, d0
  000968  2f00                 move.l   d0, -(a7)
  00096A  202effd0             move.l   -$30(a6), d0
  00096E  4ebaf690             jsr      sub_0000(pc)
  000972  221f                 move.l   (a7)+, d1
  000974  c141                 exg.l    d0, d1
  000976  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  00097A  2001                 move.l   d1, d0
  00097C  206effe8             movea.l  -$18(a6), a0
  000980  2080                 move.l   d0, (a0)
  000982  206efff4             movea.l  -$c(a6), a0
  000986  2028000c             move.l   $c(a0), d0
  00098A  e588                 lsl.l    #$2, d0
  00098C  d1aeffe8             add.l    d0, -$18(a6)
  000990  206efff4             movea.l  -$c(a6), a0
  000994  2028001c             move.l   $1c(a0), d0
  000998  d1aeffe4             add.l    d0, -$1c(a6)
  00099C  206efff4             movea.l  -$c(a6), a0
  0009A0  2028002c             move.l   $2c(a0), d0
  0009A4  d1aeffe0             add.l    d0, -$20(a6)
  0009A8  6000ff70             bra.w    loc_091A

loc_09AC:
  0009AC  4efa002e             jmp      loc_09DC(pc)

loc_09B0:
  0009B0  700c                 moveq    #$c, d0
  0009B2  6000f842             bra.w    loc_01F6
  0009B6  4efa0024             jmp      loc_09DC(pc)

loc_09BA:
  0009BA  0680fffffffe         addi.l   #$fffffffe, d0
  0009C0  6700fd90             beq.w    loc_0752
  0009C4  5380                 subq.l   #$1, d0
  0009C6  6700fe32             beq.w    loc_07FA
  0009CA  04800000000a         subi.l   #$a, d0
  0009D0  6700ff34             beq.w    loc_0906
  0009D4  5380                 subq.l   #$1, d0
  0009D6  6700ff2e             beq.w    loc_0906
  0009DA  60d4                 bra.b    loc_09B0

loc_09DC:
  0009DC  4efa002e             jmp      loc_0A0C(pc)

loc_09E0:
  0009E0  700c                 moveq    #$c, d0
  0009E2  6000f812             bra.w    loc_01F6
  0009E6  4efa0024             jmp      loc_0A0C(pc)

loc_09EA:
  0009EA  0680fffffffe         addi.l   #$fffffffe, d0
  0009F0  6700f6aa             beq.w    loc_009C
  0009F4  5380                 subq.l   #$1, d0
  0009F6  6700f944             beq.w    loc_033C
  0009FA  04800000000a         subi.l   #$a, d0
  000A00  6700fd30             beq.w    loc_0732
  000A04  5380                 subq.l   #$1, d0
  000A06  6700fd2a             beq.w    loc_0732
  000A0A  60d4                 bra.b    loc_09E0

loc_0A0C:
  000A0C  4efa0018             jmp      loc_0A26(pc)

loc_0A10:
  000A10  700c                 moveq    #$c, d0
  000A12  6000f7e2             bra.w    loc_01F6
  000A16  4efa000e             jmp      loc_0A26(pc)

loc_0A1A:
  000A1A  0c8000000002         cmpi.l   #$2, d0
  000A20  6700f656             beq.w    loc_0078
  000A24  60ea                 bra.b    loc_0A10

loc_0A26:
  000A26  4280                 clr.l    d0
  000A28  6000f7cc             bra.w    loc_01F6

JT198:
  000A2C  4e56ff9c             link.w   a6, #$ff9c
  000A30  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000A36  206efff4             movea.l  -$c(a6), a0
  000A3A  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000A40  206efff4             movea.l  -$c(a6), a0
  000A44  2010                 move.l   (a0), d0
  000A46  4efa09dc             jmp      loc_1424(pc)

loc_0A4A:
  000A4A  206efff4             movea.l  -$c(a6), a0
  000A4E  226efff4             movea.l  -$c(a6), a1
  000A52  700a                 moveq    #$a, d0
  000A54  22290008             move.l   $8(a1), d1
  000A58  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000A5C  20680004             movea.l  $4(a0), a0
  000A60  d1c1                 adda.l   d1, a0
  000A62  2d48ffe8             move.l   a0, -$18(a6)
  000A66  206efff4             movea.l  -$c(a6), a0
  000A6A  20280010             move.l   $10(a0), d0
  000A6E  4efa0984             jmp      loc_13F4(pc)

loc_0A72:
  000A72  206efff4             movea.l  -$c(a6), a0
  000A76  226efff4             movea.l  -$c(a6), a1
  000A7A  20290018             move.l   $18(a1), d0
  000A7E  e588                 lsl.l    #$2, d0
  000A80  20680014             movea.l  $14(a0), a0
  000A84  d1c0                 adda.l   d0, a0
  000A86  2d48fff0             move.l   a0, -$10(a6)
  000A8A  206efff4             movea.l  -$c(a6), a0
  000A8E  20280020             move.l   $20(a0), d0
  000A92  4efa02d2             jmp      loc_0D66(pc)

loc_0A96:
  000A96  206efff4             movea.l  -$c(a6), a0
  000A9A  226efff4             movea.l  -$c(a6), a1
  000A9E  20290028             move.l   $28(a1), d0
  000AA2  e588                 lsl.l    #$2, d0
  000AA4  20680024             movea.l  $24(a0), a0
  000AA8  d1c0                 adda.l   d0, a0
  000AAA  2d48ffec             move.l   a0, -$14(a6)

loc_0AAE:
  000AAE  53aeffd8             subq.l   #$1, -$28(a6)
  000AB2  202effd8             move.l   -$28(a6), d0
  000AB6  5280                 addq.l   #$1, d0
  000AB8  4a80                 tst.l    d0
  000ABA  670000be             beq.w    loc_0B7A
  000ABE  206efff0             movea.l  -$10(a6), a0
  000AC2  2010                 move.l   (a0), d0
  000AC4  41eeffc4             lea.l    -$3c(a6), a0
  000AC8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000ACC  206effec             movea.l  -$14(a6), a0
  000AD0  2010                 move.l   (a0), d0
  000AD2  41eeffce             lea.l    -$32(a6), a0
  000AD6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000ADA  defcffd8             adda.w   #$ffd8, a7
  000ADE  486eff9c             pea.l    -$64(a6)
  000AE2  defcfff6             adda.w   #$fff6, a7
  000AE6  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  000AEC  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  000AF2  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  000AF8  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000AFC  defc0036             adda.w   #$36, a7
  000B00  defcffd8             adda.w   #$ffd8, a7
  000B04  486effa6             pea.l    -$5a(a6)
  000B08  defcfff6             adda.w   #$fff6, a7
  000B0C  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  000B12  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  000B18  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  000B1E  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000B22  defc0036             adda.w   #$36, a7
  000B26  486eff9c             pea.l    -$64(a6)
  000B2A  486effa6             pea.l    -$5a(a6)
  000B2E  3f3c0006             move.w   #$6, -(a7)
  000B32  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000B34  206effe8             movea.l  -$18(a6), a0
  000B38  20aeffa6             move.l   -$5a(a6), (a0)
  000B3C  216effaa0004         move.l   -$56(a6), $4(a0)
  000B42  316effae0008         move.w   -$52(a6), $8(a0)
  000B48  206efff4             movea.l  -$c(a6), a0
  000B4C  700a                 moveq    #$a, d0
  000B4E  2228000c             move.l   $c(a0), d1
  000B52  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000B56  d3aeffe8             add.l    d1, -$18(a6)
  000B5A  206efff4             movea.l  -$c(a6), a0
  000B5E  2028001c             move.l   $1c(a0), d0
  000B62  e588                 lsl.l    #$2, d0
  000B64  d1aefff0             add.l    d0, -$10(a6)
  000B68  206efff4             movea.l  -$c(a6), a0
  000B6C  2028002c             move.l   $2c(a0), d0
  000B70  e588                 lsl.l    #$2, d0
  000B72  d1aeffec             add.l    d0, -$14(a6)
  000B76  6000ff36             bra.w    loc_0AAE

loc_0B7A:
  000B7A  4efa020c             jmp      loc_0D88(pc)

loc_0B7E:
  000B7E  206efff4             movea.l  -$c(a6), a0
  000B82  226efff4             movea.l  -$c(a6), a1
  000B86  700a                 moveq    #$a, d0
  000B88  22290028             move.l   $28(a1), d1
  000B8C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000B90  20680024             movea.l  $24(a0), a0
  000B94  d1c1                 adda.l   d1, a0
  000B96  2d48ffec             move.l   a0, -$14(a6)

loc_0B9A:
  000B9A  53aeffd8             subq.l   #$1, -$28(a6)
  000B9E  202effd8             move.l   -$28(a6), d0
  000BA2  5280                 addq.l   #$1, d0
  000BA4  4a80                 tst.l    d0
  000BA6  670000c8             beq.w    loc_0C70
  000BAA  206efff0             movea.l  -$10(a6), a0
  000BAE  2010                 move.l   (a0), d0
  000BB0  41eeffc4             lea.l    -$3c(a6), a0
  000BB4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000BB8  206effec             movea.l  -$14(a6), a0
  000BBC  2d50ffce             move.l   (a0), -$32(a6)
  000BC0  2d680004ffd2         move.l   $4(a0), -$2e(a6)
  000BC6  3d680008ffd6         move.w   $8(a0), -$2a(a6)
  000BCC  defcffd8             adda.w   #$ffd8, a7
  000BD0  486eff9c             pea.l    -$64(a6)
  000BD4  defcfff6             adda.w   #$fff6, a7
  000BD8  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  000BDE  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  000BE4  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  000BEA  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000BEE  defc0036             adda.w   #$36, a7
  000BF2  defcffd8             adda.w   #$ffd8, a7
  000BF6  486effa6             pea.l    -$5a(a6)
  000BFA  defcfff6             adda.w   #$fff6, a7
  000BFE  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  000C04  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  000C0A  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  000C10  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000C14  defc0036             adda.w   #$36, a7
  000C18  486eff9c             pea.l    -$64(a6)
  000C1C  486effa6             pea.l    -$5a(a6)
  000C20  3f3c0006             move.w   #$6, -(a7)
  000C24  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000C26  206effe8             movea.l  -$18(a6), a0
  000C2A  20aeffa6             move.l   -$5a(a6), (a0)
  000C2E  216effaa0004         move.l   -$56(a6), $4(a0)
  000C34  316effae0008         move.w   -$52(a6), $8(a0)
  000C3A  206efff4             movea.l  -$c(a6), a0
  000C3E  700a                 moveq    #$a, d0
  000C40  2228000c             move.l   $c(a0), d1
  000C44  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000C48  d3aeffe8             add.l    d1, -$18(a6)
  000C4C  206efff4             movea.l  -$c(a6), a0
  000C50  2028001c             move.l   $1c(a0), d0
  000C54  e588                 lsl.l    #$2, d0
  000C56  d1aefff0             add.l    d0, -$10(a6)
  000C5A  206efff4             movea.l  -$c(a6), a0
  000C5E  700a                 moveq    #$a, d0
  000C60  2228002c             move.l   $2c(a0), d1
  000C64  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000C68  d3aeffec             add.l    d1, -$14(a6)
  000C6C  6000ff2c             bra.w    loc_0B9A

loc_0C70:
  000C70  4efa0116             jmp      loc_0D88(pc)

loc_0C74:
  000C74  206efff4             movea.l  -$c(a6), a0
  000C78  2d680024ffec         move.l   $24(a0), -$14(a6)
  000C7E  206efff4             movea.l  -$c(a6), a0
  000C82  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0C88:
  000C88  53aeffd8             subq.l   #$1, -$28(a6)
  000C8C  202effd8             move.l   -$28(a6), d0
  000C90  5280                 addq.l   #$1, d0
  000C92  4a80                 tst.l    d0
  000C94  670000c2             beq.w    loc_0D58
  000C98  206efff0             movea.l  -$10(a6), a0
  000C9C  2010                 move.l   (a0), d0
  000C9E  41eeffc4             lea.l    -$3c(a6), a0
  000CA2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CA6  202effec             move.l   -$14(a6), d0
  000CAA  222effe0             move.l   -$20(a6), d1
  000CAE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000CB2  41eeffce             lea.l    -$32(a6), a0
  000CB6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CBA  defcffd8             adda.w   #$ffd8, a7
  000CBE  486eff9c             pea.l    -$64(a6)
  000CC2  defcfff6             adda.w   #$fff6, a7
  000CC6  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  000CCC  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  000CD2  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  000CD8  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000CDC  defc0036             adda.w   #$36, a7
  000CE0  defcffd8             adda.w   #$ffd8, a7
  000CE4  486effa6             pea.l    -$5a(a6)
  000CE8  defcfff6             adda.w   #$fff6, a7
  000CEC  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  000CF2  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  000CF8  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  000CFE  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000D02  defc0036             adda.w   #$36, a7
  000D06  486eff9c             pea.l    -$64(a6)
  000D0A  486effa6             pea.l    -$5a(a6)
  000D0E  3f3c0006             move.w   #$6, -(a7)
  000D12  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000D14  206effe8             movea.l  -$18(a6), a0
  000D18  20aeffa6             move.l   -$5a(a6), (a0)
  000D1C  216effaa0004         move.l   -$56(a6), $4(a0)
  000D22  316effae0008         move.w   -$52(a6), $8(a0)
  000D28  206efff4             movea.l  -$c(a6), a0
  000D2C  700a                 moveq    #$a, d0
  000D2E  2228000c             move.l   $c(a0), d1
  000D32  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D36  d3aeffe8             add.l    d1, -$18(a6)
  000D3A  206efff4             movea.l  -$c(a6), a0
  000D3E  2028001c             move.l   $1c(a0), d0
  000D42  e588                 lsl.l    #$2, d0
  000D44  d1aefff0             add.l    d0, -$10(a6)
  000D48  206efff4             movea.l  -$c(a6), a0
  000D4C  2028002c             move.l   $2c(a0), d0
  000D50  d1aeffe0             add.l    d0, -$20(a6)
  000D54  6000ff32             bra.w    loc_0C88

loc_0D58:
  000D58  4efa002e             jmp      loc_0D88(pc)

loc_0D5C:
  000D5C  700c                 moveq    #$c, d0

loc_0D5E:
  000D5E  4e5e                 unlk     a6
  000D60  4e75                 rts
  000D62  4efa0024             jmp      loc_0D88(pc)

loc_0D66:
  000D66  0680fffffffe         addi.l   #$fffffffe, d0
  000D6C  6700fd28             beq.w    loc_0A96
  000D70  5380                 subq.l   #$1, d0
  000D72  6700fe0a             beq.w    loc_0B7E
  000D76  04800000000a         subi.l   #$a, d0
  000D7C  6700fef6             beq.w    loc_0C74
  000D80  5380                 subq.l   #$1, d0
  000D82  6700fef0             beq.w    loc_0C74
  000D86  60d4                 bra.b    loc_0D5C

loc_0D88:
  000D88  4efa068c             jmp      loc_1416(pc)

loc_0D8C:
  000D8C  206efff4             movea.l  -$c(a6), a0
  000D90  226efff4             movea.l  -$c(a6), a1
  000D94  700a                 moveq    #$a, d0
  000D96  22290018             move.l   $18(a1), d1
  000D9A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000D9E  20680014             movea.l  $14(a0), a0
  000DA2  d1c1                 adda.l   d1, a0
  000DA4  2d48fff0             move.l   a0, -$10(a6)
  000DA8  206efff4             movea.l  -$c(a6), a0
  000DAC  20280020             move.l   $20(a0), d0
  000DB0  4efa02f0             jmp      loc_10A2(pc)

loc_0DB4:
  000DB4  206efff4             movea.l  -$c(a6), a0
  000DB8  226efff4             movea.l  -$c(a6), a1
  000DBC  20290028             move.l   $28(a1), d0
  000DC0  e588                 lsl.l    #$2, d0
  000DC2  20680024             movea.l  $24(a0), a0
  000DC6  d1c0                 adda.l   d0, a0
  000DC8  2d48ffec             move.l   a0, -$14(a6)

loc_0DCC:
  000DCC  53aeffd8             subq.l   #$1, -$28(a6)
  000DD0  202effd8             move.l   -$28(a6), d0
  000DD4  5280                 addq.l   #$1, d0
  000DD6  4a80                 tst.l    d0
  000DD8  670000c8             beq.w    loc_0EA2
  000DDC  206efff0             movea.l  -$10(a6), a0
  000DE0  2d50ffc4             move.l   (a0), -$3c(a6)
  000DE4  2d680004ffc8         move.l   $4(a0), -$38(a6)
  000DEA  3d680008ffcc         move.w   $8(a0), -$34(a6)
  000DF0  206effec             movea.l  -$14(a6), a0
  000DF4  2010                 move.l   (a0), d0
  000DF6  41eeffce             lea.l    -$32(a6), a0
  000DFA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000DFE  defcffd8             adda.w   #$ffd8, a7
  000E02  486eff9c             pea.l    -$64(a6)
  000E06  defcfff6             adda.w   #$fff6, a7
  000E0A  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  000E10  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  000E16  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  000E1C  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000E20  defc0036             adda.w   #$36, a7
  000E24  defcffd8             adda.w   #$ffd8, a7
  000E28  486effa6             pea.l    -$5a(a6)
  000E2C  defcfff6             adda.w   #$fff6, a7
  000E30  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  000E36  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  000E3C  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  000E42  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000E46  defc0036             adda.w   #$36, a7
  000E4A  486eff9c             pea.l    -$64(a6)
  000E4E  486effa6             pea.l    -$5a(a6)
  000E52  3f3c0006             move.w   #$6, -(a7)
  000E56  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000E58  206effe8             movea.l  -$18(a6), a0
  000E5C  20aeffa6             move.l   -$5a(a6), (a0)
  000E60  216effaa0004         move.l   -$56(a6), $4(a0)
  000E66  316effae0008         move.w   -$52(a6), $8(a0)
  000E6C  206efff4             movea.l  -$c(a6), a0
  000E70  700a                 moveq    #$a, d0
  000E72  2228000c             move.l   $c(a0), d1
  000E76  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E7A  d3aeffe8             add.l    d1, -$18(a6)
  000E7E  206efff4             movea.l  -$c(a6), a0
  000E82  700a                 moveq    #$a, d0
  000E84  2228001c             move.l   $1c(a0), d1
  000E88  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000E8C  d3aefff0             add.l    d1, -$10(a6)
  000E90  206efff4             movea.l  -$c(a6), a0
  000E94  2028002c             move.l   $2c(a0), d0
  000E98  e588                 lsl.l    #$2, d0
  000E9A  d1aeffec             add.l    d0, -$14(a6)
  000E9E  6000ff2c             bra.w    loc_0DCC

loc_0EA2:
  000EA2  4efa0220             jmp      loc_10C4(pc)

loc_0EA6:
  000EA6  206efff4             movea.l  -$c(a6), a0
  000EAA  226efff4             movea.l  -$c(a6), a1
  000EAE  700a                 moveq    #$a, d0
  000EB0  22290028             move.l   $28(a1), d1
  000EB4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000EB8  20680024             movea.l  $24(a0), a0
  000EBC  d1c1                 adda.l   d1, a0
  000EBE  2d48ffec             move.l   a0, -$14(a6)

loc_0EC2:
  000EC2  53aeffd8             subq.l   #$1, -$28(a6)
  000EC6  202effd8             move.l   -$28(a6), d0
  000ECA  5280                 addq.l   #$1, d0
  000ECC  4a80                 tst.l    d0
  000ECE  670000d2             beq.w    loc_0FA2
  000ED2  206efff0             movea.l  -$10(a6), a0
  000ED6  2d50ffc4             move.l   (a0), -$3c(a6)
  000EDA  2d680004ffc8         move.l   $4(a0), -$38(a6)
  000EE0  3d680008ffcc         move.w   $8(a0), -$34(a6)
  000EE6  206effec             movea.l  -$14(a6), a0
  000EEA  2d50ffce             move.l   (a0), -$32(a6)
  000EEE  2d680004ffd2         move.l   $4(a0), -$2e(a6)
  000EF4  3d680008ffd6         move.w   $8(a0), -$2a(a6)
  000EFA  defcffd8             adda.w   #$ffd8, a7
  000EFE  486eff9c             pea.l    -$64(a6)
  000F02  defcfff6             adda.w   #$fff6, a7
  000F06  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  000F0C  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  000F12  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  000F18  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000F1C  defc0036             adda.w   #$36, a7
  000F20  defcffd8             adda.w   #$ffd8, a7
  000F24  486effa6             pea.l    -$5a(a6)
  000F28  defcfff6             adda.w   #$fff6, a7
  000F2C  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  000F32  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  000F38  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  000F3E  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  000F42  defc0036             adda.w   #$36, a7
  000F46  486eff9c             pea.l    -$64(a6)
  000F4A  486effa6             pea.l    -$5a(a6)
  000F4E  3f3c0006             move.w   #$6, -(a7)
  000F52  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000F54  206effe8             movea.l  -$18(a6), a0
  000F58  20aeffa6             move.l   -$5a(a6), (a0)
  000F5C  216effaa0004         move.l   -$56(a6), $4(a0)
  000F62  316effae0008         move.w   -$52(a6), $8(a0)
  000F68  206efff4             movea.l  -$c(a6), a0
  000F6C  700a                 moveq    #$a, d0
  000F6E  2228000c             move.l   $c(a0), d1
  000F72  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F76  d3aeffe8             add.l    d1, -$18(a6)
  000F7A  206efff4             movea.l  -$c(a6), a0
  000F7E  700a                 moveq    #$a, d0
  000F80  2228001c             move.l   $1c(a0), d1
  000F84  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F88  d3aefff0             add.l    d1, -$10(a6)
  000F8C  206efff4             movea.l  -$c(a6), a0
  000F90  700a                 moveq    #$a, d0
  000F92  2228002c             move.l   $2c(a0), d1
  000F96  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F9A  d3aeffec             add.l    d1, -$14(a6)
  000F9E  6000ff22             bra.w    loc_0EC2

loc_0FA2:
  000FA2  4efa0120             jmp      loc_10C4(pc)

loc_0FA6:
  000FA6  206efff4             movea.l  -$c(a6), a0
  000FAA  2d680024ffec         move.l   $24(a0), -$14(a6)
  000FB0  206efff4             movea.l  -$c(a6), a0
  000FB4  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0FBA:
  000FBA  53aeffd8             subq.l   #$1, -$28(a6)
  000FBE  202effd8             move.l   -$28(a6), d0
  000FC2  5280                 addq.l   #$1, d0
  000FC4  4a80                 tst.l    d0
  000FC6  670000cc             beq.w    loc_1094
  000FCA  206efff0             movea.l  -$10(a6), a0
  000FCE  2d50ffc4             move.l   (a0), -$3c(a6)
  000FD2  2d680004ffc8         move.l   $4(a0), -$38(a6)
  000FD8  3d680008ffcc         move.w   $8(a0), -$34(a6)
  000FDE  202effec             move.l   -$14(a6), d0
  000FE2  222effe0             move.l   -$20(a6), d1
  000FE6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000FEA  41eeffce             lea.l    -$32(a6), a0
  000FEE  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000FF2  defcffd8             adda.w   #$ffd8, a7
  000FF6  486eff9c             pea.l    -$64(a6)
  000FFA  defcfff6             adda.w   #$fff6, a7
  000FFE  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  001004  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  00100A  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  001010  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  001014  defc0036             adda.w   #$36, a7
  001018  defcffd8             adda.w   #$ffd8, a7
  00101C  486effa6             pea.l    -$5a(a6)
  001020  defcfff6             adda.w   #$fff6, a7
  001024  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  00102A  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  001030  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  001036  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  00103A  defc0036             adda.w   #$36, a7
  00103E  486eff9c             pea.l    -$64(a6)
  001042  486effa6             pea.l    -$5a(a6)
  001046  3f3c0006             move.w   #$6, -(a7)
  00104A  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  00104C  206effe8             movea.l  -$18(a6), a0
  001050  20aeffa6             move.l   -$5a(a6), (a0)
  001054  216effaa0004         move.l   -$56(a6), $4(a0)
  00105A  316effae0008         move.w   -$52(a6), $8(a0)
  001060  206efff4             movea.l  -$c(a6), a0
  001064  700a                 moveq    #$a, d0
  001066  2228000c             move.l   $c(a0), d1
  00106A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00106E  d3aeffe8             add.l    d1, -$18(a6)
  001072  206efff4             movea.l  -$c(a6), a0
  001076  700a                 moveq    #$a, d0
  001078  2228001c             move.l   $1c(a0), d1
  00107C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001080  d3aefff0             add.l    d1, -$10(a6)
  001084  206efff4             movea.l  -$c(a6), a0
  001088  2028002c             move.l   $2c(a0), d0
  00108C  d1aeffe0             add.l    d0, -$20(a6)
  001090  6000ff28             bra.w    loc_0FBA

loc_1094:
  001094  4efa002e             jmp      loc_10C4(pc)

loc_1098:
  001098  700c                 moveq    #$c, d0
  00109A  6000fcc2             bra.w    loc_0D5E
  00109E  4efa0024             jmp      loc_10C4(pc)

loc_10A2:
  0010A2  0680fffffffe         addi.l   #$fffffffe, d0
  0010A8  6700fd0a             beq.w    loc_0DB4
  0010AC  5380                 subq.l   #$1, d0
  0010AE  6700fdf6             beq.w    loc_0EA6
  0010B2  04800000000a         subi.l   #$a, d0
  0010B8  6700feec             beq.w    loc_0FA6
  0010BC  5380                 subq.l   #$1, d0
  0010BE  6700fee6             beq.w    loc_0FA6
  0010C2  60d4                 bra.b    loc_1098

loc_10C4:
  0010C4  4efa0350             jmp      loc_1416(pc)

loc_10C8:
  0010C8  206efff4             movea.l  -$c(a6), a0
  0010CC  2d680014fff0         move.l   $14(a0), -$10(a6)
  0010D2  206efff4             movea.l  -$c(a6), a0
  0010D6  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0010DC  206efff4             movea.l  -$c(a6), a0
  0010E0  20280020             move.l   $20(a0), d0
  0010E4  4efa02de             jmp      loc_13C4(pc)

loc_10E8:
  0010E8  206efff4             movea.l  -$c(a6), a0
  0010EC  226efff4             movea.l  -$c(a6), a1
  0010F0  20290028             move.l   $28(a1), d0
  0010F4  e588                 lsl.l    #$2, d0
  0010F6  20680024             movea.l  $24(a0), a0
  0010FA  d1c0                 adda.l   d0, a0
  0010FC  2d48ffec             move.l   a0, -$14(a6)

loc_1100:
  001100  53aeffd8             subq.l   #$1, -$28(a6)
  001104  202effd8             move.l   -$28(a6), d0
  001108  5280                 addq.l   #$1, d0
  00110A  4a80                 tst.l    d0
  00110C  670000c2             beq.w    loc_11D0
  001110  202efff0             move.l   -$10(a6), d0
  001114  222effe4             move.l   -$1c(a6), d1
  001118  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00111C  41eeffc4             lea.l    -$3c(a6), a0
  001120  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001124  206effec             movea.l  -$14(a6), a0
  001128  2010                 move.l   (a0), d0
  00112A  41eeffce             lea.l    -$32(a6), a0
  00112E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001132  defcffd8             adda.w   #$ffd8, a7
  001136  486eff9c             pea.l    -$64(a6)
  00113A  defcfff6             adda.w   #$fff6, a7
  00113E  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  001144  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  00114A  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  001150  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  001154  defc0036             adda.w   #$36, a7
  001158  defcffd8             adda.w   #$ffd8, a7
  00115C  486effa6             pea.l    -$5a(a6)
  001160  defcfff6             adda.w   #$fff6, a7
  001164  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  00116A  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  001170  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  001176  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  00117A  defc0036             adda.w   #$36, a7
  00117E  486eff9c             pea.l    -$64(a6)
  001182  486effa6             pea.l    -$5a(a6)
  001186  3f3c0006             move.w   #$6, -(a7)
  00118A  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  00118C  206effe8             movea.l  -$18(a6), a0
  001190  20aeffa6             move.l   -$5a(a6), (a0)
  001194  216effaa0004         move.l   -$56(a6), $4(a0)
  00119A  316effae0008         move.w   -$52(a6), $8(a0)
  0011A0  206efff4             movea.l  -$c(a6), a0
  0011A4  700a                 moveq    #$a, d0
  0011A6  2228000c             move.l   $c(a0), d1
  0011AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011AE  d3aeffe8             add.l    d1, -$18(a6)
  0011B2  206efff4             movea.l  -$c(a6), a0
  0011B6  2028001c             move.l   $1c(a0), d0
  0011BA  d1aeffe4             add.l    d0, -$1c(a6)
  0011BE  206efff4             movea.l  -$c(a6), a0
  0011C2  2028002c             move.l   $2c(a0), d0
  0011C6  e588                 lsl.l    #$2, d0
  0011C8  d1aeffec             add.l    d0, -$14(a6)
  0011CC  6000ff32             bra.w    loc_1100

loc_11D0:
  0011D0  4efa0214             jmp      loc_13E6(pc)

loc_11D4:
  0011D4  206efff4             movea.l  -$c(a6), a0
  0011D8  226efff4             movea.l  -$c(a6), a1
  0011DC  700a                 moveq    #$a, d0
  0011DE  22290028             move.l   $28(a1), d1
  0011E2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011E6  20680024             movea.l  $24(a0), a0
  0011EA  d1c1                 adda.l   d1, a0
  0011EC  2d48ffec             move.l   a0, -$14(a6)

loc_11F0:
  0011F0  53aeffd8             subq.l   #$1, -$28(a6)
  0011F4  202effd8             move.l   -$28(a6), d0
  0011F8  5280                 addq.l   #$1, d0
  0011FA  4a80                 tst.l    d0
  0011FC  670000cc             beq.w    loc_12CA
  001200  202efff0             move.l   -$10(a6), d0
  001204  222effe4             move.l   -$1c(a6), d1
  001208  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00120C  41eeffc4             lea.l    -$3c(a6), a0
  001210  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001214  206effec             movea.l  -$14(a6), a0
  001218  2d50ffce             move.l   (a0), -$32(a6)
  00121C  2d680004ffd2         move.l   $4(a0), -$2e(a6)
  001222  3d680008ffd6         move.w   $8(a0), -$2a(a6)
  001228  defcffd8             adda.w   #$ffd8, a7
  00122C  486eff9c             pea.l    -$64(a6)
  001230  defcfff6             adda.w   #$fff6, a7
  001234  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  00123A  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  001240  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  001246  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  00124A  defc0036             adda.w   #$36, a7
  00124E  defcffd8             adda.w   #$ffd8, a7
  001252  486effa6             pea.l    -$5a(a6)
  001256  defcfff6             adda.w   #$fff6, a7
  00125A  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  001260  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  001266  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  00126C  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  001270  defc0036             adda.w   #$36, a7
  001274  486eff9c             pea.l    -$64(a6)
  001278  486effa6             pea.l    -$5a(a6)
  00127C  3f3c0006             move.w   #$6, -(a7)
  001280  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  001282  206effe8             movea.l  -$18(a6), a0
  001286  20aeffa6             move.l   -$5a(a6), (a0)
  00128A  216effaa0004         move.l   -$56(a6), $4(a0)
  001290  316effae0008         move.w   -$52(a6), $8(a0)
  001296  206efff4             movea.l  -$c(a6), a0
  00129A  700a                 moveq    #$a, d0
  00129C  2228000c             move.l   $c(a0), d1
  0012A0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0012A4  d3aeffe8             add.l    d1, -$18(a6)
  0012A8  206efff4             movea.l  -$c(a6), a0
  0012AC  2028001c             move.l   $1c(a0), d0
  0012B0  d1aeffe4             add.l    d0, -$1c(a6)
  0012B4  206efff4             movea.l  -$c(a6), a0
  0012B8  700a                 moveq    #$a, d0
  0012BA  2228002c             move.l   $2c(a0), d1
  0012BE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0012C2  d3aeffec             add.l    d1, -$14(a6)
  0012C6  6000ff28             bra.w    loc_11F0

loc_12CA:
  0012CA  4efa011a             jmp      loc_13E6(pc)

loc_12CE:
  0012CE  206efff4             movea.l  -$c(a6), a0
  0012D2  2d680024ffec         move.l   $24(a0), -$14(a6)
  0012D8  206efff4             movea.l  -$c(a6), a0
  0012DC  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_12E2:
  0012E2  53aeffd8             subq.l   #$1, -$28(a6)
  0012E6  202effd8             move.l   -$28(a6), d0
  0012EA  5280                 addq.l   #$1, d0
  0012EC  4a80                 tst.l    d0
  0012EE  670000c6             beq.w    loc_13B6
  0012F2  202efff0             move.l   -$10(a6), d0
  0012F6  222effe4             move.l   -$1c(a6), d1
  0012FA  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0012FE  41eeffc4             lea.l    -$3c(a6), a0
  001302  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001306  202effec             move.l   -$14(a6), d0
  00130A  222effe0             move.l   -$20(a6), d1
  00130E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001312  41eeffce             lea.l    -$32(a6), a0
  001316  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00131A  defcffd8             adda.w   #$ffd8, a7
  00131E  486eff9c             pea.l    -$64(a6)
  001322  defcfff6             adda.w   #$fff6, a7
  001326  2d6effc4ff66         move.l   -$3c(a6), -$9a(a6)
  00132C  2d6effc8ff6a         move.l   -$38(a6), -$96(a6)
  001332  3d6effccff6e         move.w   -$34(a6), -$92(a6)
  001338  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  00133C  defc0036             adda.w   #$36, a7
  001340  defcffd8             adda.w   #$ffd8, a7
  001344  486effa6             pea.l    -$5a(a6)
  001348  defcfff6             adda.w   #$fff6, a7
  00134C  2d6effceff66         move.l   -$32(a6), -$9a(a6)
  001352  2d6effd2ff6a         move.l   -$2e(a6), -$96(a6)
  001358  3d6effd6ff6e         move.w   -$2a(a6), -$92(a6)
  00135E  4ead00e2             jsr      $e2(a5)                         ; -> CODE 1 JT24
  001362  defc0036             adda.w   #$36, a7
  001366  486eff9c             pea.l    -$64(a6)
  00136A  486effa6             pea.l    -$5a(a6)
  00136E  3f3c0006             move.w   #$6, -(a7)
  001372  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  001374  206effe8             movea.l  -$18(a6), a0
  001378  20aeffa6             move.l   -$5a(a6), (a0)
  00137C  216effaa0004         move.l   -$56(a6), $4(a0)
  001382  316effae0008         move.w   -$52(a6), $8(a0)
  001388  206efff4             movea.l  -$c(a6), a0
  00138C  700a                 moveq    #$a, d0
  00138E  2228000c             move.l   $c(a0), d1
  001392  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001396  d3aeffe8             add.l    d1, -$18(a6)
  00139A  206efff4             movea.l  -$c(a6), a0
  00139E  2028001c             move.l   $1c(a0), d0
  0013A2  d1aeffe4             add.l    d0, -$1c(a6)
  0013A6  206efff4             movea.l  -$c(a6), a0
  0013AA  2028002c             move.l   $2c(a0), d0
  0013AE  d1aeffe0             add.l    d0, -$20(a6)
  0013B2  6000ff2e             bra.w    loc_12E2

loc_13B6:
  0013B6  4efa002e             jmp      loc_13E6(pc)

loc_13BA:
  0013BA  700c                 moveq    #$c, d0
  0013BC  6000f9a0             bra.w    loc_0D5E
  0013C0  4efa0024             jmp      loc_13E6(pc)

loc_13C4:
  0013C4  0680fffffffe         addi.l   #$fffffffe, d0
  0013CA  6700fd1c             beq.w    loc_10E8
  0013CE  5380                 subq.l   #$1, d0
  0013D0  6700fe02             beq.w    loc_11D4
  0013D4  04800000000a         subi.l   #$a, d0
  0013DA  6700fef2             beq.w    loc_12CE
  0013DE  5380                 subq.l   #$1, d0
  0013E0  6700feec             beq.w    loc_12CE
  0013E4  60d4                 bra.b    loc_13BA

loc_13E6:
  0013E6  4efa002e             jmp      loc_1416(pc)

loc_13EA:
  0013EA  700c                 moveq    #$c, d0
  0013EC  6000f970             bra.w    loc_0D5E
  0013F0  4efa0024             jmp      loc_1416(pc)

loc_13F4:
  0013F4  0680fffffffe         addi.l   #$fffffffe, d0
  0013FA  6700f676             beq.w    loc_0A72
  0013FE  5380                 subq.l   #$1, d0
  001400  6700f98a             beq.w    loc_0D8C
  001404  04800000000a         subi.l   #$a, d0
  00140A  6700fcbc             beq.w    loc_10C8
  00140E  5380                 subq.l   #$1, d0
  001410  6700fcb6             beq.w    loc_10C8
  001414  60d4                 bra.b    loc_13EA

loc_1416:
  001416  4efa0018             jmp      loc_1430(pc)

loc_141A:
  00141A  700c                 moveq    #$c, d0
  00141C  6000f940             bra.w    loc_0D5E
  001420  4efa000e             jmp      loc_1430(pc)

loc_1424:
  001424  0c8000000003         cmpi.l   #$3, d0
  00142A  6700f61e             beq.w    loc_0A4A
  00142E  60ea                 bra.b    loc_141A

loc_1430:
  001430  4280                 clr.l    d0
  001432  6000f92a             bra.w    loc_0D5E

JT196:
  001436  4e56ffa2             link.w   a6, #$ffa2
  00143A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001440  206efff4             movea.l  -$c(a6), a0
  001444  2d680030ffd8         move.l   $30(a0), -$28(a6)
  00144A  206efff4             movea.l  -$c(a6), a0
  00144E  2010                 move.l   (a0), d0
  001450  4efa07f8             jmp      loc_1C4A(pc)

loc_1454:
  001454  206efff4             movea.l  -$c(a6), a0
  001458  226efff4             movea.l  -$c(a6), a1
  00145C  20290008             move.l   $8(a1), d0
  001460  e588                 lsl.l    #$2, d0
  001462  20680004             movea.l  $4(a0), a0
  001466  d1c0                 adda.l   d0, a0
  001468  2d48ffe8             move.l   a0, -$18(a6)
  00146C  206efff4             movea.l  -$c(a6), a0
  001470  20280010             move.l   $10(a0), d0
  001474  4efa0212             jmp      loc_1688(pc)

loc_1478:
  001478  206efff4             movea.l  -$c(a6), a0
  00147C  226efff4             movea.l  -$c(a6), a1
  001480  20290018             move.l   $18(a1), d0
  001484  e588                 lsl.l    #$2, d0
  001486  20680014             movea.l  $14(a0), a0
  00148A  d1c0                 adda.l   d0, a0
  00148C  2d48fff0             move.l   a0, -$10(a6)
  001490  206efff4             movea.l  -$c(a6), a0
  001494  20280020             move.l   $20(a0), d0
  001498  4efa0106             jmp      loc_15A0(pc)

loc_149C:
  00149C  206efff4             movea.l  -$c(a6), a0
  0014A0  226efff4             movea.l  -$c(a6), a1
  0014A4  20290028             move.l   $28(a1), d0
  0014A8  e588                 lsl.l    #$2, d0
  0014AA  20680024             movea.l  $24(a0), a0
  0014AE  d1c0                 adda.l   d0, a0
  0014B0  2d48ffec             move.l   a0, -$14(a6)

loc_14B4:
  0014B4  53aeffd8             subq.l   #$1, -$28(a6)
  0014B8  202effd8             move.l   -$28(a6), d0
  0014BC  5280                 addq.l   #$1, d0
  0014BE  4a80                 tst.l    d0
  0014C0  67000050             beq.w    loc_1512
  0014C4  206efff0             movea.l  -$10(a6), a0
  0014C8  226effec             movea.l  -$14(a6), a1
  0014CC  2010                 move.l   (a0), d0
  0014CE  b091                 cmp.l    (a1), d0
  0014D0  6f08                 ble.b    loc_14DA
  0014D2  206efff0             movea.l  -$10(a6), a0
  0014D6  2010                 move.l   (a0), d0
  0014D8  6006                 bra.b    loc_14E0

loc_14DA:
  0014DA  206effec             movea.l  -$14(a6), a0
  0014DE  2010                 move.l   (a0), d0

loc_14E0:
  0014E0  206effe8             movea.l  -$18(a6), a0
  0014E4  2080                 move.l   d0, (a0)
  0014E6  206efff4             movea.l  -$c(a6), a0
  0014EA  2028000c             move.l   $c(a0), d0
  0014EE  e588                 lsl.l    #$2, d0
  0014F0  d1aeffe8             add.l    d0, -$18(a6)
  0014F4  206efff4             movea.l  -$c(a6), a0
  0014F8  2028001c             move.l   $1c(a0), d0
  0014FC  e588                 lsl.l    #$2, d0
  0014FE  d1aefff0             add.l    d0, -$10(a6)
  001502  206efff4             movea.l  -$c(a6), a0
  001506  2028002c             move.l   $2c(a0), d0
  00150A  e588                 lsl.l    #$2, d0
  00150C  d1aeffec             add.l    d0, -$14(a6)
  001510  60a2                 bra.b    loc_14B4

loc_1512:
  001512  4efa00a8             jmp      loc_15BC(pc)

loc_1516:
  001516  206efff4             movea.l  -$c(a6), a0
  00151A  2d680024ffec         move.l   $24(a0), -$14(a6)
  001520  206efff4             movea.l  -$c(a6), a0
  001524  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_152A:
  00152A  53aeffd8             subq.l   #$1, -$28(a6)
  00152E  202effd8             move.l   -$28(a6), d0
  001532  5280                 addq.l   #$1, d0
  001534  4a80                 tst.l    d0
  001536  6700005a             beq.w    loc_1592
  00153A  202effec             move.l   -$14(a6), d0
  00153E  222effe0             move.l   -$20(a6), d1
  001542  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001546  206efff0             movea.l  -$10(a6), a0
  00154A  b090                 cmp.l    (a0), d0
  00154C  6c08                 bge.b    loc_1556
  00154E  206efff0             movea.l  -$10(a6), a0
  001552  2010                 move.l   (a0), d0
  001554  600c                 bra.b    loc_1562

loc_1556:
  001556  202effec             move.l   -$14(a6), d0
  00155A  222effe0             move.l   -$20(a6), d1
  00155E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79

loc_1562:
  001562  206effe8             movea.l  -$18(a6), a0
  001566  2080                 move.l   d0, (a0)
  001568  206efff4             movea.l  -$c(a6), a0
  00156C  2028000c             move.l   $c(a0), d0
  001570  e588                 lsl.l    #$2, d0
  001572  d1aeffe8             add.l    d0, -$18(a6)
  001576  206efff4             movea.l  -$c(a6), a0
  00157A  2028001c             move.l   $1c(a0), d0
  00157E  e588                 lsl.l    #$2, d0
  001580  d1aefff0             add.l    d0, -$10(a6)
  001584  206efff4             movea.l  -$c(a6), a0
  001588  2028002c             move.l   $2c(a0), d0
  00158C  d1aeffe0             add.l    d0, -$20(a6)
  001590  6098                 bra.b    loc_152A

loc_1592:
  001592  4efa0028             jmp      loc_15BC(pc)

loc_1596:
  001596  700c                 moveq    #$c, d0

loc_1598:
  001598  4e5e                 unlk     a6
  00159A  4e75                 rts
  00159C  4efa001e             jmp      loc_15BC(pc)

loc_15A0:
  0015A0  0680fffffffe         addi.l   #$fffffffe, d0
  0015A6  6700fef4             beq.w    loc_149C
  0015AA  04800000000b         subi.l   #$b, d0
  0015B0  6700ff64             beq.w    loc_1516
  0015B4  5380                 subq.l   #$1, d0
  0015B6  6700ff5e             beq.w    loc_1516
  0015BA  60da                 bra.b    loc_1596

loc_15BC:
  0015BC  4efa00e6             jmp      loc_16A4(pc)

loc_15C0:
  0015C0  206efff4             movea.l  -$c(a6), a0
  0015C4  2d680014fff0         move.l   $14(a0), -$10(a6)
  0015CA  206efff4             movea.l  -$c(a6), a0
  0015CE  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0015D4  206efff4             movea.l  -$c(a6), a0
  0015D8  20280020             move.l   $20(a0), d0
  0015DC  4efa0090             jmp      loc_166E(pc)

loc_15E0:
  0015E0  206efff4             movea.l  -$c(a6), a0
  0015E4  226efff4             movea.l  -$c(a6), a1
  0015E8  20290028             move.l   $28(a1), d0
  0015EC  e588                 lsl.l    #$2, d0
  0015EE  20680024             movea.l  $24(a0), a0
  0015F2  d1c0                 adda.l   d0, a0
  0015F4  2d48ffec             move.l   a0, -$14(a6)

loc_15F8:
  0015F8  53aeffd8             subq.l   #$1, -$28(a6)
  0015FC  202effd8             move.l   -$28(a6), d0
  001600  5280                 addq.l   #$1, d0
  001602  4a80                 tst.l    d0
  001604  6700005a             beq.w    loc_1660
  001608  202efff0             move.l   -$10(a6), d0
  00160C  222effe4             move.l   -$1c(a6), d1
  001610  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001614  206effec             movea.l  -$14(a6), a0
  001618  b090                 cmp.l    (a0), d0
  00161A  6f0e                 ble.b    loc_162A
  00161C  202efff0             move.l   -$10(a6), d0
  001620  222effe4             move.l   -$1c(a6), d1
  001624  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001628  6006                 bra.b    loc_1630

loc_162A:
  00162A  206effec             movea.l  -$14(a6), a0
  00162E  2010                 move.l   (a0), d0

loc_1630:
  001630  206effe8             movea.l  -$18(a6), a0
  001634  2080                 move.l   d0, (a0)
  001636  206efff4             movea.l  -$c(a6), a0
  00163A  2028000c             move.l   $c(a0), d0
  00163E  e588                 lsl.l    #$2, d0
  001640  d1aeffe8             add.l    d0, -$18(a6)
  001644  206efff4             movea.l  -$c(a6), a0
  001648  2028001c             move.l   $1c(a0), d0
  00164C  d1aeffe4             add.l    d0, -$1c(a6)
  001650  206efff4             movea.l  -$c(a6), a0
  001654  2028002c             move.l   $2c(a0), d0
  001658  e588                 lsl.l    #$2, d0
  00165A  d1aeffec             add.l    d0, -$14(a6)
  00165E  6098                 bra.b    loc_15F8

loc_1660:
  001660  4efa0018             jmp      loc_167A(pc)

loc_1664:
  001664  700c                 moveq    #$c, d0
  001666  6000ff30             bra.w    loc_1598
  00166A  4efa000e             jmp      loc_167A(pc)

loc_166E:
  00166E  0c8000000002         cmpi.l   #$2, d0
  001674  6700ff6a             beq.w    loc_15E0
  001678  60ea                 bra.b    loc_1664

loc_167A:
  00167A  4efa0028             jmp      loc_16A4(pc)

loc_167E:
  00167E  700c                 moveq    #$c, d0
  001680  6000ff16             bra.w    loc_1598
  001684  4efa001e             jmp      loc_16A4(pc)

loc_1688:
  001688  0680fffffffe         addi.l   #$fffffffe, d0
  00168E  6700fde8             beq.w    loc_1478
  001692  04800000000b         subi.l   #$b, d0
  001698  6700ff26             beq.w    loc_15C0
  00169C  5380                 subq.l   #$1, d0
  00169E  6700ff20             beq.w    loc_15C0
  0016A2  60da                 bra.b    loc_167E

loc_16A4:
  0016A4  4efa05c6             jmp      loc_1C6C(pc)

loc_16A8:
  0016A8  206efff4             movea.l  -$c(a6), a0
  0016AC  226efff4             movea.l  -$c(a6), a1
  0016B0  700a                 moveq    #$a, d0
  0016B2  22290008             move.l   $8(a1), d1
  0016B6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0016BA  20680004             movea.l  $4(a0), a0
  0016BE  d1c1                 adda.l   d1, a0
  0016C0  2d48ffe8             move.l   a0, -$18(a6)
  0016C4  206efff4             movea.l  -$c(a6), a0
  0016C8  20280010             move.l   $10(a0), d0
  0016CC  4efa0436             jmp      loc_1B04(pc)

loc_16D0:
  0016D0  206efff4             movea.l  -$c(a6), a0
  0016D4  226efff4             movea.l  -$c(a6), a1
  0016D8  20290018             move.l   $18(a1), d0
  0016DC  e588                 lsl.l    #$2, d0
  0016DE  20680014             movea.l  $14(a0), a0
  0016E2  d1c0                 adda.l   d0, a0
  0016E4  2d48fff0             move.l   a0, -$10(a6)
  0016E8  206efff4             movea.l  -$c(a6), a0
  0016EC  20280020             move.l   $20(a0), d0
  0016F0  4efa00b6             jmp      loc_17A8(pc)

loc_16F4:
  0016F4  206efff4             movea.l  -$c(a6), a0
  0016F8  226efff4             movea.l  -$c(a6), a1
  0016FC  700a                 moveq    #$a, d0
  0016FE  22290028             move.l   $28(a1), d1
  001702  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001706  20680024             movea.l  $24(a0), a0
  00170A  d1c1                 adda.l   d1, a0
  00170C  2d48ffec             move.l   a0, -$14(a6)

loc_1710:
  001710  53aeffd8             subq.l   #$1, -$28(a6)
  001714  202effd8             move.l   -$28(a6), d0
  001718  5280                 addq.l   #$1, d0
  00171A  4a80                 tst.l    d0
  00171C  6700007c             beq.w    loc_179A
  001720  206efff0             movea.l  -$10(a6), a0
  001724  226effec             movea.l  -$14(a6), a1
  001728  2010                 move.l   (a0), d0
  00172A  41eeffa2             lea.l    -$5e(a6), a0
  00172E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001732  2f08                 move.l   a0, -(a7)
  001734  4851                 pea.l    (a1)
  001736  3f3c000a             move.w   #$a, -(a7)
  00173A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00173C  6410                 bcc.b    loc_174E
  00173E  206efff0             movea.l  -$10(a6), a0
  001742  2010                 move.l   (a0), d0
  001744  41eeffa2             lea.l    -$5e(a6), a0
  001748  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00174C  6004                 bra.b    loc_1752

loc_174E:
  00174E  206effec             movea.l  -$14(a6), a0

loc_1752:
  001752  226effe8             movea.l  -$18(a6), a1
  001756  2290                 move.l   (a0), (a1)
  001758  236800040004         move.l   $4(a0), $4(a1)
  00175E  336800080008         move.w   $8(a0), $8(a1)
  001764  206efff4             movea.l  -$c(a6), a0
  001768  700a                 moveq    #$a, d0
  00176A  2228000c             move.l   $c(a0), d1
  00176E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001772  d3aeffe8             add.l    d1, -$18(a6)
  001776  206efff4             movea.l  -$c(a6), a0
  00177A  2028001c             move.l   $1c(a0), d0
  00177E  e588                 lsl.l    #$2, d0
  001780  d1aefff0             add.l    d0, -$10(a6)
  001784  206efff4             movea.l  -$c(a6), a0
  001788  700a                 moveq    #$a, d0
  00178A  2228002c             move.l   $2c(a0), d1
  00178E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001792  d3aeffec             add.l    d1, -$14(a6)
  001796  6000ff78             bra.w    loc_1710

loc_179A:
  00179A  4efa0018             jmp      loc_17B4(pc)

loc_179E:
  00179E  700c                 moveq    #$c, d0
  0017A0  6000fdf6             bra.w    loc_1598
  0017A4  4efa000e             jmp      loc_17B4(pc)

loc_17A8:
  0017A8  0c8000000003         cmpi.l   #$3, d0
  0017AE  6700ff44             beq.w    loc_16F4
  0017B2  60ea                 bra.b    loc_179E

loc_17B4:
  0017B4  4efa0370             jmp      loc_1B26(pc)

loc_17B8:
  0017B8  206efff4             movea.l  -$c(a6), a0
  0017BC  226efff4             movea.l  -$c(a6), a1
  0017C0  700a                 moveq    #$a, d0
  0017C2  22290018             move.l   $18(a1), d1
  0017C6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0017CA  20680014             movea.l  $14(a0), a0
  0017CE  d1c1                 adda.l   d1, a0
  0017D0  2d48fff0             move.l   a0, -$10(a6)
  0017D4  206efff4             movea.l  -$c(a6), a0
  0017D8  20280020             move.l   $20(a0), d0
  0017DC  4efa0206             jmp      loc_19E4(pc)

loc_17E0:
  0017E0  206efff4             movea.l  -$c(a6), a0
  0017E4  226efff4             movea.l  -$c(a6), a1
  0017E8  20290028             move.l   $28(a1), d0
  0017EC  e588                 lsl.l    #$2, d0
  0017EE  20680024             movea.l  $24(a0), a0
  0017F2  d1c0                 adda.l   d0, a0
  0017F4  2d48ffec             move.l   a0, -$14(a6)

loc_17F8:
  0017F8  53aeffd8             subq.l   #$1, -$28(a6)
  0017FC  202effd8             move.l   -$28(a6), d0
  001800  5280                 addq.l   #$1, d0
  001802  4a80                 tst.l    d0
  001804  67000082             beq.w    loc_1888
  001808  206efff0             movea.l  -$10(a6), a0
  00180C  226effec             movea.l  -$14(a6), a1
  001810  2011                 move.l   (a1), d0
  001812  2248                 movea.l  a0, a1
  001814  41eeffa2             lea.l    -$5e(a6), a0
  001818  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00181C  2f08                 move.l   a0, -(a7)
  00181E  4851                 pea.l    (a1)
  001820  3f3c000a             move.w   #$a, -(a7)
  001824  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001826  6f08                 ble.b    loc_1830
  001828  206efff0             movea.l  -$10(a6), a0
  00182C  2248                 movea.l  a0, a1
  00182E  6010                 bra.b    loc_1840

loc_1830:
  001830  206effec             movea.l  -$14(a6), a0
  001834  2010                 move.l   (a0), d0
  001836  41eeffa2             lea.l    -$5e(a6), a0
  00183A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00183E  2248                 movea.l  a0, a1

loc_1840:
  001840  206effe8             movea.l  -$18(a6), a0
  001844  2091                 move.l   (a1), (a0)
  001846  216900040004         move.l   $4(a1), $4(a0)
  00184C  316900080008         move.w   $8(a1), $8(a0)
  001852  206efff4             movea.l  -$c(a6), a0
  001856  700a                 moveq    #$a, d0
  001858  2228000c             move.l   $c(a0), d1
  00185C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001860  d3aeffe8             add.l    d1, -$18(a6)
  001864  206efff4             movea.l  -$c(a6), a0
  001868  700a                 moveq    #$a, d0
  00186A  2228001c             move.l   $1c(a0), d1
  00186E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001872  d3aefff0             add.l    d1, -$10(a6)
  001876  206efff4             movea.l  -$c(a6), a0
  00187A  2028002c             move.l   $2c(a0), d0
  00187E  e588                 lsl.l    #$2, d0
  001880  d1aeffec             add.l    d0, -$14(a6)
  001884  6000ff72             bra.w    loc_17F8

loc_1888:
  001888  4efa017c             jmp      loc_1A06(pc)

loc_188C:
  00188C  206efff4             movea.l  -$c(a6), a0
  001890  226efff4             movea.l  -$c(a6), a1
  001894  700a                 moveq    #$a, d0
  001896  22290028             move.l   $28(a1), d1
  00189A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00189E  20680024             movea.l  $24(a0), a0
  0018A2  d1c1                 adda.l   d1, a0
  0018A4  2d48ffec             move.l   a0, -$14(a6)

loc_18A8:
  0018A8  53aeffd8             subq.l   #$1, -$28(a6)
  0018AC  202effd8             move.l   -$28(a6), d0
  0018B0  5280                 addq.l   #$1, d0
  0018B2  4a80                 tst.l    d0
  0018B4  6700006e             beq.w    loc_1924
  0018B8  206efff0             movea.l  -$10(a6), a0
  0018BC  226effec             movea.l  -$14(a6), a1
  0018C0  4851                 pea.l    (a1)
  0018C2  4850                 pea.l    (a0)
  0018C4  3f3c000a             move.w   #$a, -(a7)
  0018C8  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0018CA  6f08                 ble.b    loc_18D4
  0018CC  206efff0             movea.l  -$10(a6), a0
  0018D0  2248                 movea.l  a0, a1
  0018D2  6006                 bra.b    loc_18DA

loc_18D4:
  0018D4  206effec             movea.l  -$14(a6), a0
  0018D8  2248                 movea.l  a0, a1

loc_18DA:
  0018DA  206effe8             movea.l  -$18(a6), a0
  0018DE  2091                 move.l   (a1), (a0)
  0018E0  216900040004         move.l   $4(a1), $4(a0)
  0018E6  316900080008         move.w   $8(a1), $8(a0)
  0018EC  206efff4             movea.l  -$c(a6), a0
  0018F0  700a                 moveq    #$a, d0
  0018F2  2228000c             move.l   $c(a0), d1
  0018F6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0018FA  d3aeffe8             add.l    d1, -$18(a6)
  0018FE  206efff4             movea.l  -$c(a6), a0
  001902  700a                 moveq    #$a, d0
  001904  2228001c             move.l   $1c(a0), d1
  001908  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00190C  d3aefff0             add.l    d1, -$10(a6)
  001910  206efff4             movea.l  -$c(a6), a0
  001914  700a                 moveq    #$a, d0
  001916  2228002c             move.l   $2c(a0), d1
  00191A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00191E  d3aeffec             add.l    d1, -$14(a6)
  001922  6084                 bra.b    loc_18A8

loc_1924:
  001924  4efa00e0             jmp      loc_1A06(pc)

loc_1928:
  001928  206efff4             movea.l  -$c(a6), a0
  00192C  2d680024ffec         move.l   $24(a0), -$14(a6)
  001932  206efff4             movea.l  -$c(a6), a0
  001936  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_193C:
  00193C  53aeffd8             subq.l   #$1, -$28(a6)
  001940  202effd8             move.l   -$28(a6), d0
  001944  5280                 addq.l   #$1, d0
  001946  4a80                 tst.l    d0
  001948  6700008c             beq.w    loc_19D6
  00194C  202effec             move.l   -$14(a6), d0
  001950  222effe0             move.l   -$20(a6), d1
  001954  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001958  206efff0             movea.l  -$10(a6), a0
  00195C  2248                 movea.l  a0, a1
  00195E  41eeffa2             lea.l    -$5e(a6), a0
  001962  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001966  2f08                 move.l   a0, -(a7)
  001968  4851                 pea.l    (a1)
  00196A  3f3c000a             move.w   #$a, -(a7)
  00196E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001970  6f08                 ble.b    loc_197A
  001972  206efff0             movea.l  -$10(a6), a0
  001976  2248                 movea.l  a0, a1
  001978  6016                 bra.b    loc_1990

loc_197A:
  00197A  202effec             move.l   -$14(a6), d0
  00197E  222effe0             move.l   -$20(a6), d1
  001982  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001986  41eeffa2             lea.l    -$5e(a6), a0
  00198A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00198E  2248                 movea.l  a0, a1

loc_1990:
  001990  206effe8             movea.l  -$18(a6), a0
  001994  2091                 move.l   (a1), (a0)
  001996  216900040004         move.l   $4(a1), $4(a0)
  00199C  316900080008         move.w   $8(a1), $8(a0)
  0019A2  206efff4             movea.l  -$c(a6), a0
  0019A6  700a                 moveq    #$a, d0
  0019A8  2228000c             move.l   $c(a0), d1
  0019AC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0019B0  d3aeffe8             add.l    d1, -$18(a6)
  0019B4  206efff4             movea.l  -$c(a6), a0
  0019B8  700a                 moveq    #$a, d0
  0019BA  2228001c             move.l   $1c(a0), d1
  0019BE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0019C2  d3aefff0             add.l    d1, -$10(a6)
  0019C6  206efff4             movea.l  -$c(a6), a0
  0019CA  2028002c             move.l   $2c(a0), d0
  0019CE  d1aeffe0             add.l    d0, -$20(a6)
  0019D2  6000ff68             bra.w    loc_193C

loc_19D6:
  0019D6  4efa002e             jmp      loc_1A06(pc)

loc_19DA:
  0019DA  700c                 moveq    #$c, d0
  0019DC  6000fbba             bra.w    loc_1598
  0019E0  4efa0024             jmp      loc_1A06(pc)

loc_19E4:
  0019E4  0680fffffffe         addi.l   #$fffffffe, d0
  0019EA  6700fdf4             beq.w    loc_17E0
  0019EE  5380                 subq.l   #$1, d0
  0019F0  6700fe9a             beq.w    loc_188C
  0019F4  04800000000a         subi.l   #$a, d0
  0019FA  6700ff2c             beq.w    loc_1928
  0019FE  5380                 subq.l   #$1, d0
  001A00  6700ff26             beq.w    loc_1928
  001A04  60d4                 bra.b    loc_19DA

loc_1A06:
  001A06  4efa011e             jmp      loc_1B26(pc)

loc_1A0A:
  001A0A  206efff4             movea.l  -$c(a6), a0
  001A0E  2d680014fff0         move.l   $14(a0), -$10(a6)
  001A14  206efff4             movea.l  -$c(a6), a0
  001A18  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  001A1E  206efff4             movea.l  -$c(a6), a0
  001A22  20280020             move.l   $20(a0), d0
  001A26  4efa00c2             jmp      loc_1AEA(pc)

loc_1A2A:
  001A2A  206efff4             movea.l  -$c(a6), a0
  001A2E  226efff4             movea.l  -$c(a6), a1
  001A32  700a                 moveq    #$a, d0
  001A34  22290028             move.l   $28(a1), d1
  001A38  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001A3C  20680024             movea.l  $24(a0), a0
  001A40  d1c1                 adda.l   d1, a0
  001A42  2d48ffec             move.l   a0, -$14(a6)

loc_1A46:
  001A46  53aeffd8             subq.l   #$1, -$28(a6)
  001A4A  202effd8             move.l   -$28(a6), d0
  001A4E  5280                 addq.l   #$1, d0
  001A50  4a80                 tst.l    d0
  001A52  67000088             beq.w    loc_1ADC
  001A56  202efff0             move.l   -$10(a6), d0
  001A5A  222effe4             move.l   -$1c(a6), d1
  001A5E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001A62  206effec             movea.l  -$14(a6), a0
  001A66  2248                 movea.l  a0, a1
  001A68  41eeffa2             lea.l    -$5e(a6), a0
  001A6C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001A70  2f08                 move.l   a0, -(a7)
  001A72  4851                 pea.l    (a1)
  001A74  3f3c000a             move.w   #$a, -(a7)
  001A78  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001A7A  6416                 bcc.b    loc_1A92
  001A7C  202efff0             move.l   -$10(a6), d0
  001A80  222effe4             move.l   -$1c(a6), d1
  001A84  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001A88  41eeffa2             lea.l    -$5e(a6), a0
  001A8C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001A90  6004                 bra.b    loc_1A96

loc_1A92:
  001A92  206effec             movea.l  -$14(a6), a0

loc_1A96:
  001A96  226effe8             movea.l  -$18(a6), a1
  001A9A  2290                 move.l   (a0), (a1)
  001A9C  236800040004         move.l   $4(a0), $4(a1)
  001AA2  336800080008         move.w   $8(a0), $8(a1)
  001AA8  206efff4             movea.l  -$c(a6), a0
  001AAC  700a                 moveq    #$a, d0
  001AAE  2228000c             move.l   $c(a0), d1
  001AB2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001AB6  d3aeffe8             add.l    d1, -$18(a6)
  001ABA  206efff4             movea.l  -$c(a6), a0
  001ABE  2028001c             move.l   $1c(a0), d0
  001AC2  d1aeffe4             add.l    d0, -$1c(a6)
  001AC6  206efff4             movea.l  -$c(a6), a0
  001ACA  700a                 moveq    #$a, d0
  001ACC  2228002c             move.l   $2c(a0), d1
  001AD0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001AD4  d3aeffec             add.l    d1, -$14(a6)
  001AD8  6000ff6c             bra.w    loc_1A46

loc_1ADC:
  001ADC  4efa0018             jmp      loc_1AF6(pc)

loc_1AE0:
  001AE0  700c                 moveq    #$c, d0
  001AE2  6000fab4             bra.w    loc_1598
  001AE6  4efa000e             jmp      loc_1AF6(pc)

loc_1AEA:
  001AEA  0c8000000003         cmpi.l   #$3, d0
  001AF0  6700ff38             beq.w    loc_1A2A
  001AF4  60ea                 bra.b    loc_1AE0

loc_1AF6:
  001AF6  4efa002e             jmp      loc_1B26(pc)

loc_1AFA:
  001AFA  700c                 moveq    #$c, d0
  001AFC  6000fa9a             bra.w    loc_1598
  001B00  4efa0024             jmp      loc_1B26(pc)

loc_1B04:
  001B04  0680fffffffe         addi.l   #$fffffffe, d0
  001B0A  6700fbc4             beq.w    loc_16D0
  001B0E  5380                 subq.l   #$1, d0
  001B10  6700fca6             beq.w    loc_17B8
  001B14  04800000000a         subi.l   #$a, d0
  001B1A  6700feee             beq.w    loc_1A0A
  001B1E  5380                 subq.l   #$1, d0
  001B20  6700fee8             beq.w    loc_1A0A
  001B24  60d4                 bra.b    loc_1AFA

loc_1B26:
  001B26  4efa0144             jmp      loc_1C6C(pc)

loc_1B2A:
  001B2A  206efff4             movea.l  -$c(a6), a0
  001B2E  2d680004ffe8         move.l   $4(a0), -$18(a6)
  001B34  206efff4             movea.l  -$c(a6), a0
  001B38  2d680008ffdc         move.l   $8(a0), -$24(a6)
  001B3E  206efff4             movea.l  -$c(a6), a0
  001B42  20280010             move.l   $10(a0), d0
  001B46  4efa00e2             jmp      loc_1C2A(pc)

loc_1B4A:
  001B4A  206efff4             movea.l  -$c(a6), a0
  001B4E  2d680014fff0         move.l   $14(a0), -$10(a6)
  001B54  206efff4             movea.l  -$c(a6), a0
  001B58  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  001B5E  206efff4             movea.l  -$c(a6), a0
  001B62  20280020             move.l   $20(a0), d0
  001B66  4efa00a2             jmp      loc_1C0A(pc)

loc_1B6A:
  001B6A  206efff4             movea.l  -$c(a6), a0
  001B6E  2d680024ffec         move.l   $24(a0), -$14(a6)
  001B74  206efff4             movea.l  -$c(a6), a0
  001B78  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_1B7E:
  001B7E  53aeffd8             subq.l   #$1, -$28(a6)
  001B82  202effd8             move.l   -$28(a6), d0
  001B86  5280                 addq.l   #$1, d0
  001B88  4a80                 tst.l    d0
  001B8A  67000070             beq.w    loc_1BFC
  001B8E  202effec             move.l   -$14(a6), d0
  001B92  222effe0             move.l   -$20(a6), d1
  001B96  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001B9A  2f00                 move.l   d0, -(a7)
  001B9C  202efff0             move.l   -$10(a6), d0
  001BA0  222effe4             move.l   -$1c(a6), d1
  001BA4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001BA8  221f                 move.l   (a7)+, d1
  001BAA  b280                 cmp.l    d0, d1
  001BAC  6c0e                 bge.b    loc_1BBC
  001BAE  202efff0             move.l   -$10(a6), d0
  001BB2  222effe4             move.l   -$1c(a6), d1
  001BB6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001BBA  600c                 bra.b    loc_1BC8

loc_1BBC:
  001BBC  202effec             move.l   -$14(a6), d0
  001BC0  222effe0             move.l   -$20(a6), d1
  001BC4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79

loc_1BC8:
  001BC8  2400                 move.l   d0, d2
  001BCA  202effe8             move.l   -$18(a6), d0
  001BCE  222effdc             move.l   -$24(a6), d1
  001BD2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001BD6  206efff4             movea.l  -$c(a6), a0
  001BDA  2028000c             move.l   $c(a0), d0
  001BDE  d1aeffdc             add.l    d0, -$24(a6)
  001BE2  206efff4             movea.l  -$c(a6), a0
  001BE6  2028001c             move.l   $1c(a0), d0
  001BEA  d1aeffe4             add.l    d0, -$1c(a6)
  001BEE  206efff4             movea.l  -$c(a6), a0
  001BF2  2028002c             move.l   $2c(a0), d0
  001BF6  d1aeffe0             add.l    d0, -$20(a6)
  001BFA  6082                 bra.b    loc_1B7E

loc_1BFC:
  001BFC  4efa001e             jmp      loc_1C1C(pc)

loc_1C00:
  001C00  700c                 moveq    #$c, d0
  001C02  6000f994             bra.w    loc_1598
  001C06  4efa0014             jmp      loc_1C1C(pc)

loc_1C0A:
  001C0A  0680fffffff3         addi.l   #$fffffff3, d0
  001C10  6700ff58             beq.w    loc_1B6A
  001C14  5380                 subq.l   #$1, d0
  001C16  6700ff52             beq.w    loc_1B6A
  001C1A  60e4                 bra.b    loc_1C00

loc_1C1C:
  001C1C  4efa001e             jmp      loc_1C3C(pc)

loc_1C20:
  001C20  700c                 moveq    #$c, d0
  001C22  6000f974             bra.w    loc_1598
  001C26  4efa0014             jmp      loc_1C3C(pc)

loc_1C2A:
  001C2A  0680fffffff3         addi.l   #$fffffff3, d0
  001C30  6700ff18             beq.w    loc_1B4A
  001C34  5380                 subq.l   #$1, d0
  001C36  6700ff12             beq.w    loc_1B4A
  001C3A  60e4                 bra.b    loc_1C20

loc_1C3C:
  001C3C  4efa002e             jmp      loc_1C6C(pc)

loc_1C40:
  001C40  700c                 moveq    #$c, d0
  001C42  6000f954             bra.w    loc_1598
  001C46  4efa0024             jmp      loc_1C6C(pc)

loc_1C4A:
  001C4A  0680fffffffe         addi.l   #$fffffffe, d0
  001C50  6700f802             beq.w    loc_1454
  001C54  5380                 subq.l   #$1, d0
  001C56  6700fa50             beq.w    loc_16A8
  001C5A  04800000000a         subi.l   #$a, d0
  001C60  6700fec8             beq.w    loc_1B2A
  001C64  5380                 subq.l   #$1, d0
  001C66  6700fec2             beq.w    loc_1B2A
  001C6A  60d4                 bra.b    loc_1C40

loc_1C6C:
  001C6C  4280                 clr.l    d0
  001C6E  6000f928             bra.w    loc_1598

JT197:
  001C72  4e56ffa2             link.w   a6, #$ffa2
  001C76  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001C7C  206efff4             movea.l  -$c(a6), a0
  001C80  2d680030ffd8         move.l   $30(a0), -$28(a6)
  001C86  206efff4             movea.l  -$c(a6), a0
  001C8A  2010                 move.l   (a0), d0
  001C8C  4efa07f8             jmp      loc_2486(pc)

loc_1C90:
  001C90  206efff4             movea.l  -$c(a6), a0
  001C94  226efff4             movea.l  -$c(a6), a1
  001C98  20290008             move.l   $8(a1), d0
  001C9C  e588                 lsl.l    #$2, d0
  001C9E  20680004             movea.l  $4(a0), a0
  001CA2  d1c0                 adda.l   d0, a0
  001CA4  2d48ffe8             move.l   a0, -$18(a6)
  001CA8  206efff4             movea.l  -$c(a6), a0
  001CAC  20280010             move.l   $10(a0), d0
  001CB0  4efa0212             jmp      loc_1EC4(pc)

loc_1CB4:
  001CB4  206efff4             movea.l  -$c(a6), a0
  001CB8  226efff4             movea.l  -$c(a6), a1
  001CBC  20290018             move.l   $18(a1), d0
  001CC0  e588                 lsl.l    #$2, d0
  001CC2  20680014             movea.l  $14(a0), a0
  001CC6  d1c0                 adda.l   d0, a0
  001CC8  2d48fff0             move.l   a0, -$10(a6)
  001CCC  206efff4             movea.l  -$c(a6), a0
  001CD0  20280020             move.l   $20(a0), d0
  001CD4  4efa0106             jmp      loc_1DDC(pc)

loc_1CD8:
  001CD8  206efff4             movea.l  -$c(a6), a0
  001CDC  226efff4             movea.l  -$c(a6), a1
  001CE0  20290028             move.l   $28(a1), d0
  001CE4  e588                 lsl.l    #$2, d0
  001CE6  20680024             movea.l  $24(a0), a0
  001CEA  d1c0                 adda.l   d0, a0
  001CEC  2d48ffec             move.l   a0, -$14(a6)

loc_1CF0:
  001CF0  53aeffd8             subq.l   #$1, -$28(a6)
  001CF4  202effd8             move.l   -$28(a6), d0
  001CF8  5280                 addq.l   #$1, d0
  001CFA  4a80                 tst.l    d0
  001CFC  67000050             beq.w    loc_1D4E
  001D00  206efff0             movea.l  -$10(a6), a0
  001D04  226effec             movea.l  -$14(a6), a1
  001D08  2010                 move.l   (a0), d0
  001D0A  b091                 cmp.l    (a1), d0
  001D0C  6c08                 bge.b    loc_1D16
  001D0E  206efff0             movea.l  -$10(a6), a0
  001D12  2010                 move.l   (a0), d0
  001D14  6006                 bra.b    loc_1D1C

loc_1D16:
  001D16  206effec             movea.l  -$14(a6), a0
  001D1A  2010                 move.l   (a0), d0

loc_1D1C:
  001D1C  206effe8             movea.l  -$18(a6), a0
  001D20  2080                 move.l   d0, (a0)
  001D22  206efff4             movea.l  -$c(a6), a0
  001D26  2028000c             move.l   $c(a0), d0
  001D2A  e588                 lsl.l    #$2, d0
  001D2C  d1aeffe8             add.l    d0, -$18(a6)
  001D30  206efff4             movea.l  -$c(a6), a0
  001D34  2028001c             move.l   $1c(a0), d0
  001D38  e588                 lsl.l    #$2, d0
  001D3A  d1aefff0             add.l    d0, -$10(a6)
  001D3E  206efff4             movea.l  -$c(a6), a0
  001D42  2028002c             move.l   $2c(a0), d0
  001D46  e588                 lsl.l    #$2, d0
  001D48  d1aeffec             add.l    d0, -$14(a6)
  001D4C  60a2                 bra.b    loc_1CF0

loc_1D4E:
  001D4E  4efa00a8             jmp      loc_1DF8(pc)

loc_1D52:
  001D52  206efff4             movea.l  -$c(a6), a0
  001D56  2d680024ffec         move.l   $24(a0), -$14(a6)
  001D5C  206efff4             movea.l  -$c(a6), a0
  001D60  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_1D66:
  001D66  53aeffd8             subq.l   #$1, -$28(a6)
  001D6A  202effd8             move.l   -$28(a6), d0
  001D6E  5280                 addq.l   #$1, d0
  001D70  4a80                 tst.l    d0
  001D72  6700005a             beq.w    loc_1DCE
  001D76  202effec             move.l   -$14(a6), d0
  001D7A  222effe0             move.l   -$20(a6), d1
  001D7E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001D82  206efff0             movea.l  -$10(a6), a0
  001D86  b090                 cmp.l    (a0), d0
  001D88  6f08                 ble.b    loc_1D92
  001D8A  206efff0             movea.l  -$10(a6), a0
  001D8E  2010                 move.l   (a0), d0
  001D90  600c                 bra.b    loc_1D9E

loc_1D92:
  001D92  202effec             move.l   -$14(a6), d0
  001D96  222effe0             move.l   -$20(a6), d1
  001D9A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79

loc_1D9E:
  001D9E  206effe8             movea.l  -$18(a6), a0
  001DA2  2080                 move.l   d0, (a0)
  001DA4  206efff4             movea.l  -$c(a6), a0
  001DA8  2028000c             move.l   $c(a0), d0
  001DAC  e588                 lsl.l    #$2, d0
  001DAE  d1aeffe8             add.l    d0, -$18(a6)
  001DB2  206efff4             movea.l  -$c(a6), a0
  001DB6  2028001c             move.l   $1c(a0), d0
  001DBA  e588                 lsl.l    #$2, d0
  001DBC  d1aefff0             add.l    d0, -$10(a6)
  001DC0  206efff4             movea.l  -$c(a6), a0
  001DC4  2028002c             move.l   $2c(a0), d0
  001DC8  d1aeffe0             add.l    d0, -$20(a6)
  001DCC  6098                 bra.b    loc_1D66

loc_1DCE:
  001DCE  4efa0028             jmp      loc_1DF8(pc)

loc_1DD2:
  001DD2  700c                 moveq    #$c, d0

loc_1DD4:
  001DD4  4e5e                 unlk     a6
  001DD6  4e75                 rts
  001DD8  4efa001e             jmp      loc_1DF8(pc)

loc_1DDC:
  001DDC  0680fffffffe         addi.l   #$fffffffe, d0
  001DE2  6700fef4             beq.w    loc_1CD8
  001DE6  04800000000b         subi.l   #$b, d0
  001DEC  6700ff64             beq.w    loc_1D52
  001DF0  5380                 subq.l   #$1, d0
  001DF2  6700ff5e             beq.w    loc_1D52
  001DF6  60da                 bra.b    loc_1DD2

loc_1DF8:
  001DF8  4efa00e6             jmp      loc_1EE0(pc)

loc_1DFC:
  001DFC  206efff4             movea.l  -$c(a6), a0
  001E00  2d680014fff0         move.l   $14(a0), -$10(a6)
  001E06  206efff4             movea.l  -$c(a6), a0
  001E0A  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  001E10  206efff4             movea.l  -$c(a6), a0
  001E14  20280020             move.l   $20(a0), d0
  001E18  4efa0090             jmp      loc_1EAA(pc)

loc_1E1C:
  001E1C  206efff4             movea.l  -$c(a6), a0
  001E20  226efff4             movea.l  -$c(a6), a1
  001E24  20290028             move.l   $28(a1), d0
  001E28  e588                 lsl.l    #$2, d0
  001E2A  20680024             movea.l  $24(a0), a0
  001E2E  d1c0                 adda.l   d0, a0
  001E30  2d48ffec             move.l   a0, -$14(a6)

loc_1E34:
  001E34  53aeffd8             subq.l   #$1, -$28(a6)
  001E38  202effd8             move.l   -$28(a6), d0
  001E3C  5280                 addq.l   #$1, d0
  001E3E  4a80                 tst.l    d0
  001E40  6700005a             beq.w    loc_1E9C
  001E44  202efff0             move.l   -$10(a6), d0
  001E48  222effe4             move.l   -$1c(a6), d1
  001E4C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001E50  206effec             movea.l  -$14(a6), a0
  001E54  b090                 cmp.l    (a0), d0
  001E56  6c0e                 bge.b    loc_1E66
  001E58  202efff0             move.l   -$10(a6), d0
  001E5C  222effe4             move.l   -$1c(a6), d1
  001E60  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  001E64  6006                 bra.b    loc_1E6C

loc_1E66:
  001E66  206effec             movea.l  -$14(a6), a0
  001E6A  2010                 move.l   (a0), d0

loc_1E6C:
  001E6C  206effe8             movea.l  -$18(a6), a0
  001E70  2080                 move.l   d0, (a0)
  001E72  206efff4             movea.l  -$c(a6), a0
  001E76  2028000c             move.l   $c(a0), d0
  001E7A  e588                 lsl.l    #$2, d0
  001E7C  d1aeffe8             add.l    d0, -$18(a6)
  001E80  206efff4             movea.l  -$c(a6), a0
  001E84  2028001c             move.l   $1c(a0), d0
  001E88  d1aeffe4             add.l    d0, -$1c(a6)
  001E8C  206efff4             movea.l  -$c(a6), a0
  001E90  2028002c             move.l   $2c(a0), d0
  001E94  e588                 lsl.l    #$2, d0
  001E96  d1aeffec             add.l    d0, -$14(a6)
  001E9A  6098                 bra.b    loc_1E34

loc_1E9C:
  001E9C  4efa0018             jmp      loc_1EB6(pc)

loc_1EA0:
  001EA0  700c                 moveq    #$c, d0
  001EA2  6000ff30             bra.w    loc_1DD4
  001EA6  4efa000e             jmp      loc_1EB6(pc)

loc_1EAA:
  001EAA  0c8000000002         cmpi.l   #$2, d0
  001EB0  6700ff6a             beq.w    loc_1E1C
  001EB4  60ea                 bra.b    loc_1EA0

loc_1EB6:
  001EB6  4efa0028             jmp      loc_1EE0(pc)

loc_1EBA:
  001EBA  700c                 moveq    #$c, d0
  001EBC  6000ff16             bra.w    loc_1DD4
  001EC0  4efa001e             jmp      loc_1EE0(pc)

loc_1EC4:
  001EC4  0680fffffffe         addi.l   #$fffffffe, d0
  001ECA  6700fde8             beq.w    loc_1CB4
  001ECE  04800000000b         subi.l   #$b, d0
  001ED4  6700ff26             beq.w    loc_1DFC
  001ED8  5380                 subq.l   #$1, d0
  001EDA  6700ff20             beq.w    loc_1DFC
  001EDE  60da                 bra.b    loc_1EBA

loc_1EE0:
  001EE0  4efa05c6             jmp      loc_24A8(pc)

loc_1EE4:
  001EE4  206efff4             movea.l  -$c(a6), a0
  001EE8  226efff4             movea.l  -$c(a6), a1
  001EEC  700a                 moveq    #$a, d0
  001EEE  22290008             move.l   $8(a1), d1
  001EF2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001EF6  20680004             movea.l  $4(a0), a0
  001EFA  d1c1                 adda.l   d1, a0
  001EFC  2d48ffe8             move.l   a0, -$18(a6)
  001F00  206efff4             movea.l  -$c(a6), a0
  001F04  20280010             move.l   $10(a0), d0
  001F08  4efa0436             jmp      loc_2340(pc)

loc_1F0C:
  001F0C  206efff4             movea.l  -$c(a6), a0
  001F10  226efff4             movea.l  -$c(a6), a1
  001F14  20290018             move.l   $18(a1), d0
  001F18  e588                 lsl.l    #$2, d0
  001F1A  20680014             movea.l  $14(a0), a0
  001F1E  d1c0                 adda.l   d0, a0
  001F20  2d48fff0             move.l   a0, -$10(a6)
  001F24  206efff4             movea.l  -$c(a6), a0
  001F28  20280020             move.l   $20(a0), d0
  001F2C  4efa00b6             jmp      loc_1FE4(pc)

loc_1F30:
  001F30  206efff4             movea.l  -$c(a6), a0
  001F34  226efff4             movea.l  -$c(a6), a1
  001F38  700a                 moveq    #$a, d0
  001F3A  22290028             move.l   $28(a1), d1
  001F3E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001F42  20680024             movea.l  $24(a0), a0
  001F46  d1c1                 adda.l   d1, a0
  001F48  2d48ffec             move.l   a0, -$14(a6)

loc_1F4C:
  001F4C  53aeffd8             subq.l   #$1, -$28(a6)
  001F50  202effd8             move.l   -$28(a6), d0
  001F54  5280                 addq.l   #$1, d0
  001F56  4a80                 tst.l    d0
  001F58  6700007c             beq.w    loc_1FD6
  001F5C  206efff0             movea.l  -$10(a6), a0
  001F60  226effec             movea.l  -$14(a6), a1
  001F64  2010                 move.l   (a0), d0
  001F66  41eeffa2             lea.l    -$5e(a6), a0
  001F6A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001F6E  2f08                 move.l   a0, -(a7)
  001F70  4851                 pea.l    (a1)
  001F72  3f3c000a             move.w   #$a, -(a7)
  001F76  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001F78  6f10                 ble.b    loc_1F8A
  001F7A  206efff0             movea.l  -$10(a6), a0
  001F7E  2010                 move.l   (a0), d0
  001F80  41eeffa2             lea.l    -$5e(a6), a0
  001F84  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001F88  6004                 bra.b    loc_1F8E

loc_1F8A:
  001F8A  206effec             movea.l  -$14(a6), a0

loc_1F8E:
  001F8E  226effe8             movea.l  -$18(a6), a1
  001F92  2290                 move.l   (a0), (a1)
  001F94  236800040004         move.l   $4(a0), $4(a1)
  001F9A  336800080008         move.w   $8(a0), $8(a1)
  001FA0  206efff4             movea.l  -$c(a6), a0
  001FA4  700a                 moveq    #$a, d0
  001FA6  2228000c             move.l   $c(a0), d1
  001FAA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001FAE  d3aeffe8             add.l    d1, -$18(a6)
  001FB2  206efff4             movea.l  -$c(a6), a0
  001FB6  2028001c             move.l   $1c(a0), d0
  001FBA  e588                 lsl.l    #$2, d0
  001FBC  d1aefff0             add.l    d0, -$10(a6)
  001FC0  206efff4             movea.l  -$c(a6), a0
  001FC4  700a                 moveq    #$a, d0
  001FC6  2228002c             move.l   $2c(a0), d1
  001FCA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001FCE  d3aeffec             add.l    d1, -$14(a6)
  001FD2  6000ff78             bra.w    loc_1F4C

loc_1FD6:
  001FD6  4efa0018             jmp      loc_1FF0(pc)

loc_1FDA:
  001FDA  700c                 moveq    #$c, d0
  001FDC  6000fdf6             bra.w    loc_1DD4
  001FE0  4efa000e             jmp      loc_1FF0(pc)

loc_1FE4:
  001FE4  0c8000000003         cmpi.l   #$3, d0
  001FEA  6700ff44             beq.w    loc_1F30
  001FEE  60ea                 bra.b    loc_1FDA

loc_1FF0:
  001FF0  4efa0370             jmp      loc_2362(pc)

loc_1FF4:
  001FF4  206efff4             movea.l  -$c(a6), a0
  001FF8  226efff4             movea.l  -$c(a6), a1
  001FFC  700a                 moveq    #$a, d0
  001FFE  22290018             move.l   $18(a1), d1
  002002  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002006  20680014             movea.l  $14(a0), a0
  00200A  d1c1                 adda.l   d1, a0
  00200C  2d48fff0             move.l   a0, -$10(a6)
  002010  206efff4             movea.l  -$c(a6), a0
  002014  20280020             move.l   $20(a0), d0
  002018  4efa0206             jmp      loc_2220(pc)

loc_201C:
  00201C  206efff4             movea.l  -$c(a6), a0
  002020  226efff4             movea.l  -$c(a6), a1
  002024  20290028             move.l   $28(a1), d0
  002028  e588                 lsl.l    #$2, d0
  00202A  20680024             movea.l  $24(a0), a0
  00202E  d1c0                 adda.l   d0, a0
  002030  2d48ffec             move.l   a0, -$14(a6)

loc_2034:
  002034  53aeffd8             subq.l   #$1, -$28(a6)
  002038  202effd8             move.l   -$28(a6), d0
  00203C  5280                 addq.l   #$1, d0
  00203E  4a80                 tst.l    d0
  002040  67000082             beq.w    loc_20C4
  002044  206efff0             movea.l  -$10(a6), a0
  002048  226effec             movea.l  -$14(a6), a1
  00204C  2011                 move.l   (a1), d0
  00204E  2248                 movea.l  a0, a1
  002050  41eeffa2             lea.l    -$5e(a6), a0
  002054  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002058  2f08                 move.l   a0, -(a7)
  00205A  4851                 pea.l    (a1)
  00205C  3f3c000a             move.w   #$a, -(a7)
  002060  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002062  6408                 bcc.b    loc_206C
  002064  206efff0             movea.l  -$10(a6), a0
  002068  2248                 movea.l  a0, a1
  00206A  6010                 bra.b    loc_207C

loc_206C:
  00206C  206effec             movea.l  -$14(a6), a0
  002070  2010                 move.l   (a0), d0
  002072  41eeffa2             lea.l    -$5e(a6), a0
  002076  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00207A  2248                 movea.l  a0, a1

loc_207C:
  00207C  206effe8             movea.l  -$18(a6), a0
  002080  2091                 move.l   (a1), (a0)
  002082  216900040004         move.l   $4(a1), $4(a0)
  002088  316900080008         move.w   $8(a1), $8(a0)
  00208E  206efff4             movea.l  -$c(a6), a0
  002092  700a                 moveq    #$a, d0
  002094  2228000c             move.l   $c(a0), d1
  002098  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00209C  d3aeffe8             add.l    d1, -$18(a6)
  0020A0  206efff4             movea.l  -$c(a6), a0
  0020A4  700a                 moveq    #$a, d0
  0020A6  2228001c             move.l   $1c(a0), d1
  0020AA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0020AE  d3aefff0             add.l    d1, -$10(a6)
  0020B2  206efff4             movea.l  -$c(a6), a0
  0020B6  2028002c             move.l   $2c(a0), d0
  0020BA  e588                 lsl.l    #$2, d0
  0020BC  d1aeffec             add.l    d0, -$14(a6)
  0020C0  6000ff72             bra.w    loc_2034

loc_20C4:
  0020C4  4efa017c             jmp      loc_2242(pc)

loc_20C8:
  0020C8  206efff4             movea.l  -$c(a6), a0
  0020CC  226efff4             movea.l  -$c(a6), a1
  0020D0  700a                 moveq    #$a, d0
  0020D2  22290028             move.l   $28(a1), d1
  0020D6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0020DA  20680024             movea.l  $24(a0), a0
  0020DE  d1c1                 adda.l   d1, a0
  0020E0  2d48ffec             move.l   a0, -$14(a6)

loc_20E4:
  0020E4  53aeffd8             subq.l   #$1, -$28(a6)
  0020E8  202effd8             move.l   -$28(a6), d0
  0020EC  5280                 addq.l   #$1, d0
  0020EE  4a80                 tst.l    d0
  0020F0  6700006e             beq.w    loc_2160
  0020F4  206efff0             movea.l  -$10(a6), a0
  0020F8  226effec             movea.l  -$14(a6), a1
  0020FC  4851                 pea.l    (a1)
  0020FE  4850                 pea.l    (a0)
  002100  3f3c000a             move.w   #$a, -(a7)
  002104  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002106  6408                 bcc.b    loc_2110
  002108  206efff0             movea.l  -$10(a6), a0
  00210C  2248                 movea.l  a0, a1
  00210E  6006                 bra.b    loc_2116

loc_2110:
  002110  206effec             movea.l  -$14(a6), a0
  002114  2248                 movea.l  a0, a1

loc_2116:
  002116  206effe8             movea.l  -$18(a6), a0
  00211A  2091                 move.l   (a1), (a0)
  00211C  216900040004         move.l   $4(a1), $4(a0)
  002122  316900080008         move.w   $8(a1), $8(a0)
  002128  206efff4             movea.l  -$c(a6), a0
  00212C  700a                 moveq    #$a, d0
  00212E  2228000c             move.l   $c(a0), d1
  002132  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002136  d3aeffe8             add.l    d1, -$18(a6)
  00213A  206efff4             movea.l  -$c(a6), a0
  00213E  700a                 moveq    #$a, d0
  002140  2228001c             move.l   $1c(a0), d1
  002144  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002148  d3aefff0             add.l    d1, -$10(a6)
  00214C  206efff4             movea.l  -$c(a6), a0
  002150  700a                 moveq    #$a, d0
  002152  2228002c             move.l   $2c(a0), d1
  002156  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00215A  d3aeffec             add.l    d1, -$14(a6)
  00215E  6084                 bra.b    loc_20E4

loc_2160:
  002160  4efa00e0             jmp      loc_2242(pc)

loc_2164:
  002164  206efff4             movea.l  -$c(a6), a0
  002168  2d680024ffec         move.l   $24(a0), -$14(a6)
  00216E  206efff4             movea.l  -$c(a6), a0
  002172  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2178:
  002178  53aeffd8             subq.l   #$1, -$28(a6)
  00217C  202effd8             move.l   -$28(a6), d0
  002180  5280                 addq.l   #$1, d0
  002182  4a80                 tst.l    d0
  002184  6700008c             beq.w    loc_2212
  002188  202effec             move.l   -$14(a6), d0
  00218C  222effe0             move.l   -$20(a6), d1
  002190  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002194  206efff0             movea.l  -$10(a6), a0
  002198  2248                 movea.l  a0, a1
  00219A  41eeffa2             lea.l    -$5e(a6), a0
  00219E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0021A2  2f08                 move.l   a0, -(a7)
  0021A4  4851                 pea.l    (a1)
  0021A6  3f3c000a             move.w   #$a, -(a7)
  0021AA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0021AC  6408                 bcc.b    loc_21B6
  0021AE  206efff0             movea.l  -$10(a6), a0
  0021B2  2248                 movea.l  a0, a1
  0021B4  6016                 bra.b    loc_21CC

loc_21B6:
  0021B6  202effec             move.l   -$14(a6), d0
  0021BA  222effe0             move.l   -$20(a6), d1
  0021BE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0021C2  41eeffa2             lea.l    -$5e(a6), a0
  0021C6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0021CA  2248                 movea.l  a0, a1

loc_21CC:
  0021CC  206effe8             movea.l  -$18(a6), a0
  0021D0  2091                 move.l   (a1), (a0)
  0021D2  216900040004         move.l   $4(a1), $4(a0)
  0021D8  316900080008         move.w   $8(a1), $8(a0)
  0021DE  206efff4             movea.l  -$c(a6), a0
  0021E2  700a                 moveq    #$a, d0
  0021E4  2228000c             move.l   $c(a0), d1
  0021E8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0021EC  d3aeffe8             add.l    d1, -$18(a6)
  0021F0  206efff4             movea.l  -$c(a6), a0
  0021F4  700a                 moveq    #$a, d0
  0021F6  2228001c             move.l   $1c(a0), d1
  0021FA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0021FE  d3aefff0             add.l    d1, -$10(a6)
  002202  206efff4             movea.l  -$c(a6), a0
  002206  2028002c             move.l   $2c(a0), d0
  00220A  d1aeffe0             add.l    d0, -$20(a6)
  00220E  6000ff68             bra.w    loc_2178

loc_2212:
  002212  4efa002e             jmp      loc_2242(pc)

loc_2216:
  002216  700c                 moveq    #$c, d0
  002218  6000fbba             bra.w    loc_1DD4
  00221C  4efa0024             jmp      loc_2242(pc)

loc_2220:
  002220  0680fffffffe         addi.l   #$fffffffe, d0
  002226  6700fdf4             beq.w    loc_201C
  00222A  5380                 subq.l   #$1, d0
  00222C  6700fe9a             beq.w    loc_20C8
  002230  04800000000a         subi.l   #$a, d0
  002236  6700ff2c             beq.w    loc_2164
  00223A  5380                 subq.l   #$1, d0
  00223C  6700ff26             beq.w    loc_2164
  002240  60d4                 bra.b    loc_2216

loc_2242:
  002242  4efa011e             jmp      loc_2362(pc)

loc_2246:
  002246  206efff4             movea.l  -$c(a6), a0
  00224A  2d680014fff0         move.l   $14(a0), -$10(a6)
  002250  206efff4             movea.l  -$c(a6), a0
  002254  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00225A  206efff4             movea.l  -$c(a6), a0
  00225E  20280020             move.l   $20(a0), d0
  002262  4efa00c2             jmp      loc_2326(pc)

loc_2266:
  002266  206efff4             movea.l  -$c(a6), a0
  00226A  226efff4             movea.l  -$c(a6), a1
  00226E  700a                 moveq    #$a, d0
  002270  22290028             move.l   $28(a1), d1
  002274  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002278  20680024             movea.l  $24(a0), a0
  00227C  d1c1                 adda.l   d1, a0
  00227E  2d48ffec             move.l   a0, -$14(a6)

loc_2282:
  002282  53aeffd8             subq.l   #$1, -$28(a6)
  002286  202effd8             move.l   -$28(a6), d0
  00228A  5280                 addq.l   #$1, d0
  00228C  4a80                 tst.l    d0
  00228E  67000088             beq.w    loc_2318
  002292  202efff0             move.l   -$10(a6), d0
  002296  222effe4             move.l   -$1c(a6), d1
  00229A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00229E  206effec             movea.l  -$14(a6), a0
  0022A2  2248                 movea.l  a0, a1
  0022A4  41eeffa2             lea.l    -$5e(a6), a0
  0022A8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0022AC  2f08                 move.l   a0, -(a7)
  0022AE  4851                 pea.l    (a1)
  0022B0  3f3c000a             move.w   #$a, -(a7)
  0022B4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0022B6  6f16                 ble.b    loc_22CE
  0022B8  202efff0             move.l   -$10(a6), d0
  0022BC  222effe4             move.l   -$1c(a6), d1
  0022C0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0022C4  41eeffa2             lea.l    -$5e(a6), a0
  0022C8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0022CC  6004                 bra.b    loc_22D2

loc_22CE:
  0022CE  206effec             movea.l  -$14(a6), a0

loc_22D2:
  0022D2  226effe8             movea.l  -$18(a6), a1
  0022D6  2290                 move.l   (a0), (a1)
  0022D8  236800040004         move.l   $4(a0), $4(a1)
  0022DE  336800080008         move.w   $8(a0), $8(a1)
  0022E4  206efff4             movea.l  -$c(a6), a0
  0022E8  700a                 moveq    #$a, d0
  0022EA  2228000c             move.l   $c(a0), d1
  0022EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0022F2  d3aeffe8             add.l    d1, -$18(a6)
  0022F6  206efff4             movea.l  -$c(a6), a0
  0022FA  2028001c             move.l   $1c(a0), d0
  0022FE  d1aeffe4             add.l    d0, -$1c(a6)
  002302  206efff4             movea.l  -$c(a6), a0
  002306  700a                 moveq    #$a, d0
  002308  2228002c             move.l   $2c(a0), d1
  00230C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002310  d3aeffec             add.l    d1, -$14(a6)
  002314  6000ff6c             bra.w    loc_2282

loc_2318:
  002318  4efa0018             jmp      loc_2332(pc)

loc_231C:
  00231C  700c                 moveq    #$c, d0
  00231E  6000fab4             bra.w    loc_1DD4
  002322  4efa000e             jmp      loc_2332(pc)

loc_2326:
  002326  0c8000000003         cmpi.l   #$3, d0
  00232C  6700ff38             beq.w    loc_2266
  002330  60ea                 bra.b    loc_231C

loc_2332:
  002332  4efa002e             jmp      loc_2362(pc)

loc_2336:
  002336  700c                 moveq    #$c, d0
  002338  6000fa9a             bra.w    loc_1DD4
  00233C  4efa0024             jmp      loc_2362(pc)

loc_2340:
  002340  0680fffffffe         addi.l   #$fffffffe, d0
  002346  6700fbc4             beq.w    loc_1F0C
  00234A  5380                 subq.l   #$1, d0
  00234C  6700fca6             beq.w    loc_1FF4
  002350  04800000000a         subi.l   #$a, d0
  002356  6700feee             beq.w    loc_2246
  00235A  5380                 subq.l   #$1, d0
  00235C  6700fee8             beq.w    loc_2246
  002360  60d4                 bra.b    loc_2336

loc_2362:
  002362  4efa0144             jmp      loc_24A8(pc)

loc_2366:
  002366  206efff4             movea.l  -$c(a6), a0
  00236A  2d680004ffe8         move.l   $4(a0), -$18(a6)
  002370  206efff4             movea.l  -$c(a6), a0
  002374  2d680008ffdc         move.l   $8(a0), -$24(a6)
  00237A  206efff4             movea.l  -$c(a6), a0
  00237E  20280010             move.l   $10(a0), d0
  002382  4efa00e2             jmp      loc_2466(pc)

loc_2386:
  002386  206efff4             movea.l  -$c(a6), a0
  00238A  2d680014fff0         move.l   $14(a0), -$10(a6)
  002390  206efff4             movea.l  -$c(a6), a0
  002394  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00239A  206efff4             movea.l  -$c(a6), a0
  00239E  20280020             move.l   $20(a0), d0
  0023A2  4efa00a2             jmp      loc_2446(pc)

loc_23A6:
  0023A6  206efff4             movea.l  -$c(a6), a0
  0023AA  2d680024ffec         move.l   $24(a0), -$14(a6)
  0023B0  206efff4             movea.l  -$c(a6), a0
  0023B4  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_23BA:
  0023BA  53aeffd8             subq.l   #$1, -$28(a6)
  0023BE  202effd8             move.l   -$28(a6), d0
  0023C2  5280                 addq.l   #$1, d0
  0023C4  4a80                 tst.l    d0
  0023C6  67000070             beq.w    loc_2438
  0023CA  202effec             move.l   -$14(a6), d0
  0023CE  222effe0             move.l   -$20(a6), d1
  0023D2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0023D6  2f00                 move.l   d0, -(a7)
  0023D8  202efff0             move.l   -$10(a6), d0
  0023DC  222effe4             move.l   -$1c(a6), d1
  0023E0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0023E4  221f                 move.l   (a7)+, d1
  0023E6  b280                 cmp.l    d0, d1
  0023E8  6f0e                 ble.b    loc_23F8
  0023EA  202efff0             move.l   -$10(a6), d0
  0023EE  222effe4             move.l   -$1c(a6), d1
  0023F2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0023F6  600c                 bra.b    loc_2404

loc_23F8:
  0023F8  202effec             move.l   -$14(a6), d0
  0023FC  222effe0             move.l   -$20(a6), d1
  002400  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79

loc_2404:
  002404  2400                 move.l   d0, d2
  002406  202effe8             move.l   -$18(a6), d0
  00240A  222effdc             move.l   -$24(a6), d1
  00240E  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  002412  206efff4             movea.l  -$c(a6), a0
  002416  2028000c             move.l   $c(a0), d0
  00241A  d1aeffdc             add.l    d0, -$24(a6)
  00241E  206efff4             movea.l  -$c(a6), a0
  002422  2028001c             move.l   $1c(a0), d0
  002426  d1aeffe4             add.l    d0, -$1c(a6)
  00242A  206efff4             movea.l  -$c(a6), a0
  00242E  2028002c             move.l   $2c(a0), d0
  002432  d1aeffe0             add.l    d0, -$20(a6)
  002436  6082                 bra.b    loc_23BA

loc_2438:
  002438  4efa001e             jmp      loc_2458(pc)

loc_243C:
  00243C  700c                 moveq    #$c, d0
  00243E  6000f994             bra.w    loc_1DD4
  002442  4efa0014             jmp      loc_2458(pc)

loc_2446:
  002446  0680fffffff3         addi.l   #$fffffff3, d0
  00244C  6700ff58             beq.w    loc_23A6
  002450  5380                 subq.l   #$1, d0
  002452  6700ff52             beq.w    loc_23A6
  002456  60e4                 bra.b    loc_243C

loc_2458:
  002458  4efa001e             jmp      loc_2478(pc)

loc_245C:
  00245C  700c                 moveq    #$c, d0
  00245E  6000f974             bra.w    loc_1DD4
  002462  4efa0014             jmp      loc_2478(pc)

loc_2466:
  002466  0680fffffff3         addi.l   #$fffffff3, d0
  00246C  6700ff18             beq.w    loc_2386
  002470  5380                 subq.l   #$1, d0
  002472  6700ff12             beq.w    loc_2386
  002476  60e4                 bra.b    loc_245C

loc_2478:
  002478  4efa002e             jmp      loc_24A8(pc)

loc_247C:
  00247C  700c                 moveq    #$c, d0
  00247E  6000f954             bra.w    loc_1DD4
  002482  4efa0024             jmp      loc_24A8(pc)

loc_2486:
  002486  0680fffffffe         addi.l   #$fffffffe, d0
  00248C  6700f802             beq.w    loc_1C90
  002490  5380                 subq.l   #$1, d0
  002492  6700fa50             beq.w    loc_1EE4
  002496  04800000000a         subi.l   #$a, d0
  00249C  6700fec8             beq.w    loc_2366
  0024A0  5380                 subq.l   #$1, d0
  0024A2  6700fec2             beq.w    loc_2366
  0024A6  60d4                 bra.b    loc_247C

loc_24A8:
  0024A8  4280                 clr.l    d0
  0024AA  6000f928             bra.w    loc_1DD4

JT199:
  0024AE  4e56ffa2             link.w   a6, #$ffa2
  0024B2  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0024B8  206efff4             movea.l  -$c(a6), a0
  0024BC  2d680030ffd8         move.l   $30(a0), -$28(a6)
  0024C2  206efff4             movea.l  -$c(a6), a0
  0024C6  2010                 move.l   (a0), d0
  0024C8  4efa0ecc             jmp      loc_3396(pc)

loc_24CC:
  0024CC  206efff4             movea.l  -$c(a6), a0
  0024D0  226efff4             movea.l  -$c(a6), a1
  0024D4  20290008             move.l   $8(a1), d0
  0024D8  e588                 lsl.l    #$2, d0
  0024DA  20680004             movea.l  $4(a0), a0
  0024DE  d1c0                 adda.l   d0, a0
  0024E0  2d48ffe8             move.l   a0, -$18(a6)
  0024E4  206efff4             movea.l  -$c(a6), a0
  0024E8  20280010             move.l   $10(a0), d0
  0024EC  4efa0380             jmp      loc_286E(pc)

loc_24F0:
  0024F0  206efff4             movea.l  -$c(a6), a0
  0024F4  226efff4             movea.l  -$c(a6), a1
  0024F8  20290018             move.l   $18(a1), d0
  0024FC  e588                 lsl.l    #$2, d0
  0024FE  20680014             movea.l  $14(a0), a0
  002502  d1c0                 adda.l   d0, a0
  002504  2d48fff0             move.l   a0, -$10(a6)
  002508  206efff4             movea.l  -$c(a6), a0
  00250C  20280020             move.l   $20(a0), d0
  002510  4efa01f4             jmp      loc_2706(pc)

loc_2514:
  002514  206efff4             movea.l  -$c(a6), a0
  002518  226efff4             movea.l  -$c(a6), a1
  00251C  20290028             move.l   $28(a1), d0
  002520  e588                 lsl.l    #$2, d0
  002522  20680024             movea.l  $24(a0), a0
  002526  d1c0                 adda.l   d0, a0
  002528  2d48ffec             move.l   a0, -$14(a6)

loc_252C:
  00252C  53aeffd8             subq.l   #$1, -$28(a6)
  002530  202effd8             move.l   -$28(a6), d0
  002534  5280                 addq.l   #$1, d0
  002536  4a80                 tst.l    d0
  002538  670000c6             beq.w    loc_2600
  00253C  206efff0             movea.l  -$10(a6), a0
  002540  2e10                 move.l   (a0), d7
  002542  6600000e             bne.w    loc_2552
  002546  206effec             movea.l  -$14(a6), a0
  00254A  2d50ffd4             move.l   (a0), -$2c(a6)
  00254E  4efa0018             jmp      loc_2568(pc)

loc_2552:
  002552  206effec             movea.l  -$14(a6), a0
  002556  226efff0             movea.l  -$10(a6), a1
  00255A  2011                 move.l   (a1), d0
  00255C  2210                 move.l   (a0), d1
  00255E  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  002562  2200                 move.l   d0, d1
  002564  2d41ffd4             move.l   d1, -$2c(a6)

loc_2568:
  002568  206efff0             movea.l  -$10(a6), a0
  00256C  2e10                 move.l   (a0), d7
  00256E  6f000030             ble.w    loc_25A0
  002572  2e2effd4             move.l   -$2c(a6), d7
  002576  6d0c                 blt.b    loc_2584
  002578  206efff0             movea.l  -$10(a6), a0
  00257C  202effd4             move.l   -$2c(a6), d0
  002580  b090                 cmp.l    (a0), d0
  002582  6f06                 ble.b    loc_258A

loc_2584:
  002584  103c0001             move.b   #$1, d0
  002588  6002                 bra.b    loc_258C

loc_258A:
  00258A  4200                 clr.b    d0

loc_258C:
  00258C  4a00                 tst.b    d0
  00258E  6700000c             beq.w    loc_259C
  002592  206efff0             movea.l  -$10(a6), a0
  002596  2010                 move.l   (a0), d0
  002598  d1aeffd4             add.l    d0, -$2c(a6)

loc_259C:
  00259C  4efa002c             jmp      loc_25CA(pc)

loc_25A0:
  0025A0  2e2effd4             move.l   -$2c(a6), d7
  0025A4  6e0c                 bgt.b    loc_25B2
  0025A6  206efff0             movea.l  -$10(a6), a0
  0025AA  202effd4             move.l   -$2c(a6), d0
  0025AE  b090                 cmp.l    (a0), d0
  0025B0  6c06                 bge.b    loc_25B8

loc_25B2:
  0025B2  103c0001             move.b   #$1, d0
  0025B6  6002                 bra.b    loc_25BA

loc_25B8:
  0025B8  4200                 clr.b    d0

loc_25BA:
  0025BA  4a00                 tst.b    d0
  0025BC  6700000c             beq.w    loc_25CA
  0025C0  206efff0             movea.l  -$10(a6), a0
  0025C4  2010                 move.l   (a0), d0
  0025C6  d1aeffd4             add.l    d0, -$2c(a6)

loc_25CA:
  0025CA  206effe8             movea.l  -$18(a6), a0
  0025CE  20aeffd4             move.l   -$2c(a6), (a0)
  0025D2  206efff4             movea.l  -$c(a6), a0
  0025D6  2028000c             move.l   $c(a0), d0
  0025DA  e588                 lsl.l    #$2, d0
  0025DC  d1aeffe8             add.l    d0, -$18(a6)
  0025E0  206efff4             movea.l  -$c(a6), a0
  0025E4  2028001c             move.l   $1c(a0), d0
  0025E8  e588                 lsl.l    #$2, d0
  0025EA  d1aefff0             add.l    d0, -$10(a6)
  0025EE  206efff4             movea.l  -$c(a6), a0
  0025F2  2028002c             move.l   $2c(a0), d0
  0025F6  e588                 lsl.l    #$2, d0
  0025F8  d1aeffec             add.l    d0, -$14(a6)
  0025FC  6000ff2e             bra.w    loc_252C

loc_2600:
  002600  4efa0120             jmp      loc_2722(pc)

loc_2604:
  002604  206efff4             movea.l  -$c(a6), a0
  002608  2d680024ffec         move.l   $24(a0), -$14(a6)
  00260E  206efff4             movea.l  -$c(a6), a0
  002612  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2618:
  002618  53aeffd8             subq.l   #$1, -$28(a6)
  00261C  202effd8             move.l   -$28(a6), d0
  002620  5280                 addq.l   #$1, d0
  002622  4a80                 tst.l    d0
  002624  670000d2             beq.w    loc_26F8
  002628  206efff0             movea.l  -$10(a6), a0
  00262C  2e10                 move.l   (a0), d7
  00262E  66000016             bne.w    loc_2646
  002632  202effec             move.l   -$14(a6), d0
  002636  222effe0             move.l   -$20(a6), d1
  00263A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00263E  2d40ffd4             move.l   d0, -$2c(a6)
  002642  4efa001e             jmp      loc_2662(pc)

loc_2646:
  002646  202effec             move.l   -$14(a6), d0
  00264A  222effe0             move.l   -$20(a6), d1
  00264E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002652  206efff0             movea.l  -$10(a6), a0
  002656  2210                 move.l   (a0), d1
  002658  c141                 exg.l    d0, d1
  00265A  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  00265E  2d40ffd4             move.l   d0, -$2c(a6)

loc_2662:
  002662  206efff0             movea.l  -$10(a6), a0
  002666  2e10                 move.l   (a0), d7
  002668  6f000030             ble.w    loc_269A
  00266C  2e2effd4             move.l   -$2c(a6), d7
  002670  6d0c                 blt.b    loc_267E
  002672  206efff0             movea.l  -$10(a6), a0
  002676  202effd4             move.l   -$2c(a6), d0
  00267A  b090                 cmp.l    (a0), d0
  00267C  6f06                 ble.b    loc_2684

loc_267E:
  00267E  103c0001             move.b   #$1, d0
  002682  6002                 bra.b    loc_2686

loc_2684:
  002684  4200                 clr.b    d0

loc_2686:
  002686  4a00                 tst.b    d0
  002688  6700000c             beq.w    loc_2696
  00268C  206efff0             movea.l  -$10(a6), a0
  002690  2010                 move.l   (a0), d0
  002692  d1aeffd4             add.l    d0, -$2c(a6)

loc_2696:
  002696  4efa002c             jmp      loc_26C4(pc)

loc_269A:
  00269A  2e2effd4             move.l   -$2c(a6), d7
  00269E  6e0c                 bgt.b    loc_26AC
  0026A0  206efff0             movea.l  -$10(a6), a0
  0026A4  202effd4             move.l   -$2c(a6), d0
  0026A8  b090                 cmp.l    (a0), d0
  0026AA  6c06                 bge.b    loc_26B2

loc_26AC:
  0026AC  103c0001             move.b   #$1, d0
  0026B0  6002                 bra.b    loc_26B4

loc_26B2:
  0026B2  4200                 clr.b    d0

loc_26B4:
  0026B4  4a00                 tst.b    d0
  0026B6  6700000c             beq.w    loc_26C4
  0026BA  206efff0             movea.l  -$10(a6), a0
  0026BE  2010                 move.l   (a0), d0
  0026C0  d1aeffd4             add.l    d0, -$2c(a6)

loc_26C4:
  0026C4  206effe8             movea.l  -$18(a6), a0
  0026C8  20aeffd4             move.l   -$2c(a6), (a0)
  0026CC  206efff4             movea.l  -$c(a6), a0
  0026D0  2028000c             move.l   $c(a0), d0
  0026D4  e588                 lsl.l    #$2, d0
  0026D6  d1aeffe8             add.l    d0, -$18(a6)
  0026DA  206efff4             movea.l  -$c(a6), a0
  0026DE  2028001c             move.l   $1c(a0), d0
  0026E2  e588                 lsl.l    #$2, d0
  0026E4  d1aefff0             add.l    d0, -$10(a6)
  0026E8  206efff4             movea.l  -$c(a6), a0
  0026EC  2028002c             move.l   $2c(a0), d0
  0026F0  d1aeffe0             add.l    d0, -$20(a6)
  0026F4  6000ff22             bra.w    loc_2618

loc_26F8:
  0026F8  4efa0028             jmp      loc_2722(pc)

loc_26FC:
  0026FC  700c                 moveq    #$c, d0

loc_26FE:
  0026FE  4e5e                 unlk     a6
  002700  4e75                 rts
  002702  4efa001e             jmp      loc_2722(pc)

loc_2706:
  002706  0680fffffffe         addi.l   #$fffffffe, d0
  00270C  6700fe06             beq.w    loc_2514
  002710  04800000000b         subi.l   #$b, d0
  002716  6700feec             beq.w    loc_2604
  00271A  5380                 subq.l   #$1, d0
  00271C  6700fee6             beq.w    loc_2604
  002720  60da                 bra.b    loc_26FC

loc_2722:
  002722  4efa0166             jmp      loc_288A(pc)

loc_2726:
  002726  206efff4             movea.l  -$c(a6), a0
  00272A  2d680014fff0         move.l   $14(a0), -$10(a6)
  002730  206efff4             movea.l  -$c(a6), a0
  002734  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00273A  206efff4             movea.l  -$c(a6), a0
  00273E  20280020             move.l   $20(a0), d0
  002742  4efa0110             jmp      loc_2854(pc)

loc_2746:
  002746  206efff4             movea.l  -$c(a6), a0
  00274A  226efff4             movea.l  -$c(a6), a1
  00274E  20290028             move.l   $28(a1), d0
  002752  e588                 lsl.l    #$2, d0
  002754  20680024             movea.l  $24(a0), a0
  002758  d1c0                 adda.l   d0, a0
  00275A  2d48ffec             move.l   a0, -$14(a6)

loc_275E:
  00275E  53aeffd8             subq.l   #$1, -$28(a6)
  002762  202effd8             move.l   -$28(a6), d0
  002766  5280                 addq.l   #$1, d0
  002768  4a80                 tst.l    d0
  00276A  670000da             beq.w    loc_2846
  00276E  202efff0             move.l   -$10(a6), d0
  002772  222effe4             move.l   -$1c(a6), d1
  002776  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00277A  4a80                 tst.l    d0
  00277C  6600000e             bne.w    loc_278C
  002780  206effec             movea.l  -$14(a6), a0
  002784  2d50ffd4             move.l   (a0), -$2c(a6)
  002788  4efa001e             jmp      loc_27A8(pc)

loc_278C:
  00278C  202efff0             move.l   -$10(a6), d0
  002790  222effe4             move.l   -$1c(a6), d1
  002794  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002798  206effec             movea.l  -$14(a6), a0
  00279C  2210                 move.l   (a0), d1
  00279E  4ead015a             jsr      $15a(a5)                        ; -> CODE 1 LDIVS (JT42)
  0027A2  2200                 move.l   d0, d1
  0027A4  2d41ffd4             move.l   d1, -$2c(a6)

loc_27A8:
  0027A8  202efff0             move.l   -$10(a6), d0
  0027AC  222effe4             move.l   -$1c(a6), d1
  0027B0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0027B4  4a80                 tst.l    d0
  0027B6  6f000030             ble.w    loc_27E8
  0027BA  2e2effd4             move.l   -$2c(a6), d7
  0027BE  6d10                 blt.b    loc_27D0
  0027C0  202efff0             move.l   -$10(a6), d0
  0027C4  222effe4             move.l   -$1c(a6), d1
  0027C8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0027CC  b0aeffd4             cmp.l    -$2c(a6), d0

loc_27D0:
  0027D0  6c000012             bge.w    loc_27E4
  0027D4  202efff0             move.l   -$10(a6), d0
  0027D8  222effe4             move.l   -$1c(a6), d1
  0027DC  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0027E0  d1aeffd4             add.l    d0, -$2c(a6)

loc_27E4:
  0027E4  4efa002c             jmp      loc_2812(pc)

loc_27E8:
  0027E8  2e2effd4             move.l   -$2c(a6), d7
  0027EC  6e10                 bgt.b    loc_27FE
  0027EE  202efff0             move.l   -$10(a6), d0
  0027F2  222effe4             move.l   -$1c(a6), d1
  0027F6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0027FA  b0aeffd4             cmp.l    -$2c(a6), d0

loc_27FE:
  0027FE  6f000012             ble.w    loc_2812
  002802  202efff0             move.l   -$10(a6), d0
  002806  222effe4             move.l   -$1c(a6), d1
  00280A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00280E  d1aeffd4             add.l    d0, -$2c(a6)

loc_2812:
  002812  206effe8             movea.l  -$18(a6), a0
  002816  20aeffd4             move.l   -$2c(a6), (a0)
  00281A  206efff4             movea.l  -$c(a6), a0
  00281E  2028000c             move.l   $c(a0), d0
  002822  e588                 lsl.l    #$2, d0
  002824  d1aeffe8             add.l    d0, -$18(a6)
  002828  206efff4             movea.l  -$c(a6), a0
  00282C  2028001c             move.l   $1c(a0), d0
  002830  d1aeffe4             add.l    d0, -$1c(a6)
  002834  206efff4             movea.l  -$c(a6), a0
  002838  2028002c             move.l   $2c(a0), d0
  00283C  e588                 lsl.l    #$2, d0
  00283E  d1aeffec             add.l    d0, -$14(a6)
  002842  6000ff1a             bra.w    loc_275E

loc_2846:
  002846  4efa0018             jmp      loc_2860(pc)

loc_284A:
  00284A  700c                 moveq    #$c, d0
  00284C  6000feb0             bra.w    loc_26FE
  002850  4efa000e             jmp      loc_2860(pc)

loc_2854:
  002854  0c8000000002         cmpi.l   #$2, d0
  00285A  6700feea             beq.w    loc_2746
  00285E  60ea                 bra.b    loc_284A

loc_2860:
  002860  4efa0028             jmp      loc_288A(pc)

loc_2864:
  002864  700c                 moveq    #$c, d0
  002866  6000fe96             bra.w    loc_26FE
  00286A  4efa001e             jmp      loc_288A(pc)

loc_286E:
  00286E  0680fffffffe         addi.l   #$fffffffe, d0
  002874  6700fc7a             beq.w    loc_24F0
  002878  04800000000b         subi.l   #$b, d0
  00287E  6700fea6             beq.w    loc_2726
  002882  5380                 subq.l   #$1, d0
  002884  6700fea0             beq.w    loc_2726
  002888  60da                 bra.b    loc_2864

loc_288A:
  00288A  4efa0b2c             jmp      loc_33B8(pc)

loc_288E:
  00288E  206efff4             movea.l  -$c(a6), a0
  002892  226efff4             movea.l  -$c(a6), a1
  002896  700a                 moveq    #$a, d0
  002898  22290008             move.l   $8(a1), d1
  00289C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0028A0  20680004             movea.l  $4(a0), a0
  0028A4  d1c1                 adda.l   d1, a0
  0028A6  2d48ffe8             move.l   a0, -$18(a6)
  0028AA  206efff4             movea.l  -$c(a6), a0
  0028AE  20280010             move.l   $10(a0), d0
  0028B2  4efa09ce             jmp      loc_3282(pc)

loc_28B6:
  0028B6  206efff4             movea.l  -$c(a6), a0
  0028BA  226efff4             movea.l  -$c(a6), a1
  0028BE  20290018             move.l   $18(a1), d0
  0028C2  e588                 lsl.l    #$2, d0
  0028C4  20680014             movea.l  $14(a0), a0
  0028C8  d1c0                 adda.l   d0, a0
  0028CA  2d48fff0             move.l   a0, -$10(a6)
  0028CE  206efff4             movea.l  -$c(a6), a0
  0028D2  20280020             move.l   $20(a0), d0
  0028D6  4efa01f6             jmp      loc_2ACE(pc)

loc_28DA:
  0028DA  206efff4             movea.l  -$c(a6), a0
  0028DE  226efff4             movea.l  -$c(a6), a1
  0028E2  700a                 moveq    #$a, d0
  0028E4  22290028             move.l   $28(a1), d1
  0028E8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0028EC  20680024             movea.l  $24(a0), a0
  0028F0  d1c1                 adda.l   d1, a0
  0028F2  2d48ffec             move.l   a0, -$14(a6)

loc_28F6:
  0028F6  53aeffd8             subq.l   #$1, -$28(a6)
  0028FA  202effd8             move.l   -$28(a6), d0
  0028FE  5280                 addq.l   #$1, d0
  002900  4a80                 tst.l    d0
  002902  670001bc             beq.w    loc_2AC0
  002906  206efff0             movea.l  -$10(a6), a0
  00290A  2e10                 move.l   (a0), d7
  00290C  6600001a             bne.w    loc_2928
  002910  206effec             movea.l  -$14(a6), a0
  002914  2d50ffca             move.l   (a0), -$36(a6)
  002918  2d680004ffce         move.l   $4(a0), -$32(a6)
  00291E  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  002924  4efa0042             jmp      loc_2968(pc)

loc_2928:
  002928  206effec             movea.l  -$14(a6), a0
  00292C  226efff0             movea.l  -$10(a6), a1
  002930  2d50ffa2             move.l   (a0), -$5e(a6)
  002934  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  00293A  3d680008ffaa         move.w   $8(a0), -$56(a6)
  002940  2011                 move.l   (a1), d0
  002942  41eeffac             lea.l    -$54(a6), a0
  002946  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00294A  2f08                 move.l   a0, -(a7)
  00294C  486effa2             pea.l    -$5e(a6)
  002950  3f3c000c             move.w   #$c, -(a7)
  002954  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  002956  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  00295C  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002962  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2968:
  002968  206efff0             movea.l  -$10(a6), a0
  00296C  2010                 move.l   (a0), d0
  00296E  41eeffa2             lea.l    -$5e(a6), a0
  002972  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002976  2f08                 move.l   a0, -(a7)
  002978  487a102e             pea.l    $39a8(pc)
  00297C  3f3c000a             move.w   #$a, -(a7)
  002980  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002982  6400007c             bcc.w    loc_2A00
  002986  487a1020             pea.l    $39a8(pc)
  00298A  486effca             pea.l    -$36(a6)
  00298E  3f3c000a             move.w   #$a, -(a7)
  002992  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002994  651c                 bcs.b    loc_29B2
  002996  206efff0             movea.l  -$10(a6), a0
  00299A  2010                 move.l   (a0), d0
  00299C  41eeffa2             lea.l    -$5e(a6), a0
  0029A0  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0029A4  2f08                 move.l   a0, -(a7)
  0029A6  486effca             pea.l    -$36(a6)
  0029AA  3f3c000a             move.w   #$a, -(a7)
  0029AE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0029B0  6f06                 ble.b    loc_29B8

loc_29B2:
  0029B2  103c0001             move.b   #$1, d0
  0029B6  6002                 bra.b    loc_29BA

loc_29B8:
  0029B8  4200                 clr.b    d0

loc_29BA:
  0029BA  4a00                 tst.b    d0
  0029BC  6700003e             beq.w    loc_29FC
  0029C0  206efff0             movea.l  -$10(a6), a0
  0029C4  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  0029CA  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  0029D0  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  0029D6  2010                 move.l   (a0), d0
  0029D8  41eeffac             lea.l    -$54(a6), a0
  0029DC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0029E0  2f08                 move.l   a0, -(a7)
  0029E2  486effa2             pea.l    -$5e(a6)
  0029E6  4267                 clr.w    -(a7)
  0029E8  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0029EA  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  0029F0  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  0029F6  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_29FC:
  0029FC  4efa0078             jmp      loc_2A76(pc)

loc_2A00:
  002A00  487a0fa6             pea.l    $39a8(pc)
  002A04  486effca             pea.l    -$36(a6)
  002A08  3f3c000a             move.w   #$a, -(a7)
  002A0C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002A0E  6e1c                 bgt.b    loc_2A2C
  002A10  206efff0             movea.l  -$10(a6), a0
  002A14  2010                 move.l   (a0), d0
  002A16  41eeffa2             lea.l    -$5e(a6), a0
  002A1A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002A1E  2f08                 move.l   a0, -(a7)
  002A20  486effca             pea.l    -$36(a6)
  002A24  3f3c000a             move.w   #$a, -(a7)
  002A28  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002A2A  6406                 bcc.b    loc_2A32

loc_2A2C:
  002A2C  103c0001             move.b   #$1, d0
  002A30  6002                 bra.b    loc_2A34

loc_2A32:
  002A32  4200                 clr.b    d0

loc_2A34:
  002A34  4a00                 tst.b    d0
  002A36  6700003e             beq.w    loc_2A76
  002A3A  206efff0             movea.l  -$10(a6), a0
  002A3E  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002A44  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002A4A  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002A50  2010                 move.l   (a0), d0
  002A52  41eeffac             lea.l    -$54(a6), a0
  002A56  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002A5A  2f08                 move.l   a0, -(a7)
  002A5C  486effa2             pea.l    -$5e(a6)
  002A60  4267                 clr.w    -(a7)
  002A62  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002A64  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002A6A  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002A70  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2A76:
  002A76  206effe8             movea.l  -$18(a6), a0
  002A7A  20aeffca             move.l   -$36(a6), (a0)
  002A7E  216effce0004         move.l   -$32(a6), $4(a0)
  002A84  316effd20008         move.w   -$2e(a6), $8(a0)
  002A8A  206efff4             movea.l  -$c(a6), a0
  002A8E  700a                 moveq    #$a, d0
  002A90  2228000c             move.l   $c(a0), d1
  002A94  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002A98  d3aeffe8             add.l    d1, -$18(a6)
  002A9C  206efff4             movea.l  -$c(a6), a0
  002AA0  2028001c             move.l   $1c(a0), d0
  002AA4  e588                 lsl.l    #$2, d0
  002AA6  d1aefff0             add.l    d0, -$10(a6)
  002AAA  206efff4             movea.l  -$c(a6), a0
  002AAE  700a                 moveq    #$a, d0
  002AB0  2228002c             move.l   $2c(a0), d1
  002AB4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002AB8  d3aeffec             add.l    d1, -$14(a6)
  002ABC  6000fe38             bra.w    loc_28F6

loc_2AC0:
  002AC0  4efa0018             jmp      loc_2ADA(pc)

loc_2AC4:
  002AC4  700c                 moveq    #$c, d0
  002AC6  6000fc36             bra.w    loc_26FE
  002ACA  4efa000e             jmp      loc_2ADA(pc)

loc_2ACE:
  002ACE  0c8000000003         cmpi.l   #$3, d0
  002AD4  6700fe04             beq.w    loc_28DA
  002AD8  60ea                 bra.b    loc_2AC4

loc_2ADA:
  002ADA  4efa07c8             jmp      loc_32A4(pc)

loc_2ADE:
  002ADE  206efff4             movea.l  -$c(a6), a0
  002AE2  226efff4             movea.l  -$c(a6), a1
  002AE6  700a                 moveq    #$a, d0
  002AE8  22290018             move.l   $18(a1), d1
  002AEC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002AF0  20680014             movea.l  $14(a0), a0
  002AF4  d1c1                 adda.l   d1, a0
  002AF6  2d48fff0             move.l   a0, -$10(a6)
  002AFA  206efff4             movea.l  -$c(a6), a0
  002AFE  20280020             move.l   $20(a0), d0
  002B02  4efa0500             jmp      loc_3004(pc)

loc_2B06:
  002B06  206efff4             movea.l  -$c(a6), a0
  002B0A  226efff4             movea.l  -$c(a6), a1
  002B0E  20290028             move.l   $28(a1), d0
  002B12  e588                 lsl.l    #$2, d0
  002B14  20680024             movea.l  $24(a0), a0
  002B18  d1c0                 adda.l   d0, a0
  002B1A  2d48ffec             move.l   a0, -$14(a6)

loc_2B1E:
  002B1E  53aeffd8             subq.l   #$1, -$28(a6)
  002B22  202effd8             move.l   -$28(a6), d0
  002B26  5280                 addq.l   #$1, d0
  002B28  4a80                 tst.l    d0
  002B2A  67000172             beq.w    loc_2C9E
  002B2E  206efff0             movea.l  -$10(a6), a0
  002B32  4ead00a2             jsr      $a2(a5)                         ; -> CODE 1 _X2B (JT16)
  002B36  66000014             bne.w    loc_2B4C
  002B3A  206effec             movea.l  -$14(a6), a0
  002B3E  2010                 move.l   (a0), d0
  002B40  41eeffca             lea.l    -$36(a6), a0
  002B44  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002B48  4efa002e             jmp      loc_2B78(pc)

loc_2B4C:
  002B4C  206effec             movea.l  -$14(a6), a0
  002B50  226efff0             movea.l  -$10(a6), a1
  002B54  2010                 move.l   (a0), d0
  002B56  41eeffa2             lea.l    -$5e(a6), a0
  002B5A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002B5E  4851                 pea.l    (a1)
  002B60  2f08                 move.l   a0, -(a7)
  002B62  3f3c000c             move.w   #$c, -(a7)
  002B66  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  002B68  2d50ffca             move.l   (a0), -$36(a6)
  002B6C  2d680004ffce         move.l   $4(a0), -$32(a6)
  002B72  3d680008ffd2         move.w   $8(a0), -$2e(a6)

loc_2B78:
  002B78  206efff0             movea.l  -$10(a6), a0
  002B7C  487a0e2a             pea.l    $39a8(pc)
  002B80  4850                 pea.l    (a0)
  002B82  3f3c000a             move.w   #$a, -(a7)
  002B86  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002B88  6f000068             ble.w    loc_2BF2
  002B8C  487a0e1a             pea.l    $39a8(pc)
  002B90  486effca             pea.l    -$36(a6)
  002B94  3f3c000a             move.w   #$a, -(a7)
  002B98  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002B9A  6512                 bcs.b    loc_2BAE
  002B9C  206efff0             movea.l  -$10(a6), a0
  002BA0  4850                 pea.l    (a0)
  002BA2  486effca             pea.l    -$36(a6)
  002BA6  3f3c000a             move.w   #$a, -(a7)
  002BAA  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002BAC  6f06                 ble.b    loc_2BB4

loc_2BAE:
  002BAE  103c0001             move.b   #$1, d0
  002BB2  6002                 bra.b    loc_2BB6

loc_2BB4:
  002BB4  4200                 clr.b    d0

loc_2BB6:
  002BB6  4a00                 tst.b    d0
  002BB8  67000034             beq.w    loc_2BEE
  002BBC  206efff0             movea.l  -$10(a6), a0
  002BC0  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002BC6  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002BCC  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002BD2  4850                 pea.l    (a0)
  002BD4  486effa2             pea.l    -$5e(a6)
  002BD8  4267                 clr.w    -(a7)
  002BDA  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002BDC  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002BE2  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002BE8  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2BEE:
  002BEE  4efa0064             jmp      loc_2C54(pc)

loc_2BF2:
  002BF2  487a0db4             pea.l    $39a8(pc)
  002BF6  486effca             pea.l    -$36(a6)
  002BFA  3f3c000a             move.w   #$a, -(a7)
  002BFE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002C00  6e12                 bgt.b    loc_2C14
  002C02  206efff0             movea.l  -$10(a6), a0
  002C06  4850                 pea.l    (a0)
  002C08  486effca             pea.l    -$36(a6)
  002C0C  3f3c000a             move.w   #$a, -(a7)
  002C10  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002C12  6406                 bcc.b    loc_2C1A

loc_2C14:
  002C14  103c0001             move.b   #$1, d0
  002C18  6002                 bra.b    loc_2C1C

loc_2C1A:
  002C1A  4200                 clr.b    d0

loc_2C1C:
  002C1C  4a00                 tst.b    d0
  002C1E  67000034             beq.w    loc_2C54
  002C22  206efff0             movea.l  -$10(a6), a0
  002C26  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002C2C  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002C32  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002C38  4850                 pea.l    (a0)
  002C3A  486effa2             pea.l    -$5e(a6)
  002C3E  4267                 clr.w    -(a7)
  002C40  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002C42  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002C48  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002C4E  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2C54:
  002C54  206effe8             movea.l  -$18(a6), a0
  002C58  20aeffca             move.l   -$36(a6), (a0)
  002C5C  216effce0004         move.l   -$32(a6), $4(a0)
  002C62  316effd20008         move.w   -$2e(a6), $8(a0)
  002C68  206efff4             movea.l  -$c(a6), a0
  002C6C  700a                 moveq    #$a, d0
  002C6E  2228000c             move.l   $c(a0), d1
  002C72  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002C76  d3aeffe8             add.l    d1, -$18(a6)
  002C7A  206efff4             movea.l  -$c(a6), a0
  002C7E  700a                 moveq    #$a, d0
  002C80  2228001c             move.l   $1c(a0), d1
  002C84  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002C88  d3aefff0             add.l    d1, -$10(a6)
  002C8C  206efff4             movea.l  -$c(a6), a0
  002C90  2028002c             move.l   $2c(a0), d0
  002C94  e588                 lsl.l    #$2, d0
  002C96  d1aeffec             add.l    d0, -$14(a6)
  002C9A  6000fe82             bra.w    loc_2B1E

loc_2C9E:
  002C9E  4efa0386             jmp      loc_3026(pc)

loc_2CA2:
  002CA2  206efff4             movea.l  -$c(a6), a0
  002CA6  226efff4             movea.l  -$c(a6), a1
  002CAA  700a                 moveq    #$a, d0
  002CAC  22290028             move.l   $28(a1), d1
  002CB0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002CB4  20680024             movea.l  $24(a0), a0
  002CB8  d1c1                 adda.l   d1, a0
  002CBA  2d48ffec             move.l   a0, -$14(a6)

loc_2CBE:
  002CBE  53aeffd8             subq.l   #$1, -$28(a6)
  002CC2  202effd8             move.l   -$28(a6), d0
  002CC6  5280                 addq.l   #$1, d0
  002CC8  4a80                 tst.l    d0
  002CCA  67000186             beq.w    loc_2E52
  002CCE  206efff0             movea.l  -$10(a6), a0
  002CD2  4ead00a2             jsr      $a2(a5)                         ; -> CODE 1 _X2B (JT16)
  002CD6  6600001a             bne.w    loc_2CF2
  002CDA  206effec             movea.l  -$14(a6), a0
  002CDE  2d50ffca             move.l   (a0), -$36(a6)
  002CE2  2d680004ffce         move.l   $4(a0), -$32(a6)
  002CE8  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  002CEE  4efa0038             jmp      loc_2D28(pc)

loc_2CF2:
  002CF2  206effec             movea.l  -$14(a6), a0
  002CF6  226efff0             movea.l  -$10(a6), a1
  002CFA  2d50ffa2             move.l   (a0), -$5e(a6)
  002CFE  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  002D04  3d680008ffaa         move.w   $8(a0), -$56(a6)
  002D0A  4851                 pea.l    (a1)
  002D0C  486effa2             pea.l    -$5e(a6)
  002D10  3f3c000c             move.w   #$c, -(a7)
  002D14  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  002D16  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002D1C  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002D22  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2D28:
  002D28  206efff0             movea.l  -$10(a6), a0
  002D2C  487a0c7a             pea.l    $39a8(pc)
  002D30  4850                 pea.l    (a0)
  002D32  3f3c000a             move.w   #$a, -(a7)
  002D36  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D38  6f000068             ble.w    loc_2DA2
  002D3C  487a0c6a             pea.l    $39a8(pc)
  002D40  486effca             pea.l    -$36(a6)
  002D44  3f3c000a             move.w   #$a, -(a7)
  002D48  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D4A  6512                 bcs.b    loc_2D5E
  002D4C  206efff0             movea.l  -$10(a6), a0
  002D50  4850                 pea.l    (a0)
  002D52  486effca             pea.l    -$36(a6)
  002D56  3f3c000a             move.w   #$a, -(a7)
  002D5A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002D5C  6f06                 ble.b    loc_2D64

loc_2D5E:
  002D5E  103c0001             move.b   #$1, d0
  002D62  6002                 bra.b    loc_2D66

loc_2D64:
  002D64  4200                 clr.b    d0

loc_2D66:
  002D66  4a00                 tst.b    d0
  002D68  67000034             beq.w    loc_2D9E
  002D6C  206efff0             movea.l  -$10(a6), a0
  002D70  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002D76  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002D7C  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002D82  4850                 pea.l    (a0)
  002D84  486effa2             pea.l    -$5e(a6)
  002D88  4267                 clr.w    -(a7)
  002D8A  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002D8C  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002D92  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002D98  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2D9E:
  002D9E  4efa0064             jmp      loc_2E04(pc)

loc_2DA2:
  002DA2  487a0c04             pea.l    $39a8(pc)
  002DA6  486effca             pea.l    -$36(a6)
  002DAA  3f3c000a             move.w   #$a, -(a7)
  002DAE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002DB0  6e12                 bgt.b    loc_2DC4
  002DB2  206efff0             movea.l  -$10(a6), a0
  002DB6  4850                 pea.l    (a0)
  002DB8  486effca             pea.l    -$36(a6)
  002DBC  3f3c000a             move.w   #$a, -(a7)
  002DC0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002DC2  6406                 bcc.b    loc_2DCA

loc_2DC4:
  002DC4  103c0001             move.b   #$1, d0
  002DC8  6002                 bra.b    loc_2DCC

loc_2DCA:
  002DCA  4200                 clr.b    d0

loc_2DCC:
  002DCC  4a00                 tst.b    d0
  002DCE  67000034             beq.w    loc_2E04
  002DD2  206efff0             movea.l  -$10(a6), a0
  002DD6  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002DDC  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002DE2  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002DE8  4850                 pea.l    (a0)
  002DEA  486effa2             pea.l    -$5e(a6)
  002DEE  4267                 clr.w    -(a7)
  002DF0  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002DF2  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002DF8  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002DFE  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2E04:
  002E04  206effe8             movea.l  -$18(a6), a0
  002E08  20aeffca             move.l   -$36(a6), (a0)
  002E0C  216effce0004         move.l   -$32(a6), $4(a0)
  002E12  316effd20008         move.w   -$2e(a6), $8(a0)
  002E18  206efff4             movea.l  -$c(a6), a0
  002E1C  700a                 moveq    #$a, d0
  002E1E  2228000c             move.l   $c(a0), d1
  002E22  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002E26  d3aeffe8             add.l    d1, -$18(a6)
  002E2A  206efff4             movea.l  -$c(a6), a0
  002E2E  700a                 moveq    #$a, d0
  002E30  2228001c             move.l   $1c(a0), d1
  002E34  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002E38  d3aefff0             add.l    d1, -$10(a6)
  002E3C  206efff4             movea.l  -$c(a6), a0
  002E40  700a                 moveq    #$a, d0
  002E42  2228002c             move.l   $2c(a0), d1
  002E46  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002E4A  d3aeffec             add.l    d1, -$14(a6)
  002E4E  6000fe6e             bra.w    loc_2CBE

loc_2E52:
  002E52  4efa01d2             jmp      loc_3026(pc)

loc_2E56:
  002E56  206efff4             movea.l  -$c(a6), a0
  002E5A  2d680024ffec         move.l   $24(a0), -$14(a6)
  002E60  206efff4             movea.l  -$c(a6), a0
  002E64  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_2E6A:
  002E6A  53aeffd8             subq.l   #$1, -$28(a6)
  002E6E  202effd8             move.l   -$28(a6), d0
  002E72  5280                 addq.l   #$1, d0
  002E74  4a80                 tst.l    d0
  002E76  6700017e             beq.w    loc_2FF6
  002E7A  206efff0             movea.l  -$10(a6), a0
  002E7E  4ead00a2             jsr      $a2(a5)                         ; -> CODE 1 _X2B (JT16)
  002E82  6600001a             bne.w    loc_2E9E
  002E86  202effec             move.l   -$14(a6), d0
  002E8A  222effe0             move.l   -$20(a6), d1
  002E8E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002E92  41eeffca             lea.l    -$36(a6), a0
  002E96  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002E9A  4efa0036             jmp      loc_2ED2(pc)

loc_2E9E:
  002E9E  202effec             move.l   -$14(a6), d0
  002EA2  222effe0             move.l   -$20(a6), d1
  002EA6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002EAA  206efff0             movea.l  -$10(a6), a0
  002EAE  2248                 movea.l  a0, a1
  002EB0  41eeffa2             lea.l    -$5e(a6), a0
  002EB4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  002EB8  4851                 pea.l    (a1)
  002EBA  2f08                 move.l   a0, -(a7)
  002EBC  3f3c000c             move.w   #$c, -(a7)
  002EC0  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  002EC2  2d50ffca             move.l   (a0), -$36(a6)
  002EC6  2d680004ffce         move.l   $4(a0), -$32(a6)
  002ECC  3d680008ffd2         move.w   $8(a0), -$2e(a6)

loc_2ED2:
  002ED2  206efff0             movea.l  -$10(a6), a0
  002ED6  487a0ad0             pea.l    $39a8(pc)
  002EDA  4850                 pea.l    (a0)
  002EDC  3f3c000a             move.w   #$a, -(a7)
  002EE0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002EE2  6f000068             ble.w    loc_2F4C
  002EE6  487a0ac0             pea.l    $39a8(pc)
  002EEA  486effca             pea.l    -$36(a6)
  002EEE  3f3c000a             move.w   #$a, -(a7)
  002EF2  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002EF4  6512                 bcs.b    loc_2F08
  002EF6  206efff0             movea.l  -$10(a6), a0
  002EFA  4850                 pea.l    (a0)
  002EFC  486effca             pea.l    -$36(a6)
  002F00  3f3c000a             move.w   #$a, -(a7)
  002F04  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002F06  6f06                 ble.b    loc_2F0E

loc_2F08:
  002F08  103c0001             move.b   #$1, d0
  002F0C  6002                 bra.b    loc_2F10

loc_2F0E:
  002F0E  4200                 clr.b    d0

loc_2F10:
  002F10  4a00                 tst.b    d0
  002F12  67000034             beq.w    loc_2F48
  002F16  206efff0             movea.l  -$10(a6), a0
  002F1A  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002F20  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002F26  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002F2C  4850                 pea.l    (a0)
  002F2E  486effa2             pea.l    -$5e(a6)
  002F32  4267                 clr.w    -(a7)
  002F34  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002F36  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002F3C  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002F42  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2F48:
  002F48  4efa0064             jmp      loc_2FAE(pc)

loc_2F4C:
  002F4C  487a0a5a             pea.l    $39a8(pc)
  002F50  486effca             pea.l    -$36(a6)
  002F54  3f3c000a             move.w   #$a, -(a7)
  002F58  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002F5A  6e12                 bgt.b    loc_2F6E
  002F5C  206efff0             movea.l  -$10(a6), a0
  002F60  4850                 pea.l    (a0)
  002F62  486effca             pea.l    -$36(a6)
  002F66  3f3c000a             move.w   #$a, -(a7)
  002F6A  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  002F6C  6406                 bcc.b    loc_2F74

loc_2F6E:
  002F6E  103c0001             move.b   #$1, d0
  002F72  6002                 bra.b    loc_2F76

loc_2F74:
  002F74  4200                 clr.b    d0

loc_2F76:
  002F76  4a00                 tst.b    d0
  002F78  67000034             beq.w    loc_2FAE
  002F7C  206efff0             movea.l  -$10(a6), a0
  002F80  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  002F86  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  002F8C  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  002F92  4850                 pea.l    (a0)
  002F94  486effa2             pea.l    -$5e(a6)
  002F98  4267                 clr.w    -(a7)
  002F9A  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  002F9C  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  002FA2  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  002FA8  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_2FAE:
  002FAE  206effe8             movea.l  -$18(a6), a0
  002FB2  20aeffca             move.l   -$36(a6), (a0)
  002FB6  216effce0004         move.l   -$32(a6), $4(a0)
  002FBC  316effd20008         move.w   -$2e(a6), $8(a0)
  002FC2  206efff4             movea.l  -$c(a6), a0
  002FC6  700a                 moveq    #$a, d0
  002FC8  2228000c             move.l   $c(a0), d1
  002FCC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002FD0  d3aeffe8             add.l    d1, -$18(a6)
  002FD4  206efff4             movea.l  -$c(a6), a0
  002FD8  700a                 moveq    #$a, d0
  002FDA  2228001c             move.l   $1c(a0), d1
  002FDE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  002FE2  d3aefff0             add.l    d1, -$10(a6)
  002FE6  206efff4             movea.l  -$c(a6), a0
  002FEA  2028002c             move.l   $2c(a0), d0
  002FEE  d1aeffe0             add.l    d0, -$20(a6)
  002FF2  6000fe76             bra.w    loc_2E6A

loc_2FF6:
  002FF6  4efa002e             jmp      loc_3026(pc)

loc_2FFA:
  002FFA  700c                 moveq    #$c, d0
  002FFC  6000f700             bra.w    loc_26FE
  003000  4efa0024             jmp      loc_3026(pc)

loc_3004:
  003004  0680fffffffe         addi.l   #$fffffffe, d0
  00300A  6700fafa             beq.w    loc_2B06
  00300E  5380                 subq.l   #$1, d0
  003010  6700fc90             beq.w    loc_2CA2
  003014  04800000000a         subi.l   #$a, d0
  00301A  6700fe3a             beq.w    loc_2E56
  00301E  5380                 subq.l   #$1, d0
  003020  6700fe34             beq.w    loc_2E56
  003024  60d4                 bra.b    loc_2FFA

loc_3026:
  003026  4efa027c             jmp      loc_32A4(pc)

loc_302A:
  00302A  206efff4             movea.l  -$c(a6), a0
  00302E  2d680014fff0         move.l   $14(a0), -$10(a6)
  003034  206efff4             movea.l  -$c(a6), a0
  003038  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00303E  206efff4             movea.l  -$c(a6), a0
  003042  20280020             move.l   $20(a0), d0
  003046  4efa0220             jmp      loc_3268(pc)

loc_304A:
  00304A  206efff4             movea.l  -$c(a6), a0
  00304E  226efff4             movea.l  -$c(a6), a1
  003052  700a                 moveq    #$a, d0
  003054  22290028             move.l   $28(a1), d1
  003058  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00305C  20680024             movea.l  $24(a0), a0
  003060  d1c1                 adda.l   d1, a0
  003062  2d48ffec             move.l   a0, -$14(a6)

loc_3066:
  003066  53aeffd8             subq.l   #$1, -$28(a6)
  00306A  202effd8             move.l   -$28(a6), d0
  00306E  5280                 addq.l   #$1, d0
  003070  4a80                 tst.l    d0
  003072  670001e6             beq.w    loc_325A
  003076  202efff0             move.l   -$10(a6), d0
  00307A  222effe4             move.l   -$1c(a6), d1
  00307E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003082  4a80                 tst.l    d0
  003084  6600001a             bne.w    loc_30A0
  003088  206effec             movea.l  -$14(a6), a0
  00308C  2d50ffca             move.l   (a0), -$36(a6)
  003090  2d680004ffce         move.l   $4(a0), -$32(a6)
  003096  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  00309C  4efa0048             jmp      loc_30E6(pc)

loc_30A0:
  0030A0  202efff0             move.l   -$10(a6), d0
  0030A4  222effe4             move.l   -$1c(a6), d1
  0030A8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0030AC  206effec             movea.l  -$14(a6), a0
  0030B0  2d50ffa2             move.l   (a0), -$5e(a6)
  0030B4  2d680004ffa6         move.l   $4(a0), -$5a(a6)
  0030BA  3d680008ffaa         move.w   $8(a0), -$56(a6)
  0030C0  41eeffac             lea.l    -$54(a6), a0
  0030C4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0030C8  2f08                 move.l   a0, -(a7)
  0030CA  486effa2             pea.l    -$5e(a6)
  0030CE  3f3c000c             move.w   #$c, -(a7)
  0030D2  a9eb                 _Pack4                                   ; trap $A9EB  FOREM.ext
  0030D4  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  0030DA  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  0030E0  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_30E6:
  0030E6  202efff0             move.l   -$10(a6), d0
  0030EA  222effe4             move.l   -$1c(a6), d1
  0030EE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0030F2  41eeffa2             lea.l    -$5e(a6), a0
  0030F6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0030FA  2f08                 move.l   a0, -(a7)
  0030FC  487a08aa             pea.l    $39a8(pc)
  003100  3f3c000a             move.w   #$a, -(a7)
  003104  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003106  64000088             bcc.w    loc_3190
  00310A  487a089c             pea.l    $39a8(pc)
  00310E  486effca             pea.l    -$36(a6)
  003112  3f3c000a             move.w   #$a, -(a7)
  003116  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  003118  6522                 bcs.b    loc_313C
  00311A  202efff0             move.l   -$10(a6), d0
  00311E  222effe4             move.l   -$1c(a6), d1
  003122  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003126  41eeffa2             lea.l    -$5e(a6), a0
  00312A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00312E  2f08                 move.l   a0, -(a7)
  003130  486effca             pea.l    -$36(a6)
  003134  3f3c000a             move.w   #$a, -(a7)
  003138  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00313A  6f06                 ble.b    loc_3142

loc_313C:
  00313C  103c0001             move.b   #$1, d0
  003140  6002                 bra.b    loc_3144

loc_3142:
  003142  4200                 clr.b    d0

loc_3144:
  003144  4a00                 tst.b    d0
  003146  67000044             beq.w    loc_318C
  00314A  202efff0             move.l   -$10(a6), d0
  00314E  222effe4             move.l   -$1c(a6), d1
  003152  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003156  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  00315C  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  003162  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  003168  41eeffac             lea.l    -$54(a6), a0
  00316C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  003170  2f08                 move.l   a0, -(a7)
  003172  486effa2             pea.l    -$5e(a6)
  003176  4267                 clr.w    -(a7)
  003178  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  00317A  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  003180  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  003186  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_318C:
  00318C  4efa0084             jmp      loc_3212(pc)

loc_3190:
  003190  487a0816             pea.l    $39a8(pc)
  003194  486effca             pea.l    -$36(a6)
  003198  3f3c000a             move.w   #$a, -(a7)
  00319C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00319E  6e22                 bgt.b    loc_31C2
  0031A0  202efff0             move.l   -$10(a6), d0
  0031A4  222effe4             move.l   -$1c(a6), d1
  0031A8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0031AC  41eeffa2             lea.l    -$5e(a6), a0
  0031B0  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0031B4  2f08                 move.l   a0, -(a7)
  0031B6  486effca             pea.l    -$36(a6)
  0031BA  3f3c000a             move.w   #$a, -(a7)
  0031BE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0031C0  6406                 bcc.b    loc_31C8

loc_31C2:
  0031C2  103c0001             move.b   #$1, d0
  0031C6  6002                 bra.b    loc_31CA

loc_31C8:
  0031C8  4200                 clr.b    d0

loc_31CA:
  0031CA  4a00                 tst.b    d0
  0031CC  67000044             beq.w    loc_3212
  0031D0  202efff0             move.l   -$10(a6), d0
  0031D4  222effe4             move.l   -$1c(a6), d1
  0031D8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0031DC  2d6effcaffa2         move.l   -$36(a6), -$5e(a6)
  0031E2  2d6effceffa6         move.l   -$32(a6), -$5a(a6)
  0031E8  3d6effd2ffaa         move.w   -$2e(a6), -$56(a6)
  0031EE  41eeffac             lea.l    -$54(a6), a0
  0031F2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0031F6  2f08                 move.l   a0, -(a7)
  0031F8  486effa2             pea.l    -$5e(a6)
  0031FC  4267                 clr.w    -(a7)
  0031FE  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  003200  2d6effa2ffca         move.l   -$5e(a6), -$36(a6)
  003206  2d6effa6ffce         move.l   -$5a(a6), -$32(a6)
  00320C  3d6effaaffd2         move.w   -$56(a6), -$2e(a6)

loc_3212:
  003212  206effe8             movea.l  -$18(a6), a0
  003216  20aeffca             move.l   -$36(a6), (a0)
  00321A  216effce0004         move.l   -$32(a6), $4(a0)
  003220  316effd20008         move.w   -$2e(a6), $8(a0)
  003226  206efff4             movea.l  -$c(a6), a0
  00322A  700a                 moveq    #$a, d0
  00322C  2228000c             move.l   $c(a0), d1
  003230  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003234  d3aeffe8             add.l    d1, -$18(a6)
  003238  206efff4             movea.l  -$c(a6), a0
  00323C  2028001c             move.l   $1c(a0), d0
  003240  d1aeffe4             add.l    d0, -$1c(a6)
  003244  206efff4             movea.l  -$c(a6), a0
  003248  700a                 moveq    #$a, d0
  00324A  2228002c             move.l   $2c(a0), d1
  00324E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003252  d3aeffec             add.l    d1, -$14(a6)
  003256  6000fe0e             bra.w    loc_3066

loc_325A:
  00325A  4efa0018             jmp      loc_3274(pc)

loc_325E:
  00325E  700c                 moveq    #$c, d0
  003260  6000f49c             bra.w    loc_26FE
  003264  4efa000e             jmp      loc_3274(pc)

loc_3268:
  003268  0c8000000003         cmpi.l   #$3, d0
  00326E  6700fdda             beq.w    loc_304A
  003272  60ea                 bra.b    loc_325E

loc_3274:
  003274  4efa002e             jmp      loc_32A4(pc)

loc_3278:
  003278  700c                 moveq    #$c, d0
  00327A  6000f482             bra.w    loc_26FE
  00327E  4efa0024             jmp      loc_32A4(pc)

loc_3282:
  003282  0680fffffffe         addi.l   #$fffffffe, d0
  003288  6700f62c             beq.w    loc_28B6
  00328C  5380                 subq.l   #$1, d0
  00328E  6700f84e             beq.w    loc_2ADE
  003292  04800000000a         subi.l   #$a, d0
  003298  6700fd90             beq.w    loc_302A
  00329C  5380                 subq.l   #$1, d0
  00329E  6700fd8a             beq.w    loc_302A
  0032A2  60d4                 bra.b    loc_3278

loc_32A4:
  0032A4  4efa0112             jmp      loc_33B8(pc)

loc_32A8:
  0032A8  206efff4             movea.l  -$c(a6), a0
  0032AC  2d680004ffe8         move.l   $4(a0), -$18(a6)
  0032B2  206efff4             movea.l  -$c(a6), a0
  0032B6  2d680008ffdc         move.l   $8(a0), -$24(a6)
  0032BC  206efff4             movea.l  -$c(a6), a0
  0032C0  20280010             move.l   $10(a0), d0
  0032C4  4efa00b0             jmp      loc_3376(pc)

loc_32C8:
  0032C8  206efff4             movea.l  -$c(a6), a0
  0032CC  2d680014fff0         move.l   $14(a0), -$10(a6)
  0032D2  206efff4             movea.l  -$c(a6), a0
  0032D6  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0032DC  206efff4             movea.l  -$c(a6), a0
  0032E0  20280020             move.l   $20(a0), d0
  0032E4  4efa0074             jmp      loc_335A(pc)

loc_32E8:
  0032E8  206efff4             movea.l  -$c(a6), a0
  0032EC  2d680024ffec         move.l   $24(a0), -$14(a6)
  0032F2  206efff4             movea.l  -$c(a6), a0
  0032F6  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_32FC:
  0032FC  53aeffd8             subq.l   #$1, -$28(a6)
  003300  202effd8             move.l   -$28(a6), d0
  003304  5280                 addq.l   #$1, d0
  003306  4a80                 tst.l    d0
  003308  67000042             beq.w    loc_334C
  00330C  202effec             move.l   -$14(a6), d0
  003310  222effe0             move.l   -$20(a6), d1
  003314  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003318  2400                 move.l   d0, d2
  00331A  202effe8             move.l   -$18(a6), d0
  00331E  222effdc             move.l   -$24(a6), d1
  003322  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  003326  206efff4             movea.l  -$c(a6), a0
  00332A  2028000c             move.l   $c(a0), d0
  00332E  d1aeffdc             add.l    d0, -$24(a6)
  003332  206efff4             movea.l  -$c(a6), a0
  003336  2028001c             move.l   $1c(a0), d0
  00333A  d1aeffe4             add.l    d0, -$1c(a6)
  00333E  206efff4             movea.l  -$c(a6), a0
  003342  2028002c             move.l   $2c(a0), d0
  003346  d1aeffe0             add.l    d0, -$20(a6)
  00334A  60b0                 bra.b    loc_32FC

loc_334C:
  00334C  4efa001a             jmp      loc_3368(pc)

loc_3350:
  003350  700c                 moveq    #$c, d0
  003352  6000f3aa             bra.w    loc_26FE
  003356  4efa0010             jmp      loc_3368(pc)

loc_335A:
  00335A  0680fffffff3         addi.l   #$fffffff3, d0
  003360  6786                 beq.b    loc_32E8
  003362  5380                 subq.l   #$1, d0
  003364  6782                 beq.b    loc_32E8
  003366  60e8                 bra.b    loc_3350

loc_3368:
  003368  4efa001e             jmp      loc_3388(pc)

loc_336C:
  00336C  700c                 moveq    #$c, d0
  00336E  6000f38e             bra.w    loc_26FE
  003372  4efa0014             jmp      loc_3388(pc)

loc_3376:
  003376  0680fffffff3         addi.l   #$fffffff3, d0
  00337C  6700ff4a             beq.w    loc_32C8
  003380  5380                 subq.l   #$1, d0
  003382  6700ff44             beq.w    loc_32C8
  003386  60e4                 bra.b    loc_336C

loc_3388:
  003388  4efa002e             jmp      loc_33B8(pc)

loc_338C:
  00338C  700c                 moveq    #$c, d0
  00338E  6000f36e             bra.w    loc_26FE
  003392  4efa0024             jmp      loc_33B8(pc)

loc_3396:
  003396  0680fffffffe         addi.l   #$fffffffe, d0
  00339C  6700f12e             beq.w    loc_24CC
  0033A0  5380                 subq.l   #$1, d0
  0033A2  6700f4ea             beq.w    loc_288E
  0033A6  04800000000a         subi.l   #$a, d0
  0033AC  6700fefa             beq.w    loc_32A8
  0033B0  5380                 subq.l   #$1, d0
  0033B2  6700fef4             beq.w    loc_32A8
  0033B6  60d4                 bra.b    loc_338C

loc_33B8:
  0033B8  4280                 clr.l    d0
  0033BA  6000f342             bra.w    loc_26FE

JT201:
  0033BE  4e56ffa6             link.w   a6, #$ffa6
  0033C2  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0033C8  206efff4             movea.l  -$c(a6), a0
  0033CC  2d680030ffd8         move.l   $30(a0), -$28(a6)
  0033D2  206efff4             movea.l  -$c(a6), a0
  0033D6  2010                 move.l   (a0), d0
  0033D8  4efa05bc             jmp      loc_3996(pc)

loc_33DC:
  0033DC  206efff4             movea.l  -$c(a6), a0
  0033E0  226efff4             movea.l  -$c(a6), a1
  0033E4  700a                 moveq    #$a, d0
  0033E6  22290008             move.l   $8(a1), d1
  0033EA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0033EE  20680004             movea.l  $4(a0), a0
  0033F2  d1c1                 adda.l   d1, a0
  0033F4  2d48ffe8             move.l   a0, -$18(a6)
  0033F8  206efff4             movea.l  -$c(a6), a0
  0033FC  20280010             move.l   $10(a0), d0
  003400  4efa0564             jmp      loc_3966(pc)

loc_3404:
  003404  206efff4             movea.l  -$c(a6), a0
  003408  226efff4             movea.l  -$c(a6), a1
  00340C  20290018             move.l   $18(a1), d0
  003410  e588                 lsl.l    #$2, d0
  003412  20680014             movea.l  $14(a0), a0
  003416  d1c0                 adda.l   d0, a0
  003418  2d48fff0             move.l   a0, -$10(a6)
  00341C  206efff4             movea.l  -$c(a6), a0
  003420  20280020             move.l   $20(a0), d0
  003424  4efa0158             jmp      loc_357E(pc)

loc_3428:
  003428  206efff4             movea.l  -$c(a6), a0
  00342C  226efff4             movea.l  -$c(a6), a1
  003430  20290028             move.l   $28(a1), d0
  003434  e588                 lsl.l    #$2, d0
  003436  20680024             movea.l  $24(a0), a0
  00343A  d1c0                 adda.l   d0, a0
  00343C  2d48ffec             move.l   a0, -$14(a6)

loc_3440:
  003440  53aeffd8             subq.l   #$1, -$28(a6)
  003444  202effd8             move.l   -$28(a6), d0
  003448  5280                 addq.l   #$1, d0
  00344A  4a80                 tst.l    d0
  00344C  6700006e             beq.w    loc_34BC
  003450  206efff0             movea.l  -$10(a6), a0
  003454  2010                 move.l   (a0), d0
  003456  41eeffce             lea.l    -$32(a6), a0
  00345A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00345E  206effe8             movea.l  -$18(a6), a0
  003462  2f08                 move.l   a0, -(a7)
  003464  4850                 pea.l    (a0)
  003466  206effec             movea.l  -$14(a6), a0
  00346A  2f10                 move.l   (a0), -(a7)
  00346C  defcfff6             adda.w   #$fff6, a7
  003470  2d6effceff90         move.l   -$32(a6), -$70(a6)
  003476  2d6effd2ff94         move.l   -$2e(a6), -$6c(a6)
  00347C  3d6effd6ff98         move.w   -$2a(a6), -$68(a6)
  003482  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  003486  defc0012             adda.w   #$12, a7
  00348A  584f                 addq.w   #$4, a7
  00348C  206efff4             movea.l  -$c(a6), a0
  003490  700a                 moveq    #$a, d0
  003492  2228000c             move.l   $c(a0), d1
  003496  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00349A  d3aeffe8             add.l    d1, -$18(a6)
  00349E  206efff4             movea.l  -$c(a6), a0
  0034A2  2028001c             move.l   $1c(a0), d0
  0034A6  e588                 lsl.l    #$2, d0
  0034A8  d1aefff0             add.l    d0, -$10(a6)
  0034AC  206efff4             movea.l  -$c(a6), a0
  0034B0  2028002c             move.l   $2c(a0), d0
  0034B4  e588                 lsl.l    #$2, d0
  0034B6  d1aeffec             add.l    d0, -$14(a6)
  0034BA  6084                 bra.b    loc_3440

loc_34BC:
  0034BC  4efa00d2             jmp      loc_3590(pc)

loc_34C0:
  0034C0  206efff4             movea.l  -$c(a6), a0
  0034C4  226efff4             movea.l  -$c(a6), a1
  0034C8  700a                 moveq    #$a, d0
  0034CA  22290028             move.l   $28(a1), d1
  0034CE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0034D2  20680024             movea.l  $24(a0), a0
  0034D6  d1c1                 adda.l   d1, a0
  0034D8  2d48ffec             move.l   a0, -$14(a6)

loc_34DC:
  0034DC  53aeffd8             subq.l   #$1, -$28(a6)
  0034E0  202effd8             move.l   -$28(a6), d0
  0034E4  5280                 addq.l   #$1, d0
  0034E6  4a80                 tst.l    d0
  0034E8  67000086             beq.w    loc_3570
  0034EC  206efff0             movea.l  -$10(a6), a0
  0034F0  2010                 move.l   (a0), d0
  0034F2  41eeffce             lea.l    -$32(a6), a0
  0034F6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0034FA  206effe8             movea.l  -$18(a6), a0
  0034FE  2f08                 move.l   a0, -(a7)
  003500  4850                 pea.l    (a0)
  003502  defcfff6             adda.w   #$fff6, a7
  003506  206effec             movea.l  -$14(a6), a0
  00350A  2d50ff94             move.l   (a0), -$6c(a6)
  00350E  2d680004ff98         move.l   $4(a0), -$68(a6)
  003514  3d680008ff9c         move.w   $8(a0), -$64(a6)
  00351A  defcfff6             adda.w   #$fff6, a7
  00351E  2d6effceff8a         move.l   -$32(a6), -$76(a6)
  003524  2d6effd2ff8e         move.l   -$2e(a6), -$72(a6)
  00352A  3d6effd6ff92         move.w   -$2a(a6), -$6e(a6)
  003530  4ead011a             jsr      $11a(a5)                        ; -> CODE 1 JT31
  003534  defc0018             adda.w   #$18, a7
  003538  584f                 addq.w   #$4, a7
  00353A  206efff4             movea.l  -$c(a6), a0
  00353E  700a                 moveq    #$a, d0
  003540  2228000c             move.l   $c(a0), d1
  003544  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003548  d3aeffe8             add.l    d1, -$18(a6)
  00354C  206efff4             movea.l  -$c(a6), a0
  003550  2028001c             move.l   $1c(a0), d0
  003554  e588                 lsl.l    #$2, d0
  003556  d1aefff0             add.l    d0, -$10(a6)
  00355A  206efff4             movea.l  -$c(a6), a0
  00355E  700a                 moveq    #$a, d0
  003560  2228002c             move.l   $2c(a0), d1
  003564  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003568  d3aeffec             add.l    d1, -$14(a6)
  00356C  6000ff6e             bra.w    loc_34DC

loc_3570:
  003570  4efa001e             jmp      loc_3590(pc)

loc_3574:
  003574  700c                 moveq    #$c, d0

loc_3576:
  003576  4e5e                 unlk     a6
  003578  4e75                 rts
  00357A  4efa0014             jmp      loc_3590(pc)

loc_357E:
  00357E  0680fffffffe         addi.l   #$fffffffe, d0
  003584  6700fea2             beq.w    loc_3428
  003588  5380                 subq.l   #$1, d0
  00358A  6700ff34             beq.w    loc_34C0
  00358E  60e4                 bra.b    loc_3574

loc_3590:
  003590  4efa03f6             jmp      loc_3988(pc)

loc_3594:
  003594  206efff4             movea.l  -$c(a6), a0
  003598  226efff4             movea.l  -$c(a6), a1
  00359C  700a                 moveq    #$a, d0
  00359E  22290018             move.l   $18(a1), d1
  0035A2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0035A6  20680014             movea.l  $14(a0), a0
  0035AA  d1c1                 adda.l   d1, a0
  0035AC  2d48fff0             move.l   a0, -$10(a6)
  0035B0  206efff4             movea.l  -$c(a6), a0
  0035B4  20280020             move.l   $20(a0), d0
  0035B8  4efa01da             jmp      loc_3794(pc)

loc_35BC:
  0035BC  206efff4             movea.l  -$c(a6), a0
  0035C0  226efff4             movea.l  -$c(a6), a1
  0035C4  20290028             move.l   $28(a1), d0
  0035C8  e588                 lsl.l    #$2, d0
  0035CA  20680024             movea.l  $24(a0), a0
  0035CE  d1c0                 adda.l   d0, a0
  0035D0  2d48ffec             move.l   a0, -$14(a6)

loc_35D4:
  0035D4  53aeffd8             subq.l   #$1, -$28(a6)
  0035D8  202effd8             move.l   -$28(a6), d0
  0035DC  5280                 addq.l   #$1, d0
  0035DE  4a80                 tst.l    d0
  0035E0  67000066             beq.w    loc_3648
  0035E4  206effe8             movea.l  -$18(a6), a0
  0035E8  2f08                 move.l   a0, -(a7)
  0035EA  4850                 pea.l    (a0)
  0035EC  206effec             movea.l  -$14(a6), a0
  0035F0  2f10                 move.l   (a0), -(a7)
  0035F2  defcfff6             adda.w   #$fff6, a7
  0035F6  206efff0             movea.l  -$10(a6), a0
  0035FA  2d50ff90             move.l   (a0), -$70(a6)
  0035FE  2d680004ff94         move.l   $4(a0), -$6c(a6)
  003604  3d680008ff98         move.w   $8(a0), -$68(a6)
  00360A  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  00360E  defc0012             adda.w   #$12, a7
  003612  584f                 addq.w   #$4, a7
  003614  206efff4             movea.l  -$c(a6), a0
  003618  700a                 moveq    #$a, d0
  00361A  2228000c             move.l   $c(a0), d1
  00361E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003622  d3aeffe8             add.l    d1, -$18(a6)
  003626  206efff4             movea.l  -$c(a6), a0
  00362A  700a                 moveq    #$a, d0
  00362C  2228001c             move.l   $1c(a0), d1
  003630  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003634  d3aefff0             add.l    d1, -$10(a6)
  003638  206efff4             movea.l  -$c(a6), a0
  00363C  2028002c             move.l   $2c(a0), d0
  003640  e588                 lsl.l    #$2, d0
  003642  d1aeffec             add.l    d0, -$14(a6)
  003646  608c                 bra.b    loc_35D4

loc_3648:
  003648  4efa016c             jmp      loc_37B6(pc)

loc_364C:
  00364C  206efff4             movea.l  -$c(a6), a0
  003650  226efff4             movea.l  -$c(a6), a1
  003654  700a                 moveq    #$a, d0
  003656  22290028             move.l   $28(a1), d1
  00365A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00365E  20680024             movea.l  $24(a0), a0
  003662  d1c1                 adda.l   d1, a0
  003664  2d48ffec             move.l   a0, -$14(a6)

loc_3668:
  003668  53aeffd8             subq.l   #$1, -$28(a6)
  00366C  202effd8             move.l   -$28(a6), d0
  003670  5280                 addq.l   #$1, d0
  003672  4a80                 tst.l    d0
  003674  6700007e             beq.w    loc_36F4
  003678  206effe8             movea.l  -$18(a6), a0
  00367C  2f08                 move.l   a0, -(a7)
  00367E  4850                 pea.l    (a0)
  003680  defcfff6             adda.w   #$fff6, a7
  003684  206effec             movea.l  -$14(a6), a0
  003688  2d50ff94             move.l   (a0), -$6c(a6)
  00368C  2d680004ff98         move.l   $4(a0), -$68(a6)
  003692  3d680008ff9c         move.w   $8(a0), -$64(a6)
  003698  defcfff6             adda.w   #$fff6, a7
  00369C  206efff0             movea.l  -$10(a6), a0
  0036A0  2d50ff8a             move.l   (a0), -$76(a6)
  0036A4  2d680004ff8e         move.l   $4(a0), -$72(a6)
  0036AA  3d680008ff92         move.w   $8(a0), -$6e(a6)
  0036B0  4ead011a             jsr      $11a(a5)                        ; -> CODE 1 JT31
  0036B4  defc0018             adda.w   #$18, a7
  0036B8  584f                 addq.w   #$4, a7
  0036BA  206efff4             movea.l  -$c(a6), a0
  0036BE  700a                 moveq    #$a, d0
  0036C0  2228000c             move.l   $c(a0), d1
  0036C4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0036C8  d3aeffe8             add.l    d1, -$18(a6)
  0036CC  206efff4             movea.l  -$c(a6), a0
  0036D0  700a                 moveq    #$a, d0
  0036D2  2228001c             move.l   $1c(a0), d1
  0036D6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0036DA  d3aefff0             add.l    d1, -$10(a6)
  0036DE  206efff4             movea.l  -$c(a6), a0
  0036E2  700a                 moveq    #$a, d0
  0036E4  2228002c             move.l   $2c(a0), d1
  0036E8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0036EC  d3aeffec             add.l    d1, -$14(a6)
  0036F0  6000ff76             bra.w    loc_3668

loc_36F4:
  0036F4  4efa00c0             jmp      loc_37B6(pc)

loc_36F8:
  0036F8  206efff4             movea.l  -$c(a6), a0
  0036FC  2d680024ffec         move.l   $24(a0), -$14(a6)
  003702  206efff4             movea.l  -$c(a6), a0
  003706  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_370C:
  00370C  53aeffd8             subq.l   #$1, -$28(a6)
  003710  202effd8             move.l   -$28(a6), d0
  003714  5280                 addq.l   #$1, d0
  003716  4a80                 tst.l    d0
  003718  6700006c             beq.w    loc_3786
  00371C  206effe8             movea.l  -$18(a6), a0
  003720  2f08                 move.l   a0, -(a7)
  003722  4850                 pea.l    (a0)
  003724  202effec             move.l   -$14(a6), d0
  003728  222effe0             move.l   -$20(a6), d1
  00372C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003730  2f00                 move.l   d0, -(a7)
  003732  defcfff6             adda.w   #$fff6, a7
  003736  206efff0             movea.l  -$10(a6), a0
  00373A  2d50ff90             move.l   (a0), -$70(a6)
  00373E  2d680004ff94         move.l   $4(a0), -$6c(a6)
  003744  3d680008ff98         move.w   $8(a0), -$68(a6)
  00374A  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  00374E  defc0012             adda.w   #$12, a7
  003752  584f                 addq.w   #$4, a7
  003754  206efff4             movea.l  -$c(a6), a0
  003758  700a                 moveq    #$a, d0
  00375A  2228000c             move.l   $c(a0), d1
  00375E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003762  d3aeffe8             add.l    d1, -$18(a6)
  003766  206efff4             movea.l  -$c(a6), a0
  00376A  700a                 moveq    #$a, d0
  00376C  2228001c             move.l   $1c(a0), d1
  003770  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003774  d3aefff0             add.l    d1, -$10(a6)
  003778  206efff4             movea.l  -$c(a6), a0
  00377C  2028002c             move.l   $2c(a0), d0
  003780  d1aeffe0             add.l    d0, -$20(a6)
  003784  6086                 bra.b    loc_370C

loc_3786:
  003786  4efa002e             jmp      loc_37B6(pc)

loc_378A:
  00378A  700c                 moveq    #$c, d0
  00378C  6000fde8             bra.w    loc_3576
  003790  4efa0024             jmp      loc_37B6(pc)

loc_3794:
  003794  0680fffffffe         addi.l   #$fffffffe, d0
  00379A  6700fe20             beq.w    loc_35BC
  00379E  5380                 subq.l   #$1, d0
  0037A0  6700feaa             beq.w    loc_364C
  0037A4  04800000000a         subi.l   #$a, d0
  0037AA  6700ff4c             beq.w    loc_36F8
  0037AE  5380                 subq.l   #$1, d0
  0037B0  6700ff46             beq.w    loc_36F8
  0037B4  60d4                 bra.b    loc_378A

loc_37B6:
  0037B6  4efa01d0             jmp      loc_3988(pc)

loc_37BA:
  0037BA  206efff4             movea.l  -$c(a6), a0
  0037BE  2d680014fff0         move.l   $14(a0), -$10(a6)
  0037C4  206efff4             movea.l  -$c(a6), a0
  0037C8  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0037CE  206efff4             movea.l  -$c(a6), a0
  0037D2  20280020             move.l   $20(a0), d0
  0037D6  4efa0164             jmp      loc_393C(pc)

loc_37DA:
  0037DA  206efff4             movea.l  -$c(a6), a0
  0037DE  226efff4             movea.l  -$c(a6), a1
  0037E2  700a                 moveq    #$a, d0
  0037E4  22290028             move.l   $28(a1), d1
  0037E8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0037EC  20680024             movea.l  $24(a0), a0
  0037F0  d1c1                 adda.l   d1, a0
  0037F2  2d48ffec             move.l   a0, -$14(a6)

loc_37F6:
  0037F6  53aeffd8             subq.l   #$1, -$28(a6)
  0037FA  202effd8             move.l   -$28(a6), d0
  0037FE  5280                 addq.l   #$1, d0
  003800  4a80                 tst.l    d0
  003802  6700008a             beq.w    loc_388E
  003806  202efff0             move.l   -$10(a6), d0
  00380A  222effe4             move.l   -$1c(a6), d1
  00380E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  003812  41eeffce             lea.l    -$32(a6), a0
  003816  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00381A  206effe8             movea.l  -$18(a6), a0
  00381E  2f08                 move.l   a0, -(a7)
  003820  4850                 pea.l    (a0)
  003822  defcfff6             adda.w   #$fff6, a7
  003826  206effec             movea.l  -$14(a6), a0
  00382A  2d50ff94             move.l   (a0), -$6c(a6)
  00382E  2d680004ff98         move.l   $4(a0), -$68(a6)
  003834  3d680008ff9c         move.w   $8(a0), -$64(a6)
  00383A  defcfff6             adda.w   #$fff6, a7
  00383E  2d6effceff8a         move.l   -$32(a6), -$76(a6)
  003844  2d6effd2ff8e         move.l   -$2e(a6), -$72(a6)
  00384A  3d6effd6ff92         move.w   -$2a(a6), -$6e(a6)
  003850  4ead011a             jsr      $11a(a5)                        ; -> CODE 1 JT31
  003854  defc0018             adda.w   #$18, a7
  003858  584f                 addq.w   #$4, a7
  00385A  206efff4             movea.l  -$c(a6), a0
  00385E  700a                 moveq    #$a, d0
  003860  2228000c             move.l   $c(a0), d1
  003864  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003868  d3aeffe8             add.l    d1, -$18(a6)
  00386C  206efff4             movea.l  -$c(a6), a0
  003870  2028001c             move.l   $1c(a0), d0
  003874  d1aeffe4             add.l    d0, -$1c(a6)
  003878  206efff4             movea.l  -$c(a6), a0
  00387C  700a                 moveq    #$a, d0
  00387E  2228002c             move.l   $2c(a0), d1
  003882  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  003886  d3aeffec             add.l    d1, -$14(a6)
  00388A  6000ff6a             bra.w    loc_37F6

loc_388E:
  00388E  4efa00c8             jmp      loc_3958(pc)

loc_3892:
  003892  206efff4             movea.l  -$c(a6), a0
  003896  2d680024ffec         move.l   $24(a0), -$14(a6)
  00389C  206efff4             movea.l  -$c(a6), a0
  0038A0  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_38A6:
  0038A6  53aeffd8             subq.l   #$1, -$28(a6)
  0038AA  202effd8             move.l   -$28(a6), d0
  0038AE  5280                 addq.l   #$1, d0
  0038B0  4a80                 tst.l    d0
  0038B2  6700007a             beq.w    loc_392E
  0038B6  202efff0             move.l   -$10(a6), d0
  0038BA  222effe4             move.l   -$1c(a6), d1
  0038BE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0038C2  41eeffce             lea.l    -$32(a6), a0
  0038C6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0038CA  206effe8             movea.l  -$18(a6), a0
  0038CE  2f08                 move.l   a0, -(a7)
  0038D0  4850                 pea.l    (a0)
  0038D2  202effec             move.l   -$14(a6), d0
  0038D6  222effe0             move.l   -$20(a6), d1
  0038DA  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0038DE  2f00                 move.l   d0, -(a7)
  0038E0  defcfff6             adda.w   #$fff6, a7
  0038E4  2d6effceff90         move.l   -$32(a6), -$70(a6)
  0038EA  2d6effd2ff94         move.l   -$2e(a6), -$6c(a6)
  0038F0  3d6effd6ff98         move.w   -$2a(a6), -$68(a6)
  0038F6  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  0038FA  defc0012             adda.w   #$12, a7
  0038FE  584f                 addq.w   #$4, a7
  003900  206efff4             movea.l  -$c(a6), a0
  003904  700a                 moveq    #$a, d0
  003906  2228000c             move.l   $c(a0), d1
  00390A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00390E  d3aeffe8             add.l    d1, -$18(a6)
  003912  206efff4             movea.l  -$c(a6), a0
  003916  2028001c             move.l   $1c(a0), d0
  00391A  d1aeffe4             add.l    d0, -$1c(a6)
  00391E  206efff4             movea.l  -$c(a6), a0
  003922  2028002c             move.l   $2c(a0), d0
  003926  d1aeffe0             add.l    d0, -$20(a6)
  00392A  6000ff7a             bra.w    loc_38A6

loc_392E:
  00392E  4efa0028             jmp      loc_3958(pc)

loc_3932:
  003932  700c                 moveq    #$c, d0
  003934  6000fc40             bra.w    loc_3576
  003938  4efa001e             jmp      loc_3958(pc)

loc_393C:
  00393C  0680fffffffd         addi.l   #$fffffffd, d0
  003942  6700fe96             beq.w    loc_37DA
  003946  04800000000a         subi.l   #$a, d0
  00394C  6700ff44             beq.w    loc_3892
  003950  5380                 subq.l   #$1, d0
  003952  6700ff3e             beq.w    loc_3892
  003956  60da                 bra.b    loc_3932

loc_3958:
  003958  4efa002e             jmp      loc_3988(pc)

loc_395C:
  00395C  700c                 moveq    #$c, d0
  00395E  6000fc16             bra.w    loc_3576
  003962  4efa0024             jmp      loc_3988(pc)

loc_3966:
  003966  0680fffffffe         addi.l   #$fffffffe, d0
  00396C  6700fa96             beq.w    loc_3404
  003970  5380                 subq.l   #$1, d0
  003972  6700fc20             beq.w    loc_3594
  003976  04800000000a         subi.l   #$a, d0
  00397C  6700fe3c             beq.w    loc_37BA
  003980  5380                 subq.l   #$1, d0
  003982  6700fe36             beq.w    loc_37BA
  003986  60d4                 bra.b    loc_395C

loc_3988:
  003988  4efa0018             jmp      loc_39A2(pc)

loc_398C:
  00398C  700c                 moveq    #$c, d0
  00398E  6000fbe6             bra.w    loc_3576
  003992  4efa000e             jmp      loc_39A2(pc)

loc_3996:
  003996  0c8000000003         cmpi.l   #$3, d0
  00399C  6700fa3e             beq.w    loc_33DC
  0039A0  60ea                 bra.b    loc_398C

loc_39A2:
  0039A2  4280                 clr.l    d0
  0039A4  6000fbd0             bra.w    loc_3576
  0039A8  00000000             ori.b    #$0, d0
  0039AC  00000000             ori.b    #$0, d0
  0039B0  0000                 ori.b    #$aa, d0
