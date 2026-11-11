; CODE 3  (1480 bytes; first jump-table entry at A5+$01A0, 4 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT48:
  000000  4e56ffc0             link.w   a6, #$ffc0
  000004  2d4efffc             move.l   a6, -$4(a6)
  000008  2b6ded7eed9c         move.l   -$1282(a5), -$1264(a5)
  00000E  2f2ded7e             move.l   -$1282(a5), -(a7)
  000012  a873                 _SetPort                                 ; trap $A873
  000014  2f2ded9c             move.l   -$1264(a5), -(a7)
  000018  a922                 _BeginUpdate                             ; trap $A922
  00001A  42a7                 clr.l    -(a7)
  00001C  2f2ded9c             move.l   -$1264(a5), -(a7)
  000020  a917                 _GetWRefCon                              ; trap $A917
  000022  201f                 move.l   (a7)+, d0
  000024  2d40fff4             move.l   d0, -$c(a6)
  000028  206ded9c             movea.l  -$1264(a5), a0
  00002C  3028006c             move.w   $6c(a0), d0
  000030  4efa020a             jmp      loc_023C(pc)
  000034  206ded9c             movea.l  -$1264(a5), a0
  000038  d1fc00000010         adda.l   #$10, a0
  00003E  2f08                 move.l   a0, -(a7)
  000040  41edf130             lea.l    -$ed0(a5), a0
  000044  202efff4             move.l   -$c(a6), d0
  000048  223c0000019a         move.l   #$19a, d1
  00004E  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  000052  d1c1                 adda.l   d1, a0
  000054  2f2800a4             move.l   $a4(a0), -(a7)
  000058  a9d3                 _TEUpdate                                ; trap $A9D3
  00005A  2f2ded9c             move.l   -$1264(a5), -(a7)
  00005E  a904                 _DrawGrowIcon                            ; trap $A904
  000060  2f2ded9c             move.l   -$1264(a5), -(a7)
  000064  a969                 _DrawControls                            ; trap $A969
  000066  4efa01f8             jmp      loc_0260(pc)
  00006A  41edf79e             lea.l    -$862(a5), a0
  00006E  202efff4             move.l   -$c(a6), d0
  000072  223c000000d2         move.l   #$d2, d1
  000078  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00007C  d1c1                 adda.l   d1, a0
  00007E  202800b4             move.l   $b4(a0), d0
  000082  4ead0202             jsr      $202(a5)                        ; -> CODE 4 JT60
  000086  206ded9c             movea.l  -$1264(a5), a0
  00008A  d1fc00000010         adda.l   #$10, a0
  000090  2f08                 move.l   a0, -(a7)
  000092  41edf79e             lea.l    -$862(a5), a0
  000096  202efff4             move.l   -$c(a6), d0
  00009A  223c000000d2         move.l   #$d2, d1
  0000A0  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0000A4  d1c1                 adda.l   d1, a0
  0000A6  2f2800b4             move.l   $b4(a0), -(a7)
  0000AA  a9d3                 _TEUpdate                                ; trap $A9D3
  0000AC  2f2ded9c             move.l   -$1264(a5), -(a7)
  0000B0  a904                 _DrawGrowIcon                            ; trap $A904
  0000B2  2f2ded9c             move.l   -$1264(a5), -(a7)
  0000B6  a969                 _DrawControls                            ; trap $A969
  0000B8  4efa01a6             jmp      loc_0260(pc)
  0000BC  4ead04ca             jsr      $4ca(a5)                        ; -> CODE 13 JT149
  0000C0  2f2ded9c             move.l   -$1264(a5), -(a7)
  0000C4  a904                 _DrawGrowIcon                            ; trap $A904
  0000C6  2f2ded9c             move.l   -$1264(a5), -(a7)
  0000CA  a969                 _DrawControls                            ; trap $A969
  0000CC  4efa0192             jmp      loc_0260(pc)
  0000D0  206ded9c             movea.l  -$1264(a5), a0
  0000D4  d1fc00000010         adda.l   #$10, a0
  0000DA  2f08                 move.l   a0, -(a7)
  0000DC  a8a3                 _EraseRect                               ; trap $A8A3
  0000DE  206ded9c             movea.l  -$1264(a5), a0
  0000E2  d1fc00000010         adda.l   #$10, a0
  0000E8  2f08                 move.l   a0, -(a7)
  0000EA  2f2dfaf2             move.l   -$50e(a5), -(a7)
  0000EE  a9d3                 _TEUpdate                                ; trap $A9D3
  0000F0  2f2ded9c             move.l   -$1264(a5), -(a7)
  0000F4  a904                 _DrawGrowIcon                            ; trap $A904
  0000F6  3f3c0004             move.w   #$4, -(a7)
  0000FA  206ded9c             movea.l  -$1264(a5), a0
  0000FE  30280014             move.w   $14(a0), d0
  000102  5740                 subq.w   #$3, d0
  000104  3f00                 move.w   d0, -(a7)
  000106  a893                 _MoveTo                                  ; trap $A893
  000108  4267                 clr.w    -(a7)
  00010A  a887                 _TextFont                                ; trap $A887
  00010C  42a7                 clr.l    -(a7)
  00010E  3f3c0153             move.w   #$153, -(a7)
  000112  a9ba                 _GetString                               ; trap $A9BA
  000114  205f                 movea.l  (a7)+, a0
  000116  2f10                 move.l   (a0), -(a7)
  000118  a884                 _DrawString                              ; trap $A884
  00011A  3f3c00f2             move.w   #$f2, -(a7)
  00011E  a887                 _TextFont                                ; trap $A887
  000120  2e2dfaf6             move.l   -$50a(a5), d7
  000124  6700002c             beq.w    loc_0152
  000128  206dfaf6             movea.l  -$50a(a5), a0
  00012C  a025                 _GetHandleSize                           ; trap $A025
  00012E  2d40fff4             move.l   d0, -$c(a6)
  000132  4a80                 tst.l    d0
  000134  6700001c             beq.w    loc_0152
  000138  206dfaf6             movea.l  -$50a(a5), a0
  00013C  a029                 _HLock                                   ; trap $A029
  00013E  206dfaf6             movea.l  -$50a(a5), a0
  000142  2f10                 move.l   (a0), -(a7)
  000144  4267                 clr.w    -(a7)
  000146  3f2efff6             move.w   -$a(a6), -(a7)
  00014A  a885                 _DrawText                                ; trap $A885
  00014C  206dfaf6             movea.l  -$50a(a5), a0
  000150  a02a                 _HUnlock                                 ; trap $A02A

loc_0152:
  000152  2f2ded9c             move.l   -$1264(a5), -(a7)
  000156  a969                 _DrawControls                            ; trap $A969
  000158  4efa0106             jmp      loc_0260(pc)
  00015C  486effec             pea.l    -$14(a6)
  000160  3f3c0002             move.w   #$2, -(a7)
  000164  3f3c0004             move.w   #$4, -(a7)
  000168  3f3c0022             move.w   #$22, -(a7)
  00016C  3f3c0024             move.w   #$24, -(a7)
  000170  a8a7                 _SetRect                                 ; trap $A8A7
  000172  486effec             pea.l    -$14(a6)
  000176  42a7                 clr.l    -(a7)
  000178  3f3c0083             move.w   #$83, -(a7)
  00017C  a9bb                 _GetIcon                                 ; trap $A9BB
  00017E  205f                 movea.l  (a7)+, a0
  000180  2f08                 move.l   a0, -(a7)
  000182  a94b                 _PlotIcon                                ; trap $A94B
  000184  486effec             pea.l    -$14(a6)
  000188  3f3c0078             move.w   #$78, -(a7)
  00018C  4267                 clr.w    -(a7)
  00018E  a8a8                 _OffsetRect                              ; trap $A8A8
  000190  486effec             pea.l    -$14(a6)
  000194  42a7                 clr.l    -(a7)
  000196  3f3c0082             move.w   #$82, -(a7)
  00019A  a9bb                 _GetIcon                                 ; trap $A9BB
  00019C  205f                 movea.l  (a7)+, a0
  00019E  2f08                 move.l   a0, -(a7)
  0001A0  a94b                 _PlotIcon                                ; trap $A94B
  0001A2  4267                 clr.w    -(a7)
  0001A4  3f3c000e             move.w   #$e, -(a7)
  0001A8  a893                 _MoveTo                                  ; trap $A893
  0001AA  3f3c0258             move.w   #$258, -(a7)
  0001AE  4267                 clr.w    -(a7)
  0001B0  a892                 _Line                                    ; trap $A892
  0001B2  202ded9c             move.l   -$1264(a5), d0
  0001B6  4ead0512             jsr      $512(a5)                        ; -> CODE 14 JT158
  0001BA  486d0512             pea.l    $512(a5)
  0001BE  a9f1                 _UnloadSeg                               ; trap $A9F1
  0001C0  2f2ded9c             move.l   -$1264(a5), -(a7)
  0001C4  a969                 _DrawControls                            ; trap $A969
  0001C6  4efa0098             jmp      loc_0260(pc)
  0001CA  206dfb9e             movea.l  -$462(a5), a0
  0001CE  a029                 _HLock                                   ; trap $A029
  0001D0  206dfb9e             movea.l  -$462(a5), a0
  0001D4  2050                 movea.l  (a0), a0
  0001D6  226dfb9e             movea.l  -$462(a5), a1
  0001DA  2251                 movea.l  (a1), a1
  0001DC  1029000d             move.b   $d(a1), d0
  0001E0  e508                 lsl.b    #$2, d0
  0001E2  024000ff             andi.w   #$ff, d0
  0001E6  02800000ffff         andi.l   #$ffff, d0
  0001EC  d1c0                 adda.l   d0, a0
  0001EE  d1fc00000010         adda.l   #$10, a0
  0001F4  2d48ffe8             move.l   a0, -$18(a6)
  0001F8  206effe8             movea.l  -$18(a6), a0
  0001FC  226effe8             movea.l  -$18(a6), a1
  000200  d1fc0000000e         adda.l   #$e, a0
  000206  2288                 move.l   a0, (a1)
  000208  2f2effe8             move.l   -$18(a6), -(a7)
  00020C  206ded9c             movea.l  -$1264(a5), a0
  000210  5488                 addq.l   #$2, a0
  000212  2f08                 move.l   a0, -(a7)
  000214  206effe8             movea.l  -$18(a6), a0
  000218  5c88                 addq.l   #$6, a0
  00021A  2f08                 move.l   a0, -(a7)
  00021C  206ded9c             movea.l  -$1264(a5), a0
  000220  d1fc00000010         adda.l   #$10, a0
  000226  2f08                 move.l   a0, -(a7)
  000228  4267                 clr.w    -(a7)
  00022A  42a7                 clr.l    -(a7)
  00022C  a8ec                 _CopyBits                                ; trap $A8EC
  00022E  206dfb9e             movea.l  -$462(a5), a0
  000232  a02a                 _HUnlock                                 ; trap $A02A
  000234  4efa002a             jmp      loc_0260(pc)
  000238  4efa0026             jmp      loc_0260(pc)

loc_023C:
  00023C  0640ff80             addi.w   #$ff80, d0
  000240  0c400006             cmpi.w   #$6, d0
  000244  6200001a             bhi.w    loc_0260
  000248  e348                 lsl.w    #$1, d0
  00024A  303b0006             move.w   $252(pc, d0.w), d0
  00024E  4efb0002             jmp      $252(pc, d0.w)
  000252  fde2                 dc.w     $fde2
  000254  fe6a                 dc.w     $fe6a
  000256  ff0a                 dc.w     $ff0a
  000258  fe7e                 dc.w     $fe7e
  00025A  fe18                 dc.w     $fe18
  00025C  fe34                 dc.w     $fe34
  00025E  ff78                 dc.w     $ff78

loc_0260:
  000260  2f2ded9c             move.l   -$1264(a5), -(a7)
  000264  a969                 _DrawControls                            ; trap $A969
  000266  2f2ded9c             move.l   -$1264(a5), -(a7)
  00026A  a923                 _EndUpdate                               ; trap $A923
  00026C  4e5e                 unlk     a6
  00026E  4e75                 rts

JT51:
  000270  4e75                 rts

JT49:
  000272  4e75                 rts

JT50:
  000274  4e56ffaa             link.w   a6, #$ffaa
  000278  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00027E  286efff4             movea.l  -$c(a6), a4
  000282  2854                 movea.l  (a4), a4
  000284  3d6c003cfff2         move.w   $3c(a4), -$e(a6)
  00028A  0c6e4e20fff2         cmpi.w   #$4e20, -$e(a6)
  000290  6f000040             ble.w    loc_02D2
  000294  2f0c                 move.l   a4, -(a7)
  000296  42a7                 clr.l    -(a7)
  000298  2f3c00001f40         move.l   #$1f40, -(a7)
  00029E  2f2efff4             move.l   -$c(a6), -(a7)
  0002A2  a9d1                 _TESetSelect                             ; trap $A9D1
  0002A4  285f                 movea.l  (a7)+, a4
  0002A6  046e1f40fff2         subi.w   #$1f40, -$e(a6)
  0002AC  2f0c                 move.l   a4, -(a7)
  0002AE  2f2efff4             move.l   -$c(a6), -(a7)
  0002B2  a9d7                 _TEDelete                                ; trap $A9D7
  0002B4  285f                 movea.l  (a7)+, a4
  0002B6  2f0c                 move.l   a4, -(a7)
  0002B8  2f3c00007d00         move.l   #$7d00, -(a7)
  0002BE  2f3c00007d00         move.l   #$7d00, -(a7)
  0002C4  2f2efff4             move.l   -$c(a6), -(a7)
  0002C8  a9d1                 _TESetSelect                             ; trap $A9D1
  0002CA  285f                 movea.l  (a7)+, a4
  0002CC  286efff4             movea.l  -$c(a6), a4
  0002D0  2854                 movea.l  (a4), a4

loc_02D2:
  0002D2  3d6c005efff0         move.w   $5e(a4), -$10(a6)
  0002D8  302efff0             move.w   -$10(a6), d0
  0002DC  c1ec0018             muls.w   $18(a4), d0
  0002E0  3d40ffea             move.w   d0, -$16(a6)
  0002E4  302efff0             move.w   -$10(a6), d0
  0002E8  5340                 subq.w   #$1, d0
  0002EA  48c0                 ext.l    d0
  0002EC  e388                 lsl.l    #$1, d0
  0002EE  204c                 movea.l  a4, a0
  0002F0  d1c0                 adda.l   d0, a0
  0002F2  302efff2             move.w   -$e(a6), d0
  0002F6  90680060             sub.w    $60(a0), d0
  0002FA  3d40ffec             move.w   d0, -$14(a6)
  0002FE  302effec             move.w   -$14(a6), d0
  000302  c1fc0006             muls.w   #$6, d0
  000306  3d40ffec             move.w   d0, -$14(a6)
  00030A  206c0052             movea.l  $52(a4), a0
  00030E  3028006c             move.w   $6c(a0), d0
  000312  4efa00ee             jmp      loc_0402(pc)

loc_0316:
  000316  2f0c                 move.l   a4, -(a7)
  000318  42a7                 clr.l    -(a7)
  00031A  206effa6             movea.l  -$5a(a6), a0
  00031E  2f280052             move.l   $52(a0), -(a7)
  000322  a917                 _GetWRefCon                              ; trap $A917
  000324  201f                 move.l   (a7)+, d0
  000326  285f                 movea.l  (a7)+, a4
  000328  2d40ffde             move.l   d0, -$22(a6)
  00032C  41edf130             lea.l    -$ed0(a5), a0
  000330  202effde             move.l   -$22(a6), d0
  000334  223c0000019a         move.l   #$19a, d1
  00033A  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00033E  d1c1                 adda.l   d1, a0
  000340  2d68013affd6         move.l   $13a(a0), -$2a(a6)
  000346  2f0c                 move.l   a4, -(a7)
  000348  4267                 clr.w    -(a7)
  00034A  2f2effd6             move.l   -$2a(a6), -(a7)
  00034E  a960                 _GetControlValue                         ; trap $A960
  000350  301f                 move.w   (a7)+, d0
  000352  285f                 movea.l  (a7)+, a4
  000354  916effea             sub.w    d0, -$16(a6)
  000358  41edf130             lea.l    -$ed0(a5), a0
  00035C  202effde             move.l   -$22(a6), d0
  000360  223c0000019a         move.l   #$19a, d1
  000366  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  00036A  d1c1                 adda.l   d1, a0
  00036C  2d680136ffd2         move.l   $136(a0), -$2e(a6)
  000372  2f0c                 move.l   a4, -(a7)
  000374  4267                 clr.w    -(a7)
  000376  2f2effd2             move.l   -$2e(a6), -(a7)
  00037A  a960                 _GetControlValue                         ; trap $A960
  00037C  301f                 move.w   (a7)+, d0
  00037E  285f                 movea.l  (a7)+, a4
  000380  916effec             sub.w    d0, -$14(a6)
  000384  4efa0092             jmp      loc_0418(pc)

loc_0388:
  000388  2f0c                 move.l   a4, -(a7)
  00038A  42a7                 clr.l    -(a7)
  00038C  206effa6             movea.l  -$5a(a6), a0
  000390  2f280052             move.l   $52(a0), -(a7)
  000394  a917                 _GetWRefCon                              ; trap $A917
  000396  201f                 move.l   (a7)+, d0
  000398  285f                 movea.l  (a7)+, a4
  00039A  2d40ffde             move.l   d0, -$22(a6)
  00039E  41edf79e             lea.l    -$862(a5), a0
  0003A2  202effde             move.l   -$22(a6), d0
  0003A6  223c000000d2         move.l   #$d2, d1
  0003AC  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003B0  d1c1                 adda.l   d1, a0
  0003B2  2d6800ccffd6         move.l   $cc(a0), -$2a(a6)
  0003B8  2f0c                 move.l   a4, -(a7)
  0003BA  4267                 clr.w    -(a7)
  0003BC  2f2effd6             move.l   -$2a(a6), -(a7)
  0003C0  a960                 _GetControlValue                         ; trap $A960
  0003C2  301f                 move.w   (a7)+, d0
  0003C4  285f                 movea.l  (a7)+, a4
  0003C6  916effea             sub.w    d0, -$16(a6)
  0003CA  41edf79e             lea.l    -$862(a5), a0
  0003CE  202effde             move.l   -$22(a6), d0
  0003D2  223c000000d2         move.l   #$d2, d1
  0003D8  4ead00d2             jsr      $d2(a5)                         ; -> CODE 1 LMULS (JT22)
  0003DC  d1c1                 adda.l   d1, a0
  0003DE  2d6800c8ffd2         move.l   $c8(a0), -$2e(a6)
  0003E4  2f0c                 move.l   a4, -(a7)
  0003E6  4267                 clr.w    -(a7)
  0003E8  2f2effd2             move.l   -$2e(a6), -(a7)
  0003EC  a960                 _GetControlValue                         ; trap $A960
  0003EE  301f                 move.w   (a7)+, d0
  0003F0  285f                 movea.l  (a7)+, a4
  0003F2  916effec             sub.w    d0, -$14(a6)
  0003F6  4efa0020             jmp      loc_0418(pc)

loc_03FA:
  0003FA  4e5e                 unlk     a6
  0003FC  4e75                 rts
  0003FE  4efa0018             jmp      loc_0418(pc)

loc_0402:
  000402  0640ff80             addi.w   #$ff80, d0
  000406  6700ff0e             beq.w    loc_0316
  00040A  5940                 subq.w   #$4, d0
  00040C  6700ff7a             beq.w    loc_0388
  000410  5340                 subq.w   #$1, d0
  000412  6700ff74             beq.w    loc_0388
  000416  60e2                 bra.b    loc_03FA

loc_0418:
  000418  206c0052             movea.l  $52(a4), a0
  00041C  2d680010ffe2         move.l   $10(a0), -$1e(a6)
  000422  2d680014ffe6         move.l   $14(a0), -$1a(a6)
  000428  046e0014ffe8         subi.w   #$14, -$18(a6)
  00042E  046e0010ffe6         subi.w   #$10, -$1a(a6)
  000434  302effea             move.w   -$16(a6), d0
  000438  906effe6             sub.w    -$1a(a6), d0
  00043C  48c0                 ext.l    d0
  00043E  2d40ffde             move.l   d0, -$22(a6)
  000442  2e2effde             move.l   -$22(a6), d7
  000446  6f000062             ble.w    loc_04AA
  00044A  2f0c                 move.l   a4, -(a7)
  00044C  4267                 clr.w    -(a7)
  00044E  202effde             move.l   -$22(a6), d0
  000452  4480                 neg.l    d0
  000454  3f00                 move.w   d0, -(a7)
  000456  2f2efff4             move.l   -$c(a6), -(a7)
  00045A  a9dd                 _TEScroll                                ; trap $A9DD
  00045C  285f                 movea.l  (a7)+, a4
  00045E  2f0c                 move.l   a4, -(a7)
  000460  4267                 clr.w    -(a7)
  000462  2f2effd6             move.l   -$2a(a6), -(a7)
  000466  a960                 _GetControlValue                         ; trap $A960
  000468  301f                 move.w   (a7)+, d0
  00046A  285f                 movea.l  (a7)+, a4
  00046C  48c0                 ext.l    d0
  00046E  d1aeffde             add.l    d0, -$22(a6)
  000472  2f0c                 move.l   a4, -(a7)
  000474  4267                 clr.w    -(a7)
  000476  2f2effd6             move.l   -$2a(a6), -(a7)
  00047A  a962                 _GetControlMaximum                       ; trap $A962
  00047C  301f                 move.w   (a7)+, d0
  00047E  285f                 movea.l  (a7)+, a4
  000480  48c0                 ext.l    d0
  000482  b0aeffde             cmp.l    -$22(a6), d0
  000486  6c000010             bge.w    loc_0498
  00048A  2f0c                 move.l   a4, -(a7)
  00048C  2f2effd6             move.l   -$2a(a6), -(a7)
  000490  3f2effe0             move.w   -$20(a6), -(a7)
  000494  a965                 _SetControlMaximum                       ; trap $A965
  000496  285f                 movea.l  (a7)+, a4

loc_0498:
  000498  2f0c                 move.l   a4, -(a7)
  00049A  2f2effd6             move.l   -$2a(a6), -(a7)
  00049E  3f2effe0             move.w   -$20(a6), -(a7)
  0004A2  a963                 _SetControlValue                         ; trap $A963
  0004A4  285f                 movea.l  (a7)+, a4
  0004A6  4efa0052             jmp      loc_04FA(pc)

loc_04AA:
  0004AA  302effea             move.w   -$16(a6), d0
  0004AE  906effe2             sub.w    -$1e(a6), d0
  0004B2  48c0                 ext.l    d0
  0004B4  2d40ffde             move.l   d0, -$22(a6)
  0004B8  2e2effde             move.l   -$22(a6), d7
  0004BC  6c00003c             bge.w    loc_04FA
  0004C0  302c0018             move.w   $18(a4), d0
  0004C4  48c0                 ext.l    d0
  0004C6  91aeffde             sub.l    d0, -$22(a6)
  0004CA  2f0c                 move.l   a4, -(a7)
  0004CC  4267                 clr.w    -(a7)
  0004CE  202effde             move.l   -$22(a6), d0
  0004D2  4480                 neg.l    d0
  0004D4  3f00                 move.w   d0, -(a7)
  0004D6  2f2efff4             move.l   -$c(a6), -(a7)
  0004DA  a9dd                 _TEScroll                                ; trap $A9DD
  0004DC  285f                 movea.l  (a7)+, a4
  0004DE  2f0c                 move.l   a4, -(a7)
  0004E0  2f2effd6             move.l   -$2a(a6), -(a7)
  0004E4  4267                 clr.w    -(a7)
  0004E6  2f2effd6             move.l   -$2a(a6), -(a7)
  0004EA  a960                 _GetControlValue                         ; trap $A960
  0004EC  301f                 move.w   (a7)+, d0
  0004EE  48c0                 ext.l    d0
  0004F0  d0aeffde             add.l    -$22(a6), d0
  0004F4  3f00                 move.w   d0, -(a7)
  0004F6  a963                 _SetControlValue                         ; trap $A963
  0004F8  285f                 movea.l  (a7)+, a4

loc_04FA:
  0004FA  302effec             move.w   -$14(a6), d0
  0004FE  906effe8             sub.w    -$18(a6), d0
  000502  48c0                 ext.l    d0
  000504  2d40ffda             move.l   d0, -$26(a6)
  000508  0caefffffffcffda     cmpi.l   #$fffffffc, -$26(a6)
  000510  6f000078             ble.w    loc_058A
  000514  2f0c                 move.l   a4, -(a7)
  000516  4267                 clr.w    -(a7)
  000518  2f2effd2             move.l   -$2e(a6), -(a7)
  00051C  a960                 _GetControlValue                         ; trap $A960
  00051E  301f                 move.w   (a7)+, d0
  000520  285f                 movea.l  (a7)+, a4
  000522  322c0006             move.w   $6(a4), d1
  000526  d240                 add.w    d0, d1
  000528  b26effec             cmp.w    -$14(a6), d1
  00052C  6f000058             ble.w    loc_0586
  000530  06ae00000024ffda     addi.l   #$24, -$26(a6)
  000538  2f0c                 move.l   a4, -(a7)
  00053A  202effda             move.l   -$26(a6), d0
  00053E  4480                 neg.l    d0
  000540  3f00                 move.w   d0, -(a7)
  000542  4267                 clr.w    -(a7)
  000544  2f2efff4             move.l   -$c(a6), -(a7)
  000548  a9dd                 _TEScroll                                ; trap $A9DD
  00054A  285f                 movea.l  (a7)+, a4
  00054C  2f0c                 move.l   a4, -(a7)
  00054E  4267                 clr.w    -(a7)
  000550  2f2effd2             move.l   -$2e(a6), -(a7)
  000554  a960                 _GetControlValue                         ; trap $A960
  000556  301f                 move.w   (a7)+, d0
  000558  285f                 movea.l  (a7)+, a4
  00055A  48c0                 ext.l    d0
  00055C  d1aeffda             add.l    d0, -$26(a6)
  000560  2f0c                 move.l   a4, -(a7)
  000562  4267                 clr.w    -(a7)
  000564  2f2effd2             move.l   -$2e(a6), -(a7)
  000568  a962                 _GetControlMaximum                       ; trap $A962
  00056A  301f                 move.w   (a7)+, d0
  00056C  285f                 movea.l  (a7)+, a4
  00056E  48c0                 ext.l    d0
  000570  b0aeffda             cmp.l    -$26(a6), d0
  000574  6d000010             blt.w    loc_0586
  000578  2f0c                 move.l   a4, -(a7)
  00057A  2f2effd2             move.l   -$2e(a6), -(a7)
  00057E  3f2effdc             move.w   -$24(a6), -(a7)
  000582  a963                 _SetControlValue                         ; trap $A963
  000584  285f                 movea.l  (a7)+, a4

loc_0586:
  000586  4efa003c             jmp      loc_05C4(pc)

loc_058A:
  00058A  302effec             move.w   -$14(a6), d0
  00058E  906effe4             sub.w    -$1c(a6), d0
  000592  48c0                 ext.l    d0
  000594  2d40ffda             move.l   d0, -$26(a6)
  000598  2e2effda             move.l   -$26(a6), d7
  00059C  6c000026             bge.w    loc_05C4
  0005A0  2f0c                 move.l   a4, -(a7)
  0005A2  4267                 clr.w    -(a7)
  0005A4  2f2effd2             move.l   -$2e(a6), -(a7)
  0005A8  a960                 _GetControlValue                         ; trap $A960
  0005AA  301f                 move.w   (a7)+, d0
  0005AC  3f00                 move.w   d0, -(a7)
  0005AE  4267                 clr.w    -(a7)
  0005B0  2f2efff4             move.l   -$c(a6), -(a7)
  0005B4  a9dd                 _TEScroll                                ; trap $A9DD
  0005B6  285f                 movea.l  (a7)+, a4
  0005B8  2f0c                 move.l   a4, -(a7)
  0005BA  2f2effd2             move.l   -$2e(a6), -(a7)
  0005BE  4267                 clr.w    -(a7)
  0005C0  a963                 _SetControlValue                         ; trap $A963
  0005C2  285f                 movea.l  (a7)+, a4

loc_05C4:
  0005C4  6000fe34             bra.w    loc_03FA
