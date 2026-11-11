; CODE 5  (8476 bytes; first jump-table entry at A5+$0210, 27 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT73:
  000000  4e56ffd0             link.w   a6, #$ffd0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  41edf130             lea.l    -$ed0(a5), a0
  00000C  302df12e             move.w   -$ed2(a5), d0
  000010  c1fc019a             muls.w   #$19a, d0
  000014  d1c0                 adda.l   d0, a0
  000016  202800a8             move.l   $a8(a0), d0
  00001A  4efa0026             jmp      loc_0042(pc)

loc_001E:
  00001E  4eba009c             jsr      JT67(pc)
  000022  41edf130             lea.l    -$ed0(a5), a0
  000026  302df12e             move.w   -$ed2(a5), d0
  00002A  c1fc019a             muls.w   #$19a, d0
  00002E  d1c0                 adda.l   d0, a0
  000030  206800b0             movea.l  $b0(a0), a0
  000034  2050                 movea.l  (a0), a0
  000036  20280004             move.l   $4(a0), d0

loc_003A:
  00003A  4e5e                 unlk     a6
  00003C  4e75                 rts
  00003E  4efa000a             jmp      loc_004A(pc)

loc_0042:
  000042  0c8000000001         cmpi.l   #$1, d0
  000048  67d4                 beq.b    loc_001E

loc_004A:
  00004A  4280                 clr.l    d0
  00004C  60ec                 bra.b    loc_003A

JT87:
  00004E  4e56ffd0             link.w   a6, #$ffd0
  000052  2d4efffc             move.l   a6, -$4(a6)
  000056  41edf130             lea.l    -$ed0(a5), a0
  00005A  302df12e             move.w   -$ed2(a5), d0
  00005E  c1fc019a             muls.w   #$19a, d0
  000062  d1c0                 adda.l   d0, a0
  000064  202800a8             move.l   $a8(a0), d0
  000068  4efa0046             jmp      loc_00B0(pc)

loc_006C:
  00006C  49edf130             lea.l    -$ed0(a5), a4
  000070  302df12e             move.w   -$ed2(a5), d0
  000074  c1fc019a             muls.w   #$19a, d0
  000078  d9c0                 adda.l   d0, a4
  00007A  286c00b0             movea.l  $b0(a4), a4
  00007E  2854                 movea.l  (a4), a4
  000080  2e2c0004             move.l   $4(a4), d7
  000084  67000022             beq.w    loc_00A8
  000088  53ac0004             subq.l   #$1, $4(a4)
  00008C  204c                 movea.l  a4, a0
  00008E  52a8000c             addq.l   #$1, $c(a0)
  000092  2028000c             move.l   $c(a0), d0
  000096  5380                 subq.l   #$1, d0
  000098  204c                 movea.l  a4, a0
  00009A  d1c0                 adda.l   d0, a0
  00009C  10280010             move.b   $10(a0), d0
  0000A0  4880                 ext.w    d0
  0000A2  48c0                 ext.l    d0

loc_00A4:
  0000A4  4e5e                 unlk     a6
  0000A6  4e75                 rts

loc_00A8:
  0000A8  4280                 clr.l    d0
  0000AA  60f8                 bra.b    loc_00A4
  0000AC  4efa000a             jmp      loc_00B8(pc)

loc_00B0:
  0000B0  0c8000000001         cmpi.l   #$1, d0
  0000B6  67b4                 beq.b    loc_006C

loc_00B8:
  0000B8  4280                 clr.l    d0
  0000BA  60e8                 bra.b    loc_00A4

JT67:
  0000BC  4e56ffc0             link.w   a6, #$ffc0
  0000C0  2d4efffc             move.l   a6, -$4(a6)
  0000C4  41edf130             lea.l    -$ed0(a5), a0
  0000C8  302df12e             move.w   -$ed2(a5), d0
  0000CC  c1fc019a             muls.w   #$19a, d0
  0000D0  d1c0                 adda.l   d0, a0
  0000D2  2d6800b4fff4         move.l   $b4(a0), -$c(a6)
  0000D8  206efff4             movea.l  -$c(a6), a0
  0000DC  2d50fff0             move.l   (a0), -$10(a6)
  0000E0  206efff0             movea.l  -$10(a6), a0
  0000E4  2d680004ffec         move.l   $4(a0), -$14(a6)
  0000EA  2e280004             move.l   $4(a0), d7
  0000EE  67000092             beq.w    loc_0182
  0000F2  206efff4             movea.l  -$c(a6), a0
  0000F6  a029                 _HLock                                   ; trap $A029
  0000F8  41edf130             lea.l    -$ed0(a5), a0
  0000FC  302df12e             move.w   -$ed2(a5), d0
  000100  c1fc019a             muls.w   #$19a, d0
  000104  d1c0                 adda.l   d0, a0
  000106  2d6800a4ffe8         move.l   $a4(a0), -$18(a6)
  00010C  2f3c00007fff         move.l   #$7fff, -(a7)
  000112  2f3c00007fff         move.l   #$7fff, -(a7)
  000118  2f2effe8             move.l   -$18(a6), -(a7)
  00011C  a9d1                 _TESetSelect                             ; trap $A9D1
  00011E  206efff0             movea.l  -$10(a6), a0
  000122  226efff0             movea.l  -$10(a6), a1
  000126  d1e9000c             adda.l   $c(a1), a0
  00012A  d1fc00000010         adda.l   #$10, a0
  000130  2f08                 move.l   a0, -(a7)
  000132  2f2effec             move.l   -$14(a6), -(a7)
  000136  2f2effe8             move.l   -$18(a6), -(a7)
  00013A  a9de                 _TEInsert                                ; trap $A9DE
  00013C  2f3c00007fff         move.l   #$7fff, -(a7)
  000142  2f3c00007fff         move.l   #$7fff, -(a7)
  000148  2f2effe8             move.l   -$18(a6), -(a7)
  00014C  a9d1                 _TESetSelect                             ; trap $A9D1
  00014E  206efff0             movea.l  -$10(a6), a0
  000152  42a8000c             clr.l    $c(a0)
  000156  206efff0             movea.l  -$10(a6), a0
  00015A  42a80008             clr.l    $8(a0)
  00015E  206efff0             movea.l  -$10(a6), a0
  000162  42a80004             clr.l    $4(a0)
  000166  206efff4             movea.l  -$c(a6), a0
  00016A  a02a                 _HUnlock                                 ; trap $A02A
  00016C  41edf130             lea.l    -$ed0(a5), a0
  000170  302df12e             move.w   -$ed2(a5), d0
  000174  c1fc019a             muls.w   #$19a, d0
  000178  d1c0                 adda.l   d0, a0
  00017A  202800a4             move.l   $a4(a0), d0
  00017E  4ead01b2             jsr      $1b2(a5)                        ; -> CODE 3 JT50

loc_0182:
  000182  4e5e                 unlk     a6
  000184  4e75                 rts

JT71:
  000186  4e56ffc8             link.w   a6, #$ffc8
  00018A  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000190  206efff4             movea.l  -$c(a6), a0
  000194  2d50fff0             move.l   (a0), -$10(a6)
  000198  206efff0             movea.l  -$10(a6), a0
  00019C  2068003e             movea.l  $3e(a0), a0
  0001A0  226efff0             movea.l  -$10(a6), a1
  0001A4  3029003c             move.w   $3c(a1), d0
  0001A8  5340                 subq.w   #$1, d0
  0001AA  2050                 movea.l  (a0), a0
  0001AC  d0c0                 adda.w   d0, a0
  0001AE  0c10000d             cmpi.b   #$d, (a0)
  0001B2  66000008             bne.w    loc_01BC
  0001B6  4280                 clr.l    d0

loc_01B8:
  0001B8  4e5e                 unlk     a6
  0001BA  4e75                 rts

loc_01BC:
  0001BC  206efff0             movea.l  -$10(a6), a0
  0001C0  226efff0             movea.l  -$10(a6), a1
  0001C4  246efff0             movea.l  -$10(a6), a2
  0001C8  302a005e             move.w   $5e(a2), d0
  0001CC  5340                 subq.w   #$1, d0
  0001CE  48c0                 ext.l    d0
  0001D0  e388                 lsl.l    #$1, d0
  0001D2  d3c0                 adda.l   d0, a1
  0001D4  3028003c             move.w   $3c(a0), d0
  0001D8  90690060             sub.w    $60(a1), d0
  0001DC  48c0                 ext.l    d0
  0001DE  60d8                 bra.b    loc_01B8

JT69:
  0001E0  4e56ffc8             link.w   a6, #$ffc8
  0001E4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0001EA  41edf130             lea.l    -$ed0(a5), a0
  0001EE  302df12e             move.w   -$ed2(a5), d0
  0001F2  c1fc019a             muls.w   #$19a, d0
  0001F6  d1c0                 adda.l   d0, a0
  0001F8  202800ac             move.l   $ac(a0), d0
  0001FC  4efa00ea             jmp      loc_02E8(pc)

loc_0200:
  000200  41edf130             lea.l    -$ed0(a5), a0
  000204  302df12e             move.w   -$ed2(a5), d0
  000208  c1fc019a             muls.w   #$19a, d0
  00020C  d1c0                 adda.l   d0, a0
  00020E  2d6800b4fff0         move.l   $b4(a0), -$10(a6)
  000214  0c2e0008fff7         cmpi.b   #$8, -$9(a6)
  00021A  66000026             bne.w    loc_0242
  00021E  4ebafe9c             jsr      JT67(pc)
  000222  102efff7             move.b   -$9(a6), d0
  000226  4880                 ext.w    d0
  000228  3f00                 move.w   d0, -(a7)
  00022A  41edf130             lea.l    -$ed0(a5), a0
  00022E  302df12e             move.w   -$ed2(a5), d0
  000232  c1fc019a             muls.w   #$19a, d0
  000236  d1c0                 adda.l   d0, a0
  000238  2f2800a4             move.l   $a4(a0), -(a7)
  00023C  a9dc                 _TEKey                                   ; trap $A9DC
  00023E  4efa0064             jmp      loc_02A4(pc)

loc_0242:
  000242  122efff7             move.b   -$9(a6), d1
  000246  4881                 ext.w    d1
  000248  48c1                 ext.l    d1
  00024A  202efff0             move.l   -$10(a6), d0
  00024E  4ead0082             jsr      $82(a5)                         ; -> CODE 1 JT12
  000252  0c2e000dfff7         cmpi.b   #$d, -$9(a6)
  000258  6600000a             bne.w    loc_0264
  00025C  4ebafe5e             jsr      JT67(pc)
  000260  4efa0042             jmp      loc_02A4(pc)

loc_0264:
  000264  41edf130             lea.l    -$ed0(a5), a0
  000268  302df12e             move.w   -$ed2(a5), d0
  00026C  c1fc019a             muls.w   #$19a, d0
  000270  d1c0                 adda.l   d0, a0
  000272  202800a4             move.l   $a4(a0), d0
  000276  4ebaff0e             jsr      JT71(pc)
  00027A  206efff0             movea.l  -$10(a6), a0
  00027E  2050                 movea.l  (a0), a0
  000280  d0a80004             add.l    $4(a0), d0
  000284  41edf130             lea.l    -$ed0(a5), a0
  000288  322df12e             move.w   -$ed2(a5), d1
  00028C  c3fc019a             muls.w   #$19a, d1
  000290  d1c1                 adda.l   d1, a0
  000292  b0a80150             cmp.l    $150(a0), d0
  000296  6d00000c             blt.w    loc_02A4
  00029A  700d                 moveq    #$d, d0
  00029C  4ebaff42             jsr      JT69(pc)

loc_02A0:
  0002A0  4e5e                 unlk     a6
  0002A2  4e75                 rts

loc_02A4:
  0002A4  4efa0056             jmp      loc_02FC(pc)

loc_02A8:
  0002A8  41eefff7             lea.l    -$9(a6), a0
  0002AC  43edf130             lea.l    -$ed0(a5), a1
  0002B0  302df12e             move.w   -$ed2(a5), d0
  0002B4  c1fc019a             muls.w   #$19a, d0
  0002B8  d3c0                 adda.l   d0, a1
  0002BA  226900d0             movea.l  $d0(a1), a1
  0002BE  7001                 moveq    #$1, d0
  0002C0  a9ef                 _PtrAndHand                              ; trap $A9EF
  0002C2  4a40                 tst.w    d0
  0002C4  67000006             beq.w    loc_02CC
  0002C8  7003                 moveq    #$3, d0
  0002CA  60d4                 bra.b    loc_02A0

loc_02CC:
  0002CC  4efa002e             jmp      loc_02FC(pc)

loc_02D0:
  0002D0  102efff7             move.b   -$9(a6), d0
  0002D4  4880                 ext.w    d0
  0002D6  48c0                 ext.l    d0
  0002D8  4ead02fa             jsr      $2fa(a5)                        ; -> CODE 7 JT91
  0002DC  4efa001e             jmp      loc_02FC(pc)

loc_02E0:
  0002E0  7011                 moveq    #$11, d0
  0002E2  60bc                 bra.b    loc_02A0
  0002E4  4efa0016             jmp      loc_02FC(pc)

loc_02E8:
  0002E8  0680ffffffff         addi.l   #$ffffffff, d0
  0002EE  6700ff10             beq.w    loc_0200
  0002F2  5b80                 subq.l   #$5, d0
  0002F4  67b2                 beq.b    loc_02A8
  0002F6  5380                 subq.l   #$1, d0
  0002F8  67d6                 beq.b    loc_02D0
  0002FA  60e4                 bra.b    loc_02E0

loc_02FC:
  0002FC  4280                 clr.l    d0
  0002FE  60a0                 bra.b    loc_02A0

JT80:
  000300  4e56ffc8             link.w   a6, #$ffc8
  000304  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)

loc_030A:
  00030A  53aefff4             subq.l   #$1, -$c(a6)
  00030E  202efff4             move.l   -$c(a6), d0
  000312  5280                 addq.l   #$1, d0
  000314  4a80                 tst.l    d0
  000316  67000018             beq.w    loc_0330
  00031A  52aefff0             addq.l   #$1, -$10(a6)
  00031E  206efff0             movea.l  -$10(a6), a0
  000322  1028ffff             move.b   -$1(a0), d0
  000326  4880                 ext.w    d0
  000328  48c0                 ext.l    d0
  00032A  4ebafeb4             jsr      JT69(pc)
  00032E  60da                 bra.b    loc_030A

loc_0330:
  000330  4e5e                 unlk     a6
  000332  4e75                 rts

JT78:
  000334  4e56ff9a             link.w   a6, #$ff9a
  000338  48ee601fffe4         movem.l  d0-d4/a5-a6, -$1c(a6)
  00033E  0c2e000dffef         cmpi.b   #$d, -$11(a6)
  000344  6706                 beq.b    loc_034C
  000346  0c2e000effef         cmpi.b   #$e, -$11(a6)

loc_034C:
  00034C  6600007e             bne.w    loc_03CC
  000350  0cad00007fffedcc     cmpi.l   #$7fff, -$1234(a5)
  000358  6f000008             ble.w    loc_0362
  00035C  7009                 moveq    #$9, d0

loc_035E:
  00035E  4e5e                 unlk     a6
  000360  4e75                 rts

loc_0362:
  000362  2e2efff4             move.l   -$c(a6), d7
  000366  6600000a             bne.w    loc_0372
  00036A  42aeffd8             clr.l    -$28(a6)
  00036E  4efa0050             jmp      loc_03C0(pc)

loc_0372:
  000372  202dedcc             move.l   -$1234(a5), d0
  000376  e888                 lsr.l    #$4, d0
  000378  222dedcc             move.l   -$1234(a5), d1
  00037C  02810000000f         andi.l   #$f, d1
  000382  4a81                 tst.l    d1
  000384  6706                 beq.b    loc_038C
  000386  123c0001             move.b   #$1, d1
  00038A  6002                 bra.b    loc_038E

loc_038C:
  00038C  4201                 clr.b    d1

loc_038E:
  00038E  4881                 ext.w    d1
  000390  48c1                 ext.l    d1
  000392  d081                 add.l    d1, d0
  000394  2d40ffd8             move.l   d0, -$28(a6)
  000398  202effd8             move.l   -$28(a6), d0
  00039C  e388                 lsl.l    #$1, d0
  00039E  2d40ffd8             move.l   d0, -$28(a6)
  0003A2  3d40ffc2             move.w   d0, -$3e(a6)
  0003A6  202dedcc             move.l   -$1234(a5), d0
  0003AA  222efff4             move.l   -$c(a6), d1
  0003AE  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  0003B2  202effd8             move.l   -$28(a6), d0
  0003B6  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0003BA  2001                 move.l   d1, d0
  0003BC  2d40ffd8             move.l   d0, -$28(a6)

loc_03C0:
  0003C0  06ae0000000effd8     addi.l   #$e, -$28(a6)
  0003C8  4efa002a             jmp      loc_03F4(pc)

loc_03CC:
  0003CC  102effef             move.b   -$11(a6), d0
  0003D0  024000ff             andi.w   #$ff, d0
  0003D4  41edfba2             lea.l    -$45e(a5), a0
  0003D8  02800000ffff         andi.l   #$ffff, d0
  0003DE  d1c0                 adda.l   d0, a0
  0003E0  202efff4             move.l   -$c(a6), d0
  0003E4  1210                 move.b   (a0), d1
  0003E6  0281000000ff         andi.l   #$ff, d1
  0003EC  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0003F0  2d41ffd8             move.l   d1, -$28(a6)

loc_03F4:
  0003F4  102efff3             move.b   -$d(a6), d0
  0003F8  e508                 lsl.b    #$2, d0
  0003FA  0280000000ff         andi.l   #$ff, d0
  000400  d1aeffd8             add.l    d0, -$28(a6)
  000404  06ae00000010ffd8     addi.l   #$10, -$28(a6)
  00040C  202effd8             move.l   -$28(a6), d0
  000410  a122                 _NewHandle                               ; trap $A122
  000412  2d48ffe0             move.l   a0, -$20(a6)
  000416  2e2effe0             move.l   -$20(a6), d7
  00041A  66000008             bne.w    loc_0424
  00041E  7003                 moveq    #$3, d0
  000420  6000ff3c             bra.w    loc_035E

loc_0424:
  000424  206effe0             movea.l  -$20(a6), a0
  000428  a029                 _HLock                                   ; trap $A029
  00042A  206effe0             movea.l  -$20(a6), a0
  00042E  2d50ffd0             move.l   (a0), -$30(a6)
  000432  206effd0             movea.l  -$30(a6), a0
  000436  20aeffd8             move.l   -$28(a6), (a0)
  00043A  206effd0             movea.l  -$30(a6), a0
  00043E  116effef000c         move.b   -$11(a6), $c(a0)
  000444  206effd0             movea.l  -$30(a6), a0
  000448  116efff3000d         move.b   -$d(a6), $d(a0)
  00044E  206effd0             movea.l  -$30(a6), a0
  000452  4268000e             clr.w    $e(a0)
  000456  206effd0             movea.l  -$30(a6), a0
  00045A  42a80004             clr.l    $4(a0)
  00045E  2e2effe8             move.l   -$18(a6), d7
  000462  6700007e             beq.w    loc_04E2
  000466  202effe8             move.l   -$18(a6), d0
  00046A  4ead01f2             jsr      $1f2(a5)                        ; -> CODE 4 JT58
  00046E  2d40ffd4             move.l   d0, -$2c(a6)
  000472  202effd4             move.l   -$2c(a6), d0
  000476  a122                 _NewHandle                               ; trap $A122
  000478  226effd0             movea.l  -$30(a6), a1
  00047C  23480008             move.l   a0, $8(a1)
  000480  206effd0             movea.l  -$30(a6), a0
  000484  2e280008             move.l   $8(a0), d7
  000488  6600000e             bne.w    loc_0498
  00048C  2d7c00000003ffc4     move.l   #$3, -$3c(a6)
  000494  4efa025c             jmp      loc_06F2(pc)

loc_0498:
  000498  206effe8             movea.l  -$18(a6), a0
  00049C  226effd0             movea.l  -$30(a6), a1
  0004A0  22690008             movea.l  $8(a1), a1
  0004A4  2251                 movea.l  (a1), a1
  0004A6  202effd4             move.l   -$2c(a6), d0
  0004AA  a02e                 _BlockMove                               ; trap $A02E
  0004AC  206effd0             movea.l  -$30(a6), a0
  0004B0  08a800070004         bclr.b   #$7, $4(a0)

loc_04B6:
  0004B6  2e2effd4             move.l   -$2c(a6), d7
  0004BA  67000022             beq.w    loc_04DE
  0004BE  53aeffd4             subq.l   #$1, -$2c(a6)
  0004C2  206effe8             movea.l  -$18(a6), a0
  0004C6  d1eeffd4             adda.l   -$2c(a6), a0
  0004CA  0c1000ef             cmpi.b   #$ef, (a0)
  0004CE  6600000c             bne.w    loc_04DC
  0004D2  206effd0             movea.l  -$30(a6), a0
  0004D6  08e800040004         bset.b   #$4, $4(a0)

loc_04DC:
  0004DC  60d8                 bra.b    loc_04B6

loc_04DE:
  0004DE  4efa0014             jmp      loc_04F4(pc)

loc_04E2:
  0004E2  206effd0             movea.l  -$30(a6), a0
  0004E6  42a80008             clr.l    $8(a0)
  0004EA  206effd0             movea.l  -$30(a6), a0
  0004EE  08e800070004         bset.b   #$7, $4(a0)

loc_04F4:
  0004F4  42aeffd4             clr.l    -$2c(a6)

loc_04F8:
  0004F8  102efff3             move.b   -$d(a6), d0
  0004FC  0280000000ff         andi.l   #$ff, d0
  000502  b0aeffd4             cmp.l    -$2c(a6), d0
  000506  63000018             bls.w    loc_0520
  00050A  206effd0             movea.l  -$30(a6), a0
  00050E  202effd4             move.l   -$2c(a6), d0
  000512  e588                 lsl.l    #$2, d0
  000514  d1c0                 adda.l   d0, a0
  000516  42a80010             clr.l    $10(a0)
  00051A  52aeffd4             addq.l   #$1, -$2c(a6)
  00051E  60d8                 bra.b    loc_04F8

loc_0520:
  000520  102effef             move.b   -$11(a6), d0
  000524  4efa0196             jmp      loc_06BC(pc)
  000528  206effd0             movea.l  -$30(a6), a0
  00052C  08e800060004         bset.b   #$6, $4(a0)
  000532  206effd0             movea.l  -$30(a6), a0
  000536  117c0001000d         move.b   #$1, $d(a0)
  00053C  2d6effd0ffcc         move.l   -$30(a6), -$34(a6)
  000542  206effcc             movea.l  -$34(a6), a0
  000546  217c000000030010     move.l   #$3, $10(a0)
  00054E  206effcc             movea.l  -$34(a6), a0
  000552  d1fc00000014         adda.l   #$14, a0
  000558  2008                 move.l   a0, d0
  00055A  41fa1baa             lea.l    $2106(pc), a0
  00055E  2208                 move.l   a0, d1
  000560  7407                 moveq    #$7, d2
  000562  7601                 moveq    #$1, d3
  000564  4284                 clr.l    d4
  000566  4ebafdcc             jsr      JT78(pc)
  00056A  2d40ffc4             move.l   d0, -$3c(a6)
  00056E  2e2effc4             move.l   -$3c(a6), d7
  000572  67000006             beq.w    loc_057A
  000576  4efa017a             jmp      loc_06F2(pc)

loc_057A:
  00057A  206effcc             movea.l  -$34(a6), a0
  00057E  d1fc00000018         adda.l   #$18, a0
  000584  2008                 move.l   a0, d0
  000586  41fa1b83             lea.l    $210b(pc), a0
  00058A  2208                 move.l   a0, d1
  00058C  740b                 moveq    #$b, d2
  00058E  7601                 moveq    #$1, d3
  000590  4284                 clr.l    d4
  000592  4ebafda0             jsr      JT78(pc)
  000596  2d40ffc4             move.l   d0, -$3c(a6)
  00059A  2e2effc4             move.l   -$3c(a6), d7
  00059E  67000006             beq.w    loc_05A6
  0005A2  4efa014e             jmp      loc_06F2(pc)

loc_05A6:
  0005A6  206effcc             movea.l  -$34(a6), a0
  0005AA  d1fc0000001c         adda.l   #$1c, a0
  0005B0  2008                 move.l   a0, d0
  0005B2  41fa1b5c             lea.l    $2110(pc), a0
  0005B6  2208                 move.l   a0, d1
  0005B8  740a                 moveq    #$a, d2
  0005BA  7601                 moveq    #$1, d3
  0005BC  4284                 clr.l    d4
  0005BE  4ebafd74             jsr      JT78(pc)
  0005C2  2d40ffc4             move.l   d0, -$3c(a6)
  0005C6  2e2effc4             move.l   -$3c(a6), d7
  0005CA  67000006             beq.w    loc_05D2
  0005CE  4efa0122             jmp      loc_06F2(pc)

loc_05D2:
  0005D2  4efa0112             jmp      loc_06E6(pc)
  0005D6  206effd0             movea.l  -$30(a6), a0
  0005DA  117c0001000d         move.b   #$1, $d(a0)
  0005E0  206effd0             movea.l  -$30(a6), a0
  0005E4  216efff40010         move.l   -$c(a6), $10(a0)
  0005EA  2d6effd0ffc8         move.l   -$30(a6), -$38(a6)
  0005F0  2e2efff4             move.l   -$c(a6), d7
  0005F4  67000044             beq.w    loc_063A
  0005F8  206effd0             movea.l  -$30(a6), a0
  0005FC  08e800060004         bset.b   #$6, $4(a0)
  000602  206effc8             movea.l  -$38(a6), a0
  000606  d1fc00000014         adda.l   #$14, a0
  00060C  2008                 move.l   a0, d0
  00060E  4281                 clr.l    d1
  000610  7407                 moveq    #$7, d2
  000612  7601                 moveq    #$1, d3
  000614  4284                 clr.l    d4
  000616  4ebafd1c             jsr      JT78(pc)
  00061A  2d40ffc4             move.l   d0, -$3c(a6)
  00061E  2e2effc4             move.l   -$3c(a6), d7
  000622  67000006             beq.w    loc_062A
  000626  4efa00ca             jmp      loc_06F2(pc)

loc_062A:
  00062A  206effc8             movea.l  -$38(a6), a0
  00062E  20680014             movea.l  $14(a0), a0
  000632  2050                 movea.l  (a0), a0
  000634  08a800070004         bclr.b   #$7, $4(a0)

loc_063A:
  00063A  4efa00aa             jmp      loc_06E6(pc)
  00063E  206effd0             movea.l  -$30(a6), a0
  000642  117c0001000d         move.b   #$1, $d(a0)
  000648  206effd0             movea.l  -$30(a6), a0
  00064C  216efff40010         move.l   -$c(a6), $10(a0)
  000652  4efa0092             jmp      loc_06E6(pc)
  000656  206effd0             movea.l  -$30(a6), a0
  00065A  226effd0             movea.l  -$30(a6), a1
  00065E  1029000d             move.b   $d(a1), d0
  000662  e508                 lsl.b    #$2, d0
  000664  024000ff             andi.w   #$ff, d0
  000668  02800000ffff         andi.l   #$ffff, d0
  00066E  d1c0                 adda.l   d0, a0
  000670  d1fc00000010         adda.l   #$10, a0
  000676  2d48ffd0             move.l   a0, -$30(a6)
  00067A  206effd0             movea.l  -$30(a6), a0
  00067E  42680006             clr.w    $6(a0)
  000682  206effd0             movea.l  -$30(a6), a0
  000686  42680008             clr.w    $8(a0)
  00068A  206effd0             movea.l  -$30(a6), a0
  00068E  316dedce000c         move.w   -$1232(a5), $c(a0)
  000694  202dedcc             move.l   -$1234(a5), d0
  000698  222efff4             move.l   -$c(a6), d1
  00069C  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  0006A0  206effd0             movea.l  -$30(a6), a0
  0006A4  3141000a             move.w   d1, $a(a0)
  0006A8  302effc2             move.w   -$3e(a6), d0
  0006AC  02407fff             andi.w   #$7fff, d0
  0006B0  206effd0             movea.l  -$30(a6), a0
  0006B4  31400004             move.w   d0, $4(a0)
  0006B8  4efa002c             jmp      loc_06E6(pc)

loc_06BC:
  0006BC  024000ff             andi.w   #$ff, d0
  0006C0  0640fff9             addi.w   #$fff9, d0
  0006C4  0c400007             cmpi.w   #$7, d0
  0006C8  6200001c             bhi.w    loc_06E6
  0006CC  e348                 lsl.w    #$1, d0
  0006CE  303b0006             move.w   $6d6(pc, d0.w), d0
  0006D2  4efb0002             jmp      $6d6(pc, d0.w)
  0006D6  ff68                 dc.w     $ff68
  0006D8  ff00                 dc.w     $ff00
  0006DA  fe52                 dc.w     $fe52
  0006DC  ff68                 dc.w     $ff68
  0006DE  ff68                 dc.w     $ff68
  0006E0  0010ff80             ori.b    #$80, (a0)
  0006E4  ff80                 dc.w     $ff80

loc_06E6:
  0006E6  206effe4             movea.l  -$1c(a6), a0
  0006EA  20aeffe0             move.l   -$20(a6), (a0)
  0006EE  42aeffc4             clr.l    -$3c(a6)

loc_06F2:
  0006F2  206effe0             movea.l  -$20(a6), a0
  0006F6  a02a                 _HUnlock                                 ; trap $A02A
  0006F8  202effc4             move.l   -$3c(a6), d0
  0006FC  6000fc60             bra.w    loc_035E

JT74:
  000700  4e56ffa4             link.w   a6, #$ffa4
  000704  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00070A  486effec             pea.l    -$14(a6)
  00070E  201f                 move.l   (a7)+, d0
  000710  222efff4             move.l   -$c(a6), d1
  000714  7409                 moveq    #$9, d2
  000716  7601                 moveq    #$1, d3
  000718  7803                 moveq    #$3, d4
  00071A  4ebafc18             jsr      JT78(pc)
  00071E  2d40ffe8             move.l   d0, -$18(a6)
  000722  2e2effe8             move.l   -$18(a6), d7
  000726  6700000a             beq.w    loc_0732
  00072A  202effe8             move.l   -$18(a6), d0

loc_072E:
  00072E  4e5e                 unlk     a6
  000730  4e75                 rts

loc_0732:
  000732  206efff0             movea.l  -$10(a6), a0
  000736  20aeffec             move.l   -$14(a6), (a0)
  00073A  42a7                 clr.l    -(a7)
  00073C  3f3c0143             move.w   #$143, -(a7)
  000740  41edf130             lea.l    -$ed0(a5), a0
  000744  302df12e             move.w   -$ed2(a5), d0
  000748  c1fc019a             muls.w   #$19a, d0
  00074C  d1c0                 adda.l   d0, a0
  00074E  5088                 addq.l   #$8, a0
  000750  2f08                 move.l   a0, -(a7)
  000752  2f3cffffffff         move.l   #$ffffffff, -(a7)
  000758  a9bd                 _GetNewWindow                            ; trap $A9BD
  00075A  205f                 movea.l  (a7)+, a0
  00075C  2d48ffe0             move.l   a0, -$20(a6)
  000760  41edf130             lea.l    -$ed0(a5), a0
  000764  302df12e             move.w   -$ed2(a5), d0
  000768  c1fc019a             muls.w   #$19a, d0
  00076C  d1c0                 adda.l   d0, a0
  00076E  216effe00004         move.l   -$20(a6), $4(a0)
  000774  206effe0             movea.l  -$20(a6), a0
  000778  317c0080006c         move.w   #$80, $6c(a0)
  00077E  2f2effe0             move.l   -$20(a6), -(a7)
  000782  302df12e             move.w   -$ed2(a5), d0
  000786  48c0                 ext.l    d0
  000788  2f00                 move.l   d0, -(a7)
  00078A  a918                 _SetWRefCon                              ; trap $A918
  00078C  2f2effe0             move.l   -$20(a6), -(a7)
  000790  2f2efff4             move.l   -$c(a6), -(a7)
  000794  a91a                 _SetWTitle                               ; trap $A91A
  000796  41edf130             lea.l    -$ed0(a5), a0
  00079A  302df12e             move.w   -$ed2(a5), d0
  00079E  c1fc019a             muls.w   #$19a, d0
  0007A2  d1c0                 adda.l   d0, a0
  0007A4  117cffff00d4         move.b   #$ff, $d4(a0)
  0007AA  41edf130             lea.l    -$ed0(a5), a0
  0007AE  302df12e             move.w   -$ed2(a5), d0
  0007B2  c1fc019a             muls.w   #$19a, d0
  0007B6  d1c0                 adda.l   d0, a0
  0007B8  217c41504c7700d6     move.l   #$41504c77, $d6(a0)
  0007C0  41edf130             lea.l    -$ed0(a5), a0
  0007C4  302df12e             move.w   -$ed2(a5), d0
  0007C8  c1fc019a             muls.w   #$19a, d0
  0007CC  d1c0                 adda.l   d0, a0
  0007CE  426800dc             clr.w    $dc(a0)
  0007D2  41edf130             lea.l    -$ed0(a5), a0
  0007D6  302df12e             move.w   -$ed2(a5), d0
  0007DA  c1fc019a             muls.w   #$19a, d0
  0007DE  d1c0                 adda.l   d0, a0
  0007E0  426800da             clr.w    $da(a0)
  0007E4  206efff4             movea.l  -$c(a6), a0
  0007E8  43edf130             lea.l    -$ed0(a5), a1
  0007EC  302df12e             move.w   -$ed2(a5), d0
  0007F0  c1fc019a             muls.w   #$19a, d0
  0007F4  d3c0                 adda.l   d0, a1
  0007F6  d3fc000000de         adda.l   #$de, a1
  0007FC  7040                 moveq    #$40, d0
  0007FE  a02e                 _BlockMove                               ; trap $A02E
  000800  2f2effe0             move.l   -$20(a6), -(a7)
  000804  a873                 _SetPort                                 ; trap $A873
  000806  3e2df12e             move.w   -$ed2(a5), d7
  00080A  6700003e             beq.w    loc_084A
  00080E  206effe0             movea.l  -$20(a6), a0
  000812  2d680010ffd8         move.l   $10(a0), -$28(a6)
  000818  2d680014ffdc         move.l   $14(a0), -$24(a6)
  00081E  486effd8             pea.l    -$28(a6)
  000822  a870                 _LocalToGlobal                           ; trap $A870
  000824  302df12e             move.w   -$ed2(a5), d0
  000828  c1fc0014             muls.w   #$14, d0
  00082C  d16effd8             add.w    d0, -$28(a6)
  000830  302df12e             move.w   -$ed2(a5), d0
  000834  e748                 lsl.w    #$3, d0
  000836  d16effda             add.w    d0, -$26(a6)
  00083A  2f2effe0             move.l   -$20(a6), -(a7)
  00083E  3f2effda             move.w   -$26(a6), -(a7)
  000842  3f2effd8             move.w   -$28(a6), -(a7)
  000846  4227                 clr.b    -(a7)
  000848  a91b                 _MoveWindow                              ; trap $A91B

loc_084A:
  00084A  203c000000a6         move.l   #$a6, d0
  000850  a122                 _NewHandle                               ; trap $A122
  000852  43edf130             lea.l    -$ed0(a5), a1
  000856  302df12e             move.w   -$ed2(a5), d0
  00085A  c1fc019a             muls.w   #$19a, d0
  00085E  d3c0                 adda.l   d0, a1
  000860  234800b0             move.l   a0, $b0(a1)
  000864  41edf130             lea.l    -$ed0(a5), a0
  000868  302df12e             move.w   -$ed2(a5), d0
  00086C  c1fc019a             muls.w   #$19a, d0
  000870  d1c0                 adda.l   d0, a0
  000872  206800b0             movea.l  $b0(a0), a0
  000876  2d50ffe4             move.l   (a0), -$1c(a6)
  00087A  206effe4             movea.l  -$1c(a6), a0
  00087E  42a8000c             clr.l    $c(a0)
  000882  206effe4             movea.l  -$1c(a6), a0
  000886  42a80004             clr.l    $4(a0)
  00088A  206effe4             movea.l  -$1c(a6), a0
  00088E  42a80008             clr.l    $8(a0)
  000892  203c00000110         move.l   #$110, d0
  000898  a122                 _NewHandle                               ; trap $A122
  00089A  43edf130             lea.l    -$ed0(a5), a1
  00089E  302df12e             move.w   -$ed2(a5), d0
  0008A2  c1fc019a             muls.w   #$19a, d0
  0008A6  d3c0                 adda.l   d0, a1
  0008A8  234800b4             move.l   a0, $b4(a1)
  0008AC  41edf130             lea.l    -$ed0(a5), a0
  0008B0  302df12e             move.w   -$ed2(a5), d0
  0008B4  c1fc019a             muls.w   #$19a, d0
  0008B8  d1c0                 adda.l   d0, a0
  0008BA  206800b4             movea.l  $b4(a0), a0
  0008BE  2d50ffe4             move.l   (a0), -$1c(a6)
  0008C2  206effe4             movea.l  -$1c(a6), a0
  0008C6  42a8000c             clr.l    $c(a0)
  0008CA  206effe4             movea.l  -$1c(a6), a0
  0008CE  42a80004             clr.l    $4(a0)
  0008D2  206effe4             movea.l  -$1c(a6), a0
  0008D6  42a80008             clr.l    $8(a0)
  0008DA  41edf130             lea.l    -$ed0(a5), a0
  0008DE  302df12e             move.w   -$ed2(a5), d0
  0008E2  c1fc019a             muls.w   #$19a, d0
  0008E6  d1c0                 adda.l   d0, a0
  0008E8  d1fc000000b8         adda.l   #$b8, a0
  0008EE  2008                 move.l   a0, d0
  0008F0  41fa1823             lea.l    $2115(pc), a0
  0008F4  2208                 move.l   a0, d1
  0008F6  7401                 moveq    #$1, d2
  0008F8  7601                 moveq    #$1, d3
  0008FA  4284                 clr.l    d4
  0008FC  4ebafa36             jsr      JT78(pc)
  000900  2d40ffe8             move.l   d0, -$18(a6)
  000904  2e2effe8             move.l   -$18(a6), d7
  000908  6700000a             beq.w    loc_0914
  00090C  202effe8             move.l   -$18(a6), d0
  000910  6000fe1c             bra.w    loc_072E

loc_0914:
  000914  3f3c00f2             move.w   #$f2, -(a7)
  000918  a887                 _TextFont                                ; trap $A887
  00091A  206effe0             movea.l  -$20(a6), a0
  00091E  2d680010ffd8         move.l   $10(a0), -$28(a6)
  000924  2d680014ffdc         move.l   $14(a0), -$24(a6)
  00092A  046e000fffde         subi.w   #$f, -$22(a6)
  000930  046e000fffdc         subi.w   #$f, -$24(a6)
  000936  2d6effd8ffd0         move.l   -$28(a6), -$30(a6)
  00093C  2d6effdcffd4         move.l   -$24(a6), -$2c(a6)
  000942  586effd2             addq.w   #$4, -$2e(a6)
  000946  3d7c0480ffd6         move.w   #$480, -$2a(a6)
  00094C  42a7                 clr.l    -(a7)
  00094E  486effd0             pea.l    -$30(a6)
  000952  486effd8             pea.l    -$28(a6)
  000956  a9d2                 _TENew                                   ; trap $A9D2
  000958  205f                 movea.l  (a7)+, a0
  00095A  43edf130             lea.l    -$ed0(a5), a1
  00095E  302df12e             move.w   -$ed2(a5), d0
  000962  c1fc019a             muls.w   #$19a, d0
  000966  d3c0                 adda.l   d0, a1
  000968  234800a4             move.l   a0, $a4(a1)
  00096C  41edf130             lea.l    -$ed0(a5), a0
  000970  302df12e             move.w   -$ed2(a5), d0
  000974  c1fc019a             muls.w   #$19a, d0
  000978  d1c0                 adda.l   d0, a0
  00097A  206800a4             movea.l  $a4(a0), a0
  00097E  2050                 movea.l  (a0), a0
  000980  317cffff0048         move.w   #$ffff, $48(a0)
  000986  206effe0             movea.l  -$20(a6), a0
  00098A  2d680010ffd8         move.l   $10(a0), -$28(a6)
  000990  2d680014ffdc         move.l   $14(a0), -$24(a6)
  000996  302effde             move.w   -$22(a6), d0
  00099A  0440000f             subi.w   #$f, d0
  00099E  3d40ffda             move.w   d0, -$26(a6)
  0009A2  526effde             addq.w   #$1, -$22(a6)
  0009A6  046e000effdc         subi.w   #$e, -$24(a6)
  0009AC  536effd8             subq.w   #$1, -$28(a6)
  0009B0  42a7                 clr.l    -(a7)
  0009B2  2f2effe0             move.l   -$20(a6), -(a7)
  0009B6  486effd8             pea.l    -$28(a6)
  0009BA  487a175e             pea.l    $211a(pc)
  0009BE  1f3cffff             move.b   #$ff, -(a7)
  0009C2  4267                 clr.w    -(a7)
  0009C4  4267                 clr.w    -(a7)
  0009C6  302effd4             move.w   -$2c(a6), d0
  0009CA  0440000c             subi.w   #$c, d0
  0009CE  3f00                 move.w   d0, -(a7)
  0009D0  3f3c0010             move.w   #$10, -(a7)
  0009D4  42a7                 clr.l    -(a7)
  0009D6  a954                 _NewControl                              ; trap $A954
  0009D8  205f                 movea.l  (a7)+, a0
  0009DA  43edf130             lea.l    -$ed0(a5), a1
  0009DE  302df12e             move.w   -$ed2(a5), d0
  0009E2  c1fc019a             muls.w   #$19a, d0
  0009E6  d3c0                 adda.l   d0, a1
  0009E8  2348013a             move.l   a0, $13a(a1)
  0009EC  206effe0             movea.l  -$20(a6), a0
  0009F0  2d680010ffd8         move.l   $10(a0), -$28(a6)
  0009F6  2d680014ffdc         move.l   $14(a0), -$24(a6)
  0009FC  302effdc             move.w   -$24(a6), d0
  000A00  0440000f             subi.w   #$f, d0
  000A04  3d40ffd8             move.w   d0, -$28(a6)
  000A08  536effda             subq.w   #$1, -$26(a6)
  000A0C  046e000effde         subi.w   #$e, -$22(a6)
  000A12  526effdc             addq.w   #$1, -$24(a6)
  000A16  42a7                 clr.l    -(a7)
  000A18  2f2effe0             move.l   -$20(a6), -(a7)
  000A1C  486effd8             pea.l    -$28(a6)
  000A20  487a16f8             pea.l    $211a(pc)
  000A24  1f3cffff             move.b   #$ff, -(a7)
  000A28  4267                 clr.w    -(a7)
  000A2A  4267                 clr.w    -(a7)
  000A2C  302effd6             move.w   -$2a(a6), d0
  000A30  5f40                 subq.w   #$7, d0
  000A32  3f00                 move.w   d0, -(a7)
  000A34  3f3c0010             move.w   #$10, -(a7)
  000A38  42a7                 clr.l    -(a7)
  000A3A  a954                 _NewControl                              ; trap $A954
  000A3C  205f                 movea.l  (a7)+, a0
  000A3E  43edf130             lea.l    -$ed0(a5), a1
  000A42  302df12e             move.w   -$ed2(a5), d0
  000A46  c1fc019a             muls.w   #$19a, d0
  000A4A  d3c0                 adda.l   d0, a1
  000A4C  23480136             move.l   a0, $136(a1)
  000A50  41edf130             lea.l    -$ed0(a5), a0
  000A54  302df12e             move.w   -$ed2(a5), d0
  000A58  c1fc019a             muls.w   #$19a, d0
  000A5C  d1c0                 adda.l   d0, a0
  000A5E  08a800050198         bclr.b   #$5, $198(a0)
  000A64  41edf130             lea.l    -$ed0(a5), a0
  000A68  302df12e             move.w   -$ed2(a5), d0
  000A6C  c1fc019a             muls.w   #$19a, d0
  000A70  d1c0                 adda.l   d0, a0
  000A72  217c0000000100ac     move.l   #$1, $ac(a0)
  000A7A  41edf130             lea.l    -$ed0(a5), a0
  000A7E  302df12e             move.w   -$ed2(a5), d0
  000A82  c1fc019a             muls.w   #$19a, d0
  000A86  d1c0                 adda.l   d0, a0
  000A88  217c0000000100a8     move.l   #$1, $a8(a0)
  000A90  41edf130             lea.l    -$ed0(a5), a0
  000A94  302df12e             move.w   -$ed2(a5), d0
  000A98  c1fc019a             muls.w   #$19a, d0
  000A9C  d1c0                 adda.l   d0, a0
  000A9E  08a800030198         bclr.b   #$3, $198(a0)
  000AA4  41edf130             lea.l    -$ed0(a5), a0
  000AA8  302df12e             move.w   -$ed2(a5), d0
  000AAC  c1fc019a             muls.w   #$19a, d0
  000AB0  d1c0                 adda.l   d0, a0
  000AB2  08a800020198         bclr.b   #$2, $198(a0)
  000AB8  41edf130             lea.l    -$ed0(a5), a0
  000ABC  302df12e             move.w   -$ed2(a5), d0
  000AC0  c1fc019a             muls.w   #$19a, d0
  000AC4  d1c0                 adda.l   d0, a0
  000AC6  08a800060198         bclr.b   #$6, $198(a0)
  000ACC  41edf130             lea.l    -$ed0(a5), a0
  000AD0  302df12e             move.w   -$ed2(a5), d0
  000AD4  c1fc019a             muls.w   #$19a, d0
  000AD8  d1c0                 adda.l   d0, a0
  000ADA  08e800040198         bset.b   #$4, $198(a0)
  000AE0  41edf130             lea.l    -$ed0(a5), a0
  000AE4  302df12e             move.w   -$ed2(a5), d0
  000AE8  c1fc019a             muls.w   #$19a, d0
  000AEC  d1c0                 adda.l   d0, a0
  000AEE  08a800070198         bclr.b   #$7, $198(a0)
  000AF4  41edf130             lea.l    -$ed0(a5), a0
  000AF8  302df12e             move.w   -$ed2(a5), d0
  000AFC  c1fc019a             muls.w   #$19a, d0
  000B00  d1c0                 adda.l   d0, a0
  000B02  217cffffffff012a     move.l   #$ffffffff, $12a(a0)
  000B0A  41edf130             lea.l    -$ed0(a5), a0
  000B0E  302df12e             move.w   -$ed2(a5), d0
  000B12  c1fc019a             muls.w   #$19a, d0
  000B16  d1c0                 adda.l   d0, a0
  000B18  42a8012e             clr.l    $12e(a0)
  000B1C  41edf130             lea.l    -$ed0(a5), a0
  000B20  302df12e             move.w   -$ed2(a5), d0
  000B24  c1fc019a             muls.w   #$19a, d0
  000B28  d1c0                 adda.l   d0, a0
  000B2A  4268017e             clr.w    $17e(a0)
  000B2E  41edf130             lea.l    -$ed0(a5), a0
  000B32  302df12e             move.w   -$ed2(a5), d0
  000B36  c1fc019a             muls.w   #$19a, d0
  000B3A  d1c0                 adda.l   d0, a0
  000B3C  42680180             clr.w    $180(a0)
  000B40  41edf130             lea.l    -$ed0(a5), a0
  000B44  302df12e             move.w   -$ed2(a5), d0
  000B48  c1fc019a             muls.w   #$19a, d0
  000B4C  d1c0                 adda.l   d0, a0
  000B4E  4268018e             clr.w    $18e(a0)
  000B52  41edf130             lea.l    -$ed0(a5), a0
  000B56  302df12e             move.w   -$ed2(a5), d0
  000B5A  c1fc019a             muls.w   #$19a, d0
  000B5E  d1c0                 adda.l   d0, a0
  000B60  42a80190             clr.l    $190(a0)
  000B64  52adf798             addq.l   #$1, -$868(a5)
  000B68  4280                 clr.l    d0
  000B6A  6000fbc2             bra.w    loc_072E

JT81:
  000B6E  4e56ffd0             link.w   a6, #$ffd0
  000B72  2d4efffc             move.l   a6, -$4(a6)
  000B76  2840                 movea.l  d0, a4
  000B78  b9edfb9e             cmpa.l   -$462(a5), a4
  000B7C  66000032             bne.w    loc_0BB0
  000B80  2054                 movea.l  (a4), a0
  000B82  082800070004         btst.b   #$7, $4(a0)
  000B88  67000008             beq.w    loc_0B92
  000B8C  4280                 clr.l    d0

loc_0B8E:
  000B8E  4e5e                 unlk     a6
  000B90  4e75                 rts

loc_0B92:
  000B92  42adfb9e             clr.l    -$462(a5)
  000B96  2e2dfafe             move.l   -$502(a5), d7
  000B9A  67000014             beq.w    loc_0BB0
  000B9E  48e70238             movem.l  d6/a2-a4, -(a7)
  000BA2  2f2dfafe             move.l   -$502(a5), -(a7)
  000BA6  a92d                 _CloseWindow                             ; trap $A92D
  000BA8  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000BAC  42adfafe             clr.l    -$502(a5)

loc_0BB0:
  000BB0  2654                 movea.l  (a4), a3
  000BB2  266b0008             movea.l  $8(a3), a3
  000BB6  2e0b                 move.l   a3, d7
  000BB8  67000010             beq.w    loc_0BCA
  000BBC  48e70238             movem.l  d6/a2-a4, -(a7)
  000BC0  206effc8             movea.l  -$38(a6), a0
  000BC4  a023                 _DisposeHandle                           ; trap $A023
  000BC6  4cdf1c40             movem.l  (a7)+, d6/a2-a4

loc_0BCA:
  000BCA  2054                 movea.l  (a4), a0
  000BCC  1028000c             move.b   $c(a0), d0
  000BD0  4efa0292             jmp      loc_0E64(pc)
  000BD4  48e70238             movem.l  d6/a2-a4, -(a7)
  000BD8  206effcc             movea.l  -$34(a6), a0
  000BDC  a029                 _HLock                                   ; trap $A029
  000BDE  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000BE2  2054                 movea.l  (a4), a0
  000BE4  2c280010             move.l   $10(a0), d6
  000BE8  2454                 movea.l  (a4), a2
  000BEA  2054                 movea.l  (a4), a0
  000BEC  1028000d             move.b   $d(a0), d0
  000BF0  e508                 lsl.b    #$2, d0
  000BF2  024000ff             andi.w   #$ff, d0
  000BF6  02800000ffff         andi.l   #$ffff, d0
  000BFC  d5c0                 adda.l   d0, a2
  000BFE  204a                 movea.l  a2, a0
  000C00  d1fc00000010         adda.l   #$10, a0
  000C06  2448                 movea.l  a0, a2

loc_0C08:
  000C08  2e06                 move.l   d6, d7
  000C0A  6f00002c             ble.w    loc_0C38
  000C0E  0c120025             cmpi.b   #$25, (a2)
  000C12  6700000a             beq.w    loc_0C1E
  000C16  5386                 subq.l   #$1, d6
  000C18  528a                 addq.l   #$1, a2
  000C1A  4efa001a             jmp      loc_0C36(pc)

loc_0C1E:
  000C1E  528a                 addq.l   #$1, a2
  000C20  48e70238             movem.l  d6/a2-a4, -(a7)
  000C24  206effc4             movea.l  -$3c(a6), a0
  000C28  2010                 move.l   (a0), d0
  000C2A  4ebaff42             jsr      JT81(pc)
  000C2E  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000C32  5a8a                 addq.l   #$5, a2
  000C34  5b86                 subq.l   #$5, d6

loc_0C36:
  000C36  60d0                 bra.b    loc_0C08

loc_0C38:
  000C38  48e70238             movem.l  d6/a2-a4, -(a7)
  000C3C  206effcc             movea.l  -$34(a6), a0
  000C40  a02a                 _HUnlock                                 ; trap $A02A
  000C42  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000C46  4efa0246             jmp      loc_0E8E(pc)
  000C4A  48e70238             movem.l  d6/a2-a4, -(a7)
  000C4E  206effcc             movea.l  -$34(a6), a0
  000C52  a029                 _HLock                                   ; trap $A029
  000C54  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000C58  2454                 movea.l  (a4), a2
  000C5A  2054                 movea.l  (a4), a0
  000C5C  1028000d             move.b   $d(a0), d0
  000C60  e508                 lsl.b    #$2, d0
  000C62  024000ff             andi.w   #$ff, d0
  000C66  02800000ffff         andi.l   #$ffff, d0
  000C6C  d5c0                 adda.l   d0, a2
  000C6E  204a                 movea.l  a2, a0
  000C70  d1fc00000010         adda.l   #$10, a0
  000C76  2448                 movea.l  a0, a2
  000C78  48e70238             movem.l  d6/a2-a4, -(a7)
  000C7C  202effcc             move.l   -$34(a6), d0
  000C80  4eba024a             jsr      JT63(pc)
  000C84  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000C88  2c00                 move.l   d0, d6

loc_0C8A:
  000C8A  5386                 subq.l   #$1, d6
  000C8C  2006                 move.l   d6, d0
  000C8E  5280                 addq.l   #$1, d0
  000C90  4a80                 tst.l    d0
  000C92  6700001e             beq.w    loc_0CB2
  000C96  2652                 movea.l  (a2), a3
  000C98  2e0b                 move.l   a3, d7
  000C9A  67000012             beq.w    loc_0CAE
  000C9E  48e70238             movem.l  d6/a2-a4, -(a7)
  000CA2  202effc8             move.l   -$38(a6), d0
  000CA6  4eba01fa             jsr      JT86(pc)
  000CAA  4cdf1c40             movem.l  (a7)+, d6/a2-a4

loc_0CAE:
  000CAE  588a                 addq.l   #$4, a2
  000CB0  60d8                 bra.b    loc_0C8A

loc_0CB2:
  000CB2  48e70238             movem.l  d6/a2-a4, -(a7)
  000CB6  206effcc             movea.l  -$34(a6), a0
  000CBA  a02a                 _HUnlock                                 ; trap $A02A
  000CBC  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000CC0  4efa01cc             jmp      loc_0E8E(pc)
  000CC4  2054                 movea.l  (a4), a0
  000CC6  3e28000e             move.w   $e(a0), d7
  000CCA  67000006             beq.w    loc_0CD2
  000CCE  4efa01be             jmp      loc_0E8E(pc)

loc_0CD2:
  000CD2  48e70238             movem.l  d6/a2-a4, -(a7)
  000CD6  206effcc             movea.l  -$34(a6), a0
  000CDA  a029                 _HLock                                   ; trap $A029
  000CDC  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000CE0  48e70238             movem.l  d6/a2-a4, -(a7)
  000CE4  202effcc             move.l   -$34(a6), d0
  000CE8  4eba01e2             jsr      JT63(pc)
  000CEC  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000CF0  2c00                 move.l   d0, d6
  000CF2  0c8600000001         cmpi.l   #$1, d6
  000CF8  6c000006             bge.w    loc_0D00
  000CFC  4efa0190             jmp      loc_0E8E(pc)

loc_0D00:
  000D00  2454                 movea.l  (a4), a2
  000D02  2054                 movea.l  (a4), a0
  000D04  1028000d             move.b   $d(a0), d0
  000D08  e508                 lsl.b    #$2, d0
  000D0A  024000ff             andi.w   #$ff, d0
  000D0E  02800000ffff         andi.l   #$ffff, d0
  000D14  d5c0                 adda.l   d0, a2
  000D16  204a                 movea.l  a2, a0
  000D18  d1fc00000010         adda.l   #$10, a0
  000D1E  2448                 movea.l  a0, a2
  000D20  2652                 movea.l  (a2), a3
  000D22  2e0b                 move.l   a3, d7
  000D24  67000010             beq.w    loc_0D36
  000D28  48e70238             movem.l  d6/a2-a4, -(a7)
  000D2C  206effc8             movea.l  -$38(a6), a0
  000D30  a023                 _DisposeHandle                           ; trap $A023
  000D32  4cdf1c40             movem.l  (a7)+, d6/a2-a4

loc_0D36:
  000D36  0c8600000002         cmpi.l   #$2, d6
  000D3C  6c000006             bge.w    loc_0D44
  000D40  4efa014c             jmp      loc_0E8E(pc)

loc_0D44:
  000D44  588a                 addq.l   #$4, a2
  000D46  2652                 movea.l  (a2), a3
  000D48  2e0b                 move.l   a3, d7
  000D4A  67000010             beq.w    loc_0D5C
  000D4E  48e70238             movem.l  d6/a2-a4, -(a7)
  000D52  206effc8             movea.l  -$38(a6), a0
  000D56  a023                 _DisposeHandle                           ; trap $A023
  000D58  4cdf1c40             movem.l  (a7)+, d6/a2-a4

loc_0D5C:
  000D5C  5586                 subq.l   #$2, d6

loc_0D5E:
  000D5E  5386                 subq.l   #$1, d6
  000D60  2006                 move.l   d6, d0
  000D62  5280                 addq.l   #$1, d0
  000D64  4a80                 tst.l    d0
  000D66  67000018             beq.w    loc_0D80
  000D6A  588a                 addq.l   #$4, a2
  000D6C  48e70238             movem.l  d6/a2-a4, -(a7)
  000D70  206effc4             movea.l  -$3c(a6), a0
  000D74  2010                 move.l   (a0), d0
  000D76  4ebafdf6             jsr      JT81(pc)
  000D7A  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000D7E  60de                 bra.b    loc_0D5E

loc_0D80:
  000D80  48e70238             movem.l  d6/a2-a4, -(a7)
  000D84  206effcc             movea.l  -$34(a6), a0
  000D88  a02a                 _HUnlock                                 ; trap $A02A
  000D8A  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000D8E  4efa00fe             jmp      loc_0E8E(pc)
  000D92  48e70238             movem.l  d6/a2-a4, -(a7)
  000D96  206effcc             movea.l  -$34(a6), a0
  000D9A  2050                 movea.l  (a0), a0
  000D9C  20280018             move.l   $18(a0), d0
  000DA0  4ebafdcc             jsr      JT81(pc)
  000DA4  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000DA8  48e70238             movem.l  d6/a2-a4, -(a7)
  000DAC  206effcc             movea.l  -$34(a6), a0
  000DB0  2050                 movea.l  (a0), a0
  000DB2  2028001c             move.l   $1c(a0), d0
  000DB6  4ebafdb6             jsr      JT81(pc)
  000DBA  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000DBE  48e70238             movem.l  d6/a2-a4, -(a7)
  000DC2  206effcc             movea.l  -$34(a6), a0
  000DC6  2050                 movea.l  (a0), a0
  000DC8  20280014             move.l   $14(a0), d0
  000DCC  4ebafda0             jsr      JT81(pc)
  000DD0  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000DD4  4efa00b8             jmp      loc_0E8E(pc)
  000DD8  48e70238             movem.l  d6/a2-a4, -(a7)
  000DDC  206effcc             movea.l  -$34(a6), a0
  000DE0  a029                 _HLock                                   ; trap $A029
  000DE2  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000DE6  2454                 movea.l  (a4), a2
  000DE8  2054                 movea.l  (a4), a0
  000DEA  1028000d             move.b   $d(a0), d0
  000DEE  e508                 lsl.b    #$2, d0
  000DF0  024000ff             andi.w   #$ff, d0
  000DF4  02800000ffff         andi.l   #$ffff, d0
  000DFA  d5c0                 adda.l   d0, a2
  000DFC  204a                 movea.l  a2, a0
  000DFE  d1fc00000010         adda.l   #$10, a0
  000E04  2448                 movea.l  a0, a2
  000E06  48e70238             movem.l  d6/a2-a4, -(a7)
  000E0A  202effcc             move.l   -$34(a6), d0
  000E0E  4eba00bc             jsr      JT63(pc)
  000E12  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000E16  2c00                 move.l   d0, d6

loc_0E18:
  000E18  5386                 subq.l   #$1, d6
  000E1A  2006                 move.l   d6, d0
  000E1C  5280                 addq.l   #$1, d0
  000E1E  4a80                 tst.l    d0
  000E20  67000018             beq.w    loc_0E3A
  000E24  48e70238             movem.l  d6/a2-a4, -(a7)
  000E28  206effc4             movea.l  -$3c(a6), a0
  000E2C  2010                 move.l   (a0), d0
  000E2E  4ebafd3e             jsr      JT81(pc)
  000E32  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000E36  508a                 addq.l   #$8, a2
  000E38  60de                 bra.b    loc_0E18

loc_0E3A:
  000E3A  48e70238             movem.l  d6/a2-a4, -(a7)
  000E3E  206effcc             movea.l  -$34(a6), a0
  000E42  a02a                 _HUnlock                                 ; trap $A02A
  000E44  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000E48  4efa0044             jmp      loc_0E8E(pc)
  000E4C  2654                 movea.l  (a4), a3
  000E4E  266b0018             movea.l  $18(a3), a3
  000E52  48e70238             movem.l  d6/a2-a4, -(a7)
  000E56  206effc8             movea.l  -$38(a6), a0
  000E5A  a023                 _DisposeHandle                           ; trap $A023
  000E5C  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000E60  4efa002c             jmp      loc_0E8E(pc)

loc_0E64:
  000E64  024000ff             andi.w   #$ff, d0
  000E68  0640fffb             addi.w   #$fffb, d0
  000E6C  0c400007             cmpi.w   #$7, d0
  000E70  6200001c             bhi.w    loc_0E8E
  000E74  e348                 lsl.w    #$1, d0
  000E76  303b0006             move.w   $e7e(pc, d0.w), d0
  000E7A  4efb0002             jmp      $e7e(pc, d0.w)
  000E7E  fd56                 dc.w     $fd56
  000E80  fdcc                 dc.w     $fdcc
  000E82  ff5a                 dc.w     $ff5a
  000E84  fe46                 dc.w     $fe46
  000E86  ff14                 dc.w     $ff14
  000E88  fdcc                 dc.w     $fdcc
  000E8A  0010ffce             ori.b    #$ce, (a0)

loc_0E8E:
  000E8E  48e70238             movem.l  d6/a2-a4, -(a7)
  000E92  206effcc             movea.l  -$34(a6), a0
  000E96  a023                 _DisposeHandle                           ; trap $A023
  000E98  4cdf1c40             movem.l  (a7)+, d6/a2-a4
  000E9C  4280                 clr.l    d0
  000E9E  6000fcee             bra.w    loc_0B8E

JT86:
  000EA2  4e56ffcc             link.w   a6, #$ffcc
  000EA6  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000EAC  206efff4             movea.l  -$c(a6), a0
  000EB0  2050                 movea.l  (a0), a0
  000EB2  082800070004         btst.b   #$7, $4(a0)
  000EB8  6700000e             beq.w    loc_0EC8
  000EBC  202efff4             move.l   -$c(a6), d0
  000EC0  4ebafcac             jsr      JT81(pc)

loc_0EC4:
  000EC4  4e5e                 unlk     a6
  000EC6  4e75                 rts

loc_0EC8:
  000EC8  4280                 clr.l    d0
  000ECA  60f8                 bra.b    loc_0EC4

JT63:
  000ECC  4e56ffcc             link.w   a6, #$ffcc
  000ED0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000ED6  286efff4             movea.l  -$c(a6), a4
  000EDA  2854                 movea.l  (a4), a4
  000EDC  102c000c             move.b   $c(a4), d0
  000EE0  4efa00bc             jmp      loc_0F9E(pc)

loc_0EE4:
  000EE4  204c                 movea.l  a4, a0
  000EE6  1028000d             move.b   $d(a0), d0
  000EEA  e508                 lsl.b    #$2, d0
  000EEC  024000ff             andi.w   #$ff, d0
  000EF0  02800000ffff         andi.l   #$ffff, d0
  000EF6  204c                 movea.l  a4, a0
  000EF8  d1c0                 adda.l   d0, a0
  000EFA  d1fc00000010         adda.l   #$10, a0
  000F00  2848                 movea.l  a0, a4
  000F02  302c000c             move.w   $c(a4), d0
  000F06  48c0                 ext.l    d0
  000F08  2c00                 move.l   d0, d6
  000F0A  302c000a             move.w   $a(a4), d0
  000F0E  48c0                 ext.l    d0
  000F10  2206                 move.l   d6, d1
  000F12  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F16  2c01                 move.l   d1, d6
  000F18  4efa009e             jmp      loc_0FB8(pc)

loc_0F1C:
  000F1C  204c                 movea.l  a4, a0
  000F1E  1028000d             move.b   $d(a0), d0
  000F22  e508                 lsl.b    #$2, d0
  000F24  024000ff             andi.w   #$ff, d0
  000F28  02800000ffff         andi.l   #$ffff, d0
  000F2E  204c                 movea.l  a4, a0
  000F30  d1c0                 adda.l   d0, a0
  000F32  d1fc00000010         adda.l   #$10, a0
  000F38  2848                 movea.l  a0, a4
  000F3A  2854                 movea.l  (a4), a4
  000F3C  2854                 movea.l  (a4), a4
  000F3E  204c                 movea.l  a4, a0
  000F40  3c2c0006             move.w   $6(a4), d6
  000F44  9c680002             sub.w    $2(a0), d6
  000F48  48c6                 ext.l    d6
  000F4A  204c                 movea.l  a4, a0
  000F4C  302c0008             move.w   $8(a4), d0
  000F50  90680004             sub.w    $4(a0), d0
  000F54  48c0                 ext.l    d0
  000F56  2206                 move.l   d6, d1
  000F58  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000F5C  2c01                 move.l   d1, d6
  000F5E  4efa0058             jmp      loc_0FB8(pc)

loc_0F62:
  000F62  2c14                 move.l   (a4), d6
  000F64  048600000010         subi.l   #$10, d6
  000F6A  102c000d             move.b   $d(a4), d0
  000F6E  e508                 lsl.b    #$2, d0
  000F70  0280000000ff         andi.l   #$ff, d0
  000F76  9c80                 sub.l    d0, d6
  000F78  102c000c             move.b   $c(a4), d0
  000F7C  024000ff             andi.w   #$ff, d0
  000F80  41edfba2             lea.l    -$45e(a5), a0
  000F84  02800000ffff         andi.l   #$ffff, d0
  000F8A  d1c0                 adda.l   d0, a0
  000F8C  1010                 move.b   (a0), d0
  000F8E  4880                 ext.w    d0
  000F90  48c0                 ext.l    d0
  000F92  2206                 move.l   d6, d1
  000F94  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  000F98  2c01                 move.l   d1, d6
  000F9A  4efa001c             jmp      loc_0FB8(pc)

loc_0F9E:
  000F9E  0c00000c             cmpi.b   #$c, d0
  000FA2  6700ff78             beq.w    loc_0F1C
  000FA6  0c00000d             cmpi.b   #$d, d0
  000FAA  6700ff38             beq.w    loc_0EE4
  000FAE  0c00000e             cmpi.b   #$e, d0
  000FB2  6700ff30             beq.w    loc_0EE4
  000FB6  60aa                 bra.b    loc_0F62

loc_0FB8:
  000FB8  2006                 move.l   d6, d0
  000FBA  4e5e                 unlk     a6
  000FBC  4e75                 rts

JT70:
  000FBE  4e56ffd0             link.w   a6, #$ffd0
  000FC2  2d4efffc             move.l   a6, -$4(a6)
  000FC6  2840                 movea.l  d0, a4
  000FC8  2641                 movea.l  d1, a3
  000FCA  2e02                 move.l   d2, d7
  000FCC  6c000008             bge.w    loc_0FD6
  000FD0  700c                 moveq    #$c, d0

loc_0FD2:
  000FD2  4e5e                 unlk     a6
  000FD4  4e75                 rts

loc_0FD6:
  000FD6  1c2c000d             move.b   $d(a4), d6
  000FDA  e50e                 lsl.b    #$2, d6
  000FDC  06060010             addi.b   #$10, d6
  000FE0  102c000c             move.b   $c(a4), d0
  000FE4  024000ff             andi.w   #$ff, d0
  000FE8  41edfba2             lea.l    -$45e(a5), a0
  000FEC  02800000ffff         andi.l   #$ffff, d0
  000FF2  d1c0                 adda.l   d0, a0
  000FF4  2002                 move.l   d2, d0
  000FF6  1210                 move.b   (a0), d1
  000FF8  4881                 ext.w    d1
  000FFA  48c1                 ext.l    d1
  000FFC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  001000  0286000000ff         andi.l   #$ff, d6
  001006  dc81                 add.l    d1, d6
  001008  bc94                 cmp.l    (a4), d6
  00100A  65000006             bcs.w    loc_1012
  00100E  7007                 moveq    #$7, d0
  001010  60c0                 bra.b    loc_0FD2

loc_1012:
  001012  204c                 movea.l  a4, a0
  001014  d1c6                 adda.l   d6, a0
  001016  2688                 move.l   a0, (a3)
  001018  4280                 clr.l    d0
  00101A  60b6                 bra.b    loc_0FD2

JT79:
  00101C  4e56ffd0             link.w   a6, #$ffd0
  001020  2d4efffc             move.l   a6, -$4(a6)
  001024  2840                 movea.l  d0, a4
  001026  48e74008             movem.l  d1/a4, -(a7)
  00102A  4227                 clr.b    -(a7)
  00102C  206effcc             movea.l  -$34(a6), a0
  001030  3028000c             move.w   $c(a0), d0
  001034  02800000ffff         andi.l   #$ffff, d0
  00103A  222effc8             move.l   -$38(a6), d1
  00103E  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  001042  206effcc             movea.l  -$34(a6), a0
  001046  30280004             move.w   $4(a0), d0
  00104A  02800000ffff         andi.l   #$ffff, d0
  001050  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  001054  d2aeffcc             add.l    -$34(a6), d1
  001058  06810000000e         addi.l   #$e, d1
  00105E  2f01                 move.l   d1, -(a7)
  001060  206effcc             movea.l  -$34(a6), a0
  001064  3028000c             move.w   $c(a0), d0
  001068  02800000ffff         andi.l   #$ffff, d0
  00106E  222effc8             move.l   -$38(a6), d1
  001072  4ead016a             jsr      $16a(a5)                        ; -> CODE 1 LDIVU (JT44)
  001076  2200                 move.l   d0, d1
  001078  2f01                 move.l   d1, -(a7)
  00107A  a85d                 _BitTst                                  ; trap $A85D
  00107C  101f                 move.b   (a7)+, d0
  00107E  4cdf1002             movem.l  (a7)+, d1/a4
  001082  4a00                 tst.b    d0
  001084  6706                 beq.b    loc_108C
  001086  103c0001             move.b   #$1, d0
  00108A  6002                 bra.b    loc_108E

loc_108C:
  00108C  4200                 clr.b    d0

loc_108E:
  00108E  4880                 ext.w    d0
  001090  48c0                 ext.l    d0
  001092  4e5e                 unlk     a6
  001094  4e75                 rts

JT85:
  001096  4e56ffc0             link.w   a6, #$ffc0
  00109A  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  0010A0  2840                 movea.l  d0, a4
  0010A2  3c2c000c             move.w   $c(a4), d6
  0010A6  02860000ffff         andi.l   #$ffff, d6
  0010AC  2001                 move.l   d1, d0
  0010AE  cd41                 exg.l    d6, d1
  0010B0  c141                 exg.l    d0, d1
  0010B2  4ead0182             jsr      $182(a5)                        ; -> CODE 1 LDIVU (JT44)
  0010B6  2001                 move.l   d1, d0
  0010B8  2206                 move.l   d6, d1
  0010BA  342c0004             move.w   $4(a4), d2
  0010BE  02820000ffff         andi.l   #$ffff, d2
  0010C4  c541                 exg.l    d2, d1
  0010C6  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  0010CA  2001                 move.l   d1, d0
  0010CC  2202                 move.l   d2, d1
  0010CE  d08c                 add.l    a4, d0
  0010D0  06800000000e         addi.l   #$e, d0
  0010D6  2c00                 move.l   d0, d6
  0010D8  302c000c             move.w   $c(a4), d0
  0010DC  02800000ffff         andi.l   #$ffff, d0
  0010E2  2401                 move.l   d1, d2
  0010E4  c541                 exg.l    d2, d1
  0010E6  4ead016a             jsr      $16a(a5)                        ; -> CODE 1 LDIVU (JT44)
  0010EA  2200                 move.l   d0, d1
  0010EC  c541                 exg.l    d2, d1
  0010EE  2d42ffe8             move.l   d2, -$18(a6)
  0010F2  2e2efff4             move.l   -$c(a6), d7
  0010F6  67000018             beq.w    loc_1110
  0010FA  48e74208             movem.l  d1/d6/a4, -(a7)
  0010FE  2f2effb8             move.l   -$48(a6), -(a7)
  001102  2f2effe8             move.l   -$18(a6), -(a7)
  001106  a85e                 _BitSet                                  ; trap $A85E
  001108  4cdf1042             movem.l  (a7)+, d1/d6/a4
  00110C  4efa0014             jmp      loc_1122(pc)

loc_1110:
  001110  48e74208             movem.l  d1/d6/a4, -(a7)
  001114  2f2effb8             move.l   -$48(a6), -(a7)
  001118  2f2effe8             move.l   -$18(a6), -(a7)
  00111C  a85f                 _BitClr                                  ; trap $A85F
  00111E  4cdf1042             movem.l  (a7)+, d1/d6/a4

loc_1122:
  001122  4e5e                 unlk     a6
  001124  4e75                 rts

JT88:
  001126  4e56ffac             link.w   a6, #$ffac
  00112A  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  001130  286efff0             movea.l  -$10(a6), a4
  001134  2854                 movea.l  (a4), a4
  001136  102c000c             move.b   $c(a4), d0
  00113A  024000ff             andi.w   #$ff, d0
  00113E  41edfba2             lea.l    -$45e(a5), a0
  001142  02800000ffff         andi.l   #$ffff, d0
  001148  d1c0                 adda.l   d0, a0
  00114A  1010                 move.b   (a0), d0
  00114C  4880                 ext.w    d0
  00114E  48c0                 ext.l    d0
  001150  2d40ffe8             move.l   d0, -$18(a6)
  001154  2d54ffd8             move.l   (a4), -$28(a6)
  001158  202effd8             move.l   -$28(a6), d0
  00115C  048000000010         subi.l   #$10, d0
  001162  2d40ffec             move.l   d0, -$14(a6)
  001166  102c000d             move.b   $d(a4), d0
  00116A  e508                 lsl.b    #$2, d0
  00116C  0280000000ff         andi.l   #$ff, d0
  001172  91aeffec             sub.l    d0, -$14(a6)
  001176  102c000c             move.b   $c(a4), d0
  00117A  024000ff             andi.w   #$ff, d0
  00117E  41edfba2             lea.l    -$45e(a5), a0
  001182  02800000ffff         andi.l   #$ffff, d0
  001188  d1c0                 adda.l   d0, a0
  00118A  1010                 move.b   (a0), d0
  00118C  4880                 ext.w    d0
  00118E  48c0                 ext.l    d0
  001190  222effec             move.l   -$14(a6), d1
  001194  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  001198  2d41ffe4             move.l   d1, -$1c(a6)
  00119C  202efff4             move.l   -$c(a6), d0
  0011A0  90aeffe4             sub.l    -$1c(a6), d0
  0011A4  222effe8             move.l   -$18(a6), d1
  0011A8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0011AC  2d41ffe0             move.l   d1, -$20(a6)
  0011B0  2e2effe0             move.l   -$20(a6), d7
  0011B4  66000008             bne.w    loc_11BE
  0011B8  4280                 clr.l    d0

loc_11BA:
  0011BA  4e5e                 unlk     a6
  0011BC  4e75                 rts

loc_11BE:
  0011BE  2f0c                 move.l   a4, -(a7)
  0011C0  206efff0             movea.l  -$10(a6), a0
  0011C4  a025                 _GetHandleSize                           ; trap $A025
  0011C6  285f                 movea.l  (a7)+, a4
  0011C8  2d40ffdc             move.l   d0, -$24(a6)
  0011CC  202effd8             move.l   -$28(a6), d0
  0011D0  d0aeffe0             add.l    -$20(a6), d0
  0011D4  2d40ffd4             move.l   d0, -$2c(a6)
  0011D8  202effdc             move.l   -$24(a6), d0
  0011DC  b0aeffd4             cmp.l    -$2c(a6), d0
  0011E0  6d08                 blt.b    loc_11EA
  0011E2  0caeffffffa0ffe0     cmpi.l   #$ffffffa0, -$20(a6)

loc_11EA:
  0011EA  6c000022             bge.w    loc_120E
  0011EE  2f0c                 move.l   a4, -(a7)
  0011F0  206efff0             movea.l  -$10(a6), a0
  0011F4  202effd4             move.l   -$2c(a6), d0
  0011F8  068000000010         addi.l   #$10, d0
  0011FE  a024                 _SetHandleSize                           ; trap $A024
  001200  285f                 movea.l  (a7)+, a4
  001202  3e380a60             move.w   $a60.w, d7
  001206  67000006             beq.w    loc_120E
  00120A  7003                 moveq    #$3, d0
  00120C  60ac                 bra.b    loc_11BA

loc_120E:
  00120E  206efff0             movea.l  -$10(a6), a0
  001212  2050                 movea.l  (a0), a0
  001214  20aeffd4             move.l   -$2c(a6), (a0)
  001218  4280                 clr.l    d0
  00121A  609e                 bra.b    loc_11BA

JT62:
  00121C  4e56ffc0             link.w   a6, #$ffc0
  001220  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  001226  206effec             movea.l  -$14(a6), a0
  00122A  2050                 movea.l  (a0), a0
  00122C  2010                 move.l   (a0), d0
  00122E  d0aefff4             add.l    -$c(a6), d0
  001232  2d40ffe8             move.l   d0, -$18(a6)
  001236  2f0c                 move.l   a4, -(a7)
  001238  206effec             movea.l  -$14(a6), a0
  00123C  a025                 _GetHandleSize                           ; trap $A025
  00123E  285f                 movea.l  (a7)+, a4
  001240  b0aeffe8             cmp.l    -$18(a6), d0
  001244  6c000024             bge.w    loc_126A
  001248  2f0c                 move.l   a4, -(a7)
  00124A  206effec             movea.l  -$14(a6), a0
  00124E  202effe8             move.l   -$18(a6), d0
  001252  068000000010         addi.l   #$10, d0
  001258  a024                 _SetHandleSize                           ; trap $A024
  00125A  285f                 movea.l  (a7)+, a4
  00125C  3e380a60             move.w   $a60.w, d7
  001260  67000008             beq.w    loc_126A
  001264  7003                 moveq    #$3, d0

loc_1266:
  001266  4e5e                 unlk     a6
  001268  4e75                 rts

loc_126A:
  00126A  2f0c                 move.l   a4, -(a7)
  00126C  206effec             movea.l  -$14(a6), a0
  001270  a029                 _HLock                                   ; trap $A029
  001272  285f                 movea.l  (a7)+, a4
  001274  286effec             movea.l  -$14(a6), a4
  001278  2854                 movea.l  (a4), a4
  00127A  2f0c                 move.l   a4, -(a7)
  00127C  206efff0             movea.l  -$10(a6), a0
  001280  226effec             movea.l  -$14(a6), a1
  001284  2251                 movea.l  (a1), a1
  001286  246effbc             movea.l  -$44(a6), a2
  00128A  d5d1                 adda.l   (a1), a2
  00128C  224a                 movea.l  a2, a1
  00128E  202efff4             move.l   -$c(a6), d0
  001292  a02e                 _BlockMove                               ; trap $A02E
  001294  285f                 movea.l  (a7)+, a4
  001296  28aeffe8             move.l   -$18(a6), (a4)
  00129A  0c2c0001000d         cmpi.b   #$1, $d(a4)
  0012A0  66000028             bne.w    loc_12CA
  0012A4  102c000c             move.b   $c(a4), d0
  0012A8  024000ff             andi.w   #$ff, d0
  0012AC  41edfba2             lea.l    -$45e(a5), a0
  0012B0  02800000ffff         andi.l   #$ffff, d0
  0012B6  d1c0                 adda.l   d0, a0
  0012B8  1010                 move.b   (a0), d0
  0012BA  4880                 ext.w    d0
  0012BC  48c0                 ext.l    d0
  0012BE  222efff4             move.l   -$c(a6), d1
  0012C2  4ead0172             jsr      $172(a5)                        ; -> CODE 1 LDIVS (JT42)
  0012C6  d3ac0010             add.l    d1, $10(a4)

loc_12CA:
  0012CA  2f0c                 move.l   a4, -(a7)
  0012CC  206effec             movea.l  -$14(a6), a0
  0012D0  a02a                 _HUnlock                                 ; trap $A02A
  0012D2  285f                 movea.l  (a7)+, a4
  0012D4  4280                 clr.l    d0
  0012D6  608e                 bra.b    loc_1266

JT68:
  0012D8  4e56ffbc             link.w   a6, #$ffbc
  0012DC  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0012E2  41edf130             lea.l    -$ed0(a5), a0
  0012E6  302df12e             move.w   -$ed2(a5), d0
  0012EA  c1fc019a             muls.w   #$19a, d0
  0012EE  d1c0                 adda.l   d0, a0
  0012F0  2050                 movea.l  (a0), a0
  0012F2  2050                 movea.l  (a0), a0
  0012F4  2d68001cfff0         move.l   $1c(a0), -$10(a6)
  0012FA  286efff0             movea.l  -$10(a6), a4
  0012FE  2854                 movea.l  (a4), a4
  001300  2d6c0010ffec         move.l   $10(a4), -$14(a6)
  001306  2f0c                 move.l   a4, -(a7)
  001308  52aeffec             addq.l   #$1, -$14(a6)
  00130C  202efff0             move.l   -$10(a6), d0
  001310  222effec             move.l   -$14(a6), d1
  001314  4ebafe10             jsr      JT88(pc)
  001318  285f                 movea.l  (a7)+, a4
  00131A  2d40ffe8             move.l   d0, -$18(a6)
  00131E  2e2effe8             move.l   -$18(a6), d7
  001322  6700000a             beq.w    loc_132E
  001326  202effe8             move.l   -$18(a6), d0

loc_132A:
  00132A  4e5e                 unlk     a6
  00132C  4e75                 rts

loc_132E:
  00132E  286efff0             movea.l  -$10(a6), a4
  001332  2854                 movea.l  (a4), a4
  001334  296effec0010         move.l   -$14(a6), $10(a4)
  00133A  41edf130             lea.l    -$ed0(a5), a0
  00133E  302df12e             move.w   -$ed2(a5), d0
  001342  c1fc019a             muls.w   #$19a, d0
  001346  d1c0                 adda.l   d0, a0
  001348  5268017e             addq.w   #$1, $17e(a0)
  00134C  202effec             move.l   -$14(a6), d0
  001350  5380                 subq.l   #$1, d0
  001352  e588                 lsl.l    #$2, d0
  001354  204c                 movea.l  a4, a0
  001356  d1c0                 adda.l   d0, a0
  001358  216efff40014         move.l   -$c(a6), $14(a0)
  00135E  4280                 clr.l    d0
  001360  60c8                 bra.b    loc_132A

JT82:
  001362  4e56ffb4             link.w   a6, #$ffb4
  001366  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00136C  41edf130             lea.l    -$ed0(a5), a0
  001370  302df12e             move.w   -$ed2(a5), d0
  001374  c1fc019a             muls.w   #$19a, d0
  001378  d1c0                 adda.l   d0, a0
  00137A  2050                 movea.l  (a0), a0
  00137C  2050                 movea.l  (a0), a0
  00137E  2d68001cfff0         move.l   $1c(a0), -$10(a6)
  001384  286efff0             movea.l  -$10(a6), a4
  001388  2854                 movea.l  (a4), a4
  00138A  2d6c0010ffec         move.l   $10(a4), -$14(a6)
  001390  2e2effec             move.l   -$14(a6), d7
  001394  62000008             bhi.w    loc_139E
  001398  7015                 moveq    #$15, d0

loc_139A:
  00139A  4e5e                 unlk     a6
  00139C  4e75                 rts

loc_139E:
  00139E  2f0c                 move.l   a4, -(a7)
  0013A0  53aeffec             subq.l   #$1, -$14(a6)
  0013A4  206efff0             movea.l  -$10(a6), a0
  0013A8  2010                 move.l   (a0), d0
  0013AA  486effe0             pea.l    -$20(a6)
  0013AE  221f                 move.l   (a7)+, d1
  0013B0  242effec             move.l   -$14(a6), d2
  0013B4  4ebafc08             jsr      JT70(pc)
  0013B8  285f                 movea.l  (a7)+, a4
  0013BA  2d40ffe8             move.l   d0, -$18(a6)
  0013BE  2e2effe8             move.l   -$18(a6), d7
  0013C2  67000008             beq.w    loc_13CC
  0013C6  202effe8             move.l   -$18(a6), d0
  0013CA  60ce                 bra.b    loc_139A

loc_13CC:
  0013CC  206effe0             movea.l  -$20(a6), a0
  0013D0  2d50ffe4             move.l   (a0), -$1c(a6)
  0013D4  2f0c                 move.l   a4, -(a7)
  0013D6  202efff0             move.l   -$10(a6), d0
  0013DA  222effec             move.l   -$14(a6), d1
  0013DE  4ebafd46             jsr      JT88(pc)
  0013E2  285f                 movea.l  (a7)+, a4
  0013E4  2d40ffe8             move.l   d0, -$18(a6)
  0013E8  2e2effe8             move.l   -$18(a6), d7
  0013EC  67000008             beq.w    loc_13F6
  0013F0  202effe8             move.l   -$18(a6), d0
  0013F4  60a4                 bra.b    loc_139A

loc_13F6:
  0013F6  286efff0             movea.l  -$10(a6), a4
  0013FA  2854                 movea.l  (a4), a4
  0013FC  296effec0010         move.l   -$14(a6), $10(a4)
  001402  41edf130             lea.l    -$ed0(a5), a0
  001406  302df12e             move.w   -$ed2(a5), d0
  00140A  c1fc019a             muls.w   #$19a, d0
  00140E  d1c0                 adda.l   d0, a0
  001410  5368017e             subq.w   #$1, $17e(a0)
  001414  206efff4             movea.l  -$c(a6), a0
  001418  20aeffe4             move.l   -$1c(a6), (a0)
  00141C  4280                 clr.l    d0
  00141E  6000ff7a             bra.w    loc_139A

JT72:
  001422  4e56ffc8             link.w   a6, #$ffc8
  001426  2d4efffc             move.l   a6, -$4(a6)
  00142A  486efff0             pea.l    -$10(a6)
  00142E  201f                 move.l   (a7)+, d0
  001430  4ebaff30             jsr      JT82(pc)
  001434  2d40fff4             move.l   d0, -$c(a6)
  001438  2e2efff4             move.l   -$c(a6), d7
  00143C  6700000a             beq.w    loc_1448
  001440  202efff4             move.l   -$c(a6), d0

loc_1444:
  001444  4e5e                 unlk     a6
  001446  4e75                 rts

loc_1448:
  001448  202efff0             move.l   -$10(a6), d0
  00144C  4ebafa54             jsr      JT86(pc)
  001450  60f2                 bra.b    loc_1444

JT64:
  001452  4e56ffb8             link.w   a6, #$ffb8
  001456  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  00145C  41edf130             lea.l    -$ed0(a5), a0
  001460  302df12e             move.w   -$ed2(a5), d0
  001464  c1fc019a             muls.w   #$19a, d0
  001468  d1c0                 adda.l   d0, a0
  00146A  2050                 movea.l  (a0), a0
  00146C  2050                 movea.l  (a0), a0
  00146E  2d68001cffec         move.l   $1c(a0), -$14(a6)
  001474  206effec             movea.l  -$14(a6), a0
  001478  2d50ffe8             move.l   (a0), -$18(a6)
  00147C  206effe8             movea.l  -$18(a6), a0
  001480  2c280010             move.l   $10(a0), d6
  001484  202efff4             move.l   -$c(a6), d0
  001488  9c80                 sub.l    d0, d6
  00148A  2e06                 move.l   d6, d7
  00148C  62000008             bhi.w    loc_1496
  001490  7015                 moveq    #$15, d0

loc_1492:
  001492  4e5e                 unlk     a6
  001494  4e75                 rts

loc_1496:
  001496  2f06                 move.l   d6, -(a7)
  001498  242effb4             move.l   -$4c(a6), d2
  00149C  5382                 subq.l   #$1, d2
  00149E  206effec             movea.l  -$14(a6), a0
  0014A2  2010                 move.l   (a0), d0
  0014A4  486effe0             pea.l    -$20(a6)
  0014A8  221f                 move.l   (a7)+, d1
  0014AA  4ebafb12             jsr      JT70(pc)
  0014AE  2c1f                 move.l   (a7)+, d6
  0014B0  2d40ffe4             move.l   d0, -$1c(a6)
  0014B4  2e2effe4             move.l   -$1c(a6), d7
  0014B8  67000008             beq.w    loc_14C2
  0014BC  202effe4             move.l   -$1c(a6), d0
  0014C0  60d0                 bra.b    loc_1492

loc_14C2:
  0014C2  206effe0             movea.l  -$20(a6), a0
  0014C6  226efff0             movea.l  -$10(a6), a1
  0014CA  2290                 move.l   (a0), (a1)
  0014CC  4280                 clr.l    d0
  0014CE  60c2                 bra.b    loc_1492

JT83:
  0014D0  4e56ffbc             link.w   a6, #$ffbc
  0014D4  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0014DA  41edf130             lea.l    -$ed0(a5), a0
  0014DE  302df12e             move.w   -$ed2(a5), d0
  0014E2  c1fc019a             muls.w   #$19a, d0
  0014E6  d1c0                 adda.l   d0, a0
  0014E8  2050                 movea.l  (a0), a0
  0014EA  2050                 movea.l  (a0), a0
  0014EC  2d680018fff0         move.l   $18(a0), -$10(a6)
  0014F2  206efff0             movea.l  -$10(a6), a0
  0014F6  2d50ffec             move.l   (a0), -$14(a6)
  0014FA  206effec             movea.l  -$14(a6), a0
  0014FE  2c280010             move.l   $10(a0), d6
  001502  2f06                 move.l   d6, -(a7)
  001504  52aeffb8             addq.l   #$1, -$48(a6)
  001508  202efff0             move.l   -$10(a6), d0
  00150C  222effb8             move.l   -$48(a6), d1
  001510  4ebafc14             jsr      JT88(pc)
  001514  2c1f                 move.l   (a7)+, d6
  001516  2d40ffe8             move.l   d0, -$18(a6)
  00151A  2e2effe8             move.l   -$18(a6), d7
  00151E  6700000a             beq.w    loc_152A
  001522  202effe8             move.l   -$18(a6), d0

loc_1526:
  001526  4e5e                 unlk     a6
  001528  4e75                 rts

loc_152A:
  00152A  206efff0             movea.l  -$10(a6), a0
  00152E  2d50ffec             move.l   (a0), -$14(a6)
  001532  206effec             movea.l  -$14(a6), a0
  001536  21460010             move.l   d6, $10(a0)
  00153A  41edf130             lea.l    -$ed0(a5), a0
  00153E  302df12e             move.w   -$ed2(a5), d0
  001542  c1fc019a             muls.w   #$19a, d0
  001546  d1c0                 adda.l   d0, a0
  001548  52680180             addq.w   #$1, $180(a0)
  00154C  206effec             movea.l  -$14(a6), a0
  001550  2006                 move.l   d6, d0
  001552  5380                 subq.l   #$1, d0
  001554  720c                 moveq    #$c, d1
  001556  4ead00ea             jsr      $ea(a5)                         ; -> CODE 1 LMULU (JT25)
  00155A  d1c1                 adda.l   d1, a0
  00155C  226efff4             movea.l  -$c(a6), a1
  001560  21510014             move.l   (a1), $14(a0)
  001564  216900040018         move.l   $4(a1), $18(a0)
  00156A  21690008001c         move.l   $8(a1), $1c(a0)
  001570  206efff4             movea.l  -$c(a6), a0
  001574  0c68fff60004         cmpi.w   #$fff6, $4(a0)
  00157A  6f00002a             ble.w    loc_15A6
  00157E  41edf130             lea.l    -$ed0(a5), a0
  001582  302df12e             move.w   -$ed2(a5), d0
  001586  c1fc019a             muls.w   #$19a, d0
  00158A  d1c0                 adda.l   d0, a0
  00158C  2d68012effe4         move.l   $12e(a0), -$1c(a6)
  001592  2e28012e             move.l   $12e(a0), d7
  001596  6700000e             beq.w    loc_15A6
  00159A  2f06                 move.l   d6, -(a7)
  00159C  202effe4             move.l   -$1c(a6), d0
  0015A0  4ead0512             jsr      $512(a5)                        ; -> CODE 14 JT158
  0015A4  2c1f                 move.l   (a7)+, d6

loc_15A6:
  0015A6  4280                 clr.l    d0
  0015A8  6000ff7c             bra.w    loc_1526

JT76:
  0015AC  4e56ffb0             link.w   a6, #$ffb0
  0015B0  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  0015B6  41edf130             lea.l    -$ed0(a5), a0
  0015BA  302df12e             move.w   -$ed2(a5), d0
  0015BE  c1fc019a             muls.w   #$19a, d0
  0015C2  d1c0                 adda.l   d0, a0
  0015C4  2050                 movea.l  (a0), a0
  0015C6  2050                 movea.l  (a0), a0
  0015C8  2d680018fff0         move.l   $18(a0), -$10(a6)
  0015CE  286efff0             movea.l  -$10(a6), a4
  0015D2  2854                 movea.l  (a4), a4
  0015D4  2c2c0010             move.l   $10(a4), d6
  0015D8  2e06                 move.l   d6, d7
  0015DA  62000008             bhi.w    loc_15E4
  0015DE  7015                 moveq    #$15, d0

loc_15E0:
  0015E0  4e5e                 unlk     a6
  0015E2  4e75                 rts

loc_15E4:
  0015E4  48e70208             movem.l  d6/a4, -(a7)
  0015E8  53aeffa8             subq.l   #$1, -$58(a6)
  0015EC  202effac             move.l   -$54(a6), d0
  0015F0  486effdc             pea.l    -$24(a6)
  0015F4  221f                 move.l   (a7)+, d1
  0015F6  242effa8             move.l   -$58(a6), d2
  0015FA  4ebaf9c2             jsr      JT70(pc)
  0015FE  4cdf1040             movem.l  (a7)+, d6/a4
  001602  2d40ffec             move.l   d0, -$14(a6)
  001606  2e2effec             move.l   -$14(a6), d7
  00160A  67000008             beq.w    loc_1614
  00160E  202effec             move.l   -$14(a6), d0
  001612  60cc                 bra.b    loc_15E0

loc_1614:
  001614  206effdc             movea.l  -$24(a6), a0
  001618  2d50ffe0             move.l   (a0), -$20(a6)
  00161C  2d680004ffe4         move.l   $4(a0), -$1c(a6)
  001622  2d680008ffe8         move.l   $8(a0), -$18(a6)
  001628  48e70208             movem.l  d6/a4, -(a7)
  00162C  202efff0             move.l   -$10(a6), d0
  001630  222effa8             move.l   -$58(a6), d1
  001634  4ebafaf0             jsr      JT88(pc)
  001638  4cdf1040             movem.l  (a7)+, d6/a4
  00163C  2d40ffec             move.l   d0, -$14(a6)
  001640  2e2effec             move.l   -$14(a6), d7
  001644  67000008             beq.w    loc_164E
  001648  202effec             move.l   -$14(a6), d0
  00164C  6092                 bra.b    loc_15E0

loc_164E:
  00164E  286efff0             movea.l  -$10(a6), a4
  001652  2854                 movea.l  (a4), a4
  001654  29460010             move.l   d6, $10(a4)
  001658  41edf130             lea.l    -$ed0(a5), a0
  00165C  302df12e             move.w   -$ed2(a5), d0
  001660  c1fc019a             muls.w   #$19a, d0
  001664  d1c0                 adda.l   d0, a0
  001666  53680180             subq.w   #$1, $180(a0)
  00166A  206efff4             movea.l  -$c(a6), a0
  00166E  20aeffe0             move.l   -$20(a6), (a0)
  001672  216effe40004         move.l   -$1c(a6), $4(a0)
  001678  216effe80008         move.l   -$18(a6), $8(a0)
  00167E  206effdc             movea.l  -$24(a6), a0
  001682  0c68fff60004         cmpi.w   #$fff6, $4(a0)
  001688  6f00002e             ble.w    loc_16B8
  00168C  41edf130             lea.l    -$ed0(a5), a0
  001690  302df12e             move.w   -$ed2(a5), d0
  001694  c1fc019a             muls.w   #$19a, d0
  001698  d1c0                 adda.l   d0, a0
  00169A  2d68012effd8         move.l   $12e(a0), -$28(a6)
  0016A0  2e28012e             move.l   $12e(a0), d7
  0016A4  67000012             beq.w    loc_16B8
  0016A8  48e70208             movem.l  d6/a4, -(a7)
  0016AC  202effd8             move.l   -$28(a6), d0
  0016B0  4ead0512             jsr      $512(a5)                        ; -> CODE 14 JT158
  0016B4  4cdf1040             movem.l  (a7)+, d6/a4

loc_16B8:
  0016B8  4280                 clr.l    d0
  0016BA  6000ff24             bra.w    loc_15E0

JT66:
  0016BE  4e56ffb8             link.w   a6, #$ffb8
  0016C2  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  0016C8  41edf130             lea.l    -$ed0(a5), a0
  0016CC  302df12e             move.w   -$ed2(a5), d0
  0016D0  c1fc019a             muls.w   #$19a, d0
  0016D4  d1c0                 adda.l   d0, a0
  0016D6  2050                 movea.l  (a0), a0
  0016D8  2050                 movea.l  (a0), a0
  0016DA  2d680018ffec         move.l   $18(a0), -$14(a6)
  0016E0  206effec             movea.l  -$14(a6), a0
  0016E4  2d50ffe8             move.l   (a0), -$18(a6)
  0016E8  206effe8             movea.l  -$18(a6), a0
  0016EC  2c280010             move.l   $10(a0), d6
  0016F0  202efff4             move.l   -$c(a6), d0
  0016F4  9c80                 sub.l    d0, d6
  0016F6  2e06                 move.l   d6, d7
  0016F8  62000008             bhi.w    loc_1702
  0016FC  7015                 moveq    #$15, d0

loc_16FE:
  0016FE  4e5e                 unlk     a6
  001700  4e75                 rts

loc_1702:
  001702  2f06                 move.l   d6, -(a7)
  001704  242effb4             move.l   -$4c(a6), d2
  001708  5382                 subq.l   #$1, d2
  00170A  202effe8             move.l   -$18(a6), d0
  00170E  486effe0             pea.l    -$20(a6)
  001712  221f                 move.l   (a7)+, d1
  001714  4ebaf8a8             jsr      JT70(pc)
  001718  2c1f                 move.l   (a7)+, d6
  00171A  2d40ffe4             move.l   d0, -$1c(a6)
  00171E  2e2effe4             move.l   -$1c(a6), d7
  001722  67000008             beq.w    loc_172C
  001726  202effe4             move.l   -$1c(a6), d0
  00172A  60d2                 bra.b    loc_16FE

loc_172C:
  00172C  206efff0             movea.l  -$10(a6), a0
  001730  226effe0             movea.l  -$20(a6), a1
  001734  2091                 move.l   (a1), (a0)
  001736  216900040004         move.l   $4(a1), $4(a0)
  00173C  216900080008         move.l   $8(a1), $8(a0)
  001742  4280                 clr.l    d0
  001744  60b8                 bra.b    loc_16FE

JT75:
  001746  4e56ffb8             link.w   a6, #$ffb8
  00174A  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  001750  41edf130             lea.l    -$ed0(a5), a0
  001754  302df12e             move.w   -$ed2(a5), d0
  001758  c1fc019a             muls.w   #$19a, d0
  00175C  d1c0                 adda.l   d0, a0
  00175E  2050                 movea.l  (a0), a0
  001760  2050                 movea.l  (a0), a0
  001762  2d680018ffec         move.l   $18(a0), -$14(a6)
  001768  206effec             movea.l  -$14(a6), a0
  00176C  2d50ffe8             move.l   (a0), -$18(a6)
  001770  206effe8             movea.l  -$18(a6), a0
  001774  2c280010             move.l   $10(a0), d6
  001778  202efff4             move.l   -$c(a6), d0
  00177C  9c80                 sub.l    d0, d6
  00177E  2e06                 move.l   d6, d7
  001780  62000008             bhi.w    loc_178A
  001784  7015                 moveq    #$15, d0

loc_1786:
  001786  4e5e                 unlk     a6
  001788  4e75                 rts

loc_178A:
  00178A  48e70208             movem.l  d6/a4, -(a7)
  00178E  242effb0             move.l   -$50(a6), d2
  001792  5382                 subq.l   #$1, d2
  001794  202effe8             move.l   -$18(a6), d0
  001798  486effb4             pea.l    -$4c(a6)
  00179C  221f                 move.l   (a7)+, d1
  00179E  4ebaf81e             jsr      JT70(pc)
  0017A2  4cdf1040             movem.l  (a7)+, d6/a4
  0017A6  2d40ffe4             move.l   d0, -$1c(a6)
  0017AA  2e2effe4             move.l   -$1c(a6), d7
  0017AE  67000008             beq.w    loc_17B8
  0017B2  202effe4             move.l   -$1c(a6), d0
  0017B6  60ce                 bra.b    loc_1786

loc_17B8:
  0017B8  206efff0             movea.l  -$10(a6), a0
  0017BC  2890                 move.l   (a0), (a4)
  0017BE  296800040004         move.l   $4(a0), $4(a4)
  0017C4  296800080008         move.l   $8(a0), $8(a4)
  0017CA  0c6cfff60004         cmpi.w   #$fff6, $4(a4)
  0017D0  6f00002e             ble.w    loc_1800
  0017D4  41edf130             lea.l    -$ed0(a5), a0
  0017D8  302df12e             move.w   -$ed2(a5), d0
  0017DC  c1fc019a             muls.w   #$19a, d0
  0017E0  d1c0                 adda.l   d0, a0
  0017E2  2d68012effe0         move.l   $12e(a0), -$20(a6)
  0017E8  2e28012e             move.l   $12e(a0), d7
  0017EC  67000012             beq.w    loc_1800
  0017F0  48e70208             movem.l  d6/a4, -(a7)
  0017F4  202effe0             move.l   -$20(a6), d0
  0017F8  4ead0512             jsr      $512(a5)                        ; -> CODE 14 JT158
  0017FC  4cdf1040             movem.l  (a7)+, d6/a4

loc_1800:
  001800  4280                 clr.l    d0
  001802  6082                 bra.b    loc_1786

sub_1804:
  001804  4e56ff8e             link.w   a6, #$ff8e
  001808  48ee601fffe4         movem.l  d0-d4/a5-a6, -$1c(a6)
  00180E  206effe8             movea.l  -$18(a6), a0
  001812  0c1000c2             cmpi.b   #$c2, (a0)
  001816  6600004e             bne.w    loc_1866
  00181A  1d7cffffffbe         move.b   #$ff, -$42(a6)
  001820  42aeffcc             clr.l    -$34(a6)

loc_1824:
  001824  0cae00000004ffcc     cmpi.l   #$4, -$34(a6)
  00182C  6c000034             bge.w    loc_1862
  001830  202effcc             move.l   -$34(a6), d0
  001834  b0aeffec             cmp.l    -$14(a6), d0
  001838  6c16                 bge.b    loc_1850
  00183A  206effe8             movea.l  -$18(a6), a0
  00183E  d1eeffcc             adda.l   -$34(a6), a0
  001842  1010                 move.b   (a0), d0
  001844  0280000000ff         andi.l   #$ff, d0
  00184A  4ead020a             jsr      $20a(a5)                        ; -> CODE 4 JT61
  00184E  6002                 bra.b    loc_1852

loc_1850:
  001850  4280                 clr.l    d0

loc_1852:
  001852  41eeffc0             lea.l    -$40(a6), a0
  001856  d1eeffcc             adda.l   -$34(a6), a0
  00185A  1080                 move.b   d0, (a0)
  00185C  52aeffcc             addq.l   #$1, -$34(a6)
  001860  60c2                 bra.b    loc_1824

loc_1862:
  001862  4efa003e             jmp      loc_18A2(pc)

loc_1866:
  001866  422effbe             clr.b    -$42(a6)
  00186A  42aeffcc             clr.l    -$34(a6)

loc_186E:
  00186E  0cae00000004ffcc     cmpi.l   #$4, -$34(a6)
  001876  6c00002a             bge.w    loc_18A2
  00187A  202effcc             move.l   -$34(a6), d0
  00187E  b0aeffec             cmp.l    -$14(a6), d0
  001882  6c0c                 bge.b    loc_1890
  001884  206effe8             movea.l  -$18(a6), a0
  001888  d1eeffcc             adda.l   -$34(a6), a0
  00188C  1010                 move.b   (a0), d0
  00188E  6002                 bra.b    loc_1892

loc_1890:
  001890  4200                 clr.b    d0

loc_1892:
  001892  41eeffc0             lea.l    -$40(a6), a0
  001896  d1eeffcc             adda.l   -$34(a6), a0
  00189A  1080                 move.b   d0, (a0)
  00189C  52aeffcc             addq.l   #$1, -$34(a6)
  0018A0  60cc                 bra.b    loc_186E

loc_18A2:
  0018A2  206efff0             movea.l  -$10(a6), a0
  0018A6  4290                 clr.l    (a0)
  0018A8  2d7c0000000affd8     move.l   #$a, -$28(a6)
  0018B0  206effe4             movea.l  -$1c(a6), a0
  0018B4  a029                 _HLock                                   ; trap $A029
  0018B6  206effe4             movea.l  -$1c(a6), a0
  0018BA  2d50ffe0             move.l   (a0), -$20(a6)
  0018BE  206effe0             movea.l  -$20(a6), a0
  0018C2  226effe0             movea.l  -$20(a6), a1
  0018C6  1029000d             move.b   $d(a1), d0
  0018CA  e508                 lsl.b    #$2, d0
  0018CC  024000ff             andi.w   #$ff, d0
  0018D0  02800000ffff         andi.l   #$ffff, d0
  0018D6  d1c0                 adda.l   d0, a0
  0018D8  d1fc00000010         adda.l   #$10, a0
  0018DE  2d48ffdc             move.l   a0, -$24(a6)
  0018E2  202effe4             move.l   -$1c(a6), d0
  0018E6  4ebaf5e4             jsr      JT63(pc)
  0018EA  2d40ffc8             move.l   d0, -$38(a6)
  0018EE  42aeffcc             clr.l    -$34(a6)

loc_18F2:
  0018F2  202effcc             move.l   -$34(a6), d0
  0018F6  b0aeffc8             cmp.l    -$38(a6), d0
  0018FA  6c000196             bge.w    loc_1A92
  0018FE  206effdc             movea.l  -$24(a6), a0
  001902  202effc0             move.l   -$40(a6), d0
  001906  b0a80004             cmp.l    $4(a0), d0
  00190A  64000006             bcc.w    loc_1912
  00190E  4efa0182             jmp      loc_1A92(pc)

loc_1912:
  001912  206effdc             movea.l  -$24(a6), a0
  001916  20280004             move.l   $4(a0), d0
  00191A  b0aeffc0             cmp.l    -$40(a6), d0
  00191E  6700000a             beq.w    loc_192A
  001922  50aeffdc             addq.l   #$8, -$24(a6)
  001926  4efa0162             jmp      loc_1A8A(pc)

loc_192A:
  00192A  206effdc             movea.l  -$24(a6), a0
  00192E  2d50ffba             move.l   (a0), -$46(a6)
  001932  206effba             movea.l  -$46(a6), a0
  001936  2050                 movea.l  (a0), a0
  001938  20680008             movea.l  $8(a0), a0
  00193C  a025                 _GetHandleSize                           ; trap $A025
  00193E  2d40ffd0             move.l   d0, -$30(a6)
  001942  202effec             move.l   -$14(a6), d0
  001946  b0aeffd0             cmp.l    -$30(a6), d0
  00194A  6610                 bne.b    loc_195C
  00194C  0cae00000004ffec     cmpi.l   #$4, -$14(a6)
  001954  6e06                 bgt.b    loc_195C
  001956  103c0001             move.b   #$1, d0
  00195A  6002                 bra.b    loc_195E

loc_195C:
  00195C  4200                 clr.b    d0

loc_195E:
  00195E  4a00                 tst.b    d0
  001960  67000006             beq.w    loc_1968
  001964  4efa00e8             jmp      loc_1A4E(pc)

loc_1968:
  001968  42aeffc4             clr.l    -$3c(a6)
  00196C  2d7c00000004ffd4     move.l   #$4, -$2c(a6)

loc_1974:
  001974  202effd4             move.l   -$2c(a6), d0
  001978  b0aeffec             cmp.l    -$14(a6), d0
  00197C  6c000090             bge.w    loc_1A0E
  001980  202effd4             move.l   -$2c(a6), d0
  001984  b0aeffd0             cmp.l    -$30(a6), d0
  001988  6d00000e             blt.w    loc_1998
  00198C  2d7c00000001ffc4     move.l   #$1, -$3c(a6)
  001994  4efa0078             jmp      loc_1A0E(pc)

loc_1998:
  001998  206effe8             movea.l  -$18(a6), a0
  00199C  d1eeffd4             adda.l   -$2c(a6), a0
  0019A0  1d50ffb8             move.b   (a0), -$48(a6)
  0019A4  1e2effbe             move.b   -$42(a6), d7
  0019A8  67000014             beq.w    loc_19BE
  0019AC  102effb8             move.b   -$48(a6), d0
  0019B0  0280000000ff         andi.l   #$ff, d0
  0019B6  4ead020a             jsr      $20a(a5)                        ; -> CODE 4 JT61
  0019BA  1d40ffb8             move.b   d0, -$48(a6)

loc_19BE:
  0019BE  206effba             movea.l  -$46(a6), a0
  0019C2  2050                 movea.l  (a0), a0
  0019C4  20680008             movea.l  $8(a0), a0
  0019C8  2050                 movea.l  (a0), a0
  0019CA  d1eeffd4             adda.l   -$2c(a6), a0
  0019CE  1d50ffb6             move.b   (a0), -$4a(a6)
  0019D2  102effb8             move.b   -$48(a6), d0
  0019D6  b02effb6             cmp.b    -$4a(a6), d0
  0019DA  66000006             bne.w    loc_19E2
  0019DE  4efa0026             jmp      loc_1A06(pc)

loc_19E2:
  0019E2  102effb8             move.b   -$48(a6), d0
  0019E6  b02effb6             cmp.b    -$4a(a6), d0
  0019EA  6400000e             bcc.w    loc_19FA
  0019EE  2d7cffffffffffc4     move.l   #$ffffffff, -$3c(a6)
  0019F6  4efa000a             jmp      loc_1A02(pc)

loc_19FA:
  0019FA  2d7c00000001ffc4     move.l   #$1, -$3c(a6)

loc_1A02:
  001A02  4efa000a             jmp      loc_1A0E(pc)

loc_1A06:
  001A06  52aeffd4             addq.l   #$1, -$2c(a6)
  001A0A  6000ff68             bra.w    loc_1974

loc_1A0E:
  001A0E  2e2effc4             move.l   -$3c(a6), d7
  001A12  66000016             bne.w    loc_1A2A
  001A16  202effec             move.l   -$14(a6), d0
  001A1A  b0aeffd0             cmp.l    -$30(a6), d0
  001A1E  6c00000a             bge.w    loc_1A2A
  001A22  2d7cffffffffffc4     move.l   #$ffffffff, -$3c(a6)

loc_1A2A:
  001A2A  0caeffffffffffc4     cmpi.l   #$ffffffff, -$3c(a6)
  001A32  66000006             bne.w    loc_1A3A
  001A36  4efa005a             jmp      loc_1A92(pc)

loc_1A3A:
  001A3A  0cae00000001ffc4     cmpi.l   #$1, -$3c(a6)
  001A42  6600000a             bne.w    loc_1A4E
  001A46  50aeffdc             addq.l   #$8, -$24(a6)
  001A4A  4efa003e             jmp      loc_1A8A(pc)

loc_1A4E:
  001A4E  206effba             movea.l  -$46(a6), a0
  001A52  2050                 movea.l  (a0), a0
  001A54  082800010005         btst.b   #$1, $5(a0)
  001A5A  6700000e             beq.w    loc_1A6A
  001A5E  2d7c0000000affd8     move.l   #$a, -$28(a6)
  001A66  4efa0006             jmp      loc_1A6E(pc)

loc_1A6A:
  001A6A  42aeffd8             clr.l    -$28(a6)

loc_1A6E:
  001A6E  2e2efff0             move.l   -$10(a6), d7
  001A72  67000012             beq.w    loc_1A86
  001A76  206effdc             movea.l  -$24(a6), a0
  001A7A  2d50ffba             move.l   (a0), -$46(a6)
  001A7E  206efff0             movea.l  -$10(a6), a0
  001A82  20aeffba             move.l   -$46(a6), (a0)

loc_1A86:
  001A86  4efa000a             jmp      loc_1A92(pc)

loc_1A8A:
  001A8A  52aeffcc             addq.l   #$1, -$34(a6)
  001A8E  6000fe62             bra.w    loc_18F2

loc_1A92:
  001A92  206effe4             movea.l  -$1c(a6), a0
  001A96  a02a                 _HUnlock                                 ; trap $A02A
  001A98  2e2efff4             move.l   -$c(a6), d7
  001A9C  6700000a             beq.w    loc_1AA8
  001AA0  206efff4             movea.l  -$c(a6), a0
  001AA4  20aeffcc             move.l   -$34(a6), (a0)

loc_1AA8:
  001AA8  202effd8             move.l   -$28(a6), d0
  001AAC  4e5e                 unlk     a6
  001AAE  4e75                 rts

JT65:
  001AB0  4e56ff9c             link.w   a6, #$ff9c
  001AB4  48ee603fffe0         movem.l  d0-d5/a5-a6, -$20(a6)
  001ABA  2e2effe0             move.l   -$20(a6), d7
  001ABE  66000014             bne.w    loc_1AD4
  001AC2  41edf130             lea.l    -$ed0(a5), a0
  001AC6  302df12e             move.w   -$ed2(a5), d0
  001ACA  c1fc019a             muls.w   #$19a, d0
  001ACE  d1c0                 adda.l   d0, a0
  001AD0  2d50ffe0             move.l   (a0), -$20(a6)

loc_1AD4:
  001AD4  206effe0             movea.l  -$20(a6), a0
  001AD8  2050                 movea.l  (a0), a0
  001ADA  1028000c             move.b   $c(a0), d0
  001ADE  4efa01f4             jmp      loc_1CD4(pc)

loc_1AE2:
  001AE2  206effe0             movea.l  -$20(a6), a0
  001AE6  2050                 movea.l  (a0), a0
  001AE8  2d680018ffc4         move.l   $18(a0), -$3c(a6)
  001AEE  206effc4             movea.l  -$3c(a6), a0
  001AF2  a029                 _HLock                                   ; trap $A029
  001AF4  202effc4             move.l   -$3c(a6), d0
  001AF8  4ebaf3d2             jsr      JT63(pc)
  001AFC  2d40ffd0             move.l   d0, -$30(a6)
  001B00  242effd0             move.l   -$30(a6), d2
  001B04  5382                 subq.l   #$1, d2
  001B06  206effc4             movea.l  -$3c(a6), a0
  001B0A  2010                 move.l   (a0), d0
  001B0C  486effc8             pea.l    -$38(a6)
  001B10  221f                 move.l   (a7)+, d1
  001B12  4ebaf4aa             jsr      JT70(pc)
  001B16  2d7c0000000affd4     move.l   #$a, -$2c(a6)
  001B1E  42aeffd8             clr.l    -$28(a6)

loc_1B22:
  001B22  53aeffd0             subq.l   #$1, -$30(a6)
  001B26  202effd0             move.l   -$30(a6), d0
  001B2A  5280                 addq.l   #$1, d0
  001B2C  4a80                 tst.l    d0
  001B2E  6700009e             beq.w    loc_1BCE
  001B32  206effc8             movea.l  -$38(a6), a0
  001B36  3e280004             move.w   $4(a0), d7
  001B3A  6700000c             beq.w    loc_1B48
  001B3E  04ae0000000cffc8     subi.l   #$c, -$38(a6)
  001B46  60da                 bra.b    loc_1B22

loc_1B48:
  001B48  206effc8             movea.l  -$38(a6), a0
  001B4C  2d50ffd8             move.l   (a0), -$28(a6)
  001B50  206effd8             movea.l  -$28(a6), a0
  001B54  2050                 movea.l  (a0), a0
  001B56  082800060004         btst.b   #$6, $4(a0)
  001B5C  67000060             beq.w    loc_1BBE
  001B60  206effd8             movea.l  -$28(a6), a0
  001B64  2050                 movea.l  (a0), a0
  001B66  2d680014ffdc         move.l   $14(a0), -$24(a6)
  001B6C  202effdc             move.l   -$24(a6), d0
  001B70  222effe4             move.l   -$1c(a6), d1
  001B74  242effe8             move.l   -$18(a6), d2
  001B78  486effd8             pea.l    -$28(a6)
  001B7C  261f                 move.l   (a7)+, d3
  001B7E  486effcc             pea.l    -$34(a6)
  001B82  281f                 move.l   (a7)+, d4
  001B84  4ebafc7e             jsr      sub_1804(pc)
  001B88  2d40ffd4             move.l   d0, -$2c(a6)
  001B8C  2e2effd4             move.l   -$2c(a6), d7
  001B90  66000006             bne.w    loc_1B98
  001B94  4efa0038             jmp      loc_1BCE(pc)

loc_1B98:
  001B98  0cae0000000affd4     cmpi.l   #$a, -$2c(a6)
  001BA0  67000010             beq.w    loc_1BB2
  001BA4  206effc4             movea.l  -$3c(a6), a0
  001BA8  a02a                 _HUnlock                                 ; trap $A02A
  001BAA  202effd4             move.l   -$2c(a6), d0

loc_1BAE:
  001BAE  4e5e                 unlk     a6
  001BB0  4e75                 rts

loc_1BB2:
  001BB2  2e2effd8             move.l   -$28(a6), d7
  001BB6  67000006             beq.w    loc_1BBE
  001BBA  4efa0012             jmp      loc_1BCE(pc)

loc_1BBE:
  001BBE  04ae0000000cffc8     subi.l   #$c, -$38(a6)
  001BC6  42aeffd8             clr.l    -$28(a6)
  001BCA  6000ff56             bra.w    loc_1B22

loc_1BCE:
  001BCE  206effc4             movea.l  -$3c(a6), a0
  001BD2  a02a                 _HUnlock                                 ; trap $A02A
  001BD4  0cae0000000affd4     cmpi.l   #$a, -$2c(a6)
  001BDC  6600003a             bne.w    loc_1C18
  001BE0  2e2effd8             move.l   -$28(a6), d7
  001BE4  67000006             beq.w    loc_1BEC
  001BE8  4efa0104             jmp      loc_1CEE(pc)

loc_1BEC:
  001BEC  206effe0             movea.l  -$20(a6), a0
  001BF0  2050                 movea.l  (a0), a0
  001BF2  2d680014ffdc         move.l   $14(a0), -$24(a6)
  001BF8  202effdc             move.l   -$24(a6), d0
  001BFC  222effe4             move.l   -$1c(a6), d1
  001C00  242effe8             move.l   -$18(a6), d2
  001C04  486effd8             pea.l    -$28(a6)
  001C08  261f                 move.l   (a7)+, d3
  001C0A  486effcc             pea.l    -$34(a6)
  001C0E  281f                 move.l   (a7)+, d4
  001C10  4ebafbf2             jsr      sub_1804(pc)
  001C14  2d40ffd4             move.l   d0, -$2c(a6)

loc_1C18:
  001C18  4efa00d4             jmp      loc_1CEE(pc)

loc_1C1C:
  001C1C  2d6effe0ffdc         move.l   -$20(a6), -$24(a6)
  001C22  202effdc             move.l   -$24(a6), d0
  001C26  222effe4             move.l   -$1c(a6), d1
  001C2A  242effe8             move.l   -$18(a6), d2
  001C2E  486effd8             pea.l    -$28(a6)
  001C32  261f                 move.l   (a7)+, d3
  001C34  486effcc             pea.l    -$34(a6)
  001C38  281f                 move.l   (a7)+, d4
  001C3A  4ebafbc8             jsr      sub_1804(pc)
  001C3E  2d40ffd4             move.l   d0, -$2c(a6)
  001C42  4efa00aa             jmp      loc_1CEE(pc)

loc_1C46:
  001C46  206effe0             movea.l  -$20(a6), a0
  001C4A  2050                 movea.l  (a0), a0
  001C4C  2d680014ffdc         move.l   $14(a0), -$24(a6)
  001C52  202effdc             move.l   -$24(a6), d0
  001C56  222effe4             move.l   -$1c(a6), d1
  001C5A  242effe8             move.l   -$18(a6), d2
  001C5E  486effd8             pea.l    -$28(a6)
  001C62  261f                 move.l   (a7)+, d3
  001C64  486effcc             pea.l    -$34(a6)
  001C68  281f                 move.l   (a7)+, d4
  001C6A  4ebafb98             jsr      sub_1804(pc)
  001C6E  2d40ffd4             move.l   d0, -$2c(a6)
  001C72  0cae0000000affd4     cmpi.l   #$a, -$2c(a6)
  001C7A  67000006             beq.w    loc_1C82
  001C7E  4efa006e             jmp      loc_1CEE(pc)

loc_1C82:
  001C82  2e2effd8             move.l   -$28(a6), d7
  001C86  67000006             beq.w    loc_1C8E
  001C8A  4efa0062             jmp      loc_1CEE(pc)

loc_1C8E:
  001C8E  41edf130             lea.l    -$ed0(a5), a0
  001C92  302df12e             move.w   -$ed2(a5), d0
  001C96  c1fc019a             muls.w   #$19a, d0
  001C9A  d1c0                 adda.l   d0, a0
  001C9C  2050                 movea.l  (a0), a0
  001C9E  2050                 movea.l  (a0), a0
  001CA0  2d680014ffdc         move.l   $14(a0), -$24(a6)
  001CA6  202effdc             move.l   -$24(a6), d0
  001CAA  222effe4             move.l   -$1c(a6), d1
  001CAE  242effe8             move.l   -$18(a6), d2
  001CB2  486effd8             pea.l    -$28(a6)
  001CB6  261f                 move.l   (a7)+, d3
  001CB8  486effcc             pea.l    -$34(a6)
  001CBC  281f                 move.l   (a7)+, d4
  001CBE  4ebafb44             jsr      sub_1804(pc)
  001CC2  2d40ffd4             move.l   d0, -$2c(a6)
  001CC6  4efa0026             jmp      loc_1CEE(pc)

loc_1CCA:
  001CCA  7011                 moveq    #$11, d0
  001CCC  6000fee0             bra.w    loc_1BAE
  001CD0  4efa001c             jmp      loc_1CEE(pc)

loc_1CD4:
  001CD4  0c000007             cmpi.b   #$7, d0
  001CD8  6700ff42             beq.w    loc_1C1C
  001CDC  0c000008             cmpi.b   #$8, d0
  001CE0  6700ff64             beq.w    loc_1C46
  001CE4  0c000009             cmpi.b   #$9, d0
  001CE8  6700fdf8             beq.w    loc_1AE2
  001CEC  60dc                 bra.b    loc_1CCA

loc_1CEE:
  001CEE  2e2effec             move.l   -$14(a6), d7
  001CF2  6700000a             beq.w    loc_1CFE
  001CF6  206effec             movea.l  -$14(a6), a0
  001CFA  20aeffd8             move.l   -$28(a6), (a0)

loc_1CFE:
  001CFE  2e2efff4             move.l   -$c(a6), d7
  001D02  6700000a             beq.w    loc_1D0E
  001D06  206efff4             movea.l  -$c(a6), a0
  001D0A  20aeffcc             move.l   -$34(a6), (a0)

loc_1D0E:
  001D0E  2e2efff0             move.l   -$10(a6), d7
  001D12  6700000a             beq.w    loc_1D1E
  001D16  206efff0             movea.l  -$10(a6), a0
  001D1A  20aeffdc             move.l   -$24(a6), (a0)

loc_1D1E:
  001D1E  202effd4             move.l   -$2c(a6), d0
  001D22  6000fe8a             bra.w    loc_1BAE

JT84:
  001D26  4e56ff88             link.w   a6, #$ff88
  001D2A  48ee600fffe8         movem.l  d0-d3/a5-a6, -$18(a6)
  001D30  206effec             movea.l  -$14(a6), a0
  001D34  2050                 movea.l  (a0), a0
  001D36  2d680008ffc0         move.l   $8(a0), -$40(a6)
  001D3C  206effc0             movea.l  -$40(a6), a0
  001D40  a029                 _HLock                                   ; trap $A029
  001D42  206effc0             movea.l  -$40(a6), a0
  001D46  2d50ffbc             move.l   (a0), -$44(a6)
  001D4A  206effc0             movea.l  -$40(a6), a0
  001D4E  a025                 _GetHandleSize                           ; trap $A025
  001D50  2d40ffd0             move.l   d0, -$30(a6)
  001D54  202effe8             move.l   -$18(a6), d0
  001D58  222effbc             move.l   -$44(a6), d1
  001D5C  242effd0             move.l   -$30(a6), d2
  001D60  486effe0             pea.l    -$20(a6)
  001D64  261f                 move.l   (a7)+, d3
  001D66  486effe4             pea.l    -$1c(a6)
  001D6A  281f                 move.l   (a7)+, d4
  001D6C  486effd4             pea.l    -$2c(a6)
  001D70  2a1f                 move.l   (a7)+, d5
  001D72  4ebafd3c             jsr      JT65(pc)
  001D76  2d40ffdc             move.l   d0, -$24(a6)
  001D7A  2e2effdc             move.l   -$24(a6), d7
  001D7E  6708                 beq.b    loc_1D88
  001D80  0cae0000000affdc     cmpi.l   #$a, -$24(a6)

loc_1D88:
  001D88  67000006             beq.w    loc_1D90
  001D8C  4efa02a0             jmp      loc_202E(pc)

loc_1D90:
  001D90  2e2effe0             move.l   -$20(a6), d7
  001D94  670001c2             beq.w    loc_1F58
  001D98  2e2effdc             move.l   -$24(a6), d7
  001D9C  6700017a             beq.w    loc_1F18
  001DA0  206effec             movea.l  -$14(a6), a0
  001DA4  2d50ffb4             move.l   (a0), -$4c(a6)
  001DA8  206effe0             movea.l  -$20(a6), a0
  001DAC  2d50ffb0             move.l   (a0), -$50(a6)
  001DB0  206effb0             movea.l  -$50(a6), a0
  001DB4  226effb4             movea.l  -$4c(a6), a1
  001DB8  3368000e000e         move.w   $e(a0), $e(a1)
  001DBE  206effb0             movea.l  -$50(a6), a0
  001DC2  226effb4             movea.l  -$4c(a6), a1
  001DC6  082800050004         btst.b   #$5, $4(a0)
  001DCC  56c0                 sne.b    d0
  001DCE  4400                 neg.b    d0
  001DD0  5889                 addq.l   #$4, a1
  001DD2  2049                 movea.l  a1, a0
  001DD4  3e3c0201             move.w   #$201, d7
  001DD8  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001DDC  206effb0             movea.l  -$50(a6), a0
  001DE0  226effb4             movea.l  -$4c(a6), a1
  001DE4  082800040004         btst.b   #$4, $4(a0)
  001DEA  56c0                 sne.b    d0
  001DEC  4400                 neg.b    d0
  001DEE  5889                 addq.l   #$4, a1
  001DF0  2049                 movea.l  a1, a0
  001DF2  3e3c0301             move.w   #$301, d7
  001DF6  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001DFA  206effb0             movea.l  -$50(a6), a0
  001DFE  226effb4             movea.l  -$4c(a6), a1
  001E02  082800030004         btst.b   #$3, $4(a0)
  001E08  56c0                 sne.b    d0
  001E0A  4400                 neg.b    d0
  001E0C  5889                 addq.l   #$4, a1
  001E0E  2049                 movea.l  a1, a0
  001E10  3e3c0401             move.w   #$401, d7
  001E14  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001E18  206effb0             movea.l  -$50(a6), a0
  001E1C  226effb4             movea.l  -$4c(a6), a1
  001E20  082800020004         btst.b   #$2, $4(a0)
  001E26  56c0                 sne.b    d0
  001E28  4400                 neg.b    d0
  001E2A  5889                 addq.l   #$4, a1
  001E2C  2049                 movea.l  a1, a0
  001E2E  3e3c0501             move.w   #$501, d7
  001E32  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001E36  206effb0             movea.l  -$50(a6), a0
  001E3A  226effb4             movea.l  -$4c(a6), a1
  001E3E  082800000004         btst.b   #$0, $4(a0)
  001E44  56c0                 sne.b    d0
  001E46  4400                 neg.b    d0
  001E48  5889                 addq.l   #$4, a1
  001E4A  2049                 movea.l  a1, a0
  001E4C  3e3c0701             move.w   #$701, d7
  001E50  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001E54  206effb0             movea.l  -$50(a6), a0
  001E58  226effb4             movea.l  -$4c(a6), a1
  001E5C  082800010004         btst.b   #$1, $4(a0)
  001E62  56c0                 sne.b    d0
  001E64  4400                 neg.b    d0
  001E66  5889                 addq.l   #$4, a1
  001E68  2049                 movea.l  a1, a0
  001E6A  3e3c0601             move.w   #$601, d7
  001E6E  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001E72  206effb0             movea.l  -$50(a6), a0
  001E76  226effb4             movea.l  -$4c(a6), a1
  001E7A  082800070005         btst.b   #$7, $5(a0)
  001E80  56c0                 sne.b    d0
  001E82  4400                 neg.b    d0
  001E84  5889                 addq.l   #$4, a1
  001E86  2049                 movea.l  a1, a0
  001E88  3e3c0801             move.w   #$801, d7
  001E8C  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001E90  206effb0             movea.l  -$50(a6), a0
  001E94  226effb4             movea.l  -$4c(a6), a1
  001E98  082800050004         btst.b   #$5, $4(a0)
  001E9E  56c0                 sne.b    d0
  001EA0  4400                 neg.b    d0
  001EA2  024000ff             andi.w   #$ff, d0
  001EA6  5889                 addq.l   #$4, a1
  001EA8  2049                 movea.l  a1, a0
  001EAA  3e3c0a01             move.w   #$a01, d7
  001EAE  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001EB2  206effb0             movea.l  -$50(a6), a0
  001EB6  226effb4             movea.l  -$4c(a6), a1
  001EBA  082800050004         btst.b   #$5, $4(a0)
  001EC0  56c0                 sne.b    d0
  001EC2  4400                 neg.b    d0
  001EC4  024000ff             andi.w   #$ff, d0
  001EC8  5889                 addq.l   #$4, a1
  001ECA  2049                 movea.l  a1, a0
  001ECC  3e3c0b01             move.w   #$b01, d7
  001ED0  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001ED4  206effb0             movea.l  -$50(a6), a0
  001ED8  226effb4             movea.l  -$4c(a6), a1
  001EDC  082800050004         btst.b   #$5, $4(a0)
  001EE2  56c0                 sne.b    d0
  001EE4  4400                 neg.b    d0
  001EE6  024000ff             andi.w   #$ff, d0
  001EEA  5889                 addq.l   #$4, a1
  001EEC  2049                 movea.l  a1, a0
  001EEE  3e3c0c01             move.w   #$c01, d7
  001EF2  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)
  001EF6  206effb0             movea.l  -$50(a6), a0
  001EFA  226effb4             movea.l  -$4c(a6), a1
  001EFE  082800050004         btst.b   #$5, $4(a0)
  001F04  56c0                 sne.b    d0
  001F06  4400                 neg.b    d0
  001F08  024000ff             andi.w   #$ff, d0
  001F0C  5889                 addq.l   #$4, a1
  001F0E  2049                 movea.l  a1, a0
  001F10  3e3c0d01             move.w   #$d01, d7
  001F14  4ead00da             jsr      $da(a5)                         ; -> CODE 1 _SETBITS (JT23)

loc_1F18:
  001F18  206effe4             movea.l  -$1c(a6), a0
  001F1C  a029                 _HLock                                   ; trap $A029
  001F1E  206effe4             movea.l  -$1c(a6), a0
  001F22  2010                 move.l   (a0), d0
  001F24  486effc8             pea.l    -$38(a6)
  001F28  221f                 move.l   (a7)+, d1
  001F2A  242effd4             move.l   -$2c(a6), d2
  001F2E  4ebaf08e             jsr      JT70(pc)
  001F32  2d40ffdc             move.l   d0, -$24(a6)
  001F36  2e2effdc             move.l   -$24(a6), d7
  001F3A  6700000c             beq.w    loc_1F48
  001F3E  206effe4             movea.l  -$1c(a6), a0
  001F42  a02a                 _HUnlock                                 ; trap $A02A
  001F44  4efa00e8             jmp      loc_202E(pc)

loc_1F48:
  001F48  202effe0             move.l   -$20(a6), d0
  001F4C  4ebaec20             jsr      JT81(pc)
  001F50  2d40ffdc             move.l   d0, -$24(a6)
  001F54  4efa0068             jmp      loc_1FBE(pc)

loc_1F58:
  001F58  206effe4             movea.l  -$1c(a6), a0
  001F5C  2050                 movea.l  (a0), a0
  001F5E  52a80010             addq.l   #$1, $10(a0)
  001F62  20280010             move.l   $10(a0), d0
  001F66  5380                 subq.l   #$1, d0
  001F68  2d40ffd8             move.l   d0, -$28(a6)
  001F6C  222effd8             move.l   -$28(a6), d1
  001F70  5281                 addq.l   #$1, d1
  001F72  202effe4             move.l   -$1c(a6), d0
  001F76  4ebaf1ae             jsr      JT88(pc)
  001F7A  2d40ffdc             move.l   d0, -$24(a6)
  001F7E  206effe4             movea.l  -$1c(a6), a0
  001F82  a029                 _HLock                                   ; trap $A029
  001F84  206effe4             movea.l  -$1c(a6), a0
  001F88  2010                 move.l   (a0), d0
  001F8A  486effc8             pea.l    -$38(a6)
  001F8E  221f                 move.l   (a7)+, d1
  001F90  242effd4             move.l   -$2c(a6), d2
  001F94  4ebaf028             jsr      JT70(pc)
  001F98  2d40ffdc             move.l   d0, -$24(a6)
  001F9C  202effd4             move.l   -$2c(a6), d0
  001FA0  91aeffd8             sub.l    d0, -$28(a6)
  001FA4  2e2effd8             move.l   -$28(a6), d7
  001FA8  6f000014             ble.w    loc_1FBE
  001FAC  206effc8             movea.l  -$38(a6), a0
  001FB0  226effc8             movea.l  -$38(a6), a1
  001FB4  5089                 addq.l   #$8, a1
  001FB6  202effd8             move.l   -$28(a6), d0
  001FBA  e788                 lsl.l    #$3, d0
  001FBC  a02e                 _BlockMove                               ; trap $A02E

loc_1FBE:
  001FBE  206effc8             movea.l  -$38(a6), a0
  001FC2  20aeffec             move.l   -$14(a6), (a0)
  001FC6  42aeffd8             clr.l    -$28(a6)

loc_1FCA:
  001FCA  0cae00000004ffd8     cmpi.l   #$4, -$28(a6)
  001FD2  6c00002a             bge.w    loc_1FFE
  001FD6  202effd8             move.l   -$28(a6), d0
  001FDA  b0aeffd0             cmp.l    -$30(a6), d0
  001FDE  6c0c                 bge.b    loc_1FEC
  001FE0  206effbc             movea.l  -$44(a6), a0
  001FE4  d1eeffd8             adda.l   -$28(a6), a0
  001FE8  1010                 move.b   (a0), d0
  001FEA  6002                 bra.b    loc_1FEE

loc_1FEC:
  001FEC  4200                 clr.b    d0

loc_1FEE:
  001FEE  41eeffb8             lea.l    -$48(a6), a0
  001FF2  d1eeffd8             adda.l   -$28(a6), a0
  001FF6  1080                 move.b   d0, (a0)
  001FF8  52aeffd8             addq.l   #$1, -$28(a6)
  001FFC  60cc                 bra.b    loc_1FCA

loc_1FFE:
  001FFE  206effc8             movea.l  -$38(a6), a0
  002002  216effb80004         move.l   -$48(a6), $4(a0)
  002008  206effe4             movea.l  -$1c(a6), a0
  00200C  a02a                 _HUnlock                                 ; trap $A02A
  00200E  2e2efff4             move.l   -$c(a6), d7
  002012  6700000a             beq.w    loc_201E
  002016  206efff4             movea.l  -$c(a6), a0
  00201A  20aeffd4             move.l   -$2c(a6), (a0)

loc_201E:
  00201E  2e2efff0             move.l   -$10(a6), d7
  002022  6700000a             beq.w    loc_202E
  002026  206efff0             movea.l  -$10(a6), a0
  00202A  20aeffe4             move.l   -$1c(a6), (a0)

loc_202E:
  00202E  206effc0             movea.l  -$40(a6), a0
  002032  a02a                 _HUnlock                                 ; trap $A02A
  002034  202effdc             move.l   -$24(a6), d0
  002038  4e5e                 unlk     a6
  00203A  4e75                 rts

JT77:
  00203C  4e56ffa8             link.w   a6, #$ffa8
  002040  48ee6007ffec         movem.l  d0-d2/a5-a6, -$14(a6)
  002046  206efff0             movea.l  -$10(a6), a0
  00204A  2050                 movea.l  (a0), a0
  00204C  2d680008ffdc         move.l   $8(a0), -$24(a6)
  002052  206effdc             movea.l  -$24(a6), a0
  002056  a029                 _HLock                                   ; trap $A029
  002058  206effdc             movea.l  -$24(a6), a0
  00205C  a025                 _GetHandleSize                           ; trap $A025
  00205E  2400                 move.l   d0, d2
  002060  206effdc             movea.l  -$24(a6), a0
  002064  202effec             move.l   -$14(a6), d0
  002068  2210                 move.l   (a0), d1
  00206A  486effd0             pea.l    -$30(a6)
  00206E  261f                 move.l   (a7)+, d3
  002070  486effd8             pea.l    -$28(a6)
  002074  281f                 move.l   (a7)+, d4
  002076  486effe4             pea.l    -$1c(a6)
  00207A  2a1f                 move.l   (a7)+, d5
  00207C  4ebafa32             jsr      JT65(pc)
  002080  2d40ffe8             move.l   d0, -$18(a6)
  002084  206effdc             movea.l  -$24(a6), a0
  002088  a02a                 _HUnlock                                 ; trap $A02A
  00208A  2e2effe8             move.l   -$18(a6), d7
  00208E  6700000a             beq.w    loc_209A
  002092  202effe8             move.l   -$18(a6), d0

loc_2096:
  002096  4e5e                 unlk     a6
  002098  4e75                 rts

loc_209A:
  00209A  206effd8             movea.l  -$28(a6), a0
  00209E  a029                 _HLock                                   ; trap $A029
  0020A0  52aeffe4             addq.l   #$1, -$1c(a6)
  0020A4  242effe4             move.l   -$1c(a6), d2
  0020A8  5382                 subq.l   #$1, d2
  0020AA  206effd8             movea.l  -$28(a6), a0
  0020AE  2010                 move.l   (a0), d0
  0020B0  486effd4             pea.l    -$2c(a6)
  0020B4  221f                 move.l   (a7)+, d1
  0020B6  4ebaef06             jsr      JT70(pc)
  0020BA  202effd8             move.l   -$28(a6), d0
  0020BE  4ebaee0c             jsr      JT63(pc)
  0020C2  2d40ffe0             move.l   d0, -$20(a6)
  0020C6  206effd4             movea.l  -$2c(a6), a0
  0020CA  5088                 addq.l   #$8, a0
  0020CC  226effd4             movea.l  -$2c(a6), a1
  0020D0  202effe0             move.l   -$20(a6), d0
  0020D4  90aeffe4             sub.l    -$1c(a6), d0
  0020D8  e788                 lsl.l    #$3, d0
  0020DA  a02e                 _BlockMove                               ; trap $A02E
  0020DC  206effd8             movea.l  -$28(a6), a0
  0020E0  a02a                 _HUnlock                                 ; trap $A02A
  0020E2  53aeffe0             subq.l   #$1, -$20(a6)
  0020E6  202effd8             move.l   -$28(a6), d0
  0020EA  222effe0             move.l   -$20(a6), d1
  0020EE  4ebaf036             jsr      JT88(pc)
  0020F2  2d40ffe8             move.l   d0, -$18(a6)
  0020F6  206effd8             movea.l  -$28(a6), a0
  0020FA  2050                 movea.l  (a0), a0
  0020FC  53a80010             subq.l   #$1, $10(a0)
  002100  202effe8             move.l   -$18(a6), d0
  002104  6090                 bra.b    loc_2096
  002106  2457                 movea.l  (a7), a2
  002108  7379                 dc.w $7379
  00210A  00245753             ori.b    #$53, -(a4)
  00210E  4900                 dc.w     $4900
  002110  2457                 movea.l  (a7), a2
  002112  6f73                 ble.b    $2187
  002114  00245773             ori.b    #$73, -(a4)
  002118  7400                 moveq    #$0, d2
  00211A  0000                 ori.b    #$aa, d0
