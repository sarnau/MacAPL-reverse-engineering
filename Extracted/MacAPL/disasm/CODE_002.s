; CODE 2  (862 bytes; first jump-table entry at A5+$0188, 3 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)

  000000  48e71f38             movem.l  d3-d7/a2-a4, -(a7)
  000004  4e56ffd8             link.w   a6, #$ffd8
  000008  202e0028             move.l   $28(a6), d0
  00000C  4eba0012             jsr      JT46(pc)
  000010  3d40002c             move.w   d0, $2c(a6)
  000014  4e5e                 unlk     a6
  000016  4cdf1cf8             movem.l  (a7)+, d3-d7/a2-a4
  00001A  225f                 movea.l  (a7)+, a1
  00001C  584f                 addq.w   #$4, a7
  00001E  4ed1                 jmp      (a1)

JT46:
  000020  4e56ffcc             link.w   a6, #$ffcc
  000024  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00002A  4280                 clr.l    d0
  00002C  4e5e                 unlk     a6
  00002E  4e75                 rts

JT47:
  000030  4e56ffd0             link.w   a6, #$ffd0
  000034  2d4efffc             move.l   a6, -$4(a6)
  000038  302dee2a             move.w   -$11d6(a5), d0
  00003C  4efa0056             jmp      loc_0094(pc)

loc_0040:
  000040  42a7                 clr.l    -(a7)
  000042  a9fc                 _ZeroScrap                               ; trap $A9FC
  000044  201f                 move.l   (a7)+, d0
  000046  4ead037a             jsr      $37a(a5)                        ; -> CODE 9 JT107
  00004A  426dee2a             clr.w    -$11d6(a5)
  00004E  20780ab4             movea.l  $ab4.w, a0
  000052  4280                 clr.l    d0
  000054  a024                 _SetHandleSize                           ; trap $A024
  000056  42780ab0             clr.w    $ab0.w
  00005A  4efa0044             jmp      loc_00A0(pc)

loc_005E:
  00005E  42a7                 clr.l    -(a7)
  000060  a9fc                 _ZeroScrap                               ; trap $A9FC
  000062  201f                 move.l   (a7)+, d0
  000064  206dee26             movea.l  -$11da(a5), a0
  000068  a029                 _HLock                                   ; trap $A029
  00006A  42a7                 clr.l    -(a7)
  00006C  206dee26             movea.l  -$11da(a5), a0
  000070  a025                 _GetHandleSize                           ; trap $A025
  000072  2f00                 move.l   d0, -(a7)
  000074  2f3c50494354         move.l   #$50494354, -(a7)
  00007A  206dee26             movea.l  -$11da(a5), a0
  00007E  2f10                 move.l   (a0), -(a7)
  000080  a9fe                 _PutScrap                                ; trap $A9FE
  000082  201f                 move.l   (a7)+, d0
  000084  426dee2a             clr.w    -$11d6(a5)
  000088  206dee26             movea.l  -$11da(a5), a0
  00008C  4280                 clr.l    d0
  00008E  a024                 _SetHandleSize                           ; trap $A024
  000090  4efa000e             jmp      loc_00A0(pc)

loc_0094:
  000094  0c400001             cmpi.w   #$1, d0
  000098  67a6                 beq.b    loc_0040
  00009A  0c400002             cmpi.w   #$2, d0
  00009E  67be                 beq.b    loc_005E

loc_00A0:
  0000A0  4e5e                 unlk     a6
  0000A2  4e75                 rts

JT45:
  0000A4  4e56ffcc             link.w   a6, #$ffcc
  0000A8  2d4efffc             move.l   a6, -$4(a6)
  0000AC  42a7                 clr.l    -(a7)
  0000AE  a924                 _FrontWindow                             ; trap $A924
  0000B0  205f                 movea.l  (a7)+, a0
  0000B2  2d48fff4             move.l   a0, -$c(a6)
  0000B6  2e2efff4             move.l   -$c(a6), d7
  0000BA  66000092             bne.w    loc_014E
  0000BE  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000C2  3f3c0001             move.w   #$1, -(a7)
  0000C6  a939                 _EnableItem                              ; trap $A939
  0000C8  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000CC  3f3c0002             move.w   #$2, -(a7)
  0000D0  a939                 _EnableItem                              ; trap $A939
  0000D2  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000D6  3f3c0003             move.w   #$3, -(a7)
  0000DA  a93a                 _DisableItem                             ; trap $A93A
  0000DC  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000E0  3f3c0004             move.w   #$4, -(a7)
  0000E4  a93a                 _DisableItem                             ; trap $A93A
  0000E6  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000EA  3f3c0005             move.w   #$5, -(a7)
  0000EE  a93a                 _DisableItem                             ; trap $A93A
  0000F0  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000F4  3f3c0009             move.w   #$9, -(a7)
  0000F8  a93a                 _DisableItem                             ; trap $A93A
  0000FA  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0000FE  3f3c000a             move.w   #$a, -(a7)
  000102  a93a                 _DisableItem                             ; trap $A93A
  000104  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000108  3f3c0001             move.w   #$1, -(a7)
  00010C  a93a                 _DisableItem                             ; trap $A93A
  00010E  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000112  3f3c0003             move.w   #$3, -(a7)
  000116  a93a                 _DisableItem                             ; trap $A93A
  000118  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00011C  3f3c0004             move.w   #$4, -(a7)
  000120  a93a                 _DisableItem                             ; trap $A93A
  000122  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000126  3f3c0005             move.w   #$5, -(a7)
  00012A  a93a                 _DisableItem                             ; trap $A93A
  00012C  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000130  3f3c0006             move.w   #$6, -(a7)
  000134  a93a                 _DisableItem                             ; trap $A93A
  000136  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00013A  3f3c000a             move.w   #$a, -(a7)
  00013E  a93a                 _DisableItem                             ; trap $A93A
  000140  2f2dee12             move.l   -$11ee(a5), -(a7)
  000144  3f3c0004             move.w   #$4, -(a7)
  000148  a93a                 _DisableItem                             ; trap $A93A

loc_014A:
  00014A  4e5e                 unlk     a6
  00014C  4e75                 rts

loc_014E:
  00014E  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000152  3f3c0003             move.w   #$3, -(a7)
  000156  a939                 _EnableItem                              ; trap $A939
  000158  206efff4             movea.l  -$c(a6), a0
  00015C  2e280090             move.l   $90(a0), d7
  000160  67000010             beq.w    loc_0172
  000164  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000168  3f3c000a             move.w   #$a, -(a7)
  00016C  a939                 _EnableItem                              ; trap $A939
  00016E  4efa000c             jmp      loc_017C(pc)

loc_0172:
  000172  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000176  3f3c000a             move.w   #$a, -(a7)
  00017A  a93a                 _DisableItem                             ; trap $A93A

loc_017C:
  00017C  0cad00000004f798     cmpi.l   #$4, -$868(a5)
  000184  6d00001a             blt.w    loc_01A0
  000188  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00018C  3f3c0001             move.w   #$1, -(a7)
  000190  a93a                 _DisableItem                             ; trap $A93A
  000192  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000196  3f3c0002             move.w   #$2, -(a7)
  00019A  a93a                 _DisableItem                             ; trap $A93A
  00019C  4efa0016             jmp      loc_01B4(pc)

loc_01A0:
  0001A0  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0001A4  3f3c0001             move.w   #$1, -(a7)
  0001A8  a939                 _EnableItem                              ; trap $A939
  0001AA  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0001AE  3f3c0002             move.w   #$2, -(a7)
  0001B2  a939                 _EnableItem                              ; trap $A939

loc_01B4:
  0001B4  206efff4             movea.l  -$c(a6), a0
  0001B8  3028006c             move.w   $6c(a0), d0
  0001BC  4efa0176             jmp      loc_0334(pc)
  0001C0  3e2ded7a             move.w   -$1286(a5), d7
  0001C4  66000016             bne.w    loc_01DC
  0001C8  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0001CC  3f3c0004             move.w   #$4, -(a7)
  0001D0  a939                 _EnableItem                              ; trap $A939
  0001D2  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0001D6  3f3c0005             move.w   #$5, -(a7)
  0001DA  a939                 _EnableItem                              ; trap $A939

loc_01DC:
  0001DC  41edf130             lea.l    -$ed0(a5), a0
  0001E0  302df12e             move.w   -$ed2(a5), d0
  0001E4  c1fc019a             muls.w   #$19a, d0
  0001E8  d1c0                 adda.l   d0, a0
  0001EA  0ca8ffffffff012a     cmpi.l   #$ffffffff, $12a(a0)
  0001F2  66000010             bne.w    loc_0204
  0001F6  2f2dee12             move.l   -$11ee(a5), -(a7)
  0001FA  3f3c0004             move.w   #$4, -(a7)
  0001FE  a939                 _EnableItem                              ; trap $A939
  000200  4efa000c             jmp      loc_020E(pc)

loc_0204:
  000204  2f2dee12             move.l   -$11ee(a5), -(a7)
  000208  3f3c0004             move.w   #$4, -(a7)
  00020C  a93a                 _DisableItem                             ; trap $A93A

loc_020E:
  00020E  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000212  3f3c0009             move.w   #$9, -(a7)
  000216  a939                 _EnableItem                              ; trap $A939
  000218  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00021C  3f3c000a             move.w   #$a, -(a7)
  000220  a939                 _EnableItem                              ; trap $A939
  000222  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000226  3f3c0001             move.w   #$1, -(a7)
  00022A  a93a                 _DisableItem                             ; trap $A93A
  00022C  4efa00da             jmp      loc_0308(pc)
  000230  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000234  3f3c0004             move.w   #$4, -(a7)
  000238  a93a                 _DisableItem                             ; trap $A93A
  00023A  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00023E  3f3c0005             move.w   #$5, -(a7)
  000242  a93a                 _DisableItem                             ; trap $A93A
  000244  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000248  3f3c0009             move.w   #$9, -(a7)
  00024C  a939                 _EnableItem                              ; trap $A939
  00024E  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000252  3f3c000a             move.w   #$a, -(a7)
  000256  a939                 _EnableItem                              ; trap $A939
  000258  4efa00a4             jmp      loc_02FE(pc)
  00025C  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000260  3f3c0009             move.w   #$9, -(a7)
  000264  a939                 _EnableItem                              ; trap $A939
  000266  4efa001a             jmp      loc_0282(pc)
  00026A  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00026E  3f3c0009             move.w   #$9, -(a7)
  000272  a93a                 _DisableItem                             ; trap $A93A
  000274  4efa000c             jmp      loc_0282(pc)
  000278  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00027C  3f3c0009             move.w   #$9, -(a7)
  000280  a939                 _EnableItem                              ; trap $A939

loc_0282:
  000282  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000286  3f3c0004             move.w   #$4, -(a7)
  00028A  a93a                 _DisableItem                             ; trap $A93A
  00028C  2f2dee0a             move.l   -$11f6(a5), -(a7)
  000290  3f3c0005             move.w   #$5, -(a7)
  000294  a93a                 _DisableItem                             ; trap $A93A
  000296  2f2dee0a             move.l   -$11f6(a5), -(a7)
  00029A  3f3c000a             move.w   #$a, -(a7)
  00029E  a93a                 _DisableItem                             ; trap $A93A
  0002A0  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0002A4  3f3c0001             move.w   #$1, -(a7)
  0002A8  a93a                 _DisableItem                             ; trap $A93A
  0002AA  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0002AE  3f3c0003             move.w   #$3, -(a7)
  0002B2  a93a                 _DisableItem                             ; trap $A93A
  0002B4  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0002B8  3f3c0004             move.w   #$4, -(a7)
  0002BC  a93a                 _DisableItem                             ; trap $A93A
  0002BE  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0002C2  3f3c0005             move.w   #$5, -(a7)
  0002C6  a93a                 _DisableItem                             ; trap $A93A
  0002C8  2f2dee0e             move.l   -$11f2(a5), -(a7)
  0002CC  3f3c0006             move.w   #$6, -(a7)
  0002D0  a93a                 _DisableItem                             ; trap $A93A
  0002D2  4efa0086             jmp      loc_035A(pc)

loc_02D6:
  0002D6  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0002DA  3f3c0004             move.w   #$4, -(a7)
  0002DE  a93a                 _DisableItem                             ; trap $A93A
  0002E0  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0002E4  3f3c0005             move.w   #$5, -(a7)
  0002E8  a93a                 _DisableItem                             ; trap $A93A
  0002EA  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0002EE  3f3c0009             move.w   #$9, -(a7)
  0002F2  a93a                 _DisableItem                             ; trap $A93A
  0002F4  2f2dee0a             move.l   -$11f6(a5), -(a7)
  0002F8  3f3c000a             move.w   #$a, -(a7)
  0002FC  a93a                 _DisableItem                             ; trap $A93A

loc_02FE:
  0002FE  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000302  3f3c0001             move.w   #$1, -(a7)
  000306  a939                 _EnableItem                              ; trap $A939

loc_0308:
  000308  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00030C  3f3c0003             move.w   #$3, -(a7)
  000310  a939                 _EnableItem                              ; trap $A939
  000312  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000316  3f3c0004             move.w   #$4, -(a7)
  00031A  a939                 _EnableItem                              ; trap $A939
  00031C  2f2dee0e             move.l   -$11f2(a5), -(a7)
  000320  3f3c0005             move.w   #$5, -(a7)
  000324  a939                 _EnableItem                              ; trap $A939
  000326  2f2dee0e             move.l   -$11f2(a5), -(a7)
  00032A  3f3c0006             move.w   #$6, -(a7)
  00032E  a939                 _EnableItem                              ; trap $A939
  000330  4efa0028             jmp      loc_035A(pc)

loc_0334:
  000334  0640ff80             addi.w   #$ff80, d0
  000338  0c400006             cmpi.w   #$6, d0
  00033C  6298                 bhi.b    loc_02D6
  00033E  e348                 lsl.w    #$1, d0
  000340  303b0006             move.w   $348(pc, d0.w), d0
  000344  4efb0002             jmp      $348(pc, d0.w)
  000348  fe78                 dc.w     $fe78
  00034A  ff14                 dc.w     $ff14
  00034C  ff22                 dc.w     $ff22
  00034E  ff30                 dc.w     $ff30
  000350  fee8                 dc.w     $fee8
  000352  fee8                 dc.w     $fee8
  000354  ff22                 dc.w     $ff22
  000356  6000ff7e             bra.w    loc_02D6

loc_035A:
  00035A  6000fdee             bra.w    loc_014A
