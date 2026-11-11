; CODE 8  (3904 bytes; first jump-table entry at A5+$0308, 7 entries)
; addresses are offsets from the start of the segment code (resource offset + 4)


JT99:
  000000  4e56ffb8             link.w   a6, #$ffb8
  000004  48ee600fffe8         movem.l  d0-d3/a5-a6, -$18(a6)
  00000A  206effe8             movea.l  -$18(a6), a0
  00000E  2d680010ffe4         move.l   $10(a0), -$1c(a6)
  000014  0cae0000000effe4     cmpi.l   #$e, -$1c(a6)
  00001C  6600000a             bne.w    loc_0028
  000020  2d7c0000000dffe4     move.l   #$d, -$1c(a6)

loc_0028:
  000028  206effe8             movea.l  -$18(a6), a0
  00002C  2d680020ffe0         move.l   $20(a0), -$20(a6)
  000032  0cae0000000effe0     cmpi.l   #$e, -$20(a6)
  00003A  6600000a             bne.w    loc_0046
  00003E  2d7c0000000dffe0     move.l   #$d, -$20(a6)

loc_0046:
  000046  102efff7             move.b   -$9(a6), d0
  00004A  4efa0264             jmp      loc_02B0(pc)

loc_004E:
  00004E  206effec             movea.l  -$14(a6), a0
  000052  43ed0982             lea.l    $982(a5), a1
  000056  2089                 move.l   a1, (a0)
  000058  4efa000c             jmp      loc_0066(pc)

loc_005C:
  00005C  206effec             movea.l  -$14(a6), a0
  000060  43ed09b2             lea.l    $9b2(a5), a1
  000064  2089                 move.l   a1, (a0)

loc_0066:
  000066  0cae00000003ffe4     cmpi.l   #$3, -$1c(a6)
  00006E  6708                 beq.b    loc_0078
  000070  0cae00000003ffe0     cmpi.l   #$3, -$20(a6)

loc_0078:
  000078  66000010             bne.w    loc_008A
  00007C  206effe8             movea.l  -$18(a6), a0
  000080  20bc00000003         move.l   #$3, (a0)
  000086  4efa000c             jmp      loc_0094(pc)

loc_008A:
  00008A  206effe8             movea.l  -$18(a6), a0
  00008E  20bc00000002         move.l   #$2, (a0)

loc_0094:
  000094  4efa02b0             jmp      loc_0346(pc)

loc_0098:
  000098  206effec             movea.l  -$14(a6), a0
  00009C  43ed09aa             lea.l    $9aa(a5), a1
  0000A0  2089                 move.l   a1, (a0)
  0000A2  206effe8             movea.l  -$18(a6), a0
  0000A6  20bc00000003         move.l   #$3, (a0)
  0000AC  4efa0298             jmp      loc_0346(pc)

loc_00B0:
  0000B0  206effec             movea.l  -$14(a6), a0
  0000B4  43ed09a2             lea.l    $9a2(a5), a1
  0000B8  2089                 move.l   a1, (a0)
  0000BA  206effe8             movea.l  -$18(a6), a0
  0000BE  20bc00000003         move.l   #$3, (a0)
  0000C4  4efa0280             jmp      loc_0346(pc)

loc_00C8:
  0000C8  206effec             movea.l  -$14(a6), a0
  0000CC  43ed066a             lea.l    $66a(a5), a1
  0000D0  2089                 move.l   a1, (a0)
  0000D2  206effe8             movea.l  -$18(a6), a0
  0000D6  20bc00000003         move.l   #$3, (a0)
  0000DC  4efa0268             jmp      loc_0346(pc)

loc_00E0:
  0000E0  206effec             movea.l  -$14(a6), a0
  0000E4  43ed065a             lea.l    $65a(a5), a1
  0000E8  2089                 move.l   a1, (a0)
  0000EA  4efa001a             jmp      loc_0106(pc)

loc_00EE:
  0000EE  206effec             movea.l  -$14(a6), a0
  0000F2  43ed0642             lea.l    $642(a5), a1
  0000F6  2089                 move.l   a1, (a0)
  0000F8  4efa000c             jmp      loc_0106(pc)

loc_00FC:
  0000FC  206effec             movea.l  -$14(a6), a0
  000100  43ed064a             lea.l    $64a(a5), a1
  000104  2089                 move.l   a1, (a0)

loc_0106:
  000106  206effe8             movea.l  -$18(a6), a0
  00010A  0ca80000000e0010     cmpi.l   #$e, $10(a0)
  000112  6608                 bne.b    loc_011C
  000114  0cae0000000dffe0     cmpi.l   #$d, -$20(a6)

loc_011C:
  00011C  6716                 beq.b    loc_0134
  00011E  206effe8             movea.l  -$18(a6), a0
  000122  0ca80000000e0020     cmpi.l   #$e, $20(a0)
  00012A  6608                 bne.b    loc_0134
  00012C  0cae0000000dffe4     cmpi.l   #$d, -$1c(a6)

loc_0134:
  000134  66000010             bne.w    loc_0146
  000138  206effe8             movea.l  -$18(a6), a0
  00013C  20bc0000000e         move.l   #$e, (a0)
  000142  4efa0054             jmp      loc_0198(pc)

loc_0146:
  000146  0cae0000000dffe4     cmpi.l   #$d, -$1c(a6)
  00014E  6608                 bne.b    loc_0158
  000150  0cae0000000dffe0     cmpi.l   #$d, -$20(a6)

loc_0158:
  000158  66000010             bne.w    loc_016A
  00015C  206effe8             movea.l  -$18(a6), a0
  000160  20bc0000000d         move.l   #$d, (a0)
  000166  4efa0030             jmp      loc_0198(pc)

loc_016A:
  00016A  0cae00000003ffe4     cmpi.l   #$3, -$1c(a6)
  000172  6708                 beq.b    loc_017C
  000174  0cae00000003ffe0     cmpi.l   #$3, -$20(a6)

loc_017C:
  00017C  66000010             bne.w    loc_018E
  000180  206effe8             movea.l  -$18(a6), a0
  000184  20bc00000003         move.l   #$3, (a0)
  00018A  4efa000c             jmp      loc_0198(pc)

loc_018E:
  00018E  206effe8             movea.l  -$18(a6), a0
  000192  20bc00000002         move.l   #$2, (a0)

loc_0198:
  000198  4efa01ac             jmp      loc_0346(pc)

loc_019C:
  00019C  206effec             movea.l  -$14(a6), a0
  0001A0  43ed0652             lea.l    $652(a5), a1
  0001A4  2089                 move.l   a1, (a0)
  0001A6  206effe8             movea.l  -$18(a6), a0
  0001AA  20bc00000003         move.l   #$3, (a0)
  0001B0  4efa0194             jmp      loc_0346(pc)

loc_01B4:
  0001B4  206effec             movea.l  -$14(a6), a0
  0001B8  43ed0662             lea.l    $662(a5), a1
  0001BC  2089                 move.l   a1, (a0)
  0001BE  206effe8             movea.l  -$18(a6), a0
  0001C2  20bc00000002         move.l   #$2, (a0)
  0001C8  4efa017c             jmp      loc_0346(pc)

loc_01CC:
  0001CC  206effec             movea.l  -$14(a6), a0
  0001D0  43ed099a             lea.l    $99a(a5), a1
  0001D4  2089                 move.l   a1, (a0)
  0001D6  206effe8             movea.l  -$18(a6), a0
  0001DA  20bc00000003         move.l   #$3, (a0)
  0001E0  4efa0164             jmp      loc_0346(pc)

loc_01E4:
  0001E4  206effec             movea.l  -$14(a6), a0
  0001E8  43ed09ba             lea.l    $9ba(a5), a1
  0001EC  2089                 move.l   a1, (a0)
  0001EE  4efa007c             jmp      loc_026C(pc)

loc_01F2:
  0001F2  206effec             movea.l  -$14(a6), a0
  0001F6  43ed09c2             lea.l    $9c2(a5), a1
  0001FA  2089                 move.l   a1, (a0)
  0001FC  4efa006e             jmp      loc_026C(pc)

loc_0200:
  000200  206effec             movea.l  -$14(a6), a0
  000204  43ed09da             lea.l    $9da(a5), a1
  000208  2089                 move.l   a1, (a0)
  00020A  4efa0060             jmp      loc_026C(pc)

loc_020E:
  00020E  206effec             movea.l  -$14(a6), a0
  000212  43ed06e2             lea.l    $6e2(a5), a1
  000216  2089                 move.l   a1, (a0)
  000218  4efa0052             jmp      loc_026C(pc)

loc_021C:
  00021C  206effec             movea.l  -$14(a6), a0
  000220  43ed09d2             lea.l    $9d2(a5), a1
  000224  2089                 move.l   a1, (a0)
  000226  4efa0044             jmp      loc_026C(pc)

loc_022A:
  00022A  206effec             movea.l  -$14(a6), a0
  00022E  43ed09ca             lea.l    $9ca(a5), a1
  000232  2089                 move.l   a1, (a0)
  000234  4efa0036             jmp      loc_026C(pc)

loc_0238:
  000238  206effec             movea.l  -$14(a6), a0
  00023C  43ed06fa             lea.l    $6fa(a5), a1
  000240  2089                 move.l   a1, (a0)
  000242  4efa0028             jmp      loc_026C(pc)

loc_0246:
  000246  206effec             movea.l  -$14(a6), a0
  00024A  43ed06ea             lea.l    $6ea(a5), a1
  00024E  2089                 move.l   a1, (a0)
  000250  4efa001a             jmp      loc_026C(pc)

loc_0254:
  000254  206effec             movea.l  -$14(a6), a0
  000258  43ed06f2             lea.l    $6f2(a5), a1
  00025C  2089                 move.l   a1, (a0)
  00025E  4efa000c             jmp      loc_026C(pc)

loc_0262:
  000262  206effec             movea.l  -$14(a6), a0
  000266  43ed06d2             lea.l    $6d2(a5), a1
  00026A  2089                 move.l   a1, (a0)

loc_026C:
  00026C  206effe8             movea.l  -$18(a6), a0
  000270  0ca80000000e0010     cmpi.l   #$e, $10(a0)
  000278  670c                 beq.b    loc_0286
  00027A  206effe8             movea.l  -$18(a6), a0
  00027E  0ca80000000e0020     cmpi.l   #$e, $20(a0)

loc_0286:
  000286  66000010             bne.w    loc_0298
  00028A  206effe8             movea.l  -$18(a6), a0
  00028E  20bc0000000e         move.l   #$e, (a0)
  000294  4efa000c             jmp      loc_02A2(pc)

loc_0298:
  000298  206effe8             movea.l  -$18(a6), a0
  00029C  20bc0000000d         move.l   #$d, (a0)

loc_02A2:
  0002A2  4efa00a2             jmp      loc_0346(pc)

loc_02A6:
  0002A6  7006                 moveq    #$6, d0

loc_02A8:
  0002A8  4e5e                 unlk     a6
  0002AA  4e75                 rts
  0002AC  4efa0098             jmp      loc_0346(pc)

loc_02B0:
  0002B0  024000ff             andi.w   #$ff, d0
  0002B4  0640ffdf             addi.w   #$ffdf, d0
  0002B8  6700fefa             beq.w    loc_01B4
  0002BC  04400009             subi.w   #$9, d0
  0002C0  6700fe06             beq.w    loc_00C8
  0002C4  5340                 subq.w   #$1, d0
  0002C6  6700fd86             beq.w    loc_004E
  0002CA  5540                 subq.w   #$2, d0
  0002CC  6700fd8e             beq.w    loc_005C
  0002D0  0440000f             subi.w   #$f, d0
  0002D4  6700ff2a             beq.w    loc_0200
  0002D8  5340                 subq.w   #$1, d0
  0002DA  6700ff08             beq.w    loc_01E4
  0002DE  5340                 subq.w   #$1, d0
  0002E0  6700ff3a             beq.w    loc_021C
  0002E4  0440003e             subi.w   #$3e, d0
  0002E8  6700fdf6             beq.w    loc_00E0
  0002EC  04400026             subi.w   #$26, d0
  0002F0  6700ff1c             beq.w    loc_020E
  0002F4  5540                 subq.w   #$2, d0
  0002F6  6700ff32             beq.w    loc_022A
  0002FA  5340                 subq.w   #$1, d0
  0002FC  6700fef4             beq.w    loc_01F2
  000300  5540                 subq.w   #$2, d0
  000302  6700fdea             beq.w    loc_00EE
  000306  5d40                 subq.w   #$6, d0
  000308  6700fda6             beq.w    loc_00B0
  00030C  04400009             subi.w   #$9, d0
  000310  6700fdea             beq.w    loc_00FC
  000314  5540                 subq.w   #$2, d0
  000316  6700fe84             beq.w    loc_019C
  00031A  5740                 subq.w   #$3, d0
  00031C  6700ff1a             beq.w    loc_0238
  000320  5340                 subq.w   #$1, d0
  000322  6700ff22             beq.w    loc_0246
  000326  5740                 subq.w   #$3, d0
  000328  6700fea2             beq.w    loc_01CC
  00032C  04400011             subi.w   #$11, d0
  000330  6700fd66             beq.w    loc_0098
  000334  04400011             subi.w   #$11, d0
  000338  6700ff1a             beq.w    loc_0254
  00033C  5340                 subq.w   #$1, d0
  00033E  6700ff22             beq.w    loc_0262
  000342  6000ff62             bra.w    loc_02A6

loc_0346:
  000346  206effe8             movea.l  -$18(a6), a0
  00034A  43edfba2             lea.l    -$45e(a5), a1
  00034E  d3d0                 adda.l   (a0), a1
  000350  206efff0             movea.l  -$10(a6), a0
  000354  1011                 move.b   (a1), d0
  000356  4880                 ext.w    d0
  000358  48c0                 ext.l    d0
  00035A  2080                 move.l   d0, (a0)
  00035C  4280                 clr.l    d0
  00035E  6000ff48             bra.w    loc_02A8

JT95:
  000362  4e56ffc8             link.w   a6, #$ffc8
  000366  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00036C  102efff7             move.b   -$9(a6), d0
  000370  4efa00dc             jmp      loc_044E(pc)

loc_0374:
  000374  49ed0722             lea.l    $722(a5), a4
  000378  4efa0186             jmp      loc_0500(pc)

loc_037C:
  00037C  49ed0692             lea.l    $692(a5), a4
  000380  4efa017e             jmp      loc_0500(pc)

loc_0384:
  000384  49ed06b2             lea.l    $6b2(a5), a4
  000388  4efa0176             jmp      loc_0500(pc)

loc_038C:
  00038C  49ed0682             lea.l    $682(a5), a4
  000390  4efa016e             jmp      loc_0500(pc)

loc_0394:
  000394  49ed069a             lea.l    $69a(a5), a4
  000398  4efa0166             jmp      loc_0500(pc)

loc_039C:
  00039C  49ed06aa             lea.l    $6aa(a5), a4
  0003A0  4efa015e             jmp      loc_0500(pc)

loc_03A4:
  0003A4  49ed05fa             lea.l    $5fa(a5), a4
  0003A8  4efa0156             jmp      loc_0500(pc)

loc_03AC:
  0003AC  49ed06a2             lea.l    $6a2(a5), a4
  0003B0  4efa014e             jmp      loc_0500(pc)

loc_03B4:
  0003B4  49ed06ba             lea.l    $6ba(a5), a4
  0003B8  4efa0146             jmp      loc_0500(pc)

loc_03BC:
  0003BC  49ed06da             lea.l    $6da(a5), a4
  0003C0  4efa013e             jmp      loc_0500(pc)

loc_03C4:
  0003C4  49ed067a             lea.l    $67a(a5), a4
  0003C8  4efa0136             jmp      loc_0500(pc)

loc_03CC:
  0003CC  49ed0a22             lea.l    $a22(a5), a4
  0003D0  4efa012e             jmp      loc_0500(pc)

loc_03D4:
  0003D4  49ed06c2             lea.l    $6c2(a5), a4
  0003D8  4efa0126             jmp      loc_0500(pc)

loc_03DC:
  0003DC  49ed05d2             lea.l    $5d2(a5), a4
  0003E0  4efa011e             jmp      loc_0500(pc)

loc_03E4:
  0003E4  49ed05da             lea.l    $5da(a5), a4
  0003E8  4efa0116             jmp      loc_0500(pc)

loc_03EC:
  0003EC  49ed068a             lea.l    $68a(a5), a4
  0003F0  4efa010e             jmp      loc_0500(pc)

loc_03F4:
  0003F4  49ed06ca             lea.l    $6ca(a5), a4
  0003F8  4efa0106             jmp      loc_0500(pc)

loc_03FC:
  0003FC  49ed0672             lea.l    $672(a5), a4
  000400  4efa00fe             jmp      loc_0500(pc)

loc_0404:
  000404  49ed0632             lea.l    $632(a5), a4
  000408  4efa00f6             jmp      loc_0500(pc)

loc_040C:
  00040C  49ed0612             lea.l    $612(a5), a4
  000410  4efa00ee             jmp      loc_0500(pc)

loc_0414:
  000414  49ed0622             lea.l    $622(a5), a4
  000418  4efa00e6             jmp      loc_0500(pc)

loc_041C:
  00041C  49ed09e2             lea.l    $9e2(a5), a4
  000420  4efa00de             jmp      loc_0500(pc)

loc_0424:
  000424  49ed09ea             lea.l    $9ea(a5), a4
  000428  4efa00d6             jmp      loc_0500(pc)

loc_042C:
  00042C  49ed05f2             lea.l    $5f2(a5), a4
  000430  4efa00ce             jmp      loc_0500(pc)

loc_0434:
  000434  49ed060a             lea.l    $60a(a5), a4
  000438  4efa00c6             jmp      loc_0500(pc)

loc_043C:
  00043C  49ed062a             lea.l    $62a(a5), a4
  000440  4efa00be             jmp      loc_0500(pc)

loc_0444:
  000444  700c                 moveq    #$c, d0

loc_0446:
  000446  4e5e                 unlk     a6
  000448  4e75                 rts
  00044A  4efa00b4             jmp      loc_0500(pc)

loc_044E:
  00044E  024000ff             andi.w   #$ff, d0
  000452  0640ffdf             addi.w   #$ffdf, d0
  000456  6700ff34             beq.w    loc_038C
  00045A  04400009             subi.w   #$9, d0
  00045E  6700ff34             beq.w    loc_0394
  000462  5340                 subq.w   #$1, d0
  000464  6700ff36             beq.w    loc_039C
  000468  5340                 subq.w   #$1, d0
  00046A  6700ff38             beq.w    loc_03A4
  00046E  5340                 subq.w   #$1, d0
  000470  6700ff0a             beq.w    loc_037C
  000474  04400012             subi.w   #$12, d0
  000478  6700ff32             beq.w    loc_03AC
  00047C  0440003d             subi.w   #$3d, d0
  000480  6700ff32             beq.w    loc_03B4
  000484  5540                 subq.w   #$2, d0
  000486  6700ff34             beq.w    loc_03BC
  00048A  04400029             subi.w   #$29, d0
  00048E  6700ff34             beq.w    loc_03C4
  000492  5340                 subq.w   #$1, d0
  000494  6700ff36             beq.w    loc_03CC
  000498  5b40                 subq.w   #$5, d0
  00049A  6700ff38             beq.w    loc_03D4
  00049E  5940                 subq.w   #$4, d0
  0004A0  6700ff3a             beq.w    loc_03DC
  0004A4  5540                 subq.w   #$2, d0
  0004A6  6700ff3c             beq.w    loc_03E4
  0004AA  5740                 subq.w   #$3, d0
  0004AC  6700ff3e             beq.w    loc_03EC
  0004B0  5540                 subq.w   #$2, d0
  0004B2  6700ff40             beq.w    loc_03F4
  0004B6  5f40                 subq.w   #$7, d0
  0004B8  6700feca             beq.w    loc_0384
  0004BC  04400011             subi.w   #$11, d0
  0004C0  6700ff3a             beq.w    loc_03FC
  0004C4  5740                 subq.w   #$3, d0
  0004C6  6700ff6c             beq.w    loc_0434
  0004CA  5340                 subq.w   #$1, d0
  0004CC  6700fea6             beq.w    loc_0374
  0004D0  5340                 subq.w   #$1, d0
  0004D2  6700ff30             beq.w    loc_0404
  0004D6  5340                 subq.w   #$1, d0
  0004D8  6700ff32             beq.w    loc_040C
  0004DC  04400013             subi.w   #$13, d0
  0004E0  6700ff32             beq.w    loc_0414
  0004E4  5940                 subq.w   #$4, d0
  0004E6  6700ff34             beq.w    loc_041C
  0004EA  5340                 subq.w   #$1, d0
  0004EC  6700ff36             beq.w    loc_0424
  0004F0  5940                 subq.w   #$4, d0
  0004F2  6700ff48             beq.w    loc_043C
  0004F6  5b40                 subq.w   #$5, d0
  0004F8  6700ff32             beq.w    loc_042C
  0004FC  6000ff46             bra.w    loc_0444

loc_0500:
  000500  2f0c                 move.l   a4, -(a7)
  000502  206effc4             movea.l  -$3c(a6), a0
  000506  4e90                 jsr      (a0)
  000508  285f                 movea.l  (a7)+, a4
  00050A  2d40fff0             move.l   d0, -$10(a6)
  00050E  2f0c                 move.l   a4, -(a7)
  000510  2f2effc4             move.l   -$3c(a6), -(a7)
  000514  a9f1                 _UnloadSeg                               ; trap $A9F1
  000516  285f                 movea.l  (a7)+, a4
  000518  202efff0             move.l   -$10(a6), d0
  00051C  6000ff28             bra.w    loc_0446

JT93:
  000520  4e56ffc8             link.w   a6, #$ffc8
  000524  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00052A  102efff7             move.b   -$9(a6), d0
  00052E  024000ff             andi.w   #$ff, d0
  000532  41edfbb2             lea.l    -$44e(a5), a0
  000536  02800000ffff         andi.l   #$ffff, d0
  00053C  e388                 lsl.l    #$1, d0
  00053E  d1c0                 adda.l   d0, a0
  000540  3010                 move.w   (a0), d0
  000542  02400040             andi.w   #$40, d0
  000546  4a40                 tst.w    d0
  000548  67000018             beq.w    loc_0562
  00054C  2f0c                 move.l   a4, -(a7)
  00054E  102efff7             move.b   -$9(a6), d0
  000552  0280000000ff         andi.l   #$ff, d0
  000558  4eba0126             jsr      JT97(pc)
  00055C  285f                 movea.l  (a7)+, a4

loc_055E:
  00055E  4e5e                 unlk     a6
  000560  4e75                 rts

loc_0562:
  000562  102efff7             move.b   -$9(a6), d0
  000566  4efa008c             jmp      loc_05F4(pc)

loc_056A:
  00056A  49ed0a02             lea.l    $a02(a5), a4
  00056E  4efa00f0             jmp      loc_0660(pc)

loc_0572:
  000572  49ed09fa             lea.l    $9fa(a5), a4
  000576  4efa00e8             jmp      loc_0660(pc)

loc_057A:
  00057A  49ed0a12             lea.l    $a12(a5), a4
  00057E  4efa00e0             jmp      loc_0660(pc)

loc_0582:
  000582  49ed0a0a             lea.l    $a0a(a5), a4
  000586  4efa00d8             jmp      loc_0660(pc)

loc_058A:
  00058A  49ed0a2a             lea.l    $a2a(a5), a4
  00058E  4efa00d0             jmp      loc_0660(pc)

loc_0592:
  000592  49ed09f2             lea.l    $9f2(a5), a4
  000596  4efa00c8             jmp      loc_0660(pc)

loc_059A:
  00059A  49ed098a             lea.l    $98a(a5), a4
  00059E  4efa00c0             jmp      loc_0660(pc)

loc_05A2:
  0005A2  49ed061a             lea.l    $61a(a5), a4
  0005A6  4efa00b8             jmp      loc_0660(pc)

loc_05AA:
  0005AA  49ed0602             lea.l    $602(a5), a4
  0005AE  4efa00b0             jmp      loc_0660(pc)

loc_05B2:
  0005B2  49ed0992             lea.l    $992(a5), a4
  0005B6  4efa00a8             jmp      loc_0660(pc)

loc_05BA:
  0005BA  49ed0a1a             lea.l    $a1a(a5), a4
  0005BE  4efa00a0             jmp      loc_0660(pc)

loc_05C2:
  0005C2  49ed063a             lea.l    $63a(a5), a4
  0005C6  4efa0098             jmp      loc_0660(pc)

loc_05CA:
  0005CA  49ed05ea             lea.l    $5ea(a5), a4
  0005CE  4efa0090             jmp      loc_0660(pc)

loc_05D2:
  0005D2  49ed05e2             lea.l    $5e2(a5), a4
  0005D6  4efa0088             jmp      loc_0660(pc)

loc_05DA:
  0005DA  49ed071a             lea.l    $71a(a5), a4
  0005DE  4efa0080             jmp      loc_0660(pc)

loc_05E2:
  0005E2  49ed072a             lea.l    $72a(a5), a4
  0005E6  4efa0078             jmp      loc_0660(pc)

loc_05EA:
  0005EA  7006                 moveq    #$6, d0
  0005EC  6000ff70             bra.w    loc_055E
  0005F0  4efa006e             jmp      loc_0660(pc)

loc_05F4:
  0005F4  024000ff             andi.w   #$ff, d0
  0005F8  0640ffd4             addi.w   #$ffd4, d0
  0005FC  6700ff7c             beq.w    loc_057A
  000600  5740                 subq.w   #$3, d0
  000602  6700ff66             beq.w    loc_056A
  000606  0440000c             subi.w   #$c, d0
  00060A  67d6                 beq.b    loc_05E2
  00060C  04400020             subi.w   #$20, d0
  000610  67c8                 beq.b    loc_05DA
  000612  5340                 subq.w   #$1, d0
  000614  6700ff5c             beq.w    loc_0572
  000618  0440004c             subi.w   #$4c, d0
  00061C  6700ff6c             beq.w    loc_058A
  000620  5740                 subq.w   #$3, d0
  000622  6700ff6e             beq.w    loc_0592
  000626  5340                 subq.w   #$1, d0
  000628  6788                 beq.b    loc_05B2
  00062A  5140                 subq.w   #$8, d0
  00062C  6700ff6c             beq.w    loc_059A
  000630  5d40                 subq.w   #$6, d0
  000632  6700ff6e             beq.w    loc_05A2
  000636  04400019             subi.w   #$19, d0
  00063A  6796                 beq.b    loc_05D2
  00063C  5540                 subq.w   #$2, d0
  00063E  6700ff6a             beq.w    loc_05AA
  000642  04400014             subi.w   #$14, d0
  000646  6700ff72             beq.w    loc_05BA
  00064A  0440000d             subi.w   #$d, d0
  00064E  6700ff72             beq.w    loc_05C2
  000652  5340                 subq.w   #$1, d0
  000654  6700ff74             beq.w    loc_05CA
  000658  5340                 subq.w   #$1, d0
  00065A  6700ff26             beq.w    loc_0582
  00065E  608a                 bra.b    loc_05EA

loc_0660:
  000660  2f0c                 move.l   a4, -(a7)
  000662  206effc4             movea.l  -$3c(a6), a0
  000666  4e90                 jsr      (a0)
  000668  285f                 movea.l  (a7)+, a4
  00066A  2d40fff0             move.l   d0, -$10(a6)
  00066E  2f0c                 move.l   a4, -(a7)
  000670  2f2effc4             move.l   -$3c(a6), -(a7)
  000674  a9f1                 _UnloadSeg                               ; trap $A9F1
  000676  285f                 movea.l  (a7)+, a4
  000678  202efff0             move.l   -$10(a6), d0
  00067C  6000fee0             bra.w    loc_055E

JT97:
  000680  4e56ff5c             link.w   a6, #$ff5c
  000684  48ee6001fff4         movem.l  d0/a5-a6, -$c(a6)
  00068A  486effbc             pea.l    -$44(a6)
  00068E  201f                 move.l   (a7)+, d0
  000690  4281                 clr.l    d1
  000692  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  000696  2d40ff9c             move.l   d0, -$64(a6)
  00069A  2e2eff9c             move.l   -$64(a6), d7
  00069E  6700000a             beq.w    loc_06AA
  0006A2  202eff9c             move.l   -$64(a6), d0

loc_06A6:
  0006A6  4e5e                 unlk     a6
  0006A8  4e75                 rts

loc_06AA:
  0006AA  486effb8             pea.l    -$48(a6)
  0006AE  201f                 move.l   (a7)+, d0
  0006B0  7201                 moveq    #$1, d1
  0006B2  4ead0222             jsr      $222(a5)                        ; -> CODE 5 JT64
  0006B6  2d40ff9c             move.l   d0, -$64(a6)
  0006BA  2e2eff9c             move.l   -$64(a6), d7
  0006BE  67000008             beq.w    loc_06C8
  0006C2  202eff9c             move.l   -$64(a6), d0
  0006C6  60de                 bra.b    loc_06A6

loc_06C8:
  0006C8  206effbc             movea.l  -$44(a6), a0
  0006CC  a029                 _HLock                                   ; trap $A029
  0006CE  206effb8             movea.l  -$48(a6), a0
  0006D2  a029                 _HLock                                   ; trap $A029
  0006D4  206effbc             movea.l  -$44(a6), a0
  0006D8  2d50ffa8             move.l   (a0), -$58(a6)
  0006DC  206effb8             movea.l  -$48(a6), a0
  0006E0  2d50ffa4             move.l   (a0), -$5c(a6)
  0006E4  206effa8             movea.l  -$58(a6), a0
  0006E8  1028000c             move.b   $c(a0), d0
  0006EC  4efa0020             jmp      loc_070E(pc)

loc_06F0:
  0006F0  206effa4             movea.l  -$5c(a6), a0
  0006F4  0c280001000c         cmpi.b   #$1, $c(a0)
  0006FA  67000006             beq.w    loc_0702
  0006FE  700c                 moveq    #$c, d0
  000700  60a4                 bra.b    loc_06A6

loc_0702:
  000702  4efa0022             jmp      loc_0726(pc)

loc_0706:
  000706  700c                 moveq    #$c, d0
  000708  609c                 bra.b    loc_06A6
  00070A  4efa001a             jmp      loc_0726(pc)

loc_070E:
  00070E  0c000001             cmpi.b   #$1, d0
  000712  67dc                 beq.b    loc_06F0
  000714  0c000006             cmpi.b   #$6, d0
  000718  67ec                 beq.b    loc_0706
  00071A  0c000008             cmpi.b   #$8, d0
  00071E  67e6                 beq.b    loc_0706
  000720  0c000009             cmpi.b   #$9, d0
  000724  67e0                 beq.b    loc_0706

loc_0726:
  000726  206effa8             movea.l  -$58(a6), a0
  00072A  1028000d             move.b   $d(a0), d0
  00072E  0280000000ff         andi.l   #$ff, d0
  000734  2d40ff98             move.l   d0, -$68(a6)
  000738  2e2eff98             move.l   -$68(a6), d7
  00073C  6708                 beq.b    loc_0746
  00073E  206effa4             movea.l  -$5c(a6), a0
  000742  1e28000d             move.b   $d(a0), d7

loc_0746:
  000746  6700005e             beq.w    loc_07A6
  00074A  206effa4             movea.l  -$5c(a6), a0
  00074E  1028000d             move.b   $d(a0), d0
  000752  0280000000ff         andi.l   #$ff, d0
  000758  b0aeff98             cmp.l    -$68(a6), d0
  00075C  67000008             beq.w    loc_0766
  000760  7008                 moveq    #$8, d0
  000762  6000ff42             bra.w    loc_06A6

loc_0766:
  000766  42aeff94             clr.l    -$6c(a6)

loc_076A:
  00076A  202eff94             move.l   -$6c(a6), d0
  00076E  b0aeff98             cmp.l    -$68(a6), d0
  000772  6c000032             bge.w    loc_07A6
  000776  206effa8             movea.l  -$58(a6), a0
  00077A  202eff94             move.l   -$6c(a6), d0
  00077E  e588                 lsl.l    #$2, d0
  000780  d1c0                 adda.l   d0, a0
  000782  226effa4             movea.l  -$5c(a6), a1
  000786  202eff94             move.l   -$6c(a6), d0
  00078A  e588                 lsl.l    #$2, d0
  00078C  d3c0                 adda.l   d0, a1
  00078E  20280010             move.l   $10(a0), d0
  000792  b0a90010             cmp.l    $10(a1), d0
  000796  67000008             beq.w    loc_07A0
  00079A  7009                 moveq    #$9, d0
  00079C  6000ff08             bra.w    loc_06A6

loc_07A0:
  0007A0  52aeff94             addq.l   #$1, -$6c(a6)
  0007A4  60c4                 bra.b    loc_076A

loc_07A6:
  0007A6  206effa8             movea.l  -$58(a6), a0
  0007AA  1028000c             move.b   $c(a0), d0
  0007AE  0280000000ff         andi.l   #$ff, d0
  0007B4  2d40ffd0             move.l   d0, -$30(a6)
  0007B8  206effa4             movea.l  -$5c(a6), a0
  0007BC  1028000c             move.b   $c(a0), d0
  0007C0  0280000000ff         andi.l   #$ff, d0
  0007C6  2d40ffe0             move.l   d0, -$20(a6)
  0007CA  206effa8             movea.l  -$58(a6), a0
  0007CE  1e28000d             move.b   $d(a0), d7
  0007D2  66000052             bne.w    loc_0826
  0007D6  202effb8             move.l   -$48(a6), d0
  0007DA  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  0007DE  2d40fff0             move.l   d0, -$10(a6)
  0007E2  42aeffdc             clr.l    -$24(a6)
  0007E6  2d7c00000001ffec     move.l   #$1, -$14(a6)
  0007EE  206effa4             movea.l  -$5c(a6), a0
  0007F2  1028000d             move.b   $d(a0), d0
  0007F6  0280000000ff         andi.l   #$ff, d0
  0007FC  2d40ff98             move.l   d0, -$68(a6)
  000800  2e2eff98             move.l   -$68(a6), d7
  000804  6716                 beq.b    loc_081C
  000806  206effb8             movea.l  -$48(a6), a0
  00080A  2050                 movea.l  (a0), a0
  00080C  202eff98             move.l   -$68(a6), d0
  000810  5380                 subq.l   #$1, d0
  000812  e588                 lsl.l    #$2, d0
  000814  d1c0                 adda.l   d0, a0
  000816  20280010             move.l   $10(a0), d0
  00081A  6002                 bra.b    loc_081E

loc_081C:
  00081C  7001                 moveq    #$1, d0

loc_081E:
  00081E  2b40edcc             move.l   d0, -$1234(a5)
  000822  4efa0096             jmp      loc_08BA(pc)

loc_0826:
  000826  206effa4             movea.l  -$5c(a6), a0
  00082A  1e28000d             move.b   $d(a0), d7
  00082E  66000046             bne.w    loc_0876
  000832  202effbc             move.l   -$44(a6), d0
  000836  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00083A  2d40fff0             move.l   d0, -$10(a6)
  00083E  2d7c00000001ffdc     move.l   #$1, -$24(a6)
  000846  42aeffec             clr.l    -$14(a6)
  00084A  206effa8             movea.l  -$58(a6), a0
  00084E  1028000d             move.b   $d(a0), d0
  000852  0280000000ff         andi.l   #$ff, d0
  000858  2d40ff98             move.l   d0, -$68(a6)
  00085C  206effb8             movea.l  -$48(a6), a0
  000860  2050                 movea.l  (a0), a0
  000862  202eff98             move.l   -$68(a6), d0
  000866  5380                 subq.l   #$1, d0
  000868  e588                 lsl.l    #$2, d0
  00086A  d1c0                 adda.l   d0, a0
  00086C  2b680010edcc         move.l   $10(a0), -$1234(a5)
  000872  4efa0046             jmp      loc_08BA(pc)

loc_0876:
  000876  202effbc             move.l   -$44(a6), d0
  00087A  4ead021a             jsr      $21a(a5)                        ; -> CODE 5 JT63
  00087E  2d40fff0             move.l   d0, -$10(a6)
  000882  2d7c00000001ffec     move.l   #$1, -$14(a6)
  00088A  2d7c00000001ffdc     move.l   #$1, -$24(a6)
  000892  206effa8             movea.l  -$58(a6), a0
  000896  1028000d             move.b   $d(a0), d0
  00089A  0280000000ff         andi.l   #$ff, d0
  0008A0  2d40ff98             move.l   d0, -$68(a6)
  0008A4  206effbc             movea.l  -$44(a6), a0
  0008A8  2050                 movea.l  (a0), a0
  0008AA  202eff98             move.l   -$68(a6), d0
  0008AE  5380                 subq.l   #$1, d0
  0008B0  e588                 lsl.l    #$2, d0
  0008B2  d1c0                 adda.l   d0, a0
  0008B4  2b680010edcc         move.l   $10(a0), -$1234(a5)

loc_08BA:
  0008BA  206effbc             movea.l  -$44(a6), a0
  0008BE  a02a                 _HUnlock                                 ; trap $A02A
  0008C0  206effb8             movea.l  -$48(a6), a0
  0008C4  a02a                 _HUnlock                                 ; trap $A02A
  0008C6  2d6effbcffb0         move.l   -$44(a6), -$50(a6)
  0008CC  2d6effb8ffac         move.l   -$48(a6), -$54(a6)
  0008D2  0cae00000004ffd0     cmpi.l   #$4, -$30(a6)
  0008DA  6708                 beq.b    loc_08E4
  0008DC  0cae0000000cffd0     cmpi.l   #$c, -$30(a6)

loc_08E4:
  0008E4  66000028             bne.w    loc_090E
  0008E8  486effbc             pea.l    -$44(a6)
  0008EC  201f                 move.l   (a7)+, d0
  0008EE  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  0008F2  2d40ff9c             move.l   d0, -$64(a6)
  0008F6  2e2eff9c             move.l   -$64(a6), d7
  0008FA  6700000a             beq.w    loc_0906
  0008FE  202eff9c             move.l   -$64(a6), d0
  000902  6000fda2             bra.w    loc_06A6

loc_0906:
  000906  2d7c0000000dffd0     move.l   #$d, -$30(a6)

loc_090E:
  00090E  0cae00000004ffe0     cmpi.l   #$4, -$20(a6)
  000916  6708                 beq.b    loc_0920
  000918  0cae0000000cffe0     cmpi.l   #$c, -$20(a6)

loc_0920:
  000920  66000024             bne.w    loc_0946
  000924  486effb8             pea.l    -$48(a6)
  000928  201f                 move.l   (a7)+, d0
  00092A  4ead0592             jsr      $592(a5)                        ; -> CODE 16 JT174
  00092E  2d40ff9c             move.l   d0, -$64(a6)
  000932  2e2eff9c             move.l   -$64(a6), d7
  000936  67000006             beq.w    loc_093E
  00093A  4efa01bc             jmp      loc_0AF8(pc)

loc_093E:
  00093E  2d7c0000000dffe0     move.l   #$d, -$20(a6)

loc_0946:
  000946  162efff7             move.b   -$9(a6), d3
  00094A  0283000000ff         andi.l   #$ff, d3
  000950  486effc0             pea.l    -$40(a6)
  000954  201f                 move.l   (a7)+, d0
  000956  486eff84             pea.l    -$7c(a6)
  00095A  221f                 move.l   (a7)+, d1
  00095C  486eff94             pea.l    -$6c(a6)
  000960  241f                 move.l   (a7)+, d2
  000962  4ebaf69c             jsr      JT99(pc)
  000966  2d40ff9c             move.l   d0, -$64(a6)
  00096A  2e2eff9c             move.l   -$64(a6), d7
  00096E  67000006             beq.w    loc_0976
  000972  4efa0184             jmp      loc_0AF8(pc)

loc_0976:
  000976  486effb4             pea.l    -$4c(a6)
  00097A  201f                 move.l   (a7)+, d0
  00097C  4281                 clr.l    d1
  00097E  242effc0             move.l   -$40(a6), d2
  000982  262eff98             move.l   -$68(a6), d3
  000986  282efff0             move.l   -$10(a6), d4
  00098A  4ead0292             jsr      $292(a5)                        ; -> CODE 5 JT78
  00098E  2d40ff9c             move.l   d0, -$64(a6)
  000992  2e2eff9c             move.l   -$64(a6), d7
  000996  67000006             beq.w    loc_099E
  00099A  4efa015c             jmp      loc_0AF8(pc)

loc_099E:
  00099E  206effb4             movea.l  -$4c(a6), a0
  0009A2  a029                 _HLock                                   ; trap $A029
  0009A4  206effbc             movea.l  -$44(a6), a0
  0009A8  a029                 _HLock                                   ; trap $A029
  0009AA  206effb8             movea.l  -$48(a6), a0
  0009AE  a029                 _HLock                                   ; trap $A029
  0009B0  206effbc             movea.l  -$44(a6), a0
  0009B4  2d50ffa8             move.l   (a0), -$58(a6)
  0009B8  206effb8             movea.l  -$48(a6), a0
  0009BC  2d50ffa4             move.l   (a0), -$5c(a6)
  0009C0  206effb4             movea.l  -$4c(a6), a0
  0009C4  2d50ffa0             move.l   (a0), -$60(a6)
  0009C8  206effa8             movea.l  -$58(a6), a0
  0009CC  1e28000d             move.b   $d(a0), d7
  0009D0  6600003a             bne.w    loc_0A0C
  0009D4  42aeff9c             clr.l    -$64(a6)

loc_09D8:
  0009D8  202eff9c             move.l   -$64(a6), d0
  0009DC  b0aeff98             cmp.l    -$68(a6), d0
  0009E0  6c000026             bge.w    loc_0A08
  0009E4  206effa4             movea.l  -$5c(a6), a0
  0009E8  202eff9c             move.l   -$64(a6), d0
  0009EC  e588                 lsl.l    #$2, d0
  0009EE  d1c0                 adda.l   d0, a0
  0009F0  226effa0             movea.l  -$60(a6), a1
  0009F4  202eff9c             move.l   -$64(a6), d0
  0009F8  e588                 lsl.l    #$2, d0
  0009FA  d3c0                 adda.l   d0, a1
  0009FC  236800100010         move.l   $10(a0), $10(a1)
  000A02  52aeff9c             addq.l   #$1, -$64(a6)
  000A06  60d0                 bra.b    loc_09D8

loc_0A08:
  000A08  4efa0036             jmp      loc_0A40(pc)

loc_0A0C:
  000A0C  42aeff9c             clr.l    -$64(a6)

loc_0A10:
  000A10  202eff9c             move.l   -$64(a6), d0
  000A14  b0aeff98             cmp.l    -$68(a6), d0
  000A18  6c000026             bge.w    loc_0A40
  000A1C  206effa8             movea.l  -$58(a6), a0
  000A20  202eff9c             move.l   -$64(a6), d0
  000A24  e588                 lsl.l    #$2, d0
  000A26  d1c0                 adda.l   d0, a0
  000A28  226effa0             movea.l  -$60(a6), a1
  000A2C  202eff9c             move.l   -$64(a6), d0
  000A30  e588                 lsl.l    #$2, d0
  000A32  d3c0                 adda.l   d0, a1
  000A34  236800100010         move.l   $10(a0), $10(a1)
  000A3A  52aeff9c             addq.l   #$1, -$64(a6)
  000A3E  60d0                 bra.b    loc_0A10

loc_0A40:
  000A40  206effa8             movea.l  -$58(a6), a0
  000A44  226effa8             movea.l  -$58(a6), a1
  000A48  1029000d             move.b   $d(a1), d0
  000A4C  e508                 lsl.b    #$2, d0
  000A4E  024000ff             andi.w   #$ff, d0
  000A52  02800000ffff         andi.l   #$ffff, d0
  000A58  d1c0                 adda.l   d0, a0
  000A5A  d1fc00000010         adda.l   #$10, a0
  000A60  2d48ffd4             move.l   a0, -$2c(a6)
  000A64  206effa4             movea.l  -$5c(a6), a0
  000A68  226effa4             movea.l  -$5c(a6), a1
  000A6C  1029000d             move.b   $d(a1), d0
  000A70  e508                 lsl.b    #$2, d0
  000A72  024000ff             andi.w   #$ff, d0
  000A76  02800000ffff         andi.l   #$ffff, d0
  000A7C  d1c0                 adda.l   d0, a0
  000A7E  d1fc00000010         adda.l   #$10, a0
  000A84  2d48ffe4             move.l   a0, -$1c(a6)
  000A88  206effa0             movea.l  -$60(a6), a0
  000A8C  226effa0             movea.l  -$60(a6), a1
  000A90  1029000d             move.b   $d(a1), d0
  000A94  e508                 lsl.b    #$2, d0
  000A96  024000ff             andi.w   #$ff, d0
  000A9A  02800000ffff         andi.l   #$ffff, d0
  000AA0  d1c0                 adda.l   d0, a0
  000AA2  d1fc00000010         adda.l   #$10, a0
  000AA8  2d48ffc4             move.l   a0, -$3c(a6)
  000AAC  42aeffe8             clr.l    -$18(a6)
  000AB0  42aeffd8             clr.l    -$28(a6)
  000AB4  42aeffc8             clr.l    -$38(a6)
  000AB8  2d7c00000001ffcc     move.l   #$1, -$34(a6)
  000AC0  486effc0             pea.l    -$40(a6)
  000AC4  201f                 move.l   (a7)+, d0
  000AC6  206eff84             movea.l  -$7c(a6), a0
  000ACA  4e90                 jsr      (a0)
  000ACC  2d40ff9c             move.l   d0, -$64(a6)
  000AD0  2f2eff84             move.l   -$7c(a6), -(a7)
  000AD4  a9f1                 _UnloadSeg                               ; trap $A9F1
  000AD6  206effb4             movea.l  -$4c(a6), a0
  000ADA  a02a                 _HUnlock                                 ; trap $A02A
  000ADC  206effbc             movea.l  -$44(a6), a0
  000AE0  a02a                 _HUnlock                                 ; trap $A02A
  000AE2  206effb8             movea.l  -$48(a6), a0
  000AE6  a02a                 _HUnlock                                 ; trap $A02A
  000AE8  2e2eff9c             move.l   -$64(a6), d7
  000AEC  6700000a             beq.w    loc_0AF8
  000AF0  202effb4             move.l   -$4c(a6), d0
  000AF4  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0AF8:
  000AF8  206effbc             movea.l  -$44(a6), a0
  000AFC  b1eeffb0             cmpa.l   -$50(a6), a0
  000B00  6700000a             beq.w    loc_0B0C
  000B04  202effbc             move.l   -$44(a6), d0
  000B08  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0B0C:
  000B0C  206effb8             movea.l  -$48(a6), a0
  000B10  b1eeffac             cmpa.l   -$54(a6), a0
  000B14  6700000a             beq.w    loc_0B20
  000B18  202effb8             move.l   -$48(a6), d0
  000B1C  4ead02aa             jsr      $2aa(a5)                        ; -> CODE 5 JT81

loc_0B20:
  000B20  2e2eff9c             move.l   -$64(a6), d7
  000B24  6700000a             beq.w    loc_0B30
  000B28  202eff9c             move.l   -$64(a6), d0
  000B2C  6000fb78             bra.w    loc_06A6

loc_0B30:
  000B30  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000B34  4ead0262             jsr      $262(a5)                        ; -> CODE 5 JT72
  000B38  202effb4             move.l   -$4c(a6), d0
  000B3C  4ead0242             jsr      $242(a5)                        ; -> CODE 5 JT68
  000B40  2d40ff9c             move.l   d0, -$64(a6)
  000B44  202eff9c             move.l   -$64(a6), d0
  000B48  6000fb5c             bra.w    loc_06A6

JT98:
  000B4C  4e56ffcc             link.w   a6, #$ffcc
  000B50  2d4efffc             move.l   a6, -$4(a6)
  000B54  102dedb2             move.b   -$124e(a5), d0
  000B58  4efa0032             jmp      loc_0B8C(pc)

loc_0B5C:
  000B5C  4ead0962             jsr      $962(a5)                        ; -> CODE 25 JT296
  000B60  2d40fff4             move.l   d0, -$c(a6)
  000B64  486d0962             pea.l    $962(a5)
  000B68  a9f1                 _UnloadSeg                               ; trap $A9F1
  000B6A  4efa002e             jmp      loc_0B9A(pc)

loc_0B6E:
  000B6E  4ead095a             jsr      $95a(a5)                        ; -> CODE 25 JT295
  000B72  2d40fff4             move.l   d0, -$c(a6)
  000B76  486d095a             pea.l    $95a(a5)
  000B7A  a9f1                 _UnloadSeg                               ; trap $A9F1
  000B7C  4efa001c             jmp      loc_0B9A(pc)

loc_0B80:
  000B80  2d7c00000006fff4     move.l   #$6, -$c(a6)
  000B88  4efa0010             jmp      loc_0B9A(pc)

loc_0B8C:
  000B8C  0c00002f             cmpi.b   #$2f, d0
  000B90  67ca                 beq.b    loc_0B5C
  000B92  0c00005c             cmpi.b   #$5c, d0
  000B96  67d6                 beq.b    loc_0B6E
  000B98  60e6                 bra.b    loc_0B80

loc_0B9A:
  000B9A  202efff4             move.l   -$c(a6), d0
  000B9E  4e5e                 unlk     a6
  000BA0  4e75                 rts

JT96:
  000BA2  4e56ffcc             link.w   a6, #$ffcc
  000BA6  2d4efffc             move.l   a6, -$4(a6)
  000BAA  102dedb2             move.b   -$124e(a5), d0
  000BAE  4efa0046             jmp      loc_0BF6(pc)

loc_0BB2:
  000BB2  202dedae             move.l   -$1252(a5), d0
  000BB6  0280000000ff         andi.l   #$ff, d0
  000BBC  0c80000000c6         cmpi.l   #$c6, d0
  000BC2  66000014             bne.w    loc_0BD8
  000BC6  4ead0972             jsr      $972(a5)                        ; -> CODE 26 JT298
  000BCA  2d40fff4             move.l   d0, -$c(a6)
  000BCE  486d0972             pea.l    $972(a5)
  000BD2  a9f1                 _UnloadSeg                               ; trap $A9F1
  000BD4  4efa0010             jmp      loc_0BE6(pc)

loc_0BD8:
  000BD8  4ead097a             jsr      $97a(a5)                        ; -> CODE 26 JT299
  000BDC  2d40fff4             move.l   d0, -$c(a6)
  000BE0  486d097a             pea.l    $97a(a5)
  000BE4  a9f1                 _UnloadSeg                               ; trap $A9F1

loc_0BE6:
  000BE6  4efa0016             jmp      loc_0BFE(pc)

loc_0BEA:
  000BEA  2d7c00000006fff4     move.l   #$6, -$c(a6)
  000BF2  4efa000a             jmp      loc_0BFE(pc)

loc_0BF6:
  000BF6  0c00002e             cmpi.b   #$2e, d0
  000BFA  67b6                 beq.b    loc_0BB2
  000BFC  60ec                 bra.b    loc_0BEA

loc_0BFE:
  000BFE  202efff4             move.l   -$c(a6), d0
  000C02  4e5e                 unlk     a6
  000C04  4e75                 rts

JT94:
  000C06  4e56ffbc             link.w   a6, #$ffbc
  000C0A  48ee6003fff0         movem.l  d0-d1/a5-a6, -$10(a6)
  000C10  206efff0             movea.l  -$10(a6), a0
  000C14  2050                 movea.l  (a0), a0
  000C16  3028000e             move.w   $e(a0), d0
  000C1A  02800000ffff         andi.l   #$ffff, d0
  000C20  2d40ffe8             move.l   d0, -$18(a6)
  000C24  2e2effe8             move.l   -$18(a6), d7
  000C28  66000008             bne.w    loc_0C32
  000C2C  4280                 clr.l    d0

loc_0C2E:
  000C2E  4e5e                 unlk     a6
  000C30  4e75                 rts

loc_0C32:
  000C32  42aeffe4             clr.l    -$1c(a6)
  000C36  202effe8             move.l   -$18(a6), d0
  000C3A  d0aefff4             add.l    -$c(a6), d0
  000C3E  4efa0234             jmp      loc_0E74(pc)
  000C42  49ed07ea             lea.l    $7ea(a5), a4
  000C46  4efa02d4             jmp      loc_0F1C(pc)
  000C4A  49ed087a             lea.l    $87a(a5), a4
  000C4E  4efa02cc             jmp      loc_0F1C(pc)
  000C52  49ed089a             lea.l    $89a(a5), a4
  000C56  4efa02c4             jmp      loc_0F1C(pc)
  000C5A  49ed0912             lea.l    $912(a5), a4
  000C5E  4efa02bc             jmp      loc_0F1C(pc)
  000C62  49ed093a             lea.l    $93a(a5), a4
  000C66  4efa02b4             jmp      loc_0F1C(pc)
  000C6A  49ed082a             lea.l    $82a(a5), a4
  000C6E  4efa02ac             jmp      loc_0F1C(pc)
  000C72  49ed0922             lea.l    $922(a5), a4
  000C76  4efa02a4             jmp      loc_0F1C(pc)
  000C7A  49ed07fa             lea.l    $7fa(a5), a4
  000C7E  4efa029c             jmp      loc_0F1C(pc)
  000C82  49ed085a             lea.l    $85a(a5), a4
  000C86  4efa0294             jmp      loc_0F1C(pc)
  000C8A  49ed08da             lea.l    $8da(a5), a4
  000C8E  4efa028c             jmp      loc_0F1C(pc)
  000C92  49ed0882             lea.l    $882(a5), a4
  000C96  4efa0284             jmp      loc_0F1C(pc)
  000C9A  49ed08fa             lea.l    $8fa(a5), a4
  000C9E  4efa027c             jmp      loc_0F1C(pc)
  000CA2  49ed0842             lea.l    $842(a5), a4
  000CA6  4efa0274             jmp      loc_0F1C(pc)
  000CAA  49ed08c2             lea.l    $8c2(a5), a4
  000CAE  4efa026c             jmp      loc_0F1C(pc)
  000CB2  49ed083a             lea.l    $83a(a5), a4
  000CB6  4efa0264             jmp      loc_0F1C(pc)
  000CBA  49ed08ba             lea.l    $8ba(a5), a4
  000CBE  4efa025c             jmp      loc_0F1C(pc)
  000CC2  49ed0932             lea.l    $932(a5), a4
  000CC6  4efa0254             jmp      loc_0F1C(pc)
  000CCA  49ed080a             lea.l    $80a(a5), a4
  000CCE  4efa024c             jmp      loc_0F1C(pc)
  000CD2  49ed08f2             lea.l    $8f2(a5), a4
  000CD6  4efa0244             jmp      loc_0F1C(pc)
  000CDA  49ed0822             lea.l    $822(a5), a4
  000CDE  4efa023c             jmp      loc_0F1C(pc)
  000CE2  49ed07da             lea.l    $7da(a5), a4
  000CE6  4efa0234             jmp      loc_0F1C(pc)
  000CEA  49ed08b2             lea.l    $8b2(a5), a4
  000CEE  4efa022c             jmp      loc_0F1C(pc)
  000CF2  49ed0802             lea.l    $802(a5), a4
  000CF6  4efa0224             jmp      loc_0F1C(pc)
  000CFA  49ed091a             lea.l    $91a(a5), a4
  000CFE  4efa021c             jmp      loc_0F1C(pc)
  000D02  49ed0852             lea.l    $852(a5), a4
  000D06  4efa0214             jmp      loc_0F1C(pc)
  000D0A  49ed08d2             lea.l    $8d2(a5), a4
  000D0E  4efa020c             jmp      loc_0F1C(pc)
  000D12  49ed092a             lea.l    $92a(a5), a4
  000D16  4efa0204             jmp      loc_0F1C(pc)
  000D1A  49ed081a             lea.l    $81a(a5), a4
  000D1E  4efa01fc             jmp      loc_0F1C(pc)
  000D22  49ed07f2             lea.l    $7f2(a5), a4
  000D26  4efa01f4             jmp      loc_0F1C(pc)
  000D2A  49ed0892             lea.l    $892(a5), a4
  000D2E  4efa01ec             jmp      loc_0F1C(pc)
  000D32  49ed0792             lea.l    $792(a5), a4
  000D36  4efa01e4             jmp      loc_0F1C(pc)
  000D3A  49ed07c2             lea.l    $7c2(a5), a4
  000D3E  4efa01dc             jmp      loc_0F1C(pc)
  000D42  49ed07d2             lea.l    $7d2(a5), a4
  000D46  4efa01d4             jmp      loc_0F1C(pc)
  000D4A  49ed0832             lea.l    $832(a5), a4
  000D4E  4efa01cc             jmp      loc_0F1C(pc)
  000D52  49ed0a42             lea.l    $a42(a5), a4
  000D56  4efa01c4             jmp      loc_0F1C(pc)
  000D5A  49ed0a3a             lea.l    $a3a(a5), a4
  000D5E  4efa01bc             jmp      loc_0F1C(pc)
  000D62  49ed086a             lea.l    $86a(a5), a4
  000D66  4efa01b4             jmp      loc_0F1C(pc)
  000D6A  49ed08ea             lea.l    $8ea(a5), a4
  000D6E  4efa01ac             jmp      loc_0F1C(pc)
  000D72  49ed088a             lea.l    $88a(a5), a4
  000D76  4efa01a4             jmp      loc_0F1C(pc)
  000D7A  49ed0902             lea.l    $902(a5), a4
  000D7E  4efa019c             jmp      loc_0F1C(pc)
  000D82  49ed07e2             lea.l    $7e2(a5), a4
  000D86  4efa0194             jmp      loc_0F1C(pc)
  000D8A  49ed0862             lea.l    $862(a5), a4
  000D8E  4efa018c             jmp      loc_0F1C(pc)
  000D92  49ed084a             lea.l    $84a(a5), a4
  000D96  4efa0184             jmp      loc_0F1C(pc)
  000D9A  49ed08ca             lea.l    $8ca(a5), a4
  000D9E  4efa017c             jmp      loc_0F1C(pc)
  000DA2  49ed0812             lea.l    $812(a5), a4
  000DA6  4efa0174             jmp      loc_0F1C(pc)
  000DAA  49ed08aa             lea.l    $8aa(a5), a4
  000DAE  4efa016c             jmp      loc_0F1C(pc)
  000DB2  49ed07b2             lea.l    $7b2(a5), a4
  000DB6  4efa0164             jmp      loc_0F1C(pc)
  000DBA  49ed0732             lea.l    $732(a5), a4
  000DBE  4efa015c             jmp      loc_0F1C(pc)
  000DC2  49ed08a2             lea.l    $8a2(a5), a4
  000DC6  4efa0154             jmp      loc_0F1C(pc)
  000DCA  49ed090a             lea.l    $90a(a5), a4
  000DCE  4efa014c             jmp      loc_0F1C(pc)
  000DD2  49ed074a             lea.l    $74a(a5), a4
  000DD6  4efa0144             jmp      loc_0F1C(pc)
  000DDA  49ed075a             lea.l    $75a(a5), a4
  000DDE  4efa013c             jmp      loc_0F1C(pc)
  000DE2  49ed0752             lea.l    $752(a5), a4
  000DE6  4efa0134             jmp      loc_0F1C(pc)
  000DEA  49ed0772             lea.l    $772(a5), a4
  000DEE  4efa012c             jmp      loc_0F1C(pc)
  000DF2  49ed077a             lea.l    $77a(a5), a4
  000DF6  4efa0124             jmp      loc_0F1C(pc)
  000DFA  49ed073a             lea.l    $73a(a5), a4
  000DFE  4efa011c             jmp      loc_0F1C(pc)
  000E02  49ed0742             lea.l    $742(a5), a4
  000E06  4efa0114             jmp      loc_0F1C(pc)
  000E0A  49ed078a             lea.l    $78a(a5), a4
  000E0E  4efa010c             jmp      loc_0F1C(pc)
  000E12  49ed07aa             lea.l    $7aa(a5), a4
  000E16  4efa0104             jmp      loc_0F1C(pc)
  000E1A  49ed07ba             lea.l    $7ba(a5), a4
  000E1E  4efa00fc             jmp      loc_0F1C(pc)
  000E22  49ed07ca             lea.l    $7ca(a5), a4
  000E26  4efa00f4             jmp      loc_0F1C(pc)
  000E2A  49ed0782             lea.l    $782(a5), a4
  000E2E  4efa00ec             jmp      loc_0F1C(pc)
  000E32  49ed076a             lea.l    $76a(a5), a4
  000E36  4efa00e4             jmp      loc_0F1C(pc)
  000E3A  49ed07a2             lea.l    $7a2(a5), a4
  000E3E  4efa00dc             jmp      loc_0F1C(pc)
  000E42  49ed079a             lea.l    $79a(a5), a4
  000E46  4efa00d4             jmp      loc_0F1C(pc)
  000E4A  49ed0872             lea.l    $872(a5), a4
  000E4E  4efa00cc             jmp      loc_0F1C(pc)
  000E52  49ed08e2             lea.l    $8e2(a5), a4
  000E56  4efa00c4             jmp      loc_0F1C(pc)
  000E5A  49ed0a82             lea.l    $a82(a5), a4
  000E5E  4efa00bc             jmp      loc_0F1C(pc)
  000E62  49ed0a7a             lea.l    $a7a(a5), a4
  000E66  4efa00b4             jmp      loc_0F1C(pc)

loc_0E6A:
  000E6A  7011                 moveq    #$11, d0
  000E6C  6000fdc0             bra.w    loc_0C2E
  000E70  4efa00aa             jmp      loc_0F1C(pc)

loc_0E74:
  000E74  0680ffffffff         addi.l   #$ffffffff, d0
  000E7A  0c8000000045         cmpi.l   #$45, d0
  000E80  62e8                 bhi.b    loc_0E6A
  000E82  e348                 lsl.w    #$1, d0
  000E84  303b0006             move.w   $e8c(pc, d0.w), d0
  000E88  4efb0002             jmp      $e8c(pc, d0.w)
  000E8C  fdb6                 dc.w     $fdb6
  000E8E  fdbe                 dc.w     $fdbe
  000E90  fdc6                 dc.w     $fdc6
  000E92  fdce                 dc.w     $fdce
  000E94  fdd6                 dc.w     $fdd6
  000E96  fdde                 dc.w     $fdde
  000E98  fde6                 dc.w     $fde6
  000E9A  fdee                 dc.w     $fdee
  000E9C  fdf6                 dc.w     $fdf6
  000E9E  fdfe                 dc.w     $fdfe
  000EA0  fe06                 dc.w     $fe06
  000EA2  fe0e                 dc.w     $fe0e
  000EA4  fe16                 dc.w     $fe16
  000EA6  fe1e                 dc.w     $fe1e
  000EA8  fe26                 dc.w     $fe26
  000EAA  fe2e                 dc.w     $fe2e
  000EAC  fe36                 dc.w     $fe36
  000EAE  fe3e                 dc.w     $fe3e
  000EB0  fe46                 dc.w     $fe46
  000EB2  fe4e                 dc.w     $fe4e
  000EB4  fe56                 dc.w     $fe56
  000EB6  fe5e                 dc.w     $fe5e
  000EB8  fe66                 dc.w     $fe66
  000EBA  fe6e                 dc.w     $fe6e
  000EBC  fe76                 dc.w     $fe76
  000EBE  fe7e                 dc.w     $fe7e
  000EC0  fe86                 dc.w     $fe86
  000EC2  fe8e                 dc.w     $fe8e
  000EC4  fe96                 dc.w     $fe96
  000EC6  fe9e                 dc.w     $fe9e
  000EC8  fea6                 dc.w     $fea6
  000ECA  feae                 dc.w     $feae
  000ECC  feb6                 dc.w     $feb6
  000ECE  febe                 dc.w     $febe
  000ED0  fec6                 dc.w     $fec6
  000ED2  fece                 dc.w     $fece
  000ED4  fed6                 dc.w     $fed6
  000ED6  fede                 dc.w     $fede
  000ED8  fee6                 dc.w     $fee6
  000EDA  feee                 dc.w     $feee
  000EDC  fef6                 dc.w     $fef6
  000EDE  fefe                 dc.w     $fefe
  000EE0  ff06                 dc.w     $ff06
  000EE2  ff0e                 dc.w     $ff0e
  000EE4  ff16                 dc.w     $ff16
  000EE6  ff1e                 dc.w     $ff1e
  000EE8  ff26                 dc.w     $ff26
  000EEA  ff2e                 dc.w     $ff2e
  000EEC  ff36                 dc.w     $ff36
  000EEE  ff3e                 dc.w     $ff3e
  000EF0  ff46                 dc.w     $ff46
  000EF2  ff4e                 dc.w     $ff4e
  000EF4  ff56                 dc.w     $ff56
  000EF6  ffde                 dc.w     $ffde
  000EF8  ff5e                 dc.w     $ff5e
  000EFA  ff66                 dc.w     $ff66
  000EFC  ff6e                 dc.w     $ff6e
  000EFE  ff76                 dc.w     $ff76
  000F00  ff7e                 dc.w     $ff7e
  000F02  ff86                 dc.w     $ff86
  000F04  ff8e                 dc.w     $ff8e
  000F06  ff96                 dc.w     $ff96
  000F08  ff9e                 dc.w     $ff9e
  000F0A  ffa6                 dc.w     $ffa6
  000F0C  ffae                 dc.w     $ffae
  000F0E  ffb6                 dc.w     $ffb6
  000F10  ffbe                 dc.w     $ffbe
  000F12  ffc6                 dc.w     $ffc6
  000F14  ffce                 dc.w     $ffce
  000F16  ffd6                 dc.w     $ffd6
  000F18  6000ff50             bra.w    loc_0E6A

loc_0F1C:
  000F1C  2f0c                 move.l   a4, -(a7)
  000F1E  202efff0             move.l   -$10(a6), d0
  000F22  206effb8             movea.l  -$48(a6), a0
  000F26  4e90                 jsr      (a0)
  000F28  285f                 movea.l  (a7)+, a4
  000F2A  2d40ffe4             move.l   d0, -$1c(a6)
  000F2E  2f0c                 move.l   a4, -(a7)
  000F30  2f2effb8             move.l   -$48(a6), -(a7)
  000F34  a9f1                 _UnloadSeg                               ; trap $A9F1
  000F36  285f                 movea.l  (a7)+, a4
  000F38  202effe4             move.l   -$1c(a6), d0
  000F3C  6000fcf0             bra.w    loc_0C2E
