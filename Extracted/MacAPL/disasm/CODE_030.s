; CODE 30  (1440 bytes; first jump-table entry at A5+$09A0, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT304:
  000000  4e56ffa6             link.w   a6, #$ffa6
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000014  206efff4             movea.l  -$c(a6), a0
  000018  2010                 move.l   (a0), d0
  00001A  4efa0572             jmp      loc_058E(pc)

loc_001E:
  00001E  206efff4             movea.l  -$c(a6), a0
  000022  226efff4             movea.l  -$c(a6), a1
  000026  700a                 moveq    #$a, d0
  000028  22290008             move.l   $8(a1), d1
  00002C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000030  20680004             movea.l  $4(a0), a0
  000034  d1c1                 adda.l   d1, a0
  000036  2d48ffe8             move.l   a0, -$18(a6)
  00003A  206efff4             movea.l  -$c(a6), a0
  00003E  20280010             move.l   $10(a0), d0
  000042  4efa051a             jmp      loc_055E(pc)

loc_0046:
  000046  206efff4             movea.l  -$c(a6), a0
  00004A  226efff4             movea.l  -$c(a6), a1
  00004E  20290018             move.l   $18(a1), d0
  000052  e588                 lsl.l    #$2, d0
  000054  20680014             movea.l  $14(a0), a0
  000058  d1c0                 adda.l   d0, a0
  00005A  2d48fff0             move.l   a0, -$10(a6)
  00005E  206efff4             movea.l  -$c(a6), a0
  000062  20280020             move.l   $20(a0), d0
  000066  4efa0134             jmp      loc_019C(pc)

loc_006A:
  00006A  206efff4             movea.l  -$c(a6), a0
  00006E  226efff4             movea.l  -$c(a6), a1
  000072  20290028             move.l   $28(a1), d0
  000076  e588                 lsl.l    #$2, d0
  000078  20680024             movea.l  $24(a0), a0
  00007C  d1c0                 adda.l   d0, a0
  00007E  2d48ffec             move.l   a0, -$14(a6)

loc_0082:
  000082  53aeffd8             subq.l   #$1, -$28(a6)
  000086  202effd8             move.l   -$28(a6), d0
  00008A  5280                 addq.l   #$1, d0
  00008C  4a80                 tst.l    d0
  00008E  6700006c             beq.w    loc_00FC
  000092  206effec             movea.l  -$14(a6), a0
  000096  2010                 move.l   (a0), d0
  000098  41eeffce             lea.l    -$32(a6), a0
  00009C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0000A0  206efff0             movea.l  -$10(a6), a0
  0000A4  2010                 move.l   (a0), d0
  0000A6  41eeffa6             lea.l    -$5a(a6), a0
  0000AA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0000AE  486effce             pea.l    -$32(a6)
  0000B2  2f08                 move.l   a0, -(a7)
  0000B4  3f3c0006             move.w   #$6, -(a7)
  0000B8  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  0000BA  226effe8             movea.l  -$18(a6), a1
  0000BE  2290                 move.l   (a0), (a1)
  0000C0  236800040004         move.l   $4(a0), $4(a1)
  0000C6  336800080008         move.w   $8(a0), $8(a1)
  0000CC  206efff4             movea.l  -$c(a6), a0
  0000D0  700a                 moveq    #$a, d0
  0000D2  2228000c             move.l   $c(a0), d1
  0000D6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0000DA  d3aeffe8             add.l    d1, -$18(a6)
  0000DE  206efff4             movea.l  -$c(a6), a0
  0000E2  2028001c             move.l   $1c(a0), d0
  0000E6  e588                 lsl.l    #$2, d0
  0000E8  d1aefff0             add.l    d0, -$10(a6)
  0000EC  206efff4             movea.l  -$c(a6), a0
  0000F0  2028002c             move.l   $2c(a0), d0
  0000F4  e588                 lsl.l    #$2, d0
  0000F6  d1aeffec             add.l    d0, -$14(a6)
  0000FA  6086                 bra.b    loc_0082

loc_00FC:
  0000FC  4efa00b0             jmp      loc_01AE(pc)

loc_0100:
  000100  206efff4             movea.l  -$c(a6), a0
  000104  226efff4             movea.l  -$c(a6), a1
  000108  700a                 moveq    #$a, d0
  00010A  22290028             move.l   $28(a1), d1
  00010E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000112  20680024             movea.l  $24(a0), a0
  000116  d1c1                 adda.l   d1, a0
  000118  2d48ffec             move.l   a0, -$14(a6)

loc_011C:
  00011C  53aeffd8             subq.l   #$1, -$28(a6)
  000120  202effd8             move.l   -$28(a6), d0
  000124  5280                 addq.l   #$1, d0
  000126  4a80                 tst.l    d0
  000128  67000064             beq.w    loc_018E
  00012C  206efff0             movea.l  -$10(a6), a0
  000130  226effec             movea.l  -$14(a6), a1
  000134  2010                 move.l   (a0), d0
  000136  41eeffa6             lea.l    -$5a(a6), a0
  00013A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00013E  4851                 pea.l    (a1)
  000140  2f08                 move.l   a0, -(a7)
  000142  3f3c0006             move.w   #$6, -(a7)
  000146  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000148  226effe8             movea.l  -$18(a6), a1
  00014C  2290                 move.l   (a0), (a1)
  00014E  236800040004         move.l   $4(a0), $4(a1)
  000154  336800080008         move.w   $8(a0), $8(a1)
  00015A  206efff4             movea.l  -$c(a6), a0
  00015E  700a                 moveq    #$a, d0
  000160  2228000c             move.l   $c(a0), d1
  000164  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000168  d3aeffe8             add.l    d1, -$18(a6)
  00016C  206efff4             movea.l  -$c(a6), a0
  000170  2028001c             move.l   $1c(a0), d0
  000174  e588                 lsl.l    #$2, d0
  000176  d1aefff0             add.l    d0, -$10(a6)
  00017A  206efff4             movea.l  -$c(a6), a0
  00017E  700a                 moveq    #$a, d0
  000180  2228002c             move.l   $2c(a0), d1
  000184  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000188  d3aeffec             add.l    d1, -$14(a6)
  00018C  608e                 bra.b    loc_011C

loc_018E:
  00018E  4efa001e             jmp      loc_01AE(pc)

loc_0192:
  000192  700c                 moveq    #$c, d0

loc_0194:
  000194  4e5e                 unlk     a6
  000196  4e75                 rts
  000198  4efa0014             jmp      loc_01AE(pc)

loc_019C:
  00019C  0680fffffffe         addi.l   #$fffffffe, d0
  0001A2  6700fec6             beq.w    loc_006A
  0001A6  5380                 subq.l   #$1, d0
  0001A8  6700ff56             beq.w    loc_0100
  0001AC  60e4                 bra.b    loc_0192

loc_01AE:
  0001AE  4efa03d0             jmp      loc_0580(pc)

loc_01B2:
  0001B2  206efff4             movea.l  -$c(a6), a0
  0001B6  226efff4             movea.l  -$c(a6), a1
  0001BA  700a                 moveq    #$a, d0
  0001BC  22290018             move.l   $18(a1), d1
  0001C0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001C4  20680014             movea.l  $14(a0), a0
  0001C8  d1c1                 adda.l   d1, a0
  0001CA  2d48fff0             move.l   a0, -$10(a6)
  0001CE  206efff4             movea.l  -$c(a6), a0
  0001D2  20280020             move.l   $20(a0), d0
  0001D6  4efa01f4             jmp      loc_03CC(pc)

loc_01DA:
  0001DA  206efff4             movea.l  -$c(a6), a0
  0001DE  226efff4             movea.l  -$c(a6), a1
  0001E2  20290028             move.l   $28(a1), d0
  0001E6  e588                 lsl.l    #$2, d0
  0001E8  20680024             movea.l  $24(a0), a0
  0001EC  d1c0                 adda.l   d0, a0
  0001EE  2d48ffec             move.l   a0, -$14(a6)

loc_01F2:
  0001F2  53aeffd8             subq.l   #$1, -$28(a6)
  0001F6  202effd8             move.l   -$28(a6), d0
  0001FA  5280                 addq.l   #$1, d0
  0001FC  4a80                 tst.l    d0
  0001FE  6700007a             beq.w    loc_027A
  000202  206efff0             movea.l  -$10(a6), a0
  000206  226effec             movea.l  -$14(a6), a1
  00020A  2d50ffa6             move.l   (a0), -$5a(a6)
  00020E  2d680004ffaa         move.l   $4(a0), -$56(a6)
  000214  3d680008ffae         move.w   $8(a0), -$52(a6)
  00021A  2011                 move.l   (a1), d0
  00021C  41eeffb0             lea.l    -$50(a6), a0
  000220  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000224  2f08                 move.l   a0, -(a7)
  000226  486effa6             pea.l    -$5a(a6)
  00022A  3f3c0006             move.w   #$6, -(a7)
  00022E  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000230  206effe8             movea.l  -$18(a6), a0
  000234  20aeffa6             move.l   -$5a(a6), (a0)
  000238  216effaa0004         move.l   -$56(a6), $4(a0)
  00023E  316effae0008         move.w   -$52(a6), $8(a0)
  000244  206efff4             movea.l  -$c(a6), a0
  000248  700a                 moveq    #$a, d0
  00024A  2228000c             move.l   $c(a0), d1
  00024E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000252  d3aeffe8             add.l    d1, -$18(a6)
  000256  206efff4             movea.l  -$c(a6), a0
  00025A  700a                 moveq    #$a, d0
  00025C  2228001c             move.l   $1c(a0), d1
  000260  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000264  d3aefff0             add.l    d1, -$10(a6)
  000268  206efff4             movea.l  -$c(a6), a0
  00026C  2028002c             move.l   $2c(a0), d0
  000270  e588                 lsl.l    #$2, d0
  000272  d1aeffec             add.l    d0, -$14(a6)
  000276  6000ff7a             bra.w    loc_01F2

loc_027A:
  00027A  4efa0172             jmp      loc_03EE(pc)

loc_027E:
  00027E  206efff4             movea.l  -$c(a6), a0
  000282  226efff4             movea.l  -$c(a6), a1
  000286  700a                 moveq    #$a, d0
  000288  22290028             move.l   $28(a1), d1
  00028C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000290  20680024             movea.l  $24(a0), a0
  000294  d1c1                 adda.l   d1, a0
  000296  2d48ffec             move.l   a0, -$14(a6)

loc_029A:
  00029A  53aeffd8             subq.l   #$1, -$28(a6)
  00029E  202effd8             move.l   -$28(a6), d0
  0002A2  5280                 addq.l   #$1, d0
  0002A4  4a80                 tst.l    d0
  0002A6  67000072             beq.w    loc_031A
  0002AA  206efff0             movea.l  -$10(a6), a0
  0002AE  226effec             movea.l  -$14(a6), a1
  0002B2  2d50ffa6             move.l   (a0), -$5a(a6)
  0002B6  2d680004ffaa         move.l   $4(a0), -$56(a6)
  0002BC  3d680008ffae         move.w   $8(a0), -$52(a6)
  0002C2  4851                 pea.l    (a1)
  0002C4  486effa6             pea.l    -$5a(a6)
  0002C8  3f3c0006             move.w   #$6, -(a7)
  0002CC  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  0002CE  206effe8             movea.l  -$18(a6), a0
  0002D2  20aeffa6             move.l   -$5a(a6), (a0)
  0002D6  216effaa0004         move.l   -$56(a6), $4(a0)
  0002DC  316effae0008         move.w   -$52(a6), $8(a0)
  0002E2  206efff4             movea.l  -$c(a6), a0
  0002E6  700a                 moveq    #$a, d0
  0002E8  2228000c             move.l   $c(a0), d1
  0002EC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002F0  d3aeffe8             add.l    d1, -$18(a6)
  0002F4  206efff4             movea.l  -$c(a6), a0
  0002F8  700a                 moveq    #$a, d0
  0002FA  2228001c             move.l   $1c(a0), d1
  0002FE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000302  d3aefff0             add.l    d1, -$10(a6)
  000306  206efff4             movea.l  -$c(a6), a0
  00030A  700a                 moveq    #$a, d0
  00030C  2228002c             move.l   $2c(a0), d1
  000310  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000314  d3aeffec             add.l    d1, -$14(a6)
  000318  6080                 bra.b    loc_029A

loc_031A:
  00031A  4efa00d2             jmp      loc_03EE(pc)

loc_031E:
  00031E  206efff4             movea.l  -$c(a6), a0
  000322  2d680024ffec         move.l   $24(a0), -$14(a6)
  000328  206efff4             movea.l  -$c(a6), a0
  00032C  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0332:
  000332  53aeffd8             subq.l   #$1, -$28(a6)
  000336  202effd8             move.l   -$28(a6), d0
  00033A  5280                 addq.l   #$1, d0
  00033C  4a80                 tst.l    d0
  00033E  6700007e             beq.w    loc_03BE
  000342  202effec             move.l   -$14(a6), d0
  000346  222effe0             move.l   -$20(a6), d1
  00034A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00034E  206efff0             movea.l  -$10(a6), a0
  000352  2d50ffa6             move.l   (a0), -$5a(a6)
  000356  2d680004ffaa         move.l   $4(a0), -$56(a6)
  00035C  3d680008ffae         move.w   $8(a0), -$52(a6)
  000362  41eeffb0             lea.l    -$50(a6), a0
  000366  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00036A  2f08                 move.l   a0, -(a7)
  00036C  486effa6             pea.l    -$5a(a6)
  000370  3f3c0006             move.w   #$6, -(a7)
  000374  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000376  206effe8             movea.l  -$18(a6), a0
  00037A  20aeffa6             move.l   -$5a(a6), (a0)
  00037E  216effaa0004         move.l   -$56(a6), $4(a0)
  000384  316effae0008         move.w   -$52(a6), $8(a0)
  00038A  206efff4             movea.l  -$c(a6), a0
  00038E  700a                 moveq    #$a, d0
  000390  2228000c             move.l   $c(a0), d1
  000394  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000398  d3aeffe8             add.l    d1, -$18(a6)
  00039C  206efff4             movea.l  -$c(a6), a0
  0003A0  700a                 moveq    #$a, d0
  0003A2  2228001c             move.l   $1c(a0), d1
  0003A6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003AA  d3aefff0             add.l    d1, -$10(a6)
  0003AE  206efff4             movea.l  -$c(a6), a0
  0003B2  2028002c             move.l   $2c(a0), d0
  0003B6  d1aeffe0             add.l    d0, -$20(a6)
  0003BA  6000ff76             bra.w    loc_0332

loc_03BE:
  0003BE  4efa002e             jmp      loc_03EE(pc)

loc_03C2:
  0003C2  700c                 moveq    #$c, d0
  0003C4  6000fdce             bra.w    loc_0194
  0003C8  4efa0024             jmp      loc_03EE(pc)

loc_03CC:
  0003CC  0680fffffffe         addi.l   #$fffffffe, d0
  0003D2  6700fe06             beq.w    loc_01DA
  0003D6  5380                 subq.l   #$1, d0
  0003D8  6700fea4             beq.w    loc_027E
  0003DC  04800000000a         subi.l   #$a, d0
  0003E2  6700ff3a             beq.w    loc_031E
  0003E6  5380                 subq.l   #$1, d0
  0003E8  6700ff34             beq.w    loc_031E
  0003EC  60d4                 bra.b    loc_03C2

loc_03EE:
  0003EE  4efa0190             jmp      loc_0580(pc)

loc_03F2:
  0003F2  206efff4             movea.l  -$c(a6), a0
  0003F6  2d680014fff0         move.l   $14(a0), -$10(a6)
  0003FC  206efff4             movea.l  -$c(a6), a0
  000400  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000406  206efff4             movea.l  -$c(a6), a0
  00040A  20280020             move.l   $20(a0), d0
  00040E  4efa0124             jmp      loc_0534(pc)

loc_0412:
  000412  206efff4             movea.l  -$c(a6), a0
  000416  226efff4             movea.l  -$c(a6), a1
  00041A  700a                 moveq    #$a, d0
  00041C  22290028             move.l   $28(a1), d1
  000420  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000424  20680024             movea.l  $24(a0), a0
  000428  d1c1                 adda.l   d1, a0
  00042A  2d48ffec             move.l   a0, -$14(a6)

loc_042E:
  00042E  53aeffd8             subq.l   #$1, -$28(a6)
  000432  202effd8             move.l   -$28(a6), d0
  000436  5280                 addq.l   #$1, d0
  000438  4a80                 tst.l    d0
  00043A  6700006a             beq.w    loc_04A6
  00043E  202efff0             move.l   -$10(a6), d0
  000442  222effe4             move.l   -$1c(a6), d1
  000446  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00044A  206effec             movea.l  -$14(a6), a0
  00044E  2248                 movea.l  a0, a1
  000450  41eeffa6             lea.l    -$5a(a6), a0
  000454  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000458  4851                 pea.l    (a1)
  00045A  2f08                 move.l   a0, -(a7)
  00045C  3f3c0006             move.w   #$6, -(a7)
  000460  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000462  226effe8             movea.l  -$18(a6), a1
  000466  2290                 move.l   (a0), (a1)
  000468  236800040004         move.l   $4(a0), $4(a1)
  00046E  336800080008         move.w   $8(a0), $8(a1)
  000474  206efff4             movea.l  -$c(a6), a0
  000478  700a                 moveq    #$a, d0
  00047A  2228000c             move.l   $c(a0), d1
  00047E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000482  d3aeffe8             add.l    d1, -$18(a6)
  000486  206efff4             movea.l  -$c(a6), a0
  00048A  2028001c             move.l   $1c(a0), d0
  00048E  d1aeffe4             add.l    d0, -$1c(a6)
  000492  206efff4             movea.l  -$c(a6), a0
  000496  700a                 moveq    #$a, d0
  000498  2228002c             move.l   $2c(a0), d1
  00049C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004A0  d3aeffec             add.l    d1, -$14(a6)
  0004A4  6088                 bra.b    loc_042E

loc_04A6:
  0004A6  4efa00a8             jmp      loc_0550(pc)

loc_04AA:
  0004AA  206efff4             movea.l  -$c(a6), a0
  0004AE  2d680024ffec         move.l   $24(a0), -$14(a6)
  0004B4  206efff4             movea.l  -$c(a6), a0
  0004B8  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_04BE:
  0004BE  53aeffd8             subq.l   #$1, -$28(a6)
  0004C2  202effd8             move.l   -$28(a6), d0
  0004C6  5280                 addq.l   #$1, d0
  0004C8  4a80                 tst.l    d0
  0004CA  6700005a             beq.w    loc_0526
  0004CE  202effec             move.l   -$14(a6), d0
  0004D2  222effe0             move.l   -$20(a6), d1
  0004D6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0004DA  2f00                 move.l   d0, -(a7)
  0004DC  202efff0             move.l   -$10(a6), d0
  0004E0  222effe4             move.l   -$1c(a6), d1
  0004E4  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0004E8  221f                 move.l   (a7)+, d1
  0004EA  c141                 exg.l    d0, d1
  0004EC  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0004F0  2001                 move.l   d1, d0
  0004F2  206effe8             movea.l  -$18(a6), a0
  0004F6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0004FA  206efff4             movea.l  -$c(a6), a0
  0004FE  700a                 moveq    #$a, d0
  000500  2228000c             move.l   $c(a0), d1
  000504  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000508  d3aeffe8             add.l    d1, -$18(a6)
  00050C  206efff4             movea.l  -$c(a6), a0
  000510  2028001c             move.l   $1c(a0), d0
  000514  d1aeffe4             add.l    d0, -$1c(a6)
  000518  206efff4             movea.l  -$c(a6), a0
  00051C  2028002c             move.l   $2c(a0), d0
  000520  d1aeffe0             add.l    d0, -$20(a6)
  000524  6098                 bra.b    loc_04BE

loc_0526:
  000526  4efa0028             jmp      loc_0550(pc)

loc_052A:
  00052A  700c                 moveq    #$c, d0
  00052C  6000fc66             bra.w    loc_0194
  000530  4efa001e             jmp      loc_0550(pc)

loc_0534:
  000534  0680fffffffd         addi.l   #$fffffffd, d0
  00053A  6700fed6             beq.w    loc_0412
  00053E  04800000000a         subi.l   #$a, d0
  000544  6700ff64             beq.w    loc_04AA
  000548  5380                 subq.l   #$1, d0
  00054A  6700ff5e             beq.w    loc_04AA
  00054E  60da                 bra.b    loc_052A

loc_0550:
  000550  4efa002e             jmp      loc_0580(pc)

loc_0554:
  000554  700c                 moveq    #$c, d0
  000556  6000fc3c             bra.w    loc_0194
  00055A  4efa0024             jmp      loc_0580(pc)

loc_055E:
  00055E  0680fffffffe         addi.l   #$fffffffe, d0
  000564  6700fae0             beq.w    loc_0046
  000568  5380                 subq.l   #$1, d0
  00056A  6700fc46             beq.w    loc_01B2
  00056E  04800000000a         subi.l   #$a, d0
  000574  6700fe7c             beq.w    loc_03F2
  000578  5380                 subq.l   #$1, d0
  00057A  6700fe76             beq.w    loc_03F2
  00057E  60d4                 bra.b    loc_0554

loc_0580:
  000580  4efa0018             jmp      loc_059A(pc)

loc_0584:
  000584  700c                 moveq    #$c, d0
  000586  6000fc0c             bra.w    loc_0194
  00058A  4efa000e             jmp      loc_059A(pc)

loc_058E:
  00058E  0c8000000003         cmpi.l   #$3, d0
  000594  6700fa88             beq.w    loc_001E
  000598  60ea                 bra.b    loc_0584

loc_059A:
  00059A  4280                 clr.l    d0
  00059C  6000fbf6             bra.w    loc_0194
