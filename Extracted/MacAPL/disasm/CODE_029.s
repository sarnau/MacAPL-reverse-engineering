; CODE 29  (5096 bytes; first jump-table entry at A5+$0998, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT303:
  000000  4e56ff9e             link.w   a6, #$ff9e
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d680030ffd8         move.l   $30(a0), -$28(a6)
  000014  206efff4             movea.l  -$c(a6), a0
  000018  2010                 move.l   (a0), d0
  00001A  4efa07d2             jmp      loc_07EE(pc)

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
  000042  4efa077a             jmp      loc_07BE(pc)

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
  000066  4efa0224             jmp      loc_028C(pc)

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
  00008E  67000084             beq.w    loc_0114
  000092  206efff0             movea.l  -$10(a6), a0
  000096  2d50ffd4             move.l   (a0), -$2c(a6)
  00009A  206effec             movea.l  -$14(a6), a0
  00009E  2010                 move.l   (a0), d0
  0000A0  41eeffc6             lea.l    -$3a(a6), a0
  0000A4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0000A8  defcfff6             adda.w   #$fff6, a7
  0000AC  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  0000B2  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  0000B8  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  0000BE  2f2effd4             move.l   -$2c(a6), -(a7)
  0000C2  2f2effe8             move.l   -$18(a6), -(a7)
  0000C6  4eba0738             jsr      sub_0800(pc)
  0000CA  defc0012             adda.w   #$12, a7
  0000CE  2d40ffd0             move.l   d0, -$30(a6)
  0000D2  2e2effd0             move.l   -$30(a6), d7
  0000D6  6700000a             beq.w    loc_00E2
  0000DA  202effd0             move.l   -$30(a6), d0

loc_00DE:
  0000DE  4e5e                 unlk     a6
  0000E0  4e75                 rts

loc_00E2:
  0000E2  206efff4             movea.l  -$c(a6), a0
  0000E6  700a                 moveq    #$a, d0
  0000E8  2228000c             move.l   $c(a0), d1
  0000EC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0000F0  d3aeffe8             add.l    d1, -$18(a6)
  0000F4  206efff4             movea.l  -$c(a6), a0
  0000F8  2028001c             move.l   $1c(a0), d0
  0000FC  e588                 lsl.l    #$2, d0
  0000FE  d1aefff0             add.l    d0, -$10(a6)
  000102  206efff4             movea.l  -$c(a6), a0
  000106  2028002c             move.l   $2c(a0), d0
  00010A  e588                 lsl.l    #$2, d0
  00010C  d1aeffec             add.l    d0, -$14(a6)
  000110  6000ff70             bra.w    loc_0082

loc_0114:
  000114  4efa0198             jmp      loc_02AE(pc)

loc_0118:
  000118  206efff4             movea.l  -$c(a6), a0
  00011C  226efff4             movea.l  -$c(a6), a1
  000120  700a                 moveq    #$a, d0
  000122  22290028             move.l   $28(a1), d1
  000126  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00012A  20680024             movea.l  $24(a0), a0
  00012E  d1c1                 adda.l   d1, a0
  000130  2d48ffec             move.l   a0, -$14(a6)

loc_0134:
  000134  53aeffd8             subq.l   #$1, -$28(a6)
  000138  202effd8             move.l   -$28(a6), d0
  00013C  5280                 addq.l   #$1, d0
  00013E  4a80                 tst.l    d0
  000140  6700008e             beq.w    loc_01D0
  000144  206efff0             movea.l  -$10(a6), a0
  000148  2d50ffd4             move.l   (a0), -$2c(a6)
  00014C  206effec             movea.l  -$14(a6), a0
  000150  2d50ffc6             move.l   (a0), -$3a(a6)
  000154  2d680004ffca         move.l   $4(a0), -$36(a6)
  00015A  3d680008ffce         move.w   $8(a0), -$32(a6)
  000160  defcfff6             adda.w   #$fff6, a7
  000164  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  00016A  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  000170  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  000176  2f2effd4             move.l   -$2c(a6), -(a7)
  00017A  2f2effe8             move.l   -$18(a6), -(a7)
  00017E  4eba0680             jsr      sub_0800(pc)
  000182  defc0012             adda.w   #$12, a7
  000186  2d40ffd0             move.l   d0, -$30(a6)
  00018A  2e2effd0             move.l   -$30(a6), d7
  00018E  6700000a             beq.w    loc_019A
  000192  202effd0             move.l   -$30(a6), d0
  000196  6000ff46             bra.w    loc_00DE

loc_019A:
  00019A  206efff4             movea.l  -$c(a6), a0
  00019E  700a                 moveq    #$a, d0
  0001A0  2228000c             move.l   $c(a0), d1
  0001A4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001A8  d3aeffe8             add.l    d1, -$18(a6)
  0001AC  206efff4             movea.l  -$c(a6), a0
  0001B0  2028001c             move.l   $1c(a0), d0
  0001B4  e588                 lsl.l    #$2, d0
  0001B6  d1aefff0             add.l    d0, -$10(a6)
  0001BA  206efff4             movea.l  -$c(a6), a0
  0001BE  700a                 moveq    #$a, d0
  0001C0  2228002c             move.l   $2c(a0), d1
  0001C4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0001C8  d3aeffec             add.l    d1, -$14(a6)
  0001CC  6000ff66             bra.w    loc_0134

loc_01D0:
  0001D0  4efa00dc             jmp      loc_02AE(pc)

loc_01D4:
  0001D4  206efff4             movea.l  -$c(a6), a0
  0001D8  2d680024ffec         move.l   $24(a0), -$14(a6)
  0001DE  206efff4             movea.l  -$c(a6), a0
  0001E2  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_01E8:
  0001E8  53aeffd8             subq.l   #$1, -$28(a6)
  0001EC  202effd8             move.l   -$28(a6), d0
  0001F0  5280                 addq.l   #$1, d0
  0001F2  4a80                 tst.l    d0
  0001F4  67000088             beq.w    loc_027E
  0001F8  206efff0             movea.l  -$10(a6), a0
  0001FC  2d50ffd4             move.l   (a0), -$2c(a6)
  000200  202effec             move.l   -$14(a6), d0
  000204  222effe0             move.l   -$20(a6), d1
  000208  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00020C  41eeffc6             lea.l    -$3a(a6), a0
  000210  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000214  defcfff6             adda.w   #$fff6, a7
  000218  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  00021E  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  000224  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  00022A  2f2effd4             move.l   -$2c(a6), -(a7)
  00022E  2f2effe8             move.l   -$18(a6), -(a7)
  000232  4eba05cc             jsr      sub_0800(pc)
  000236  defc0012             adda.w   #$12, a7
  00023A  2d40ffd0             move.l   d0, -$30(a6)
  00023E  2e2effd0             move.l   -$30(a6), d7
  000242  6700000a             beq.w    loc_024E
  000246  202effd0             move.l   -$30(a6), d0
  00024A  6000fe92             bra.w    loc_00DE

loc_024E:
  00024E  206efff4             movea.l  -$c(a6), a0
  000252  700a                 moveq    #$a, d0
  000254  2228000c             move.l   $c(a0), d1
  000258  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00025C  d3aeffe8             add.l    d1, -$18(a6)
  000260  206efff4             movea.l  -$c(a6), a0
  000264  2028001c             move.l   $1c(a0), d0
  000268  e588                 lsl.l    #$2, d0
  00026A  d1aefff0             add.l    d0, -$10(a6)
  00026E  206efff4             movea.l  -$c(a6), a0
  000272  2028002c             move.l   $2c(a0), d0
  000276  d1aeffe0             add.l    d0, -$20(a6)
  00027A  6000ff6c             bra.w    loc_01E8

loc_027E:
  00027E  4efa002e             jmp      loc_02AE(pc)

loc_0282:
  000282  700c                 moveq    #$c, d0
  000284  6000fe58             bra.w    loc_00DE
  000288  4efa0024             jmp      loc_02AE(pc)

loc_028C:
  00028C  0680fffffffe         addi.l   #$fffffffe, d0
  000292  6700fdd6             beq.w    loc_006A
  000296  5380                 subq.l   #$1, d0
  000298  6700fe7e             beq.w    loc_0118
  00029C  04800000000a         subi.l   #$a, d0
  0002A2  6700ff30             beq.w    loc_01D4
  0002A6  5380                 subq.l   #$1, d0
  0002A8  6700ff2a             beq.w    loc_01D4
  0002AC  60d4                 bra.b    loc_0282

loc_02AE:
  0002AE  4efa0530             jmp      loc_07E0(pc)

loc_02B2:
  0002B2  206efff4             movea.l  -$c(a6), a0
  0002B6  226efff4             movea.l  -$c(a6), a1
  0002BA  700a                 moveq    #$a, d0
  0002BC  22290018             move.l   $18(a1), d1
  0002C0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0002C4  20680014             movea.l  $14(a0), a0
  0002C8  d1c1                 adda.l   d1, a0
  0002CA  2d48fff0             move.l   a0, -$10(a6)
  0002CE  206efff4             movea.l  -$c(a6), a0
  0002D2  20280020             move.l   $20(a0), d0
  0002D6  4efa023c             jmp      loc_0514(pc)

loc_02DA:
  0002DA  206efff4             movea.l  -$c(a6), a0
  0002DE  226efff4             movea.l  -$c(a6), a1
  0002E2  20290028             move.l   $28(a1), d0
  0002E6  e588                 lsl.l    #$2, d0
  0002E8  20680024             movea.l  $24(a0), a0
  0002EC  d1c0                 adda.l   d0, a0
  0002EE  2d48ffec             move.l   a0, -$14(a6)

loc_02F2:
  0002F2  53aeffd8             subq.l   #$1, -$28(a6)
  0002F6  202effd8             move.l   -$28(a6), d0
  0002FA  5280                 addq.l   #$1, d0
  0002FC  4a80                 tst.l    d0
  0002FE  6700008c             beq.w    loc_038C
  000302  206efff0             movea.l  -$10(a6), a0
  000306  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  00030A  2d40ffd4             move.l   d0, -$2c(a6)
  00030E  206effec             movea.l  -$14(a6), a0
  000312  2010                 move.l   (a0), d0
  000314  41eeffc6             lea.l    -$3a(a6), a0
  000318  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00031C  defcfff6             adda.w   #$fff6, a7
  000320  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  000326  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  00032C  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  000332  2f2effd4             move.l   -$2c(a6), -(a7)
  000336  2f2effe8             move.l   -$18(a6), -(a7)
  00033A  4eba04c4             jsr      sub_0800(pc)
  00033E  defc0012             adda.w   #$12, a7
  000342  2d40ffd0             move.l   d0, -$30(a6)
  000346  2e2effd0             move.l   -$30(a6), d7
  00034A  6700000a             beq.w    loc_0356
  00034E  202effd0             move.l   -$30(a6), d0
  000352  6000fd8a             bra.w    loc_00DE

loc_0356:
  000356  206efff4             movea.l  -$c(a6), a0
  00035A  700a                 moveq    #$a, d0
  00035C  2228000c             move.l   $c(a0), d1
  000360  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000364  d3aeffe8             add.l    d1, -$18(a6)
  000368  206efff4             movea.l  -$c(a6), a0
  00036C  700a                 moveq    #$a, d0
  00036E  2228001c             move.l   $1c(a0), d1
  000372  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000376  d3aefff0             add.l    d1, -$10(a6)
  00037A  206efff4             movea.l  -$c(a6), a0
  00037E  2028002c             move.l   $2c(a0), d0
  000382  e588                 lsl.l    #$2, d0
  000384  d1aeffec             add.l    d0, -$14(a6)
  000388  6000ff68             bra.w    loc_02F2

loc_038C:
  00038C  4efa01a8             jmp      loc_0536(pc)

loc_0390:
  000390  206efff4             movea.l  -$c(a6), a0
  000394  226efff4             movea.l  -$c(a6), a1
  000398  700a                 moveq    #$a, d0
  00039A  22290028             move.l   $28(a1), d1
  00039E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003A2  20680024             movea.l  $24(a0), a0
  0003A6  d1c1                 adda.l   d1, a0
  0003A8  2d48ffec             move.l   a0, -$14(a6)

loc_03AC:
  0003AC  53aeffd8             subq.l   #$1, -$28(a6)
  0003B0  202effd8             move.l   -$28(a6), d0
  0003B4  5280                 addq.l   #$1, d0
  0003B6  4a80                 tst.l    d0
  0003B8  67000096             beq.w    loc_0450
  0003BC  206efff0             movea.l  -$10(a6), a0
  0003C0  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0003C4  2d40ffd4             move.l   d0, -$2c(a6)
  0003C8  206effec             movea.l  -$14(a6), a0
  0003CC  2d50ffc6             move.l   (a0), -$3a(a6)
  0003D0  2d680004ffca         move.l   $4(a0), -$36(a6)
  0003D6  3d680008ffce         move.w   $8(a0), -$32(a6)
  0003DC  defcfff6             adda.w   #$fff6, a7
  0003E0  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  0003E6  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  0003EC  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  0003F2  2f2effd4             move.l   -$2c(a6), -(a7)
  0003F6  2f2effe8             move.l   -$18(a6), -(a7)
  0003FA  4eba0404             jsr      sub_0800(pc)
  0003FE  defc0012             adda.w   #$12, a7
  000402  2d40ffd0             move.l   d0, -$30(a6)
  000406  2e2effd0             move.l   -$30(a6), d7
  00040A  6700000a             beq.w    loc_0416
  00040E  202effd0             move.l   -$30(a6), d0
  000412  6000fcca             bra.w    loc_00DE

loc_0416:
  000416  206efff4             movea.l  -$c(a6), a0
  00041A  700a                 moveq    #$a, d0
  00041C  2228000c             move.l   $c(a0), d1
  000420  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000424  d3aeffe8             add.l    d1, -$18(a6)
  000428  206efff4             movea.l  -$c(a6), a0
  00042C  700a                 moveq    #$a, d0
  00042E  2228001c             move.l   $1c(a0), d1
  000432  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000436  d3aefff0             add.l    d1, -$10(a6)
  00043A  206efff4             movea.l  -$c(a6), a0
  00043E  700a                 moveq    #$a, d0
  000440  2228002c             move.l   $2c(a0), d1
  000444  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000448  d3aeffec             add.l    d1, -$14(a6)
  00044C  6000ff5e             bra.w    loc_03AC

loc_0450:
  000450  4efa00e4             jmp      loc_0536(pc)

loc_0454:
  000454  206efff4             movea.l  -$c(a6), a0
  000458  2d680024ffec         move.l   $24(a0), -$14(a6)
  00045E  206efff4             movea.l  -$c(a6), a0
  000462  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_0468:
  000468  53aeffd8             subq.l   #$1, -$28(a6)
  00046C  202effd8             move.l   -$28(a6), d0
  000470  5280                 addq.l   #$1, d0
  000472  4a80                 tst.l    d0
  000474  67000090             beq.w    loc_0506
  000478  206efff0             movea.l  -$10(a6), a0
  00047C  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  000480  2d40ffd4             move.l   d0, -$2c(a6)
  000484  202effec             move.l   -$14(a6), d0
  000488  222effe0             move.l   -$20(a6), d1
  00048C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000490  41eeffc6             lea.l    -$3a(a6), a0
  000494  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000498  defcfff6             adda.w   #$fff6, a7
  00049C  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  0004A2  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  0004A8  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  0004AE  2f2effd4             move.l   -$2c(a6), -(a7)
  0004B2  2f2effe8             move.l   -$18(a6), -(a7)
  0004B6  4eba0348             jsr      sub_0800(pc)
  0004BA  defc0012             adda.w   #$12, a7
  0004BE  2d40ffd0             move.l   d0, -$30(a6)
  0004C2  2e2effd0             move.l   -$30(a6), d7
  0004C6  6700000a             beq.w    loc_04D2
  0004CA  202effd0             move.l   -$30(a6), d0
  0004CE  6000fc0e             bra.w    loc_00DE

loc_04D2:
  0004D2  206efff4             movea.l  -$c(a6), a0
  0004D6  700a                 moveq    #$a, d0
  0004D8  2228000c             move.l   $c(a0), d1
  0004DC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004E0  d3aeffe8             add.l    d1, -$18(a6)
  0004E4  206efff4             movea.l  -$c(a6), a0
  0004E8  700a                 moveq    #$a, d0
  0004EA  2228001c             move.l   $1c(a0), d1
  0004EE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0004F2  d3aefff0             add.l    d1, -$10(a6)
  0004F6  206efff4             movea.l  -$c(a6), a0
  0004FA  2028002c             move.l   $2c(a0), d0
  0004FE  d1aeffe0             add.l    d0, -$20(a6)
  000502  6000ff64             bra.w    loc_0468

loc_0506:
  000506  4efa002e             jmp      loc_0536(pc)

loc_050A:
  00050A  700c                 moveq    #$c, d0
  00050C  6000fbd0             bra.w    loc_00DE
  000510  4efa0024             jmp      loc_0536(pc)

loc_0514:
  000514  0680fffffffe         addi.l   #$fffffffe, d0
  00051A  6700fdbe             beq.w    loc_02DA
  00051E  5380                 subq.l   #$1, d0
  000520  6700fe6e             beq.w    loc_0390
  000524  04800000000a         subi.l   #$a, d0
  00052A  6700ff28             beq.w    loc_0454
  00052E  5380                 subq.l   #$1, d0
  000530  6700ff22             beq.w    loc_0454
  000534  60d4                 bra.b    loc_050A

loc_0536:
  000536  4efa02a8             jmp      loc_07E0(pc)

loc_053A:
  00053A  206efff4             movea.l  -$c(a6), a0
  00053E  2d680014fff0         move.l   $14(a0), -$10(a6)
  000544  206efff4             movea.l  -$c(a6), a0
  000548  2d680018ffe4         move.l   $18(a0), -$1c(a6)
  00054E  206efff4             movea.l  -$c(a6), a0
  000552  20280020             move.l   $20(a0), d0
  000556  4efa0236             jmp      loc_078E(pc)

loc_055A:
  00055A  206efff4             movea.l  -$c(a6), a0
  00055E  226efff4             movea.l  -$c(a6), a1
  000562  20290028             move.l   $28(a1), d0
  000566  e588                 lsl.l    #$2, d0
  000568  20680024             movea.l  $24(a0), a0
  00056C  d1c0                 adda.l   d0, a0
  00056E  2d48ffec             move.l   a0, -$14(a6)

loc_0572:
  000572  53aeffd8             subq.l   #$1, -$28(a6)
  000576  202effd8             move.l   -$28(a6), d0
  00057A  5280                 addq.l   #$1, d0
  00057C  4a80                 tst.l    d0
  00057E  6700008a             beq.w    loc_060A
  000582  202efff0             move.l   -$10(a6), d0
  000586  222effe4             move.l   -$1c(a6), d1
  00058A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00058E  2d40ffd4             move.l   d0, -$2c(a6)
  000592  206effec             movea.l  -$14(a6), a0
  000596  2010                 move.l   (a0), d0
  000598  41eeffc6             lea.l    -$3a(a6), a0
  00059C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0005A0  defcfff6             adda.w   #$fff6, a7
  0005A4  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  0005AA  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  0005B0  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  0005B6  2f2effd4             move.l   -$2c(a6), -(a7)
  0005BA  2f2effe8             move.l   -$18(a6), -(a7)
  0005BE  4eba0240             jsr      sub_0800(pc)
  0005C2  defc0012             adda.w   #$12, a7
  0005C6  2d40ffd0             move.l   d0, -$30(a6)
  0005CA  2e2effd0             move.l   -$30(a6), d7
  0005CE  6700000a             beq.w    loc_05DA
  0005D2  202effd0             move.l   -$30(a6), d0
  0005D6  6000fb06             bra.w    loc_00DE

loc_05DA:
  0005DA  206efff4             movea.l  -$c(a6), a0
  0005DE  700a                 moveq    #$a, d0
  0005E0  2228000c             move.l   $c(a0), d1
  0005E4  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0005E8  d3aeffe8             add.l    d1, -$18(a6)
  0005EC  206efff4             movea.l  -$c(a6), a0
  0005F0  2028001c             move.l   $1c(a0), d0
  0005F4  d1aeffe4             add.l    d0, -$1c(a6)
  0005F8  206efff4             movea.l  -$c(a6), a0
  0005FC  2028002c             move.l   $2c(a0), d0
  000600  e588                 lsl.l    #$2, d0
  000602  d1aeffec             add.l    d0, -$14(a6)
  000606  6000ff6a             bra.w    loc_0572

loc_060A:
  00060A  4efa01a4             jmp      loc_07B0(pc)

loc_060E:
  00060E  206efff4             movea.l  -$c(a6), a0
  000612  226efff4             movea.l  -$c(a6), a1
  000616  700a                 moveq    #$a, d0
  000618  22290028             move.l   $28(a1), d1
  00061C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000620  20680024             movea.l  $24(a0), a0
  000624  d1c1                 adda.l   d1, a0
  000626  2d48ffec             move.l   a0, -$14(a6)

loc_062A:
  00062A  53aeffd8             subq.l   #$1, -$28(a6)
  00062E  202effd8             move.l   -$28(a6), d0
  000632  5280                 addq.l   #$1, d0
  000634  4a80                 tst.l    d0
  000636  67000094             beq.w    loc_06CC
  00063A  202efff0             move.l   -$10(a6), d0
  00063E  222effe4             move.l   -$1c(a6), d1
  000642  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000646  2d40ffd4             move.l   d0, -$2c(a6)
  00064A  206effec             movea.l  -$14(a6), a0
  00064E  2d50ffc6             move.l   (a0), -$3a(a6)
  000652  2d680004ffca         move.l   $4(a0), -$36(a6)
  000658  3d680008ffce         move.w   $8(a0), -$32(a6)
  00065E  defcfff6             adda.w   #$fff6, a7
  000662  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  000668  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  00066E  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  000674  2f2effd4             move.l   -$2c(a6), -(a7)
  000678  2f2effe8             move.l   -$18(a6), -(a7)
  00067C  4eba0182             jsr      sub_0800(pc)
  000680  defc0012             adda.w   #$12, a7
  000684  2d40ffd0             move.l   d0, -$30(a6)
  000688  2e2effd0             move.l   -$30(a6), d7
  00068C  6700000a             beq.w    loc_0698
  000690  202effd0             move.l   -$30(a6), d0
  000694  6000fa48             bra.w    loc_00DE

loc_0698:
  000698  206efff4             movea.l  -$c(a6), a0
  00069C  700a                 moveq    #$a, d0
  00069E  2228000c             move.l   $c(a0), d1
  0006A2  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006A6  d3aeffe8             add.l    d1, -$18(a6)
  0006AA  206efff4             movea.l  -$c(a6), a0
  0006AE  2028001c             move.l   $1c(a0), d0
  0006B2  d1aeffe4             add.l    d0, -$1c(a6)
  0006B6  206efff4             movea.l  -$c(a6), a0
  0006BA  700a                 moveq    #$a, d0
  0006BC  2228002c             move.l   $2c(a0), d1
  0006C0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0006C4  d3aeffec             add.l    d1, -$14(a6)
  0006C8  6000ff60             bra.w    loc_062A

loc_06CC:
  0006CC  4efa00e2             jmp      loc_07B0(pc)

loc_06D0:
  0006D0  206efff4             movea.l  -$c(a6), a0
  0006D4  2d680024ffec         move.l   $24(a0), -$14(a6)
  0006DA  206efff4             movea.l  -$c(a6), a0
  0006DE  2d680028ffe0         move.l   $28(a0), -$20(a6)

loc_06E4:
  0006E4  53aeffd8             subq.l   #$1, -$28(a6)
  0006E8  202effd8             move.l   -$28(a6), d0
  0006EC  5280                 addq.l   #$1, d0
  0006EE  4a80                 tst.l    d0
  0006F0  6700008e             beq.w    loc_0780
  0006F4  202efff0             move.l   -$10(a6), d0
  0006F8  222effe4             move.l   -$1c(a6), d1
  0006FC  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000700  2d40ffd4             move.l   d0, -$2c(a6)
  000704  202effec             move.l   -$14(a6), d0
  000708  222effe0             move.l   -$20(a6), d1
  00070C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  000710  41eeffc6             lea.l    -$3a(a6), a0
  000714  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000718  defcfff6             adda.w   #$fff6, a7
  00071C  2d6effc6ff94         move.l   -$3a(a6), -$6c(a6)
  000722  2d6effcaff98         move.l   -$36(a6), -$68(a6)
  000728  3d6effceff9c         move.w   -$32(a6), -$64(a6)
  00072E  2f2effd4             move.l   -$2c(a6), -(a7)
  000732  2f2effe8             move.l   -$18(a6), -(a7)
  000736  4eba00c8             jsr      sub_0800(pc)
  00073A  defc0012             adda.w   #$12, a7
  00073E  2d40ffd0             move.l   d0, -$30(a6)
  000742  2e2effd0             move.l   -$30(a6), d7
  000746  6700000a             beq.w    loc_0752
  00074A  202effd0             move.l   -$30(a6), d0
  00074E  6000f98e             bra.w    loc_00DE

loc_0752:
  000752  206efff4             movea.l  -$c(a6), a0
  000756  700a                 moveq    #$a, d0
  000758  2228000c             move.l   $c(a0), d1
  00075C  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000760  d3aeffe8             add.l    d1, -$18(a6)
  000764  206efff4             movea.l  -$c(a6), a0
  000768  2028001c             move.l   $1c(a0), d0
  00076C  d1aeffe4             add.l    d0, -$1c(a6)
  000770  206efff4             movea.l  -$c(a6), a0
  000774  2028002c             move.l   $2c(a0), d0
  000778  d1aeffe0             add.l    d0, -$20(a6)
  00077C  6000ff66             bra.w    loc_06E4

loc_0780:
  000780  4efa002e             jmp      loc_07B0(pc)

loc_0784:
  000784  700c                 moveq    #$c, d0
  000786  6000f956             bra.w    loc_00DE
  00078A  4efa0024             jmp      loc_07B0(pc)

loc_078E:
  00078E  0680fffffffe         addi.l   #$fffffffe, d0
  000794  6700fdc4             beq.w    loc_055A
  000798  5380                 subq.l   #$1, d0
  00079A  6700fe72             beq.w    loc_060E
  00079E  04800000000a         subi.l   #$a, d0
  0007A4  6700ff2a             beq.w    loc_06D0
  0007A8  5380                 subq.l   #$1, d0
  0007AA  6700ff24             beq.w    loc_06D0
  0007AE  60d4                 bra.b    loc_0784

loc_07B0:
  0007B0  4efa002e             jmp      loc_07E0(pc)

loc_07B4:
  0007B4  700c                 moveq    #$c, d0
  0007B6  6000f926             bra.w    loc_00DE
  0007BA  4efa0024             jmp      loc_07E0(pc)

loc_07BE:
  0007BE  0680fffffffe         addi.l   #$fffffffe, d0
  0007C4  6700f880             beq.w    loc_0046
  0007C8  5380                 subq.l   #$1, d0
  0007CA  6700fae6             beq.w    loc_02B2
  0007CE  04800000000a         subi.l   #$a, d0
  0007D4  6700fd64             beq.w    loc_053A
  0007D8  5380                 subq.l   #$1, d0
  0007DA  6700fd5e             beq.w    loc_053A
  0007DE  60d4                 bra.b    loc_07B4

loc_07E0:
  0007E0  4efa0018             jmp      loc_07FA(pc)

loc_07E4:
  0007E4  700c                 moveq    #$c, d0
  0007E6  6000f8f6             bra.w    loc_00DE
  0007EA  4efa000e             jmp      loc_07FA(pc)

loc_07EE:
  0007EE  0c8000000003         cmpi.l   #$3, d0
  0007F4  6700f828             beq.w    loc_001E
  0007F8  60ea                 bra.b    loc_07E4

loc_07FA:
  0007FA  4280                 clr.l    d0
  0007FC  6000f8e0             bra.w    loc_00DE

sub_0800:
  000800  4e56ffbc             link.w   a6, #$ffbc
  000804  2d4efffc             move.l   a6, -$4(a6)
  000808  486effee             pea.l    -$12(a6)
  00080C  70df                 moveq    #$df, d0
  00080E  7201                 moveq    #$1, d1
  000810  4ead00c2             jsr      $c2(a5)                         ; -> CODE 1 JT20
  000814  584f                 addq.w   #$4, a7
  000816  202e000c             move.l   $c(a6), d0
  00081A  4efa0b80             jmp      loc_139C(pc)
  00081E  486effe4             pea.l    -$1c(a6)
  000822  defcfff6             adda.w   #$fff6, a7
  000826  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  00082C  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  000832  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  000838  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  00083C  defc000e             adda.w   #$e, a7
  000840  486effee             pea.l    -$12(a6)
  000844  486effe4             pea.l    -$1c(a6)
  000848  3f3c000a             move.w   #$a, -(a7)
  00084C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00084E  6d00007e             blt.w    loc_08CE
  000852  defcffd8             adda.w   #$ffd8, a7
  000856  486effbc             pea.l    -$44(a6)
  00085A  defcfff6             adda.w   #$fff6, a7
  00085E  7002                 moveq    #$2, d0
  000860  41eeff94             lea.l    -$6c(a6), a0
  000864  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000868  486effe4             pea.l    -$1c(a6)
  00086C  2f08                 move.l   a0, -(a7)
  00086E  3f3c0004             move.w   #$4, -(a7)
  000872  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  000874  7001                 moveq    #$1, d0
  000876  2248                 movea.l  a0, a1
  000878  41eeff9e             lea.l    -$62(a6), a0
  00087C  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000880  486effe4             pea.l    -$1c(a6)
  000884  2f08                 move.l   a0, -(a7)
  000886  3f3c0002             move.w   #$2, -(a7)
  00088A  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00088C  2f08                 move.l   a0, -(a7)
  00088E  2f09                 move.l   a1, -(a7)
  000890  3f3c0006             move.w   #$6, -(a7)
  000894  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000896  2d51ff86             move.l   (a1), -$7a(a6)
  00089A  2d690004ff8a         move.l   $4(a1), -$76(a6)
  0008A0  3d690008ff8e         move.w   $8(a1), -$72(a6)
  0008A6  4ead014a             jsr      $14a(a5)                        ; -> CODE 1 JT37
  0008AA  defc0036             adda.w   #$36, a7
  0008AE  487a0b24             pea.l    $13d4(pc)
  0008B2  486effbc             pea.l    -$44(a6)
  0008B6  3f3c0004             move.w   #$4, -(a7)
  0008BA  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0008BC  2d6effbcffe4         move.l   -$44(a6), -$1c(a6)
  0008C2  2d6effc0ffe8         move.l   -$40(a6), -$18(a6)
  0008C8  3d6effc4ffec         move.w   -$3c(a6), -$14(a6)

loc_08CE:
  0008CE  defcffd8             adda.w   #$ffd8, a7
  0008D2  486effbc             pea.l    -$44(a6)
  0008D6  defcfff6             adda.w   #$fff6, a7
  0008DA  2d6effe4ff86         move.l   -$1c(a6), -$7a(a6)
  0008E0  2d6effe8ff8a         move.l   -$18(a6), -$76(a6)
  0008E6  3d6effecff8e         move.w   -$14(a6), -$72(a6)
  0008EC  defcfff6             adda.w   #$fff6, a7
  0008F0  2d6e0010ff7c         move.l   $10(a6), -$84(a6)
  0008F6  2d6e0014ff80         move.l   $14(a6), -$80(a6)
  0008FC  3d6e0018ff84         move.w   $18(a6), -$7c(a6)
  000902  4ead0112             jsr      $112(a5)                        ; -> CODE 1 JT30
  000906  defc0040             adda.w   #$40, a7
  00090A  206e0008             movea.l  $8(a6), a0
  00090E  20aeffe4             move.l   -$1c(a6), (a0)
  000912  216effe80004         move.l   -$18(a6), $4(a0)
  000918  316effec0008         move.w   -$14(a6), $8(a0)
  00091E  4efa0ab0             jmp      loc_13D0(pc)
  000922  486effe4             pea.l    -$1c(a6)
  000926  defcfff6             adda.w   #$fff6, a7
  00092A  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  000930  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  000936  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  00093C  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  000940  defc000e             adda.w   #$e, a7
  000944  206e0008             movea.l  $8(a6), a0
  000948  2f08                 move.l   a0, -(a7)
  00094A  4850                 pea.l    (a0)
  00094C  defcfff6             adda.w   #$fff6, a7
  000950  defcffd8             adda.w   #$ffd8, a7
  000954  486effbc             pea.l    -$44(a6)
  000958  defcfff6             adda.w   #$fff6, a7
  00095C  2d6effe4ff82         move.l   -$1c(a6), -$7e(a6)
  000962  2d6effe8ff86         move.l   -$18(a6), -$7a(a6)
  000968  3d6effecff8a         move.w   -$14(a6), -$76(a6)
  00096E  7001                 moveq    #$1, d0
  000970  41eeff8c             lea.l    -$74(a6), a0
  000974  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000978  2f08                 move.l   a0, -(a7)
  00097A  486eff82             pea.l    -$7e(a6)
  00097E  4267                 clr.w    -(a7)
  000980  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000982  2d6eff82ff74         move.l   -$7e(a6), -$8c(a6)
  000988  2d6eff86ff78         move.l   -$7a(a6), -$88(a6)
  00098E  3d6eff8aff7c         move.w   -$76(a6), -$84(a6)
  000994  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000998  defc0036             adda.w   #$36, a7
  00099C  defcffd8             adda.w   #$ffd8, a7
  0009A0  486effc6             pea.l    -$3a(a6)
  0009A4  defcfff6             adda.w   #$fff6, a7
  0009A8  2d6effe4ff82         move.l   -$1c(a6), -$7e(a6)
  0009AE  2d6effe8ff86         move.l   -$18(a6), -$7a(a6)
  0009B4  3d6effecff8a         move.w   -$14(a6), -$76(a6)
  0009BA  7001                 moveq    #$1, d0
  0009BC  41eeff8c             lea.l    -$74(a6), a0
  0009C0  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0009C4  2f08                 move.l   a0, -(a7)
  0009C6  486eff82             pea.l    -$7e(a6)
  0009CA  3f3c0002             move.w   #$2, -(a7)
  0009CE  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0009D0  2d6eff82ff74         move.l   -$7e(a6), -$8c(a6)
  0009D6  2d6eff86ff78         move.l   -$7a(a6), -$88(a6)
  0009DC  3d6eff8aff7c         move.w   -$76(a6), -$84(a6)
  0009E2  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  0009E6  defc0036             adda.w   #$36, a7
  0009EA  486effbc             pea.l    -$44(a6)
  0009EE  486effc6             pea.l    -$3a(a6)
  0009F2  4267                 clr.w    -(a7)
  0009F4  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0009F6  defcffd8             adda.w   #$ffd8, a7
  0009FA  486effbc             pea.l    -$44(a6)
  0009FE  defcfff6             adda.w   #$fff6, a7
  000A02  2d6effe4ff82         move.l   -$1c(a6), -$7e(a6)
  000A08  2d6effe8ff86         move.l   -$18(a6), -$7a(a6)
  000A0E  3d6effecff8a         move.w   -$14(a6), -$76(a6)
  000A14  7001                 moveq    #$1, d0
  000A16  41eeff8c             lea.l    -$74(a6), a0
  000A1A  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000A1E  2f08                 move.l   a0, -(a7)
  000A20  486eff82             pea.l    -$7e(a6)
  000A24  3f3c0002             move.w   #$2, -(a7)
  000A28  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000A2A  2d6eff82ff74         move.l   -$7e(a6), -$8c(a6)
  000A30  2d6eff86ff78         move.l   -$7a(a6), -$88(a6)
  000A36  3d6eff8aff7c         move.w   -$76(a6), -$84(a6)
  000A3C  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000A40  defc0036             adda.w   #$36, a7
  000A44  486effc6             pea.l    -$3a(a6)
  000A48  486effbc             pea.l    -$44(a6)
  000A4C  3f3c0004             move.w   #$4, -(a7)
  000A50  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  000A52  2d6effbcffaa         move.l   -$44(a6), -$56(a6)
  000A58  2d6effc0ffae         move.l   -$40(a6), -$52(a6)
  000A5E  3d6effc4ffb2         move.w   -$3c(a6), -$4e(a6)
  000A64  4ead014a             jsr      $14a(a5)                        ; -> CODE 1 JT37
  000A68  defc000e             adda.w   #$e, a7
  000A6C  584f                 addq.w   #$4, a7
  000A6E  4efa0960             jmp      loc_13D0(pc)
  000A72  486effe4             pea.l    -$1c(a6)
  000A76  defcfff6             adda.w   #$fff6, a7
  000A7A  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  000A80  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  000A86  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  000A8C  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  000A90  defc000e             adda.w   #$e, a7
  000A94  486effee             pea.l    -$12(a6)
  000A98  486effe4             pea.l    -$1c(a6)
  000A9C  3f3c000a             move.w   #$a, -(a7)
  000AA0  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000AA2  6d0000e8             blt.w    loc_0B8C
  000AA6  486effe4             pea.l    -$1c(a6)
  000AAA  defcfff6             adda.w   #$fff6, a7
  000AAE  defcffd8             adda.w   #$ffd8, a7
  000AB2  486effbc             pea.l    -$44(a6)
  000AB6  defcfff6             adda.w   #$fff6, a7
  000ABA  defcffd8             adda.w   #$ffd8, a7
  000ABE  486eff86             pea.l    -$7a(a6)
  000AC2  2f3c00000002         move.l   #$2, -(a7)
  000AC8  defcfff6             adda.w   #$fff6, a7
  000ACC  2d6effe4ff3e         move.l   -$1c(a6), -$c2(a6)
  000AD2  2d6effe8ff42         move.l   -$18(a6), -$be(a6)
  000AD8  3d6effecff46         move.w   -$14(a6), -$ba(a6)
  000ADE  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  000AE2  defc003a             adda.w   #$3a, a7
  000AE6  7001                 moveq    #$1, d0
  000AE8  41eeff90             lea.l    -$70(a6), a0
  000AEC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000AF0  486eff86             pea.l    -$7a(a6)
  000AF4  2f08                 move.l   a0, -(a7)
  000AF6  3f3c0006             move.w   #$6, -(a7)
  000AFA  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000AFC  7001                 moveq    #$1, d0
  000AFE  2248                 movea.l  a0, a1
  000B00  41eeff86             lea.l    -$7a(a6), a0
  000B04  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000B08  2f08                 move.l   a0, -(a7)
  000B0A  2f09                 move.l   a1, -(a7)
  000B0C  4267                 clr.w    -(a7)
  000B0E  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000B10  2d51ff78             move.l   (a1), -$88(a6)
  000B14  2d690004ff7c         move.l   $4(a1), -$84(a6)
  000B1A  3d690008ff80         move.w   $8(a1), -$80(a6)
  000B20  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000B24  defc0036             adda.w   #$36, a7
  000B28  7001                 moveq    #$1, d0
  000B2A  41eeffc6             lea.l    -$3a(a6), a0
  000B2E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000B32  486effe4             pea.l    -$1c(a6)
  000B36  2f08                 move.l   a0, -(a7)
  000B38  3f3c0006             move.w   #$6, -(a7)
  000B3C  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000B3E  486effbc             pea.l    -$44(a6)
  000B42  2f08                 move.l   a0, -(a7)
  000B44  4267                 clr.w    -(a7)
  000B46  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000B48  2d6effe4ffbc         move.l   -$1c(a6), -$44(a6)
  000B4E  2d6effe8ffc0         move.l   -$18(a6), -$40(a6)
  000B54  3d6effecffc4         move.w   -$14(a6), -$3c(a6)
  000B5A  2f08                 move.l   a0, -(a7)
  000B5C  486effbc             pea.l    -$44(a6)
  000B60  3f3c0006             move.w   #$6, -(a7)
  000B64  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000B66  486effe4             pea.l    -$1c(a6)
  000B6A  486effbc             pea.l    -$44(a6)
  000B6E  4267                 clr.w    -(a7)
  000B70  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000B72  2d6effbcffae         move.l   -$44(a6), -$52(a6)
  000B78  2d6effc0ffb2         move.l   -$40(a6), -$4e(a6)
  000B7E  3d6effc4ffb6         move.w   -$3c(a6), -$4a(a6)
  000B84  4ead014a             jsr      $14a(a5)                        ; -> CODE 1 JT37
  000B88  defc000e             adda.w   #$e, a7

loc_0B8C:
  000B8C  defcffd8             adda.w   #$ffd8, a7
  000B90  486effbc             pea.l    -$44(a6)
  000B94  defcfff6             adda.w   #$fff6, a7
  000B98  2d6effe4ff86         move.l   -$1c(a6), -$7a(a6)
  000B9E  2d6effe8ff8a         move.l   -$18(a6), -$76(a6)
  000BA4  3d6effecff8e         move.w   -$14(a6), -$72(a6)
  000BAA  defcfff6             adda.w   #$fff6, a7
  000BAE  2d6e0010ff7c         move.l   $10(a6), -$84(a6)
  000BB4  2d6e0014ff80         move.l   $14(a6), -$80(a6)
  000BBA  3d6e0018ff84         move.w   $18(a6), -$7c(a6)
  000BC0  4ead0112             jsr      $112(a5)                        ; -> CODE 1 JT30
  000BC4  defc0040             adda.w   #$40, a7
  000BC8  206e0008             movea.l  $8(a6), a0
  000BCC  20aeffe4             move.l   -$1c(a6), (a0)
  000BD0  216effe80004         move.l   -$18(a6), $4(a0)
  000BD6  316effec0008         move.w   -$14(a6), $8(a0)
  000BDC  4efa07f2             jmp      loc_13D0(pc)
  000BE0  206e0008             movea.l  $8(a6), a0
  000BE4  2f08                 move.l   a0, -(a7)
  000BE6  4850                 pea.l    (a0)
  000BE8  defcfff6             adda.w   #$fff6, a7
  000BEC  defcffd8             adda.w   #$ffd8, a7
  000BF0  486effbc             pea.l    -$44(a6)
  000BF4  2f3c00000002         move.l   #$2, -(a7)
  000BFA  defcfff6             adda.w   #$fff6, a7
  000BFE  2d6e0010ff70         move.l   $10(a6), -$90(a6)
  000C04  2d6e0014ff74         move.l   $14(a6), -$8c(a6)
  000C0A  3d6e0018ff78         move.w   $18(a6), -$88(a6)
  000C10  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  000C14  defc003a             adda.w   #$3a, a7
  000C18  7001                 moveq    #$1, d0
  000C1A  41eeffc6             lea.l    -$3a(a6), a0
  000C1E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000C22  2f08                 move.l   a0, -(a7)
  000C24  486effbc             pea.l    -$44(a6)
  000C28  3f3c0002             move.w   #$2, -(a7)
  000C2C  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000C2E  2d6effbcffaa         move.l   -$44(a6), -$56(a6)
  000C34  2d6effc0ffae         move.l   -$40(a6), -$52(a6)
  000C3A  3d6effc4ffb2         move.w   -$3c(a6), -$4e(a6)
  000C40  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000C44  defc000e             adda.w   #$e, a7
  000C48  584f                 addq.w   #$4, a7
  000C4A  4efa0784             jmp      loc_13D0(pc)
  000C4E  206e0008             movea.l  $8(a6), a0
  000C52  2f08                 move.l   a0, -(a7)
  000C54  4850                 pea.l    (a0)
  000C56  defcfff6             adda.w   #$fff6, a7
  000C5A  2d6e0010ffaa         move.l   $10(a6), -$56(a6)
  000C60  2d6e0014ffae         move.l   $14(a6), -$52(a6)
  000C66  3d6e0018ffb2         move.w   $18(a6), -$4e(a6)
  000C6C  4ead003a             jsr      $3a(a5)                         ; -> CODE 1 JT3
  000C70  defc000e             adda.w   #$e, a7
  000C74  584f                 addq.w   #$4, a7
  000C76  4efa0758             jmp      loc_13D0(pc)
  000C7A  2d6e0010ffe4         move.l   $10(a6), -$1c(a6)
  000C80  2d6e0014ffe8         move.l   $14(a6), -$18(a6)
  000C86  3d6e0018ffec         move.w   $18(a6), -$14(a6)
  000C8C  defcffd8             adda.w   #$ffd8, a7
  000C90  486effbc             pea.l    -$44(a6)
  000C94  defcfff6             adda.w   #$fff6, a7
  000C98  defcffd8             adda.w   #$ffd8, a7
  000C9C  486eff94             pea.l    -$6c(a6)
  000CA0  defcfff6             adda.w   #$fff6, a7
  000CA4  7001                 moveq    #$1, d0
  000CA6  41eeff5e             lea.l    -$a2(a6), a0
  000CAA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CAE  486effe4             pea.l    -$1c(a6)
  000CB2  2f08                 move.l   a0, -(a7)
  000CB4  3f3c0002             move.w   #$2, -(a7)
  000CB8  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000CBA  7001                 moveq    #$1, d0
  000CBC  2248                 movea.l  a0, a1
  000CBE  41eeff68             lea.l    -$98(a6), a0
  000CC2  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000CC6  486effe4             pea.l    -$1c(a6)
  000CCA  2f08                 move.l   a0, -(a7)
  000CCC  4267                 clr.w    -(a7)
  000CCE  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  000CD0  2f08                 move.l   a0, -(a7)
  000CD2  2f09                 move.l   a1, -(a7)
  000CD4  3f3c0006             move.w   #$6, -(a7)
  000CD8  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000CDA  2d51ff50             move.l   (a1), -$b0(a6)
  000CDE  2d690004ff54         move.l   $4(a1), -$ac(a6)
  000CE4  3d690008ff58         move.w   $8(a1), -$a8(a6)
  000CEA  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000CEE  defc0036             adda.w   #$36, a7
  000CF2  2d6eff94ff86         move.l   -$6c(a6), -$7a(a6)
  000CF8  2d6eff98ff8a         move.l   -$68(a6), -$76(a6)
  000CFE  3d6eff9cff8e         move.w   -$64(a6), -$72(a6)
  000D04  4ead003a             jsr      $3a(a5)                         ; -> CODE 1 JT3
  000D08  defc0036             adda.w   #$36, a7
  000D0C  7002                 moveq    #$2, d0
  000D0E  41eeffc6             lea.l    -$3a(a6), a0
  000D12  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000D16  2f08                 move.l   a0, -(a7)
  000D18  486effbc             pea.l    -$44(a6)
  000D1C  3f3c0004             move.w   #$4, -(a7)
  000D20  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  000D22  206e0008             movea.l  $8(a6), a0
  000D26  20aeffbc             move.l   -$44(a6), (a0)
  000D2A  216effc00004         move.l   -$40(a6), $4(a0)
  000D30  316effc40008         move.w   -$3c(a6), $8(a0)
  000D36  4efa0698             jmp      loc_13D0(pc)
  000D3A  486effe4             pea.l    -$1c(a6)
  000D3E  defcfff6             adda.w   #$fff6, a7
  000D42  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  000D48  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  000D4E  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  000D54  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  000D58  defc000e             adda.w   #$e, a7
  000D5C  487a0676             pea.l    $13d4(pc)
  000D60  486effe4             pea.l    -$1c(a6)
  000D64  3f3c000a             move.w   #$a, -(a7)
  000D68  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000D6A  6d0000e6             blt.w    loc_0E52
  000D6E  486effe4             pea.l    -$1c(a6)
  000D72  defcfff6             adda.w   #$fff6, a7
  000D76  defcffd8             adda.w   #$ffd8, a7
  000D7A  486effbc             pea.l    -$44(a6)
  000D7E  defcfff6             adda.w   #$fff6, a7
  000D82  defcffd8             adda.w   #$ffd8, a7
  000D86  486eff86             pea.l    -$7a(a6)
  000D8A  2f3c00000002         move.l   #$2, -(a7)
  000D90  defcfff6             adda.w   #$fff6, a7
  000D94  2d6effe4ff3e         move.l   -$1c(a6), -$c2(a6)
  000D9A  2d6effe8ff42         move.l   -$18(a6), -$be(a6)
  000DA0  3d6effecff46         move.w   -$14(a6), -$ba(a6)
  000DA6  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  000DAA  defc003a             adda.w   #$3a, a7
  000DAE  7001                 moveq    #$1, d0
  000DB0  41eeff90             lea.l    -$70(a6), a0
  000DB4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000DB8  486eff86             pea.l    -$7a(a6)
  000DBC  2f08                 move.l   a0, -(a7)
  000DBE  3f3c0002             move.w   #$2, -(a7)
  000DC2  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000DC4  7001                 moveq    #$1, d0
  000DC6  2248                 movea.l  a0, a1
  000DC8  41eeff86             lea.l    -$7a(a6), a0
  000DCC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000DD0  486effe4             pea.l    -$1c(a6)
  000DD4  2f08                 move.l   a0, -(a7)
  000DD6  3f3c0002             move.w   #$2, -(a7)
  000DDA  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000DDC  7002                 moveq    #$2, d0
  000DDE  2448                 movea.l  a0, a2
  000DE0  41eeff9a             lea.l    -$66(a6), a0
  000DE4  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000DE8  2f08                 move.l   a0, -(a7)
  000DEA  2f0a                 move.l   a2, -(a7)
  000DEC  3f3c0004             move.w   #$4, -(a7)
  000DF0  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  000DF2  2f09                 move.l   a1, -(a7)
  000DF4  2f0a                 move.l   a2, -(a7)
  000DF6  3f3c0002             move.w   #$2, -(a7)
  000DFA  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000DFC  2d52ff78             move.l   (a2), -$88(a6)
  000E00  2d6a0004ff7c         move.l   $4(a2), -$84(a6)
  000E06  3d6a0008ff80         move.w   $8(a2), -$80(a6)
  000E0C  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000E10  defc0036             adda.w   #$36, a7
  000E14  2d6e0010ffc6         move.l   $10(a6), -$3a(a6)
  000E1A  2d6e0014ffca         move.l   $14(a6), -$36(a6)
  000E20  3d6e0018ffce         move.w   $18(a6), -$32(a6)
  000E26  486effbc             pea.l    -$44(a6)
  000E2A  486effc6             pea.l    -$3a(a6)
  000E2E  3f3c0006             move.w   #$6, -(a7)
  000E32  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000E34  2d6effc6ffae         move.l   -$3a(a6), -$52(a6)
  000E3A  2d6effcaffb2         move.l   -$36(a6), -$4e(a6)
  000E40  3d6effceffb6         move.w   -$32(a6), -$4a(a6)
  000E46  4ead003a             jsr      $3a(a5)                         ; -> CODE 1 JT3
  000E4A  defc000e             adda.w   #$e, a7
  000E4E  4efa00d2             jmp      loc_0F22(pc)

loc_0E52:
  000E52  486effee             pea.l    -$12(a6)
  000E56  486effe4             pea.l    -$1c(a6)
  000E5A  3f3c000a             move.w   #$a, -(a7)
  000E5E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000E60  6d0000ae             blt.w    loc_0F10
  000E64  486effe4             pea.l    -$1c(a6)
  000E68  defcfff6             adda.w   #$fff6, a7
  000E6C  defcffd8             adda.w   #$ffd8, a7
  000E70  486effbc             pea.l    -$44(a6)
  000E74  defcfff6             adda.w   #$fff6, a7
  000E78  defcffd8             adda.w   #$ffd8, a7
  000E7C  486eff86             pea.l    -$7a(a6)
  000E80  2f3c00000002         move.l   #$2, -(a7)
  000E86  defcfff6             adda.w   #$fff6, a7
  000E8A  2d6effe4ff3e         move.l   -$1c(a6), -$c2(a6)
  000E90  2d6effe8ff42         move.l   -$18(a6), -$be(a6)
  000E96  3d6effecff46         move.w   -$14(a6), -$ba(a6)
  000E9C  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  000EA0  defc003a             adda.w   #$3a, a7
  000EA4  7001                 moveq    #$1, d0
  000EA6  41eeff90             lea.l    -$70(a6), a0
  000EAA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000EAE  486eff86             pea.l    -$7a(a6)
  000EB2  2f08                 move.l   a0, -(a7)
  000EB4  3f3c0002             move.w   #$2, -(a7)
  000EB8  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000EBA  2d50ff78             move.l   (a0), -$88(a6)
  000EBE  2d680004ff7c         move.l   $4(a0), -$84(a6)
  000EC4  3d680008ff80         move.w   $8(a0), -$80(a6)
  000ECA  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000ECE  defc0036             adda.w   #$36, a7
  000ED2  2d6e0010ffc6         move.l   $10(a6), -$3a(a6)
  000ED8  2d6e0014ffca         move.l   $14(a6), -$36(a6)
  000EDE  3d6e0018ffce         move.w   $18(a6), -$32(a6)
  000EE4  486effbc             pea.l    -$44(a6)
  000EE8  486effc6             pea.l    -$3a(a6)
  000EEC  3f3c0006             move.w   #$6, -(a7)
  000EF0  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  000EF2  2d6effc6ffae         move.l   -$3a(a6), -$52(a6)
  000EF8  2d6effcaffb2         move.l   -$36(a6), -$4e(a6)
  000EFE  3d6effceffb6         move.w   -$32(a6), -$4a(a6)
  000F04  4ead003a             jsr      $3a(a5)                         ; -> CODE 1 JT3
  000F08  defc000e             adda.w   #$e, a7
  000F0C  4efa0014             jmp      loc_0F22(pc)

loc_0F10:
  000F10  2d6e0010ffe4         move.l   $10(a6), -$1c(a6)
  000F16  2d6e0014ffe8         move.l   $14(a6), -$18(a6)
  000F1C  3d6e0018ffec         move.w   $18(a6), -$14(a6)

loc_0F22:
  000F22  206e0008             movea.l  $8(a6), a0
  000F26  20aeffe4             move.l   -$1c(a6), (a0)
  000F2A  216effe80004         move.l   -$18(a6), $4(a0)
  000F30  316effec0008         move.w   -$14(a6), $8(a0)
  000F36  4efa0498             jmp      loc_13D0(pc)
  000F3A  206e0008             movea.l  $8(a6), a0
  000F3E  2f08                 move.l   a0, -(a7)
  000F40  4850                 pea.l    (a0)
  000F42  defcfff6             adda.w   #$fff6, a7
  000F46  defcffd8             adda.w   #$ffd8, a7
  000F4A  486effbc             pea.l    -$44(a6)
  000F4E  2f3c00000002         move.l   #$2, -(a7)
  000F54  defcfff6             adda.w   #$fff6, a7
  000F58  2d6e0010ff70         move.l   $10(a6), -$90(a6)
  000F5E  2d6e0014ff74         move.l   $14(a6), -$8c(a6)
  000F64  3d6e0018ff78         move.w   $18(a6), -$88(a6)
  000F6A  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  000F6E  defc003a             adda.w   #$3a, a7
  000F72  7001                 moveq    #$1, d0
  000F74  41eeffc6             lea.l    -$3a(a6), a0
  000F78  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  000F7C  486effbc             pea.l    -$44(a6)
  000F80  2f08                 move.l   a0, -(a7)
  000F82  3f3c0002             move.w   #$2, -(a7)
  000F86  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  000F88  2d50ffaa             move.l   (a0), -$56(a6)
  000F8C  2d680004ffae         move.l   $4(a0), -$52(a6)
  000F92  3d680008ffb2         move.w   $8(a0), -$4e(a6)
  000F98  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  000F9C  defc000e             adda.w   #$e, a7
  000FA0  584f                 addq.w   #$4, a7
  000FA2  4efa042c             jmp      loc_13D0(pc)
  000FA6  206e0008             movea.l  $8(a6), a0
  000FAA  2f08                 move.l   a0, -(a7)
  000FAC  4850                 pea.l    (a0)
  000FAE  defcfff6             adda.w   #$fff6, a7
  000FB2  2d6e0010ffaa         move.l   $10(a6), -$56(a6)
  000FB8  2d6e0014ffae         move.l   $14(a6), -$52(a6)
  000FBE  3d6e0018ffb2         move.w   $18(a6), -$4e(a6)
  000FC4  4ead0162             jsr      $162(a5)                        ; -> CODE 1 JT40
  000FC8  defc000e             adda.w   #$e, a7
  000FCC  584f                 addq.w   #$4, a7
  000FCE  4efa0400             jmp      loc_13D0(pc)
  000FD2  206e0008             movea.l  $8(a6), a0
  000FD6  2f08                 move.l   a0, -(a7)
  000FD8  4850                 pea.l    (a0)
  000FDA  defcfff6             adda.w   #$fff6, a7
  000FDE  2d6e0010ffaa         move.l   $10(a6), -$56(a6)
  000FE4  2d6e0014ffae         move.l   $14(a6), -$52(a6)
  000FEA  3d6e0018ffb2         move.w   $18(a6), -$4e(a6)
  000FF0  4ead0062             jsr      $62(a5)                         ; -> CODE 1 JT8
  000FF4  defc000e             adda.w   #$e, a7
  000FF8  584f                 addq.w   #$4, a7
  000FFA  4efa03d4             jmp      loc_13D0(pc)
  000FFE  206e0008             movea.l  $8(a6), a0
  001002  2f08                 move.l   a0, -(a7)
  001004  4850                 pea.l    (a0)
  001006  defcfff6             adda.w   #$fff6, a7
  00100A  2d6e0010ffaa         move.l   $10(a6), -$56(a6)
  001010  2d6e0014ffae         move.l   $14(a6), -$52(a6)
  001016  3d6e0018ffb2         move.w   $18(a6), -$4e(a6)
  00101C  4ead0122             jsr      $122(a5)                        ; -> CODE 1 JT32
  001020  defc000e             adda.w   #$e, a7
  001024  584f                 addq.w   #$4, a7
  001026  4efa03a8             jmp      loc_13D0(pc)
  00102A  206e0008             movea.l  $8(a6), a0
  00102E  2f08                 move.l   a0, -(a7)
  001030  4850                 pea.l    (a0)
  001032  defcfff6             adda.w   #$fff6, a7
  001036  defcffd8             adda.w   #$ffd8, a7
  00103A  486effbc             pea.l    -$44(a6)
  00103E  2f3c00000002         move.l   #$2, -(a7)
  001044  defcfff6             adda.w   #$fff6, a7
  001048  2d6e0010ff70         move.l   $10(a6), -$90(a6)
  00104E  2d6e0014ff74         move.l   $14(a6), -$8c(a6)
  001054  3d6e0018ff78         move.w   $18(a6), -$88(a6)
  00105A  4ead005a             jsr      $5a(a5)                         ; -> CODE 1 JT7
  00105E  defc003a             adda.w   #$3a, a7
  001062  7001                 moveq    #$1, d0
  001064  41eeffc6             lea.l    -$3a(a6), a0
  001068  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00106C  2f08                 move.l   a0, -(a7)
  00106E  486effbc             pea.l    -$44(a6)
  001072  4267                 clr.w    -(a7)
  001074  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  001076  2d6effbcffaa         move.l   -$44(a6), -$56(a6)
  00107C  2d6effc0ffae         move.l   -$40(a6), -$52(a6)
  001082  3d6effc4ffb2         move.w   -$3c(a6), -$4e(a6)
  001088  4ead013a             jsr      $13a(a5)                        ; -> CODE 1 JT35
  00108C  defc000e             adda.w   #$e, a7
  001090  584f                 addq.w   #$4, a7
  001092  4efa033c             jmp      loc_13D0(pc)
  001096  486effe4             pea.l    -$1c(a6)
  00109A  defcfff6             adda.w   #$fff6, a7
  00109E  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  0010A4  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  0010AA  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  0010B0  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  0010B4  defc000e             adda.w   #$e, a7
  0010B8  486effee             pea.l    -$12(a6)
  0010BC  486effe4             pea.l    -$1c(a6)
  0010C0  3f3c000a             move.w   #$a, -(a7)
  0010C4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0010C6  6d00009e             blt.w    loc_1166
  0010CA  486effe4             pea.l    -$1c(a6)
  0010CE  defcfff6             adda.w   #$fff6, a7
  0010D2  2d6effe4ffae         move.l   -$1c(a6), -$52(a6)
  0010D8  2d6effe8ffb2         move.l   -$18(a6), -$4e(a6)
  0010DE  3d6effecffb6         move.w   -$14(a6), -$4a(a6)
  0010E4  4ead0142             jsr      $142(a5)                        ; -> CODE 1 JT36
  0010E8  defc000e             adda.w   #$e, a7
  0010EC  486effbc             pea.l    -$44(a6)
  0010F0  4ead008a             jsr      $8a(a5)                         ; -> CODE 1 JT13
  0010F4  584f                 addq.w   #$4, a7
  0010F6  486effbc             pea.l    -$44(a6)
  0010FA  486effe4             pea.l    -$1c(a6)
  0010FE  3f3c0008             move.w   #$8, -(a7)
  001102  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  001104  67000060             beq.w    loc_1166
  001108  7001                 moveq    #$1, d0
  00110A  41eeffbc             lea.l    -$44(a6), a0
  00110E  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001112  486effe4             pea.l    -$1c(a6)
  001116  2f08                 move.l   a0, -(a7)
  001118  4267                 clr.w    -(a7)
  00111A  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  00111C  2d6effe4ffc6         move.l   -$1c(a6), -$3a(a6)
  001122  2d6effe8ffca         move.l   -$18(a6), -$36(a6)
  001128  3d6effecffce         move.w   -$14(a6), -$32(a6)
  00112E  2f08                 move.l   a0, -(a7)
  001130  486effc6             pea.l    -$3a(a6)
  001134  3f3c0006             move.w   #$6, -(a7)
  001138  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  00113A  486effe4             pea.l    -$1c(a6)
  00113E  486effc6             pea.l    -$3a(a6)
  001142  4267                 clr.w    -(a7)
  001144  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  001146  487a028c             pea.l    $13d4(pc)
  00114A  486effc6             pea.l    -$3a(a6)
  00114E  3f3c0004             move.w   #$4, -(a7)
  001152  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  001154  2d6effc6ffe4         move.l   -$3a(a6), -$1c(a6)
  00115A  2d6effcaffe8         move.l   -$36(a6), -$18(a6)
  001160  3d6effceffec         move.w   -$32(a6), -$14(a6)

loc_1166:
  001166  defcffd8             adda.w   #$ffd8, a7
  00116A  486effbc             pea.l    -$44(a6)
  00116E  defcfff6             adda.w   #$fff6, a7
  001172  2d6effe4ff86         move.l   -$1c(a6), -$7a(a6)
  001178  2d6effe8ff8a         move.l   -$18(a6), -$76(a6)
  00117E  3d6effecff8e         move.w   -$14(a6), -$72(a6)
  001184  defcfff6             adda.w   #$fff6, a7
  001188  2d6e0010ff7c         move.l   $10(a6), -$84(a6)
  00118E  2d6e0014ff80         move.l   $14(a6), -$80(a6)
  001194  3d6e0018ff84         move.w   $18(a6), -$7c(a6)
  00119A  4ead0112             jsr      $112(a5)                        ; -> CODE 1 JT30
  00119E  defc0040             adda.w   #$40, a7
  0011A2  206e0008             movea.l  $8(a6), a0
  0011A6  20aeffe4             move.l   -$1c(a6), (a0)
  0011AA  216effe80004         move.l   -$18(a6), $4(a0)
  0011B0  316effec0008         move.w   -$14(a6), $8(a0)
  0011B6  4efa0218             jmp      loc_13D0(pc)
  0011BA  486effe4             pea.l    -$1c(a6)
  0011BE  defcfff6             adda.w   #$fff6, a7
  0011C2  defcffd8             adda.w   #$ffd8, a7
  0011C6  486effbc             pea.l    -$44(a6)
  0011CA  defcfff6             adda.w   #$fff6, a7
  0011CE  2d6e0010ff78         move.l   $10(a6), -$88(a6)
  0011D4  2d6e0014ff7c         move.l   $14(a6), -$84(a6)
  0011DA  3d6e0018ff80         move.w   $18(a6), -$80(a6)
  0011E0  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  0011E4  defc0036             adda.w   #$36, a7
  0011E8  2d6effbcffae         move.l   -$44(a6), -$52(a6)
  0011EE  2d6effc0ffb2         move.l   -$40(a6), -$4e(a6)
  0011F4  3d6effc4ffb6         move.w   -$3c(a6), -$4a(a6)
  0011FA  4ead00ca             jsr      $ca(a5)                         ; -> CODE 1 JT21
  0011FE  defc000e             adda.w   #$e, a7
  001202  2d7a01d0ffbc         move.l   $13d4(pc), -$44(a6)
  001208  2d7a01ceffc0         move.l   $13d8(pc), -$40(a6)
  00120E  3d7a01ccffc4         move.w   $13dc(pc), -$3c(a6)
  001214  486effe4             pea.l    -$1c(a6)
  001218  486effbc             pea.l    -$44(a6)
  00121C  3f3c0004             move.w   #$4, -(a7)
  001220  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  001222  2d7a01b0ffc6         move.l   $13d4(pc), -$3a(a6)
  001228  2d7a01aeffca         move.l   $13d8(pc), -$36(a6)
  00122E  3d7a01acffce         move.w   $13dc(pc), -$32(a6)
  001234  486effe4             pea.l    -$1c(a6)
  001238  486effc6             pea.l    -$3a(a6)
  00123C  3f3c0004             move.w   #$4, -(a7)
  001240  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  001242  2d7a019affd0         move.l   $13de(pc), -$30(a6)
  001248  2d7a0198ffd4         move.l   $13e2(pc), -$2c(a6)
  00124E  3d7a0196ffd8         move.w   $13e6(pc), -$28(a6)
  001254  486effc6             pea.l    -$3a(a6)
  001258  486effd0             pea.l    -$30(a6)
  00125C  3f3c0006             move.w   #$6, -(a7)
  001260  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  001262  486effd0             pea.l    -$30(a6)
  001266  486effbc             pea.l    -$44(a6)
  00126A  4267                 clr.w    -(a7)
  00126C  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  00126E  206e0008             movea.l  $8(a6), a0
  001272  20aeffbc             move.l   -$44(a6), (a0)
  001276  216effc00004         move.l   -$40(a6), $4(a0)
  00127C  316effc40008         move.w   -$3c(a6), $8(a0)
  001282  4efa014c             jmp      loc_13D0(pc)
  001286  486effe4             pea.l    -$1c(a6)
  00128A  defcfff6             adda.w   #$fff6, a7
  00128E  2d6e0010ffae         move.l   $10(a6), -$52(a6)
  001294  2d6e0014ffb2         move.l   $14(a6), -$4e(a6)
  00129A  3d6e0018ffb6         move.w   $18(a6), -$4a(a6)
  0012A0  4ead00f2             jsr      $f2(a5)                         ; -> CODE 1 JT26
  0012A4  defc000e             adda.w   #$e, a7
  0012A8  486effee             pea.l    -$12(a6)
  0012AC  486effe4             pea.l    -$1c(a6)
  0012B0  3f3c000a             move.w   #$a, -(a7)
  0012B4  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0012B6  6d000086             blt.w    loc_133E
  0012BA  486effe4             pea.l    -$1c(a6)
  0012BE  defcfff6             adda.w   #$fff6, a7
  0012C2  2d6effe4ffbc         move.l   -$1c(a6), -$44(a6)
  0012C8  2d6effe8ffc0         move.l   -$18(a6), -$40(a6)
  0012CE  3d6effecffc4         move.w   -$14(a6), -$3c(a6)
  0012D4  70fe                 moveq    #$fe, d0
  0012D6  41eeffc6             lea.l    -$3a(a6), a0
  0012DA  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0012DE  2f08                 move.l   a0, -(a7)
  0012E0  486effbc             pea.l    -$44(a6)
  0012E4  3f3c0004             move.w   #$4, -(a7)
  0012E8  a9eb                 _Pack4                                   ; trap $A9EB  FOMUL.ext
  0012EA  2d6effbcffae         move.l   -$44(a6), -$52(a6)
  0012F0  2d6effc0ffb2         move.l   -$40(a6), -$4e(a6)
  0012F6  3d6effc4ffb6         move.w   -$3c(a6), -$4a(a6)
  0012FC  4ead0142             jsr      $142(a5)                        ; -> CODE 1 JT36
  001300  defc000e             adda.w   #$e, a7
  001304  41eeffe4             lea.l    -$1c(a6), a0
  001308  43eeffbc             lea.l    -$44(a6), a1
  00130C  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  001310  7002                 moveq    #$2, d0
  001312  41eeffc6             lea.l    -$3a(a6), a0
  001316  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  00131A  486effe4             pea.l    -$1c(a6)
  00131E  2f08                 move.l   a0, -(a7)
  001320  4267                 clr.w    -(a7)
  001322  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  001324  2f08                 move.l   a0, -(a7)
  001326  2f09                 move.l   a1, -(a7)
  001328  3f3c0006             move.w   #$6, -(a7)
  00132C  a9eb                 _Pack4                                   ; trap $A9EB  FODIV.ext
  00132E  2d51ffe4             move.l   (a1), -$1c(a6)
  001332  2d690004ffe8         move.l   $4(a1), -$18(a6)
  001338  3d690008ffec         move.w   $8(a1), -$14(a6)

loc_133E:
  00133E  defcffd8             adda.w   #$ffd8, a7
  001342  486effbc             pea.l    -$44(a6)
  001346  defcfff6             adda.w   #$fff6, a7
  00134A  2d6effe4ff86         move.l   -$1c(a6), -$7a(a6)
  001350  2d6effe8ff8a         move.l   -$18(a6), -$76(a6)
  001356  3d6effecff8e         move.w   -$14(a6), -$72(a6)
  00135C  defcfff6             adda.w   #$fff6, a7
  001360  2d6e0010ff7c         move.l   $10(a6), -$84(a6)
  001366  2d6e0014ff80         move.l   $14(a6), -$80(a6)
  00136C  3d6e0018ff84         move.w   $18(a6), -$7c(a6)
  001372  4ead0112             jsr      $112(a5)                        ; -> CODE 1 JT30
  001376  defc0040             adda.w   #$40, a7
  00137A  206e0008             movea.l  $8(a6), a0
  00137E  20aeffe4             move.l   -$1c(a6), (a0)
  001382  216effe80004         move.l   -$18(a6), $4(a0)
  001388  316effec0008         move.w   -$14(a6), $8(a0)
  00138E  4efa0040             jmp      loc_13D0(pc)

loc_1392:
  001392  700c                 moveq    #$c, d0

loc_1394:
  001394  4e5e                 unlk     a6
  001396  4e75                 rts
  001398  4efa0036             jmp      loc_13D0(pc)

loc_139C:
  00139C  5e80                 addq.l   #$7, d0
  00139E  0c800000000e         cmpi.l   #$e, d0
  0013A4  62ec                 bhi.b    loc_1392
  0013A6  e348                 lsl.w    #$1, d0
  0013A8  303b0006             move.w   $13b0(pc, d0.w), d0
  0013AC  4efb0002             jmp      $13b0(pc, d0.w)
  0013B0  f46e                 dc.w     $f46e
  0013B2  f572                 dc.w     $f572
  0013B4  f6c2                 dc.w     $f6c2
  0013B6  f830                 dc.w     $f830
  0013B8  f89e                 dc.w     $f89e
  0013BA  f8ca                 dc.w     $f8ca
  0013BC  f98a                 dc.w     $f98a
  0013BE  fb8a                 dc.w     $fb8a
  0013C0  fbf6                 dc.w     $fbf6
  0013C2  fc22                 dc.w     $fc22
  0013C4  fc4e                 dc.w     $fc4e
  0013C6  fc7a                 dc.w     $fc7a
  0013C8  fce6                 dc.w     $fce6
  0013CA  fe0a                 dc.w     $fe0a
  0013CC  fed6                 dc.w     $fed6
  0013CE  60c2                 bra.b    loc_1392

loc_13D0:
  0013D0  4280                 clr.l    d0
  0013D2  60c0                 bra.b    loc_1394
  0013D4  3ffe                 dc.w $3FFE
  0013D6  8000                 or.b     d0, d0
  0013D8  00000000             ori.b    #$0, d0
  0013DC  00003ffd             ori.b    #$fd, d0
  0013E0  8000                 or.b     d0, d0
  0013E2  00000000             ori.b    #$0, d0
  0013E6  0000                 ori.b    #$aa, d0
