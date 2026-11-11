; CODE 32  (2326 bytes; first jump-table entry at A5+$09B0, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT306:
  000000  4e56ffb0             link.w   a6, #$ffb0
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000014  206efff4             movea.l  -$c(a6), a0
  000018  2010                 move.l   (a0), d0
  00001A  4efa08e2             jmp      loc_08FE(pc)

loc_001E:
  00001E  206efff4             movea.l  -$c(a6), a0
  000022  226efff4             movea.l  -$c(a6), a1
  000026  20290008             move.l   $8(a1), d0
  00002A  e588                 lsl.l    #$2, d0
  00002C  20680004             movea.l  $4(a0), a0
  000030  d1c0                 adda.l   d0, a0
  000032  2d48ffe8             move.l   a0, -$18(a6)
  000036  206efff4             movea.l  -$c(a6), a0
  00003A  20280010             move.l   $10(a0), d0
  00003E  4efa025c             jmp      loc_029C(pc)

loc_0042:
  000042  206efff4             movea.l  -$c(a6), a0
  000046  226efff4             movea.l  -$c(a6), a1
  00004A  20290018             move.l   $18(a1), d0
  00004E  e588                 lsl.l    #$2, d0
  000050  20680014             movea.l  $14(a0), a0
  000054  d1c0                 adda.l   d0, a0
  000056  2d48fff0             move.l   a0, -$10(a6)
  00005A  206efff4             movea.l  -$c(a6), a0
  00005E  20280020             move.l   $20(a0), d0
  000062  4efa00e2             jmp      loc_0146(pc)

loc_0066:
  000066  206efff4             movea.l  -$c(a6), a0
  00006A  226efff4             movea.l  -$c(a6), a1
  00006E  20290028             move.l   $28(a1), d0
  000072  e588                 lsl.l    #$2, d0
  000074  20680024             movea.l  $24(a0), a0
  000078  d1c0                 adda.l   d0, a0
  00007A  2d48ffec             move.l   a0, -$14(a6)

loc_007E:
  00007E  53aeffd8             subq.l   #$1, -$28(a6)
  000082  202effd8             move.l   -$28(a6), d0
  000086  5280                 addq.l   #$1, d0
  000088  4a80                 tst.l    d0
  00008A  67000040             beq.w    loc_00CC
  00008E  206efff0             movea.l  -$10(a6), a0
  000092  226effec             movea.l  -$14(a6), a1
  000096  2010                 move.l   (a0), d0
  000098  9091                 sub.l    (a1), d0
  00009A  206effe8             movea.l  -$18(a6), a0
  00009E  2080                 move.l   d0, (a0)
  0000A0  206efff4             movea.l  -$c(a6), a0
  0000A4  2028000c             move.l   $c(a0), d0
  0000A8  e588                 lsl.l    #$2, d0
  0000AA  d1aeffe8             add.l    d0, -$18(a6)
  0000AE  206efff4             movea.l  -$c(a6), a0
  0000B2  2028001c             move.l   $1c(a0), d0
  0000B6  e588                 lsl.l    #$2, d0
  0000B8  d1aefff0             add.l    d0, -$10(a6)
  0000BC  206efff4             movea.l  -$c(a6), a0
  0000C0  2028002c             move.l   $2c(a0), d0
  0000C4  e588                 lsl.l    #$2, d0
  0000C6  d1aeffec             add.l    d0, -$14(a6)
  0000CA  60b2                 bra.b    loc_007E

loc_00CC:
  0000CC  4efa0094             jmp      loc_0162(pc)

loc_00D0:
  0000D0  206efff4             movea.l  -$c(a6), a0
  0000D4  2d680024ffec         move.l   $24(a0), -$14(a6)
  0000DA  206efff4             movea.l  -$c(a6), a0
  0000DE  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_00E4:
  0000E4  53aeffd8             subq.l   #$1, -$28(a6)
  0000E8  202effd8             move.l   -$28(a6), d0
  0000EC  5280                 addq.l   #$1, d0
  0000EE  4a80                 tst.l    d0
  0000F0  67000046             beq.w    loc_0138
  0000F4  202effec             move.l   -$14(a6), d0
  0000F8  222effe0             move.l   -$20(a6), d1
  0000FC  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000100  206efff0             movea.l  -$10(a6), a0
  000104  2210                 move.l   (a0), d1
  000106  9280                 sub.l    d0, d1
  000108  206effe8             movea.l  -$18(a6), a0
  00010C  2081                 move.l   d1, (a0)
  00010E  206efff4             movea.l  -$c(a6), a0
  000112  2028000c             move.l   $c(a0), d0
  000116  e588                 lsl.l    #$2, d0
  000118  d1aeffe8             add.l    d0, -$18(a6)
  00011C  206efff4             movea.l  -$c(a6), a0
  000120  2028001c             move.l   $1c(a0), d0
  000124  e588                 lsl.l    #$2, d0
  000126  d1aefff0             add.l    d0, -$10(a6)
  00012A  206efff4             movea.l  -$c(a6), a0
  00012E  2028002c             move.l   $2c(a0), d0
  000132  d1aeffe0             add.l    d0, -$20(a6)
  000136  60ac                 bra.b    loc_00E4

loc_0138:
  000138  4efa0028             jmp      loc_0162(pc)

loc_013C:
  00013C  700c                 moveq    #$c, d0

loc_013E:
  00013E  4e5e                 unlk     a6
  000140  4e75                 rts
  000142  4efa001e             jmp      loc_0162(pc)

loc_0146:
  000146  0680fffffffe         addi.l   #$fffffffe, d0
  00014C  6700ff18             beq.w    loc_0066
  000150  04800000000b         subi.l   #$b, d0
  000156  6700ff78             beq.w    loc_00D0
  00015A  5380                 subq.l   #$1, d0
  00015C  6700ff72             beq.w    loc_00D0
  000160  60da                 bra.b    loc_013C

loc_0162:
  000162  4efa0154             jmp      loc_02B8(pc)

loc_0166:
  000166  206efff4             movea.l  -$c(a6), a0
  00016A  2d680014fff0         move.l   $14(a0), -$10(a6)
  000170  206efff4             movea.l  -$c(a6), a0
  000174  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00017A  206efff4             movea.l  -$c(a6), a0
  00017E  20280020             move.l   $20(a0), d0
  000182  4efa00ee             jmp      loc_0272(pc)

loc_0186:
  000186  206efff4             movea.l  -$c(a6), a0
  00018A  226efff4             movea.l  -$c(a6), a1
  00018E  20290028             move.l   $28(a1), d0
  000192  e588                 lsl.l    #$2, d0
  000194  20680024             movea.l  $24(a0), a0
  000198  d1c0                 adda.l   d0, a0
  00019A  2d48ffec             move.l   a0, -$14(a6)

loc_019E:
  00019E  53aeffd8             subq.l   #$1, -$28(a6)
  0001A2  202effd8             move.l   -$28(a6), d0
  0001A6  5280                 addq.l   #$1, d0
  0001A8  4a80                 tst.l    d0
  0001AA  67000044             beq.w    loc_01F0
  0001AE  202efff0             move.l   -$10(a6), d0
  0001B2  222effe4             move.l   -$1c(a6), d1
  0001B6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0001BA  206effec             movea.l  -$14(a6), a0
  0001BE  9090                 sub.l    (a0), d0
  0001C0  206effe8             movea.l  -$18(a6), a0
  0001C4  2080                 move.l   d0, (a0)
  0001C6  206efff4             movea.l  -$c(a6), a0
  0001CA  2028000c             move.l   $c(a0), d0
  0001CE  e588                 lsl.l    #$2, d0
  0001D0  d1aeffe8             add.l    d0, -$18(a6)
  0001D4  206efff4             movea.l  -$c(a6), a0
  0001D8  2028001c             move.l   $1c(a0), d0
  0001DC  d1aeffe4             add.l    d0, -$1c(a6)
  0001E0  206efff4             movea.l  -$c(a6), a0
  0001E4  2028002c             move.l   $2c(a0), d0
  0001E8  e588                 lsl.l    #$2, d0
  0001EA  d1aeffec             add.l    d0, -$14(a6)
  0001EE  60ae                 bra.b    loc_019E

loc_01F0:
  0001F0  4efa009c             jmp      loc_028E(pc)

loc_01F4:
  0001F4  206efff4             movea.l  -$c(a6), a0
  0001F8  2d680024ffec         move.l   $24(a0), -$14(a6)
  0001FE  206efff4             movea.l  -$c(a6), a0
  000202  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0208:
  000208  53aeffd8             subq.l   #$1, -$28(a6)
  00020C  202effd8             move.l   -$28(a6), d0
  000210  5280                 addq.l   #$1, d0
  000212  4a80                 tst.l    d0
  000214  6700004e             beq.w    loc_0264
  000218  202effec             move.l   -$14(a6), d0
  00021C  222effe0             move.l   -$20(a6), d1
  000220  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000224  2f00                 move.l   d0, -(a7)
  000226  202efff0             move.l   -$10(a6), d0
  00022A  222effe4             move.l   -$1c(a6), d1
  00022E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000232  221f                 move.l   (a7)+, d1
  000234  9081                 sub.l    d1, d0
  000236  206effe8             movea.l  -$18(a6), a0
  00023A  2080                 move.l   d0, (a0)
  00023C  206efff4             movea.l  -$c(a6), a0
  000240  2028000c             move.l   $c(a0), d0
  000244  e588                 lsl.l    #$2, d0
  000246  d1aeffe8             add.l    d0, -$18(a6)
  00024A  206efff4             movea.l  -$c(a6), a0
  00024E  2028001c             move.l   $1c(a0), d0
  000252  d1aeffe4             add.l    d0, -$1c(a6)
  000256  206efff4             movea.l  -$c(a6), a0
  00025A  2028002c             move.l   $2c(a0), d0
  00025E  d1aeffe0             add.l    d0, -$20(a6)
  000262  60a4                 bra.b    loc_0208

loc_0264:
  000264  4efa0028             jmp      loc_028E(pc)

loc_0268:
  000268  700c                 moveq    #$c, d0
  00026A  6000fed2             bra.w    loc_013E
  00026E  4efa001e             jmp      loc_028E(pc)

loc_0272:
  000272  0680fffffffe         addi.l   #$fffffffe, d0
  000278  6700ff0c             beq.w    loc_0186
  00027C  04800000000b         subi.l   #$b, d0
  000282  6700ff70             beq.w    loc_01F4
  000286  5380                 subq.l   #$1, d0
  000288  6700ff6a             beq.w    loc_01F4
  00028C  60da                 bra.b    loc_0268

loc_028E:
  00028E  4efa0028             jmp      loc_02B8(pc)

loc_0292:
  000292  700c                 moveq    #$c, d0
  000294  6000fea8             bra.w    loc_013E
  000298  4efa001e             jmp      loc_02B8(pc)

loc_029C:
  00029C  0680fffffffe         addi.l   #$fffffffe, d0
  0002A2  6700fd9e             beq.w    loc_0042
  0002A6  04800000000b         subi.l   #$b, d0
  0002AC  6700feb8             beq.w    loc_0166
  0002B0  5380                 subq.l   #$1, d0
  0002B2  6700feb2             beq.w    loc_0166
  0002B6  60da                 bra.b    loc_0292

loc_02B8:
  0002B8  4efa0656             jmp      loc_0910(pc)

loc_02BC:
  0002BC  206efff4             movea.l  -$c(a6), a0
  0002C0  226efff4             movea.l  -$c(a6), a1
  0002C4  700a                 moveq    #$a, d0
  0002C6  22290008             move.l   $8(a1), d1
  0002CA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002CE  20680004             movea.l  $4(a0), a0
  0002D2  d1c1                 adda.l   d1, a0
  0002D4  2d48ffe8             move.l   a0, -$18(a6)
  0002D8  206efff4             movea.l  -$c(a6), a0
  0002DC  20280010             move.l   $10(a0), d0
  0002E0  4efa05ec             jmp      loc_08CE(pc)

loc_02E4:
  0002E4  206efff4             movea.l  -$c(a6), a0
  0002E8  226efff4             movea.l  -$c(a6), a1
  0002EC  20290018             move.l   $18(a1), d0
  0002F0  e588                 lsl.l    #$2, d0
  0002F2  20680014             movea.l  $14(a0), a0
  0002F6  d1c0                 adda.l   d0, a0
  0002F8  2d48fff0             move.l   a0, -$10(a6)
  0002FC  206efff4             movea.l  -$c(a6), a0
  000300  20280020             move.l   $20(a0), d0
  000304  4efa0182             jmp      loc_0488(pc)

loc_0308:
  000308  206efff4             movea.l  -$c(a6), a0
  00030C  226efff4             movea.l  -$c(a6), a1
  000310  20290028             move.l   $28(a1), d0
  000314  e588                 lsl.l    #$2, d0
  000316  20680024             movea.l  $24(a0), a0
  00031A  d1c0                 adda.l   d0, a0
  00031C  2d48ffec             move.l   a0, -$14(a6)

loc_0320:
  000320  53aeffd8             subq.l   #$1, -$28(a6)
  000324  202effd8             move.l   -$28(a6), d0
  000328  5280                 addq.l   #$1, d0
  00032A  4a80                 tst.l    d0
  00032C  67000046             beq.w    loc_0374
  000330  206efff0             movea.l  -$10(a6), a0
  000334  226effec             movea.l  -$14(a6), a1
  000338  2010                 move.l   (a0), d0
  00033A  9091                 sub.l    (a1), d0
  00033C  206effe8             movea.l  -$18(a6), a0
  000340  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000344  206efff4             movea.l  -$c(a6), a0
  000348  700a                 moveq    #$a, d0
  00034A  2228000c             move.l   $c(a0), d1
  00034E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000352  d3aeffe8             add.l    d1, -$18(a6)
  000356  206efff4             movea.l  -$c(a6), a0
  00035A  2028001c             move.l   $1c(a0), d0
  00035E  e588                 lsl.l    #$2, d0
  000360  d1aefff0             add.l    d0, -$10(a6)
  000364  206efff4             movea.l  -$c(a6), a0
  000368  2028002c             move.l   $2c(a0), d0
  00036C  e588                 lsl.l    #$2, d0
  00036E  d1aeffec             add.l    d0, -$14(a6)
  000372  60ac                 bra.b    loc_0320

loc_0374:
  000374  4efa0134             jmp      loc_04AA(pc)

loc_0378:
  000378  206efff4             movea.l  -$c(a6), a0
  00037C  226efff4             movea.l  -$c(a6), a1
  000380  700a                 moveq    #$a, d0
  000382  22290028             move.l   $28(a1), d1
  000386  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00038A  20680024             movea.l  $24(a0), a0
  00038E  d1c1                 adda.l   d1, a0
  000390  2d48ffec             move.l   a0, -$14(a6)

loc_0394:
  000394  53aeffd8             subq.l   #$1, -$28(a6)
  000398  202effd8             move.l   -$28(a6), d0
  00039C  5280                 addq.l   #$1, d0
  00039E  4a80                 tst.l    d0
  0003A0  67000064             beq.w    loc_0406
  0003A4  206efff0             movea.l  -$10(a6), a0
  0003A8  226effec             movea.l  -$14(a6), a1
  0003AC  2010                 move.l   (a0), d0
  0003AE  41eeffb0             lea.l    -$50(a6), a0
  0003B2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0003B6  4851                 pea.l    (a1)
  0003B8  2f08                 move.l   a0, -(a7)
  0003BA  3f3c0002             move.w   #$2, -(a7)
  0003BE  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0003C0  226effe8             movea.l  -$18(a6), a1
  0003C4  2290                 move.l   (a0), (a1)
  0003C6  236800040004         move.l   $4(a0), $4(a1)
  0003CC  336800080008         move.w   $8(a0), $8(a1)
  0003D2  206efff4             movea.l  -$c(a6), a0
  0003D6  700a                 moveq    #$a, d0
  0003D8  2228000c             move.l   $c(a0), d1
  0003DC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003E0  d3aeffe8             add.l    d1, -$18(a6)
  0003E4  206efff4             movea.l  -$c(a6), a0
  0003E8  2028001c             move.l   $1c(a0), d0
  0003EC  e588                 lsl.l    #$2, d0
  0003EE  d1aefff0             add.l    d0, -$10(a6)
  0003F2  206efff4             movea.l  -$c(a6), a0
  0003F6  700a                 moveq    #$a, d0
  0003F8  2228002c             move.l   $2c(a0), d1
  0003FC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000400  d3aeffec             add.l    d1, -$14(a6)
  000404  608e                 bra.b    loc_0394

loc_0406:
  000406  4efa00a2             jmp      loc_04AA(pc)

loc_040A:
  00040A  206efff4             movea.l  -$c(a6), a0
  00040E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000414  206efff4             movea.l  -$c(a6), a0
  000418  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_041E:
  00041E  53aeffd8             subq.l   #$1, -$28(a6)
  000422  202effd8             move.l   -$28(a6), d0
  000426  5280                 addq.l   #$1, d0
  000428  4a80                 tst.l    d0
  00042A  6700004e             beq.w    loc_047A
  00042E  202effec             move.l   -$14(a6), d0
  000432  222effe0             move.l   -$20(a6), d1
  000436  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00043A  206efff0             movea.l  -$10(a6), a0
  00043E  2210                 move.l   (a0), d1
  000440  9280                 sub.l    d0, d1
  000442  206effe8             movea.l  -$18(a6), a0
  000446  2001                 move.l   d1, d0
  000448  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00044C  206efff4             movea.l  -$c(a6), a0
  000450  700a                 moveq    #$a, d0
  000452  2228000c             move.l   $c(a0), d1
  000456  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00045A  d3aeffe8             add.l    d1, -$18(a6)
  00045E  206efff4             movea.l  -$c(a6), a0
  000462  2028001c             move.l   $1c(a0), d0
  000466  e588                 lsl.l    #$2, d0
  000468  d1aefff0             add.l    d0, -$10(a6)
  00046C  206efff4             movea.l  -$c(a6), a0
  000470  2028002c             move.l   $2c(a0), d0
  000474  d1aeffe0             add.l    d0, -$20(a6)
  000478  60a4                 bra.b    loc_041E

loc_047A:
  00047A  4efa002e             jmp      loc_04AA(pc)

loc_047E:
  00047E  700c                 moveq    #$c, d0
  000480  6000fcbc             bra.w    loc_013E
  000484  4efa0024             jmp      loc_04AA(pc)

loc_0488:
  000488  0680fffffffe         addi.l   #$fffffffe, d0
  00048E  6700fe78             beq.w    loc_0308
  000492  5380                 subq.l   #$1, d0
  000494  6700fee2             beq.w    loc_0378
  000498  04800000000a         subi.l   #$a, d0
  00049E  6700ff6a             beq.w    loc_040A
  0004A2  5380                 subq.l   #$1, d0
  0004A4  6700ff64             beq.w    loc_040A
  0004A8  60d4                 bra.b    loc_047E

loc_04AA:
  0004AA  4efa0444             jmp      loc_08F0(pc)

loc_04AE:
  0004AE  206efff4             movea.l  -$c(a6), a0
  0004B2  226efff4             movea.l  -$c(a6), a1
  0004B6  700a                 moveq    #$a, d0
  0004B8  22290018             move.l   $18(a1), d1
  0004BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004C0  20680014             movea.l  $14(a0), a0
  0004C4  d1c1                 adda.l   d1, a0
  0004C6  2d48fff0             move.l   a0, -$10(a6)
  0004CA  206efff4             movea.l  -$c(a6), a0
  0004CE  20280020             move.l   $20(a0), d0
  0004D2  4efa01f4             jmp      loc_06C8(pc)

loc_04D6:
  0004D6  206efff4             movea.l  -$c(a6), a0
  0004DA  226efff4             movea.l  -$c(a6), a1
  0004DE  20290028             move.l   $28(a1), d0
  0004E2  e588                 lsl.l    #$2, d0
  0004E4  20680024             movea.l  $24(a0), a0
  0004E8  d1c0                 adda.l   d0, a0
  0004EA  2d48ffec             move.l   a0, -$14(a6)

loc_04EE:
  0004EE  53aeffd8             subq.l   #$1, -$28(a6)
  0004F2  202effd8             move.l   -$28(a6), d0
  0004F6  5280                 addq.l   #$1, d0
  0004F8  4a80                 tst.l    d0
  0004FA  6700007a             beq.w    loc_0576
  0004FE  206efff0             movea.l  -$10(a6), a0
  000502  226effec             movea.l  -$14(a6), a1
  000506  2d50ffb0             move.l   (a0), -$50(a6)
  00050A  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  000510  3d680008ffb8         move.w   $8(a0), -$48(a6)
  000516  2011                 move.l   (a1), d0
  000518  41eeffba             lea.l    -$46(a6), a0
  00051C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000520  2f08                 move.l   a0, -(a7)
  000522  486effb0             pea.l    -$50(a6)
  000526  3f3c0002             move.w   #$2, -(a7)
  00052A  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00052C  206effe8             movea.l  -$18(a6), a0
  000530  20aeffb0             move.l   -$50(a6), (a0)
  000534  216effb40004         move.l   -$4c(a6), $4(a0)
  00053A  316effb80008         move.w   -$48(a6), $8(a0)
  000540  206efff4             movea.l  -$c(a6), a0
  000544  700a                 moveq    #$a, d0
  000546  2228000c             move.l   $c(a0), d1
  00054A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00054E  d3aeffe8             add.l    d1, -$18(a6)
  000552  206efff4             movea.l  -$c(a6), a0
  000556  700a                 moveq    #$a, d0
  000558  2228001c             move.l   $1c(a0), d1
  00055C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000560  d3aefff0             add.l    d1, -$10(a6)
  000564  206efff4             movea.l  -$c(a6), a0
  000568  2028002c             move.l   $2c(a0), d0
  00056C  e588                 lsl.l    #$2, d0
  00056E  d1aeffec             add.l    d0, -$14(a6)
  000572  6000ff7a             bra.w    loc_04EE

loc_0576:
  000576  4efa0172             jmp      loc_06EA(pc)

loc_057A:
  00057A  206efff4             movea.l  -$c(a6), a0
  00057E  226efff4             movea.l  -$c(a6), a1
  000582  700a                 moveq    #$a, d0
  000584  22290028             move.l   $28(a1), d1
  000588  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00058C  20680024             movea.l  $24(a0), a0
  000590  d1c1                 adda.l   d1, a0
  000592  2d48ffec             move.l   a0, -$14(a6)

loc_0596:
  000596  53aeffd8             subq.l   #$1, -$28(a6)
  00059A  202effd8             move.l   -$28(a6), d0
  00059E  5280                 addq.l   #$1, d0
  0005A0  4a80                 tst.l    d0
  0005A2  67000072             beq.w    loc_0616
  0005A6  206efff0             movea.l  -$10(a6), a0
  0005AA  226effec             movea.l  -$14(a6), a1
  0005AE  2d50ffb0             move.l   (a0), -$50(a6)
  0005B2  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  0005B8  3d680008ffb8         move.w   $8(a0), -$48(a6)
  0005BE  4851                 pea.l    (a1)
  0005C0  486effb0             pea.l    -$50(a6)
  0005C4  3f3c0002             move.w   #$2, -(a7)
  0005C8  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0005CA  206effe8             movea.l  -$18(a6), a0
  0005CE  20aeffb0             move.l   -$50(a6), (a0)
  0005D2  216effb40004         move.l   -$4c(a6), $4(a0)
  0005D8  316effb80008         move.w   -$48(a6), $8(a0)
  0005DE  206efff4             movea.l  -$c(a6), a0
  0005E2  700a                 moveq    #$a, d0
  0005E4  2228000c             move.l   $c(a0), d1
  0005E8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005EC  d3aeffe8             add.l    d1, -$18(a6)
  0005F0  206efff4             movea.l  -$c(a6), a0
  0005F4  700a                 moveq    #$a, d0
  0005F6  2228001c             move.l   $1c(a0), d1
  0005FA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005FE  d3aefff0             add.l    d1, -$10(a6)
  000602  206efff4             movea.l  -$c(a6), a0
  000606  700a                 moveq    #$a, d0
  000608  2228002c             move.l   $2c(a0), d1
  00060C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000610  d3aeffec             add.l    d1, -$14(a6)
  000614  6080                 bra.b    loc_0596

loc_0616:
  000616  4efa00d2             jmp      loc_06EA(pc)

loc_061A:
  00061A  206efff4             movea.l  -$c(a6), a0
  00061E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000624  206efff4             movea.l  -$c(a6), a0
  000628  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_062E:
  00062E  53aeffd8             subq.l   #$1, -$28(a6)
  000632  202effd8             move.l   -$28(a6), d0
  000636  5280                 addq.l   #$1, d0
  000638  4a80                 tst.l    d0
  00063A  6700007e             beq.w    loc_06BA
  00063E  202effec             move.l   -$14(a6), d0
  000642  222effe0             move.l   -$20(a6), d1
  000646  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00064A  206efff0             movea.l  -$10(a6), a0
  00064E  2d50ffb0             move.l   (a0), -$50(a6)
  000652  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  000658  3d680008ffb8         move.w   $8(a0), -$48(a6)
  00065E  41eeffba             lea.l    -$46(a6), a0
  000662  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000666  2f08                 move.l   a0, -(a7)
  000668  486effb0             pea.l    -$50(a6)
  00066C  3f3c0002             move.w   #$2, -(a7)
  000670  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000672  206effe8             movea.l  -$18(a6), a0
  000676  20aeffb0             move.l   -$50(a6), (a0)
  00067A  216effb40004         move.l   -$4c(a6), $4(a0)
  000680  316effb80008         move.w   -$48(a6), $8(a0)
  000686  206efff4             movea.l  -$c(a6), a0
  00068A  700a                 moveq    #$a, d0
  00068C  2228000c             move.l   $c(a0), d1
  000690  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000694  d3aeffe8             add.l    d1, -$18(a6)
  000698  206efff4             movea.l  -$c(a6), a0
  00069C  700a                 moveq    #$a, d0
  00069E  2228001c             move.l   $1c(a0), d1
  0006A2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006A6  d3aefff0             add.l    d1, -$10(a6)
  0006AA  206efff4             movea.l  -$c(a6), a0
  0006AE  2028002c             move.l   $2c(a0), d0
  0006B2  d1aeffe0             add.l    d0, -$20(a6)
  0006B6  6000ff76             bra.w    loc_062E

loc_06BA:
  0006BA  4efa002e             jmp      loc_06EA(pc)

loc_06BE:
  0006BE  700c                 moveq    #$c, d0
  0006C0  6000fa7c             bra.w    loc_013E
  0006C4  4efa0024             jmp      loc_06EA(pc)

loc_06C8:
  0006C8  0680fffffffe         addi.l   #$fffffffe, d0
  0006CE  6700fe06             beq.w    loc_04D6
  0006D2  5380                 subq.l   #$1, d0
  0006D4  6700fea4             beq.w    loc_057A
  0006D8  04800000000a         subi.l   #$a, d0
  0006DE  6700ff3a             beq.w    loc_061A
  0006E2  5380                 subq.l   #$1, d0
  0006E4  6700ff34             beq.w    loc_061A
  0006E8  60d4                 bra.b    loc_06BE

loc_06EA:
  0006EA  4efa0204             jmp      loc_08F0(pc)

loc_06EE:
  0006EE  206efff4             movea.l  -$c(a6), a0
  0006F2  2d680014fff0         move.l   $14(a0), -$10(a6)
  0006F8  206efff4             movea.l  -$c(a6), a0
  0006FC  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000702  206efff4             movea.l  -$c(a6), a0
  000706  20280020             move.l   $20(a0), d0
  00070A  4efa0192             jmp      loc_089E(pc)

loc_070E:
  00070E  206efff4             movea.l  -$c(a6), a0
  000712  226efff4             movea.l  -$c(a6), a1
  000716  20290028             move.l   $28(a1), d0
  00071A  e588                 lsl.l    #$2, d0
  00071C  20680024             movea.l  $24(a0), a0
  000720  d1c0                 adda.l   d0, a0
  000722  2d48ffec             move.l   a0, -$14(a6)

loc_0726:
  000726  53aeffd8             subq.l   #$1, -$28(a6)
  00072A  202effd8             move.l   -$28(a6), d0
  00072E  5280                 addq.l   #$1, d0
  000730  4a80                 tst.l    d0
  000732  6700004a             beq.w    loc_077E
  000736  202efff0             move.l   -$10(a6), d0
  00073A  222effe4             move.l   -$1c(a6), d1
  00073E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000742  206effec             movea.l  -$14(a6), a0
  000746  9090                 sub.l    (a0), d0
  000748  206effe8             movea.l  -$18(a6), a0
  00074C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000750  206efff4             movea.l  -$c(a6), a0
  000754  700a                 moveq    #$a, d0
  000756  2228000c             move.l   $c(a0), d1
  00075A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00075E  d3aeffe8             add.l    d1, -$18(a6)
  000762  206efff4             movea.l  -$c(a6), a0
  000766  2028001c             move.l   $1c(a0), d0
  00076A  d1aeffe4             add.l    d0, -$1c(a6)
  00076E  206efff4             movea.l  -$c(a6), a0
  000772  2028002c             move.l   $2c(a0), d0
  000776  e588                 lsl.l    #$2, d0
  000778  d1aeffec             add.l    d0, -$14(a6)
  00077C  60a8                 bra.b    loc_0726

loc_077E:
  00077E  4efa0140             jmp      loc_08C0(pc)

loc_0782:
  000782  206efff4             movea.l  -$c(a6), a0
  000786  226efff4             movea.l  -$c(a6), a1
  00078A  700a                 moveq    #$a, d0
  00078C  22290028             move.l   $28(a1), d1
  000790  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000794  20680024             movea.l  $24(a0), a0
  000798  d1c1                 adda.l   d1, a0
  00079A  2d48ffec             move.l   a0, -$14(a6)

loc_079E:
  00079E  53aeffd8             subq.l   #$1, -$28(a6)
  0007A2  202effd8             move.l   -$28(a6), d0
  0007A6  5280                 addq.l   #$1, d0
  0007A8  4a80                 tst.l    d0
  0007AA  6700006a             beq.w    loc_0816
  0007AE  202efff0             move.l   -$10(a6), d0
  0007B2  222effe4             move.l   -$1c(a6), d1
  0007B6  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0007BA  206effec             movea.l  -$14(a6), a0
  0007BE  2248                 movea.l  a0, a1
  0007C0  41eeffb0             lea.l    -$50(a6), a0
  0007C4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0007C8  4851                 pea.l    (a1)
  0007CA  2f08                 move.l   a0, -(a7)
  0007CC  3f3c0002             move.w   #$2, -(a7)
  0007D0  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0007D2  226effe8             movea.l  -$18(a6), a1
  0007D6  2290                 move.l   (a0), (a1)
  0007D8  236800040004         move.l   $4(a0), $4(a1)
  0007DE  336800080008         move.w   $8(a0), $8(a1)
  0007E4  206efff4             movea.l  -$c(a6), a0
  0007E8  700a                 moveq    #$a, d0
  0007EA  2228000c             move.l   $c(a0), d1
  0007EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0007F2  d3aeffe8             add.l    d1, -$18(a6)
  0007F6  206efff4             movea.l  -$c(a6), a0
  0007FA  2028001c             move.l   $1c(a0), d0
  0007FE  d1aeffe4             add.l    d0, -$1c(a6)
  000802  206efff4             movea.l  -$c(a6), a0
  000806  700a                 moveq    #$a, d0
  000808  2228002c             move.l   $2c(a0), d1
  00080C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000810  d3aeffec             add.l    d1, -$14(a6)
  000814  6088                 bra.b    loc_079E

loc_0816:
  000816  4efa00a8             jmp      loc_08C0(pc)

loc_081A:
  00081A  206efff4             movea.l  -$c(a6), a0
  00081E  2d680024ffec         move.l   $24(a0), -$14(a6)
  000824  206efff4             movea.l  -$c(a6), a0
  000828  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_082E:
  00082E  53aeffd8             subq.l   #$1, -$28(a6)
  000832  202effd8             move.l   -$28(a6), d0
  000836  5280                 addq.l   #$1, d0
  000838  4a80                 tst.l    d0
  00083A  67000054             beq.w    loc_0890
  00083E  202effec             move.l   -$14(a6), d0
  000842  222effe0             move.l   -$20(a6), d1
  000846  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00084A  2f00                 move.l   d0, -(a7)
  00084C  202efff0             move.l   -$10(a6), d0
  000850  222effe4             move.l   -$1c(a6), d1
  000854  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000858  221f                 move.l   (a7)+, d1
  00085A  9081                 sub.l    d1, d0
  00085C  206effe8             movea.l  -$18(a6), a0
  000860  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000864  206efff4             movea.l  -$c(a6), a0
  000868  700a                 moveq    #$a, d0
  00086A  2228000c             move.l   $c(a0), d1
  00086E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000872  d3aeffe8             add.l    d1, -$18(a6)
  000876  206efff4             movea.l  -$c(a6), a0
  00087A  2028001c             move.l   $1c(a0), d0
  00087E  d1aeffe4             add.l    d0, -$1c(a6)
  000882  206efff4             movea.l  -$c(a6), a0
  000886  2028002c             move.l   $2c(a0), d0
  00088A  d1aeffe0             add.l    d0, -$20(a6)
  00088E  609e                 bra.b    loc_082E

loc_0890:
  000890  4efa002e             jmp      loc_08C0(pc)

loc_0894:
  000894  700c                 moveq    #$c, d0
  000896  6000f8a6             bra.w    loc_013E
  00089A  4efa0024             jmp      loc_08C0(pc)

loc_089E:
  00089E  0680fffffffe         addi.l   #$fffffffe, d0
  0008A4  6700fe68             beq.w    loc_070E
  0008A8  5380                 subq.l   #$1, d0
  0008AA  6700fed6             beq.w    loc_0782
  0008AE  04800000000a         subi.l   #$a, d0
  0008B4  6700ff64             beq.w    loc_081A
  0008B8  5380                 subq.l   #$1, d0
  0008BA  6700ff5e             beq.w    loc_081A
  0008BE  60d4                 bra.b    loc_0894

loc_08C0:
  0008C0  4efa002e             jmp      loc_08F0(pc)

loc_08C4:
  0008C4  700c                 moveq    #$c, d0
  0008C6  6000f876             bra.w    loc_013E
  0008CA  4efa0024             jmp      loc_08F0(pc)

loc_08CE:
  0008CE  0680fffffffe         addi.l   #$fffffffe, d0
  0008D4  6700fa0e             beq.w    loc_02E4
  0008D8  5380                 subq.l   #$1, d0
  0008DA  6700fbd2             beq.w    loc_04AE
  0008DE  04800000000a         subi.l   #$a, d0
  0008E4  6700fe08             beq.w    loc_06EE
  0008E8  5380                 subq.l   #$1, d0
  0008EA  6700fe02             beq.w    loc_06EE
  0008EE  60d4                 bra.b    loc_08C4

loc_08F0:
  0008F0  4efa001e             jmp      loc_0910(pc)

loc_08F4:
  0008F4  700c                 moveq    #$c, d0
  0008F6  6000f846             bra.w    loc_013E
  0008FA  4efa0014             jmp      loc_0910(pc)

loc_08FE:
  0008FE  0680fffffffe         addi.l   #$fffffffe, d0
  000904  6700f718             beq.w    loc_001E
  000908  5380                 subq.l   #$1, d0
  00090A  6700f9b0             beq.w    loc_02BC
  00090E  60e4                 bra.b    loc_08F4

loc_0910:
  000910  4280                 clr.l    d0
  000912  6000f82a             bra.w    loc_013E
