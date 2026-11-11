; CODE 39  (2312 bytes; first jump-table entry at A5+$09F8, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT316:
  000000  4e56ff88             link.w   a6, #$ff88
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  486efff4             pea.l    -$c(a6)
  00000C  201f                 move.l   (a7)+, d0
  00000E  4281                 clr.l    d1
  000010  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000014  2d40ffe0             move.l   d0, -$20(a6)
  000018  2e2effe0             move.l   -$20(a6), d7
  00001C  6700000a             beq.w    loc_0028
  000020  202effe0             move.l   -$20(a6), d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  486efff0             pea.l    -$10(a6)
  00002C  201f                 move.l   (a7)+, d0
  00002E  7201                 moveq    #$1, d1
  000030  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000034  2d40ffe0             move.l   d0, -$20(a6)
  000038  2e2effe0             move.l   -$20(a6), d7
  00003C  67000008             beq.w    loc_0046
  000040  202effe0             move.l   -$20(a6), d0
  000044  60de                 bra.b    loc_0024

loc_0046:
  000046  206efff4             movea.l  -$c(a6), a0
  00004A  2050                 movea.l  (a0), a0
  00004C  0c280001000d         cmpi.b   #$1, $d(a0)
  000052  63000006             bls.w    loc_005A
  000056  7008                 moveq    #$8, d0
  000058  60ca                 bra.b    loc_0024

loc_005A:
  00005A  206efff0             movea.l  -$10(a6), a0
  00005E  2050                 movea.l  (a0), a0
  000060  1e28000d             move.b   $d(a0), d7
  000064  66000006             bne.w    loc_006C
  000068  7008                 moveq    #$8, d0
  00006A  60b8                 bra.b    loc_0024

loc_006C:
  00006C  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  000072  42aeffe8             clr.l    -$18(a6)
  000076  486efff4             pea.l    -$c(a6)
  00007A  201f                 move.l   (a7)+, d0
  00007C  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  000080  2d40ffe0             move.l   d0, -$20(a6)
  000084  2e2effe0             move.l   -$20(a6), d7
  000088  67000008             beq.w    loc_0092
  00008C  202effe0             move.l   -$20(a6), d0
  000090  6092                 bra.b    loc_0024

loc_0092:
  000092  2d6efff0ffe4         move.l   -$10(a6), -$1c(a6)
  000098  206efff0             movea.l  -$10(a6), a0
  00009C  2050                 movea.l  (a0), a0
  00009E  1028000c             move.b   $c(a0), d0
  0000A2  0280000000ff         andi.l   #$ff, d0
  0000A8  2d40ffbc             move.l   d0, -$44(a6)
  0000AC  4efa0020             jmp      loc_00CE(pc)

loc_00B0:
  0000B0  486efff0             pea.l    -$10(a6)
  0000B4  201f                 move.l   (a7)+, d0
  0000B6  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  0000BA  2d40ffe0             move.l   d0, -$20(a6)
  0000BE  2e2effe0             move.l   -$20(a6), d7
  0000C2  67000006             beq.w    loc_00CA
  0000C6  4efa0322             jmp      loc_03EA(pc)

loc_00CA:
  0000CA  4efa000e             jmp      loc_00DA(pc)

loc_00CE:
  0000CE  0680fffffff3         addi.l   #$fffffff3, d0
  0000D4  67da                 beq.b    loc_00B0
  0000D6  5380                 subq.l   #$1, d0
  0000D8  67d6                 beq.b    loc_00B0

loc_00DA:
  0000DA  206efff0             movea.l  -$10(a6), a0
  0000DE  2050                 movea.l  (a0), a0
  0000E0  1028000d             move.b   $d(a0), d0
  0000E4  0280000000ff         andi.l   #$ff, d0
  0000EA  2d40ffd4             move.l   d0, -$2c(a6)
  0000EE  202efff4             move.l   -$c(a6), d0
  0000F2  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0000F6  2d40ffc0             move.l   d0, -$40(a6)
  0000FA  2d40ffc4             move.l   d0, -$3c(a6)
  0000FE  2d40ffdc             move.l   d0, -$24(a6)
  000102  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)
  00010A  66000032             bne.w    loc_013E
  00010E  42aeffdc             clr.l    -$24(a6)
  000112  206efff4             movea.l  -$c(a6), a0
  000116  2050                 movea.l  (a0), a0
  000118  1e280010             move.b   $10(a0), d7
  00011C  6716                 beq.b    loc_0134
  00011E  206efff0             movea.l  -$10(a6), a0
  000122  2050                 movea.l  (a0), a0
  000124  202effd4             move.l   -$2c(a6), d0
  000128  5380                 subq.l   #$1, d0
  00012A  e588                 lsl.l    #$2, d0
  00012C  d1c0                 adda.l   d0, a0
  00012E  20280010             move.l   $10(a0), d0
  000132  6002                 bra.b    loc_0136

loc_0134:
  000134  4280                 clr.l    d0

loc_0136:
  000136  2d40ffcc             move.l   d0, -$34(a6)
  00013A  4efa0090             jmp      loc_01CC(pc)

loc_013E:
  00013E  206efff0             movea.l  -$10(a6), a0
  000142  2050                 movea.l  (a0), a0
  000144  202effd4             move.l   -$2c(a6), d0
  000148  5380                 subq.l   #$1, d0
  00014A  e588                 lsl.l    #$2, d0
  00014C  d1c0                 adda.l   d0, a0
  00014E  202effdc             move.l   -$24(a6), d0
  000152  b0a80010             cmp.l    $10(a0), d0
  000156  6700000e             beq.w    loc_0166
  00015A  2d7c00000009ffe0     move.l   #$9, -$20(a6)
  000162  4efa0286             jmp      loc_03EA(pc)

loc_0166:
  000166  206efff4             movea.l  -$c(a6), a0
  00016A  a029                 _HLock                                   ; trap $A029
  00016C  206efff4             movea.l  -$c(a6), a0
  000170  2050                 movea.l  (a0), a0
  000172  226efff4             movea.l  -$c(a6), a1
  000176  2251                 movea.l  (a1), a1
  000178  1029000d             move.b   $d(a1), d0
  00017C  e508                 lsl.b    #$2, d0
  00017E  024000ff             andi.w   #$ff, d0
  000182  02800000ffff         andi.l   #$ffff, d0
  000188  d1c0                 adda.l   d0, a0
  00018A  d1fc00000010         adda.l   #$10, a0
  000190  2d48ffb8             move.l   a0, -$48(a6)
  000194  42aeffcc             clr.l    -$34(a6)

loc_0198:
  000198  53aeffdc             subq.l   #$1, -$24(a6)
  00019C  202effdc             move.l   -$24(a6), d0
  0001A0  5280                 addq.l   #$1, d0
  0001A2  4a80                 tst.l    d0
  0001A4  67000018             beq.w    loc_01BE
  0001A8  52aeffb8             addq.l   #$1, -$48(a6)
  0001AC  206effb8             movea.l  -$48(a6), a0
  0001B0  1028ffff             move.b   -$1(a0), d0
  0001B4  4880                 ext.w    d0
  0001B6  48c0                 ext.l    d0
  0001B8  d1aeffcc             add.l    d0, -$34(a6)
  0001BC  60da                 bra.b    loc_0198

loc_01BE:
  0001BE  2d7c00000001ffdc     move.l   #$1, -$24(a6)
  0001C6  206efff4             movea.l  -$c(a6), a0
  0001CA  a02a                 _HUnlock                                 ; trap $A02A

loc_01CC:
  0001CC  2d6effccffd0         move.l   -$34(a6), -$30(a6)
  0001D2  42aeffc8             clr.l    -$38(a6)

loc_01D6:
  0001D6  202effd4             move.l   -$2c(a6), d0
  0001DA  5380                 subq.l   #$1, d0
  0001DC  b0aeffc8             cmp.l    -$38(a6), d0
  0001E0  6f000026             ble.w    loc_0208
  0001E4  206efff0             movea.l  -$10(a6), a0
  0001E8  2050                 movea.l  (a0), a0
  0001EA  202effc8             move.l   -$38(a6), d0
  0001EE  e588                 lsl.l    #$2, d0
  0001F0  d1c0                 adda.l   d0, a0
  0001F2  20280010             move.l   $10(a0), d0
  0001F6  222effd0             move.l   -$30(a6), d1
  0001FA  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0001FE  2d41ffd0             move.l   d1, -$30(a6)
  000202  52aeffc8             addq.l   #$1, -$38(a6)
  000206  60ce                 bra.b    loc_01D6

loc_0208:
  000208  2e2effd4             move.l   -$2c(a6), d7
  00020C  6600000e             bne.w    loc_021C
  000210  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  000218  4efa0018             jmp      loc_0232(pc)

loc_021C:
  00021C  206efff0             movea.l  -$10(a6), a0
  000220  2050                 movea.l  (a0), a0
  000222  202effd4             move.l   -$2c(a6), d0
  000226  5380                 subq.l   #$1, d0
  000228  e588                 lsl.l    #$2, d0
  00022A  d1c0                 adda.l   d0, a0
  00022C  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_0232:
  000232  206efff0             movea.l  -$10(a6), a0
  000236  2050                 movea.l  (a0), a0
  000238  1428000c             move.b   $c(a0), d2
  00023C  0282000000ff         andi.l   #$ff, d2
  000242  486effe8             pea.l    -$18(a6)
  000246  201f                 move.l   (a7)+, d0
  000248  4281                 clr.l    d1
  00024A  262effd4             move.l   -$2c(a6), d3
  00024E  282effd0             move.l   -$30(a6), d4
  000252  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000256  2d40ffe0             move.l   d0, -$20(a6)
  00025A  2e2effe0             move.l   -$20(a6), d7
  00025E  67000006             beq.w    loc_0266
  000262  4efa0186             jmp      loc_03EA(pc)

loc_0266:
  000266  42aeffc8             clr.l    -$38(a6)

loc_026A:
  00026A  202effd4             move.l   -$2c(a6), d0
  00026E  5380                 subq.l   #$1, d0
  000270  b0aeffc8             cmp.l    -$38(a6), d0
  000274  6f00002a             ble.w    loc_02A0
  000278  206efff0             movea.l  -$10(a6), a0
  00027C  2050                 movea.l  (a0), a0
  00027E  202effc8             move.l   -$38(a6), d0
  000282  e588                 lsl.l    #$2, d0
  000284  d1c0                 adda.l   d0, a0
  000286  226effe8             movea.l  -$18(a6), a1
  00028A  2251                 movea.l  (a1), a1
  00028C  202effc8             move.l   -$38(a6), d0
  000290  e588                 lsl.l    #$2, d0
  000292  d3c0                 adda.l   d0, a1
  000294  236800100010         move.l   $10(a0), $10(a1)
  00029A  52aeffc8             addq.l   #$1, -$38(a6)
  00029E  60ca                 bra.b    loc_026A

loc_02A0:
  0002A0  206effe8             movea.l  -$18(a6), a0
  0002A4  2050                 movea.l  (a0), a0
  0002A6  202effc8             move.l   -$38(a6), d0
  0002AA  e588                 lsl.l    #$2, d0
  0002AC  d1c0                 adda.l   d0, a0
  0002AE  216effcc0010         move.l   -$34(a6), $10(a0)
  0002B4  206efff4             movea.l  -$c(a6), a0
  0002B8  a029                 _HLock                                   ; trap $A029
  0002BA  206efff0             movea.l  -$10(a6), a0
  0002BE  a029                 _HLock                                   ; trap $A029
  0002C0  206effe8             movea.l  -$18(a6), a0
  0002C4  a029                 _HLock                                   ; trap $A029
  0002C6  206efff0             movea.l  -$10(a6), a0
  0002CA  2050                 movea.l  (a0), a0
  0002CC  1028000c             move.b   $c(a0), d0
  0002D0  024000ff             andi.w   #$ff, d0
  0002D4  41edfba2             lea.l    -$45e(a5), a0
  0002D8  02800000ffff         andi.l   #$ffff, d0
  0002DE  d1c0                 adda.l   d0, a0
  0002E0  1010                 move.b   (a0), d0
  0002E2  4880                 ext.w    d0
  0002E4  48c0                 ext.l    d0
  0002E6  2d40ffd8             move.l   d0, -$28(a6)
  0002EA  206efff4             movea.l  -$c(a6), a0
  0002EE  2050                 movea.l  (a0), a0
  0002F0  226efff4             movea.l  -$c(a6), a1
  0002F4  2251                 movea.l  (a1), a1
  0002F6  1029000d             move.b   $d(a1), d0
  0002FA  e508                 lsl.b    #$2, d0
  0002FC  024000ff             andi.w   #$ff, d0
  000300  02800000ffff         andi.l   #$ffff, d0
  000306  d1c0                 adda.l   d0, a0
  000308  d1fc00000010         adda.l   #$10, a0
  00030E  2d48ffb8             move.l   a0, -$48(a6)
  000312  206efff0             movea.l  -$10(a6), a0
  000316  2050                 movea.l  (a0), a0
  000318  226efff0             movea.l  -$10(a6), a1
  00031C  2251                 movea.l  (a1), a1
  00031E  1029000d             move.b   $d(a1), d0
  000322  e508                 lsl.b    #$2, d0
  000324  024000ff             andi.w   #$ff, d0
  000328  02800000ffff         andi.l   #$ffff, d0
  00032E  d1c0                 adda.l   d0, a0
  000330  d1fc00000010         adda.l   #$10, a0
  000336  2d48ffb4             move.l   a0, -$4c(a6)
  00033A  206effe8             movea.l  -$18(a6), a0
  00033E  2050                 movea.l  (a0), a0
  000340  226effe8             movea.l  -$18(a6), a1
  000344  2251                 movea.l  (a1), a1
  000346  1029000d             move.b   $d(a1), d0
  00034A  e508                 lsl.b    #$2, d0
  00034C  024000ff             andi.w   #$ff, d0
  000350  02800000ffff         andi.l   #$ffff, d0
  000356  d1c0                 adda.l   d0, a0
  000358  d1fc00000010         adda.l   #$10, a0
  00035E  2d48ffb0             move.l   a0, -$50(a6)
  000362  202efff0             move.l   -$10(a6), d0
  000366  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00036A  2d40ffd0             move.l   d0, -$30(a6)

loc_036E:
  00036E  53aeffd0             subq.l   #$1, -$30(a6)
  000372  202effd0             move.l   -$30(a6), d0
  000376  5280                 addq.l   #$1, d0
  000378  4a80                 tst.l    d0
  00037A  6700006e             beq.w    loc_03EA
  00037E  206effb8             movea.l  -$48(a6), a0
  000382  1e10                 move.b   (a0), d7
  000384  67000018             beq.w    loc_039E
  000388  206effb4             movea.l  -$4c(a6), a0
  00038C  226effb0             movea.l  -$50(a6), a1
  000390  202effd8             move.l   -$28(a6), d0
  000394  a02e                 _BlockMove                               ; trap $A02E
  000396  202effd8             move.l   -$28(a6), d0
  00039A  d1aeffb0             add.l    d0, -$50(a6)

loc_039E:
  00039E  202effdc             move.l   -$24(a6), d0
  0003A2  d1aeffb8             add.l    d0, -$48(a6)
  0003A6  202effd8             move.l   -$28(a6), d0
  0003AA  d1aeffb4             add.l    d0, -$4c(a6)
  0003AE  53aeffc4             subq.l   #$1, -$3c(a6)
  0003B2  2e2effc4             move.l   -$3c(a6), d7
  0003B6  66000030             bne.w    loc_03E8
  0003BA  2d6effc0ffc4         move.l   -$40(a6), -$3c(a6)
  0003C0  206efff4             movea.l  -$c(a6), a0
  0003C4  2050                 movea.l  (a0), a0
  0003C6  226efff4             movea.l  -$c(a6), a1
  0003CA  2251                 movea.l  (a1), a1
  0003CC  1029000d             move.b   $d(a1), d0
  0003D0  e508                 lsl.b    #$2, d0
  0003D2  024000ff             andi.w   #$ff, d0
  0003D6  02800000ffff         andi.l   #$ffff, d0
  0003DC  d1c0                 adda.l   d0, a0
  0003DE  d1fc00000010         adda.l   #$10, a0
  0003E4  2d48ffb8             move.l   a0, -$48(a6)

loc_03E8:
  0003E8  6084                 bra.b    loc_036E

loc_03EA:
  0003EA  206efff4             movea.l  -$c(a6), a0
  0003EE  a02a                 _HUnlock                                 ; trap $A02A
  0003F0  206efff0             movea.l  -$10(a6), a0
  0003F4  a02a                 _HUnlock                                 ; trap $A02A
  0003F6  2e2effe8             move.l   -$18(a6), d7
  0003FA  67000008             beq.w    loc_0404
  0003FE  206effe8             movea.l  -$18(a6), a0
  000402  a02a                 _HUnlock                                 ; trap $A02A

loc_0404:
  000404  206effec             movea.l  -$14(a6), a0
  000408  b1eefff4             cmpa.l   -$c(a6), a0
  00040C  6700000a             beq.w    loc_0418
  000410  202efff4             move.l   -$c(a6), d0
  000414  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0418:
  000418  2e2effe0             move.l   -$20(a6), d7
  00041C  66000076             bne.w    loc_0494
  000420  202effbc             move.l   -$44(a6), d0
  000424  4efa0046             jmp      loc_046C(pc)

loc_0428:
  000428  2d6effe8ffec         move.l   -$18(a6), -$14(a6)
  00042E  486effe8             pea.l    -$18(a6)
  000432  201f                 move.l   (a7)+, d0
  000434  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  000438  2d40ffe0             move.l   d0, -$20(a6)
  00043C  202effe8             move.l   -$18(a6), d0
  000440  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  000444  4efa003a             jmp      loc_0480(pc)

loc_0448:
  000448  2d6effe8ffec         move.l   -$18(a6), -$14(a6)
  00044E  486effe8             pea.l    -$18(a6)
  000452  201f                 move.l   (a7)+, d0
  000454  4ead05ca             jsr      $5ca(a5)                        ; -> CODE 16 JT181
  000458  2d40ffe0             move.l   d0, -$20(a6)
  00045C  202effe8             move.l   -$18(a6), d0
  000460  4ead02d2             jsr      $2d2(a5)                        ; -> CODE 5 JT86
  000464  4efa001a             jmp      loc_0480(pc)
  000468  4efa0016             jmp      loc_0480(pc)

loc_046C:
  00046C  0680fffffffc         addi.l   #$fffffffc, d0
  000472  67b4                 beq.b    loc_0428
  000474  5180                 subq.l   #$8, d0
  000476  67d0                 beq.b    loc_0448
  000478  5380                 subq.l   #$1, d0
  00047A  67ac                 beq.b    loc_0428
  00047C  5380                 subq.l   #$1, d0
  00047E  67c8                 beq.b    loc_0448

loc_0480:
  000480  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000484  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000488  202effe8             move.l   -$18(a6), d0
  00048C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000490  4efa0012             jmp      loc_04A4(pc)

loc_0494:
  000494  2e2effe8             move.l   -$18(a6), d7
  000498  6700000a             beq.w    loc_04A4
  00049C  202effe8             move.l   -$18(a6), d0
  0004A0  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_04A4:
  0004A4  202effe0             move.l   -$20(a6), d0
  0004A8  6000fb7a             bra.w    loc_0024

JT315:
  0004AC  4e56ff80             link.w   a6, #$ff80
  0004B0  2d4efffc             move.l   a6, -$4(a6)
  0004B4  486efff4             pea.l    -$c(a6)
  0004B8  201f                 move.l   (a7)+, d0
  0004BA  4281                 clr.l    d1
  0004BC  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0004C0  2d40ffe4             move.l   d0, -$1c(a6)
  0004C4  2e2effe4             move.l   -$1c(a6), d7
  0004C8  6700000a             beq.w    loc_04D4
  0004CC  202effe4             move.l   -$1c(a6), d0

loc_04D0:
  0004D0  4e5e                 unlk     a6
  0004D2  4e75                 rts

loc_04D4:
  0004D4  486efff0             pea.l    -$10(a6)
  0004D8  201f                 move.l   (a7)+, d0
  0004DA  7201                 moveq    #$1, d1
  0004DC  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0004E0  2d40ffe4             move.l   d0, -$1c(a6)
  0004E4  2e2effe4             move.l   -$1c(a6), d7
  0004E8  67000008             beq.w    loc_04F2
  0004EC  202effe4             move.l   -$1c(a6), d0
  0004F0  60de                 bra.b    loc_04D0

loc_04F2:
  0004F2  206efff4             movea.l  -$c(a6), a0
  0004F6  2050                 movea.l  (a0), a0
  0004F8  0c280001000d         cmpi.b   #$1, $d(a0)
  0004FE  63000006             bls.w    loc_0506
  000502  7008                 moveq    #$8, d0
  000504  60ca                 bra.b    loc_04D0

loc_0506:
  000506  206efff0             movea.l  -$10(a6), a0
  00050A  2050                 movea.l  (a0), a0
  00050C  1e28000d             move.b   $d(a0), d7
  000510  66000006             bne.w    loc_0518
  000514  7008                 moveq    #$8, d0
  000516  60b8                 bra.b    loc_04D0

loc_0518:
  000518  2d6efff4ffec         move.l   -$c(a6), -$14(a6)
  00051E  42aeffe8             clr.l    -$18(a6)
  000522  486efff4             pea.l    -$c(a6)
  000526  201f                 move.l   (a7)+, d0
  000528  4ead05b2             jsr      $5b2(a5)                        ; -> CODE 16 JT178
  00052C  2d40ffe4             move.l   d0, -$1c(a6)
  000530  2e2effe4             move.l   -$1c(a6), d7
  000534  67000008             beq.w    loc_053E
  000538  202effe4             move.l   -$1c(a6), d0
  00053C  6092                 bra.b    loc_04D0

loc_053E:
  00053E  206efff0             movea.l  -$10(a6), a0
  000542  2050                 movea.l  (a0), a0
  000544  1028000d             move.b   $d(a0), d0
  000548  0280000000ff         andi.l   #$ff, d0
  00054E  2d40ffd8             move.l   d0, -$28(a6)
  000552  202efff4             move.l   -$c(a6), d0
  000556  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00055A  2d40ffc4             move.l   d0, -$3c(a6)
  00055E  2d40ffc8             move.l   d0, -$38(a6)
  000562  2d40ffe0             move.l   d0, -$20(a6)
  000566  206efff4             movea.l  -$c(a6), a0
  00056A  a029                 _HLock                                   ; trap $A029
  00056C  206efff4             movea.l  -$c(a6), a0
  000570  2050                 movea.l  (a0), a0
  000572  226efff4             movea.l  -$c(a6), a1
  000576  2251                 movea.l  (a1), a1
  000578  1029000d             move.b   $d(a1), d0
  00057C  e508                 lsl.b    #$2, d0
  00057E  024000ff             andi.w   #$ff, d0
  000582  02800000ffff         andi.l   #$ffff, d0
  000588  d1c0                 adda.l   d0, a0
  00058A  d1fc00000010         adda.l   #$10, a0
  000590  2d48ffc0             move.l   a0, -$40(a6)
  000594  42aeffd0             clr.l    -$30(a6)

loc_0598:
  000598  53aeffe0             subq.l   #$1, -$20(a6)
  00059C  202effe0             move.l   -$20(a6), d0
  0005A0  5280                 addq.l   #$1, d0
  0005A2  4a80                 tst.l    d0
  0005A4  67000018             beq.w    loc_05BE
  0005A8  52aeffc0             addq.l   #$1, -$40(a6)
  0005AC  206effc0             movea.l  -$40(a6), a0
  0005B0  1028ffff             move.b   -$1(a0), d0
  0005B4  4880                 ext.w    d0
  0005B6  48c0                 ext.l    d0
  0005B8  d1aeffd0             add.l    d0, -$30(a6)
  0005BC  60da                 bra.b    loc_0598

loc_05BE:
  0005BE  2d7c00000001ffe0     move.l   #$1, -$20(a6)
  0005C6  206efff4             movea.l  -$c(a6), a0
  0005CA  a02a                 _HUnlock                                 ; trap $A02A
  0005CC  206efff0             movea.l  -$10(a6), a0
  0005D0  2050                 movea.l  (a0), a0
  0005D2  202effd8             move.l   -$28(a6), d0
  0005D6  5380                 subq.l   #$1, d0
  0005D8  e588                 lsl.l    #$2, d0
  0005DA  d1c0                 adda.l   d0, a0
  0005DC  202effd0             move.l   -$30(a6), d0
  0005E0  b0a80010             cmp.l    $10(a0), d0
  0005E4  6700000e             beq.w    loc_05F4
  0005E8  2d7c00000009ffe4     move.l   #$9, -$1c(a6)
  0005F0  4efa029c             jmp      loc_088E(pc)

loc_05F4:
  0005F4  2d6effc8ffd0         move.l   -$38(a6), -$30(a6)
  0005FA  2d6effd0ffd4         move.l   -$30(a6), -$2c(a6)
  000600  42aeffcc             clr.l    -$34(a6)

loc_0604:
  000604  202effd8             move.l   -$28(a6), d0
  000608  5380                 subq.l   #$1, d0
  00060A  b0aeffcc             cmp.l    -$34(a6), d0
  00060E  6f000026             ble.w    loc_0636
  000612  206efff0             movea.l  -$10(a6), a0
  000616  2050                 movea.l  (a0), a0
  000618  202effcc             move.l   -$34(a6), d0
  00061C  e588                 lsl.l    #$2, d0
  00061E  d1c0                 adda.l   d0, a0
  000620  20280010             move.l   $10(a0), d0
  000624  222effd4             move.l   -$2c(a6), d1
  000628  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00062C  2d41ffd4             move.l   d1, -$2c(a6)
  000630  52aeffcc             addq.l   #$1, -$34(a6)
  000634  60ce                 bra.b    loc_0604

loc_0636:
  000636  2e2effd8             move.l   -$28(a6), d7
  00063A  6600000e             bne.w    loc_064A
  00063E  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  000646  4efa0018             jmp      loc_0660(pc)

loc_064A:
  00064A  206efff0             movea.l  -$10(a6), a0
  00064E  2050                 movea.l  (a0), a0
  000650  202effd8             move.l   -$28(a6), d0
  000654  5380                 subq.l   #$1, d0
  000656  e588                 lsl.l    #$2, d0
  000658  d1c0                 adda.l   d0, a0
  00065A  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_0660:
  000660  206efff0             movea.l  -$10(a6), a0
  000664  2050                 movea.l  (a0), a0
  000666  1428000c             move.b   $c(a0), d2
  00066A  0282000000ff         andi.l   #$ff, d2
  000670  486effe8             pea.l    -$18(a6)
  000674  201f                 move.l   (a7)+, d0
  000676  4281                 clr.l    d1
  000678  262effd8             move.l   -$28(a6), d3
  00067C  282effd4             move.l   -$2c(a6), d4
  000680  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000684  2d40ffe4             move.l   d0, -$1c(a6)
  000688  2e2effe4             move.l   -$1c(a6), d7
  00068C  67000006             beq.w    loc_0694
  000690  4efa01fc             jmp      loc_088E(pc)

loc_0694:
  000694  42aeffcc             clr.l    -$34(a6)

loc_0698:
  000698  202effd8             move.l   -$28(a6), d0
  00069C  5380                 subq.l   #$1, d0
  00069E  b0aeffcc             cmp.l    -$34(a6), d0
  0006A2  6f00002a             ble.w    loc_06CE
  0006A6  206efff0             movea.l  -$10(a6), a0
  0006AA  2050                 movea.l  (a0), a0
  0006AC  202effcc             move.l   -$34(a6), d0
  0006B0  e588                 lsl.l    #$2, d0
  0006B2  d1c0                 adda.l   d0, a0
  0006B4  226effe8             movea.l  -$18(a6), a1
  0006B8  2251                 movea.l  (a1), a1
  0006BA  202effcc             move.l   -$34(a6), d0
  0006BE  e588                 lsl.l    #$2, d0
  0006C0  d3c0                 adda.l   d0, a1
  0006C2  236800100010         move.l   $10(a0), $10(a1)
  0006C8  52aeffcc             addq.l   #$1, -$34(a6)
  0006CC  60ca                 bra.b    loc_0698

loc_06CE:
  0006CE  206effe8             movea.l  -$18(a6), a0
  0006D2  2050                 movea.l  (a0), a0
  0006D4  202effcc             move.l   -$34(a6), d0
  0006D8  e588                 lsl.l    #$2, d0
  0006DA  d1c0                 adda.l   d0, a0
  0006DC  216effd00010         move.l   -$30(a6), $10(a0)
  0006E2  206efff4             movea.l  -$c(a6), a0
  0006E6  a029                 _HLock                                   ; trap $A029
  0006E8  206efff0             movea.l  -$10(a6), a0
  0006EC  a029                 _HLock                                   ; trap $A029
  0006EE  206effe8             movea.l  -$18(a6), a0
  0006F2  a029                 _HLock                                   ; trap $A029
  0006F4  206efff0             movea.l  -$10(a6), a0
  0006F8  2050                 movea.l  (a0), a0
  0006FA  1028000c             move.b   $c(a0), d0
  0006FE  024000ff             andi.w   #$ff, d0
  000702  41edfba2             lea.l    -$45e(a5), a0
  000706  02800000ffff         andi.l   #$ffff, d0
  00070C  d1c0                 adda.l   d0, a0
  00070E  1010                 move.b   (a0), d0
  000710  4880                 ext.w    d0
  000712  48c0                 ext.l    d0
  000714  2d40ffdc             move.l   d0, -$24(a6)
  000718  206efff4             movea.l  -$c(a6), a0
  00071C  2050                 movea.l  (a0), a0
  00071E  226efff4             movea.l  -$c(a6), a1
  000722  2251                 movea.l  (a1), a1
  000724  1029000d             move.b   $d(a1), d0
  000728  e508                 lsl.b    #$2, d0
  00072A  024000ff             andi.w   #$ff, d0
  00072E  02800000ffff         andi.l   #$ffff, d0
  000734  d1c0                 adda.l   d0, a0
  000736  d1fc00000010         adda.l   #$10, a0
  00073C  2d48ffc0             move.l   a0, -$40(a6)
  000740  206efff0             movea.l  -$10(a6), a0
  000744  2050                 movea.l  (a0), a0
  000746  226efff0             movea.l  -$10(a6), a1
  00074A  2251                 movea.l  (a1), a1
  00074C  1029000d             move.b   $d(a1), d0
  000750  e508                 lsl.b    #$2, d0
  000752  024000ff             andi.w   #$ff, d0
  000756  02800000ffff         andi.l   #$ffff, d0
  00075C  d1c0                 adda.l   d0, a0
  00075E  d1fc00000010         adda.l   #$10, a0
  000764  2d48ffbc             move.l   a0, -$44(a6)
  000768  206effe8             movea.l  -$18(a6), a0
  00076C  2050                 movea.l  (a0), a0
  00076E  226effe8             movea.l  -$18(a6), a1
  000772  2251                 movea.l  (a1), a1
  000774  1029000d             move.b   $d(a1), d0
  000778  e508                 lsl.b    #$2, d0
  00077A  024000ff             andi.w   #$ff, d0
  00077E  02800000ffff         andi.l   #$ffff, d0
  000784  d1c0                 adda.l   d0, a0
  000786  d1fc00000010         adda.l   #$10, a0
  00078C  2d48ffb8             move.l   a0, -$48(a6)
  000790  206efff0             movea.l  -$10(a6), a0
  000794  2050                 movea.l  (a0), a0
  000796  1028000c             move.b   $c(a0), d0
  00079A  4efa003c             jmp      loc_07D8(pc)

loc_079E:
  00079E  42aeffa8             clr.l    -$58(a6)
  0007A2  4efa004e             jmp      loc_07F2(pc)

loc_07A6:
  0007A6  2d7a0156ffac         move.l   $8fe(pc), -$54(a6)
  0007AC  2d7a0154ffb0         move.l   $902(pc), -$50(a6)
  0007B2  3d7a0152ffb4         move.w   $906(pc), -$4c(a6)
  0007B8  4efa0038             jmp      loc_07F2(pc)

loc_07BC:
  0007BC  2d7c20202020ffa8     move.l   #$20202020, -$58(a6)
  0007C4  4efa002c             jmp      loc_07F2(pc)

loc_07C8:
  0007C8  2d7c0000000cffe4     move.l   #$c, -$1c(a6)
  0007D0  4efa00bc             jmp      loc_088E(pc)
  0007D4  4efa001c             jmp      loc_07F2(pc)

loc_07D8:
  0007D8  0c000001             cmpi.b   #$1, d0
  0007DC  67de                 beq.b    loc_07BC
  0007DE  0c000002             cmpi.b   #$2, d0
  0007E2  67ba                 beq.b    loc_079E
  0007E4  0c000003             cmpi.b   #$3, d0
  0007E8  67bc                 beq.b    loc_07A6
  0007EA  0c000004             cmpi.b   #$4, d0
  0007EE  67ae                 beq.b    loc_079E
  0007F0  60d6                 bra.b    loc_07C8

loc_07F2:
  0007F2  202effe8             move.l   -$18(a6), d0
  0007F6  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0007FA  2d40ffd4             move.l   d0, -$2c(a6)

loc_07FE:
  0007FE  53aeffd4             subq.l   #$1, -$2c(a6)
  000802  202effd4             move.l   -$2c(a6), d0
  000806  5280                 addq.l   #$1, d0
  000808  4a80                 tst.l    d0
  00080A  67000082             beq.w    loc_088E
  00080E  206effc0             movea.l  -$40(a6), a0
  000812  1e10                 move.b   (a0), d7
  000814  6700001c             beq.w    loc_0832
  000818  206effbc             movea.l  -$44(a6), a0
  00081C  226effb8             movea.l  -$48(a6), a1
  000820  202effdc             move.l   -$24(a6), d0
  000824  a02e                 _BlockMove                               ; trap $A02E
  000826  202effdc             move.l   -$24(a6), d0
  00082A  d1aeffbc             add.l    d0, -$44(a6)
  00082E  4efa0010             jmp      loc_0840(pc)

loc_0832:
  000832  41eeffa8             lea.l    -$58(a6), a0
  000836  226effb8             movea.l  -$48(a6), a1
  00083A  202effdc             move.l   -$24(a6), d0
  00083E  a02e                 _BlockMove                               ; trap $A02E

loc_0840:
  000840  202effdc             move.l   -$24(a6), d0
  000844  d1aeffb8             add.l    d0, -$48(a6)
  000848  202effe0             move.l   -$20(a6), d0
  00084C  d1aeffc0             add.l    d0, -$40(a6)
  000850  53aeffc8             subq.l   #$1, -$38(a6)
  000854  2e2effc8             move.l   -$38(a6), d7
  000858  66000030             bne.w    loc_088A
  00085C  2d6effc4ffc8         move.l   -$3c(a6), -$38(a6)
  000862  206efff4             movea.l  -$c(a6), a0
  000866  2050                 movea.l  (a0), a0
  000868  226efff4             movea.l  -$c(a6), a1
  00086C  2251                 movea.l  (a1), a1
  00086E  1029000d             move.b   $d(a1), d0
  000872  e508                 lsl.b    #$2, d0
  000874  024000ff             andi.w   #$ff, d0
  000878  02800000ffff         andi.l   #$ffff, d0
  00087E  d1c0                 adda.l   d0, a0
  000880  d1fc00000010         adda.l   #$10, a0
  000886  2d48ffc0             move.l   a0, -$40(a6)

loc_088A:
  00088A  6000ff72             bra.w    loc_07FE

loc_088E:
  00088E  206efff4             movea.l  -$c(a6), a0
  000892  a02a                 _HUnlock                                 ; trap $A02A
  000894  206efff0             movea.l  -$10(a6), a0
  000898  a02a                 _HUnlock                                 ; trap $A02A
  00089A  2e2effe8             move.l   -$18(a6), d7
  00089E  67000008             beq.w    loc_08A8
  0008A2  206effe8             movea.l  -$18(a6), a0
  0008A6  a02a                 _HUnlock                                 ; trap $A02A

loc_08A8:
  0008A8  206effec             movea.l  -$14(a6), a0
  0008AC  b1eefff4             cmpa.l   -$c(a6), a0
  0008B0  6700000a             beq.w    loc_08BC
  0008B4  202efff4             move.l   -$c(a6), d0
  0008B8  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_08BC:
  0008BC  2e2effe4             move.l   -$1c(a6), d7
  0008C0  66000016             bne.w    loc_08D8
  0008C4  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0008C8  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  0008CC  202effe8             move.l   -$18(a6), d0
  0008D0  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  0008D4  4efa0012             jmp      loc_08E8(pc)

loc_08D8:
  0008D8  2e2effe8             move.l   -$18(a6), d7
  0008DC  6700000a             beq.w    loc_08E8
  0008E0  202effe8             move.l   -$18(a6), d0
  0008E4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_08E8:
  0008E8  202effe4             move.l   -$1c(a6), d0
  0008EC  6000fbe2             bra.w    loc_04D0
  0008F0  4e56ffd0             link.w   a6, #$ffd0
  0008F4  2d4efffc             move.l   a6, -$4(a6)
  0008F8  7011                 moveq    #$11, d0
  0008FA  4e5e                 unlk     a6
  0008FC  4e75                 rts
  0008FE  00000000             ori.b    #$0, d0
  000902  00000000             ori.b    #$0, d0
  000906  0000                 ori.b    #$aa, d0
