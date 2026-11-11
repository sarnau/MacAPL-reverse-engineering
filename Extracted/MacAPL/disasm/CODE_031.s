; CODE 31  (2298 bytes; first jump-table entry at A5+$09A8, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT305:
  000000  4e56ff98             link.w   a6, #$ff98
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000014  206efff4             movea.l  -$c(a6), a0
  000018  2010                 move.l   (a0), d0
  00001A  4efa08c6             jmp      loc_08E2(pc)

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
  00003E  4efa01ee             jmp      loc_022E(pc)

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
  000062  4efa007a             jmp      loc_00DE(pc)

loc_0066:
  000066  206efff4             movea.l  -$c(a6), a0
  00006A  2d680024ffec         move.l   $24(a0), -$14(a6)
  000070  206efff4             movea.l  -$c(a6), a0
  000074  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_007A:
  00007A  53aeffd8             subq.l   #$1, -$28(a6)
  00007E  202effd8             move.l   -$28(a6), d0
  000082  5280                 addq.l   #$1, d0
  000084  4a80                 tst.l    d0
  000086  67000048             beq.w    loc_00D0
  00008A  202effec             move.l   -$14(a6), d0
  00008E  222effe0             move.l   -$20(a6), d1
  000092  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000096  206efff0             movea.l  -$10(a6), a0
  00009A  2210                 move.l   (a0), d1
  00009C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0000A0  206effe8             movea.l  -$18(a6), a0
  0000A4  2081                 move.l   d1, (a0)
  0000A6  206efff4             movea.l  -$c(a6), a0
  0000AA  2028000c             move.l   $c(a0), d0
  0000AE  e588                 lsl.l    #$2, d0
  0000B0  d1aeffe8             add.l    d0, -$18(a6)
  0000B4  206efff4             movea.l  -$c(a6), a0
  0000B8  2028001c             move.l   $1c(a0), d0
  0000BC  e588                 lsl.l    #$2, d0
  0000BE  d1aefff0             add.l    d0, -$10(a6)
  0000C2  206efff4             movea.l  -$c(a6), a0
  0000C6  2028002c             move.l   $2c(a0), d0
  0000CA  d1aeffe0             add.l    d0, -$20(a6)
  0000CE  60aa                 bra.b    loc_007A

loc_00D0:
  0000D0  4efa001c             jmp      loc_00EE(pc)

loc_00D4:
  0000D4  700c                 moveq    #$c, d0

loc_00D6:
  0000D6  4e5e                 unlk     a6
  0000D8  4e75                 rts
  0000DA  4efa0012             jmp      loc_00EE(pc)

loc_00DE:
  0000DE  0680fffffff3         addi.l   #$fffffff3, d0
  0000E4  6780                 beq.b    loc_0066
  0000E6  5380                 subq.l   #$1, d0
  0000E8  6700ff7c             beq.w    loc_0066
  0000EC  60e6                 bra.b    loc_00D4

loc_00EE:
  0000EE  4efa015a             jmp      loc_024A(pc)

loc_00F2:
  0000F2  206efff4             movea.l  -$c(a6), a0
  0000F6  2d680014fff0         move.l   $14(a0), -$10(a6)
  0000FC  206efff4             movea.l  -$c(a6), a0
  000100  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000106  206efff4             movea.l  -$c(a6), a0
  00010A  20280020             move.l   $20(a0), d0
  00010E  4efa00f4             jmp      loc_0204(pc)

loc_0112:
  000112  206efff4             movea.l  -$c(a6), a0
  000116  226efff4             movea.l  -$c(a6), a1
  00011A  20290028             move.l   $28(a1), d0
  00011E  e588                 lsl.l    #$2, d0
  000120  20680024             movea.l  $24(a0), a0
  000124  d1c0                 adda.l   d0, a0
  000126  2d48ffec             move.l   a0, -$14(a6)

loc_012A:
  00012A  53aeffd8             subq.l   #$1, -$28(a6)
  00012E  202effd8             move.l   -$28(a6), d0
  000132  5280                 addq.l   #$1, d0
  000134  4a80                 tst.l    d0
  000136  6700004a             beq.w    loc_0182
  00013A  202efff0             move.l   -$10(a6), d0
  00013E  222effe4             move.l   -$1c(a6), d1
  000142  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000146  206effec             movea.l  -$14(a6), a0
  00014A  2210                 move.l   (a0), d1
  00014C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000150  2001                 move.l   d1, d0
  000152  206effe8             movea.l  -$18(a6), a0
  000156  2080                 move.l   d0, (a0)
  000158  206efff4             movea.l  -$c(a6), a0
  00015C  2028000c             move.l   $c(a0), d0
  000160  e588                 lsl.l    #$2, d0
  000162  d1aeffe8             add.l    d0, -$18(a6)
  000166  206efff4             movea.l  -$c(a6), a0
  00016A  2028001c             move.l   $1c(a0), d0
  00016E  d1aeffe4             add.l    d0, -$1c(a6)
  000172  206efff4             movea.l  -$c(a6), a0
  000176  2028002c             move.l   $2c(a0), d0
  00017A  e588                 lsl.l    #$2, d0
  00017C  d1aeffec             add.l    d0, -$14(a6)
  000180  60a8                 bra.b    loc_012A

loc_0182:
  000182  4efa009c             jmp      loc_0220(pc)

loc_0186:
  000186  206efff4             movea.l  -$c(a6), a0
  00018A  2d680024ffec         move.l   $24(a0), -$14(a6)
  000190  206efff4             movea.l  -$c(a6), a0
  000194  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_019A:
  00019A  53aeffd8             subq.l   #$1, -$28(a6)
  00019E  202effd8             move.l   -$28(a6), d0
  0001A2  5280                 addq.l   #$1, d0
  0001A4  4a80                 tst.l    d0
  0001A6  6700004e             beq.w    loc_01F6
  0001AA  202effec             move.l   -$14(a6), d0
  0001AE  222effe0             move.l   -$20(a6), d1
  0001B2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0001B6  2f00                 move.l   d0, -(a7)
  0001B8  202efff0             move.l   -$10(a6), d0
  0001BC  222effe4             move.l   -$1c(a6), d1
  0001C0  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0001C4  221f                 move.l   (a7)+, d1
  0001C6  d081                 add.l    d1, d0
  0001C8  206effe8             movea.l  -$18(a6), a0
  0001CC  2080                 move.l   d0, (a0)
  0001CE  206efff4             movea.l  -$c(a6), a0
  0001D2  2028000c             move.l   $c(a0), d0
  0001D6  e588                 lsl.l    #$2, d0
  0001D8  d1aeffe8             add.l    d0, -$18(a6)
  0001DC  206efff4             movea.l  -$c(a6), a0
  0001E0  2028001c             move.l   $1c(a0), d0
  0001E4  d1aeffe4             add.l    d0, -$1c(a6)
  0001E8  206efff4             movea.l  -$c(a6), a0
  0001EC  2028002c             move.l   $2c(a0), d0
  0001F0  d1aeffe0             add.l    d0, -$20(a6)
  0001F4  60a4                 bra.b    loc_019A

loc_01F6:
  0001F6  4efa0028             jmp      loc_0220(pc)

loc_01FA:
  0001FA  700c                 moveq    #$c, d0
  0001FC  6000fed8             bra.w    loc_00D6
  000200  4efa001e             jmp      loc_0220(pc)

loc_0204:
  000204  0680fffffffe         addi.l   #$fffffffe, d0
  00020A  6700ff06             beq.w    loc_0112
  00020E  04800000000b         subi.l   #$b, d0
  000214  6700ff70             beq.w    loc_0186
  000218  5380                 subq.l   #$1, d0
  00021A  6700ff6a             beq.w    loc_0186
  00021E  60da                 bra.b    loc_01FA

loc_0220:
  000220  4efa0028             jmp      loc_024A(pc)

loc_0224:
  000224  700c                 moveq    #$c, d0
  000226  6000feae             bra.w    loc_00D6
  00022A  4efa001e             jmp      loc_024A(pc)

loc_022E:
  00022E  0680fffffffe         addi.l   #$fffffffe, d0
  000234  6700fe0c             beq.w    loc_0042
  000238  04800000000b         subi.l   #$b, d0
  00023E  6700feb2             beq.w    loc_00F2
  000242  5380                 subq.l   #$1, d0
  000244  6700feac             beq.w    loc_00F2
  000248  60da                 bra.b    loc_0224

loc_024A:
  00024A  4efa06a8             jmp      loc_08F4(pc)

loc_024E:
  00024E  206efff4             movea.l  -$c(a6), a0
  000252  226efff4             movea.l  -$c(a6), a1
  000256  700a                 moveq    #$a, d0
  000258  22290008             move.l   $8(a1), d1
  00025C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000260  20680004             movea.l  $4(a0), a0
  000264  d1c1                 adda.l   d1, a0
  000266  2d48ffe8             move.l   a0, -$18(a6)
  00026A  206efff4             movea.l  -$c(a6), a0
  00026E  20280010             move.l   $10(a0), d0
  000272  4efa063e             jmp      loc_08B2(pc)

loc_0276:
  000276  206efff4             movea.l  -$c(a6), a0
  00027A  226efff4             movea.l  -$c(a6), a1
  00027E  20290018             move.l   $18(a1), d0
  000282  e588                 lsl.l    #$2, d0
  000284  20680014             movea.l  $14(a0), a0
  000288  d1c0                 adda.l   d0, a0
  00028A  2d48fff0             move.l   a0, -$10(a6)
  00028E  206efff4             movea.l  -$c(a6), a0
  000292  20280020             move.l   $20(a0), d0
  000296  4efa0160             jmp      loc_03F8(pc)

loc_029A:
  00029A  206efff4             movea.l  -$c(a6), a0
  00029E  226efff4             movea.l  -$c(a6), a1
  0002A2  20290028             move.l   $28(a1), d0
  0002A6  e588                 lsl.l    #$2, d0
  0002A8  20680024             movea.l  $24(a0), a0
  0002AC  d1c0                 adda.l   d0, a0
  0002AE  2d48ffec             move.l   a0, -$14(a6)

loc_02B2:
  0002B2  53aeffd8             subq.l   #$1, -$28(a6)
  0002B6  202effd8             move.l   -$28(a6), d0
  0002BA  5280                 addq.l   #$1, d0
  0002BC  4a80                 tst.l    d0
  0002BE  67000084             beq.w    loc_0344
  0002C2  206effec             movea.l  -$14(a6), a0
  0002C6  2010                 move.l   (a0), d0
  0002C8  41eeffca             lea.l    -$36(a6), a0
  0002CC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0002D0  206efff0             movea.l  -$10(a6), a0
  0002D4  2010                 move.l   (a0), d0
  0002D6  41eeffc0             lea.l    -$40(a6), a0
  0002DA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0002DE  2d6effc0ff98         move.l   -$40(a6), -$68(a6)
  0002E4  2d6effc4ff9c         move.l   -$3c(a6), -$64(a6)
  0002EA  3d6effc8ffa0         move.w   -$38(a6), -$60(a6)
  0002F0  486effca             pea.l    -$36(a6)
  0002F4  486eff98             pea.l    -$68(a6)
  0002F8  3f3c0004             move.w   #$4, -(a7)
  0002FC  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0002FE  206effe8             movea.l  -$18(a6), a0
  000302  20aeff98             move.l   -$68(a6), (a0)
  000306  216eff9c0004         move.l   -$64(a6), $4(a0)
  00030C  316effa00008         move.w   -$60(a6), $8(a0)
  000312  206efff4             movea.l  -$c(a6), a0
  000316  700a                 moveq    #$a, d0
  000318  2228000c             move.l   $c(a0), d1
  00031C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000320  d3aeffe8             add.l    d1, -$18(a6)
  000324  206efff4             movea.l  -$c(a6), a0
  000328  2028001c             move.l   $1c(a0), d0
  00032C  e588                 lsl.l    #$2, d0
  00032E  d1aefff0             add.l    d0, -$10(a6)
  000332  206efff4             movea.l  -$c(a6), a0
  000336  2028002c             move.l   $2c(a0), d0
  00033A  e588                 lsl.l    #$2, d0
  00033C  d1aeffec             add.l    d0, -$14(a6)
  000340  6000ff70             bra.w    loc_02B2

loc_0344:
  000344  4efa00c4             jmp      loc_040A(pc)

loc_0348:
  000348  206efff4             movea.l  -$c(a6), a0
  00034C  226efff4             movea.l  -$c(a6), a1
  000350  700a                 moveq    #$a, d0
  000352  22290028             move.l   $28(a1), d1
  000356  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00035A  20680024             movea.l  $24(a0), a0
  00035E  d1c1                 adda.l   d1, a0
  000360  2d48ffec             move.l   a0, -$14(a6)

loc_0364:
  000364  53aeffd8             subq.l   #$1, -$28(a6)
  000368  202effd8             move.l   -$28(a6), d0
  00036C  5280                 addq.l   #$1, d0
  00036E  4a80                 tst.l    d0
  000370  67000078             beq.w    loc_03EA
  000374  206effec             movea.l  -$14(a6), a0
  000378  2d50ffca             move.l   (a0), -$36(a6)
  00037C  2d680004ffce         move.l   $4(a0), -$32(a6)
  000382  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  000388  206efff0             movea.l  -$10(a6), a0
  00038C  2010                 move.l   (a0), d0
  00038E  41eeff98             lea.l    -$68(a6), a0
  000392  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000396  486effca             pea.l    -$36(a6)
  00039A  2f08                 move.l   a0, -(a7)
  00039C  3f3c0004             move.w   #$4, -(a7)
  0003A0  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0003A2  226effe8             movea.l  -$18(a6), a1
  0003A6  2290                 move.l   (a0), (a1)
  0003A8  236800040004         move.l   $4(a0), $4(a1)
  0003AE  336800080008         move.w   $8(a0), $8(a1)
  0003B4  206efff4             movea.l  -$c(a6), a0
  0003B8  700a                 moveq    #$a, d0
  0003BA  2228000c             move.l   $c(a0), d1
  0003BE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003C2  d3aeffe8             add.l    d1, -$18(a6)
  0003C6  206efff4             movea.l  -$c(a6), a0
  0003CA  2028001c             move.l   $1c(a0), d0
  0003CE  e588                 lsl.l    #$2, d0
  0003D0  d1aefff0             add.l    d0, -$10(a6)
  0003D4  206efff4             movea.l  -$c(a6), a0
  0003D8  700a                 moveq    #$a, d0
  0003DA  2228002c             move.l   $2c(a0), d1
  0003DE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003E2  d3aeffec             add.l    d1, -$14(a6)
  0003E6  6000ff7c             bra.w    loc_0364

loc_03EA:
  0003EA  4efa001e             jmp      loc_040A(pc)

loc_03EE:
  0003EE  700c                 moveq    #$c, d0
  0003F0  6000fce4             bra.w    loc_00D6
  0003F4  4efa0014             jmp      loc_040A(pc)

loc_03F8:
  0003F8  0680fffffffe         addi.l   #$fffffffe, d0
  0003FE  6700fe9a             beq.w    loc_029A
  000402  5380                 subq.l   #$1, d0
  000404  6700ff42             beq.w    loc_0348
  000408  60e4                 bra.b    loc_03EE

loc_040A:
  00040A  4efa04c8             jmp      loc_08D4(pc)

loc_040E:
  00040E  206efff4             movea.l  -$c(a6), a0
  000412  226efff4             movea.l  -$c(a6), a1
  000416  700a                 moveq    #$a, d0
  000418  22290018             move.l   $18(a1), d1
  00041C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000420  20680014             movea.l  $14(a0), a0
  000424  d1c1                 adda.l   d1, a0
  000426  2d48fff0             move.l   a0, -$10(a6)
  00042A  206efff4             movea.l  -$c(a6), a0
  00042E  20280020             move.l   $20(a0), d0
  000432  4efa021a             jmp      loc_064E(pc)

loc_0436:
  000436  206efff4             movea.l  -$c(a6), a0
  00043A  226efff4             movea.l  -$c(a6), a1
  00043E  20290028             move.l   $28(a1), d0
  000442  e588                 lsl.l    #$2, d0
  000444  20680024             movea.l  $24(a0), a0
  000448  d1c0                 adda.l   d0, a0
  00044A  2d48ffec             move.l   a0, -$14(a6)

loc_044E:
  00044E  53aeffd8             subq.l   #$1, -$28(a6)
  000452  202effd8             move.l   -$28(a6), d0
  000456  5280                 addq.l   #$1, d0
  000458  4a80                 tst.l    d0
  00045A  6700008c             beq.w    loc_04E8
  00045E  206efff0             movea.l  -$10(a6), a0
  000462  2d50ffca             move.l   (a0), -$36(a6)
  000466  2d680004ffce         move.l   $4(a0), -$32(a6)
  00046C  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  000472  206effec             movea.l  -$14(a6), a0
  000476  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  00047C  2d6effceff9c         move.l   -$32(a6), -$64(a6)
  000482  3d6effd2ffa0         move.w   -$2e(a6), -$60(a6)
  000488  2010                 move.l   (a0), d0
  00048A  41eeffa2             lea.l    -$5e(a6), a0
  00048E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000492  2f08                 move.l   a0, -(a7)
  000494  486eff98             pea.l    -$68(a6)
  000498  3f3c0004             move.w   #$4, -(a7)
  00049C  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  00049E  206effe8             movea.l  -$18(a6), a0
  0004A2  20aeff98             move.l   -$68(a6), (a0)
  0004A6  216eff9c0004         move.l   -$64(a6), $4(a0)
  0004AC  316effa00008         move.w   -$60(a6), $8(a0)
  0004B2  206efff4             movea.l  -$c(a6), a0
  0004B6  700a                 moveq    #$a, d0
  0004B8  2228000c             move.l   $c(a0), d1
  0004BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004C0  d3aeffe8             add.l    d1, -$18(a6)
  0004C4  206efff4             movea.l  -$c(a6), a0
  0004C8  700a                 moveq    #$a, d0
  0004CA  2228001c             move.l   $1c(a0), d1
  0004CE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004D2  d3aefff0             add.l    d1, -$10(a6)
  0004D6  206efff4             movea.l  -$c(a6), a0
  0004DA  2028002c             move.l   $2c(a0), d0
  0004DE  e588                 lsl.l    #$2, d0
  0004E0  d1aeffec             add.l    d0, -$14(a6)
  0004E4  6000ff68             bra.w    loc_044E

loc_04E8:
  0004E8  4efa0186             jmp      loc_0670(pc)

loc_04EC:
  0004EC  206efff4             movea.l  -$c(a6), a0
  0004F0  226efff4             movea.l  -$c(a6), a1
  0004F4  700a                 moveq    #$a, d0
  0004F6  22290028             move.l   $28(a1), d1
  0004FA  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004FE  20680024             movea.l  $24(a0), a0
  000502  d1c1                 adda.l   d1, a0
  000504  2d48ffec             move.l   a0, -$14(a6)

loc_0508:
  000508  53aeffd8             subq.l   #$1, -$28(a6)
  00050C  202effd8             move.l   -$28(a6), d0
  000510  5280                 addq.l   #$1, d0
  000512  4a80                 tst.l    d0
  000514  67000086             beq.w    loc_059C
  000518  206effec             movea.l  -$14(a6), a0
  00051C  2d50ffca             move.l   (a0), -$36(a6)
  000520  2d680004ffce         move.l   $4(a0), -$32(a6)
  000526  3d680008ffd2         move.w   $8(a0), -$2e(a6)
  00052C  206efff0             movea.l  -$10(a6), a0
  000530  2d50ff98             move.l   (a0), -$68(a6)
  000534  2d680004ff9c         move.l   $4(a0), -$64(a6)
  00053A  3d680008ffa0         move.w   $8(a0), -$60(a6)
  000540  486effca             pea.l    -$36(a6)
  000544  486eff98             pea.l    -$68(a6)
  000548  3f3c0004             move.w   #$4, -(a7)
  00054C  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  00054E  206effe8             movea.l  -$18(a6), a0
  000552  20aeff98             move.l   -$68(a6), (a0)
  000556  216eff9c0004         move.l   -$64(a6), $4(a0)
  00055C  316effa00008         move.w   -$60(a6), $8(a0)
  000562  206efff4             movea.l  -$c(a6), a0
  000566  700a                 moveq    #$a, d0
  000568  2228000c             move.l   $c(a0), d1
  00056C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000570  d3aeffe8             add.l    d1, -$18(a6)
  000574  206efff4             movea.l  -$c(a6), a0
  000578  700a                 moveq    #$a, d0
  00057A  2228001c             move.l   $1c(a0), d1
  00057E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000582  d3aefff0             add.l    d1, -$10(a6)
  000586  206efff4             movea.l  -$c(a6), a0
  00058A  700a                 moveq    #$a, d0
  00058C  2228002c             move.l   $2c(a0), d1
  000590  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000594  d3aeffec             add.l    d1, -$14(a6)
  000598  6000ff6e             bra.w    loc_0508

loc_059C:
  00059C  4efa00d2             jmp      loc_0670(pc)

loc_05A0:
  0005A0  206efff4             movea.l  -$c(a6), a0
  0005A4  2d680024ffec         move.l   $24(a0), -$14(a6)
  0005AA  206efff4             movea.l  -$c(a6), a0
  0005AE  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_05B4:
  0005B4  53aeffd8             subq.l   #$1, -$28(a6)
  0005B8  202effd8             move.l   -$28(a6), d0
  0005BC  5280                 addq.l   #$1, d0
  0005BE  4a80                 tst.l    d0
  0005C0  6700007e             beq.w    loc_0640
  0005C4  202effec             move.l   -$14(a6), d0
  0005C8  222effe0             move.l   -$20(a6), d1
  0005CC  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0005D0  206efff0             movea.l  -$10(a6), a0
  0005D4  2d50ff98             move.l   (a0), -$68(a6)
  0005D8  2d680004ff9c         move.l   $4(a0), -$64(a6)
  0005DE  3d680008ffa0         move.w   $8(a0), -$60(a6)
  0005E4  41eeffa2             lea.l    -$5e(a6), a0
  0005E8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005EC  2f08                 move.l   a0, -(a7)
  0005EE  486eff98             pea.l    -$68(a6)
  0005F2  3f3c0004             move.w   #$4, -(a7)
  0005F6  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0005F8  206effe8             movea.l  -$18(a6), a0
  0005FC  20aeff98             move.l   -$68(a6), (a0)
  000600  216eff9c0004         move.l   -$64(a6), $4(a0)
  000606  316effa00008         move.w   -$60(a6), $8(a0)
  00060C  206efff4             movea.l  -$c(a6), a0
  000610  700a                 moveq    #$a, d0
  000612  2228000c             move.l   $c(a0), d1
  000616  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00061A  d3aeffe8             add.l    d1, -$18(a6)
  00061E  206efff4             movea.l  -$c(a6), a0
  000622  700a                 moveq    #$a, d0
  000624  2228001c             move.l   $1c(a0), d1
  000628  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00062C  d3aefff0             add.l    d1, -$10(a6)
  000630  206efff4             movea.l  -$c(a6), a0
  000634  2028002c             move.l   $2c(a0), d0
  000638  d1aeffe0             add.l    d0, -$20(a6)
  00063C  6000ff76             bra.w    loc_05B4

loc_0640:
  000640  4efa002e             jmp      loc_0670(pc)

loc_0644:
  000644  700c                 moveq    #$c, d0
  000646  6000fa8e             bra.w    loc_00D6
  00064A  4efa0024             jmp      loc_0670(pc)

loc_064E:
  00064E  0680fffffffe         addi.l   #$fffffffe, d0
  000654  6700fde0             beq.w    loc_0436
  000658  5380                 subq.l   #$1, d0
  00065A  6700fe90             beq.w    loc_04EC
  00065E  04800000000a         subi.l   #$a, d0
  000664  6700ff3a             beq.w    loc_05A0
  000668  5380                 subq.l   #$1, d0
  00066A  6700ff34             beq.w    loc_05A0
  00066E  60d4                 bra.b    loc_0644

loc_0670:
  000670  4efa0262             jmp      loc_08D4(pc)

loc_0674:
  000674  206efff4             movea.l  -$c(a6), a0
  000678  2d680014fff0         move.l   $14(a0), -$10(a6)
  00067E  206efff4             movea.l  -$c(a6), a0
  000682  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  000688  206efff4             movea.l  -$c(a6), a0
  00068C  20280020             move.l   $20(a0), d0
  000690  4efa01f6             jmp      loc_0888(pc)

loc_0694:
  000694  206efff4             movea.l  -$c(a6), a0
  000698  226efff4             movea.l  -$c(a6), a1
  00069C  700a                 moveq    #$a, d0
  00069E  22290028             move.l   $28(a1), d1
  0006A2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006A6  20680024             movea.l  $24(a0), a0
  0006AA  d1c1                 adda.l   d1, a0
  0006AC  2d48ffec             move.l   a0, -$14(a6)

loc_06B0:
  0006B0  53aeffd8             subq.l   #$1, -$28(a6)
  0006B4  202effd8             move.l   -$28(a6), d0
  0006B8  5280                 addq.l   #$1, d0
  0006BA  4a80                 tst.l    d0
  0006BC  6700006a             beq.w    loc_0728
  0006C0  202efff0             move.l   -$10(a6), d0
  0006C4  222effe4             move.l   -$1c(a6), d1
  0006C8  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0006CC  206effec             movea.l  -$14(a6), a0
  0006D0  2248                 movea.l  a0, a1
  0006D2  41eeff98             lea.l    -$68(a6), a0
  0006D6  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0006DA  4851                 pea.l    (a1)
  0006DC  2f08                 move.l   a0, -(a7)
  0006DE  3f3c0004             move.w   #$4, -(a7)
  0006E2  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0006E4  226effe8             movea.l  -$18(a6), a1
  0006E8  2290                 move.l   (a0), (a1)
  0006EA  236800040004         move.l   $4(a0), $4(a1)
  0006F0  336800080008         move.w   $8(a0), $8(a1)
  0006F6  206efff4             movea.l  -$c(a6), a0
  0006FA  700a                 moveq    #$a, d0
  0006FC  2228000c             move.l   $c(a0), d1
  000700  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000704  d3aeffe8             add.l    d1, -$18(a6)
  000708  206efff4             movea.l  -$c(a6), a0
  00070C  2028001c             move.l   $1c(a0), d0
  000710  d1aeffe4             add.l    d0, -$1c(a6)
  000714  206efff4             movea.l  -$c(a6), a0
  000718  700a                 moveq    #$a, d0
  00071A  2228002c             move.l   $2c(a0), d1
  00071E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000722  d3aeffec             add.l    d1, -$14(a6)
  000726  6088                 bra.b    loc_06B0

loc_0728:
  000728  4efa017a             jmp      loc_08A4(pc)

loc_072C:
  00072C  206efff4             movea.l  -$c(a6), a0
  000730  2d680024ffec         move.l   $24(a0), -$14(a6)
  000736  206efff4             movea.l  -$c(a6), a0
  00073A  2d680028ffe0         move.l   $28(a0), -$20(a6)
  000740  206efff0             movea.l  -$10(a6), a0
  000744  226efff0             movea.l  -$10(a6), a1
  000748  3028000a             move.w   $a(a0), d0
  00074C  c1e9000c             muls.w   $c(a1), d0
  000750  b0aeffd8             cmp.l    -$28(a6), d0
  000754  660000ba             bne.w    loc_0810
  000758  2e2effe4             move.l   -$1c(a6), d7
  00075C  6604                 bne.b    loc_0762
  00075E  2e2effe0             move.l   -$20(a6), d7

loc_0762:
  000762  6604                 bne.b    loc_0768
  000764  2e2effdc             move.l   -$24(a6), d7

loc_0768:
  000768  660c                 bne.b    loc_0776
  00076A  206efff4             movea.l  -$c(a6), a0
  00076E  0ca800000001001c     cmpi.l   #$1, $1c(a0)

loc_0776:
  000776  660c                 bne.b    loc_0784
  000778  206efff4             movea.l  -$c(a6), a0
  00077C  0ca800000001002c     cmpi.l   #$1, $2c(a0)

loc_0784:
  000784  660c                 bne.b    loc_0792
  000786  206efff4             movea.l  -$c(a6), a0
  00078A  0ca800000001000c     cmpi.l   #$1, $c(a0)

loc_0792:
  000792  6600007c             bne.w    loc_0810
  000796  206efff0             movea.l  -$10(a6), a0
  00079A  30280004             move.w   $4(a0), d0
  00079E  48c0                 ext.l    d0
  0007A0  2d40ffd4             move.l   d0, -$2c(a6)
  0007A4  202effd4             move.l   -$2c(a6), d0
  0007A8  e280                 asr.l    #$1, d0
  0007AA  2d40ffd4             move.l   d0, -$2c(a6)
  0007AE  206efff0             movea.l  -$10(a6), a0
  0007B2  3028000a             move.w   $a(a0), d0
  0007B6  48c0                 ext.l    d0
  0007B8  222effd4             move.l   -$2c(a6), d1
  0007BC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0007C0  2d41ffd4             move.l   d1, -$2c(a6)
  0007C4  06ae0000000efff0     addi.l   #$e, -$10(a6)
  0007CC  06ae0000000effec     addi.l   #$e, -$14(a6)
  0007D4  06ae0000000effe8     addi.l   #$e, -$18(a6)

loc_07DC:
  0007DC  53aeffd4             subq.l   #$1, -$2c(a6)
  0007E0  202effd4             move.l   -$2c(a6), d0
  0007E4  5280                 addq.l   #$1, d0
  0007E6  4a80                 tst.l    d0
  0007E8  67000022             beq.w    loc_080C
  0007EC  206efff0             movea.l  -$10(a6), a0
  0007F0  226effec             movea.l  -$14(a6), a1
  0007F4  3010                 move.w   (a0), d0
  0007F6  c051                 and.w    (a1), d0
  0007F8  206effe8             movea.l  -$18(a6), a0
  0007FC  3080                 move.w   d0, (a0)
  0007FE  54aefff0             addq.l   #$2, -$10(a6)
  000802  54aeffec             addq.l   #$2, -$14(a6)
  000806  54aeffe8             addq.l   #$2, -$18(a6)
  00080A  60d0                 bra.b    loc_07DC

loc_080C:
  00080C  4efa0096             jmp      loc_08A4(pc)

loc_0810:
  000810  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28

loc_0814:
  000814  53aeffd8             subq.l   #$1, -$28(a6)
  000818  202effd8             move.l   -$28(a6), d0
  00081C  5280                 addq.l   #$1, d0
  00081E  4a80                 tst.l    d0
  000820  67000058             beq.w    loc_087A
  000824  202effec             move.l   -$14(a6), d0
  000828  222effe0             move.l   -$20(a6), d1
  00082C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000830  2f00                 move.l   d0, -(a7)
  000832  202efff0             move.l   -$10(a6), d0
  000836  222effe4             move.l   -$1c(a6), d1
  00083A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00083E  221f                 move.l   (a7)+, d1
  000840  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000844  2001                 move.l   d1, d0
  000846  206effe8             movea.l  -$18(a6), a0
  00084A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00084E  206efff4             movea.l  -$c(a6), a0
  000852  700a                 moveq    #$a, d0
  000854  2228000c             move.l   $c(a0), d1
  000858  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00085C  d3aeffe8             add.l    d1, -$18(a6)
  000860  206efff4             movea.l  -$c(a6), a0
  000864  2028001c             move.l   $1c(a0), d0
  000868  d1aeffe4             add.l    d0, -$1c(a6)
  00086C  206efff4             movea.l  -$c(a6), a0
  000870  2028002c             move.l   $2c(a0), d0
  000874  d1aeffe0             add.l    d0, -$20(a6)
  000878  609a                 bra.b    loc_0814

loc_087A:
  00087A  4efa0028             jmp      loc_08A4(pc)

loc_087E:
  00087E  700c                 moveq    #$c, d0
  000880  6000f854             bra.w    loc_00D6
  000884  4efa001e             jmp      loc_08A4(pc)

loc_0888:
  000888  0680fffffffd         addi.l   #$fffffffd, d0
  00088E  6700fe04             beq.w    loc_0694
  000892  04800000000a         subi.l   #$a, d0
  000898  6700fe92             beq.w    loc_072C
  00089C  5380                 subq.l   #$1, d0
  00089E  6700fe8c             beq.w    loc_072C
  0008A2  60da                 bra.b    loc_087E

loc_08A4:
  0008A4  4efa002e             jmp      loc_08D4(pc)

loc_08A8:
  0008A8  700c                 moveq    #$c, d0
  0008AA  6000f82a             bra.w    loc_00D6
  0008AE  4efa0024             jmp      loc_08D4(pc)

loc_08B2:
  0008B2  0680fffffffe         addi.l   #$fffffffe, d0
  0008B8  6700f9bc             beq.w    loc_0276
  0008BC  5380                 subq.l   #$1, d0
  0008BE  6700fb4e             beq.w    loc_040E
  0008C2  04800000000a         subi.l   #$a, d0
  0008C8  6700fdaa             beq.w    loc_0674
  0008CC  5380                 subq.l   #$1, d0
  0008CE  6700fda4             beq.w    loc_0674
  0008D2  60d4                 bra.b    loc_08A8

loc_08D4:
  0008D4  4efa001e             jmp      loc_08F4(pc)

loc_08D8:
  0008D8  700c                 moveq    #$c, d0
  0008DA  6000f7fa             bra.w    loc_00D6
  0008DE  4efa0014             jmp      loc_08F4(pc)

loc_08E2:
  0008E2  0680fffffffe         addi.l   #$fffffffe, d0
  0008E8  6700f734             beq.w    loc_001E
  0008EC  5380                 subq.l   #$1, d0
  0008EE  6700f95e             beq.w    loc_024E
  0008F2  60e4                 bra.b    loc_08D8

loc_08F4:
  0008F4  4280                 clr.l    d0
  0008F6  6000f7de             bra.w    loc_00D6
