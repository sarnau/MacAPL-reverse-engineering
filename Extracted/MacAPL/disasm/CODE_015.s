; CODE 15  (272 bytes; first jump-table entry at A5+$0548, 2 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT166:
  000000  4e56ffd0             link.w   a6, #$ffd0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  41fa00fe             lea.l    $108(pc), a0
  00000C  2008                 move.l   a0, d0
  00000E  7206                 moveq    #$6, d1
  000010  4ead02a2             jsr      $2a2(a5)                        ; -> CODE 5 JT80
  000014  4e5e                 unlk     a6
  000016  4e75                 rts

JT165:
  000018  4e56ffc2             link.w   a6, #$ffc2
  00001C  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  000022  4ead026a             jsr      $26a(a5)                        ; -> CODE 5 JT73
  000026  4a80                 tst.l    d0
  000028  66000008             bne.w    loc_0032
  00002C  4280                 clr.l    d0

loc_002E:
  00002E  4e5e                 unlk     a6
  000030  4e75                 rts

loc_0032:
  000032  4ead02da             jsr      $2da(a5)                        ; -> CODE 5 JT87
  000036  1d40fff2             move.b   d0, -$e(a6)
  00003A  102efff2             move.b   -$e(a6), d0
  00003E  4efa0060             jmp      loc_00A0(pc)

loc_0042:
  000042  102efff2             move.b   -$e(a6), d0
  000046  4880                 ext.w    d0
  000048  48c0                 ext.l    d0
  00004A  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  00004E  70ff                 moveq    #$ff, d0
  000050  60dc                 bra.b    loc_002E

loc_0052:
  000052  206efff4             movea.l  -$c(a6), a0
  000056  2050                 movea.l  (a0), a0
  000058  2d680010ffea         move.l   $10(a0), -$16(a6)
  00005E  2e2effea             move.l   -$16(a6), d7
  000062  6200000c             bhi.w    loc_0070
  000066  3f3c0001             move.w   #$1, -(a7)
  00006A  a9c8                 _SysBeep                                 ; trap $A9C8
  00006C  4280                 clr.l    d0
  00006E  60be                 bra.b    loc_002E

loc_0070:
  000070  53aeffea             subq.l   #$1, -$16(a6)
  000074  206efff4             movea.l  -$c(a6), a0
  000078  2050                 movea.l  (a0), a0
  00007A  216effea0010         move.l   -$16(a6), $10(a0)
  000080  202efff4             move.l   -$c(a6), d0
  000084  222effea             move.l   -$16(a6), d1
  000088  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  00008C  102efff2             move.b   -$e(a6), d0
  000090  4880                 ext.w    d0
  000092  48c0                 ext.l    d0
  000094  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  000098  4280                 clr.l    d0
  00009A  6092                 bra.b    loc_002E
  00009C  4efa000e             jmp      loc_00AC(pc)

loc_00A0:
  0000A0  0c000008             cmpi.b   #$8, d0
  0000A4  67ac                 beq.b    loc_0052
  0000A6  0c00000d             cmpi.b   #$d, d0
  0000AA  6796                 beq.b    loc_0042

loc_00AC:
  0000AC  102efff2             move.b   -$e(a6), d0
  0000B0  4880                 ext.w    d0
  0000B2  48c0                 ext.l    d0
  0000B4  4ead024a             jsr      $24a(a5)                        ; -> CODE 5 JT69
  0000B8  0c2e000dfff2         cmpi.b   #$d, -$e(a6)
  0000BE  66000008             bne.w    loc_00C8
  0000C2  70ff                 moveq    #$ff, d0
  0000C4  6000ff68             bra.w    loc_002E

loc_00C8:
  0000C8  206efff4             movea.l  -$c(a6), a0
  0000CC  2050                 movea.l  (a0), a0
  0000CE  52a80010             addq.l   #$1, $10(a0)
  0000D2  2d680010ffea         move.l   $10(a0), -$16(a6)
  0000D8  202efff4             move.l   -$c(a6), d0
  0000DC  222effea             move.l   -$16(a6), d1
  0000E0  4ead02e2             jsr      $2e2(a5)                        ; -> CODE 5 JT88
  0000E4  242effea             move.l   -$16(a6), d2
  0000E8  5382                 subq.l   #$1, d2
  0000EA  206efff4             movea.l  -$c(a6), a0
  0000EE  2010                 move.l   (a0), d0
  0000F0  486effee             pea.l    -$12(a6)
  0000F4  221f                 move.l   (a7)+, d1
  0000F6  4ead0252             jsr      $252(a5)                        ; -> CODE 5 JT70
  0000FA  206effee             movea.l  -$12(a6), a0
  0000FE  10aefff2             move.b   -$e(a6), (a0)
  000102  4280                 clr.l    d0
  000104  6000ff28             bra.w    loc_002E
  000108  2020                 move.l   -(a0), d0
  00010A  2020                 move.l   -(a0), d0
  00010C  2020                 move.l   -(a0), d0
  00010E  0000                 ori.b    #$aa, d0
