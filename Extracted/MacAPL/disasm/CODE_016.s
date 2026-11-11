; CODE 16  (9004 bytes; first jump-table entry at A5+$0558, 15 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT180:
  000000  4e56ffb0             link.w   a6, #$ffb0
  000004  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00000A  206efff4             movea.l  -$c(a6), a0
  00000E  2d50fff0             move.l   (a0), -$10(a6)
  000012  206efff0             movea.l  -$10(a6), a0
  000016  2050                 movea.l  (a0), a0
  000018  082800070004         btst.b   #$7, $4(a0)
  00001E  67000008             beq.w    loc_0028
  000022  4280                 clr.l    d0

loc_0024:
  000024  4e5e                 unlk     a6
  000026  4e75                 rts

loc_0028:
  000028  206efff0             movea.l  -$10(a6), a0
  00002C  a029                 _HLock                                   ; trap $A029
  00002E  206efff0             movea.l  -$10(a6), a0
  000032  2d50ffe8             move.l   (a0), -$18(a6)
  000036  206effe8             movea.l  -$18(a6), a0
  00003A  2010                 move.l   (a0), d0
  00003C  a122                 _NewHandle                               ; trap $A122
  00003E  2d48ffec             move.l   a0, -$14(a6)
  000042  2e2effec             move.l   -$14(a6), d7
  000046  6600000c             bne.w    loc_0054
  00004A  206efff0             movea.l  -$10(a6), a0
  00004E  a02a                 _HUnlock                                 ; trap $A02A
  000050  7003                 moveq    #$3, d0
  000052  60d0                 bra.b    loc_0024

loc_0054:
  000054  206effec             movea.l  -$14(a6), a0
  000058  a029                 _HLock                                   ; trap $A029
  00005A  206effe8             movea.l  -$18(a6), a0
  00005E  226effec             movea.l  -$14(a6), a1
  000062  2251                 movea.l  (a1), a1
  000064  246effe8             movea.l  -$18(a6), a2
  000068  2012                 move.l   (a2), d0
  00006A  a02e                 _BlockMove                               ; trap $A02E
  00006C  206efff4             movea.l  -$c(a6), a0
  000070  20aeffec             move.l   -$14(a6), (a0)
  000074  206efff0             movea.l  -$10(a6), a0
  000078  a02a                 _HUnlock                                 ; trap $A02A
  00007A  2d6effecfff0         move.l   -$14(a6), -$10(a6)
  000080  206efff0             movea.l  -$10(a6), a0
  000084  2d50ffe8             move.l   (a0), -$18(a6)
  000088  206effe8             movea.l  -$18(a6), a0
  00008C  42a80008             clr.l    $8(a0)
  000090  206effe8             movea.l  -$18(a6), a0
  000094  08e800070004         bset.b   #$7, $4(a0)
  00009A  206effe8             movea.l  -$18(a6), a0
  00009E  1028000c             move.b   $c(a0), d0
  0000A2  4efa0096             jmp      loc_013A(pc)
  0000A6  202efff0             move.l   -$10(a6), d0
  0000AA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0000AE  2d40ffdc             move.l   d0, -$24(a6)
  0000B2  206effe8             movea.l  -$18(a6), a0
  0000B6  226effe8             movea.l  -$18(a6), a1
  0000BA  1029000d             move.b   $d(a1), d0
  0000BE  e508                 lsl.b    #$2, d0
  0000C0  024000ff             andi.w   #$ff, d0
  0000C4  02800000ffff         andi.l   #$ffff, d0
  0000CA  d1c0                 adda.l   d0, a0
  0000CC  d1fc00000010         adda.l   #$10, a0
  0000D2  2d48ffd8             move.l   a0, -$28(a6)

loc_00D6:
  0000D6  53aeffdc             subq.l   #$1, -$24(a6)
  0000DA  202effdc             move.l   -$24(a6), d0
  0000DE  5280                 addq.l   #$1, d0
  0000E0  4a80                 tst.l    d0
  0000E2  6700003e             beq.w    loc_0122
  0000E6  206effd8             movea.l  -$28(a6), a0
  0000EA  2d50ffec             move.l   (a0), -$14(a6)
  0000EE  486effec             pea.l    -$14(a6)
  0000F2  201f                 move.l   (a7)+, d0
  0000F4  4ebaff0a             jsr      JT180(pc)
  0000F8  2d40ffe4             move.l   d0, -$1c(a6)
  0000FC  206effec             movea.l  -$14(a6), a0
  000100  2050                 movea.l  (a0), a0
  000102  08a800070004         bclr.b   #$7, $4(a0)
  000108  2e2effe4             move.l   -$1c(a6), d7
  00010C  67000006             beq.w    loc_0114
  000110  4efa0050             jmp      loc_0162(pc)

loc_0114:
  000114  206effd8             movea.l  -$28(a6), a0
  000118  20aeffec             move.l   -$14(a6), (a0)
  00011C  58aeffd8             addq.l   #$4, -$28(a6)
  000120  60b4                 bra.b    loc_00D6

loc_0122:
  000122  4efa003e             jmp      loc_0162(pc)
  000126  2d7c00000011ffe4     move.l   #$11, -$1c(a6)
  00012E  4efa0032             jmp      loc_0162(pc)

loc_0132:
  000132  42aeffe4             clr.l    -$1c(a6)
  000136  4efa002a             jmp      loc_0162(pc)

loc_013A:
  00013A  024000ff             andi.w   #$ff, d0
  00013E  0640fffa             addi.w   #$fffa, d0
  000142  0c400006             cmpi.w   #$6, d0
  000146  62ea                 bhi.b    loc_0132
  000148  e348                 lsl.w    #$1, d0
  00014A  303b0006             move.w   $152(pc, d0.w), d0
  00014E  4efb0002             jmp      $152(pc, d0.w)
  000152  ff54                 dc.w     $ff54
  000154  ffd4                 dc.w     $ffd4
  000156  ffd4                 dc.w     $ffd4
  000158  ffd4                 dc.w     $ffd4
  00015A  ffd4                 dc.w     $ffd4
  00015C  ffd4                 dc.w     $ffd4
  00015E  ffd4                 dc.w     $ffd4
  000160  60d0                 bra.b    loc_0132

loc_0162:
  000162  206efff0             movea.l  -$10(a6), a0
  000166  a02a                 _HUnlock                                 ; trap $A02A
  000168  202effe4             move.l   -$1c(a6), d0
  00016C  6000feb6             bra.w    loc_0024

JT179:
  000170  4e56ffb4             link.w   a6, #$ffb4
  000174  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00017A  206efff0             movea.l  -$10(a6), a0
  00017E  2050                 movea.l  (a0), a0
  000180  2d50ffe0             move.l   (a0), -$20(a6)
  000184  2e2efff4             move.l   -$c(a6), d7
  000188  67000018             beq.w    loc_01A2
  00018C  206efff4             movea.l  -$c(a6), a0
  000190  202effe0             move.l   -$20(a6), d0
  000194  a024                 _SetHandleSize                           ; trap $A024
  000196  206efff4             movea.l  -$c(a6), a0
  00019A  2d50ffdc             move.l   (a0), -$24(a6)
  00019E  4efa0044             jmp      loc_01E4(pc)

loc_01A2:
  0001A2  202effe0             move.l   -$20(a6), d0
  0001A6  a122                 _NewHandle                               ; trap $A122
  0001A8  2d48fff4             move.l   a0, -$c(a6)
  0001AC  206efff4             movea.l  -$c(a6), a0
  0001B0  2d50ffdc             move.l   (a0), -$24(a6)
  0001B4  206effdc             movea.l  -$24(a6), a0
  0001B8  42a80008             clr.l    $8(a0)
  0001BC  206effdc             movea.l  -$24(a6), a0
  0001C0  08e800070004         bset.b   #$7, $4(a0)
  0001C6  206effdc             movea.l  -$24(a6), a0
  0001CA  08a800020004         bclr.b   #$2, $4(a0)
  0001D0  206effdc             movea.l  -$24(a6), a0
  0001D4  08a800010004         bclr.b   #$1, $4(a0)
  0001DA  206effdc             movea.l  -$24(a6), a0
  0001DE  08a800000004         bclr.b   #$0, $4(a0)

loc_01E4:
  0001E4  206effdc             movea.l  -$24(a6), a0
  0001E8  2d680008ffe8         move.l   $8(a0), -$18(a6)
  0001EE  206effdc             movea.l  -$24(a6), a0
  0001F2  3d68000effec         move.w   $e(a0), -$14(a6)
  0001F8  206effdc             movea.l  -$24(a6), a0
  0001FC  082800020004         btst.b   #$2, $4(a0)
  000202  56c0                 sne.b    d0
  000204  4400                 neg.b    d0
  000206  41eeffee             lea.l    -$12(a6), a0
  00020A  3e3c0101             move.w   #$101, d7
  00020E  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000212  206effdc             movea.l  -$24(a6), a0
  000216  082800000004         btst.b   #$0, $4(a0)
  00021C  56c0                 sne.b    d0
  00021E  4400                 neg.b    d0
  000220  41eeffee             lea.l    -$12(a6), a0
  000224  3e3c0201             move.w   #$201, d7
  000228  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  00022C  206effdc             movea.l  -$24(a6), a0
  000230  082800010004         btst.b   #$1, $4(a0)
  000236  56c0                 sne.b    d0
  000238  4400                 neg.b    d0
  00023A  41eeffee             lea.l    -$12(a6), a0
  00023E  3e3c0301             move.w   #$301, d7
  000242  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000246  206effdc             movea.l  -$24(a6), a0
  00024A  082800070004         btst.b   #$7, $4(a0)
  000250  56c0                 sne.b    d0
  000252  4400                 neg.b    d0
  000254  41eeffee             lea.l    -$12(a6), a0
  000258  3e3c0001             move.w   #$1, d7
  00025C  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000260  206effdc             movea.l  -$24(a6), a0
  000264  082800040004         btst.b   #$4, $4(a0)
  00026A  56c0                 sne.b    d0
  00026C  4400                 neg.b    d0
  00026E  41eeffee             lea.l    -$12(a6), a0
  000272  3e3c0401             move.w   #$401, d7
  000276  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  00027A  206effdc             movea.l  -$24(a6), a0
  00027E  082800050004         btst.b   #$5, $4(a0)
  000284  56c0                 sne.b    d0
  000286  4400                 neg.b    d0
  000288  41eeffee             lea.l    -$12(a6), a0
  00028C  3e3c0501             move.w   #$501, d7
  000290  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000294  206efff4             movea.l  -$c(a6), a0
  000298  a029                 _HLock                                   ; trap $A029
  00029A  206efff0             movea.l  -$10(a6), a0
  00029E  a029                 _HLock                                   ; trap $A029
  0002A0  206efff0             movea.l  -$10(a6), a0
  0002A4  2050                 movea.l  (a0), a0
  0002A6  226effdc             movea.l  -$24(a6), a1
  0002AA  202effe0             move.l   -$20(a6), d0
  0002AE  a02e                 _BlockMove                               ; trap $A02E
  0002B0  206efff0             movea.l  -$10(a6), a0
  0002B4  a02a                 _HUnlock                                 ; trap $A02A
  0002B6  206efff4             movea.l  -$c(a6), a0
  0002BA  a02a                 _HUnlock                                 ; trap $A02A
  0002BC  206effdc             movea.l  -$24(a6), a0
  0002C0  216effe80008         move.l   -$18(a6), $8(a0)
  0002C6  206effdc             movea.l  -$24(a6), a0
  0002CA  316effec000e         move.w   -$14(a6), $e(a0)
  0002D0  206effdc             movea.l  -$24(a6), a0
  0002D4  082e0006ffee         btst.b   #$6, -$12(a6)
  0002DA  56c0                 sne.b    d0
  0002DC  4400                 neg.b    d0
  0002DE  5888                 addq.l   #$4, a0
  0002E0  3e3c0501             move.w   #$501, d7
  0002E4  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  0002E8  206effdc             movea.l  -$24(a6), a0
  0002EC  082e0005ffee         btst.b   #$5, -$12(a6)
  0002F2  56c0                 sne.b    d0
  0002F4  4400                 neg.b    d0
  0002F6  5888                 addq.l   #$4, a0
  0002F8  3e3c0701             move.w   #$701, d7
  0002FC  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000300  206effdc             movea.l  -$24(a6), a0
  000304  082e0004ffee         btst.b   #$4, -$12(a6)
  00030A  56c0                 sne.b    d0
  00030C  4400                 neg.b    d0
  00030E  5888                 addq.l   #$4, a0
  000310  3e3c0601             move.w   #$601, d7
  000314  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000318  206effdc             movea.l  -$24(a6), a0
  00031C  082e0007ffee         btst.b   #$7, -$12(a6)
  000322  56c0                 sne.b    d0
  000324  4400                 neg.b    d0
  000326  5888                 addq.l   #$4, a0
  000328  3e3c0001             move.w   #$1, d7
  00032C  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000330  206effdc             movea.l  -$24(a6), a0
  000334  082e0003ffee         btst.b   #$3, -$12(a6)
  00033A  56c0                 sne.b    d0
  00033C  4400                 neg.b    d0
  00033E  5888                 addq.l   #$4, a0
  000340  3e3c0301             move.w   #$301, d7
  000344  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000348  206effdc             movea.l  -$24(a6), a0
  00034C  082e0002ffee         btst.b   #$2, -$12(a6)
  000352  56c0                 sne.b    d0
  000354  4400                 neg.b    d0
  000356  5888                 addq.l   #$4, a0
  000358  3e3c0201             move.w   #$201, d7
  00035C  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  000360  2b6efff4edb8         move.l   -$c(a6), -$1248(a5)
  000366  4280                 clr.l    d0
  000368  4e5e                 unlk     a6
  00036A  4e75                 rts
  00036C  4e56ffc0             link.w   a6, #$ffc0
  000370  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000376  206efff4             movea.l  -$c(a6), a0
  00037A  2d50fff0             move.l   (a0), -$10(a6)
  00037E  206efff0             movea.l  -$10(a6), a0
  000382  2d50ffec             move.l   (a0), -$14(a6)
  000386  206effec             movea.l  -$14(a6), a0
  00038A  0c280001000c         cmpi.b   #$1, $c(a0)
  000390  66000008             bne.w    loc_039A
  000394  4280                 clr.l    d0

loc_0396:
  000396  4e5e                 unlk     a6
  000398  4e75                 rts

loc_039A:
  00039A  7011                 moveq    #$11, d0
  00039C  60f8                 bra.b    loc_0396

JT168:
  00039E  4e56ff8e             link.w   a6, #$ff8e
  0003A2  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0003A8  206efff4             movea.l  -$c(a6), a0
  0003AC  2d50fff0             move.l   (a0), -$10(a6)
  0003B0  206efff0             movea.l  -$10(a6), a0
  0003B4  2050                 movea.l  (a0), a0
  0003B6  0c280002000c         cmpi.b   #$2, $c(a0)
  0003BC  66000008             bne.w    loc_03C6
  0003C0  4280                 clr.l    d0

loc_03C2:
  0003C2  4e5e                 unlk     a6
  0003C4  4e75                 rts

loc_03C6:
  0003C6  206efff0             movea.l  -$10(a6), a0
  0003CA  a029                 _HLock                                   ; trap $A029
  0003CC  206efff0             movea.l  -$10(a6), a0
  0003D0  2d50ffe8             move.l   (a0), -$18(a6)
  0003D4  202efff0             move.l   -$10(a6), d0
  0003D8  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0003DC  2d40ffe0             move.l   d0, -$20(a6)
  0003E0  206effe8             movea.l  -$18(a6), a0
  0003E4  226effe8             movea.l  -$18(a6), a1
  0003E8  1029000d             move.b   $d(a1), d0
  0003EC  e508                 lsl.b    #$2, d0
  0003EE  024000ff             andi.w   #$ff, d0
  0003F2  02800000ffff         andi.l   #$ffff, d0
  0003F8  d1c0                 adda.l   d0, a0
  0003FA  d1fc00000010         adda.l   #$10, a0
  000400  2d48ffd8             move.l   a0, -$28(a6)
  000404  206effe8             movea.l  -$18(a6), a0
  000408  1628000d             move.b   $d(a0), d3
  00040C  0283000000ff         andi.l   #$ff, d3
  000412  486effec             pea.l    -$14(a6)
  000416  201f                 move.l   (a7)+, d0
  000418  4281                 clr.l    d1
  00041A  7402                 moveq    #$2, d2
  00041C  282effe0             move.l   -$20(a6), d4
  000420  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000424  2d40ffe4             move.l   d0, -$1c(a6)
  000428  2e2effe4             move.l   -$1c(a6), d7
  00042C  6700000e             beq.w    loc_043C
  000430  206efff0             movea.l  -$10(a6), a0
  000434  a02a                 _HUnlock                                 ; trap $A02A
  000436  202effe4             move.l   -$1c(a6), d0
  00043A  6086                 bra.b    loc_03C2

loc_043C:
  00043C  206effec             movea.l  -$14(a6), a0
  000440  2050                 movea.l  (a0), a0
  000442  08e800070004         bset.b   #$7, $4(a0)
  000448  42aeffdc             clr.l    -$24(a6)

loc_044C:
  00044C  206effe8             movea.l  -$18(a6), a0
  000450  1028000d             move.b   $d(a0), d0
  000454  0280000000ff         andi.l   #$ff, d0
  00045A  b0aeffdc             cmp.l    -$24(a6), d0
  00045E  63000028             bls.w    loc_0488
  000462  206effe8             movea.l  -$18(a6), a0
  000466  202effdc             move.l   -$24(a6), d0
  00046A  e588                 lsl.l    #$2, d0
  00046C  d1c0                 adda.l   d0, a0
  00046E  226effec             movea.l  -$14(a6), a1
  000472  2251                 movea.l  (a1), a1
  000474  202effdc             move.l   -$24(a6), d0
  000478  e588                 lsl.l    #$2, d0
  00047A  d3c0                 adda.l   d0, a1
  00047C  236800100010         move.l   $10(a0), $10(a1)
  000482  52aeffdc             addq.l   #$1, -$24(a6)
  000486  60c4                 bra.b    loc_044C

loc_0488:
  000488  206effec             movea.l  -$14(a6), a0
  00048C  a029                 _HLock                                   ; trap $A029
  00048E  206effec             movea.l  -$14(a6), a0
  000492  2050                 movea.l  (a0), a0
  000494  226effec             movea.l  -$14(a6), a1
  000498  2251                 movea.l  (a1), a1
  00049A  1029000d             move.b   $d(a1), d0
  00049E  e508                 lsl.b    #$2, d0
  0004A0  024000ff             andi.w   #$ff, d0
  0004A4  02800000ffff         andi.l   #$ffff, d0
  0004AA  d1c0                 adda.l   d0, a0
  0004AC  d1fc00000010         adda.l   #$10, a0
  0004B2  2d48ffd4             move.l   a0, -$2c(a6)
  0004B6  206effe8             movea.l  -$18(a6), a0
  0004BA  1028000c             move.b   $c(a0), d0
  0004BE  4efa01c2             jmp      loc_0682(pc)

loc_04C2:
  0004C2  41edf130             lea.l    -$ed0(a5), a0
  0004C6  302df12e             move.w   -$ed2(a5), d0
  0004CA  c1fc019a             muls.w   #$19a, d0
  0004CE  d1c0                 adda.l   d0, a0
  0004D0  2d7a1e3cff8e         move.l   $230e(pc), -$72(a6)
  0004D6  2d7a1e3aff92         move.l   $2312(pc), -$6e(a6)
  0004DC  3d7a1e38ff96         move.w   $2316(pc), -$6a(a6)
  0004E2  48680142             pea.l    $142(a0)
  0004E6  486eff8e             pea.l    -$72(a6)
  0004EA  3f3c0002             move.w   #$2, -(a7)
  0004EE  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  0004F0  2d6eff8effca         move.l   -$72(a6), -$36(a6)
  0004F6  2d6eff92ffce         move.l   -$6e(a6), -$32(a6)
  0004FC  3d6eff96ffd2         move.w   -$6a(a6), -$2e(a6)

loc_0502:
  000502  53aeffe0             subq.l   #$1, -$20(a6)
  000506  202effe0             move.l   -$20(a6), d0
  00050A  5280                 addq.l   #$1, d0
  00050C  4a80                 tst.l    d0
  00050E  670000ee             beq.w    loc_05FE
  000512  206effd8             movea.l  -$28(a6), a0
  000516  2d50ffb6             move.l   (a0), -$4a(a6)
  00051A  2d680004ffba         move.l   $4(a0), -$46(a6)
  000520  3d680008ffbe         move.w   $8(a0), -$42(a6)
  000526  487a1df0             pea.l    $2318(pc)
  00052A  486effb6             pea.l    -$4a(a6)
  00052E  3f3c000a             move.w   #$a, -(a7)
  000532  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  000534  6e1a                 bgt.b    loc_0550
  000536  41fa1de0             lea.l    $2318(pc), a0
  00053A  43eeff8e             lea.l    -$72(a6), a1
  00053E  4ead009a             jsr      $9a(a5)                         ; -> CODE 1 _NEGX (JT15)
  000542  2f09                 move.l   a1, -(a7)
  000544  486effb6             pea.l    -$4a(a6)
  000548  3f3c000a             move.w   #$a, -(a7)
  00054C  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  00054E  6406                 bcc.b    loc_0556

loc_0550:
  000550  103c0001             move.b   #$1, d0
  000554  6002                 bra.b    loc_0558

loc_0556:
  000556  4200                 clr.b    d0

loc_0558:
  000558  4a00                 tst.b    d0
  00055A  67000006             beq.w    loc_0562
  00055E  4efa010a             jmp      loc_066A(pc)

loc_0562:
  000562  486effc0             pea.l    -$40(a6)
  000566  defcfff6             adda.w   #$fff6, a7
  00056A  2d6effb6ff80         move.l   -$4a(a6), -$80(a6)
  000570  2d6effbaff84         move.l   -$46(a6), -$7c(a6)
  000576  3d6effbeff88         move.w   -$42(a6), -$78(a6)
  00057C  4ead0032             jsr      $32(a5)                         ; -> CODE 1 JT2
  000580  defc000e             adda.w   #$e, a7
  000584  defcffd8             adda.w   #$ffd8, a7
  000588  486eff8e             pea.l    -$72(a6)
  00058C  defcfff6             adda.w   #$fff6, a7
  000590  2d6effb6ff66         move.l   -$4a(a6), -$9a(a6)
  000596  2d6effbaff6a         move.l   -$46(a6), -$96(a6)
  00059C  3d6effbeff6e         move.w   -$42(a6), -$92(a6)
  0005A2  486effca             pea.l    -$36(a6)
  0005A6  486eff66             pea.l    -$9a(a6)
  0005AA  4267                 clr.w    -(a7)
  0005AC  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0005AE  2d6eff66ff58         move.l   -$9a(a6), -$a8(a6)
  0005B4  2d6eff6aff5c         move.l   -$96(a6), -$a4(a6)
  0005BA  3d6eff6eff60         move.w   -$92(a6), -$a0(a6)
  0005C0  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  0005C4  defc0036             adda.w   #$36, a7
  0005C8  486eff8e             pea.l    -$72(a6)
  0005CC  486effc0             pea.l    -$40(a6)
  0005D0  3f3c0008             move.w   #$8, -(a7)
  0005D4  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  0005D6  67000006             beq.w    loc_05DE
  0005DA  4efa008e             jmp      loc_066A(pc)

loc_05DE:
  0005DE  206effd4             movea.l  -$2c(a6), a0
  0005E2  2248                 movea.l  a0, a1
  0005E4  41eeffc0             lea.l    -$40(a6), a0
  0005E8  4ead010a             jsr      $10a(a5)                        ; -> CODE 1 _X2L (JT29)
  0005EC  2280                 move.l   d0, (a1)
  0005EE  06ae0000000affd8     addi.l   #$a, -$28(a6)
  0005F6  58aeffd4             addq.l   #$4, -$2c(a6)
  0005FA  6000ff06             bra.w    loc_0502

loc_05FE:
  0005FE  4efa00a0             jmp      loc_06A0(pc)

loc_0602:
  000602  53aeffe0             subq.l   #$1, -$20(a6)
  000606  202effe0             move.l   -$20(a6), d0
  00060A  5280                 addq.l   #$1, d0
  00060C  4a80                 tst.l    d0
  00060E  6700001c             beq.w    loc_062C
  000612  206effd8             movea.l  -$28(a6), a0
  000616  226effd4             movea.l  -$2c(a6), a1
  00061A  1010                 move.b   (a0), d0
  00061C  4880                 ext.w    d0
  00061E  48c0                 ext.l    d0
  000620  2280                 move.l   d0, (a1)
  000622  52aeffd8             addq.l   #$1, -$28(a6)
  000626  58aeffd4             addq.l   #$4, -$2c(a6)
  00062A  60d6                 bra.b    loc_0602

loc_062C:
  00062C  4efa0072             jmp      loc_06A0(pc)

loc_0630:
  000630  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  000634  42aeffdc             clr.l    -$24(a6)

loc_0638:
  000638  53aeffe0             subq.l   #$1, -$20(a6)
  00063C  202effe0             move.l   -$20(a6), d0
  000640  5280                 addq.l   #$1, d0
  000642  4a80                 tst.l    d0
  000644  67000020             beq.w    loc_0666
  000648  52aeffdc             addq.l   #$1, -$24(a6)
  00064C  222effdc             move.l   -$24(a6), d1
  000650  5381                 subq.l   #$1, d1
  000652  202effd8             move.l   -$28(a6), d0
  000656  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00065A  206effd4             movea.l  -$2c(a6), a0
  00065E  2080                 move.l   d0, (a0)
  000660  58aeffd4             addq.l   #$4, -$2c(a6)
  000664  60d2                 bra.b    loc_0638

loc_0666:
  000666  4efa0038             jmp      loc_06A0(pc)

loc_066A:
  00066A  206efff0             movea.l  -$10(a6), a0
  00066E  a02a                 _HUnlock                                 ; trap $A02A
  000670  202effec             move.l   -$14(a6), d0
  000674  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000678  700c                 moveq    #$c, d0
  00067A  6000fd46             bra.w    loc_03C2
  00067E  4efa0020             jmp      loc_06A0(pc)

loc_0682:
  000682  0c000003             cmpi.b   #$3, d0
  000686  6700fe3a             beq.w    loc_04C2
  00068A  0c000004             cmpi.b   #$4, d0
  00068E  6700ff72             beq.w    loc_0602
  000692  0c00000d             cmpi.b   #$d, d0
  000696  6798                 beq.b    loc_0630
  000698  0c00000e             cmpi.b   #$e, d0
  00069C  6792                 beq.b    loc_0630
  00069E  60ca                 bra.b    loc_066A

loc_06A0:
  0006A0  206efff0             movea.l  -$10(a6), a0
  0006A4  a02a                 _HUnlock                                 ; trap $A02A
  0006A6  206effec             movea.l  -$14(a6), a0
  0006AA  a02a                 _HUnlock                                 ; trap $A02A
  0006AC  206efff4             movea.l  -$c(a6), a0
  0006B0  20aeffec             move.l   -$14(a6), (a0)
  0006B4  202effe4             move.l   -$1c(a6), d0
  0006B8  6000fd08             bra.w    loc_03C2

JT176:
  0006BC  4e56ffc8             link.w   a6, #$ffc8
  0006C0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0006C6  206efff4             movea.l  -$c(a6), a0
  0006CA  2050                 movea.l  (a0), a0
  0006CC  2050                 movea.l  (a0), a0
  0006CE  1028000c             move.b   $c(a0), d0
  0006D2  4efa005a             jmp      loc_072E(pc)

loc_06D6:
  0006D6  42aefff0             clr.l    -$10(a6)
  0006DA  4efa0072             jmp      loc_074E(pc)

loc_06DE:
  0006DE  206efff4             movea.l  -$c(a6), a0
  0006E2  2010                 move.l   (a0), d0
  0006E4  4eba1234             jsr      JT172(pc)
  0006E8  2d40fff0             move.l   d0, -$10(a6)
  0006EC  4efa0060             jmp      loc_074E(pc)

loc_06F0:
  0006F0  202efff4             move.l   -$c(a6), d0
  0006F4  4eba005e             jsr      JT178(pc)
  0006F8  2d40fff0             move.l   d0, -$10(a6)
  0006FC  2e2efff0             move.l   -$10(a6), d7
  000700  6700000a             beq.w    loc_070C
  000704  202efff0             move.l   -$10(a6), d0

loc_0708:
  000708  4e5e                 unlk     a6
  00070A  4e75                 rts

loc_070C:
  00070C  206efff4             movea.l  -$c(a6), a0
  000710  2010                 move.l   (a0), d0
  000712  4eba1116             jsr      JT173(pc)
  000716  2d40fff0             move.l   d0, -$10(a6)
  00071A  4efa0032             jmp      loc_074E(pc)

loc_071E:
  00071E  2d7c0000000cfff0     move.l   #$c, -$10(a6)
  000726  4efa0026             jmp      loc_074E(pc)
  00072A  4efa0022             jmp      loc_074E(pc)

loc_072E:
  00072E  0c000002             cmpi.b   #$2, d0
  000732  67aa                 beq.b    loc_06DE
  000734  0c000003             cmpi.b   #$3, d0
  000738  679c                 beq.b    loc_06D6
  00073A  0c000004             cmpi.b   #$4, d0
  00073E  67cc                 beq.b    loc_070C
  000740  0c00000d             cmpi.b   #$d, d0
  000744  67aa                 beq.b    loc_06F0
  000746  0c00000e             cmpi.b   #$e, d0
  00074A  67a4                 beq.b    loc_06F0
  00074C  60d0                 bra.b    loc_071E

loc_074E:
  00074E  202efff0             move.l   -$10(a6), d0
  000752  60b4                 bra.b    loc_0708

JT178:
  000754  4e56ff8e             link.w   a6, #$ff8e
  000758  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00075E  206efff4             movea.l  -$c(a6), a0
  000762  2d50fff0             move.l   (a0), -$10(a6)
  000766  206efff0             movea.l  -$10(a6), a0
  00076A  2050                 movea.l  (a0), a0
  00076C  0c280004000c         cmpi.b   #$4, $c(a0)
  000772  66000008             bne.w    loc_077C
  000776  4280                 clr.l    d0

loc_0778:
  000778  4e5e                 unlk     a6
  00077A  4e75                 rts

loc_077C:
  00077C  206efff0             movea.l  -$10(a6), a0
  000780  a029                 _HLock                                   ; trap $A029
  000782  206efff0             movea.l  -$10(a6), a0
  000786  2d50ffe8             move.l   (a0), -$18(a6)
  00078A  202efff0             move.l   -$10(a6), d0
  00078E  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  000792  2d40ffe0             move.l   d0, -$20(a6)
  000796  206effe8             movea.l  -$18(a6), a0
  00079A  226effe8             movea.l  -$18(a6), a1
  00079E  1029000d             move.b   $d(a1), d0
  0007A2  e508                 lsl.b    #$2, d0
  0007A4  024000ff             andi.w   #$ff, d0
  0007A8  02800000ffff         andi.l   #$ffff, d0
  0007AE  d1c0                 adda.l   d0, a0
  0007B0  d1fc00000010         adda.l   #$10, a0
  0007B6  2d48ffd8             move.l   a0, -$28(a6)
  0007BA  206effe8             movea.l  -$18(a6), a0
  0007BE  1628000d             move.b   $d(a0), d3
  0007C2  0283000000ff         andi.l   #$ff, d3
  0007C8  486effec             pea.l    -$14(a6)
  0007CC  201f                 move.l   (a7)+, d0
  0007CE  4281                 clr.l    d1
  0007D0  7404                 moveq    #$4, d2
  0007D2  282effe0             move.l   -$20(a6), d4
  0007D6  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0007DA  2d40ffe4             move.l   d0, -$1c(a6)
  0007DE  2e2effe4             move.l   -$1c(a6), d7
  0007E2  6700000e             beq.w    loc_07F2
  0007E6  206efff0             movea.l  -$10(a6), a0
  0007EA  a02a                 _HUnlock                                 ; trap $A02A
  0007EC  202effe4             move.l   -$1c(a6), d0
  0007F0  6086                 bra.b    loc_0778

loc_07F2:
  0007F2  206effec             movea.l  -$14(a6), a0
  0007F6  2050                 movea.l  (a0), a0
  0007F8  08e800070004         bset.b   #$7, $4(a0)
  0007FE  42aeffdc             clr.l    -$24(a6)

loc_0802:
  000802  206effe8             movea.l  -$18(a6), a0
  000806  1028000d             move.b   $d(a0), d0
  00080A  0280000000ff         andi.l   #$ff, d0
  000810  b0aeffdc             cmp.l    -$24(a6), d0
  000814  63000028             bls.w    loc_083E
  000818  206effe8             movea.l  -$18(a6), a0
  00081C  202effdc             move.l   -$24(a6), d0
  000820  e588                 lsl.l    #$2, d0
  000822  d1c0                 adda.l   d0, a0
  000824  226effec             movea.l  -$14(a6), a1
  000828  2251                 movea.l  (a1), a1
  00082A  202effdc             move.l   -$24(a6), d0
  00082E  e588                 lsl.l    #$2, d0
  000830  d3c0                 adda.l   d0, a1
  000832  236800100010         move.l   $10(a0), $10(a1)
  000838  52aeffdc             addq.l   #$1, -$24(a6)
  00083C  60c4                 bra.b    loc_0802

loc_083E:
  00083E  206effec             movea.l  -$14(a6), a0
  000842  a029                 _HLock                                   ; trap $A029
  000844  206effec             movea.l  -$14(a6), a0
  000848  2050                 movea.l  (a0), a0
  00084A  226effec             movea.l  -$14(a6), a1
  00084E  2251                 movea.l  (a1), a1
  000850  1029000d             move.b   $d(a1), d0
  000854  e508                 lsl.b    #$2, d0
  000856  024000ff             andi.w   #$ff, d0
  00085A  02800000ffff         andi.l   #$ffff, d0
  000860  d1c0                 adda.l   d0, a0
  000862  d1fc00000010         adda.l   #$10, a0
  000868  2d48ffd4             move.l   a0, -$2c(a6)
  00086C  206effe8             movea.l  -$18(a6), a0
  000870  1028000c             move.b   $c(a0), d0
  000874  4efa01fa             jmp      loc_0A70(pc)

loc_0878:
  000878  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  00087C  42aeffdc             clr.l    -$24(a6)

loc_0880:
  000880  53aeffe0             subq.l   #$1, -$20(a6)
  000884  202effe0             move.l   -$20(a6), d0
  000888  5280                 addq.l   #$1, d0
  00088A  4a80                 tst.l    d0
  00088C  67000020             beq.w    loc_08AE
  000890  52aeffdc             addq.l   #$1, -$24(a6)
  000894  222effdc             move.l   -$24(a6), d1
  000898  5381                 subq.l   #$1, d1
  00089A  202effd8             move.l   -$28(a6), d0
  00089E  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0008A2  206effd4             movea.l  -$2c(a6), a0
  0008A6  1080                 move.b   d0, (a0)
  0008A8  52aeffd4             addq.l   #$1, -$2c(a6)
  0008AC  60d2                 bra.b    loc_0880

loc_08AE:
  0008AE  4efa01e4             jmp      loc_0A94(pc)

loc_08B2:
  0008B2  53aeffe0             subq.l   #$1, -$20(a6)
  0008B6  202effe0             move.l   -$20(a6), d0
  0008BA  5280                 addq.l   #$1, d0
  0008BC  4a80                 tst.l    d0
  0008BE  67000048             beq.w    loc_0908
  0008C2  206effd8             movea.l  -$28(a6), a0
  0008C6  2d50ffdc             move.l   (a0), -$24(a6)
  0008CA  2010                 move.l   (a0), d0
  0008CC  4efa0026             jmp      loc_08F4(pc)

loc_08D0:
  0008D0  206effd4             movea.l  -$2c(a6), a0
  0008D4  10aeffdf             move.b   -$21(a6), (a0)
  0008D8  4efa0024             jmp      loc_08FE(pc)

loc_08DC:
  0008DC  206efff0             movea.l  -$10(a6), a0
  0008E0  a02a                 _HUnlock                                 ; trap $A02A
  0008E2  202effec             move.l   -$14(a6), d0
  0008E6  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  0008EA  700c                 moveq    #$c, d0
  0008EC  6000fe8a             bra.w    loc_0778
  0008F0  4efa000c             jmp      loc_08FE(pc)

loc_08F4:
  0008F4  4a80                 tst.l    d0
  0008F6  67d8                 beq.b    loc_08D0
  0008F8  5380                 subq.l   #$1, d0
  0008FA  67d4                 beq.b    loc_08D0
  0008FC  60de                 bra.b    loc_08DC

loc_08FE:
  0008FE  58aeffd8             addq.l   #$4, -$28(a6)
  000902  52aeffd4             addq.l   #$1, -$2c(a6)
  000906  60aa                 bra.b    loc_08B2

loc_0908:
  000908  4efa018a             jmp      loc_0A94(pc)

loc_090C:
  00090C  41edf130             lea.l    -$ed0(a5), a0
  000910  302df12e             move.w   -$ed2(a5), d0
  000914  c1fc019a             muls.w   #$19a, d0
  000918  d1c0                 adda.l   d0, a0
  00091A  2d7a19f2ff8e         move.l   $230e(pc), -$72(a6)
  000920  2d7a19f0ff92         move.l   $2312(pc), -$6e(a6)
  000926  3d7a19eeff96         move.w   $2316(pc), -$6a(a6)
  00092C  48680142             pea.l    $142(a0)
  000930  486eff8e             pea.l    -$72(a6)
  000934  3f3c0002             move.w   #$2, -(a7)
  000938  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  00093A  2d6eff8effca         move.l   -$72(a6), -$36(a6)
  000940  2d6eff92ffce         move.l   -$6e(a6), -$32(a6)
  000946  3d6eff96ffd2         move.w   -$6a(a6), -$2e(a6)

loc_094C:
  00094C  53aeffe0             subq.l   #$1, -$20(a6)
  000950  202effe0             move.l   -$20(a6), d0
  000954  5280                 addq.l   #$1, d0
  000956  4a80                 tst.l    d0
  000958  670000fa             beq.w    loc_0A54
  00095C  206effd8             movea.l  -$28(a6), a0
  000960  2d50ffb6             move.l   (a0), -$4a(a6)
  000964  2d680004ffba         move.l   $4(a0), -$46(a6)
  00096A  3d680008ffbe         move.w   $8(a0), -$42(a6)
  000970  486effc0             pea.l    -$40(a6)
  000974  defcfff6             adda.w   #$fff6, a7
  000978  2d6effb6ff80         move.l   -$4a(a6), -$80(a6)
  00097E  2d6effbaff84         move.l   -$46(a6), -$7c(a6)
  000984  3d6effbeff88         move.w   -$42(a6), -$78(a6)
  00098A  4ead0032             jsr      $32(a5)                         ; -> CODE 1 JT2
  00098E  defc000e             adda.w   #$e, a7
  000992  487a198e             pea.l    $2322(pc)
  000996  486effc0             pea.l    -$40(a6)
  00099A  3f3c000a             move.w   #$a, -(a7)
  00099E  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0009A0  6510                 bcs.b    loc_09B2
  0009A2  487a196a             pea.l    $230e(pc)
  0009A6  486effc0             pea.l    -$40(a6)
  0009AA  3f3c000a             move.w   #$a, -(a7)
  0009AE  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  0009B0  6f06                 ble.b    loc_09B8

loc_09B2:
  0009B2  103c0001             move.b   #$1, d0
  0009B6  6002                 bra.b    loc_09BA

loc_09B8:
  0009B8  4200                 clr.b    d0

loc_09BA:
  0009BA  4a00                 tst.b    d0
  0009BC  6654                 bne.b    loc_0A12
  0009BE  defcffd8             adda.w   #$ffd8, a7
  0009C2  486eff8e             pea.l    -$72(a6)
  0009C6  defcfff6             adda.w   #$fff6, a7
  0009CA  2d6effb6ff66         move.l   -$4a(a6), -$9a(a6)
  0009D0  2d6effbaff6a         move.l   -$46(a6), -$96(a6)
  0009D6  3d6effbeff6e         move.w   -$42(a6), -$92(a6)
  0009DC  486effca             pea.l    -$36(a6)
  0009E0  486eff66             pea.l    -$9a(a6)
  0009E4  4267                 clr.w    -(a7)
  0009E6  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  0009E8  2d6eff66ff58         move.l   -$9a(a6), -$a8(a6)
  0009EE  2d6eff6aff5c         move.l   -$96(a6), -$a4(a6)
  0009F4  3d6eff6eff60         move.w   -$92(a6), -$a0(a6)
  0009FA  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  0009FE  defc0036             adda.w   #$36, a7
  000A02  486eff8e             pea.l    -$72(a6)
  000A06  486effc0             pea.l    -$40(a6)
  000A0A  3f3c0008             move.w   #$8, -(a7)
  000A0E  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  000A10  6706                 beq.b    loc_0A18

loc_0A12:
  000A12  103c0001             move.b   #$1, d0
  000A16  6002                 bra.b    loc_0A1A

loc_0A18:
  000A18  4200                 clr.b    d0

loc_0A1A:
  000A1A  4a00                 tst.b    d0
  000A1C  67000016             beq.w    loc_0A34
  000A20  206efff0             movea.l  -$10(a6), a0
  000A24  a02a                 _HUnlock                                 ; trap $A02A
  000A26  202effec             move.l   -$14(a6), d0
  000A2A  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  000A2E  700c                 moveq    #$c, d0
  000A30  6000fd46             bra.w    loc_0778

loc_0A34:
  000A34  206effd4             movea.l  -$2c(a6), a0
  000A38  2248                 movea.l  a0, a1
  000A3A  41eeffc0             lea.l    -$40(a6), a0
  000A3E  4ead00ba             jsr      $ba(a5)                         ; -> CODE 1 _X2C (JT19)
  000A42  1280                 move.b   d0, (a1)
  000A44  06ae0000000affd8     addi.l   #$a, -$28(a6)
  000A4C  52aeffd4             addq.l   #$1, -$2c(a6)
  000A50  6000fefa             bra.w    loc_094C

loc_0A54:
  000A54  4efa003e             jmp      loc_0A94(pc)

loc_0A58:
  000A58  2d7c00000011ffe4     move.l   #$11, -$1c(a6)
  000A60  4efa0032             jmp      loc_0A94(pc)

loc_0A64:
  000A64  2d7c0000000cffe4     move.l   #$c, -$1c(a6)
  000A6C  4efa0026             jmp      loc_0A94(pc)

loc_0A70:
  000A70  024000ff             andi.w   #$ff, d0
  000A74  0640fffe             addi.w   #$fffe, d0
  000A78  6700fe38             beq.w    loc_08B2
  000A7C  5340                 subq.w   #$1, d0
  000A7E  6700fe8c             beq.w    loc_090C
  000A82  5740                 subq.w   #$3, d0
  000A84  67d2                 beq.b    loc_0A58
  000A86  5f40                 subq.w   #$7, d0
  000A88  6700fdee             beq.w    loc_0878
  000A8C  5340                 subq.w   #$1, d0
  000A8E  6700fde8             beq.w    loc_0878
  000A92  60d0                 bra.b    loc_0A64

loc_0A94:
  000A94  206efff0             movea.l  -$10(a6), a0
  000A98  a02a                 _HUnlock                                 ; trap $A02A
  000A9A  206effec             movea.l  -$14(a6), a0
  000A9E  a02a                 _HUnlock                                 ; trap $A02A
  000AA0  206efff4             movea.l  -$c(a6), a0
  000AA4  20aeffec             move.l   -$14(a6), (a0)
  000AA8  202effe4             move.l   -$1c(a6), d0
  000AAC  6000fcca             bra.w    loc_0778

JT170:
  000AB0  4e56ff94             link.w   a6, #$ff94
  000AB4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000ABA  42aeffc8             clr.l    -$38(a6)
  000ABE  42aeffcc             clr.l    -$34(a6)
  000AC2  286efff4             movea.l  -$c(a6), a4
  000AC6  2854                 movea.l  (a4), a4
  000AC8  2054                 movea.l  (a4), a0
  000ACA  1028000c             move.b   $c(a0), d0
  000ACE  4efa0014             jmp      loc_0AE4(pc)

loc_0AD2:
  000AD2  4280                 clr.l    d0

loc_0AD4:
  000AD4  4e5e                 unlk     a6
  000AD6  4e75                 rts

loc_0AD8:
  000AD8  4efa0018             jmp      loc_0AF2(pc)

loc_0ADC:
  000ADC  700c                 moveq    #$c, d0
  000ADE  60f4                 bra.b    loc_0AD4
  000AE0  4efa0010             jmp      loc_0AF2(pc)

loc_0AE4:
  000AE4  0c000001             cmpi.b   #$1, d0
  000AE8  67ee                 beq.b    loc_0AD8
  000AEA  0c000005             cmpi.b   #$5, d0
  000AEE  67e2                 beq.b    loc_0AD2
  000AF0  60ea                 bra.b    loc_0ADC

loc_0AF2:
  000AF2  2054                 movea.l  (a4), a0
  000AF4  0c280001000d         cmpi.b   #$1, $d(a0)
  000AFA  63000006             bls.w    loc_0B02
  000AFE  7008                 moveq    #$8, d0
  000B00  60d2                 bra.b    loc_0AD4

loc_0B02:
  000B02  48e70018             movem.l  a3-a4, -(a7)
  000B06  486efff0             pea.l    -$10(a6)
  000B0A  201f                 move.l   (a7)+, d0
  000B0C  4281                 clr.l    d1
  000B0E  7405                 moveq    #$5, d2
  000B10  7601                 moveq    #$1, d3
  000B12  4284                 clr.l    d4
  000B14  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000B18  4cdf1800             movem.l  (a7)+, a3-a4
  000B1C  2d40ffe8             move.l   d0, -$18(a6)
  000B20  2e2effe8             move.l   -$18(a6), d7
  000B24  67000008             beq.w    loc_0B2E
  000B28  202effe8             move.l   -$18(a6), d0
  000B2C  60a6                 bra.b    loc_0AD4

loc_0B2E:
  000B2E  48e70018             movem.l  a3-a4, -(a7)
  000B32  206eff90             movea.l  -$70(a6), a0
  000B36  a029                 _HLock                                   ; trap $A029
  000B38  4cdf1800             movem.l  (a7)+, a3-a4
  000B3C  2654                 movea.l  (a4), a3
  000B3E  2054                 movea.l  (a4), a0
  000B40  1028000d             move.b   $d(a0), d0
  000B44  e508                 lsl.b    #$2, d0
  000B46  024000ff             andi.w   #$ff, d0
  000B4A  02800000ffff         andi.l   #$ffff, d0
  000B50  d7c0                 adda.l   d0, a3
  000B52  204b                 movea.l  a3, a0
  000B54  d1fc00000010         adda.l   #$10, a0
  000B5A  2648                 movea.l  a0, a3
  000B5C  0cae00000007ffe8     cmpi.l   #$7, -$18(a6)
  000B64  66000006             bne.w    loc_0B6C
  000B68  4efa06b2             jmp      loc_121C(pc)

loc_0B6C:
  000B6C  2e2effe8             move.l   -$18(a6), d7
  000B70  67000006             beq.w    loc_0B78
  000B74  4efa06dc             jmp      loc_1252(pc)

loc_0B78:
  000B78  204c                 movea.l  a4, a0
  000B7A  2050                 movea.l  (a0), a0
  000B7C  2254                 movea.l  (a4), a1
  000B7E  d3d0                 adda.l   (a0), a1
  000B80  2d49ffdc             move.l   a1, -$24(a6)
  000B84  42aeffd0             clr.l    -$30(a6)

loc_0B88:
  000B88  b7eeffdc             cmpa.l   -$24(a6), a3
  000B8C  65000006             bcs.w    loc_0B94
  000B90  4efa00c8             jmp      loc_0C5A(pc)

loc_0B94:
  000B94  1013                 move.b   (a3), d0
  000B96  024000ff             andi.w   #$ff, d0
  000B9A  41edfdb2             lea.l    -$24e(a5), a0
  000B9E  02800000ffff         andi.l   #$ffff, d0
  000BA4  d1c0                 adda.l   d0, a0
  000BA6  1d50ffda             move.b   (a0), -$26(a6)
  000BAA  0c2e00c7ffda         cmpi.b   #$c7, -$26(a6)
  000BB0  66000006             bne.w    loc_0BB8
  000BB4  4efa00a4             jmp      loc_0C5A(pc)

loc_0BB8:
  000BB8  102effda             move.b   -$26(a6), d0
  000BBC  024000ff             andi.w   #$ff, d0
  000BC0  41edfbb2             lea.l    -$44e(a5), a0
  000BC4  02800000ffff         andi.l   #$ffff, d0
  000BCA  e388                 lsl.l    #$1, d0
  000BCC  d1c0                 adda.l   d0, a0
  000BCE  3010                 move.w   (a0), d0
  000BD0  02800000ffff         andi.l   #$ffff, d0
  000BD6  2d40ffd4             move.l   d0, -$2c(a6)
  000BDA  202effd4             move.l   -$2c(a6), d0
  000BDE  028000000080         andi.l   #$80, d0
  000BE4  4a80                 tst.l    d0
  000BE6  67000006             beq.w    loc_0BEE
  000BEA  528b                 addq.l   #$1, a3
  000BEC  609a                 bra.b    loc_0B88

loc_0BEE:
  000BEE  0c2e003affda         cmpi.b   #$3a, -$26(a6)
  000BF4  66000034             bne.w    loc_0C2A
  000BF8  2e2effd0             move.l   -$30(a6), d7
  000BFC  6600000e             bne.w    loc_0C0C
  000C00  2d7c00000005ffe8     move.l   #$5, -$18(a6)
  000C08  4efa0648             jmp      loc_1252(pc)

loc_0C0C:
  000C0C  48e70018             movem.l  a3-a4, -(a7)
  000C10  202efff0             move.l   -$10(a6), d0
  000C14  486effda             pea.l    -$26(a6)
  000C18  221f                 move.l   (a7)+, d1
  000C1A  7401                 moveq    #$1, d2
  000C1C  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000C20  4cdf1800             movem.l  (a7)+, a3-a4
  000C24  528b                 addq.l   #$1, a3
  000C26  4efa0098             jmp      loc_0CC0(pc)

loc_0C2A:
  000C2A  2e2effd0             move.l   -$30(a6), d7
  000C2E  6600001a             bne.w    loc_0C4A
  000C32  202effd4             move.l   -$2c(a6), d0
  000C36  028000000001         andi.l   #$1, d0
  000C3C  4a80                 tst.l    d0
  000C3E  66000006             bne.w    loc_0C46
  000C42  4efa007c             jmp      loc_0CC0(pc)

loc_0C46:
  000C46  4efa0056             jmp      loc_0C9E(pc)

loc_0C4A:
  000C4A  202effd4             move.l   -$2c(a6), d0
  000C4E  028000000002         andi.l   #$2, d0
  000C54  4a80                 tst.l    d0
  000C56  66000046             bne.w    loc_0C9E

loc_0C5A:
  000C5A  2654                 movea.l  (a4), a3
  000C5C  2054                 movea.l  (a4), a0
  000C5E  1028000d             move.b   $d(a0), d0
  000C62  e508                 lsl.b    #$2, d0
  000C64  024000ff             andi.w   #$ff, d0
  000C68  02800000ffff         andi.l   #$ffff, d0
  000C6E  d7c0                 adda.l   d0, a3
  000C70  204b                 movea.l  a3, a0
  000C72  d1fc00000010         adda.l   #$10, a0
  000C78  2648                 movea.l  a0, a3
  000C7A  48e70018             movem.l  a3-a4, -(a7)
  000C7E  202efff0             move.l   -$10(a6), d0
  000C82  4281                 clr.l    d1
  000C84  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  000C88  4cdf1800             movem.l  (a7)+, a3-a4
  000C8C  2d40ffe8             move.l   d0, -$18(a6)
  000C90  206efff0             movea.l  -$10(a6), a0
  000C94  2050                 movea.l  (a0), a0
  000C96  42a80010             clr.l    $10(a0)
  000C9A  4efa0024             jmp      loc_0CC0(pc)

loc_0C9E:
  000C9E  48e70018             movem.l  a3-a4, -(a7)
  000CA2  202efff0             move.l   -$10(a6), d0
  000CA6  486effda             pea.l    -$26(a6)
  000CAA  221f                 move.l   (a7)+, d1
  000CAC  7401                 moveq    #$1, d2
  000CAE  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000CB2  4cdf1800             movem.l  (a7)+, a3-a4
  000CB6  52aeffd0             addq.l   #$1, -$30(a6)
  000CBA  528b                 addq.l   #$1, a3
  000CBC  6000feca             bra.w    loc_0B88

loc_0CC0:
  000CC0  b7eeffdc             cmpa.l   -$24(a6), a3
  000CC4  65000006             bcs.w    loc_0CCC
  000CC8  4efa0552             jmp      loc_121C(pc)

loc_0CCC:
  000CCC  1013                 move.b   (a3), d0
  000CCE  024000ff             andi.w   #$ff, d0
  000CD2  41edfdb2             lea.l    -$24e(a5), a0
  000CD6  02800000ffff         andi.l   #$ffff, d0
  000CDC  d1c0                 adda.l   d0, a0
  000CDE  1d50ffda             move.b   (a0), -$26(a6)
  000CE2  102effda             move.b   -$26(a6), d0
  000CE6  4efa0032             jmp      loc_0D1A(pc)

loc_0CEA:
  000CEA  2d7c00000005ffe8     move.l   #$5, -$18(a6)
  000CF2  4efa055e             jmp      loc_1252(pc)

loc_0CF6:
  000CF6  52aeffcc             addq.l   #$1, -$34(a6)
  000CFA  4efa003c             jmp      loc_0D38(pc)

loc_0CFE:
  000CFE  53aeffcc             subq.l   #$1, -$34(a6)
  000D02  4efa0034             jmp      loc_0D38(pc)

loc_0D06:
  000D06  52aeffc8             addq.l   #$1, -$38(a6)
  000D0A  4efa002c             jmp      loc_0D38(pc)

loc_0D0E:
  000D0E  53aeffc8             subq.l   #$1, -$38(a6)
  000D12  4efa0024             jmp      loc_0D38(pc)
  000D16  4efa0020             jmp      loc_0D38(pc)

loc_0D1A:
  000D1A  0c000028             cmpi.b   #$28, d0
  000D1E  67d6                 beq.b    loc_0CF6
  000D20  0c000029             cmpi.b   #$29, d0
  000D24  67d8                 beq.b    loc_0CFE
  000D26  0c00003a             cmpi.b   #$3a, d0
  000D2A  67be                 beq.b    loc_0CEA
  000D2C  0c00005b             cmpi.b   #$5b, d0
  000D30  67d4                 beq.b    loc_0D06
  000D32  0c00005d             cmpi.b   #$5d, d0
  000D36  67d6                 beq.b    loc_0D0E

loc_0D38:
  000D38  102effda             move.b   -$26(a6), d0
  000D3C  024000ff             andi.w   #$ff, d0
  000D40  41edfbb2             lea.l    -$44e(a5), a0
  000D44  02800000ffff         andi.l   #$ffff, d0
  000D4A  e388                 lsl.l    #$1, d0
  000D4C  d1c0                 adda.l   d0, a0
  000D4E  3010                 move.w   (a0), d0
  000D50  02800000ffff         andi.l   #$ffff, d0
  000D56  2d40ffd4             move.l   d0, -$2c(a6)
  000D5A  202effd4             move.l   -$2c(a6), d0
  000D5E  028000000080         andi.l   #$80, d0
  000D64  4a80                 tst.l    d0
  000D66  67000008             beq.w    loc_0D70
  000D6A  528b                 addq.l   #$1, a3
  000D6C  6000ff52             bra.w    loc_0CC0

loc_0D70:
  000D70  202effd4             move.l   -$2c(a6), d0
  000D74  028000005070         andi.l   #$5070, d0
  000D7A  4a80                 tst.l    d0
  000D7C  67000020             beq.w    loc_0D9E

loc_0D80:
  000D80  48e70018             movem.l  a3-a4, -(a7)
  000D84  202efff0             move.l   -$10(a6), d0
  000D88  486effda             pea.l    -$26(a6)
  000D8C  221f                 move.l   (a7)+, d1
  000D8E  7401                 moveq    #$1, d2
  000D90  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000D94  4cdf1800             movem.l  (a7)+, a3-a4
  000D98  528b                 addq.l   #$1, a3
  000D9A  6000ff24             bra.w    loc_0CC0

loc_0D9E:
  000D9E  202effd4             move.l   -$2c(a6), d0
  000DA2  028000000001         andi.l   #$1, d0
  000DA8  4a80                 tst.l    d0
  000DAA  6700009e             beq.w    loc_0E4A
  000DAE  48e70018             movem.l  a3-a4, -(a7)
  000DB2  202efff0             move.l   -$10(a6), d0
  000DB6  41fa154e             lea.l    $2306(pc), a0
  000DBA  2208                 move.l   a0, d1
  000DBC  7401                 moveq    #$1, d2
  000DBE  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000DC2  4cdf1800             movem.l  (a7)+, a3-a4

loc_0DC6:
  000DC6  48e70018             movem.l  a3-a4, -(a7)
  000DCA  202efff0             move.l   -$10(a6), d0
  000DCE  486effda             pea.l    -$26(a6)
  000DD2  221f                 move.l   (a7)+, d1
  000DD4  7401                 moveq    #$1, d2
  000DD6  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000DDA  4cdf1800             movem.l  (a7)+, a3-a4
  000DDE  528b                 addq.l   #$1, a3
  000DE0  1013                 move.b   (a3), d0
  000DE2  024000ff             andi.w   #$ff, d0
  000DE6  41edfdb2             lea.l    -$24e(a5), a0
  000DEA  02800000ffff         andi.l   #$ffff, d0
  000DF0  d1c0                 adda.l   d0, a0
  000DF2  1d50ffda             move.b   (a0), -$26(a6)
  000DF6  1013                 move.b   (a3), d0
  000DF8  024000ff             andi.w   #$ff, d0
  000DFC  41edfbb2             lea.l    -$44e(a5), a0
  000E00  02800000ffff         andi.l   #$ffff, d0
  000E06  e388                 lsl.l    #$1, d0
  000E08  d1c0                 adda.l   d0, a0
  000E0A  3010                 move.w   (a0), d0
  000E0C  02400002             andi.w   #$2, d0
  000E10  4a40                 tst.w    d0
  000E12  6706                 beq.b    loc_0E1A
  000E14  b7eeffdc             cmpa.l   -$24(a6), a3
  000E18  6506                 bcs.b    loc_0E20

loc_0E1A:
  000E1A  103c0001             move.b   #$1, d0
  000E1E  6002                 bra.b    loc_0E22

loc_0E20:
  000E20  4200                 clr.b    d0

loc_0E22:
  000E22  4a00                 tst.b    d0
  000E24  6700001e             beq.w    loc_0E44
  000E28  48e70018             movem.l  a3-a4, -(a7)
  000E2C  202efff0             move.l   -$10(a6), d0
  000E30  41fa14d4             lea.l    $2306(pc), a0
  000E34  2208                 move.l   a0, d1
  000E36  7401                 moveq    #$1, d2
  000E38  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000E3C  4cdf1800             movem.l  (a7)+, a3-a4
  000E40  4efa0004             jmp      loc_0E46(pc)

loc_0E44:
  000E44  6080                 bra.b    loc_0DC6

loc_0E46:
  000E46  6000fe78             bra.w    loc_0CC0

loc_0E4A:
  000E4A  0c2e002effda         cmpi.b   #$2e, -$26(a6)
  000E50  66000042             bne.w    loc_0E94
  000E54  102b0001             move.b   $1(a3), d0
  000E58  024000ff             andi.w   #$ff, d0
  000E5C  41edfbb2             lea.l    -$44e(a5), a0
  000E60  02800000ffff         andi.l   #$ffff, d0
  000E66  e388                 lsl.l    #$1, d0
  000E68  d1c0                 adda.l   d0, a0
  000E6A  3010                 move.w   (a0), d0
  000E6C  02400008             andi.w   #$8, d0
  000E70  4a40                 tst.w    d0
  000E72  670a                 beq.b    loc_0E7E
  000E74  204b                 movea.l  a3, a0
  000E76  5288                 addq.l   #$1, a0
  000E78  b1eeffdc             cmpa.l   -$24(a6), a0
  000E7C  6506                 bcs.b    loc_0E84

loc_0E7E:
  000E7E  103c0001             move.b   #$1, d0
  000E82  6002                 bra.b    loc_0E86

loc_0E84:
  000E84  4200                 clr.b    d0

loc_0E86:
  000E86  4a00                 tst.b    d0
  000E88  67000006             beq.w    loc_0E90
  000E8C  6000fef2             bra.w    loc_0D80

loc_0E90:
  000E90  4efa0012             jmp      loc_0EA4(pc)

loc_0E94:
  000E94  202effd4             move.l   -$2c(a6), d0
  000E98  028000000004         andi.l   #$4, d0
  000E9E  4a80                 tst.l    d0
  000EA0  67000122             beq.w    loc_0FC4

loc_0EA4:
  000EA4  206efff0             movea.l  -$10(a6), a0
  000EA8  2050                 movea.l  (a0), a0
  000EAA  2010                 move.l   (a0), d0
  000EAC  028000000001         andi.l   #$1, d0
  000EB2  4a80                 tst.l    d0
  000EB4  6600001a             bne.w    loc_0ED0
  000EB8  48e70018             movem.l  a3-a4, -(a7)
  000EBC  202efff0             move.l   -$10(a6), d0
  000EC0  41fa1446             lea.l    $2308(pc), a0
  000EC4  2208                 move.l   a0, d1
  000EC6  7401                 moveq    #$1, d2
  000EC8  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000ECC  4cdf1800             movem.l  (a7)+, a3-a4

loc_0ED0:
  000ED0  48e70018             movem.l  a3-a4, -(a7)
  000ED4  202efff0             move.l   -$10(a6), d0
  000ED8  41fa1430             lea.l    $230a(pc), a0
  000EDC  2208                 move.l   a0, d1
  000EDE  7401                 moveq    #$1, d2
  000EE0  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000EE4  4cdf1800             movem.l  (a7)+, a3-a4
  000EE8  2d4bffe0             move.l   a3, -$20(a6)
  000EEC  2d7c00000001ffd0     move.l   #$1, -$30(a6)

loc_0EF4:
  000EF4  528b                 addq.l   #$1, a3
  000EF6  1013                 move.b   (a3), d0
  000EF8  024000ff             andi.w   #$ff, d0
  000EFC  41edfdb2             lea.l    -$24e(a5), a0
  000F00  02800000ffff         andi.l   #$ffff, d0
  000F06  d1c0                 adda.l   d0, a0
  000F08  1d50ffda             move.b   (a0), -$26(a6)
  000F0C  1013                 move.b   (a3), d0
  000F0E  024000ff             andi.w   #$ff, d0
  000F12  41edfbb2             lea.l    -$44e(a5), a0
  000F16  02800000ffff         andi.l   #$ffff, d0
  000F1C  e388                 lsl.l    #$1, d0
  000F1E  d1c0                 adda.l   d0, a0
  000F20  3010                 move.w   (a0), d0
  000F22  02400008             andi.w   #$8, d0
  000F26  4a40                 tst.w    d0
  000F28  6706                 beq.b    loc_0F30
  000F2A  b7eeffdc             cmpa.l   -$24(a6), a3
  000F2E  6506                 bcs.b    loc_0F36

loc_0F30:
  000F30  103c0001             move.b   #$1, d0
  000F34  6002                 bra.b    loc_0F38

loc_0F36:
  000F36  4200                 clr.b    d0

loc_0F38:
  000F38  4a00                 tst.b    d0
  000F3A  6700007c             beq.w    loc_0FB8
  000F3E  48e70018             movem.l  a3-a4, -(a7)
  000F42  202effe0             move.l   -$20(a6), d0
  000F46  222effd0             move.l   -$30(a6), d1
  000F4A  4eba032c             jsr      sub_1278(pc)
  000F4E  4cdf1800             movem.l  (a7)+, a3-a4
  000F52  2d40ffe8             move.l   d0, -$18(a6)
  000F56  2e2effe8             move.l   -$18(a6), d7
  000F5A  67000006             beq.w    loc_0F62
  000F5E  4efa02f2             jmp      loc_1252(pc)

loc_0F62:
  000F62  48e70018             movem.l  a3-a4, -(a7)
  000F66  486effc4             pea.l    -$3c(a6)
  000F6A  201f                 move.l   (a7)+, d0
  000F6C  4ead02b2             jsr      $2b2(a5)                        ; -> CODE 5 JT82
  000F70  4cdf1800             movem.l  (a7)+, a3-a4
  000F74  2d40ffe8             move.l   d0, -$18(a6)
  000F78  48e70018             movem.l  a3-a4, -(a7)
  000F7C  202efff0             move.l   -$10(a6), d0
  000F80  486effc4             pea.l    -$3c(a6)
  000F84  221f                 move.l   (a7)+, d1
  000F86  7404                 moveq    #$4, d2
  000F88  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000F8C  4cdf1800             movem.l  (a7)+, a3-a4
  000F90  206effc4             movea.l  -$3c(a6), a0
  000F94  2050                 movea.l  (a0), a0
  000F96  08a800070004         bclr.b   #$7, $4(a0)
  000F9C  48e70018             movem.l  a3-a4, -(a7)
  000FA0  202efff0             move.l   -$10(a6), d0
  000FA4  41fa1364             lea.l    $230a(pc), a0
  000FA8  2208                 move.l   a0, d1
  000FAA  7401                 moveq    #$1, d2
  000FAC  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000FB0  4cdf1800             movem.l  (a7)+, a3-a4
  000FB4  4efa000a             jmp      loc_0FC0(pc)

loc_0FB8:
  000FB8  52aeffd0             addq.l   #$1, -$30(a6)
  000FBC  6000ff36             bra.w    loc_0EF4

loc_0FC0:
  000FC0  6000fcfe             bra.w    loc_0CC0

loc_0FC4:
  000FC4  0c2e0027ffda         cmpi.b   #$27, -$26(a6)
  000FCA  660001b2             bne.w    loc_117E
  000FCE  206efff0             movea.l  -$10(a6), a0
  000FD2  2050                 movea.l  (a0), a0
  000FD4  2010                 move.l   (a0), d0
  000FD6  028000000001         andi.l   #$1, d0
  000FDC  4a80                 tst.l    d0
  000FDE  6600001a             bne.w    loc_0FFA
  000FE2  48e70018             movem.l  a3-a4, -(a7)
  000FE6  202efff0             move.l   -$10(a6), d0
  000FEA  41fa131c             lea.l    $2308(pc), a0
  000FEE  2208                 move.l   a0, d1
  000FF0  7401                 moveq    #$1, d2
  000FF2  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  000FF6  4cdf1800             movem.l  (a7)+, a3-a4

loc_0FFA:
  000FFA  2d4bffe0             move.l   a3, -$20(a6)
  000FFE  42aeffd0             clr.l    -$30(a6)

loc_1002:
  001002  528b                 addq.l   #$1, a3
  001004  b7eeffdc             cmpa.l   -$24(a6), a3
  001008  6500000e             bcs.w    loc_1018
  00100C  2d7c00000006ffe8     move.l   #$6, -$18(a6)
  001014  4efa023c             jmp      loc_1252(pc)

loc_1018:
  001018  1013                 move.b   (a3), d0
  00101A  024000ff             andi.w   #$ff, d0
  00101E  41edfdb2             lea.l    -$24e(a5), a0
  001022  02800000ffff         andi.l   #$ffff, d0
  001028  d1c0                 adda.l   d0, a0
  00102A  1d50ffda             move.b   (a0), -$26(a6)
  00102E  0c2e0027ffda         cmpi.b   #$27, -$26(a6)
  001034  6600013c             bne.w    loc_1172
  001038  528b                 addq.l   #$1, a3
  00103A  1013                 move.b   (a3), d0
  00103C  024000ff             andi.w   #$ff, d0
  001040  41edfdb2             lea.l    -$24e(a5), a0
  001044  02800000ffff         andi.l   #$ffff, d0
  00104A  d1c0                 adda.l   d0, a0
  00104C  1d50ffda             move.b   (a0), -$26(a6)
  001050  0c2e0027ffda         cmpi.b   #$27, -$26(a6)
  001056  66000008             bne.w    loc_1060
  00105A  52aeffd0             addq.l   #$1, -$30(a6)
  00105E  60a2                 bra.b    loc_1002

loc_1060:
  001060  48e70018             movem.l  a3-a4, -(a7)
  001064  0cae00000001ffd0     cmpi.l   #$1, -$30(a6)
  00106C  6604                 bne.b    loc_1072
  00106E  4203                 clr.b    d3
  001070  6004                 bra.b    loc_1076

loc_1072:
  001072  163c0001             move.b   #$1, d3

loc_1076:
  001076  4883                 ext.w    d3
  001078  48c3                 ext.l    d3
  00107A  486effc4             pea.l    -$3c(a6)
  00107E  201f                 move.l   (a7)+, d0
  001080  4281                 clr.l    d1
  001082  7401                 moveq    #$1, d2
  001084  282effd0             move.l   -$30(a6), d4
  001088  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00108C  4cdf1800             movem.l  (a7)+, a3-a4
  001090  2d40ffe8             move.l   d0, -$18(a6)
  001094  2e2effe8             move.l   -$18(a6), d7
  001098  67000006             beq.w    loc_10A0
  00109C  4efa01b4             jmp      loc_1252(pc)

loc_10A0:
  0010A0  0cae00000001ffd0     cmpi.l   #$1, -$30(a6)
  0010A8  6700000e             beq.w    loc_10B8
  0010AC  206effc4             movea.l  -$3c(a6), a0
  0010B0  2050                 movea.l  (a0), a0
  0010B2  216effd00010         move.l   -$30(a6), $10(a0)

loc_10B8:
  0010B8  206effc4             movea.l  -$3c(a6), a0
  0010BC  2050                 movea.l  (a0), a0
  0010BE  08a800070004         bclr.b   #$7, $4(a0)
  0010C4  48e70018             movem.l  a3-a4, -(a7)
  0010C8  206effc4             movea.l  -$3c(a6), a0
  0010CC  a029                 _HLock                                   ; trap $A029
  0010CE  4cdf1800             movem.l  (a7)+, a3-a4
  0010D2  48e70018             movem.l  a3-a4, -(a7)
  0010D6  206effe0             movea.l  -$20(a6), a0
  0010DA  5288                 addq.l   #$1, a0
  0010DC  226effc4             movea.l  -$3c(a6), a1
  0010E0  2251                 movea.l  (a1), a1
  0010E2  246effc4             movea.l  -$3c(a6), a2
  0010E6  2452                 movea.l  (a2), a2
  0010E8  102a000d             move.b   $d(a2), d0
  0010EC  e508                 lsl.b    #$2, d0
  0010EE  024000ff             andi.w   #$ff, d0
  0010F2  02800000ffff         andi.l   #$ffff, d0
  0010F8  d3c0                 adda.l   d0, a1
  0010FA  d3fc00000010         adda.l   #$10, a1
  001100  202effd0             move.l   -$30(a6), d0
  001104  a02e                 _BlockMove                               ; trap $A02E
  001106  4cdf1800             movem.l  (a7)+, a3-a4
  00110A  48e70018             movem.l  a3-a4, -(a7)
  00110E  206effc4             movea.l  -$3c(a6), a0
  001112  a02a                 _HUnlock                                 ; trap $A02A
  001114  4cdf1800             movem.l  (a7)+, a3-a4
  001118  202effc4             move.l   -$3c(a6), d0
  00111C  0280007fffff         andi.l   #$7fffff, d0
  001122  2d40ffbc             move.l   d0, -$44(a6)
  001126  48e70018             movem.l  a3-a4, -(a7)
  00112A  202efff0             move.l   -$10(a6), d0
  00112E  41fa11da             lea.l    $230a(pc), a0
  001132  2208                 move.l   a0, d1
  001134  7401                 moveq    #$1, d2
  001136  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00113A  4cdf1800             movem.l  (a7)+, a3-a4
  00113E  48e70018             movem.l  a3-a4, -(a7)
  001142  202efff0             move.l   -$10(a6), d0
  001146  486effbc             pea.l    -$44(a6)
  00114A  221f                 move.l   (a7)+, d1
  00114C  7404                 moveq    #$4, d2
  00114E  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  001152  4cdf1800             movem.l  (a7)+, a3-a4
  001156  48e70018             movem.l  a3-a4, -(a7)
  00115A  202efff0             move.l   -$10(a6), d0
  00115E  41fa11aa             lea.l    $230a(pc), a0
  001162  2208                 move.l   a0, d1
  001164  7401                 moveq    #$1, d2
  001166  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00116A  4cdf1800             movem.l  (a7)+, a3-a4
  00116E  4efa000a             jmp      loc_117A(pc)

loc_1172:
  001172  52aeffd0             addq.l   #$1, -$30(a6)
  001176  6000fe8a             bra.w    loc_1002

loc_117A:
  00117A  6000fb44             bra.w    loc_0CC0

loc_117E:
  00117E  0c2e00c7ffda         cmpi.b   #$c7, -$26(a6)
  001184  6600008a             bne.w    loc_1210
  001188  48e70018             movem.l  a3-a4, -(a7)
  00118C  202efff0             move.l   -$10(a6), d0
  001190  41fa117a             lea.l    $230c(pc), a0
  001194  2208                 move.l   a0, d1
  001196  7401                 moveq    #$1, d2
  001198  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  00119C  4cdf1800             movem.l  (a7)+, a3-a4

loc_11A0:
  0011A0  528b                 addq.l   #$1, a3
  0011A2  1013                 move.b   (a3), d0
  0011A4  024000ff             andi.w   #$ff, d0
  0011A8  41edfdb2             lea.l    -$24e(a5), a0
  0011AC  02800000ffff         andi.l   #$ffff, d0
  0011B2  d1c0                 adda.l   d0, a0
  0011B4  1d50ffda             move.b   (a0), -$26(a6)
  0011B8  b7eeffdc             cmpa.l   -$24(a6), a3
  0011BC  6408                 bcc.b    loc_11C6
  0011BE  0c2e00c7ffda         cmpi.b   #$c7, -$26(a6)
  0011C4  6606                 bne.b    loc_11CC

loc_11C6:
  0011C6  103c0001             move.b   #$1, d0
  0011CA  6002                 bra.b    loc_11CE

loc_11CC:
  0011CC  4200                 clr.b    d0

loc_11CE:
  0011CE  4a00                 tst.b    d0
  0011D0  67000020             beq.w    loc_11F2
  0011D4  48e70018             movem.l  a3-a4, -(a7)
  0011D8  202efff0             move.l   -$10(a6), d0
  0011DC  41fa112e             lea.l    $230c(pc), a0
  0011E0  2208                 move.l   a0, d1
  0011E2  7401                 moveq    #$1, d2
  0011E4  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  0011E8  4cdf1800             movem.l  (a7)+, a3-a4
  0011EC  528b                 addq.l   #$1, a3
  0011EE  4efa001c             jmp      loc_120C(pc)

loc_11F2:
  0011F2  48e70018             movem.l  a3-a4, -(a7)
  0011F6  202efff0             move.l   -$10(a6), d0
  0011FA  486effda             pea.l    -$26(a6)
  0011FE  221f                 move.l   (a7)+, d1
  001200  7401                 moveq    #$1, d2
  001202  4ead0212             jsr      $212(a5)                        ; -> CODE 5 JT62
  001206  4cdf1800             movem.l  (a7)+, a3-a4
  00120A  6094                 bra.b    loc_11A0

loc_120C:
  00120C  6000fab2             bra.w    loc_0CC0

loc_1210:
  001210  2d7c00000016ffe8     move.l   #$16, -$18(a6)
  001218  4efa0038             jmp      loc_1252(pc)

loc_121C:
  00121C  48e70018             movem.l  a3-a4, -(a7)
  001220  206eff90             movea.l  -$70(a6), a0
  001224  a02a                 _HUnlock                                 ; trap $A02A
  001226  4cdf1800             movem.l  (a7)+, a3-a4
  00122A  202effcc             move.l   -$34(a6), d0
  00122E  d0aeffc8             add.l    -$38(a6), d0
  001232  4a80                 tst.l    d0
  001234  6700000e             beq.w    loc_1244
  001238  2d7c00000006ffe8     move.l   #$6, -$18(a6)
  001240  4efa0010             jmp      loc_1252(pc)

loc_1244:
  001244  206efff4             movea.l  -$c(a6), a0
  001248  20aefff0             move.l   -$10(a6), (a0)
  00124C  4280                 clr.l    d0
  00124E  6000f884             bra.w    loc_0AD4

loc_1252:
  001252  48e70018             movem.l  a3-a4, -(a7)
  001256  206eff90             movea.l  -$70(a6), a0
  00125A  a02a                 _HUnlock                                 ; trap $A02A
  00125C  4cdf1800             movem.l  (a7)+, a3-a4
  001260  48e70018             movem.l  a3-a4, -(a7)
  001264  202efff0             move.l   -$10(a6), d0
  001268  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  00126C  4cdf1800             movem.l  (a7)+, a3-a4
  001270  202effe8             move.l   -$18(a6), d0
  001274  6000f85e             bra.w    loc_0AD4

sub_1278:
  001278  4e56ff54             link.w   a6, #$ff54
  00127C  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  001282  422eff7e             clr.b    -$82(a6)
  001286  1d7cffffff7c         move.b   #$ff, -$84(a6)
  00128C  42aeffdc             clr.l    -$24(a6)
  001290  42aeffe0             clr.l    -$20(a6)

loc_1294:
  001294  202effe0             move.l   -$20(a6), d0
  001298  b0aefff4             cmp.l    -$c(a6), d0
  00129C  6c0000ae             bge.w    loc_134C
  0012A0  206efff0             movea.l  -$10(a6), a0
  0012A4  d1eeffe0             adda.l   -$20(a6), a0
  0012A8  1d50ffaa             move.b   (a0), -$56(a6)
  0012AC  0c2e002effaa         cmpi.b   #$2e, -$56(a6)
  0012B2  6706                 beq.b    loc_12BA
  0012B4  0c2e0065ffaa         cmpi.b   #$65, -$56(a6)

loc_12BA:
  0012BA  6706                 beq.b    loc_12C2
  0012BC  0c2e0045ffaa         cmpi.b   #$45, -$56(a6)

loc_12C2:
  0012C2  66000008             bne.w    loc_12CC
  0012C6  1d7cffffff7e         move.b   #$ff, -$82(a6)

loc_12CC:
  0012CC  1e2eff7c             move.b   -$84(a6), d7
  0012D0  67000034             beq.w    loc_1306
  0012D4  102effaa             move.b   -$56(a6), d0
  0012D8  024000ff             andi.w   #$ff, d0
  0012DC  41edfbb2             lea.l    -$44e(a5), a0
  0012E0  02800000ffff         andi.l   #$ffff, d0
  0012E6  e388                 lsl.l    #$1, d0
  0012E8  d1c0                 adda.l   d0, a0
  0012EA  3010                 move.w   (a0), d0
  0012EC  02400080             andi.w   #$80, d0
  0012F0  4a40                 tst.w    d0
  0012F2  6600000e             bne.w    loc_1302
  0012F6  52aeffdc             addq.l   #$1, -$24(a6)
  0012FA  422eff7c             clr.b    -$84(a6)
  0012FE  42aeffd8             clr.l    -$28(a6)

loc_1302:
  001302  4efa0040             jmp      loc_1344(pc)

loc_1306:
  001306  102effaa             move.b   -$56(a6), d0
  00130A  024000ff             andi.w   #$ff, d0
  00130E  41edfbb2             lea.l    -$44e(a5), a0
  001312  02800000ffff         andi.l   #$ffff, d0
  001318  e388                 lsl.l    #$1, d0
  00131A  d1c0                 adda.l   d0, a0
  00131C  3010                 move.w   (a0), d0
  00131E  02400080             andi.w   #$80, d0
  001322  4a40                 tst.w    d0
  001324  67000008             beq.w    loc_132E
  001328  1d7cffffff7c         move.b   #$ff, -$84(a6)

loc_132E:
  00132E  52aeffd8             addq.l   #$1, -$28(a6)
  001332  0cae00000008ffd8     cmpi.l   #$8, -$28(a6)
  00133A  6f000008             ble.w    loc_1344
  00133E  1d7cffffff7e         move.b   #$ff, -$82(a6)

loc_1344:
  001344  52aeffe0             addq.l   #$1, -$20(a6)
  001348  6000ff4a             bra.w    loc_1294

loc_134C:
  00134C  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)
  001354  6f06                 ble.b    loc_135C
  001356  163c0001             move.b   #$1, d3
  00135A  6002                 bra.b    loc_135E

loc_135C:
  00135C  4203                 clr.b    d3

loc_135E:
  00135E  4883                 ext.w    d3
  001360  48c3                 ext.l    d3
  001362  1e2eff7e             move.b   -$82(a6), d7
  001366  6706                 beq.b    loc_136E
  001368  143c0003             move.b   #$3, d2
  00136C  6004                 bra.b    loc_1372

loc_136E:
  00136E  143c0002             move.b   #$2, d2

loc_1372:
  001372  4882                 ext.w    d2
  001374  48c2                 ext.l    d2
  001376  486effec             pea.l    -$14(a6)
  00137A  201f                 move.l   (a7)+, d0
  00137C  4281                 clr.l    d1
  00137E  282effdc             move.l   -$24(a6), d4
  001382  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001386  2d40ffe4             move.l   d0, -$1c(a6)
  00138A  0cae00000001ffdc     cmpi.l   #$1, -$24(a6)
  001392  6f00000e             ble.w    loc_13A2
  001396  206effec             movea.l  -$14(a6), a0
  00139A  2050                 movea.l  (a0), a0
  00139C  216effdc0010         move.l   -$24(a6), $10(a0)

loc_13A2:
  0013A2  206effec             movea.l  -$14(a6), a0
  0013A6  a029                 _HLock                                   ; trap $A029
  0013A8  206effec             movea.l  -$14(a6), a0
  0013AC  2010                 move.l   (a0), d0
  0013AE  486effa2             pea.l    -$5e(a6)
  0013B2  221f                 move.l   (a7)+, d1
  0013B4  4282                 clr.l    d2
  0013B6  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70
  0013BA  2d6efff0ffa6         move.l   -$10(a6), -$5a(a6)
  0013C0  206effa6             movea.l  -$5a(a6), a0
  0013C4  d1eefff4             adda.l   -$c(a6), a0
  0013C8  2d48ff9e             move.l   a0, -$62(a6)

loc_13CC:
  0013CC  53aeffdc             subq.l   #$1, -$24(a6)
  0013D0  202effdc             move.l   -$24(a6), d0
  0013D4  5280                 addq.l   #$1, d0
  0013D6  4a80                 tst.l    d0
  0013D8  6700014e             beq.w    loc_1528

loc_13DC:
  0013DC  206effa6             movea.l  -$5a(a6), a0
  0013E0  1010                 move.b   (a0), d0
  0013E2  024000ff             andi.w   #$ff, d0
  0013E6  41edfbb2             lea.l    -$44e(a5), a0
  0013EA  02800000ffff         andi.l   #$ffff, d0
  0013F0  e388                 lsl.l    #$1, d0
  0013F2  d1c0                 adda.l   d0, a0
  0013F4  3010                 move.w   (a0), d0
  0013F6  02400080             andi.w   #$80, d0
  0013FA  4a40                 tst.w    d0
  0013FC  67000008             beq.w    loc_1406
  001400  52aeffa6             addq.l   #$1, -$5a(a6)
  001404  60d6                 bra.b    loc_13DC

loc_1406:
  001406  42aeffd8             clr.l    -$28(a6)

loc_140A:
  00140A  206effa6             movea.l  -$5a(a6), a0
  00140E  1010                 move.b   (a0), d0
  001410  024000ff             andi.w   #$ff, d0
  001414  41edfbb2             lea.l    -$44e(a5), a0
  001418  02800000ffff         andi.l   #$ffff, d0
  00141E  e388                 lsl.l    #$1, d0
  001420  d1c0                 adda.l   d0, a0
  001422  3010                 move.w   (a0), d0
  001424  02400008             andi.w   #$8, d0
  001428  4a40                 tst.w    d0
  00142A  67000070             beq.w    loc_149C
  00142E  206effa6             movea.l  -$5a(a6), a0
  001432  b1eeff9e             cmpa.l   -$62(a6), a0
  001436  65000006             bcs.w    loc_143E
  00143A  4efa0060             jmp      loc_149C(pc)

loc_143E:
  00143E  206effa6             movea.l  -$5a(a6), a0
  001442  1010                 move.b   (a0), d0
  001444  024000ff             andi.w   #$ff, d0
  001448  41edfbb2             lea.l    -$44e(a5), a0
  00144C  02800000ffff         andi.l   #$ffff, d0
  001452  e388                 lsl.l    #$1, d0
  001454  d1c0                 adda.l   d0, a0
  001456  3010                 move.w   (a0), d0
  001458  02400080             andi.w   #$80, d0
  00145C  4a40                 tst.w    d0
  00145E  67000006             beq.w    loc_1466
  001462  4efa0038             jmp      loc_149C(pc)

loc_1466:
  001466  52aeffa6             addq.l   #$1, -$5a(a6)
  00146A  206effa6             movea.l  -$5a(a6), a0
  00146E  1d68ffffffaa         move.b   -$1(a0), -$56(a6)
  001474  0c2e00aaffaa         cmpi.b   #$aa, -$56(a6)
  00147A  66000008             bne.w    loc_1484
  00147E  1d7c002dffaa         move.b   #$2d, -$56(a6)

loc_1484:
  001484  52aeffd8             addq.l   #$1, -$28(a6)
  001488  202effd8             move.l   -$28(a6), d0
  00148C  5380                 subq.l   #$1, d0
  00148E  41eeffac             lea.l    -$54(a6), a0
  001492  d1c0                 adda.l   d0, a0
  001494  10aeffaa             move.b   -$56(a6), (a0)
  001498  6000ff70             bra.w    loc_140A

loc_149C:
  00149C  41eeffac             lea.l    -$54(a6), a0
  0014A0  d1eeffd8             adda.l   -$28(a6), a0
  0014A4  4210                 clr.b    (a0)
  0014A6  1e2eff7e             move.b   -$82(a6), d7
  0014AA  67000052             beq.w    loc_14FE
  0014AE  426eff80             clr.w    -$80(a6)
  0014B2  486effac             pea.l    -$54(a6)
  0014B6  201f                 move.l   (a7)+, d0
  0014B8  486eff80             pea.l    -$80(a6)
  0014BC  221f                 move.l   (a7)+, d1
  0014BE  486eff84             pea.l    -$7c(a6)
  0014C2  241f                 move.l   (a7)+, d2
  0014C4  486eff82             pea.l    -$7e(a6)
  0014C8  261f                 move.l   (a7)+, d3
  0014CA  4ead0042             jsr      $42(a5)                         ; -> CODE 1 str2dec (JT4)
  0014CE  486effca             pea.l    -$36(a6)
  0014D2  486eff84             pea.l    -$7c(a6)
  0014D6  201f                 move.l   (a7)+, d0
  0014D8  4ead00aa             jsr      $aa(a5)                         ; -> CODE 1 JT17
  0014DC  584f                 addq.w   #$4, a7
  0014DE  206effa2             movea.l  -$5e(a6), a0
  0014E2  20aeffca             move.l   -$36(a6), (a0)
  0014E6  216effce0004         move.l   -$32(a6), $4(a0)
  0014EC  316effd20008         move.w   -$2e(a6), $8(a0)
  0014F2  06ae0000000affa2     addi.l   #$a, -$5e(a6)
  0014FA  4efa0028             jmp      loc_1524(pc)

loc_14FE:
  0014FE  486effac             pea.l    -$54(a6)
  001502  201f                 move.l   (a7)+, d0
  001504  4ead0092             jsr      $92(a5)                         ; -> CODE 1 CtoPStr (JT14)
  001508  486effac             pea.l    -$54(a6)
  00150C  201f                 move.l   (a7)+, d0
  00150E  486effd4             pea.l    -$2c(a6)
  001512  221f                 move.l   (a7)+, d1
  001514  4ead0352             jsr      $352(a5)                        ; -> CODE 9 JT102
  001518  206effa2             movea.l  -$5e(a6), a0
  00151C  20aeffd4             move.l   -$2c(a6), (a0)
  001520  58aeffa2             addq.l   #$4, -$5e(a6)

loc_1524:
  001524  6000fea6             bra.w    loc_13CC

loc_1528:
  001528  206effec             movea.l  -$14(a6), a0
  00152C  a02a                 _HUnlock                                 ; trap $A02A
  00152E  2d6effecffe8         move.l   -$14(a6), -$18(a6)
  001534  1e2eff7e             move.b   -$82(a6), d7
  001538  66000020             bne.w    loc_155A
  00153C  486effec             pea.l    -$14(a6)
  001540  201f                 move.l   (a7)+, d0
  001542  4eba072c             jsr      JT174(pc)
  001546  2d40ffe4             move.l   d0, -$1c(a6)
  00154A  2e2effe4             move.l   -$1c(a6), d7
  00154E  6600000a             bne.w    loc_155A
  001552  202effe8             move.l   -$18(a6), d0
  001556  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_155A:
  00155A  202effec             move.l   -$14(a6), d0
  00155E  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  001562  2d40ffe4             move.l   d0, -$1c(a6)
  001566  202effe4             move.l   -$1c(a6), d0
  00156A  4e5e                 unlk     a6
  00156C  4e75                 rts
  00156E  4e56ffc0             link.w   a6, #$ffc0
  001572  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001578  206efff4             movea.l  -$c(a6), a0
  00157C  2d50fff0             move.l   (a0), -$10(a6)
  001580  206efff0             movea.l  -$10(a6), a0
  001584  2d50ffec             move.l   (a0), -$14(a6)
  001588  206effec             movea.l  -$14(a6), a0
  00158C  0c280006000c         cmpi.b   #$6, $c(a0)
  001592  66000008             bne.w    loc_159C
  001596  4280                 clr.l    d0

loc_1598:
  001598  4e5e                 unlk     a6
  00159A  4e75                 rts

loc_159C:
  00159C  7011                 moveq    #$11, d0
  00159E  60f8                 bra.b    loc_1598
  0015A0  4e56ffc0             link.w   a6, #$ffc0
  0015A4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0015AA  206efff4             movea.l  -$c(a6), a0
  0015AE  2d50fff0             move.l   (a0), -$10(a6)
  0015B2  206efff0             movea.l  -$10(a6), a0
  0015B6  2d50ffec             move.l   (a0), -$14(a6)
  0015BA  206effec             movea.l  -$14(a6), a0
  0015BE  0c280007000c         cmpi.b   #$7, $c(a0)
  0015C4  66000008             bne.w    loc_15CE
  0015C8  4280                 clr.l    d0

loc_15CA:
  0015CA  4e5e                 unlk     a6
  0015CC  4e75                 rts

loc_15CE:
  0015CE  7011                 moveq    #$11, d0
  0015D0  60f8                 bra.b    loc_15CA
  0015D2  4e56ffc0             link.w   a6, #$ffc0
  0015D6  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0015DC  206efff4             movea.l  -$c(a6), a0
  0015E0  2d50fff0             move.l   (a0), -$10(a6)
  0015E4  206efff0             movea.l  -$10(a6), a0
  0015E8  2d50ffec             move.l   (a0), -$14(a6)
  0015EC  206effec             movea.l  -$14(a6), a0
  0015F0  0c280008000c         cmpi.b   #$8, $c(a0)
  0015F6  66000008             bne.w    loc_1600
  0015FA  4280                 clr.l    d0

loc_15FC:
  0015FC  4e5e                 unlk     a6
  0015FE  4e75                 rts

loc_1600:
  001600  7011                 moveq    #$11, d0
  001602  60f8                 bra.b    loc_15FC
  001604  4e56ffc0             link.w   a6, #$ffc0
  001608  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00160E  206efff4             movea.l  -$c(a6), a0
  001612  2d50fff0             move.l   (a0), -$10(a6)
  001616  206efff0             movea.l  -$10(a6), a0
  00161A  2d50ffec             move.l   (a0), -$14(a6)
  00161E  206effec             movea.l  -$14(a6), a0
  001622  0c280009000c         cmpi.b   #$9, $c(a0)
  001628  66000008             bne.w    loc_1632
  00162C  4280                 clr.l    d0

loc_162E:
  00162E  4e5e                 unlk     a6
  001630  4e75                 rts

loc_1632:
  001632  7011                 moveq    #$11, d0
  001634  60f8                 bra.b    loc_162E
  001636  4e56ffc0             link.w   a6, #$ffc0
  00163A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001640  206efff4             movea.l  -$c(a6), a0
  001644  2d50fff0             move.l   (a0), -$10(a6)
  001648  206efff0             movea.l  -$10(a6), a0
  00164C  2d50ffec             move.l   (a0), -$14(a6)
  001650  206effec             movea.l  -$14(a6), a0
  001654  0c28000a000c         cmpi.b   #$a, $c(a0)
  00165A  66000008             bne.w    loc_1664
  00165E  4280                 clr.l    d0

loc_1660:
  001660  4e5e                 unlk     a6
  001662  4e75                 rts

loc_1664:
  001664  7011                 moveq    #$11, d0
  001666  60f8                 bra.b    loc_1660
  001668  4e56ffc0             link.w   a6, #$ffc0
  00166C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001672  206efff4             movea.l  -$c(a6), a0
  001676  2d50fff0             move.l   (a0), -$10(a6)
  00167A  206efff0             movea.l  -$10(a6), a0
  00167E  2d50ffec             move.l   (a0), -$14(a6)
  001682  206effec             movea.l  -$14(a6), a0
  001686  0c28000b000c         cmpi.b   #$b, $c(a0)
  00168C  66000008             bne.w    loc_1696
  001690  4280                 clr.l    d0

loc_1692:
  001692  4e5e                 unlk     a6
  001694  4e75                 rts

loc_1696:
  001696  7011                 moveq    #$11, d0
  001698  60f8                 bra.b    loc_1692
  00169A  4e56ffc0             link.w   a6, #$ffc0
  00169E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0016A4  206efff4             movea.l  -$c(a6), a0
  0016A8  2d50fff0             move.l   (a0), -$10(a6)
  0016AC  206efff0             movea.l  -$10(a6), a0
  0016B0  2d50ffec             move.l   (a0), -$14(a6)
  0016B4  206effec             movea.l  -$14(a6), a0
  0016B8  0c28000c000c         cmpi.b   #$c, $c(a0)
  0016BE  66000008             bne.w    loc_16C8
  0016C2  4280                 clr.l    d0

loc_16C4:
  0016C4  4e5e                 unlk     a6
  0016C6  4e75                 rts

loc_16C8:
  0016C8  7011                 moveq    #$11, d0
  0016CA  60f8                 bra.b    loc_16C4

JT175:
  0016CC  4e56ffc8             link.w   a6, #$ffc8
  0016D0  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  0016D6  2e2efff4             move.l   -$c(a6), d7
  0016DA  6e000008             bgt.w    loc_16E4
  0016DE  4280                 clr.l    d0

loc_16E0:
  0016E0  4e5e                 unlk     a6
  0016E2  4e75                 rts

loc_16E4:
  0016E4  206efff0             movea.l  -$10(a6), a0
  0016E8  1010                 move.b   (a0), d0
  0016EA  024000ff             andi.w   #$ff, d0
  0016EE  41edfbb2             lea.l    -$44e(a5), a0
  0016F2  02800000ffff         andi.l   #$ffff, d0
  0016F8  e388                 lsl.l    #$1, d0
  0016FA  d1c0                 adda.l   d0, a0
  0016FC  3010                 move.w   (a0), d0
  0016FE  02400001             andi.w   #$1, d0
  001702  4a40                 tst.w    d0
  001704  66000006             bne.w    loc_170C
  001708  4280                 clr.l    d0
  00170A  60d4                 bra.b    loc_16E0

loc_170C:
  00170C  53aefff4             subq.l   #$1, -$c(a6)
  001710  2e2efff4             move.l   -$c(a6), d7
  001714  67000030             beq.w    loc_1746
  001718  52aefff0             addq.l   #$1, -$10(a6)
  00171C  206efff0             movea.l  -$10(a6), a0
  001720  1010                 move.b   (a0), d0
  001722  024000ff             andi.w   #$ff, d0
  001726  41edfbb2             lea.l    -$44e(a5), a0
  00172A  02800000ffff         andi.l   #$ffff, d0
  001730  e388                 lsl.l    #$1, d0
  001732  d1c0                 adda.l   d0, a0
  001734  3010                 move.w   (a0), d0
  001736  02400002             andi.w   #$2, d0
  00173A  4a40                 tst.w    d0
  00173C  66000006             bne.w    loc_1744
  001740  4280                 clr.l    d0
  001742  609c                 bra.b    loc_16E0

loc_1744:
  001744  60c6                 bra.b    loc_170C

loc_1746:
  001746  70ff                 moveq    #$ff, d0
  001748  6096                 bra.b    loc_16E0

JT167:
  00174A  4e56ffb8             link.w   a6, #$ffb8
  00174E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001754  202efff4             move.l   -$c(a6), d0
  001758  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00175C  2d40fff0             move.l   d0, -$10(a6)
  001760  206efff4             movea.l  -$c(a6), a0
  001764  a025                 _GetHandleSize                           ; trap $A025
  001766  2d40ffec             move.l   d0, -$14(a6)
  00176A  202efff0             move.l   -$10(a6), d0
  00176E  e588                 lsl.l    #$2, d0
  001770  90aefff0             sub.l    -$10(a6), d0
  001774  d1aeffec             add.l    d0, -$14(a6)
  001778  206efff4             movea.l  -$c(a6), a0
  00177C  202effec             move.l   -$14(a6), d0
  001780  a024                 _SetHandleSize                           ; trap $A024
  001782  3e380a60             move.w   $a60.w, d7
  001786  67000008             beq.w    loc_1790
  00178A  7003                 moveq    #$3, d0

loc_178C:
  00178C  4e5e                 unlk     a6
  00178E  4e75                 rts

loc_1790:
  001790  206efff4             movea.l  -$c(a6), a0
  001794  a029                 _HLock                                   ; trap $A029
  001796  206efff4             movea.l  -$c(a6), a0
  00179A  2d50ffe0             move.l   (a0), -$20(a6)
  00179E  206effe0             movea.l  -$20(a6), a0
  0017A2  20aeffec             move.l   -$14(a6), (a0)
  0017A6  206effe0             movea.l  -$20(a6), a0
  0017AA  117c0002000c         move.b   #$2, $c(a0)
  0017B0  206effe0             movea.l  -$20(a6), a0
  0017B4  226effe0             movea.l  -$20(a6), a1
  0017B8  1029000d             move.b   $d(a1), d0
  0017BC  e508                 lsl.b    #$2, d0
  0017BE  024000ff             andi.w   #$ff, d0
  0017C2  02800000ffff         andi.l   #$ffff, d0
  0017C8  d1c0                 adda.l   d0, a0
  0017CA  d1fc00000010         adda.l   #$10, a0
  0017D0  2d48ffe8             move.l   a0, -$18(a6)
  0017D4  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)
  0017DA  202efff0             move.l   -$10(a6), d0
  0017DE  5380                 subq.l   #$1, d0
  0017E0  d1aeffe8             add.l    d0, -$18(a6)
  0017E4  202efff0             move.l   -$10(a6), d0
  0017E8  5380                 subq.l   #$1, d0
  0017EA  e588                 lsl.l    #$2, d0
  0017EC  d1aeffe4             add.l    d0, -$1c(a6)

loc_17F0:
  0017F0  53aefff0             subq.l   #$1, -$10(a6)
  0017F4  202efff0             move.l   -$10(a6), d0
  0017F8  5280                 addq.l   #$1, d0
  0017FA  4a80                 tst.l    d0
  0017FC  67000020             beq.w    loc_181E
  001800  53aeffe8             subq.l   #$1, -$18(a6)
  001804  206effe8             movea.l  -$18(a6), a0
  001808  59aeffe4             subq.l   #$4, -$1c(a6)
  00180C  226effe4             movea.l  -$1c(a6), a1
  001810  10280001             move.b   $1(a0), d0
  001814  4880                 ext.w    d0
  001816  48c0                 ext.l    d0
  001818  23400004             move.l   d0, $4(a1)
  00181C  60d2                 bra.b    loc_17F0

loc_181E:
  00181E  206efff4             movea.l  -$c(a6), a0
  001822  a02a                 _HUnlock                                 ; trap $A02A
  001824  4280                 clr.l    d0
  001826  6000ff64             bra.w    loc_178C

JT173:
  00182A  4e56ffb8             link.w   a6, #$ffb8
  00182E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001834  202efff4             move.l   -$c(a6), d0
  001838  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00183C  2d40fff0             move.l   d0, -$10(a6)
  001840  206efff4             movea.l  -$c(a6), a0
  001844  a025                 _GetHandleSize                           ; trap $A025
  001846  2d40ffec             move.l   d0, -$14(a6)
  00184A  700a                 moveq    #$a, d0
  00184C  222efff0             move.l   -$10(a6), d1
  001850  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001854  92aefff0             sub.l    -$10(a6), d1
  001858  d3aeffec             add.l    d1, -$14(a6)
  00185C  206efff4             movea.l  -$c(a6), a0
  001860  202effec             move.l   -$14(a6), d0
  001864  a024                 _SetHandleSize                           ; trap $A024
  001866  3e380a60             move.w   $a60.w, d7
  00186A  67000008             beq.w    loc_1874
  00186E  7003                 moveq    #$3, d0

loc_1870:
  001870  4e5e                 unlk     a6
  001872  4e75                 rts

loc_1874:
  001874  206efff4             movea.l  -$c(a6), a0
  001878  a029                 _HLock                                   ; trap $A029
  00187A  206efff4             movea.l  -$c(a6), a0
  00187E  2d50ffe0             move.l   (a0), -$20(a6)
  001882  206effe0             movea.l  -$20(a6), a0
  001886  20aeffec             move.l   -$14(a6), (a0)
  00188A  206effe0             movea.l  -$20(a6), a0
  00188E  117c0003000c         move.b   #$3, $c(a0)
  001894  206effe0             movea.l  -$20(a6), a0
  001898  226effe0             movea.l  -$20(a6), a1
  00189C  1029000d             move.b   $d(a1), d0
  0018A0  e508                 lsl.b    #$2, d0
  0018A2  024000ff             andi.w   #$ff, d0
  0018A6  02800000ffff         andi.l   #$ffff, d0
  0018AC  d1c0                 adda.l   d0, a0
  0018AE  d1fc00000010         adda.l   #$10, a0
  0018B4  2d48ffe8             move.l   a0, -$18(a6)
  0018B8  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)
  0018BE  202efff0             move.l   -$10(a6), d0
  0018C2  5380                 subq.l   #$1, d0
  0018C4  d1aeffe8             add.l    d0, -$18(a6)
  0018C8  202efff0             move.l   -$10(a6), d0
  0018CC  5380                 subq.l   #$1, d0
  0018CE  720a                 moveq    #$a, d1
  0018D0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0018D4  d3aeffe4             add.l    d1, -$1c(a6)

loc_18D8:
  0018D8  53aefff0             subq.l   #$1, -$10(a6)
  0018DC  202efff0             move.l   -$10(a6), d0
  0018E0  5280                 addq.l   #$1, d0
  0018E2  4a80                 tst.l    d0
  0018E4  67000028             beq.w    loc_190E
  0018E8  53aeffe8             subq.l   #$1, -$18(a6)
  0018EC  206effe8             movea.l  -$18(a6), a0
  0018F0  04ae0000000affe4     subi.l   #$a, -$1c(a6)
  0018F8  226effe4             movea.l  -$1c(a6), a1
  0018FC  10280001             move.b   $1(a0), d0
  001900  d3fc0000000a         adda.l   #$a, a1
  001906  2049                 movea.l  a1, a0
  001908  4ead00b2             jsr      $b2(a5)                         ; -> CODE 1 _C2X (JT18)
  00190C  60ca                 bra.b    loc_18D8

loc_190E:
  00190E  206efff4             movea.l  -$c(a6), a0
  001912  a02a                 _HUnlock                                 ; trap $A02A
  001914  4280                 clr.l    d0
  001916  6000ff58             bra.w    loc_1870

JT172:
  00191A  4e56ffb8             link.w   a6, #$ffb8
  00191E  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001924  202efff4             move.l   -$c(a6), d0
  001928  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00192C  2d40fff0             move.l   d0, -$10(a6)
  001930  206efff4             movea.l  -$c(a6), a0
  001934  a025                 _GetHandleSize                           ; trap $A025
  001936  2d40ffec             move.l   d0, -$14(a6)
  00193A  700a                 moveq    #$a, d0
  00193C  222efff0             move.l   -$10(a6), d1
  001940  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001944  202efff0             move.l   -$10(a6), d0
  001948  e588                 lsl.l    #$2, d0
  00194A  9280                 sub.l    d0, d1
  00194C  d3aeffec             add.l    d1, -$14(a6)
  001950  206efff4             movea.l  -$c(a6), a0
  001954  202effec             move.l   -$14(a6), d0
  001958  a024                 _SetHandleSize                           ; trap $A024
  00195A  3e380a60             move.w   $a60.w, d7
  00195E  67000008             beq.w    loc_1968
  001962  7003                 moveq    #$3, d0

loc_1964:
  001964  4e5e                 unlk     a6
  001966  4e75                 rts

loc_1968:
  001968  206efff4             movea.l  -$c(a6), a0
  00196C  a029                 _HLock                                   ; trap $A029
  00196E  206efff4             movea.l  -$c(a6), a0
  001972  2d50ffe0             move.l   (a0), -$20(a6)
  001976  206effe0             movea.l  -$20(a6), a0
  00197A  20aeffec             move.l   -$14(a6), (a0)
  00197E  206effe0             movea.l  -$20(a6), a0
  001982  117c0003000c         move.b   #$3, $c(a0)
  001988  206effe0             movea.l  -$20(a6), a0
  00198C  226effe0             movea.l  -$20(a6), a1
  001990  1029000d             move.b   $d(a1), d0
  001994  e508                 lsl.b    #$2, d0
  001996  024000ff             andi.w   #$ff, d0
  00199A  02800000ffff         andi.l   #$ffff, d0
  0019A0  d1c0                 adda.l   d0, a0
  0019A2  d1fc00000010         adda.l   #$10, a0
  0019A8  2d48ffe8             move.l   a0, -$18(a6)
  0019AC  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)
  0019B2  202efff0             move.l   -$10(a6), d0
  0019B6  5380                 subq.l   #$1, d0
  0019B8  e588                 lsl.l    #$2, d0
  0019BA  d1aeffe8             add.l    d0, -$18(a6)
  0019BE  202efff0             move.l   -$10(a6), d0
  0019C2  5380                 subq.l   #$1, d0
  0019C4  720a                 moveq    #$a, d1
  0019C6  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0019CA  d3aeffe4             add.l    d1, -$1c(a6)

loc_19CE:
  0019CE  53aefff0             subq.l   #$1, -$10(a6)
  0019D2  202efff0             move.l   -$10(a6), d0
  0019D6  5280                 addq.l   #$1, d0
  0019D8  4a80                 tst.l    d0
  0019DA  67000028             beq.w    loc_1A04
  0019DE  59aeffe8             subq.l   #$4, -$18(a6)
  0019E2  206effe8             movea.l  -$18(a6), a0
  0019E6  04ae0000000affe4     subi.l   #$a, -$1c(a6)
  0019EE  226effe4             movea.l  -$1c(a6), a1
  0019F2  20280004             move.l   $4(a0), d0
  0019F6  d3fc0000000a         adda.l   #$a, a1
  0019FC  2049                 movea.l  a1, a0
  0019FE  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  001A02  60ca                 bra.b    loc_19CE

loc_1A04:
  001A04  206efff4             movea.l  -$c(a6), a0
  001A08  a02a                 _HUnlock                                 ; trap $A02A
  001A0A  4280                 clr.l    d0
  001A0C  6000ff56             bra.w    loc_1964

JT171:
  001A10  4e56ffac             link.w   a6, #$ffac
  001A14  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001A1A  206efff4             movea.l  -$c(a6), a0
  001A1E  a029                 _HLock                                   ; trap $A029
  001A20  202efff4             move.l   -$c(a6), d0
  001A24  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001A28  2d40fff0             move.l   d0, -$10(a6)
  001A2C  2d7c00000001ffec     move.l   #$1, -$14(a6)
  001A34  42aeffe4             clr.l    -$1c(a6)
  001A38  42aeffe8             clr.l    -$18(a6)
  001A3C  206efff4             movea.l  -$c(a6), a0
  001A40  2050                 movea.l  (a0), a0
  001A42  226efff4             movea.l  -$c(a6), a1
  001A46  2251                 movea.l  (a1), a1
  001A48  1029000d             move.b   $d(a1), d0
  001A4C  e508                 lsl.b    #$2, d0
  001A4E  024000ff             andi.w   #$ff, d0
  001A52  02800000ffff         andi.l   #$ffff, d0
  001A58  d1c0                 adda.l   d0, a0
  001A5A  d1fc00000010         adda.l   #$10, a0
  001A60  2d48ffdc             move.l   a0, -$24(a6)
  001A64  42aeffe0             clr.l    -$20(a6)

loc_1A68:
  001A68  202effe0             move.l   -$20(a6), d0
  001A6C  b0aefff0             cmp.l    -$10(a6), d0
  001A70  6c00003c             bge.w    loc_1AAE
  001A74  52aeffdc             addq.l   #$1, -$24(a6)
  001A78  206effdc             movea.l  -$24(a6), a0
  001A7C  0c28000dffff         cmpi.b   #$d, -$1(a0)
  001A82  66000020             bne.w    loc_1AA4
  001A86  202effe8             move.l   -$18(a6), d0
  001A8A  b0aeffe4             cmp.l    -$1c(a6), d0
  001A8E  6f000008             ble.w    loc_1A98
  001A92  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)

loc_1A98:
  001A98  42aeffe8             clr.l    -$18(a6)
  001A9C  52aeffec             addq.l   #$1, -$14(a6)
  001AA0  4efa0006             jmp      loc_1AA8(pc)

loc_1AA4:
  001AA4  52aeffe8             addq.l   #$1, -$18(a6)

loc_1AA8:
  001AA8  52aeffe0             addq.l   #$1, -$20(a6)
  001AAC  60ba                 bra.b    loc_1A68

loc_1AAE:
  001AAE  202effe8             move.l   -$18(a6), d0
  001AB2  b0aeffe4             cmp.l    -$1c(a6), d0
  001AB6  6f000008             ble.w    loc_1AC0
  001ABA  2d6effe8ffe4         move.l   -$18(a6), -$1c(a6)

loc_1AC0:
  001AC0  2e2efff0             move.l   -$10(a6), d7
  001AC4  66000006             bne.w    loc_1ACC
  001AC8  42aeffec             clr.l    -$14(a6)

loc_1ACC:
  001ACC  206efff4             movea.l  -$c(a6), a0
  001AD0  a02a                 _HUnlock                                 ; trap $A02A
  001AD2  206efff4             movea.l  -$c(a6), a0
  001AD6  202effec             move.l   -$14(a6), d0
  001ADA  222effe4             move.l   -$1c(a6), d1
  001ADE  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001AE2  068100000018         addi.l   #$18, d1
  001AE8  2001                 move.l   d1, d0
  001AEA  a024                 _SetHandleSize                           ; trap $A024
  001AEC  3e380a60             move.w   $a60.w, d7
  001AF0  67000008             beq.w    loc_1AFA
  001AF4  7003                 moveq    #$3, d0

loc_1AF6:
  001AF6  4e5e                 unlk     a6
  001AF8  4e75                 rts

loc_1AFA:
  001AFA  206efff4             movea.l  -$c(a6), a0
  001AFE  a025                 _GetHandleSize                           ; trap $A025
  001B00  206efff4             movea.l  -$c(a6), a0
  001B04  2050                 movea.l  (a0), a0
  001B06  2080                 move.l   d0, (a0)
  001B08  206efff4             movea.l  -$c(a6), a0
  001B0C  a029                 _HLock                                   ; trap $A029
  001B0E  206efff4             movea.l  -$c(a6), a0
  001B12  2050                 movea.l  (a0), a0
  001B14  226efff4             movea.l  -$c(a6), a1
  001B18  2251                 movea.l  (a1), a1
  001B1A  1029000d             move.b   $d(a1), d0
  001B1E  e508                 lsl.b    #$2, d0
  001B20  024000ff             andi.w   #$ff, d0
  001B24  02800000ffff         andi.l   #$ffff, d0
  001B2A  d1c0                 adda.l   d0, a0
  001B2C  d1fc00000010         adda.l   #$10, a0
  001B32  2d48ffdc             move.l   a0, -$24(a6)
  001B36  2d6effdcffd4         move.l   -$24(a6), -$2c(a6)
  001B3C  202effe4             move.l   -$1c(a6), d0
  001B40  222effec             move.l   -$14(a6), d1
  001B44  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001B48  206effdc             movea.l  -$24(a6), a0
  001B4C  d1c1                 adda.l   d1, a0
  001B4E  5888                 addq.l   #$4, a0
  001B50  2d48ffd8             move.l   a0, -$28(a6)
  001B54  202efff0             move.l   -$10(a6), d0
  001B58  5380                 subq.l   #$1, d0
  001B5A  d1aeffdc             add.l    d0, -$24(a6)
  001B5E  2d6effecffe0         move.l   -$14(a6), -$20(a6)

loc_1B64:
  001B64  2e2effe0             move.l   -$20(a6), d7
  001B68  6700008c             beq.w    loc_1BF6
  001B6C  42aeffe8             clr.l    -$18(a6)

loc_1B70:
  001B70  206effdc             movea.l  -$24(a6), a0
  001B74  0c10000d             cmpi.b   #$d, (a0)
  001B78  6700001c             beq.w    loc_1B96
  001B7C  206effdc             movea.l  -$24(a6), a0
  001B80  b1eeffd4             cmpa.l   -$2c(a6), a0
  001B84  64000006             bcc.w    loc_1B8C
  001B88  4efa000c             jmp      loc_1B96(pc)

loc_1B8C:
  001B8C  52aeffe8             addq.l   #$1, -$18(a6)
  001B90  53aeffdc             subq.l   #$1, -$24(a6)
  001B94  60da                 bra.b    loc_1B70

loc_1B96:
  001B96  202effe4             move.l   -$1c(a6), d0
  001B9A  91aeffd8             sub.l    d0, -$28(a6)
  001B9E  206effdc             movea.l  -$24(a6), a0
  001BA2  5288                 addq.l   #$1, a0
  001BA4  226effd8             movea.l  -$28(a6), a1
  001BA8  202effe8             move.l   -$18(a6), d0
  001BAC  a02e                 _BlockMove                               ; trap $A02E
  001BAE  202effe8             move.l   -$18(a6), d0
  001BB2  d1aeffd8             add.l    d0, -$28(a6)
  001BB6  202effe4             move.l   -$1c(a6), d0
  001BBA  90aeffe8             sub.l    -$18(a6), d0
  001BBE  2d40ffe8             move.l   d0, -$18(a6)

loc_1BC2:
  001BC2  53aeffe8             subq.l   #$1, -$18(a6)
  001BC6  202effe8             move.l   -$18(a6), d0
  001BCA  5280                 addq.l   #$1, d0
  001BCC  4a80                 tst.l    d0
  001BCE  67000012             beq.w    loc_1BE2
  001BD2  52aeffd8             addq.l   #$1, -$28(a6)
  001BD6  206effd8             movea.l  -$28(a6), a0
  001BDA  117c0020ffff         move.b   #$20, -$1(a0)
  001BE0  60e0                 bra.b    loc_1BC2

loc_1BE2:
  001BE2  202effe4             move.l   -$1c(a6), d0
  001BE6  91aeffd8             sub.l    d0, -$28(a6)
  001BEA  53aeffdc             subq.l   #$1, -$24(a6)
  001BEE  53aeffe0             subq.l   #$1, -$20(a6)
  001BF2  6000ff70             bra.w    loc_1B64

loc_1BF6:
  001BF6  206efff4             movea.l  -$c(a6), a0
  001BFA  2050                 movea.l  (a0), a0
  001BFC  117c0002000d         move.b   #$2, $d(a0)
  001C02  206efff4             movea.l  -$c(a6), a0
  001C06  2050                 movea.l  (a0), a0
  001C08  216effec0010         move.l   -$14(a6), $10(a0)
  001C0E  206efff4             movea.l  -$c(a6), a0
  001C12  2050                 movea.l  (a0), a0
  001C14  216effe40014         move.l   -$1c(a6), $14(a0)
  001C1A  206efff4             movea.l  -$c(a6), a0
  001C1E  a02a                 _HUnlock                                 ; trap $A02A
  001C20  4280                 clr.l    d0
  001C22  6000fed2             bra.w    loc_1AF6

JT181:
  001C26  4e56ffc8             link.w   a6, #$ffc8
  001C2A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001C30  206efff4             movea.l  -$c(a6), a0
  001C34  2050                 movea.l  (a0), a0
  001C36  2050                 movea.l  (a0), a0
  001C38  0c28000e000c         cmpi.b   #$e, $c(a0)
  001C3E  6700002c             beq.w    loc_1C6C
  001C42  202efff4             move.l   -$c(a6), d0
  001C46  4eba0028             jsr      JT174(pc)
  001C4A  2d40fff0             move.l   d0, -$10(a6)
  001C4E  2e2efff0             move.l   -$10(a6), d7
  001C52  6700000a             beq.w    loc_1C5E
  001C56  202efff0             move.l   -$10(a6), d0

loc_1C5A:
  001C5A  4e5e                 unlk     a6
  001C5C  4e75                 rts

loc_1C5E:
  001C5E  206efff4             movea.l  -$c(a6), a0
  001C62  2050                 movea.l  (a0), a0
  001C64  2050                 movea.l  (a0), a0
  001C66  117c000e000c         move.b   #$e, $c(a0)

loc_1C6C:
  001C6C  4280                 clr.l    d0
  001C6E  60ea                 bra.b    loc_1C5A

JT174:
  001C70  4e56ff1e             link.w   a6, #$ff1e
  001C74  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  001C7A  206efff4             movea.l  -$c(a6), a0
  001C7E  2d50fff0             move.l   (a0), -$10(a6)
  001C82  206efff0             movea.l  -$10(a6), a0
  001C86  2d50ffe8             move.l   (a0), -$18(a6)
  001C8A  206effe8             movea.l  -$18(a6), a0
  001C8E  0c28000d000c         cmpi.b   #$d, $c(a0)
  001C94  66000008             bne.w    loc_1C9E
  001C98  4280                 clr.l    d0

loc_1C9A:
  001C9A  4e5e                 unlk     a6
  001C9C  4e75                 rts

loc_1C9E:
  001C9E  206effe8             movea.l  -$18(a6), a0
  001CA2  0c28000e000c         cmpi.b   #$e, $c(a0)
  001CA8  66000010             bne.w    loc_1CBA
  001CAC  206effe8             movea.l  -$18(a6), a0
  001CB0  117c000d000c         move.b   #$d, $c(a0)
  001CB6  4280                 clr.l    d0
  001CB8  60e0                 bra.b    loc_1C9A

loc_1CBA:
  001CBA  206efff0             movea.l  -$10(a6), a0
  001CBE  a029                 _HLock                                   ; trap $A029
  001CC0  202efff0             move.l   -$10(a6), d0
  001CC4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  001CC8  2d40ffe0             move.l   d0, -$20(a6)
  001CCC  206effe8             movea.l  -$18(a6), a0
  001CD0  226effe8             movea.l  -$18(a6), a1
  001CD4  1029000d             move.b   $d(a1), d0
  001CD8  e508                 lsl.b    #$2, d0
  001CDA  024000ff             andi.w   #$ff, d0
  001CDE  02800000ffff         andi.l   #$ffff, d0
  001CE4  d1c0                 adda.l   d0, a0
  001CE6  d1fc00000010         adda.l   #$10, a0
  001CEC  2d48ffd4             move.l   a0, -$2c(a6)
  001CF0  206effe8             movea.l  -$18(a6), a0
  001CF4  1e28000d             move.b   $d(a0), d7
  001CF8  6600000e             bne.w    loc_1D08
  001CFC  2b7c00000001edcc     move.l   #$1, -$1234(a5)
  001D04  4efa0024             jmp      loc_1D2A(pc)

loc_1D08:
  001D08  206effe8             movea.l  -$18(a6), a0
  001D0C  226effe8             movea.l  -$18(a6), a1
  001D10  1029000d             move.b   $d(a1), d0
  001D14  5300                 subq.b   #$1, d0
  001D16  024000ff             andi.w   #$ff, d0
  001D1A  02800000ffff         andi.l   #$ffff, d0
  001D20  e588                 lsl.l    #$2, d0
  001D22  d1c0                 adda.l   d0, a0
  001D24  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_1D2A:
  001D2A  206effe8             movea.l  -$18(a6), a0
  001D2E  1628000d             move.b   $d(a0), d3
  001D32  0283000000ff         andi.l   #$ff, d3
  001D38  486effec             pea.l    -$14(a6)
  001D3C  201f                 move.l   (a7)+, d0
  001D3E  4281                 clr.l    d1
  001D40  740d                 moveq    #$d, d2
  001D42  282effe0             move.l   -$20(a6), d4
  001D46  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001D4A  2d40ffe4             move.l   d0, -$1c(a6)
  001D4E  2e2effe4             move.l   -$1c(a6), d7
  001D52  67000010             beq.w    loc_1D64
  001D56  206efff0             movea.l  -$10(a6), a0
  001D5A  a02a                 _HUnlock                                 ; trap $A02A
  001D5C  202effe4             move.l   -$1c(a6), d0
  001D60  6000ff38             bra.w    loc_1C9A

loc_1D64:
  001D64  206effec             movea.l  -$14(a6), a0
  001D68  2050                 movea.l  (a0), a0
  001D6A  08e800070004         bset.b   #$7, $4(a0)
  001D70  42aeffdc             clr.l    -$24(a6)

loc_1D74:
  001D74  206effe8             movea.l  -$18(a6), a0
  001D78  1028000d             move.b   $d(a0), d0
  001D7C  0280000000ff         andi.l   #$ff, d0
  001D82  b0aeffdc             cmp.l    -$24(a6), d0
  001D86  63000028             bls.w    loc_1DB0
  001D8A  206effe8             movea.l  -$18(a6), a0
  001D8E  202effdc             move.l   -$24(a6), d0
  001D92  e588                 lsl.l    #$2, d0
  001D94  d1c0                 adda.l   d0, a0
  001D96  226effec             movea.l  -$14(a6), a1
  001D9A  2251                 movea.l  (a1), a1
  001D9C  202effdc             move.l   -$24(a6), d0
  001DA0  e588                 lsl.l    #$2, d0
  001DA2  d3c0                 adda.l   d0, a1
  001DA4  236800100010         move.l   $10(a0), $10(a1)
  001DAA  52aeffdc             addq.l   #$1, -$24(a6)
  001DAE  60c4                 bra.b    loc_1D74

loc_1DB0:
  001DB0  206effec             movea.l  -$14(a6), a0
  001DB4  a029                 _HLock                                   ; trap $A029
  001DB6  206effec             movea.l  -$14(a6), a0
  001DBA  2050                 movea.l  (a0), a0
  001DBC  226effec             movea.l  -$14(a6), a1
  001DC0  2251                 movea.l  (a1), a1
  001DC2  1029000d             move.b   $d(a1), d0
  001DC6  e508                 lsl.b    #$2, d0
  001DC8  024000ff             andi.w   #$ff, d0
  001DCC  02800000ffff         andi.l   #$ffff, d0
  001DD2  d1c0                 adda.l   d0, a0
  001DD4  d1fc00000010         adda.l   #$10, a0
  001DDA  2d48ffd0             move.l   a0, -$30(a6)
  001DDE  2038031a             move.l   $31a.w, d0
  001DE2  c0aeffd0             and.l    -$30(a6), d0
  001DE6  2d40ffd0             move.l   d0, -$30(a6)
  001DEA  42aeffd8             clr.l    -$28(a6)
  001DEE  206effe8             movea.l  -$18(a6), a0
  001DF2  1028000c             move.b   $c(a0), d0
  001DF6  4efa0254             jmp      loc_204C(pc)

loc_1DFA:
  001DFA  53aeffe0             subq.l   #$1, -$20(a6)
  001DFE  202effe0             move.l   -$20(a6), d0
  001E02  5280                 addq.l   #$1, d0
  001E04  4a80                 tst.l    d0
  001E06  67000052             beq.w    loc_1E5A
  001E0A  206effd4             movea.l  -$2c(a6), a0
  001E0E  2d50ffdc             move.l   (a0), -$24(a6)
  001E12  2010                 move.l   (a0), d0
  001E14  4efa0034             jmp      loc_1E4A(pc)

loc_1E18:
  001E18  52aeffd8             addq.l   #$1, -$28(a6)
  001E1C  222effd8             move.l   -$28(a6), d1
  001E20  5381                 subq.l   #$1, d1
  001E22  202effd0             move.l   -$30(a6), d0
  001E26  242effdc             move.l   -$24(a6), d2
  001E2A  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001E2E  4efa0024             jmp      loc_1E54(pc)

loc_1E32:
  001E32  206efff0             movea.l  -$10(a6), a0
  001E36  a02a                 _HUnlock                                 ; trap $A02A
  001E38  202effec             move.l   -$14(a6), d0
  001E3C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001E40  700c                 moveq    #$c, d0
  001E42  6000fe56             bra.w    loc_1C9A
  001E46  4efa000c             jmp      loc_1E54(pc)

loc_1E4A:
  001E4A  4a80                 tst.l    d0
  001E4C  67ca                 beq.b    loc_1E18
  001E4E  5380                 subq.l   #$1, d0
  001E50  67c6                 beq.b    loc_1E18
  001E52  60de                 bra.b    loc_1E32

loc_1E54:
  001E54  58aeffd4             addq.l   #$4, -$2c(a6)
  001E58  60a0                 bra.b    loc_1DFA

loc_1E5A:
  001E5A  4efa0210             jmp      loc_206C(pc)

loc_1E5E:
  001E5E  53aeffe0             subq.l   #$1, -$20(a6)
  001E62  202effe0             move.l   -$20(a6), d0
  001E66  5280                 addq.l   #$1, d0
  001E68  4a80                 tst.l    d0
  001E6A  67000024             beq.w    loc_1E90
  001E6E  206effd4             movea.l  -$2c(a6), a0
  001E72  1410                 move.b   (a0), d2
  001E74  4882                 ext.w    d2
  001E76  48c2                 ext.l    d2
  001E78  52aeffd8             addq.l   #$1, -$28(a6)
  001E7C  222effd8             move.l   -$28(a6), d1
  001E80  5381                 subq.l   #$1, d1
  001E82  202effd0             move.l   -$30(a6), d0
  001E86  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001E8A  52aeffd4             addq.l   #$1, -$2c(a6)
  001E8E  60ce                 bra.b    loc_1E5E

loc_1E90:
  001E90  4efa01da             jmp      loc_206C(pc)

loc_1E94:
  001E94  41edf130             lea.l    -$ed0(a5), a0
  001E98  302df12e             move.w   -$ed2(a5), d0
  001E9C  c1fc019a             muls.w   #$19a, d0
  001EA0  d1c0                 adda.l   d0, a0
  001EA2  2d7a046aff1e         move.l   $230e(pc), -$e2(a6)
  001EA8  2d7a0468ff22         move.l   $2312(pc), -$de(a6)
  001EAE  3d7a0466ff26         move.w   $2316(pc), -$da(a6)
  001EB4  48680142             pea.l    $142(a0)
  001EB8  486eff1e             pea.l    -$e2(a6)
  001EBC  3f3c0002             move.w   #$2, -(a7)
  001EC0  a9eb                 _Pack4                                   ; trap $A9EB  FOSUB.ext
  001EC2  2d6eff1effc6         move.l   -$e2(a6), -$3a(a6)
  001EC8  2d6eff22ffca         move.l   -$de(a6), -$36(a6)
  001ECE  3d6eff26ffce         move.w   -$da(a6), -$32(a6)

loc_1ED4:
  001ED4  53aeffe0             subq.l   #$1, -$20(a6)
  001ED8  202effe0             move.l   -$20(a6), d0
  001EDC  5280                 addq.l   #$1, d0
  001EDE  4a80                 tst.l    d0
  001EE0  67000114             beq.w    loc_1FF6
  001EE4  206effd4             movea.l  -$2c(a6), a0
  001EE8  2d50ffb2             move.l   (a0), -$4e(a6)
  001EEC  2d680004ffb6         move.l   $4(a0), -$4a(a6)
  001EF2  3d680008ffba         move.w   $8(a0), -$46(a6)
  001EF8  486effbc             pea.l    -$44(a6)
  001EFC  defcfff6             adda.w   #$fff6, a7
  001F00  2d6effb2ff10         move.l   -$4e(a6), -$f0(a6)
  001F06  2d6effb6ff14         move.l   -$4a(a6), -$ec(a6)
  001F0C  3d6effbaff18         move.w   -$46(a6), -$e8(a6)
  001F12  4ead0032             jsr      $32(a5)                         ; -> CODE 1 JT2
  001F16  defc000e             adda.w   #$e, a7
  001F1A  487a0406             pea.l    $2322(pc)
  001F1E  486effbc             pea.l    -$44(a6)
  001F22  3f3c000a             move.w   #$a, -(a7)
  001F26  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001F28  6510                 bcs.b    loc_1F3A
  001F2A  487a03e2             pea.l    $230e(pc)
  001F2E  486effbc             pea.l    -$44(a6)
  001F32  3f3c000a             move.w   #$a, -(a7)
  001F36  a9eb                 _Pack4                                   ; trap $A9EB  FOCPX.ext
  001F38  6f06                 ble.b    loc_1F40

loc_1F3A:
  001F3A  103c0001             move.b   #$1, d0
  001F3E  6002                 bra.b    loc_1F42

loc_1F40:
  001F40  4200                 clr.b    d0

loc_1F42:
  001F42  4a00                 tst.b    d0
  001F44  6654                 bne.b    loc_1F9A
  001F46  defcffd8             adda.w   #$ffd8, a7
  001F4A  486eff1e             pea.l    -$e2(a6)
  001F4E  defcfff6             adda.w   #$fff6, a7
  001F52  2d6effb2fef6         move.l   -$4e(a6), -$10a(a6)
  001F58  2d6effb6fefa         move.l   -$4a(a6), -$106(a6)
  001F5E  3d6effbafefe         move.w   -$46(a6), -$102(a6)
  001F64  486effc6             pea.l    -$3a(a6)
  001F68  486efef6             pea.l    -$10a(a6)
  001F6C  4267                 clr.w    -(a7)
  001F6E  a9eb                 _Pack4                                   ; trap $A9EB  FOADD.ext
  001F70  2d6efef6fee8         move.l   -$10a(a6), -$118(a6)
  001F76  2d6efefafeec         move.l   -$106(a6), -$114(a6)
  001F7C  3d6efefefef0         move.w   -$102(a6), -$110(a6)
  001F82  4ead007a             jsr      $7a(a5)                         ; -> CODE 1 JT11
  001F86  defc0036             adda.w   #$36, a7
  001F8A  486eff1e             pea.l    -$e2(a6)
  001F8E  486effbc             pea.l    -$44(a6)
  001F92  3f3c0008             move.w   #$8, -(a7)
  001F96  a9eb                 _Pack4                                   ; trap $A9EB  FOCMP.ext
  001F98  6706                 beq.b    loc_1FA0

loc_1F9A:
  001F9A  103c0001             move.b   #$1, d0
  001F9E  6002                 bra.b    loc_1FA2

loc_1FA0:
  001FA0  4200                 clr.b    d0

loc_1FA2:
  001FA2  4a00                 tst.b    d0
  001FA4  67000016             beq.w    loc_1FBC
  001FA8  206efff0             movea.l  -$10(a6), a0
  001FAC  a02a                 _HUnlock                                 ; trap $A02A
  001FAE  202effec             move.l   -$14(a6), d0
  001FB2  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81
  001FB6  700c                 moveq    #$c, d0
  001FB8  6000fce0             bra.w    loc_1C9A

loc_1FBC:
  001FBC  defcfff6             adda.w   #$fff6, a7
  001FC0  2d6effbcff14         move.l   -$44(a6), -$ec(a6)
  001FC6  2d6effc0ff18         move.l   -$40(a6), -$e8(a6)
  001FCC  3d6effc4ff1c         move.w   -$3c(a6), -$e4(a6)
  001FD2  52aeffd8             addq.l   #$1, -$28(a6)
  001FD6  202effd8             move.l   -$28(a6), d0
  001FDA  5380                 subq.l   #$1, d0
  001FDC  2f00                 move.l   d0, -(a7)
  001FDE  2f2effd0             move.l   -$30(a6), -(a7)
  001FE2  4ead02ca             jsr      $2ca(a5)                        ; -> CODE 5 JT85
  001FE6  defc0012             adda.w   #$12, a7
  001FEA  06ae0000000affd4     addi.l   #$a, -$2c(a6)
  001FF2  6000fee0             bra.w    loc_1ED4

loc_1FF6:
  001FF6  4efa0074             jmp      loc_206C(pc)

loc_1FFA:
  001FFA  206effd0             movea.l  -$30(a6), a0
  001FFE  226effd0             movea.l  -$30(a6), a1
  002002  d1fc0000000e         adda.l   #$e, a0
  002008  2288                 move.l   a0, (a1)
  00200A  486eff46             pea.l    -$ba(a6)
  00200E  a86f                 _OpenPort                                ; trap $A86F
  002010  2f2effd0             move.l   -$30(a6), -(a7)
  002014  a875                 _SetPortBits                             ; trap $A875
  002016  206effd0             movea.l  -$30(a6), a0
  00201A  2d680006ff56         move.l   $6(a0), -$aa(a6)
  002020  2d68000aff5a         move.l   $a(a0), -$a6(a6)
  002026  206effd4             movea.l  -$2c(a6), a0
  00202A  2f10                 move.l   (a0), -(a7)
  00202C  486eff56             pea.l    -$aa(a6)
  002030  a8f6                 _DrawPicture                             ; trap $A8F6
  002032  486eff46             pea.l    -$ba(a6)
  002036  a87d                 _ClosePort                               ; trap $A87D
  002038  42aeffe4             clr.l    -$1c(a6)
  00203C  4efa002e             jmp      loc_206C(pc)

loc_2040:
  002040  2d7c0000000cffe4     move.l   #$c, -$1c(a6)
  002048  4efa0022             jmp      loc_206C(pc)

loc_204C:
  00204C  0c000002             cmpi.b   #$2, d0
  002050  6700fda8             beq.w    loc_1DFA
  002054  0c000003             cmpi.b   #$3, d0
  002058  6700fe3a             beq.w    loc_1E94
  00205C  0c000004             cmpi.b   #$4, d0
  002060  6700fdfc             beq.w    loc_1E5E
  002064  0c00000c             cmpi.b   #$c, d0
  002068  6790                 beq.b    loc_1FFA
  00206A  60d4                 bra.b    loc_2040

loc_206C:
  00206C  206efff0             movea.l  -$10(a6), a0
  002070  a02a                 _HUnlock                                 ; trap $A02A
  002072  206effec             movea.l  -$14(a6), a0
  002076  a02a                 _HUnlock                                 ; trap $A02A
  002078  206efff4             movea.l  -$c(a6), a0
  00207C  20aeffec             move.l   -$14(a6), (a0)
  002080  202effe4             move.l   -$1c(a6), d0
  002084  6000fc14             bra.w    loc_1C9A

JT177:
  002088  4e56ffac             link.w   a6, #$ffac
  00208C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  002092  202efff4             move.l   -$c(a6), d0
  002096  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00209A  2d40fff0             move.l   d0, -$10(a6)
  00209E  206efff4             movea.l  -$c(a6), a0
  0020A2  2050                 movea.l  (a0), a0
  0020A4  226efff4             movea.l  -$c(a6), a1
  0020A8  2251                 movea.l  (a1), a1
  0020AA  1029000d             move.b   $d(a1), d0
  0020AE  e508                 lsl.b    #$2, d0
  0020B0  024000ff             andi.w   #$ff, d0
  0020B4  02800000ffff         andi.l   #$ffff, d0
  0020BA  d1c0                 adda.l   d0, a0
  0020BC  d1fc00000010         adda.l   #$10, a0
  0020C2  2d48ffe4             move.l   a0, -$1c(a6)
  0020C6  206effe4             movea.l  -$1c(a6), a0
  0020CA  43eeffd4             lea.l    -$2c(a6), a1
  0020CE  7010                 moveq    #$10, d0
  0020D0  a02e                 _BlockMove                               ; trap $A02E
  0020D2  206effe4             movea.l  -$1c(a6), a0
  0020D6  d1fc0000000e         adda.l   #$e, a0
  0020DC  2d48ffd4             move.l   a0, -$2c(a6)
  0020E0  206efff4             movea.l  -$c(a6), a0
  0020E4  2050                 movea.l  (a0), a0
  0020E6  1028000d             move.b   $d(a0), d0
  0020EA  e508                 lsl.b    #$2, d0
  0020EC  06000010             addi.b   #$10, d0
  0020F0  222efff0             move.l   -$10(a6), d1
  0020F4  e589                 lsl.l    #$2, d1
  0020F6  0280000000ff         andi.l   #$ff, d0
  0020FC  d081                 add.l    d1, d0
  0020FE  2d40ffec             move.l   d0, -$14(a6)
  002102  206efff4             movea.l  -$c(a6), a0
  002106  202effec             move.l   -$14(a6), d0
  00210A  a024                 _SetHandleSize                           ; trap $A024
  00210C  3e380a60             move.w   $a60.w, d7
  002110  67000008             beq.w    loc_211A
  002114  7003                 moveq    #$3, d0

loc_2116:
  002116  4e5e                 unlk     a6
  002118  4e75                 rts

loc_211A:
  00211A  206efff4             movea.l  -$c(a6), a0
  00211E  2050                 movea.l  (a0), a0
  002120  20aeffec             move.l   -$14(a6), (a0)
  002124  206efff4             movea.l  -$c(a6), a0
  002128  a029                 _HLock                                   ; trap $A029
  00212A  206efff4             movea.l  -$c(a6), a0
  00212E  2010                 move.l   (a0), d0
  002130  d0aeffec             add.l    -$14(a6), d0
  002134  5980                 subq.l   #$4, d0
  002136  2d40ffe8             move.l   d0, -$18(a6)
  00213A  53aefff0             subq.l   #$1, -$10(a6)

loc_213E:
  00213E  0cae00000007fff0     cmpi.l   #$7, -$10(a6)
  002146  6f000024             ble.w    loc_216C
  00214A  53aefff0             subq.l   #$1, -$10(a6)
  00214E  222efff0             move.l   -$10(a6), d1
  002152  5281                 addq.l   #$1, d1
  002154  486effd4             pea.l    -$2c(a6)
  002158  201f                 move.l   (a7)+, d0
  00215A  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00215E  59aeffe8             subq.l   #$4, -$18(a6)
  002162  206effe8             movea.l  -$18(a6), a0
  002166  21400004             move.l   d0, $4(a0)
  00216A  60d2                 bra.b    loc_213E

loc_216C:
  00216C  41eeffe2             lea.l    -$1e(a6), a0
  002170  2d48ffd4             move.l   a0, -$2c(a6)

loc_2174:
  002174  2e2efff0             move.l   -$10(a6), d7
  002178  6d000024             blt.w    loc_219E
  00217C  53aefff0             subq.l   #$1, -$10(a6)
  002180  222efff0             move.l   -$10(a6), d1
  002184  5281                 addq.l   #$1, d1
  002186  486effd4             pea.l    -$2c(a6)
  00218A  201f                 move.l   (a7)+, d0
  00218C  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  002190  59aeffe8             subq.l   #$4, -$18(a6)
  002194  206effe8             movea.l  -$18(a6), a0
  002198  21400004             move.l   d0, $4(a0)
  00219C  60d6                 bra.b    loc_2174

loc_219E:
  00219E  206efff4             movea.l  -$c(a6), a0
  0021A2  a02a                 _HUnlock                                 ; trap $A02A
  0021A4  206efff4             movea.l  -$c(a6), a0
  0021A8  2050                 movea.l  (a0), a0
  0021AA  117c0002000c         move.b   #$2, $c(a0)
  0021B0  4280                 clr.l    d0
  0021B2  6000ff62             bra.w    loc_2116

JT169:
  0021B6  4e56ffac             link.w   a6, #$ffac
  0021BA  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0021C0  202efff4             move.l   -$c(a6), d0
  0021C4  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0021C8  2d40fff0             move.l   d0, -$10(a6)
  0021CC  206efff4             movea.l  -$c(a6), a0
  0021D0  2050                 movea.l  (a0), a0
  0021D2  226efff4             movea.l  -$c(a6), a1
  0021D6  2251                 movea.l  (a1), a1
  0021D8  1029000d             move.b   $d(a1), d0
  0021DC  e508                 lsl.b    #$2, d0
  0021DE  024000ff             andi.w   #$ff, d0
  0021E2  02800000ffff         andi.l   #$ffff, d0
  0021E8  d1c0                 adda.l   d0, a0
  0021EA  d1fc00000010         adda.l   #$10, a0
  0021F0  2d48ffe4             move.l   a0, -$1c(a6)
  0021F4  206effe4             movea.l  -$1c(a6), a0
  0021F8  43eeffd4             lea.l    -$2c(a6), a1
  0021FC  7010                 moveq    #$10, d0
  0021FE  a02e                 _BlockMove                               ; trap $A02E
  002200  206effe4             movea.l  -$1c(a6), a0
  002204  d1fc0000000e         adda.l   #$e, a0
  00220A  2d48ffd4             move.l   a0, -$2c(a6)
  00220E  206efff4             movea.l  -$c(a6), a0
  002212  2050                 movea.l  (a0), a0
  002214  1028000d             move.b   $d(a0), d0
  002218  e508                 lsl.b    #$2, d0
  00221A  06000010             addi.b   #$10, d0
  00221E  720a                 moveq    #$a, d1
  002220  242efff0             move.l   -$10(a6), d2
  002224  c540                 exg.l    d2, d0
  002226  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00222A  2001                 move.l   d1, d0
  00222C  c540                 exg.l    d2, d0
  00222E  0280000000ff         andi.l   #$ff, d0
  002234  d082                 add.l    d2, d0
  002236  2d40ffec             move.l   d0, -$14(a6)
  00223A  206efff4             movea.l  -$c(a6), a0
  00223E  202effec             move.l   -$14(a6), d0
  002242  a024                 _SetHandleSize                           ; trap $A024
  002244  3e380a60             move.w   $a60.w, d7
  002248  67000008             beq.w    loc_2252
  00224C  7003                 moveq    #$3, d0

loc_224E:
  00224E  4e5e                 unlk     a6
  002250  4e75                 rts

loc_2252:
  002252  206efff4             movea.l  -$c(a6), a0
  002256  2050                 movea.l  (a0), a0
  002258  20aeffec             move.l   -$14(a6), (a0)
  00225C  206efff4             movea.l  -$c(a6), a0
  002260  a029                 _HLock                                   ; trap $A029
  002262  206efff4             movea.l  -$c(a6), a0
  002266  2010                 move.l   (a0), d0
  002268  d0aeffec             add.l    -$14(a6), d0
  00226C  04800000000a         subi.l   #$a, d0
  002272  2d40ffe8             move.l   d0, -$18(a6)
  002276  53aefff0             subq.l   #$1, -$10(a6)

loc_227A:
  00227A  0cae00000007fff0     cmpi.l   #$7, -$10(a6)
  002282  6f00002e             ble.w    loc_22B2
  002286  53aefff0             subq.l   #$1, -$10(a6)
  00228A  222efff0             move.l   -$10(a6), d1
  00228E  5281                 addq.l   #$1, d1
  002290  486effd4             pea.l    -$2c(a6)
  002294  201f                 move.l   (a7)+, d0
  002296  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  00229A  04ae0000000affe8     subi.l   #$a, -$18(a6)
  0022A2  206effe8             movea.l  -$18(a6), a0
  0022A6  d1fc0000000a         adda.l   #$a, a0
  0022AC  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0022B0  60c8                 bra.b    loc_227A

loc_22B2:
  0022B2  41eeffe2             lea.l    -$1e(a6), a0
  0022B6  2d48ffd4             move.l   a0, -$2c(a6)

loc_22BA:
  0022BA  2e2efff0             move.l   -$10(a6), d7
  0022BE  6d00002e             blt.w    loc_22EE
  0022C2  53aefff0             subq.l   #$1, -$10(a6)
  0022C6  222efff0             move.l   -$10(a6), d1
  0022CA  5281                 addq.l   #$1, d1
  0022CC  486effd4             pea.l    -$2c(a6)
  0022D0  201f                 move.l   (a7)+, d0
  0022D2  4ead029a             jsr      $29a(a5)                        ; -> CODE 5 JT79
  0022D6  04ae0000000affe8     subi.l   #$a, -$18(a6)
  0022DE  206effe8             movea.l  -$18(a6), a0
  0022E2  d1fc0000000a         adda.l   #$a, a0
  0022E8  4ead004a             jsr      $4a(a5)                         ; -> CODE 1 _L2X (JT5)
  0022EC  60cc                 bra.b    loc_22BA

loc_22EE:
  0022EE  206efff4             movea.l  -$c(a6), a0
  0022F2  a02a                 _HUnlock                                 ; trap $A02A
  0022F4  206efff4             movea.l  -$c(a6), a0
  0022F8  2050                 movea.l  (a0), a0
  0022FA  117c0003000c         move.b   #$3, $c(a0)
  002300  4280                 clr.l    d0
  002302  6000ff4a             bra.w    loc_224E
  002306  2600                 move.l   d0, d3
  002308  4000                 negx.b   d0
  00230A  2500                 move.l   d0, -(a2)
  00230C  c700                 abcd.b   d0, d3
  00230E  3fff                 dc.w $3FFF
  002310  8000                 or.b     d0, d0
  002312  00000000             ori.b    #$0, d0
  002316  0000401d             ori.b    #$1d, d0
  00231A  ffff                 dc.w     $ffff
  00231C  fff0                 dc.w     $fff0
  00231E  00000000             ori.b    #$0, d0
  002322  00000000             ori.b    #$0, d0
  002326  00000000             ori.b    #$0, d0
  00232A  0000                 ori.b    #$aa, d0
