; CODE 27  (2316 bytes; first jump-table entry at A5+$0980, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT300:
  000000  4e56ffb0             link.w   a6, #$ffb0
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000014  206efff4             movea.l  -$c(a6), a0
  000018  2010                 move.l   (a0), d0
  00001A  4efa08d8             jmp      loc_08F4(pc)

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
  000098  d091                 add.l    (a1), d0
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
  000106  d280                 add.l    d0, d1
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
  0001BE  d090                 add.l    (a0), d0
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
  000234  d081                 add.l    d1, d0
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
  0002B8  4efa064c             jmp      loc_0906(pc)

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
  0002E0  4efa05e2             jmp      loc_08C4(pc)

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
  000304  4efa0180             jmp      loc_0486(pc)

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
  00033A  d091                 add.l    (a1), d0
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
  000374  4efa0132             jmp      loc_04A8(pc)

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
  0003A0  67000062             beq.w    loc_0404
  0003A4  206efff0             movea.l  -$10(a6), a0
  0003A8  226effec             movea.l  -$14(a6), a1
  0003AC  2010                 move.l   (a0), d0
  0003AE  41eeffb0             lea.l    -$50(a6), a0
  0003B2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0003B6  4851                 pea.l    (a1)
  0003B8  2f08                 move.l   a0, -(a7)
  0003BA  4267                 clr.w    -(a7)
  0003BC  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0003BE  226effe8             movea.l  -$18(a6), a1
  0003C2  2290                 move.l   (a0), (a1)
  0003C4  236800040004         move.l   $4(a0), $4(a1)
  0003CA  336800080008         move.w   $8(a0), $8(a1)
  0003D0  206efff4             movea.l  -$c(a6), a0
  0003D4  700a                 moveq    #$a, d0
  0003D6  2228000c             move.l   $c(a0), d1
  0003DA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003DE  d3aeffe8             add.l    d1, -$18(a6)
  0003E2  206efff4             movea.l  -$c(a6), a0
  0003E6  2028001c             move.l   $1c(a0), d0
  0003EA  e588                 lsl.l    #$2, d0
  0003EC  d1aefff0             add.l    d0, -$10(a6)
  0003F0  206efff4             movea.l  -$c(a6), a0
  0003F4  700a                 moveq    #$a, d0
  0003F6  2228002c             move.l   $2c(a0), d1
  0003FA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003FE  d3aeffec             add.l    d1, -$14(a6)
  000402  6090                 bra.b    loc_0394

loc_0404:
  000404  4efa00a2             jmp      loc_04A8(pc)

loc_0408:
  000408  206efff4             movea.l  -$c(a6), a0
  00040C  2d680024ffec         move.l   $24(a0), -$14(a6)
  000412  206efff4             movea.l  -$c(a6), a0
  000416  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_041C:
  00041C  53aeffd8             subq.l   #$1, -$28(a6)
  000420  202effd8             move.l   -$28(a6), d0
  000424  5280                 addq.l   #$1, d0
  000426  4a80                 tst.l    d0
  000428  6700004e             beq.w    loc_0478
  00042C  202effec             move.l   -$14(a6), d0
  000430  222effe0             move.l   -$20(a6), d1
  000434  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000438  206efff0             movea.l  -$10(a6), a0
  00043C  2210                 move.l   (a0), d1
  00043E  d280                 add.l    d0, d1
  000440  206effe8             movea.l  -$18(a6), a0
  000444  2001                 move.l   d1, d0
  000446  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00044A  206efff4             movea.l  -$c(a6), a0
  00044E  700a                 moveq    #$a, d0
  000450  2228000c             move.l   $c(a0), d1
  000454  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000458  d3aeffe8             add.l    d1, -$18(a6)
  00045C  206efff4             movea.l  -$c(a6), a0
  000460  2028001c             move.l   $1c(a0), d0
  000464  e588                 lsl.l    #$2, d0
  000466  d1aefff0             add.l    d0, -$10(a6)
  00046A  206efff4             movea.l  -$c(a6), a0
  00046E  2028002c             move.l   $2c(a0), d0
  000472  d1aeffe0             add.l    d0, -$20(a6)
  000476  60a4                 bra.b    loc_041C

loc_0478:
  000478  4efa002e             jmp      loc_04A8(pc)

loc_047C:
  00047C  700c                 moveq    #$c, d0
  00047E  6000fcbe             bra.w    loc_013E
  000482  4efa0024             jmp      loc_04A8(pc)

loc_0486:
  000486  0680fffffffe         addi.l   #$fffffffe, d0
  00048C  6700fe7a             beq.w    loc_0308
  000490  5380                 subq.l   #$1, d0
  000492  6700fee4             beq.w    loc_0378
  000496  04800000000a         subi.l   #$a, d0
  00049C  6700ff6a             beq.w    loc_0408
  0004A0  5380                 subq.l   #$1, d0
  0004A2  6700ff64             beq.w    loc_0408
  0004A6  60d4                 bra.b    loc_047C

loc_04A8:
  0004A8  4efa043c             jmp      loc_08E6(pc)

loc_04AC:
  0004AC  206efff4             movea.l  -$c(a6), a0
  0004B0  226efff4             movea.l  -$c(a6), a1
  0004B4  700a                 moveq    #$a, d0
  0004B6  22290018             move.l   $18(a1), d1
  0004BA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004BE  20680014             movea.l  $14(a0), a0
  0004C2  d1c1                 adda.l   d1, a0
  0004C4  2d48fff0             move.l   a0, -$10(a6)
  0004C8  206efff4             movea.l  -$c(a6), a0
  0004CC  20280020             move.l   $20(a0), d0
  0004D0  4efa01ee             jmp      loc_06C0(pc)

loc_04D4:
  0004D4  206efff4             movea.l  -$c(a6), a0
  0004D8  226efff4             movea.l  -$c(a6), a1
  0004DC  20290028             move.l   $28(a1), d0
  0004E0  e588                 lsl.l    #$2, d0
  0004E2  20680024             movea.l  $24(a0), a0
  0004E6  d1c0                 adda.l   d0, a0
  0004E8  2d48ffec             move.l   a0, -$14(a6)

loc_04EC:
  0004EC  53aeffd8             subq.l   #$1, -$28(a6)
  0004F0  202effd8             move.l   -$28(a6), d0
  0004F4  5280                 addq.l   #$1, d0
  0004F6  4a80                 tst.l    d0
  0004F8  67000078             beq.w    loc_0572
  0004FC  206efff0             movea.l  -$10(a6), a0
  000500  226effec             movea.l  -$14(a6), a1
  000504  2d50ffb0             move.l   (a0), -$50(a6)
  000508  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  00050E  3d680008ffb8         move.w   $8(a0), -$48(a6)
  000514  2011                 move.l   (a1), d0
  000516  41eeffba             lea.l    -$46(a6), a0
  00051A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00051E  2f08                 move.l   a0, -(a7)
  000520  486effb0             pea.l    -$50(a6)
  000524  4267                 clr.w    -(a7)
  000526  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000528  206effe8             movea.l  -$18(a6), a0
  00052C  20aeffb0             move.l   -$50(a6), (a0)
  000530  216effb40004         move.l   -$4c(a6), $4(a0)
  000536  316effb80008         move.w   -$48(a6), $8(a0)
  00053C  206efff4             movea.l  -$c(a6), a0
  000540  700a                 moveq    #$a, d0
  000542  2228000c             move.l   $c(a0), d1
  000546  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00054A  d3aeffe8             add.l    d1, -$18(a6)
  00054E  206efff4             movea.l  -$c(a6), a0
  000552  700a                 moveq    #$a, d0
  000554  2228001c             move.l   $1c(a0), d1
  000558  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00055C  d3aefff0             add.l    d1, -$10(a6)
  000560  206efff4             movea.l  -$c(a6), a0
  000564  2028002c             move.l   $2c(a0), d0
  000568  e588                 lsl.l    #$2, d0
  00056A  d1aeffec             add.l    d0, -$14(a6)
  00056E  6000ff7c             bra.w    loc_04EC

loc_0572:
  000572  4efa016e             jmp      loc_06E2(pc)

loc_0576:
  000576  206efff4             movea.l  -$c(a6), a0
  00057A  226efff4             movea.l  -$c(a6), a1
  00057E  700a                 moveq    #$a, d0
  000580  22290028             move.l   $28(a1), d1
  000584  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000588  20680024             movea.l  $24(a0), a0
  00058C  d1c1                 adda.l   d1, a0
  00058E  2d48ffec             move.l   a0, -$14(a6)

loc_0592:
  000592  53aeffd8             subq.l   #$1, -$28(a6)
  000596  202effd8             move.l   -$28(a6), d0
  00059A  5280                 addq.l   #$1, d0
  00059C  4a80                 tst.l    d0
  00059E  67000070             beq.w    loc_0610
  0005A2  206efff0             movea.l  -$10(a6), a0
  0005A6  226effec             movea.l  -$14(a6), a1
  0005AA  2d50ffb0             move.l   (a0), -$50(a6)
  0005AE  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  0005B4  3d680008ffb8         move.w   $8(a0), -$48(a6)
  0005BA  4851                 pea.l    (a1)
  0005BC  486effb0             pea.l    -$50(a6)
  0005C0  4267                 clr.w    -(a7)
  0005C2  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0005C4  206effe8             movea.l  -$18(a6), a0
  0005C8  20aeffb0             move.l   -$50(a6), (a0)
  0005CC  216effb40004         move.l   -$4c(a6), $4(a0)
  0005D2  316effb80008         move.w   -$48(a6), $8(a0)
  0005D8  206efff4             movea.l  -$c(a6), a0
  0005DC  700a                 moveq    #$a, d0
  0005DE  2228000c             move.l   $c(a0), d1
  0005E2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005E6  d3aeffe8             add.l    d1, -$18(a6)
  0005EA  206efff4             movea.l  -$c(a6), a0
  0005EE  700a                 moveq    #$a, d0
  0005F0  2228001c             move.l   $1c(a0), d1
  0005F4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005F8  d3aefff0             add.l    d1, -$10(a6)
  0005FC  206efff4             movea.l  -$c(a6), a0
  000600  700a                 moveq    #$a, d0
  000602  2228002c             move.l   $2c(a0), d1
  000606  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00060A  d3aeffec             add.l    d1, -$14(a6)
  00060E  6082                 bra.b    loc_0592

loc_0610:
  000610  4efa00d0             jmp      loc_06E2(pc)

loc_0614:
  000614  206efff4             movea.l  -$c(a6), a0
  000618  2d680024ffec         move.l   $24(a0), -$14(a6)
  00061E  206efff4             movea.l  -$c(a6), a0
  000622  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0628:
  000628  53aeffd8             subq.l   #$1, -$28(a6)
  00062C  202effd8             move.l   -$28(a6), d0
  000630  5280                 addq.l   #$1, d0
  000632  4a80                 tst.l    d0
  000634  6700007c             beq.w    loc_06B2
  000638  202effec             move.l   -$14(a6), d0
  00063C  222effe0             move.l   -$20(a6), d1
  000640  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000644  206efff0             movea.l  -$10(a6), a0
  000648  2d50ffb0             move.l   (a0), -$50(a6)
  00064C  2d680004ffb4         move.l   $4(a0), -$4c(a6)
  000652  3d680008ffb8         move.w   $8(a0), -$48(a6)
  000658  41eeffba             lea.l    -$46(a6), a0
  00065C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000660  2f08                 move.l   a0, -(a7)
  000662  486effb0             pea.l    -$50(a6)
  000666  4267                 clr.w    -(a7)
  000668  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  00066A  206effe8             movea.l  -$18(a6), a0
  00066E  20aeffb0             move.l   -$50(a6), (a0)
  000672  216effb40004         move.l   -$4c(a6), $4(a0)
  000678  316effb80008         move.w   -$48(a6), $8(a0)
  00067E  206efff4             movea.l  -$c(a6), a0
  000682  700a                 moveq    #$a, d0
  000684  2228000c             move.l   $c(a0), d1
  000688  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00068C  d3aeffe8             add.l    d1, -$18(a6)
  000690  206efff4             movea.l  -$c(a6), a0
  000694  700a                 moveq    #$a, d0
  000696  2228001c             move.l   $1c(a0), d1
  00069A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00069E  d3aefff0             add.l    d1, -$10(a6)
  0006A2  206efff4             movea.l  -$c(a6), a0
  0006A6  2028002c             move.l   $2c(a0), d0
  0006AA  d1aeffe0             add.l    d0, -$20(a6)
  0006AE  6000ff78             bra.w    loc_0628

loc_06B2:
  0006B2  4efa002e             jmp      loc_06E2(pc)

loc_06B6:
  0006B6  700c                 moveq    #$c, d0
  0006B8  6000fa84             bra.w    loc_013E
  0006BC  4efa0024             jmp      loc_06E2(pc)

loc_06C0:
  0006C0  0680fffffffe         addi.l   #$fffffffe, d0
  0006C6  6700fe0c             beq.w    loc_04D4
  0006CA  5380                 subq.l   #$1, d0
  0006CC  6700fea8             beq.w    loc_0576
  0006D0  04800000000a         subi.l   #$a, d0
  0006D6  6700ff3c             beq.w    loc_0614
  0006DA  5380                 subq.l   #$1, d0
  0006DC  6700ff36             beq.w    loc_0614
  0006E0  60d4                 bra.b    loc_06B6

loc_06E2:
  0006E2  4efa0202             jmp      loc_08E6(pc)

loc_06E6:
  0006E6  206efff4             movea.l  -$c(a6), a0
  0006EA  2d680014fff0         move.l   $14(a0), -$10(a6)
  0006F0  206efff4             movea.l  -$c(a6), a0
  0006F4  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  0006FA  206efff4             movea.l  -$c(a6), a0
  0006FE  20280020             move.l   $20(a0), d0
  000702  4efa0190             jmp      loc_0894(pc)

loc_0706:
  000706  206efff4             movea.l  -$c(a6), a0
  00070A  226efff4             movea.l  -$c(a6), a1
  00070E  20290028             move.l   $28(a1), d0
  000712  e588                 lsl.l    #$2, d0
  000714  20680024             movea.l  $24(a0), a0
  000718  d1c0                 adda.l   d0, a0
  00071A  2d48ffec             move.l   a0, -$14(a6)

loc_071E:
  00071E  53aeffd8             subq.l   #$1, -$28(a6)
  000722  202effd8             move.l   -$28(a6), d0
  000726  5280                 addq.l   #$1, d0
  000728  4a80                 tst.l    d0
  00072A  6700004a             beq.w    loc_0776
  00072E  202efff0             move.l   -$10(a6), d0
  000732  222effe4             move.l   -$1c(a6), d1
  000736  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00073A  206effec             movea.l  -$14(a6), a0
  00073E  d090                 add.l    (a0), d0
  000740  206effe8             movea.l  -$18(a6), a0
  000744  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000748  206efff4             movea.l  -$c(a6), a0
  00074C  700a                 moveq    #$a, d0
  00074E  2228000c             move.l   $c(a0), d1
  000752  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000756  d3aeffe8             add.l    d1, -$18(a6)
  00075A  206efff4             movea.l  -$c(a6), a0
  00075E  2028001c             move.l   $1c(a0), d0
  000762  d1aeffe4             add.l    d0, -$1c(a6)
  000766  206efff4             movea.l  -$c(a6), a0
  00076A  2028002c             move.l   $2c(a0), d0
  00076E  e588                 lsl.l    #$2, d0
  000770  d1aeffec             add.l    d0, -$14(a6)
  000774  60a8                 bra.b    loc_071E

loc_0776:
  000776  4efa013e             jmp      loc_08B6(pc)

loc_077A:
  00077A  206efff4             movea.l  -$c(a6), a0
  00077E  226efff4             movea.l  -$c(a6), a1
  000782  700a                 moveq    #$a, d0
  000784  22290028             move.l   $28(a1), d1
  000788  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00078C  20680024             movea.l  $24(a0), a0
  000790  d1c1                 adda.l   d1, a0
  000792  2d48ffec             move.l   a0, -$14(a6)

loc_0796:
  000796  53aeffd8             subq.l   #$1, -$28(a6)
  00079A  202effd8             move.l   -$28(a6), d0
  00079E  5280                 addq.l   #$1, d0
  0007A0  4a80                 tst.l    d0
  0007A2  67000068             beq.w    loc_080C
  0007A6  202efff0             move.l   -$10(a6), d0
  0007AA  222effe4             move.l   -$1c(a6), d1
  0007AE  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0007B2  206effec             movea.l  -$14(a6), a0
  0007B6  2248                 movea.l  a0, a1
  0007B8  41eeffb0             lea.l    -$50(a6), a0
  0007BC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0007C0  4851                 pea.l    (a1)
  0007C2  2f08                 move.l   a0, -(a7)
  0007C4  4267                 clr.w    -(a7)
  0007C6  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0007C8  226effe8             movea.l  -$18(a6), a1
  0007CC  2290                 move.l   (a0), (a1)
  0007CE  236800040004         move.l   $4(a0), $4(a1)
  0007D4  336800080008         move.w   $8(a0), $8(a1)
  0007DA  206efff4             movea.l  -$c(a6), a0
  0007DE  700a                 moveq    #$a, d0
  0007E0  2228000c             move.l   $c(a0), d1
  0007E4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0007E8  d3aeffe8             add.l    d1, -$18(a6)
  0007EC  206efff4             movea.l  -$c(a6), a0
  0007F0  2028001c             move.l   $1c(a0), d0
  0007F4  d1aeffe4             add.l    d0, -$1c(a6)
  0007F8  206efff4             movea.l  -$c(a6), a0
  0007FC  700a                 moveq    #$a, d0
  0007FE  2228002c             move.l   $2c(a0), d1
  000802  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000806  d3aeffec             add.l    d1, -$14(a6)
  00080A  608a                 bra.b    loc_0796

loc_080C:
  00080C  4efa00a8             jmp      loc_08B6(pc)

loc_0810:
  000810  206efff4             movea.l  -$c(a6), a0
  000814  2d680024ffec         move.l   $24(a0), -$14(a6)
  00081A  206efff4             movea.l  -$c(a6), a0
  00081E  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0824:
  000824  53aeffd8             subq.l   #$1, -$28(a6)
  000828  202effd8             move.l   -$28(a6), d0
  00082C  5280                 addq.l   #$1, d0
  00082E  4a80                 tst.l    d0
  000830  67000054             beq.w    loc_0886
  000834  202effec             move.l   -$14(a6), d0
  000838  222effe0             move.l   -$20(a6), d1
  00083C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000840  2f00                 move.l   d0, -(a7)
  000842  202efff0             move.l   -$10(a6), d0
  000846  222effe4             move.l   -$1c(a6), d1
  00084A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00084E  221f                 move.l   (a7)+, d1
  000850  d081                 add.l    d1, d0
  000852  206effe8             movea.l  -$18(a6), a0
  000856  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00085A  206efff4             movea.l  -$c(a6), a0
  00085E  700a                 moveq    #$a, d0
  000860  2228000c             move.l   $c(a0), d1
  000864  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000868  d3aeffe8             add.l    d1, -$18(a6)
  00086C  206efff4             movea.l  -$c(a6), a0
  000870  2028001c             move.l   $1c(a0), d0
  000874  d1aeffe4             add.l    d0, -$1c(a6)
  000878  206efff4             movea.l  -$c(a6), a0
  00087C  2028002c             move.l   $2c(a0), d0
  000880  d1aeffe0             add.l    d0, -$20(a6)
  000884  609e                 bra.b    loc_0824

loc_0886:
  000886  4efa002e             jmp      loc_08B6(pc)

loc_088A:
  00088A  700c                 moveq    #$c, d0
  00088C  6000f8b0             bra.w    loc_013E
  000890  4efa0024             jmp      loc_08B6(pc)

loc_0894:
  000894  0680fffffffe         addi.l   #$fffffffe, d0
  00089A  6700fe6a             beq.w    loc_0706
  00089E  5380                 subq.l   #$1, d0
  0008A0  6700fed8             beq.w    loc_077A
  0008A4  04800000000a         subi.l   #$a, d0
  0008AA  6700ff64             beq.w    loc_0810
  0008AE  5380                 subq.l   #$1, d0
  0008B0  6700ff5e             beq.w    loc_0810
  0008B4  60d4                 bra.b    loc_088A

loc_08B6:
  0008B6  4efa002e             jmp      loc_08E6(pc)

loc_08BA:
  0008BA  700c                 moveq    #$c, d0
  0008BC  6000f880             bra.w    loc_013E
  0008C0  4efa0024             jmp      loc_08E6(pc)

loc_08C4:
  0008C4  0680fffffffe         addi.l   #$fffffffe, d0
  0008CA  6700fa18             beq.w    loc_02E4
  0008CE  5380                 subq.l   #$1, d0
  0008D0  6700fbda             beq.w    loc_04AC
  0008D4  04800000000a         subi.l   #$a, d0
  0008DA  6700fe0a             beq.w    loc_06E6
  0008DE  5380                 subq.l   #$1, d0
  0008E0  6700fe04             beq.w    loc_06E6
  0008E4  60d4                 bra.b    loc_08BA

loc_08E6:
  0008E6  4efa001e             jmp      loc_0906(pc)

loc_08EA:
  0008EA  700c                 moveq    #$c, d0
  0008EC  6000f850             bra.w    loc_013E
  0008F0  4efa0014             jmp      loc_0906(pc)

loc_08F4:
  0008F4  0680fffffffe         addi.l   #$fffffffe, d0
  0008FA  6700f722             beq.w    loc_001E
  0008FE  5380                 subq.l   #$1, d0
  000900  6700f9ba             beq.w    loc_02BC
  000904  60e4                 bra.b    loc_08EA

loc_0906:
  000906  4280                 clr.l    d0
  000908  6000f834             bra.w    loc_013E
