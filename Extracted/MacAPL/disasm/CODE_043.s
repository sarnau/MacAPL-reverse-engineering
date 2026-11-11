; CODE 43  (6648 bytes; first jump-table entry at A5+$0A30, 1 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT322:
  000000  4e56ffa8             link.w   a6, #$ffa8
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  426df12e             clr.w    -$ed2(a5)

loc_000C:
  00000C  0c6d0004f12e         cmpi.w   #$4, -$ed2(a5)
  000012  6600000e             bne.w    loc_0022
  000016  2d7c00000013ffd8     move.l   #$13, -$28(a6)
  00001E  4efa18c6             jmp      loc_18E6(pc)

loc_0022:
  000022  41edf130             lea.l    -$ed0(a5), a0
  000026  302df12e             move.w   -$ed2(a5), d0
  00002A  c1fc019a             muls.w   #$19a, d0
  00002E  d1c0                 adda.l   d0, a0
  000030  2e10                 move.l   (a0), d7
  000032  66000006             bne.w    loc_003A
  000036  4efa0008             jmp      loc_0040(pc)

loc_003A:
  00003A  526df12e             addq.w   #$1, -$ed2(a5)
  00003E  60cc                 bra.b    loc_000C

loc_0040:
  000040  2f0c                 move.l   a4, -(a7)
  000042  4ead0102             jsr      $102(a5)                        ; -> CODE 1 JT28
  000046  285f                 movea.l  (a7)+, a4
  000048  2f0c                 move.l   a4, -(a7)
  00004A  42a7                 clr.l    -(a7)
  00004C  3f3c014b             move.w   #$14b, -(a7)
  000050  a9ba                 _GetString                               ; trap $A9BA
  000052  205f                 movea.l  (a7)+, a0
  000054  285f                 movea.l  (a7)+, a4
  000056  2d48fff4             move.l   a0, -$c(a6)
  00005A  2f0c                 move.l   a4, -(a7)
  00005C  206efff4             movea.l  -$c(a6), a0
  000060  a029                 _HLock                                   ; trap $A029
  000062  285f                 movea.l  (a7)+, a4
  000064  2f0c                 move.l   a4, -(a7)
  000066  206efff4             movea.l  -$c(a6), a0
  00006A  43edf130             lea.l    -$ed0(a5), a1
  00006E  302df12e             move.w   -$ed2(a5), d0
  000072  c1fc019a             muls.w   #$19a, d0
  000076  d3c0                 adda.l   d0, a1
  000078  2009                 move.l   a1, d0
  00007A  2210                 move.l   (a0), d1
  00007C  4ead0272             jsr      $272(a5)                        ; -> CODE 5 JT74
  000080  285f                 movea.l  (a7)+, a4
  000082  2d40ffd8             move.l   d0, -$28(a6)
  000086  2e2effd8             move.l   -$28(a6), d7
  00008A  67000006             beq.w    loc_0092
  00008E  4efa1856             jmp      loc_18E6(pc)

loc_0092:
  000092  2f0c                 move.l   a4, -(a7)
  000094  206efff4             movea.l  -$c(a6), a0
  000098  a02a                 _HUnlock                                 ; trap $A02A
  00009A  285f                 movea.l  (a7)+, a4
  00009C  2f0c                 move.l   a4, -(a7)
  00009E  2f2efff4             move.l   -$c(a6), -(a7)
  0000A2  a9a3                 _ReleaseResource                         ; trap $A9A3
  0000A4  285f                 movea.l  (a7)+, a4
  0000A6  2f0c                 move.l   a4, -(a7)
  0000A8  486effd0             pea.l    -$30(a6)
  0000AC  201f                 move.l   (a7)+, d0
  0000AE  41fa183e             lea.l    $18ee(pc), a0
  0000B2  2208                 move.l   a0, d1
  0000B4  7408                 moveq    #$8, d2
  0000B6  7601                 moveq    #$1, d3
  0000B8  4284                 clr.l    d4
  0000BA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0000BE  285f                 movea.l  (a7)+, a4
  0000C0  2d40ffd8             move.l   d0, -$28(a6)
  0000C4  2e2effd8             move.l   -$28(a6), d7
  0000C8  67000006             beq.w    loc_00D0
  0000CC  4efa1818             jmp      loc_18E6(pc)

loc_00D0:
  0000D0  286effd0             movea.l  -$30(a6), a4
  0000D4  2854                 movea.l  (a4), a4
  0000D6  397c0024000e         move.w   #$24, $e(a4)
  0000DC  08ec00050004         bset.b   #$5, $4(a4)
  0000E2  08ec00030004         bset.b   #$3, $4(a4)
  0000E8  08ec00040004         bset.b   #$4, $4(a4)
  0000EE  08ec00010004         bset.b   #$1, $4(a4)
  0000F4  08ec00020004         bset.b   #$2, $4(a4)
  0000FA  08ec00000005         bset.b   #$0, $5(a4)
  000100  2f0c                 move.l   a4, -(a7)
  000102  4280                 clr.l    d0
  000104  222effd0             move.l   -$30(a6), d1
  000108  4282                 clr.l    d2
  00010A  4283                 clr.l    d3
  00010C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000110  285f                 movea.l  (a7)+, a4
  000112  2d40ffd8             move.l   d0, -$28(a6)
  000116  2e2effd8             move.l   -$28(a6), d7
  00011A  67000006             beq.w    loc_0122
  00011E  4efa17c6             jmp      loc_18E6(pc)

loc_0122:
  000122  2f0c                 move.l   a4, -(a7)
  000124  486effd0             pea.l    -$30(a6)
  000128  201f                 move.l   (a7)+, d0
  00012A  41fa17c9             lea.l    $18f5(pc), a0
  00012E  2208                 move.l   a0, d1
  000130  7402                 moveq    #$2, d2
  000132  4283                 clr.l    d3
  000134  7801                 moveq    #$1, d4
  000136  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00013A  285f                 movea.l  (a7)+, a4
  00013C  2d40ffd8             move.l   d0, -$28(a6)
  000140  2e2effd8             move.l   -$28(a6), d7
  000144  67000006             beq.w    loc_014C
  000148  4efa179c             jmp      loc_18E6(pc)

loc_014C:
  00014C  286effd0             movea.l  -$30(a6), a4
  000150  2854                 movea.l  (a4), a4
  000152  397c000d000e         move.w   #$d, $e(a4)
  000158  08ec00030004         bset.b   #$3, $4(a4)
  00015E  08ec00050004         bset.b   #$5, $4(a4)
  000164  08ec00040004         bset.b   #$4, $4(a4)
  00016A  08ec00000005         bset.b   #$0, $5(a4)
  000170  2f0c                 move.l   a4, -(a7)
  000172  4280                 clr.l    d0
  000174  222effd0             move.l   -$30(a6), d1
  000178  4282                 clr.l    d2
  00017A  4283                 clr.l    d3
  00017C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000180  285f                 movea.l  (a7)+, a4
  000182  2d40ffd8             move.l   d0, -$28(a6)
  000186  2e2effd8             move.l   -$28(a6), d7
  00018A  67000006             beq.w    loc_0192
  00018E  4efa1756             jmp      loc_18E6(pc)

loc_0192:
  000192  2f0c                 move.l   a4, -(a7)
  000194  486effd0             pea.l    -$30(a6)
  000198  201f                 move.l   (a7)+, d0
  00019A  41fa175d             lea.l    $18f9(pc), a0
  00019E  2208                 move.l   a0, d1
  0001A0  7408                 moveq    #$8, d2
  0001A2  7601                 moveq    #$1, d3
  0001A4  4284                 clr.l    d4
  0001A6  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0001AA  285f                 movea.l  (a7)+, a4
  0001AC  2d40ffd8             move.l   d0, -$28(a6)
  0001B0  2e2effd8             move.l   -$28(a6), d7
  0001B4  67000006             beq.w    loc_01BC
  0001B8  4efa172c             jmp      loc_18E6(pc)

loc_01BC:
  0001BC  286effd0             movea.l  -$30(a6), a4
  0001C0  2854                 movea.l  (a4), a4
  0001C2  397c0030000e         move.w   #$30, $e(a4)
  0001C8  08ec00050004         bset.b   #$5, $4(a4)
  0001CE  08ec00030004         bset.b   #$3, $4(a4)
  0001D4  08ec00040004         bset.b   #$4, $4(a4)
  0001DA  08ec00010004         bset.b   #$1, $4(a4)
  0001E0  08ec00020004         bset.b   #$2, $4(a4)
  0001E6  08ec00000005         bset.b   #$0, $5(a4)
  0001EC  2f0c                 move.l   a4, -(a7)
  0001EE  4280                 clr.l    d0
  0001F0  222effd0             move.l   -$30(a6), d1
  0001F4  4282                 clr.l    d2
  0001F6  4283                 clr.l    d3
  0001F8  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0001FC  285f                 movea.l  (a7)+, a4
  0001FE  2d40ffd8             move.l   d0, -$28(a6)
  000202  2e2effd8             move.l   -$28(a6), d7
  000206  67000006             beq.w    loc_020E
  00020A  4efa16da             jmp      loc_18E6(pc)

loc_020E:
  00020E  2f0c                 move.l   a4, -(a7)
  000210  486effd0             pea.l    -$30(a6)
  000214  201f                 move.l   (a7)+, d0
  000216  41fa16e5             lea.l    $18fd(pc), a0
  00021A  2208                 move.l   a0, d1
  00021C  7402                 moveq    #$2, d2
  00021E  7601                 moveq    #$1, d3
  000220  7803                 moveq    #$3, d4
  000222  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000226  285f                 movea.l  (a7)+, a4
  000228  2d40ffd8             move.l   d0, -$28(a6)
  00022C  2e2effd8             move.l   -$28(a6), d7
  000230  67000006             beq.w    loc_0238
  000234  4efa16b0             jmp      loc_18E6(pc)

loc_0238:
  000238  286effd0             movea.l  -$30(a6), a4
  00023C  2854                 movea.l  (a4), a4
  00023E  297c000000030010     move.l   #$3, $10(a4)
  000246  397c0031000e         move.w   #$31, $e(a4)
  00024C  08ec00030004         bset.b   #$3, $4(a4)
  000252  08ec00050004         bset.b   #$5, $4(a4)
  000258  08ec00040004         bset.b   #$4, $4(a4)
  00025E  2f0c                 move.l   a4, -(a7)
  000260  4280                 clr.l    d0
  000262  222effd0             move.l   -$30(a6), d1
  000266  4282                 clr.l    d2
  000268  4283                 clr.l    d3
  00026A  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00026E  285f                 movea.l  (a7)+, a4
  000270  2d40ffd8             move.l   d0, -$28(a6)
  000274  2e2effd8             move.l   -$28(a6), d7
  000278  67000006             beq.w    loc_0280
  00027C  4efa1668             jmp      loc_18E6(pc)

loc_0280:
  000280  2f0c                 move.l   a4, -(a7)
  000282  486effd0             pea.l    -$30(a6)
  000286  201f                 move.l   (a7)+, d0
  000288  41fa167c             lea.l    $1906(pc), a0
  00028C  2208                 move.l   a0, d1
  00028E  7402                 moveq    #$2, d2
  000290  4283                 clr.l    d3
  000292  7801                 moveq    #$1, d4
  000294  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000298  285f                 movea.l  (a7)+, a4
  00029A  2d40ffd8             move.l   d0, -$28(a6)
  00029E  2e2effd8             move.l   -$28(a6), d7
  0002A2  67000006             beq.w    loc_02AA
  0002A6  4efa163e             jmp      loc_18E6(pc)

loc_02AA:
  0002AA  286effd0             movea.l  -$30(a6), a4
  0002AE  2854                 movea.l  (a4), a4
  0002B0  397c000b000e         move.w   #$b, $e(a4)
  0002B6  08ec00030004         bset.b   #$3, $4(a4)
  0002BC  08ec00050004         bset.b   #$5, $4(a4)
  0002C2  08ec00040004         bset.b   #$4, $4(a4)
  0002C8  2f0c                 move.l   a4, -(a7)
  0002CA  4280                 clr.l    d0
  0002CC  222effd0             move.l   -$30(a6), d1
  0002D0  4282                 clr.l    d2
  0002D2  4283                 clr.l    d3
  0002D4  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0002D8  285f                 movea.l  (a7)+, a4
  0002DA  2d40ffd8             move.l   d0, -$28(a6)
  0002DE  2e2effd8             move.l   -$28(a6), d7
  0002E2  67000006             beq.w    loc_02EA
  0002E6  4efa15fe             jmp      loc_18E6(pc)

loc_02EA:
  0002EA  2f0c                 move.l   a4, -(a7)
  0002EC  486effd0             pea.l    -$30(a6)
  0002F0  201f                 move.l   (a7)+, d0
  0002F2  41fa1616             lea.l    $190a(pc), a0
  0002F6  2208                 move.l   a0, d1
  0002F8  7402                 moveq    #$2, d2
  0002FA  4283                 clr.l    d3
  0002FC  7801                 moveq    #$1, d4
  0002FE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000302  285f                 movea.l  (a7)+, a4
  000304  2d40ffd8             move.l   d0, -$28(a6)
  000308  2e2effd8             move.l   -$28(a6), d7
  00030C  67000006             beq.w    loc_0314
  000310  4efa15d4             jmp      loc_18E6(pc)

loc_0314:
  000314  286effd0             movea.l  -$30(a6), a4
  000318  2854                 movea.l  (a4), a4
  00031A  41edf130             lea.l    -$ed0(a5), a0
  00031E  302df12e             move.w   -$ed2(a5), d0
  000322  c1fc019a             muls.w   #$19a, d0
  000326  d1c0                 adda.l   d0, a0
  000328  217c0000003c015e     move.l   #$3c, $15e(a0)
  000330  297c0000003c0010     move.l   #$3c, $10(a4)
  000338  08ec00030004         bset.b   #$3, $4(a4)
  00033E  08ec00050004         bset.b   #$5, $4(a4)
  000344  08ec00040004         bset.b   #$4, $4(a4)
  00034A  2f0c                 move.l   a4, -(a7)
  00034C  4280                 clr.l    d0
  00034E  222effd0             move.l   -$30(a6), d1
  000352  4282                 clr.l    d2
  000354  4283                 clr.l    d3
  000356  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00035A  285f                 movea.l  (a7)+, a4
  00035C  2d40ffd8             move.l   d0, -$28(a6)
  000360  2e2effd8             move.l   -$28(a6), d7
  000364  67000006             beq.w    loc_036C
  000368  4efa157c             jmp      loc_18E6(pc)

loc_036C:
  00036C  2f0c                 move.l   a4, -(a7)
  00036E  486effd0             pea.l    -$30(a6)
  000372  201f                 move.l   (a7)+, d0
  000374  41fa1598             lea.l    $190e(pc), a0
  000378  2208                 move.l   a0, d1
  00037A  7402                 moveq    #$2, d2
  00037C  7601                 moveq    #$1, d3
  00037E  7807                 moveq    #$7, d4
  000380  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000384  285f                 movea.l  (a7)+, a4
  000386  2d40ffd8             move.l   d0, -$28(a6)
  00038A  2e2effd8             move.l   -$28(a6), d7
  00038E  67000006             beq.w    loc_0396
  000392  4efa1552             jmp      loc_18E6(pc)

loc_0396:
  000396  286effd0             movea.l  -$30(a6), a4
  00039A  2854                 movea.l  (a4), a4
  00039C  397c0003000e         move.w   #$3, $e(a4)
  0003A2  297c000000070010     move.l   #$7, $10(a4)
  0003AA  08ec00030004         bset.b   #$3, $4(a4)
  0003B0  08ec00050004         bset.b   #$5, $4(a4)
  0003B6  08ec00040004         bset.b   #$4, $4(a4)
  0003BC  2f0c                 move.l   a4, -(a7)
  0003BE  4280                 clr.l    d0
  0003C0  222effd0             move.l   -$30(a6), d1
  0003C4  4282                 clr.l    d2
  0003C6  4283                 clr.l    d3
  0003C8  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0003CC  285f                 movea.l  (a7)+, a4
  0003CE  2d40ffd8             move.l   d0, -$28(a6)
  0003D2  2e2effd8             move.l   -$28(a6), d7
  0003D6  67000006             beq.w    loc_03DE
  0003DA  4efa150a             jmp      loc_18E6(pc)

loc_03DE:
  0003DE  2f0c                 move.l   a4, -(a7)
  0003E0  486effd0             pea.l    -$30(a6)
  0003E4  201f                 move.l   (a7)+, d0
  0003E6  41fa152a             lea.l    $1912(pc), a0
  0003EA  2208                 move.l   a0, d1
  0003EC  7408                 moveq    #$8, d2
  0003EE  7601                 moveq    #$1, d3
  0003F0  4284                 clr.l    d4
  0003F2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0003F6  285f                 movea.l  (a7)+, a4
  0003F8  2d40ffd8             move.l   d0, -$28(a6)
  0003FC  2e2effd8             move.l   -$28(a6), d7
  000400  67000006             beq.w    loc_0408
  000404  4efa14e0             jmp      loc_18E6(pc)

loc_0408:
  000408  286effd0             movea.l  -$30(a6), a4
  00040C  2854                 movea.l  (a4), a4
  00040E  397c003a000e         move.w   #$3a, $e(a4)
  000414  08ec00050004         bset.b   #$5, $4(a4)
  00041A  08ec00030004         bset.b   #$3, $4(a4)
  000420  08ec00040004         bset.b   #$4, $4(a4)
  000426  08ec00000004         bset.b   #$0, $4(a4)
  00042C  08ec00010004         bset.b   #$1, $4(a4)
  000432  08ec00000005         bset.b   #$0, $5(a4)
  000438  2f0c                 move.l   a4, -(a7)
  00043A  4280                 clr.l    d0
  00043C  222effd0             move.l   -$30(a6), d1
  000440  4282                 clr.l    d2
  000442  4283                 clr.l    d3
  000444  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000448  285f                 movea.l  (a7)+, a4
  00044A  2d40ffd8             move.l   d0, -$28(a6)
  00044E  2e2effd8             move.l   -$28(a6), d7
  000452  67000006             beq.w    loc_045A
  000456  4efa148e             jmp      loc_18E6(pc)

loc_045A:
  00045A  2f0c                 move.l   a4, -(a7)
  00045C  486effd0             pea.l    -$30(a6)
  000460  201f                 move.l   (a7)+, d0
  000462  41fa14b5             lea.l    $1919(pc), a0
  000466  2208                 move.l   a0, d1
  000468  7408                 moveq    #$8, d2
  00046A  7601                 moveq    #$1, d3
  00046C  4284                 clr.l    d4
  00046E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000472  285f                 movea.l  (a7)+, a4
  000474  2d40ffd8             move.l   d0, -$28(a6)
  000478  2e2effd8             move.l   -$28(a6), d7
  00047C  67000006             beq.w    loc_0484
  000480  4efa1464             jmp      loc_18E6(pc)

loc_0484:
  000484  286effd0             movea.l  -$30(a6), a4
  000488  2854                 movea.l  (a4), a4
  00048A  397c0041000e         move.w   #$41, $e(a4)
  000490  08ec00050004         bset.b   #$5, $4(a4)
  000496  08ec00030004         bset.b   #$3, $4(a4)
  00049C  08ec00040004         bset.b   #$4, $4(a4)
  0004A2  08ec00010004         bset.b   #$1, $4(a4)
  0004A8  08ec00020004         bset.b   #$2, $4(a4)
  0004AE  08ec00000005         bset.b   #$0, $5(a4)
  0004B4  2f0c                 move.l   a4, -(a7)
  0004B6  4280                 clr.l    d0
  0004B8  222effd0             move.l   -$30(a6), d1
  0004BC  4282                 clr.l    d2
  0004BE  4283                 clr.l    d3
  0004C0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0004C4  285f                 movea.l  (a7)+, a4
  0004C6  2d40ffd8             move.l   d0, -$28(a6)
  0004CA  2e2effd8             move.l   -$28(a6), d7
  0004CE  67000006             beq.w    loc_04D6
  0004D2  4efa1412             jmp      loc_18E6(pc)

loc_04D6:
  0004D6  2f0c                 move.l   a4, -(a7)
  0004D8  486effd0             pea.l    -$30(a6)
  0004DC  201f                 move.l   (a7)+, d0
  0004DE  41fa143e             lea.l    $191e(pc), a0
  0004E2  2208                 move.l   a0, d1
  0004E4  7408                 moveq    #$8, d2
  0004E6  7601                 moveq    #$1, d3
  0004E8  4284                 clr.l    d4
  0004EA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0004EE  285f                 movea.l  (a7)+, a4
  0004F0  2d40ffd8             move.l   d0, -$28(a6)
  0004F4  2e2effd8             move.l   -$28(a6), d7
  0004F8  67000006             beq.w    loc_0500
  0004FC  4efa13e8             jmp      loc_18E6(pc)

loc_0500:
  000500  286effd0             movea.l  -$30(a6), a4
  000504  2854                 movea.l  (a4), a4
  000506  397c0042000e         move.w   #$42, $e(a4)
  00050C  08ec00050004         bset.b   #$5, $4(a4)
  000512  08ec00030004         bset.b   #$3, $4(a4)
  000518  08ec00040004         bset.b   #$4, $4(a4)
  00051E  08ec00010004         bset.b   #$1, $4(a4)
  000524  08ec00020004         bset.b   #$2, $4(a4)
  00052A  08ec00000005         bset.b   #$0, $5(a4)
  000530  2f0c                 move.l   a4, -(a7)
  000532  4280                 clr.l    d0
  000534  222effd0             move.l   -$30(a6), d1
  000538  4282                 clr.l    d2
  00053A  4283                 clr.l    d3
  00053C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000540  285f                 movea.l  (a7)+, a4
  000542  2d40ffd8             move.l   d0, -$28(a6)
  000546  2e2effd8             move.l   -$28(a6), d7
  00054A  67000006             beq.w    loc_0552
  00054E  4efa1396             jmp      loc_18E6(pc)

loc_0552:
  000552  2f0c                 move.l   a4, -(a7)
  000554  486effd0             pea.l    -$30(a6)
  000558  201f                 move.l   (a7)+, d0
  00055A  41fa13c7             lea.l    $1923(pc), a0
  00055E  2208                 move.l   a0, d1
  000560  7408                 moveq    #$8, d2
  000562  7601                 moveq    #$1, d3
  000564  4284                 clr.l    d4
  000566  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00056A  285f                 movea.l  (a7)+, a4
  00056C  2d40ffd8             move.l   d0, -$28(a6)
  000570  2e2effd8             move.l   -$28(a6), d7
  000574  67000006             beq.w    loc_057C
  000578  4efa136c             jmp      loc_18E6(pc)

loc_057C:
  00057C  286effd0             movea.l  -$30(a6), a4
  000580  2854                 movea.l  (a4), a4
  000582  397c003f000e         move.w   #$3f, $e(a4)
  000588  08ec00050004         bset.b   #$5, $4(a4)
  00058E  08ec00030004         bset.b   #$3, $4(a4)
  000594  08ec00040004         bset.b   #$4, $4(a4)
  00059A  08ec00010004         bset.b   #$1, $4(a4)
  0005A0  08ec00000004         bset.b   #$0, $4(a4)
  0005A6  08ec00020004         bset.b   #$2, $4(a4)
  0005AC  08ec00000005         bset.b   #$0, $5(a4)
  0005B2  2f0c                 move.l   a4, -(a7)
  0005B4  4280                 clr.l    d0
  0005B6  222effd0             move.l   -$30(a6), d1
  0005BA  4282                 clr.l    d2
  0005BC  4283                 clr.l    d3
  0005BE  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0005C2  285f                 movea.l  (a7)+, a4
  0005C4  2d40ffd8             move.l   d0, -$28(a6)
  0005C8  2e2effd8             move.l   -$28(a6), d7
  0005CC  67000006             beq.w    loc_05D4
  0005D0  4efa1314             jmp      loc_18E6(pc)

loc_05D4:
  0005D4  2f0c                 move.l   a4, -(a7)
  0005D6  486effd0             pea.l    -$30(a6)
  0005DA  201f                 move.l   (a7)+, d0
  0005DC  41fa134a             lea.l    $1928(pc), a0
  0005E0  2208                 move.l   a0, d1
  0005E2  7408                 moveq    #$8, d2
  0005E4  7601                 moveq    #$1, d3
  0005E6  4284                 clr.l    d4
  0005E8  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0005EC  285f                 movea.l  (a7)+, a4
  0005EE  2d40ffd8             move.l   d0, -$28(a6)
  0005F2  2e2effd8             move.l   -$28(a6), d7
  0005F6  67000006             beq.w    loc_05FE
  0005FA  4efa12ea             jmp      loc_18E6(pc)

loc_05FE:
  0005FE  286effd0             movea.l  -$30(a6), a4
  000602  2854                 movea.l  (a4), a4
  000604  397c0040000e         move.w   #$40, $e(a4)
  00060A  08ec00050004         bset.b   #$5, $4(a4)
  000610  08ec00030004         bset.b   #$3, $4(a4)
  000616  08ec00040004         bset.b   #$4, $4(a4)
  00061C  08ec00010004         bset.b   #$1, $4(a4)
  000622  08ec00000004         bset.b   #$0, $4(a4)
  000628  08ec00020004         bset.b   #$2, $4(a4)
  00062E  08ec00000005         bset.b   #$0, $5(a4)
  000634  2f0c                 move.l   a4, -(a7)
  000636  4280                 clr.l    d0
  000638  222effd0             move.l   -$30(a6), d1
  00063C  4282                 clr.l    d2
  00063E  4283                 clr.l    d3
  000640  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000644  285f                 movea.l  (a7)+, a4
  000646  2d40ffd8             move.l   d0, -$28(a6)
  00064A  2e2effd8             move.l   -$28(a6), d7
  00064E  67000006             beq.w    loc_0656
  000652  4efa1292             jmp      loc_18E6(pc)

loc_0656:
  000656  2f0c                 move.l   a4, -(a7)
  000658  486effd0             pea.l    -$30(a6)
  00065C  201f                 move.l   (a7)+, d0
  00065E  41fa12cd             lea.l    $192d(pc), a0
  000662  2208                 move.l   a0, d1
  000664  7408                 moveq    #$8, d2
  000666  7601                 moveq    #$1, d3
  000668  4284                 clr.l    d4
  00066A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00066E  285f                 movea.l  (a7)+, a4
  000670  2d40ffd8             move.l   d0, -$28(a6)
  000674  2e2effd8             move.l   -$28(a6), d7
  000678  67000006             beq.w    loc_0680
  00067C  4efa1268             jmp      loc_18E6(pc)

loc_0680:
  000680  286effd0             movea.l  -$30(a6), a4
  000684  2854                 movea.l  (a4), a4
  000686  397c0039000e         move.w   #$39, $e(a4)
  00068C  08ec00050004         bset.b   #$5, $4(a4)
  000692  08ec00030004         bset.b   #$3, $4(a4)
  000698  08ec00040004         bset.b   #$4, $4(a4)
  00069E  08ec00000004         bset.b   #$0, $4(a4)
  0006A4  08ec00010004         bset.b   #$1, $4(a4)
  0006AA  08ec00000005         bset.b   #$0, $5(a4)
  0006B0  2f0c                 move.l   a4, -(a7)
  0006B2  4280                 clr.l    d0
  0006B4  222effd0             move.l   -$30(a6), d1
  0006B8  4282                 clr.l    d2
  0006BA  4283                 clr.l    d3
  0006BC  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0006C0  285f                 movea.l  (a7)+, a4
  0006C2  2d40ffd8             move.l   d0, -$28(a6)
  0006C6  2e2effd8             move.l   -$28(a6), d7
  0006CA  67000006             beq.w    loc_06D2
  0006CE  4efa1216             jmp      loc_18E6(pc)

loc_06D2:
  0006D2  2f0c                 move.l   a4, -(a7)
  0006D4  486effd0             pea.l    -$30(a6)
  0006D8  201f                 move.l   (a7)+, d0
  0006DA  41fa1257             lea.l    $1933(pc), a0
  0006DE  2208                 move.l   a0, d1
  0006E0  7401                 moveq    #$1, d2
  0006E2  7601                 moveq    #$1, d3
  0006E4  4284                 clr.l    d4
  0006E6  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0006EA  285f                 movea.l  (a7)+, a4
  0006EC  2d40ffd8             move.l   d0, -$28(a6)
  0006F0  2e2effd8             move.l   -$28(a6), d7
  0006F4  67000006             beq.w    loc_06FC
  0006F8  4efa11ec             jmp      loc_18E6(pc)

loc_06FC:
  0006FC  286effd0             movea.l  -$30(a6), a4
  000700  2854                 movea.l  (a4), a4
  000702  397c000f000e         move.w   #$f, $e(a4)
  000708  08ec00030004         bset.b   #$3, $4(a4)
  00070E  08ec00050004         bset.b   #$5, $4(a4)
  000714  08ec00040004         bset.b   #$4, $4(a4)
  00071A  2f0c                 move.l   a4, -(a7)
  00071C  4280                 clr.l    d0
  00071E  222effd0             move.l   -$30(a6), d1
  000722  4282                 clr.l    d2
  000724  4283                 clr.l    d3
  000726  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00072A  285f                 movea.l  (a7)+, a4
  00072C  2d40ffd8             move.l   d0, -$28(a6)
  000730  2e2effd8             move.l   -$28(a6), d7
  000734  67000006             beq.w    loc_073C
  000738  4efa11ac             jmp      loc_18E6(pc)

loc_073C:
  00073C  2f0c                 move.l   a4, -(a7)
  00073E  486effd0             pea.l    -$30(a6)
  000742  201f                 move.l   (a7)+, d0
  000744  41fa11f1             lea.l    $1937(pc), a0
  000748  2208                 move.l   a0, d1
  00074A  7401                 moveq    #$1, d2
  00074C  7601                 moveq    #$1, d3
  00074E  7809                 moveq    #$9, d4
  000750  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000754  285f                 movea.l  (a7)+, a4
  000756  2d40ffd8             move.l   d0, -$28(a6)
  00075A  2e2effd8             move.l   -$28(a6), d7
  00075E  67000006             beq.w    loc_0766
  000762  4efa1182             jmp      loc_18E6(pc)

loc_0766:
  000766  41edf130             lea.l    -$ed0(a5), a0
  00076A  302df12e             move.w   -$ed2(a5), d0
  00076E  c1fc019a             muls.w   #$19a, d0
  000772  d1c0                 adda.l   d0, a0
  000774  216effd0016a         move.l   -$30(a6), $16a(a0)
  00077A  2f0c                 move.l   a4, -(a7)
  00077C  206effd0             movea.l  -$30(a6), a0
  000780  a029                 _HLock                                   ; trap $A029
  000782  285f                 movea.l  (a7)+, a4
  000784  286effd0             movea.l  -$30(a6), a4
  000788  2854                 movea.l  (a4), a4
  00078A  297c000000090010     move.l   #$9, $10(a4)
  000792  2f0c                 move.l   a4, -(a7)
  000794  41fa11a5             lea.l    $193b(pc), a0
  000798  226effa4             movea.l  -$5c(a6), a1
  00079C  d3fc00000014         adda.l   #$14, a1
  0007A2  7009                 moveq    #$9, d0
  0007A4  a02e                 _BlockMove                               ; trap $A02E
  0007A6  285f                 movea.l  (a7)+, a4
  0007A8  397c002d000e         move.w   #$2d, $e(a4)
  0007AE  08ec00030004         bset.b   #$3, $4(a4)
  0007B4  08ec00040004         bset.b   #$4, $4(a4)
  0007BA  2f0c                 move.l   a4, -(a7)
  0007BC  206effd0             movea.l  -$30(a6), a0
  0007C0  a02a                 _HUnlock                                 ; trap $A02A
  0007C2  285f                 movea.l  (a7)+, a4
  0007C4  2f0c                 move.l   a4, -(a7)
  0007C6  4280                 clr.l    d0
  0007C8  222effd0             move.l   -$30(a6), d1
  0007CC  4282                 clr.l    d2
  0007CE  4283                 clr.l    d3
  0007D0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0007D4  285f                 movea.l  (a7)+, a4
  0007D6  2d40ffd8             move.l   d0, -$28(a6)
  0007DA  2e2effd8             move.l   -$28(a6), d7
  0007DE  67000006             beq.w    loc_07E6
  0007E2  4efa1102             jmp      loc_18E6(pc)

loc_07E6:
  0007E6  2f0c                 move.l   a4, -(a7)
  0007E8  486effd0             pea.l    -$30(a6)
  0007EC  201f                 move.l   (a7)+, d0
  0007EE  41fa1155             lea.l    $1945(pc), a0
  0007F2  2208                 move.l   a0, d1
  0007F4  7402                 moveq    #$2, d2
  0007F6  4283                 clr.l    d3
  0007F8  7801                 moveq    #$1, d4
  0007FA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0007FE  285f                 movea.l  (a7)+, a4
  000800  2d40ffd8             move.l   d0, -$28(a6)
  000804  2e2effd8             move.l   -$28(a6), d7
  000808  67000006             beq.w    loc_0810
  00080C  4efa10d8             jmp      loc_18E6(pc)

loc_0810:
  000810  286effd0             movea.l  -$30(a6), a4
  000814  2854                 movea.l  (a4), a4
  000816  297c000041a70010     move.l   #$41a7, $10(a4)
  00081E  41edf130             lea.l    -$ed0(a5), a0
  000822  302df12e             move.w   -$ed2(a5), d0
  000826  c1fc019a             muls.w   #$19a, d0
  00082A  d1c0                 adda.l   d0, a0
  00082C  217a11b60154         move.l   $19e4(pc), $154(a0)
  000832  217a11b40158         move.l   $19e8(pc), $158(a0)
  000838  317a11b2015c         move.w   $19ec(pc), $15c(a0)
  00083E  397c002b000e         move.w   #$2b, $e(a4)
  000844  08ec00030004         bset.b   #$3, $4(a4)
  00084A  08ec00040004         bset.b   #$4, $4(a4)
  000850  2f0c                 move.l   a4, -(a7)
  000852  4280                 clr.l    d0
  000854  222effd0             move.l   -$30(a6), d1
  000858  4282                 clr.l    d2
  00085A  4283                 clr.l    d3
  00085C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000860  285f                 movea.l  (a7)+, a4
  000862  2d40ffd8             move.l   d0, -$28(a6)
  000866  2e2effd8             move.l   -$28(a6), d7
  00086A  67000006             beq.w    loc_0872
  00086E  4efa1076             jmp      loc_18E6(pc)

loc_0872:
  000872  2f0c                 move.l   a4, -(a7)
  000874  486effd0             pea.l    -$30(a6)
  000878  201f                 move.l   (a7)+, d0
  00087A  41fa10cd             lea.l    $1949(pc), a0
  00087E  2208                 move.l   a0, d1
  000880  7408                 moveq    #$8, d2
  000882  7601                 moveq    #$1, d3
  000884  4284                 clr.l    d4
  000886  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00088A  285f                 movea.l  (a7)+, a4
  00088C  2d40ffd8             move.l   d0, -$28(a6)
  000890  2e2effd8             move.l   -$28(a6), d7
  000894  67000006             beq.w    loc_089C
  000898  4efa104c             jmp      loc_18E6(pc)

loc_089C:
  00089C  286effd0             movea.l  -$30(a6), a4
  0008A0  2854                 movea.l  (a4), a4
  0008A2  397c0038000e         move.w   #$38, $e(a4)
  0008A8  08ec00050004         bset.b   #$5, $4(a4)
  0008AE  08ec00030004         bset.b   #$3, $4(a4)
  0008B4  08ec00040004         bset.b   #$4, $4(a4)
  0008BA  08ec00000005         bset.b   #$0, $5(a4)
  0008C0  2f0c                 move.l   a4, -(a7)
  0008C2  4280                 clr.l    d0
  0008C4  222effd0             move.l   -$30(a6), d1
  0008C8  4282                 clr.l    d2
  0008CA  4283                 clr.l    d3
  0008CC  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0008D0  285f                 movea.l  (a7)+, a4
  0008D2  2d40ffd8             move.l   d0, -$28(a6)
  0008D6  2e2effd8             move.l   -$28(a6), d7
  0008DA  67000006             beq.w    loc_08E2
  0008DE  4efa1006             jmp      loc_18E6(pc)

loc_08E2:
  0008E2  2f0c                 move.l   a4, -(a7)
  0008E4  486effd0             pea.l    -$30(a6)
  0008E8  201f                 move.l   (a7)+, d0
  0008EA  41fa1064             lea.l    $1950(pc), a0
  0008EE  2208                 move.l   a0, d1
  0008F0  7402                 moveq    #$2, d2
  0008F2  4283                 clr.l    d3
  0008F4  7801                 moveq    #$1, d4
  0008F6  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0008FA  285f                 movea.l  (a7)+, a4
  0008FC  2d40ffd8             move.l   d0, -$28(a6)
  000900  2e2effd8             move.l   -$28(a6), d7
  000904  67000006             beq.w    loc_090C
  000908  4efa0fdc             jmp      loc_18E6(pc)

loc_090C:
  00090C  286effd0             movea.l  -$30(a6), a4
  000910  2854                 movea.l  (a4), a4
  000912  41edf130             lea.l    -$ed0(a5), a0
  000916  302df12e             move.w   -$ed2(a5), d0
  00091A  c1fc019a             muls.w   #$19a, d0
  00091E  d1c0                 adda.l   d0, a0
  000920  217c0000004b0150     move.l   #$4b, $150(a0)
  000928  297c0000004b0010     move.l   #$4b, $10(a4)
  000930  397c0027000e         move.w   #$27, $e(a4)
  000936  08ec00030004         bset.b   #$3, $4(a4)
  00093C  08ec00040004         bset.b   #$4, $4(a4)
  000942  2f0c                 move.l   a4, -(a7)
  000944  4280                 clr.l    d0
  000946  222effd0             move.l   -$30(a6), d1
  00094A  4282                 clr.l    d2
  00094C  4283                 clr.l    d3
  00094E  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000952  285f                 movea.l  (a7)+, a4
  000954  2d40ffd8             move.l   d0, -$28(a6)
  000958  2e2effd8             move.l   -$28(a6), d7
  00095C  67000006             beq.w    loc_0964
  000960  4efa0f84             jmp      loc_18E6(pc)

loc_0964:
  000964  2f0c                 move.l   a4, -(a7)
  000966  486effd0             pea.l    -$30(a6)
  00096A  201f                 move.l   (a7)+, d0
  00096C  41fa0fe6             lea.l    $1954(pc), a0
  000970  2208                 move.l   a0, d1
  000972  7401                 moveq    #$1, d2
  000974  7601                 moveq    #$1, d3
  000976  4284                 clr.l    d4
  000978  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00097C  285f                 movea.l  (a7)+, a4
  00097E  2d40ffd8             move.l   d0, -$28(a6)
  000982  2e2effd8             move.l   -$28(a6), d7
  000986  67000006             beq.w    loc_098E
  00098A  4efa0f5a             jmp      loc_18E6(pc)

loc_098E:
  00098E  286effd0             movea.l  -$30(a6), a4
  000992  2854                 movea.l  (a4), a4
  000994  397c0025000e         move.w   #$25, $e(a4)
  00099A  08ec00030004         bset.b   #$3, $4(a4)
  0009A0  08ec00040004         bset.b   #$4, $4(a4)
  0009A6  2f0c                 move.l   a4, -(a7)
  0009A8  4280                 clr.l    d0
  0009AA  222effd0             move.l   -$30(a6), d1
  0009AE  4282                 clr.l    d2
  0009B0  4283                 clr.l    d3
  0009B2  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0009B6  285f                 movea.l  (a7)+, a4
  0009B8  2d40ffd8             move.l   d0, -$28(a6)
  0009BC  2e2effd8             move.l   -$28(a6), d7
  0009C0  67000006             beq.w    loc_09C8
  0009C4  4efa0f20             jmp      loc_18E6(pc)

loc_09C8:
  0009C8  2f0c                 move.l   a4, -(a7)
  0009CA  486effd0             pea.l    -$30(a6)
  0009CE  201f                 move.l   (a7)+, d0
  0009D0  41fa0f86             lea.l    $1958(pc), a0
  0009D4  2208                 move.l   a0, d1
  0009D6  7402                 moveq    #$2, d2
  0009D8  4283                 clr.l    d3
  0009DA  7801                 moveq    #$1, d4
  0009DC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0009E0  285f                 movea.l  (a7)+, a4
  0009E2  2d40ffd8             move.l   d0, -$28(a6)
  0009E6  2e2effd8             move.l   -$28(a6), d7
  0009EA  67000006             beq.w    loc_09F2
  0009EE  4efa0ef6             jmp      loc_18E6(pc)

loc_09F2:
  0009F2  286effd0             movea.l  -$30(a6), a4
  0009F6  2854                 movea.l  (a4), a4
  0009F8  397c0009000e         move.w   #$9, $e(a4)
  0009FE  41edf130             lea.l    -$ed0(a5), a0
  000A02  302df12e             move.w   -$ed2(a5), d0
  000A06  c1fc019a             muls.w   #$19a, d0
  000A0A  d1c0                 adda.l   d0, a0
  000A0C  217c0000000a014c     move.l   #$a, $14c(a0)
  000A14  297c0000000a0010     move.l   #$a, $10(a4)
  000A1C  08ec00030004         bset.b   #$3, $4(a4)
  000A22  08ec00040004         bset.b   #$4, $4(a4)
  000A28  2f0c                 move.l   a4, -(a7)
  000A2A  4280                 clr.l    d0
  000A2C  222effd0             move.l   -$30(a6), d1
  000A30  4282                 clr.l    d2
  000A32  4283                 clr.l    d3
  000A34  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000A38  285f                 movea.l  (a7)+, a4
  000A3A  2d40ffd8             move.l   d0, -$28(a6)
  000A3E  2e2effd8             move.l   -$28(a6), d7
  000A42  67000006             beq.w    loc_0A4A
  000A46  4efa0e9e             jmp      loc_18E6(pc)

loc_0A4A:
  000A4A  2f0c                 move.l   a4, -(a7)
  000A4C  486effd0             pea.l    -$30(a6)
  000A50  201f                 move.l   (a7)+, d0
  000A52  41fa0f08             lea.l    $195c(pc), a0
  000A56  2208                 move.l   a0, d1
  000A58  7401                 moveq    #$1, d2
  000A5A  7602                 moveq    #$2, d3
  000A5C  4284                 clr.l    d4
  000A5E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000A62  285f                 movea.l  (a7)+, a4
  000A64  2d40ffd8             move.l   d0, -$28(a6)
  000A68  2e2effd8             move.l   -$28(a6), d7
  000A6C  67000006             beq.w    loc_0A74
  000A70  4efa0e74             jmp      loc_18E6(pc)

loc_0A74:
  000A74  286effd0             movea.l  -$30(a6), a4
  000A78  2854                 movea.l  (a4), a4
  000A7A  397c0045000e         move.w   #$45, $e(a4)
  000A80  42ac0010             clr.l    $10(a4)
  000A84  42ac0010             clr.l    $10(a4)
  000A88  08ec00030004         bset.b   #$3, $4(a4)
  000A8E  08ec00040004         bset.b   #$4, $4(a4)
  000A94  2f0c                 move.l   a4, -(a7)
  000A96  4280                 clr.l    d0
  000A98  222effd0             move.l   -$30(a6), d1
  000A9C  4282                 clr.l    d2
  000A9E  4283                 clr.l    d3
  000AA0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000AA4  285f                 movea.l  (a7)+, a4
  000AA6  2d40ffd8             move.l   d0, -$28(a6)
  000AAA  2e2effd8             move.l   -$28(a6), d7
  000AAE  67000006             beq.w    loc_0AB6
  000AB2  4efa0e32             jmp      loc_18E6(pc)

loc_0AB6:
  000AB6  2f0c                 move.l   a4, -(a7)
  000AB8  486effd0             pea.l    -$30(a6)
  000ABC  201f                 move.l   (a7)+, d0
  000ABE  41fa0ea3             lea.l    $1963(pc), a0
  000AC2  2208                 move.l   a0, d1
  000AC4  7402                 moveq    #$2, d2
  000AC6  7601                 moveq    #$1, d3
  000AC8  7806                 moveq    #$6, d4
  000ACA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000ACE  285f                 movea.l  (a7)+, a4
  000AD0  2d40ffd8             move.l   d0, -$28(a6)
  000AD4  2e2effd8             move.l   -$28(a6), d7
  000AD8  67000006             beq.w    loc_0AE0
  000ADC  4efa0e08             jmp      loc_18E6(pc)

loc_0AE0:
  000AE0  286effd0             movea.l  -$30(a6), a4
  000AE4  2854                 movea.l  (a4), a4
  000AE6  397c0043000e         move.w   #$43, $e(a4)
  000AEC  297c000000060010     move.l   #$6, $10(a4)
  000AF4  41edf130             lea.l    -$ed0(a5), a0
  000AF8  302df12e             move.w   -$ed2(a5), d0
  000AFC  c1fc019a             muls.w   #$19a, d0
  000B00  d1c0                 adda.l   d0, a0
  000B02  317c0016016e         move.w   #$16, $16e(a0)
  000B08  297c000000160014     move.l   #$16, $14(a4)
  000B10  41edf130             lea.l    -$ed0(a5), a0
  000B14  302df12e             move.w   -$ed2(a5), d0
  000B18  c1fc019a             muls.w   #$19a, d0
  000B1C  d1c0                 adda.l   d0, a0
  000B1E  317c01000170         move.w   #$100, $170(a0)
  000B24  297c000001000018     move.l   #$100, $18(a4)
  000B2C  41edf130             lea.l    -$ed0(a5), a0
  000B30  302df12e             move.w   -$ed2(a5), d0
  000B34  c1fc019a             muls.w   #$19a, d0
  000B38  d1c0                 adda.l   d0, a0
  000B3A  42680172             clr.w    $172(a0)
  000B3E  42ac001c             clr.l    $1c(a4)
  000B42  41edf130             lea.l    -$ed0(a5), a0
  000B46  302df12e             move.w   -$ed2(a5), d0
  000B4A  c1fc019a             muls.w   #$19a, d0
  000B4E  d1c0                 adda.l   d0, a0
  000B50  42680174             clr.w    $174(a0)
  000B54  42ac0020             clr.l    $20(a4)
  000B58  41edf130             lea.l    -$ed0(a5), a0
  000B5C  302df12e             move.w   -$ed2(a5), d0
  000B60  c1fc019a             muls.w   #$19a, d0
  000B64  d1c0                 adda.l   d0, a0
  000B66  42680176             clr.w    $176(a0)
  000B6A  42ac0024             clr.l    $24(a4)
  000B6E  41edf130             lea.l    -$ed0(a5), a0
  000B72  302df12e             move.w   -$ed2(a5), d0
  000B76  c1fc019a             muls.w   #$19a, d0
  000B7A  d1c0                 adda.l   d0, a0
  000B7C  317c00020178         move.w   #$2, $178(a0)
  000B82  297c000000020028     move.l   #$2, $28(a4)
  000B8A  08ec00030004         bset.b   #$3, $4(a4)
  000B90  08ec00040004         bset.b   #$4, $4(a4)
  000B96  2f0c                 move.l   a4, -(a7)
  000B98  4280                 clr.l    d0
  000B9A  222effd0             move.l   -$30(a6), d1
  000B9E  4282                 clr.l    d2
  000BA0  4283                 clr.l    d3
  000BA2  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000BA6  285f                 movea.l  (a7)+, a4
  000BA8  2d40ffd8             move.l   d0, -$28(a6)
  000BAC  2e2effd8             move.l   -$28(a6), d7
  000BB0  67000006             beq.w    loc_0BB8
  000BB4  4efa0d30             jmp      loc_18E6(pc)

loc_0BB8:
  000BB8  defcfff8             adda.w   #$fff8, a7
  000BBC  2f0c                 move.l   a4, -(a7)
  000BBE  42a7                 clr.l    -(a7)
  000BC0  3f3c014d             move.w   #$14d, -(a7)
  000BC4  a9ba                 _GetString                               ; trap $A9BA
  000BC6  205f                 movea.l  (a7)+, a0
  000BC8  285f                 movea.l  (a7)+, a4
  000BCA  2d48ffa0             move.l   a0, -$60(a6)
  000BCE  206effa0             movea.l  -$60(a6), a0
  000BD2  2050                 movea.l  (a0), a0
  000BD4  1010                 move.b   (a0), d0
  000BD6  4880                 ext.w    d0
  000BD8  48c0                 ext.l    d0
  000BDA  2d40ffa4             move.l   d0, -$5c(a6)
  000BDE  2f0c                 move.l   a4, -(a7)
  000BE0  486effd0             pea.l    -$30(a6)
  000BE4  201f                 move.l   (a7)+, d0
  000BE6  41fa0d81             lea.l    $1969(pc), a0
  000BEA  2208                 move.l   a0, d1
  000BEC  7401                 moveq    #$1, d2
  000BEE  7601                 moveq    #$1, d3
  000BF0  282effa4             move.l   -$5c(a6), d4
  000BF4  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000BF8  285f                 movea.l  (a7)+, a4
  000BFA  2d40ffd8             move.l   d0, -$28(a6)
  000BFE  2e2effd8             move.l   -$28(a6), d7
  000C02  67000006             beq.w    loc_0C0A
  000C06  4efa0cde             jmp      loc_18E6(pc)

loc_0C0A:
  000C0A  286effd0             movea.l  -$30(a6), a4
  000C0E  2854                 movea.l  (a4), a4
  000C10  296effa40010         move.l   -$5c(a6), $10(a4)
  000C16  08ec00030004         bset.b   #$3, $4(a4)
  000C1C  08ec00050004         bset.b   #$5, $4(a4)
  000C22  08ec00040004         bset.b   #$4, $4(a4)
  000C28  2f0c                 move.l   a4, -(a7)
  000C2A  206effa0             movea.l  -$60(a6), a0
  000C2E  2050                 movea.l  (a0), a0
  000C30  5288                 addq.l   #$1, a0
  000C32  226eff9c             movea.l  -$64(a6), a1
  000C36  246eff9c             movea.l  -$64(a6), a2
  000C3A  102a000d             move.b   $d(a2), d0
  000C3E  e508                 lsl.b    #$2, d0
  000C40  024000ff             andi.w   #$ff, d0
  000C44  02800000ffff         andi.l   #$ffff, d0
  000C4A  d3c0                 adda.l   d0, a1
  000C4C  d3fc00000010         adda.l   #$10, a1
  000C52  202effa4             move.l   -$5c(a6), d0
  000C56  a02e                 _BlockMove                               ; trap $A02E
  000C58  285f                 movea.l  (a7)+, a4
  000C5A  2f0c                 move.l   a4, -(a7)
  000C5C  2f2effa0             move.l   -$60(a6), -(a7)
  000C60  a9a3                 _ReleaseResource                         ; trap $A9A3
  000C62  285f                 movea.l  (a7)+, a4
  000C64  2f0c                 move.l   a4, -(a7)
  000C66  4280                 clr.l    d0
  000C68  222effd0             move.l   -$30(a6), d1
  000C6C  4282                 clr.l    d2
  000C6E  4283                 clr.l    d3
  000C70  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000C74  285f                 movea.l  (a7)+, a4
  000C76  2d40ffd8             move.l   d0, -$28(a6)
  000C7A  2e2effd8             move.l   -$28(a6), d7
  000C7E  67000006             beq.w    loc_0C86
  000C82  4efa0c62             jmp      loc_18E6(pc)

loc_0C86:
  000C86  504f                 addq.w   #$8, a7
  000C88  2f0c                 move.l   a4, -(a7)
  000C8A  486effd0             pea.l    -$30(a6)
  000C8E  201f                 move.l   (a7)+, d0
  000C90  41fa0cdc             lea.l    $196e(pc), a0
  000C94  2208                 move.l   a0, d1
  000C96  7408                 moveq    #$8, d2
  000C98  7601                 moveq    #$1, d3
  000C9A  4284                 clr.l    d4
  000C9C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000CA0  285f                 movea.l  (a7)+, a4
  000CA2  2d40ffd8             move.l   d0, -$28(a6)
  000CA6  2e2effd8             move.l   -$28(a6), d7
  000CAA  67000006             beq.w    loc_0CB2
  000CAE  4efa0c36             jmp      loc_18E6(pc)

loc_0CB2:
  000CB2  286effd0             movea.l  -$30(a6), a4
  000CB6  2854                 movea.l  (a4), a4
  000CB8  397c003e000e         move.w   #$3e, $e(a4)
  000CBE  08ec00050004         bset.b   #$5, $4(a4)
  000CC4  08ec00030004         bset.b   #$3, $4(a4)
  000CCA  08ec00040004         bset.b   #$4, $4(a4)
  000CD0  08ec00010004         bset.b   #$1, $4(a4)
  000CD6  08ec00020004         bset.b   #$2, $4(a4)
  000CDC  08ec00000005         bset.b   #$0, $5(a4)
  000CE2  2f0c                 move.l   a4, -(a7)
  000CE4  4280                 clr.l    d0
  000CE6  222effd0             move.l   -$30(a6), d1
  000CEA  4282                 clr.l    d2
  000CEC  4283                 clr.l    d3
  000CEE  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000CF2  285f                 movea.l  (a7)+, a4
  000CF4  2d40ffd8             move.l   d0, -$28(a6)
  000CF8  2e2effd8             move.l   -$28(a6), d7
  000CFC  67000006             beq.w    loc_0D04
  000D00  4efa0be4             jmp      loc_18E6(pc)

loc_0D04:
  000D04  2f0c                 move.l   a4, -(a7)
  000D06  486effd0             pea.l    -$30(a6)
  000D0A  201f                 move.l   (a7)+, d0
  000D0C  41fa0c64             lea.l    $1972(pc), a0
  000D10  2208                 move.l   a0, d1
  000D12  7408                 moveq    #$8, d2
  000D14  7601                 moveq    #$1, d3
  000D16  4284                 clr.l    d4
  000D18  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000D1C  285f                 movea.l  (a7)+, a4
  000D1E  2d40ffd8             move.l   d0, -$28(a6)
  000D22  2e2effd8             move.l   -$28(a6), d7
  000D26  67000006             beq.w    loc_0D2E
  000D2A  4efa0bba             jmp      loc_18E6(pc)

loc_0D2E:
  000D2E  286effd0             movea.l  -$30(a6), a4
  000D32  2854                 movea.l  (a4), a4
  000D34  397c002f000e         move.w   #$2f, $e(a4)
  000D3A  08ec00060004         bset.b   #$6, $4(a4)
  000D40  08ec00050004         bset.b   #$5, $4(a4)
  000D46  08ec00030004         bset.b   #$3, $4(a4)
  000D4C  08ec00040004         bset.b   #$4, $4(a4)
  000D52  08ec00020004         bset.b   #$2, $4(a4)
  000D58  08ec00010004         bset.b   #$1, $4(a4)
  000D5E  08ec00000005         bset.b   #$0, $5(a4)
  000D64  2f0c                 move.l   a4, -(a7)
  000D66  4280                 clr.l    d0
  000D68  222effd0             move.l   -$30(a6), d1
  000D6C  4282                 clr.l    d2
  000D6E  4283                 clr.l    d3
  000D70  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000D74  285f                 movea.l  (a7)+, a4
  000D76  2d40ffd8             move.l   d0, -$28(a6)
  000D7A  2e2effd8             move.l   -$28(a6), d7
  000D7E  67000006             beq.w    loc_0D86
  000D82  4efa0b62             jmp      loc_18E6(pc)

loc_0D86:
  000D86  2f0c                 move.l   a4, -(a7)
  000D88  486effd0             pea.l    -$30(a6)
  000D8C  201f                 move.l   (a7)+, d0
  000D8E  41fa0be6             lea.l    $1976(pc), a0
  000D92  2208                 move.l   a0, d1
  000D94  7408                 moveq    #$8, d2
  000D96  7601                 moveq    #$1, d3
  000D98  4284                 clr.l    d4
  000D9A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000D9E  285f                 movea.l  (a7)+, a4
  000DA0  2d40ffd8             move.l   d0, -$28(a6)
  000DA4  2e2effd8             move.l   -$28(a6), d7
  000DA8  67000006             beq.w    loc_0DB0
  000DAC  4efa0b38             jmp      loc_18E6(pc)

loc_0DB0:
  000DB0  286effd0             movea.l  -$30(a6), a4
  000DB4  2854                 movea.l  (a4), a4
  000DB6  397c0035000e         move.w   #$35, $e(a4)
  000DBC  08ec00050004         bset.b   #$5, $4(a4)
  000DC2  08ec00030004         bset.b   #$3, $4(a4)
  000DC8  08ec00040004         bset.b   #$4, $4(a4)
  000DCE  08ec00010004         bset.b   #$1, $4(a4)
  000DD4  08ec00020004         bset.b   #$2, $4(a4)
  000DDA  08ec00000005         bset.b   #$0, $5(a4)
  000DE0  2f0c                 move.l   a4, -(a7)
  000DE2  4280                 clr.l    d0
  000DE4  222effd0             move.l   -$30(a6), d1
  000DE8  4282                 clr.l    d2
  000DEA  4283                 clr.l    d3
  000DEC  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000DF0  285f                 movea.l  (a7)+, a4
  000DF2  2d40ffd8             move.l   d0, -$28(a6)
  000DF6  2e2effd8             move.l   -$28(a6), d7
  000DFA  67000006             beq.w    loc_0E02
  000DFE  4efa0ae6             jmp      loc_18E6(pc)

loc_0E02:
  000E02  2f0c                 move.l   a4, -(a7)
  000E04  486effd0             pea.l    -$30(a6)
  000E08  201f                 move.l   (a7)+, d0
  000E0A  41fa0b6f             lea.l    $197b(pc), a0
  000E0E  2208                 move.l   a0, d1
  000E10  7401                 moveq    #$1, d2
  000E12  7601                 moveq    #$1, d3
  000E14  4284                 clr.l    d4
  000E16  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000E1A  285f                 movea.l  (a7)+, a4
  000E1C  2d40ffd8             move.l   d0, -$28(a6)
  000E20  2e2effd8             move.l   -$28(a6), d7
  000E24  67000006             beq.w    loc_0E2C
  000E28  4efa0abc             jmp      loc_18E6(pc)

loc_0E2C:
  000E2C  286effd0             movea.l  -$30(a6), a4
  000E30  2854                 movea.l  (a4), a4
  000E32  42ac0010             clr.l    $10(a4)
  000E36  397c0019000e         move.w   #$19, $e(a4)
  000E3C  08ec00030004         bset.b   #$3, $4(a4)
  000E42  08ec00040004         bset.b   #$4, $4(a4)
  000E48  2f0c                 move.l   a4, -(a7)
  000E4A  4280                 clr.l    d0
  000E4C  222effd0             move.l   -$30(a6), d1
  000E50  4282                 clr.l    d2
  000E52  4283                 clr.l    d3
  000E54  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000E58  285f                 movea.l  (a7)+, a4
  000E5A  2d40ffd8             move.l   d0, -$28(a6)
  000E5E  2e2effd8             move.l   -$28(a6), d7
  000E62  67000006             beq.w    loc_0E6A
  000E66  4efa0a7e             jmp      loc_18E6(pc)

loc_0E6A:
  000E6A  2f0c                 move.l   a4, -(a7)
  000E6C  486effd0             pea.l    -$30(a6)
  000E70  201f                 move.l   (a7)+, d0
  000E72  41fa0b0b             lea.l    $197f(pc), a0
  000E76  2208                 move.l   a0, d1
  000E78  7408                 moveq    #$8, d2
  000E7A  7601                 moveq    #$1, d3
  000E7C  4284                 clr.l    d4
  000E7E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000E82  285f                 movea.l  (a7)+, a4
  000E84  2d40ffd8             move.l   d0, -$28(a6)
  000E88  2e2effd8             move.l   -$28(a6), d7
  000E8C  67000006             beq.w    loc_0E94
  000E90  4efa0a54             jmp      loc_18E6(pc)

loc_0E94:
  000E94  286effd0             movea.l  -$30(a6), a4
  000E98  2854                 movea.l  (a4), a4
  000E9A  397c003b000e         move.w   #$3b, $e(a4)
  000EA0  08ec00050004         bset.b   #$5, $4(a4)
  000EA6  08ec00030004         bset.b   #$3, $4(a4)
  000EAC  08ec00040004         bset.b   #$4, $4(a4)
  000EB2  08ec00010004         bset.b   #$1, $4(a4)
  000EB8  08ec00020004         bset.b   #$2, $4(a4)
  000EBE  08ec00000005         bset.b   #$0, $5(a4)
  000EC4  2f0c                 move.l   a4, -(a7)
  000EC6  4280                 clr.l    d0
  000EC8  222effd0             move.l   -$30(a6), d1
  000ECC  4282                 clr.l    d2
  000ECE  4283                 clr.l    d3
  000ED0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000ED4  285f                 movea.l  (a7)+, a4
  000ED6  2d40ffd8             move.l   d0, -$28(a6)
  000EDA  2e2effd8             move.l   -$28(a6), d7
  000EDE  67000006             beq.w    loc_0EE6
  000EE2  4efa0a02             jmp      loc_18E6(pc)

loc_0EE6:
  000EE6  2f0c                 move.l   a4, -(a7)
  000EE8  486effd0             pea.l    -$30(a6)
  000EEC  201f                 move.l   (a7)+, d0
  000EEE  41fa0a95             lea.l    $1985(pc), a0
  000EF2  2208                 move.l   a0, d1
  000EF4  7408                 moveq    #$8, d2
  000EF6  7601                 moveq    #$1, d3
  000EF8  4284                 clr.l    d4
  000EFA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000EFE  285f                 movea.l  (a7)+, a4
  000F00  2d40ffd8             move.l   d0, -$28(a6)
  000F04  2e2effd8             move.l   -$28(a6), d7
  000F08  67000006             beq.w    loc_0F10
  000F0C  4efa09d8             jmp      loc_18E6(pc)

loc_0F10:
  000F10  286effd0             movea.l  -$30(a6), a4
  000F14  2854                 movea.l  (a4), a4
  000F16  397c0023000e         move.w   #$23, $e(a4)
  000F1C  08ec00050004         bset.b   #$5, $4(a4)
  000F22  08ec00030004         bset.b   #$3, $4(a4)
  000F28  08ec00040004         bset.b   #$4, $4(a4)
  000F2E  08ec00010004         bset.b   #$1, $4(a4)
  000F34  08ec00020004         bset.b   #$2, $4(a4)
  000F3A  08ec00000005         bset.b   #$0, $5(a4)
  000F40  2f0c                 move.l   a4, -(a7)
  000F42  4280                 clr.l    d0
  000F44  222effd0             move.l   -$30(a6), d1
  000F48  4282                 clr.l    d2
  000F4A  4283                 clr.l    d3
  000F4C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000F50  285f                 movea.l  (a7)+, a4
  000F52  2d40ffd8             move.l   d0, -$28(a6)
  000F56  2e2effd8             move.l   -$28(a6), d7
  000F5A  67000006             beq.w    loc_0F62
  000F5E  4efa0986             jmp      loc_18E6(pc)

loc_0F62:
  000F62  2f0c                 move.l   a4, -(a7)
  000F64  486effd0             pea.l    -$30(a6)
  000F68  201f                 move.l   (a7)+, d0
  000F6A  41fa0a1f             lea.l    $198b(pc), a0
  000F6E  2208                 move.l   a0, d1
  000F70  7402                 moveq    #$2, d2
  000F72  7601                 moveq    #$1, d3
  000F74  4284                 clr.l    d4
  000F76  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000F7A  285f                 movea.l  (a7)+, a4
  000F7C  2d40ffd8             move.l   d0, -$28(a6)
  000F80  2e2effd8             move.l   -$28(a6), d7
  000F84  67000006             beq.w    loc_0F8C
  000F88  4efa095c             jmp      loc_18E6(pc)

loc_0F8C:
  000F8C  286effd0             movea.l  -$30(a6), a4
  000F90  2854                 movea.l  (a4), a4
  000F92  42ac0010             clr.l    $10(a4)
  000F96  397c0021000e         move.w   #$21, $e(a4)
  000F9C  08ec00030004         bset.b   #$3, $4(a4)
  000FA2  08ec00050004         bset.b   #$5, $4(a4)
  000FA8  08ec00040004         bset.b   #$4, $4(a4)
  000FAE  2f0c                 move.l   a4, -(a7)
  000FB0  4280                 clr.l    d0
  000FB2  222effd0             move.l   -$30(a6), d1
  000FB6  4282                 clr.l    d2
  000FB8  4283                 clr.l    d3
  000FBA  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  000FBE  285f                 movea.l  (a7)+, a4
  000FC0  2d40ffd8             move.l   d0, -$28(a6)
  000FC4  2e2effd8             move.l   -$28(a6), d7
  000FC8  67000006             beq.w    loc_0FD0
  000FCC  4efa0918             jmp      loc_18E6(pc)

loc_0FD0:
  000FD0  2f0c                 move.l   a4, -(a7)
  000FD2  486effd0             pea.l    -$30(a6)
  000FD6  201f                 move.l   (a7)+, d0
  000FD8  41fa09b5             lea.l    $198f(pc), a0
  000FDC  2208                 move.l   a0, d1
  000FDE  7402                 moveq    #$2, d2
  000FE0  4283                 clr.l    d3
  000FE2  7801                 moveq    #$1, d4
  000FE4  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  000FE8  285f                 movea.l  (a7)+, a4
  000FEA  2d40ffd8             move.l   d0, -$28(a6)
  000FEE  2e2effd8             move.l   -$28(a6), d7
  000FF2  67000006             beq.w    loc_0FFA
  000FF6  4efa08ee             jmp      loc_18E6(pc)

loc_0FFA:
  000FFA  286effd0             movea.l  -$30(a6), a4
  000FFE  2854                 movea.l  (a4), a4
  001000  397c0001000e         move.w   #$1, $e(a4)
  001006  41edf130             lea.l    -$ed0(a5), a0
  00100A  302df12e             move.w   -$ed2(a5), d0
  00100E  c1fc019a             muls.w   #$19a, d0
  001012  d1c0                 adda.l   d0, a0
  001014  217c00000001013e     move.l   #$1, $13e(a0)
  00101C  297c000000010010     move.l   #$1, $10(a4)
  001024  08ec00030004         bset.b   #$3, $4(a4)
  00102A  08ec00040004         bset.b   #$4, $4(a4)
  001030  2f0c                 move.l   a4, -(a7)
  001032  4280                 clr.l    d0
  001034  222effd0             move.l   -$30(a6), d1
  001038  4282                 clr.l    d2
  00103A  4283                 clr.l    d3
  00103C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001040  285f                 movea.l  (a7)+, a4
  001042  2d40ffd8             move.l   d0, -$28(a6)
  001046  2e2effd8             move.l   -$28(a6), d7
  00104A  67000006             beq.w    loc_1052
  00104E  4efa0896             jmp      loc_18E6(pc)

loc_1052:
  001052  2f0c                 move.l   a4, -(a7)
  001054  486effd0             pea.l    -$30(a6)
  001058  201f                 move.l   (a7)+, d0
  00105A  41fa0937             lea.l    $1993(pc), a0
  00105E  2208                 move.l   a0, d1
  001060  7408                 moveq    #$8, d2
  001062  7601                 moveq    #$1, d3
  001064  4284                 clr.l    d4
  001066  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00106A  285f                 movea.l  (a7)+, a4
  00106C  2d40ffd8             move.l   d0, -$28(a6)
  001070  2e2effd8             move.l   -$28(a6), d7
  001074  67000006             beq.w    loc_107C
  001078  4efa086c             jmp      loc_18E6(pc)

loc_107C:
  00107C  286effd0             movea.l  -$30(a6), a4
  001080  2854                 movea.l  (a4), a4
  001082  397c003c000e         move.w   #$3c, $e(a4)
  001088  08ec00050004         bset.b   #$5, $4(a4)
  00108E  08ec00030004         bset.b   #$3, $4(a4)
  001094  08ec00040004         bset.b   #$4, $4(a4)
  00109A  08ec00010004         bset.b   #$1, $4(a4)
  0010A0  08ec00020004         bset.b   #$2, $4(a4)
  0010A6  08ec00000005         bset.b   #$0, $5(a4)
  0010AC  2f0c                 move.l   a4, -(a7)
  0010AE  4280                 clr.l    d0
  0010B0  222effd0             move.l   -$30(a6), d1
  0010B4  4282                 clr.l    d2
  0010B6  4283                 clr.l    d3
  0010B8  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0010BC  285f                 movea.l  (a7)+, a4
  0010BE  2d40ffd8             move.l   d0, -$28(a6)
  0010C2  2e2effd8             move.l   -$28(a6), d7
  0010C6  67000006             beq.w    loc_10CE
  0010CA  4efa081a             jmp      loc_18E6(pc)

loc_10CE:
  0010CE  2f0c                 move.l   a4, -(a7)
  0010D0  486effd0             pea.l    -$30(a6)
  0010D4  201f                 move.l   (a7)+, d0
  0010D6  41fa08c1             lea.l    $1999(pc), a0
  0010DA  2208                 move.l   a0, d1
  0010DC  7408                 moveq    #$8, d2
  0010DE  7601                 moveq    #$1, d3
  0010E0  4284                 clr.l    d4
  0010E2  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0010E6  285f                 movea.l  (a7)+, a4
  0010E8  2d40ffd8             move.l   d0, -$28(a6)
  0010EC  2e2effd8             move.l   -$28(a6), d7
  0010F0  67000006             beq.w    loc_10F8
  0010F4  4efa07f0             jmp      loc_18E6(pc)

loc_10F8:
  0010F8  286effd0             movea.l  -$30(a6), a4
  0010FC  2854                 movea.l  (a4), a4
  0010FE  397c0020000e         move.w   #$20, $e(a4)
  001104  08ec00050004         bset.b   #$5, $4(a4)
  00110A  08ec00030004         bset.b   #$3, $4(a4)
  001110  08ec00040004         bset.b   #$4, $4(a4)
  001116  08ec00010004         bset.b   #$1, $4(a4)
  00111C  08ec00020004         bset.b   #$2, $4(a4)
  001122  08ec00000005         bset.b   #$0, $5(a4)
  001128  2f0c                 move.l   a4, -(a7)
  00112A  4280                 clr.l    d0
  00112C  222effd0             move.l   -$30(a6), d1
  001130  4282                 clr.l    d2
  001132  4283                 clr.l    d3
  001134  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001138  285f                 movea.l  (a7)+, a4
  00113A  2d40ffd8             move.l   d0, -$28(a6)
  00113E  2e2effd8             move.l   -$28(a6), d7
  001142  67000006             beq.w    loc_114A
  001146  4efa079e             jmp      loc_18E6(pc)

loc_114A:
  00114A  2f0c                 move.l   a4, -(a7)
  00114C  486effd0             pea.l    -$30(a6)
  001150  201f                 move.l   (a7)+, d0
  001152  41fa0849             lea.l    $199d(pc), a0
  001156  2208                 move.l   a0, d1
  001158  7408                 moveq    #$8, d2
  00115A  7601                 moveq    #$1, d3
  00115C  4284                 clr.l    d4
  00115E  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001162  285f                 movea.l  (a7)+, a4
  001164  2d40ffd8             move.l   d0, -$28(a6)
  001168  2e2effd8             move.l   -$28(a6), d7
  00116C  67000006             beq.w    loc_1174
  001170  4efa0774             jmp      loc_18E6(pc)

loc_1174:
  001174  286effd0             movea.l  -$30(a6), a4
  001178  2854                 movea.l  (a4), a4
  00117A  397c003d000e         move.w   #$3d, $e(a4)
  001180  08ec00050004         bset.b   #$5, $4(a4)
  001186  08ec00030004         bset.b   #$3, $4(a4)
  00118C  08ec00040004         bset.b   #$4, $4(a4)
  001192  08ec00010004         bset.b   #$1, $4(a4)
  001198  08ec00020004         bset.b   #$2, $4(a4)
  00119E  08ec00000005         bset.b   #$0, $5(a4)
  0011A4  2f0c                 move.l   a4, -(a7)
  0011A6  4280                 clr.l    d0
  0011A8  222effd0             move.l   -$30(a6), d1
  0011AC  4282                 clr.l    d2
  0011AE  4283                 clr.l    d3
  0011B0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0011B4  285f                 movea.l  (a7)+, a4
  0011B6  2d40ffd8             move.l   d0, -$28(a6)
  0011BA  2e2effd8             move.l   -$28(a6), d7
  0011BE  67000006             beq.w    loc_11C6
  0011C2  4efa0722             jmp      loc_18E6(pc)

loc_11C6:
  0011C6  2f0c                 move.l   a4, -(a7)
  0011C8  486effd0             pea.l    -$30(a6)
  0011CC  201f                 move.l   (a7)+, d0
  0011CE  41fa07d1             lea.l    $19a1(pc), a0
  0011D2  2208                 move.l   a0, d1
  0011D4  7402                 moveq    #$2, d2
  0011D6  4283                 clr.l    d3
  0011D8  7801                 moveq    #$1, d4
  0011DA  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0011DE  285f                 movea.l  (a7)+, a4
  0011E0  2d40ffd8             move.l   d0, -$28(a6)
  0011E4  2e2effd8             move.l   -$28(a6), d7
  0011E8  67000006             beq.w    loc_11F0
  0011EC  4efa06f8             jmp      loc_18E6(pc)

loc_11F0:
  0011F0  286effd0             movea.l  -$30(a6), a4
  0011F4  2854                 movea.l  (a4), a4
  0011F6  42ac0010             clr.l    $10(a4)
  0011FA  397c001b000e         move.w   #$1b, $e(a4)
  001200  08ec00030004         bset.b   #$3, $4(a4)
  001206  08ec00050004         bset.b   #$5, $4(a4)
  00120C  08ec00040004         bset.b   #$4, $4(a4)
  001212  2f0c                 move.l   a4, -(a7)
  001214  4280                 clr.l    d0
  001216  222effd0             move.l   -$30(a6), d1
  00121A  4282                 clr.l    d2
  00121C  4283                 clr.l    d3
  00121E  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001222  285f                 movea.l  (a7)+, a4
  001224  2d40ffd8             move.l   d0, -$28(a6)
  001228  2e2effd8             move.l   -$28(a6), d7
  00122C  67000006             beq.w    loc_1234
  001230  4efa06b4             jmp      loc_18E6(pc)

loc_1234:
  001234  2f0c                 move.l   a4, -(a7)
  001236  486effd0             pea.l    -$30(a6)
  00123A  201f                 move.l   (a7)+, d0
  00123C  41fa0767             lea.l    $19a5(pc), a0
  001240  2208                 move.l   a0, d1
  001242  7401                 moveq    #$1, d2
  001244  7601                 moveq    #$1, d3
  001246  4284                 clr.l    d4
  001248  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00124C  285f                 movea.l  (a7)+, a4
  00124E  2d40ffd8             move.l   d0, -$28(a6)
  001252  2e2effd8             move.l   -$28(a6), d7
  001256  67000006             beq.w    loc_125E
  00125A  4efa068a             jmp      loc_18E6(pc)

loc_125E:
  00125E  286effd0             movea.l  -$30(a6), a4
  001262  2854                 movea.l  (a4), a4
  001264  42ac0010             clr.l    $10(a4)
  001268  397c0017000e         move.w   #$17, $e(a4)
  00126E  08ec00030004         bset.b   #$3, $4(a4)
  001274  08ec00040004         bset.b   #$4, $4(a4)
  00127A  2f0c                 move.l   a4, -(a7)
  00127C  4280                 clr.l    d0
  00127E  222effd0             move.l   -$30(a6), d1
  001282  4282                 clr.l    d2
  001284  4283                 clr.l    d3
  001286  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00128A  285f                 movea.l  (a7)+, a4
  00128C  2d40ffd8             move.l   d0, -$28(a6)
  001290  2e2effd8             move.l   -$28(a6), d7
  001294  67000006             beq.w    loc_129C
  001298  4efa064c             jmp      loc_18E6(pc)

loc_129C:
  00129C  2f0c                 move.l   a4, -(a7)
  00129E  486effd0             pea.l    -$30(a6)
  0012A2  201f                 move.l   (a7)+, d0
  0012A4  41fa0704             lea.l    $19aa(pc), a0
  0012A8  2208                 move.l   a0, d1
  0012AA  7408                 moveq    #$8, d2
  0012AC  7601                 moveq    #$1, d3
  0012AE  4284                 clr.l    d4
  0012B0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0012B4  285f                 movea.l  (a7)+, a4
  0012B6  2d40ffd8             move.l   d0, -$28(a6)
  0012BA  2e2effd8             move.l   -$28(a6), d7
  0012BE  67000006             beq.w    loc_12C6
  0012C2  4efa0622             jmp      loc_18E6(pc)

loc_12C6:
  0012C6  286effd0             movea.l  -$30(a6), a4
  0012CA  2854                 movea.l  (a4), a4
  0012CC  397c0033000e         move.w   #$33, $e(a4)
  0012D2  08ec00060004         bset.b   #$6, $4(a4)
  0012D8  08ec00050004         bset.b   #$5, $4(a4)
  0012DE  08ec00040004         bset.b   #$4, $4(a4)
  0012E4  08ec00030004         bset.b   #$3, $4(a4)
  0012EA  08ec00020004         bset.b   #$2, $4(a4)
  0012F0  08ec00000004         bset.b   #$0, $4(a4)
  0012F6  08ec00010004         bset.b   #$1, $4(a4)
  0012FC  08ec00000005         bset.b   #$0, $5(a4)
  001302  2f0c                 move.l   a4, -(a7)
  001304  4280                 clr.l    d0
  001306  222effd0             move.l   -$30(a6), d1
  00130A  4282                 clr.l    d2
  00130C  4283                 clr.l    d3
  00130E  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001312  285f                 movea.l  (a7)+, a4
  001314  2d40ffd8             move.l   d0, -$28(a6)
  001318  2e2effd8             move.l   -$28(a6), d7
  00131C  67000006             beq.w    loc_1324
  001320  4efa05c4             jmp      loc_18E6(pc)

loc_1324:
  001324  2f0c                 move.l   a4, -(a7)
  001326  486effd0             pea.l    -$30(a6)
  00132A  201f                 move.l   (a7)+, d0
  00132C  41fa0682             lea.l    $19b0(pc), a0
  001330  2208                 move.l   a0, d1
  001332  7408                 moveq    #$8, d2
  001334  7601                 moveq    #$1, d3
  001336  4284                 clr.l    d4
  001338  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00133C  285f                 movea.l  (a7)+, a4
  00133E  2d40ffd8             move.l   d0, -$28(a6)
  001342  2e2effd8             move.l   -$28(a6), d7
  001346  67000006             beq.w    loc_134E
  00134A  4efa059a             jmp      loc_18E6(pc)

loc_134E:
  00134E  286effd0             movea.l  -$30(a6), a4
  001352  2854                 movea.l  (a4), a4
  001354  397c0034000e         move.w   #$34, $e(a4)
  00135A  08ec00050004         bset.b   #$5, $4(a4)
  001360  08ec00030004         bset.b   #$3, $4(a4)
  001366  08ec00040004         bset.b   #$4, $4(a4)
  00136C  08ec00010004         bset.b   #$1, $4(a4)
  001372  08ec00000005         bset.b   #$0, $5(a4)
  001378  2f0c                 move.l   a4, -(a7)
  00137A  4280                 clr.l    d0
  00137C  222effd0             move.l   -$30(a6), d1
  001380  4282                 clr.l    d2
  001382  4283                 clr.l    d3
  001384  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001388  285f                 movea.l  (a7)+, a4
  00138A  2d40ffd8             move.l   d0, -$28(a6)
  00138E  2e2effd8             move.l   -$28(a6), d7
  001392  67000006             beq.w    loc_139A
  001396  4efa054e             jmp      loc_18E6(pc)

loc_139A:
  00139A  2f0c                 move.l   a4, -(a7)
  00139C  486effd0             pea.l    -$30(a6)
  0013A0  201f                 move.l   (a7)+, d0
  0013A2  41fa0612             lea.l    $19b6(pc), a0
  0013A6  2208                 move.l   a0, d1
  0013A8  7401                 moveq    #$1, d2
  0013AA  7601                 moveq    #$1, d3
  0013AC  4284                 clr.l    d4
  0013AE  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0013B2  285f                 movea.l  (a7)+, a4
  0013B4  2d40ffd8             move.l   d0, -$28(a6)
  0013B8  2e2effd8             move.l   -$28(a6), d7
  0013BC  67000006             beq.w    loc_13C4
  0013C0  4efa0524             jmp      loc_18E6(pc)

loc_13C4:
  0013C4  286effd0             movea.l  -$30(a6), a4
  0013C8  2854                 movea.l  (a4), a4
  0013CA  42ac0010             clr.l    $10(a4)
  0013CE  397c0007000e         move.w   #$7, $e(a4)
  0013D4  08ec00030004         bset.b   #$3, $4(a4)
  0013DA  08ec00050004         bset.b   #$5, $4(a4)
  0013E0  08ec00040004         bset.b   #$4, $4(a4)
  0013E6  2f0c                 move.l   a4, -(a7)
  0013E8  4280                 clr.l    d0
  0013EA  222effd0             move.l   -$30(a6), d1
  0013EE  4282                 clr.l    d2
  0013F0  4283                 clr.l    d3
  0013F2  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0013F6  285f                 movea.l  (a7)+, a4
  0013F8  2d40ffd8             move.l   d0, -$28(a6)
  0013FC  2e2effd8             move.l   -$28(a6), d7
  001400  67000006             beq.w    loc_1408
  001404  4efa04e0             jmp      loc_18E6(pc)

loc_1408:
  001408  2f0c                 move.l   a4, -(a7)
  00140A  486effd0             pea.l    -$30(a6)
  00140E  201f                 move.l   (a7)+, d0
  001410  41fa05a8             lea.l    $19ba(pc), a0
  001414  2208                 move.l   a0, d1
  001416  7408                 moveq    #$8, d2
  001418  7601                 moveq    #$1, d3
  00141A  4284                 clr.l    d4
  00141C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001420  285f                 movea.l  (a7)+, a4
  001422  2d40ffd8             move.l   d0, -$28(a6)
  001426  2e2effd8             move.l   -$28(a6), d7
  00142A  67000006             beq.w    loc_1432
  00142E  4efa04b6             jmp      loc_18E6(pc)

loc_1432:
  001432  286effd0             movea.l  -$30(a6), a4
  001436  2854                 movea.l  (a4), a4
  001438  397c0037000e         move.w   #$37, $e(a4)
  00143E  08ec00050004         bset.b   #$5, $4(a4)
  001444  08ec00030004         bset.b   #$3, $4(a4)
  00144A  08ec00040004         bset.b   #$4, $4(a4)
  001450  08ec00010004         bset.b   #$1, $4(a4)
  001456  08ec00020004         bset.b   #$2, $4(a4)
  00145C  08ec00000005         bset.b   #$0, $5(a4)
  001462  2f0c                 move.l   a4, -(a7)
  001464  4280                 clr.l    d0
  001466  222effd0             move.l   -$30(a6), d1
  00146A  4282                 clr.l    d2
  00146C  4283                 clr.l    d3
  00146E  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001472  285f                 movea.l  (a7)+, a4
  001474  2d40ffd8             move.l   d0, -$28(a6)
  001478  2e2effd8             move.l   -$28(a6), d7
  00147C  67000006             beq.w    loc_1484
  001480  4efa0464             jmp      loc_18E6(pc)

loc_1484:
  001484  2f0c                 move.l   a4, -(a7)
  001486  486effd0             pea.l    -$30(a6)
  00148A  201f                 move.l   (a7)+, d0
  00148C  41fa0530             lea.l    $19be(pc), a0
  001490  2208                 move.l   a0, d1
  001492  7408                 moveq    #$8, d2
  001494  7601                 moveq    #$1, d3
  001496  4284                 clr.l    d4
  001498  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00149C  285f                 movea.l  (a7)+, a4
  00149E  2d40ffd8             move.l   d0, -$28(a6)
  0014A2  2e2effd8             move.l   -$28(a6), d7
  0014A6  67000006             beq.w    loc_14AE
  0014AA  4efa043a             jmp      loc_18E6(pc)

loc_14AE:
  0014AE  286effd0             movea.l  -$30(a6), a4
  0014B2  2854                 movea.l  (a4), a4
  0014B4  397c0030000e         move.w   #$30, $e(a4)
  0014BA  08ec00060004         bset.b   #$6, $4(a4)
  0014C0  08ec00050004         bset.b   #$5, $4(a4)
  0014C6  08ec00030004         bset.b   #$3, $4(a4)
  0014CC  08ec00020004         bset.b   #$2, $4(a4)
  0014D2  08ec00010004         bset.b   #$1, $4(a4)
  0014D8  08ec00040004         bset.b   #$4, $4(a4)
  0014DE  08ec00000005         bset.b   #$0, $5(a4)
  0014E4  2f0c                 move.l   a4, -(a7)
  0014E6  4280                 clr.l    d0
  0014E8  222effd0             move.l   -$30(a6), d1
  0014EC  4282                 clr.l    d2
  0014EE  4283                 clr.l    d3
  0014F0  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0014F4  285f                 movea.l  (a7)+, a4
  0014F6  2d40ffd8             move.l   d0, -$28(a6)
  0014FA  2e2effd8             move.l   -$28(a6), d7
  0014FE  67000006             beq.w    loc_1506
  001502  4efa03e2             jmp      loc_18E6(pc)

loc_1506:
  001506  2f0c                 move.l   a4, -(a7)
  001508  486effd0             pea.l    -$30(a6)
  00150C  201f                 move.l   (a7)+, d0
  00150E  41fa04b3             lea.l    $19c3(pc), a0
  001512  2208                 move.l   a0, d1
  001514  7403                 moveq    #$3, d2
  001516  4283                 clr.l    d3
  001518  7801                 moveq    #$1, d4
  00151A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00151E  285f                 movea.l  (a7)+, a4
  001520  2d40ffd8             move.l   d0, -$28(a6)
  001524  2e2effd8             move.l   -$28(a6), d7
  001528  67000006             beq.w    loc_1530
  00152C  4efa03b8             jmp      loc_18E6(pc)

loc_1530:
  001530  286effd0             movea.l  -$30(a6), a4
  001534  2854                 movea.l  (a4), a4
  001536  397c0005000e         move.w   #$5, $e(a4)
  00153C  41edf130             lea.l    -$ed0(a5), a0
  001540  302df12e             move.w   -$ed2(a5), d0
  001544  c1fc019a             muls.w   #$19a, d0
  001548  d1c0                 adda.l   d0, a0
  00154A  217a04a20142         move.l   $19ee(pc), $142(a0)
  001550  217a04a00146         move.l   $19f2(pc), $146(a0)
  001556  317a049e014a         move.w   $19f6(pc), $14a(a0)
  00155C  296801420010         move.l   $142(a0), $10(a4)
  001562  296801460014         move.l   $146(a0), $14(a4)
  001568  3968014a0018         move.w   $14a(a0), $18(a4)
  00156E  08ec00030004         bset.b   #$3, $4(a4)
  001574  08ec00040004         bset.b   #$4, $4(a4)
  00157A  2f0c                 move.l   a4, -(a7)
  00157C  4280                 clr.l    d0
  00157E  222effd0             move.l   -$30(a6), d1
  001582  4282                 clr.l    d2
  001584  4283                 clr.l    d3
  001586  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00158A  285f                 movea.l  (a7)+, a4
  00158C  2d40ffd8             move.l   d0, -$28(a6)
  001590  2e2effd8             move.l   -$28(a6), d7
  001594  67000006             beq.w    loc_159C
  001598  4efa034c             jmp      loc_18E6(pc)

loc_159C:
  00159C  2f0c                 move.l   a4, -(a7)
  00159E  486effd0             pea.l    -$30(a6)
  0015A2  201f                 move.l   (a7)+, d0
  0015A4  41fa0421             lea.l    $19c7(pc), a0
  0015A8  2208                 move.l   a0, d1
  0015AA  7408                 moveq    #$8, d2
  0015AC  7601                 moveq    #$1, d3
  0015AE  4284                 clr.l    d4
  0015B0  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  0015B4  285f                 movea.l  (a7)+, a4
  0015B6  2d40ffd8             move.l   d0, -$28(a6)
  0015BA  2e2effd8             move.l   -$28(a6), d7
  0015BE  67000006             beq.w    loc_15C6
  0015C2  4efa0322             jmp      loc_18E6(pc)

loc_15C6:
  0015C6  286effd0             movea.l  -$30(a6), a4
  0015CA  2854                 movea.l  (a4), a4
  0015CC  397c001f000e         move.w   #$1f, $e(a4)
  0015D2  08ec00050004         bset.b   #$5, $4(a4)
  0015D8  08ec00030004         bset.b   #$3, $4(a4)
  0015DE  08ec00040004         bset.b   #$4, $4(a4)
  0015E4  08ec00010004         bset.b   #$1, $4(a4)
  0015EA  08ec00020004         bset.b   #$2, $4(a4)
  0015F0  08ec00000005         bset.b   #$0, $5(a4)
  0015F6  2f0c                 move.l   a4, -(a7)
  0015F8  4280                 clr.l    d0
  0015FA  222effd0             move.l   -$30(a6), d1
  0015FE  4282                 clr.l    d2
  001600  4283                 clr.l    d3
  001602  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001606  285f                 movea.l  (a7)+, a4
  001608  2d40ffd8             move.l   d0, -$28(a6)
  00160C  2e2effd8             move.l   -$28(a6), d7
  001610  67000006             beq.w    loc_1618
  001614  4efa02d0             jmp      loc_18E6(pc)

loc_1618:
  001618  2f0c                 move.l   a4, -(a7)
  00161A  486effd0             pea.l    -$30(a6)
  00161E  201f                 move.l   (a7)+, d0
  001620  41fa03a9             lea.l    $19cb(pc), a0
  001624  2208                 move.l   a0, d1
  001626  7401                 moveq    #$1, d2
  001628  7601                 moveq    #$1, d3
  00162A  4284                 clr.l    d4
  00162C  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001630  285f                 movea.l  (a7)+, a4
  001632  2d40ffd8             move.l   d0, -$28(a6)
  001636  2e2effd8             move.l   -$28(a6), d7
  00163A  67000006             beq.w    loc_1642
  00163E  4efa02a6             jmp      loc_18E6(pc)

loc_1642:
  001642  286effd0             movea.l  -$30(a6), a4
  001646  2854                 movea.l  (a4), a4
  001648  42ac0010             clr.l    $10(a4)
  00164C  397c0029000e         move.w   #$29, $e(a4)
  001652  08ec00030004         bset.b   #$3, $4(a4)
  001658  08ec00040004         bset.b   #$4, $4(a4)
  00165E  2f0c                 move.l   a4, -(a7)
  001660  4280                 clr.l    d0
  001662  222effd0             move.l   -$30(a6), d1
  001666  4282                 clr.l    d2
  001668  4283                 clr.l    d3
  00166A  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00166E  285f                 movea.l  (a7)+, a4
  001670  2d40ffd8             move.l   d0, -$28(a6)
  001674  2e2effd8             move.l   -$28(a6), d7
  001678  67000006             beq.w    loc_1680
  00167C  4efa0268             jmp      loc_18E6(pc)

loc_1680:
  001680  2f0c                 move.l   a4, -(a7)
  001682  486effd0             pea.l    -$30(a6)
  001686  201f                 move.l   (a7)+, d0
  001688  41fa034c             lea.l    $19d6(pc), a0
  00168C  2208                 move.l   a0, d1
  00168E  7401                 moveq    #$1, d2
  001690  7601                 moveq    #$1, d3
  001692  283c00000100         move.l   #$100, d4
  001698  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00169C  285f                 movea.l  (a7)+, a4
  00169E  2d40ffd8             move.l   d0, -$28(a6)
  0016A2  2e2effd8             move.l   -$28(a6), d7
  0016A6  67000006             beq.w    loc_16AE
  0016AA  4efa023a             jmp      loc_18E6(pc)

loc_16AE:
  0016AE  286effd0             movea.l  -$30(a6), a4
  0016B2  2854                 movea.l  (a4), a4
  0016B4  297c000001000010     move.l   #$100, $10(a4)
  0016BC  42aeffd4             clr.l    -$2c(a6)

loc_16C0:
  0016C0  0cae00000100ffd4     cmpi.l   #$100, -$2c(a6)
  0016C8  6c000018             bge.w    loc_16E2
  0016CC  202effd4             move.l   -$2c(a6), d0
  0016D0  5880                 addq.l   #$4, d0
  0016D2  204c                 movea.l  a4, a0
  0016D4  d1c0                 adda.l   d0, a0
  0016D6  116effd70010         move.b   -$29(a6), $10(a0)
  0016DC  52aeffd4             addq.l   #$1, -$2c(a6)
  0016E0  60de                 bra.b    loc_16C0

loc_16E2:
  0016E2  08ec00030004         bset.b   #$3, $4(a4)
  0016E8  08ec00050004         bset.b   #$5, $4(a4)
  0016EE  08ec00040004         bset.b   #$4, $4(a4)
  0016F4  2f0c                 move.l   a4, -(a7)
  0016F6  4280                 clr.l    d0
  0016F8  222effd0             move.l   -$30(a6), d1
  0016FC  4282                 clr.l    d2
  0016FE  4283                 clr.l    d3
  001700  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001704  285f                 movea.l  (a7)+, a4
  001706  2d40ffd8             move.l   d0, -$28(a6)
  00170A  2e2effd8             move.l   -$28(a6), d7
  00170E  67000006             beq.w    loc_1716
  001712  4efa01d2             jmp      loc_18E6(pc)

loc_1716:
  001716  2f0c                 move.l   a4, -(a7)
  001718  486effd0             pea.l    -$30(a6)
  00171C  201f                 move.l   (a7)+, d0
  00171E  41fa02ba             lea.l    $19da(pc), a0
  001722  2208                 move.l   a0, d1
  001724  7401                 moveq    #$1, d2
  001726  7601                 moveq    #$1, d3
  001728  4284                 clr.l    d4
  00172A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00172E  285f                 movea.l  (a7)+, a4
  001730  2d40ffd8             move.l   d0, -$28(a6)
  001734  2e2effd8             move.l   -$28(a6), d7
  001738  67000006             beq.w    loc_1740
  00173C  4efa01a8             jmp      loc_18E6(pc)

loc_1740:
  001740  286effd0             movea.l  -$30(a6), a4
  001744  2854                 movea.l  (a4), a4
  001746  42ac0010             clr.l    $10(a4)
  00174A  397c0015000e         move.w   #$15, $e(a4)
  001750  08ec00030004         bset.b   #$3, $4(a4)
  001756  08ec00040004         bset.b   #$4, $4(a4)
  00175C  2f0c                 move.l   a4, -(a7)
  00175E  4280                 clr.l    d0
  001760  222effd0             move.l   -$30(a6), d1
  001764  4282                 clr.l    d2
  001766  4283                 clr.l    d3
  001768  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  00176C  285f                 movea.l  (a7)+, a4
  00176E  2d40ffd8             move.l   d0, -$28(a6)
  001772  2e2effd8             move.l   -$28(a6), d7
  001776  67000006             beq.w    loc_177E
  00177A  4efa016a             jmp      loc_18E6(pc)

loc_177E:
  00177E  2f0c                 move.l   a4, -(a7)
  001780  486effd0             pea.l    -$30(a6)
  001784  201f                 move.l   (a7)+, d0
  001786  41fa0257             lea.l    $19df(pc), a0
  00178A  2208                 move.l   a0, d1
  00178C  7401                 moveq    #$1, d2
  00178E  7601                 moveq    #$1, d3
  001790  4284                 clr.l    d4
  001792  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001796  285f                 movea.l  (a7)+, a4
  001798  2d40ffd8             move.l   d0, -$28(a6)
  00179C  2e2effd8             move.l   -$28(a6), d7
  0017A0  67000006             beq.w    loc_17A8
  0017A4  4efa0140             jmp      loc_18E6(pc)

loc_17A8:
  0017A8  286effd0             movea.l  -$30(a6), a4
  0017AC  2854                 movea.l  (a4), a4
  0017AE  397c0011000e         move.w   #$11, $e(a4)
  0017B4  08ec00030004         bset.b   #$3, $4(a4)
  0017BA  08ec00040004         bset.b   #$4, $4(a4)
  0017C0  08ec00000005         bset.b   #$0, $5(a4)
  0017C6  2f0c                 move.l   a4, -(a7)
  0017C8  4280                 clr.l    d0
  0017CA  222effd0             move.l   -$30(a6), d1
  0017CE  4282                 clr.l    d2
  0017D0  4283                 clr.l    d3
  0017D2  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  0017D6  285f                 movea.l  (a7)+, a4
  0017D8  2d40ffd8             move.l   d0, -$28(a6)
  0017DC  2e2effd8             move.l   -$28(a6), d7
  0017E0  67000006             beq.w    loc_17E8
  0017E4  4efa0100             jmp      loc_18E6(pc)

loc_17E8:
  0017E8  2f0c                 move.l   a4, -(a7)
  0017EA  486effd0             pea.l    -$30(a6)
  0017EE  201f                 move.l   (a7)+, d0
  0017F0  41fa01ef             lea.l    $19e1(pc), a0
  0017F4  2208                 move.l   a0, d1
  0017F6  7401                 moveq    #$1, d2
  0017F8  7601                 moveq    #$1, d3
  0017FA  4284                 clr.l    d4
  0017FC  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  001800  285f                 movea.l  (a7)+, a4
  001802  2d40ffd8             move.l   d0, -$28(a6)
  001806  2e2effd8             move.l   -$28(a6), d7
  00180A  67000006             beq.w    loc_1812
  00180E  4efa00d6             jmp      loc_18E6(pc)

loc_1812:
  001812  286effd0             movea.l  -$30(a6), a4
  001816  2854                 movea.l  (a4), a4
  001818  397c0013000e         move.w   #$13, $e(a4)
  00181E  08ec00030004         bset.b   #$3, $4(a4)
  001824  08ec00040004         bset.b   #$4, $4(a4)
  00182A  08ec00000005         bset.b   #$0, $5(a4)
  001830  2f0c                 move.l   a4, -(a7)
  001832  4280                 clr.l    d0
  001834  222effd0             move.l   -$30(a6), d1
  001838  4282                 clr.l    d2
  00183A  4283                 clr.l    d3
  00183C  4ead02c2             jsr      $2c2(a5)                        ; -> CODE 5 JT84
  001840  285f                 movea.l  (a7)+, a4
  001842  2d40ffd8             move.l   d0, -$28(a6)
  001846  2e2effd8             move.l   -$28(a6), d7
  00184A  67000006             beq.w    loc_1852
  00184E  4efa0096             jmp      loc_18E6(pc)

loc_1852:
  001852  2f0c                 move.l   a4, -(a7)
  001854  41edf130             lea.l    -$ed0(a5), a0
  001858  302df12e             move.w   -$ed2(a5), d0
  00185C  c1fc019a             muls.w   #$19a, d0
  001860  d1c0                 adda.l   d0, a0
  001862  2f280004             move.l   $4(a0), -(a7)
  001866  a91f                 _SelectWindow                            ; trap $A91F
  001868  285f                 movea.l  (a7)+, a4
  00186A  2f0c                 move.l   a4, -(a7)
  00186C  41edf130             lea.l    -$ed0(a5), a0
  001870  302df12e             move.w   -$ed2(a5), d0
  001874  c1fc019a             muls.w   #$19a, d0
  001878  d1c0                 adda.l   d0, a0
  00187A  2f280004             move.l   $4(a0), -(a7)
  00187E  a915                 _ShowWindow                              ; trap $A915
  001880  285f                 movea.l  (a7)+, a4
  001882  2f0c                 move.l   a4, -(a7)
  001884  42a7                 clr.l    -(a7)
  001886  3f3c014a             move.w   #$14a, -(a7)
  00188A  a9ba                 _GetString                               ; trap $A9BA
  00188C  205f                 movea.l  (a7)+, a0
  00188E  285f                 movea.l  (a7)+, a4
  001890  2d48fff4             move.l   a0, -$c(a6)
  001894  2f0c                 move.l   a4, -(a7)
  001896  206efff4             movea.l  -$c(a6), a0
  00189A  a029                 _HLock                                   ; trap $A029
  00189C  285f                 movea.l  (a7)+, a4
  00189E  2f0c                 move.l   a4, -(a7)
  0018A0  206efff4             movea.l  -$c(a6), a0
  0018A4  2050                 movea.l  (a0), a0
  0018A6  5288                 addq.l   #$1, a0
  0018A8  2f08                 move.l   a0, -(a7)
  0018AA  206efff4             movea.l  -$c(a6), a0
  0018AE  2050                 movea.l  (a0), a0
  0018B0  1010                 move.b   (a0), d0
  0018B2  4880                 ext.w    d0
  0018B4  48c0                 ext.l    d0
  0018B6  2f00                 move.l   d0, -(a7)
  0018B8  41edf130             lea.l    -$ed0(a5), a0
  0018BC  302df12e             move.w   -$ed2(a5), d0
  0018C0  c1fc019a             muls.w   #$19a, d0
  0018C4  d1c0                 adda.l   d0, a0
  0018C6  2f2800a4             move.l   $a4(a0), -(a7)
  0018CA  a9de                 _TEInsert                                ; trap $A9DE
  0018CC  285f                 movea.l  (a7)+, a4
  0018CE  2f0c                 move.l   a4, -(a7)
  0018D0  206efff4             movea.l  -$c(a6), a0
  0018D4  a02a                 _HUnlock                                 ; trap $A02A
  0018D6  285f                 movea.l  (a7)+, a4
  0018D8  2f0c                 move.l   a4, -(a7)
  0018DA  2f2efff4             move.l   -$c(a6), -(a7)
  0018DE  a9a3                 _ReleaseResource                         ; trap $A9A3
  0018E0  285f                 movea.l  (a7)+, a4
  0018E2  42aeffd8             clr.l    -$28(a6)

loc_18E6:
  0018E6  202effd8             move.l   -$28(a6), d0
  0018EA  4e5e                 unlk     a6
  0018EC  4e75                 rts
  0018EE  c258                 and.w    (a0)+, d1
  0018F0  4c4f                 dc.w $4C4F
  0018F2  4144                 dc.w $4144
  0018F4  00c2                 dc.w $00C2
  0018F6  5741                 subq.w   #$3, d1
  0018F8  00c2                 dc.w $00C2
  0018FA  5652                 addq.w   #$3, (a2)
  0018FC  00c2                 dc.w $00C2
  0018FE  5645                 addq.w   #$3, d5
  001900  5253                 addq.w   #$1, (a3)
  001902  494f                 dc.w $494F
  001904  4e00                 dc.w $4E00
  001906  c255                 and.w    (a5), d1
  001908  4c00                 dc.w $4C00
  00190A  c254                 and.w    (a4), d1
  00190C  5400                 addq.b   #$2, d0
  00190E  c254                 and.w    (a4), d1
  001910  5300                 subq.b   #$1, d0
  001912  c254                 and.w    (a4), d1
  001914  5241                 addq.w   #$1, d1
  001916  4345                 dc.w $4345
  001918  00c2                 dc.w $00C2
  00191A  5356                 subq.w   #$1, (a6)
  00191C  5200                 addq.b   #$1, d0
  00191E  c253                 and.w    (a3), d1
  001920  5651                 addq.w   #$3, (a1)
  001922  00c2                 dc.w $00C2
  001924  5356                 subq.w   #$1, (a6)
  001926  4f00                 dc.w     $4f00
  001928  c253                 and.w    (a3), d1
  00192A  5643                 addq.w   #$3, d3
  00192C  00c2                 dc.w $00C2
  00192E  5354                 subq.w   #$1, (a4)
  001930  4f50                 dc.w $4F50
  001932  00c2                 dc.w $00C2
  001934  5349                 subq.w   #$1, a1
  001936  00c2                 dc.w $00C2
  001938  5346                 subq.w   #$1, d6
  00193A  00c2                 dc.w $00C2
  00193C  3a0d                 move.w   a5, d5
  00193E  2020                 move.l   -(a0), d0
  001940  2020                 move.l   -(a0), d0
  001942  2020                 move.l   -(a0), d0
  001944  00c2                 dc.w $00C2
  001946  524c                 addq.w   #$1, a4
  001948  00c2                 dc.w $00C2
  00194A  5245                 addq.w   #$1, d5
  00194C  5345                 subq.w   #$1, d5
  00194E  5400                 addq.b   #$2, d0
  001950  c250                 and.w    (a0), d1
  001952  5700                 subq.b   #$3, d0
  001954  c250                 and.w    (a0), d1
  001956  5200                 addq.b   #$1, d0
  001958  c250                 and.w    (a0), d1
  00195A  5000                 addq.b   #$8, d0
  00195C  c250                 and.w    (a0), d1
  00195E  4f52                 dc.w $4F52
  001960  5453                 addq.w   #$2, (a3)
  001962  00c2                 dc.w $00C2
  001964  5049                 addq.w   #$8, a1
  001966  4354                 dc.w $4354
  001968  00c2                 dc.w $00C2
  00196A  4e4c                 trap     #$c
  00196C  5400                 addq.b   #$2, d0
  00196E  c24e                 dc.w $C24E
  001970  4c00                 dc.w $4C00
  001972  c24e                 dc.w $C24E
  001974  4300                 dc.w     $4300
  001976  c24d                 dc.w $C24D
  001978  4143                 dc.w $4143
  00197A  00c2                 dc.w $00C2
  00197C  4c58                 dc.w $4C58
  00197E  00c2                 dc.w $00C2
  001980  4c4f                 dc.w $4C4F
  001982  434b                 dc.w $434B
  001984  00c2                 dc.w $00C2
  001986  4c4f                 dc.w $4C4F
  001988  4144                 dc.w $4144
  00198A  00c2                 dc.w $00C2
  00198C  4c43                 dc.w $4C43
  00198E  00c2                 dc.w $00C2
  001990  494f                 dc.w $494F
  001992  00c2                 dc.w $00C2
  001994  4849                 dc.w     $4849
  001996  4445                 neg.w    d5
  001998  00c2                 dc.w $00C2
  00199A  4658                 not.w    (a0)+
  00199C  00c2                 dc.w $00C2
  00199E  4558                 dc.w $4558
  0019A0  00c2                 dc.w $00C2
  0019A2  454e                 dc.w $454E
  0019A4  00c2                 dc.w $00C2
  0019A6  454c                 dc.w $454C
  0019A8  5800                 addq.b   #$4, d0
  0019AA  c245                 and.w    d5, d1
  0019AC  4449                 dc.w $4449
  0019AE  5400                 addq.b   #$2, d0
  0019B0  c244                 and.w    d4, d1
  0019B2  554d                 subq.w   #$2, a5
  0019B4  5000                 addq.b   #$8, d0
  0019B6  c244                 and.w    d4, d1
  0019B8  4d00                 dc.w     $4d00
  0019BA  c244                 and.w    d4, d1
  0019BC  4c00                 dc.w $4C00
  0019BE  c244                 and.w    d4, d1
  0019C0  4546                 dc.w $4546
  0019C2  00c2                 dc.w $00C2
  0019C4  4354                 dc.w $4354
  0019C6  00c2                 dc.w $00C2
  0019C8  4352                 dc.w $4352
  0019CA  00c2                 dc.w $00C2
  0019CC  434c                 dc.w $434C
  0019CE  4950                 dc.w $4950
  0019D0  424f                 dc.w $424F
  0019D2  4152                 dc.w $4152
  0019D4  4400                 neg.b    d0
  0019D6  c241                 and.w    d1, d1
  0019D8  5600                 addq.b   #$3, d0
  0019DA  c241                 and.w    d1, d1
  0019DC  4c58                 dc.w $4C58
  0019DE  00c2                 dc.w $00C2
  0019E0  00b20000400d834e     ori.l    #$400d, ([a2])
  0019E8  00000000             ori.b    #$0, d0
  0019EC  00003fd0             ori.b    #$d0, d0
  0019F0  ffc0                 dc.w     $ffc0
  0019F2  0000c99d             ori.b    #$9d, d0
  0019F6  6631                 bne.b    $1a29
