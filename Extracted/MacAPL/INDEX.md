# MacAPL application resources

All 137 resources from the resource fork of `MacAPL/MacAPL` (MacAPL 2.11, © 1987 Leptonic Systems Co.).

- `MacAPL.rsrc`: the complete resource fork, byte for byte
- `raw/<TYPE>/<id>[_<name>].bin`: each resource’s data on its own (`#` in a type name is written `_hash`, and a space is written `_`)
- `rez/`: every resource as Rez source, one `.r` file per type. `MacAPL.r` includes them all, and `Types1986.r` has the 1986 templates. The code resources (`CODE`, `LDEF` 0, `PACK` 0) are left out: they are in [disasm/](disasm/README.md) and in the reconstructed C. Compiling `MacAPL.r` with Rez gives back the other 87 resources byte for byte, names and attributes included (`Converted/tools/derez.py --verify`). Dialog item lists with leftover bytes in their padding, and one `STR ` with trailing bytes, are written as annotated `data` so that they stay exact. `FOND` has a template; each `FONT` is annotated data: the header field by field, the strike one pixel row at a time, and the location, offset/width and height tables one character per line, with the APL font's characters shown as APL symbols.
- `decoded.json`: structured decodes of the STR, STR#, MENU, DITL, DLOG, ALRT, WIND, CNTL, SIZE, BNDL, FREF, FOND, APLi and CODE headers
- `images/`: icons (scaled 4×; ICN# with mask as transparency) and the bitmap fonts as character sheets

`CODE`, `PACK` 0 and `LDEF` 0 are 68000 machine code. Annotated disassembly of all of them is in [disasm/](disasm/README.md). `LDEF` 0 (the text list definition procedure) and `PACK` 0 (the List Manager) are also reconstructed as C, in [`Reconstructed/src/LDEF0_textlist.c`](../../Reconstructed/src/LDEF0_textlist.c) and [`Reconstructed/src/PACK0_listmgr.c`](../../Reconstructed/src/PACK0_listmgr.c). `FONT` 30976 and `FONT` 0 are empty family-name placeholders. The code is also loaded into the Ghidra project `MacAPL` as one program; see [ghidra/README.md](ghidra/README.md). An analysis of how the interpreter works is in [ANALYSIS.md](ANALYSIS.md).

| Type | Count |
|---|---|
| `ALRT` | 7 |
| `APLi` | 1 |
| `BNDL` | 1 |
| `CNTL` | 2 |
| `CODE` | 48 |
| `DITL` | 18 |
| `DLOG` | 10 |
| `FOND` | 2 |
| `FONT` | 4 |
| `FREF` | 4 |
| `ICN#` | 4 |
| `ICON` | 4 |
| `LDEF` | 1 |
| `MENU` | 4 |
| `PACK` | 1 |
| `SIZE` | 1 |
| `STR ` | 17 |
| `STR#` | 2 |
| `WIND` | 6 |

| Type | ID | Name | Bytes | Contents | Files |
|---|---|---|---|---|---|
| `CODE` | 0 |  | 2696 | jump table: 335 entries | [bin](raw/CODE/0.bin) |
| `CODE` | 1 |  | 13984 | 13980 bytes, 45 jump-table entries | [bin](raw/CODE/1.bin) |
| `CODE` | 2 |  | 866 | 862 bytes, 3 jump-table entries | [bin](raw/CODE/2.bin) |
| `CODE` | 3 |  | 1484 | 1480 bytes, 4 jump-table entries | [bin](raw/CODE/3.bin) |
| `CODE` | 4 |  | 6964 | 6960 bytes, 10 jump-table entries | [bin](raw/CODE/4.bin) |
| `CODE` | 5 |  | 8480 | 8476 bytes, 27 jump-table entries | [bin](raw/CODE/5.bin) |
| `CODE` | 6 |  | 1872 | 1868 bytes, 1 jump-table entries | [bin](raw/CODE/6.bin) |
| `CODE` | 7 |  | 3598 | 3594 bytes, 3 jump-table entries | [bin](raw/CODE/7.bin) |
| `CODE` | 8 |  | 3908 | 3904 bytes, 7 jump-table entries | [bin](raw/CODE/8.bin) |
| `CODE` | 9 |  | 772 | 768 bytes, 30 jump-table entries | [bin](raw/CODE/9.bin) |
| `CODE` | 10 |  | 980 | 976 bytes, 1 jump-table entries | [bin](raw/CODE/10.bin) |
| `CODE` | 11 |  | 1278 | 1274 bytes, 5 jump-table entries | [bin](raw/CODE/11.bin) |
| `CODE` | 12 |  | 446 | 442 bytes, 11 jump-table entries | [bin](raw/CODE/12.bin) |
| `CODE` | 13 |  | 2012 | 2008 bytes, 8 jump-table entries | [bin](raw/CODE/13.bin) |
| `CODE` | 14 |  | 7760 | 7756 bytes, 10 jump-table entries | [bin](raw/CODE/14.bin) |
| `CODE` | 15 |  | 276 | 272 bytes, 2 jump-table entries | [bin](raw/CODE/15.bin) |
| `CODE` | 16 |  | 9008 | 9004 bytes, 15 jump-table entries | [bin](raw/CODE/16.bin) |
| `CODE` | 17 |  | 6784 | 6780 bytes, 14 jump-table entries | [bin](raw/CODE/17.bin) |
| `CODE` | 18 |  | 14774 | 14770 bytes, 6 jump-table entries | [bin](raw/CODE/18.bin) |
| `CODE` | 19 |  | 7602 | 7598 bytes, 12 jump-table entries | [bin](raw/CODE/19.bin) |
| `CODE` | 20 |  | 15300 | 15296 bytes, 6 jump-table entries | [bin](raw/CODE/20.bin) |
| `CODE` | 21 |  | 7444 | 7440 bytes, 6 jump-table entries | [bin](raw/CODE/21.bin) |
| `CODE` | 22 |  | 9874 | 9870 bytes, 20 jump-table entries | [bin](raw/CODE/22.bin) |
| `CODE` | 23 |  | 4696 | 4692 bytes, 46 jump-table entries | [bin](raw/CODE/23.bin) |
| `CODE` | 24 |  | 1524 | 1520 bytes, 3 jump-table entries | [bin](raw/CODE/24.bin) |
| `CODE` | 25 |  | 3298 | 3294 bytes, 3 jump-table entries | [bin](raw/CODE/25.bin) |
| `CODE` | 26 |  | 2280 | 2276 bytes, 2 jump-table entries | [bin](raw/CODE/26.bin) |
| `CODE` | 27 |  | 2320 | 2316 bytes, 1 jump-table entries | [bin](raw/CODE/27.bin) |
| `CODE` | 28 |  | 3154 | 3150 bytes, 2 jump-table entries | [bin](raw/CODE/28.bin) |
| `CODE` | 29 |  | 5100 | 5096 bytes, 1 jump-table entries | [bin](raw/CODE/29.bin) |
| `CODE` | 30 |  | 1444 | 1440 bytes, 1 jump-table entries | [bin](raw/CODE/30.bin) |
| `CODE` | 31 |  | 2302 | 2298 bytes, 1 jump-table entries | [bin](raw/CODE/31.bin) |
| `CODE` | 32 |  | 2330 | 2326 bytes, 1 jump-table entries | [bin](raw/CODE/32.bin) |
| `CODE` | 33 |  | 4702 | 4698 bytes, 2 jump-table entries | [bin](raw/CODE/33.bin) |
| `CODE` | 34 |  | 2086 | 2082 bytes, 1 jump-table entries | [bin](raw/CODE/34.bin) |
| `CODE` | 35 |  | 2084 | 2080 bytes, 1 jump-table entries | [bin](raw/CODE/35.bin) |
| `CODE` | 36 |  | 2078 | 2074 bytes, 1 jump-table entries | [bin](raw/CODE/36.bin) |
| `CODE` | 37 |  | 1732 | 1728 bytes, 2 jump-table entries | [bin](raw/CODE/37.bin) |
| `CODE` | 38 |  | 2100 | 2096 bytes, 1 jump-table entries | [bin](raw/CODE/38.bin) |
| `CODE` | 39 |  | 2316 | 2312 bytes, 2 jump-table entries | [bin](raw/CODE/39.bin) |
| `CODE` | 40 |  | 4198 | 4194 bytes, 2 jump-table entries | [bin](raw/CODE/40.bin) |
| `CODE` | 41 |  | 2112 | 2108 bytes, 1 jump-table entries | [bin](raw/CODE/41.bin) |
| `CODE` | 42 |  | 1340 | 1336 bytes, 2 jump-table entries | [bin](raw/CODE/42.bin) |
| `CODE` | 43 |  | 6652 | 6648 bytes, 1 jump-table entries | [bin](raw/CODE/43.bin) |
| `CODE` | 44 |  | 3704 | 3700 bytes, 4 jump-table entries | [bin](raw/CODE/44.bin) |
| `CODE` | 45 |  | 5752 | 5748 bytes, 3 jump-table entries | [bin](raw/CODE/45.bin) |
| `CODE` | 46 |  | 1370 | 1366 bytes, 3 jump-table entries | [bin](raw/CODE/46.bin) |
| `CODE` | 255 |  | 3710 | 3706 bytes, 256 jump-table entries | [bin](raw/CODE/255.bin) |
| `SIZE` | -1 |  | 10 | preferred 480 KB, minimum 224 KB | [bin](raw/SIZE/-1.bin) |
| `FOND` | 242 | APL | 60 | sizes 12 | [bin](raw/FOND/242_APL.bin) |
| `FOND` | 0 | Chicago | 60 | sizes 12 | [bin](raw/FOND/0_Chicago.bin) |
| `STR ` | 321 | sCLP | 15 | “Show Clipboard” | [bin](raw/STR_/321_sCLP.bin) |
| `STR ` | 322 | hCLP | 15 | “Hide Clipboard” | [bin](raw/STR_/322_hCLP.bin) |
| `STR ` | 328 | sSI | 21 | “Show State Indicator” | [bin](raw/STR_/328_sSI.bin) |
| `STR ` | 329 | hSI | 21 | “Hide State Indicator” | [bin](raw/STR_/329_hSI.bin) |
| `STR ` | 330 | ClrWS | 17 | “Clear Workspace ⏎ ” | [bin](raw/STR_/330_ClrWS.bin) |
| `STR ` | 331 | Unttl | 9 | “Untitled” | [bin](raw/STR_/331_Unttl.bin) |
| `STR ` | 332 | Savd | 6 | “Saved” | [bin](raw/STR_/332_Savd.bin) |
| `STR ` | 333 | qNLT | 8 | “ENGLISH” | [bin](raw/STR_/333_qNLT.bin) |
| `STR ` | 338 | RFile | 12 | “Reference” | [bin](raw/STR_/338_RFile.bin) |
| `STR ` | 336 | PHdr | 15 | “MacAPL Listing” | [bin](raw/STR_/336_PHdr.bin) |
| `STR ` | 337 | Page | 5 | “Page” | [bin](raw/STR_/337_Page.bin) |
| `STR ` | 339 | Find | 7 | “Find: ” | [bin](raw/STR_/339_Find.bin) |
| `STR ` | 335 | edCan | 15 | “Cancel Editing” | [bin](raw/STR_/335_edCan.bin) |
| `STR ` | 334 | edObj | 17 | “Edit APL Object…” | [bin](raw/STR_/334_edObj.bin) |
| `STR ` | 340 | NoObj | 13 | “(empty list)” | [bin](raw/STR_/340_NoObj.bin) |
| `STR ` | 341 | NoUsr | 10 | “Anonymous” | [bin](raw/STR_/341_NoUsr.bin) |
| `STR ` | 342 | NetType | 7 | “MacAPL” | [bin](raw/STR_/342_NetType.bin) |
| `STR#` | 339 | Cond | 807 | 36 strings | [bin](raw/STR_hash/339_Cond.bin) |
| `STR#` | 340 | Gens | 22 | 5 strings | [bin](raw/STR_hash/340_Gens.bin) |
| `PACK` | 0 |  | 4542 |  | [bin](raw/PACK/0.bin) |
| `LDEF` | 0 |  | 146 |  | [bin](raw/LDEF/0.bin) |
| `WIND` | 327 | Ref | 32 | “APL Reference” [226, 4, 336, 508] | [bin](raw/WIND/327_Ref.bin) |
| `WIND` | 326 | SI | 35 | “ State Indicator” [40, 364, 336, 508] | [bin](raw/WIND/326_SI.bin) |
| `WIND` | 325 | Clip | 32 | “APL Clipboard” [262, 8, 337, 504] | [bin](raw/WIND/325_Clip.bin) |
| `WIND` | 323 | WS | 21 | “WS” [44, 4, 284, 484] | [bin](raw/WIND/323_WS.bin) |
| `WIND` | 324 | Edit | 25 | “Editor” [54, 24, 210, 464] | [bin](raw/WIND/324_Edit.bin) |
| `WIND` | 328 | Pic | 26 | “Picture” [36, 16, 236, 256] | [bin](raw/WIND/328_Pic.bin) |
| `MENU` | 319 | Edit | 119 | Edit: Undo, -, Cut, Copy, Paste, Clear, -, APL Clipboard, -, Send to Back | [bin](raw/MENU/319_Edit.bin) |
| `MENU` | 320 | Cmds | 166 | Commands: State Indicator, Interrupt Execution, -, Edit Object…, Copy Objects…, Lock Objects…, Hide Objects…, Expunge Objects… | [bin](raw/MENU/320_Cmds.bin) |
| `MENU` | 318 | File | 159 | File: New, Open…, Close, Save, Save As…, -, Page Setup…, Page Format…, Print Text…, Print Objects…, -, Quit | [bin](raw/MENU/318_File.bin) |
| `MENU` | 317 | Desk | 59 | : About MacAPL…, APL Reference, - | [bin](raw/MENU/317_Desk.bin) |
| `ICON` | 131 | Fast | 128 |  | [bin](raw/ICON/131_Fast.bin) · [png](images/ICON_131_Fast.png) |
| `ICON` | 130 | Slow | 128 |  | [bin](raw/ICON/130_Slow.bin) · [png](images/ICON_130_Slow.png) |
| `ICON` | 129 |  | 128 |  | [bin](raw/ICON/129.bin) · [png](images/ICON_129.png) |
| `ICON` | 257 |  | 128 |  | [bin](raw/ICON/257.bin) · [png](images/ICON_257.png) |
| `ICN#` | 129 | APLW | 256 |  | [bin](raw/ICN_hash/129_APLW.bin) · [png](images/ICNhash_129_APLW.png) |
| `ICN#` | 130 | TEXT | 256 |  | [bin](raw/ICN_hash/130_TEXT.bin) · [png](images/ICNhash_130_TEXT.png) |
| `ICN#` | 128 | APLI | 256 |  | [bin](raw/ICN_hash/128_APLI.bin) · [png](images/ICNhash_128_APLI.png) |
| `ICN#` | 131 | APLx | 256 |  | [bin](raw/ICN_hash/131_APLx.bin) · [png](images/ICNhash_131_APLx.png) |
| `FREF` | 129 | APLw | 7 | file type APLw → icon 1 | [bin](raw/FREF/129_APLw.bin) |
| `FREF` | 128 | APPL | 7 | file type APPL → icon 0 | [bin](raw/FREF/128_APPL.bin) |
| `FREF` | 130 | TEXT | 7 | file type TEXT → icon 2 | [bin](raw/FREF/130_TEXT.bin) |
| `FREF` | 131 | APLx | 7 | file type APLx → icon 3 | [bin](raw/FREF/131_APLx.bin) |
| `FONT` | 30988 |  | 2314 | family 242, 12 pt | [bin](raw/FONT/30988.bin) · [png](images/FONT_30988.png) |
| `FONT` | 30976 | APL | 0 |  | [bin](raw/FONT/30976_APL.bin) |
| `FONT` | 0 | Chicago | 0 |  | [bin](raw/FONT/0_Chicago.bin) |
| `FONT` | 12 |  | 3410 | family 0, 12 pt | [bin](raw/FONT/12.bin) · [png](images/FONT_12.png) |
| `DLOG` | 340 | Prog | 21 | “” [108, 110, 158, 380] | [bin](raw/DLOG/340_Prog.bin) |
| `DLOG` | 339 | PrObj | 21 | “” [64, 84, 254, 404] | [bin](raw/DLOG/339_PrObj.bin) |
| `DLOG` | 331 | EdObj | 21 | “” [54, 88, 300, 394] | [bin](raw/DLOG/331_EdObj.bin) |
| `DLOG` | 342 | Fmt | 32 | “Page Format” [54, 60, 254, 450] | [bin](raw/DLOG/342_Fmt.bin) |
| `DLOG` | 343 | RfMsg | 21 | “” [30, 8, 64, 504] | [bin](raw/DLOG/343_RfMsg.bin) |
| `DLOG` | 345 | Copy | 21 | “” [70, 96, 290, 396] | [bin](raw/DLOG/345_Copy.bin) |
| `DLOG` | 346 | CopP | 21 | “” [49, 60, 68, 408] | [bin](raw/DLOG/346_CopP.bin) |
| `DLOG` | 347 | Gen | 21 | “” [70, 96, 290, 396] | [bin](raw/DLOG/347_Gen.bin) |
| `DLOG` | 350 | NetSet | 21 | “” [80, 82, 250, 422] | [bin](raw/DLOG/350_NetSet.bin) |
| `DLOG` | 351 | NetMsg | 36 | “Network Message” [190, 6, 338, 506] | [bin](raw/DLOG/351_NetMsg.bin) |
| `DITL` | 340 | Prog | 156 | 4 items: Pause; Continue; Cancel; Printing in progress. To cancel, hold th | [bin](raw/DITL/340_Prog.bin) |
| `DITL` | 339 | PrObj | 134 | 4 items: Print; Cancel; userItem; Select the objects you wish to print fro | [bin](raw/DITL/339_PrObj.bin) |
| `DITL` | 328 | Undo | 124 | 3 items: Cancel; OK; Close this editing window without applyi | [bin](raw/DITL/328_Undo.bin) |
| `DITL` | 338 | Msg | 40 | 2 items: OK; ^0^1^2^3 | [bin](raw/DITL/338_Msg.bin) |
| `DITL` | 342 | Fmt | 402 | 11 items: OK; Cancel; Display Object Sizes; Display Object Values; Include Page Numbers; Include Date and Time; Display One Object Per Pa… | [bin](raw/DITL/342_Fmt.bin) |
| `DITL` | 343 | RfMsg | 148 | 1 items: Can't locate the reference file (or you  | [bin](raw/DITL/343_RfMsg.bin) |
| `DITL` | 345 | Copy | 142 | 5 items: Copy; Cancel; Protected; userItem; Select the objects to copy from "^0" int | [bin](raw/DITL/345_Copy.bin) |
| `DITL` | 347 | Gen | 104 | 4 items: OK; Cancel; userItem; Select the objects to ^0 from "^1": | [bin](raw/DITL/347_Gen.bin) |
| `DITL` | 346 | CopP | 64 | 1 items: Select the workspace file you want to co | [bin](raw/DITL/346_CopP.bin) |
| `DITL` | 344 | EdErr | 86 | 2 items: OK; Can't edit this object - ^0. Select anot | [bin](raw/DITL/344_EdErr.bin) |
| `DITL` | 332 | EdObj | 252 | 8 items: Edit; Cancel; editText; Choose the name of an APL object from th; userItem; Or, enter the name of a new object:; Defined functio… | [bin](raw/DITL/332_EdObj.bin) |
| `DITL` | 348 | PrErr | 190 | 2 items: OK; Can't start printing. Make sure there is | [bin](raw/DITL/348_PrErr.bin) |
| `DITL` | 349 | DefErr | 118 | 2 items: OK; Can't define the function - ^0. Change l | [bin](raw/DITL/349_DefErr.bin) |
| `DITL` | 350 | NetSet | 302 | 15 items: OK; Cancel; AppleTalk; Modem port; Printer port; 300; 1200; 2400; 4800; 9600; 19200; Network Setup; staticText; User name:; edi… | [bin](raw/DITL/350_NetSet.bin) |
| `DITL` | 351 | NetMsg | 284 | 7 items: Send; Lookup; Message text; userItem; To send a message:; Network User List; Highlight the user(s) you want to send t | [bin](raw/DITL/351_NetMsg.bin) |
| `DITL` | 352 | BadUsr | 100 | 2 items: OK; Your network name must be nonblank and l | [bin](raw/DITL/352_BadUsr.bin) |
| `DITL` | 327 | Chg | 96 | 4 items: Yes; No; Cancel; Save "^0" before closing? | [bin](raw/DITL/327_Chg.bin) |
| `DITL` | 315 | About | 610 | 5 items: OK; MacAPL version ^0.^1 serial ^2 Written b; icon; A nonexclusive license is granted to all; The full MacAPL allows you to crea… | [bin](raw/DITL/315_About.bin) |
| `CNTL` | 321 | Speed | 23 | procID 16, value 30 (0–100) | [bin](raw/CNTL/321_Speed.bin) |
| `CNTL` | 4174 | ListBox | 23 | procID 16, value 0 (0–100) | [bin](raw/CNTL/4174_ListBox.bin) |
| `BNDL` | 128 |  | 52 | signature APLi | [bin](raw/BNDL/128.bin) |
| `ALRT` | 337 | Msg | 12 | uses DITL 338 | [bin](raw/ALRT/337_Msg.bin) |
| `ALRT` | 344 | EdErr | 12 | uses DITL 344 | [bin](raw/ALRT/344_EdErr.bin) |
| `ALRT` | 328 | Undo | 12 | uses DITL 328 | [bin](raw/ALRT/328_Undo.bin) |
| `ALRT` | 348 | PrErr | 12 | uses DITL 348 | [bin](raw/ALRT/348_PrErr.bin) |
| `ALRT` | 349 | DefErr | 12 | uses DITL 349 | [bin](raw/ALRT/349_DefErr.bin) |
| `ALRT` | 352 | BadUsr | 12 | uses DITL 352 | [bin](raw/ALRT/352_BadUsr.bin) |
| `ALRT` | 314 | About | 12 | uses DITL 315 | [bin](raw/ALRT/314_About.bin) |
| `APLi` | 0 |  | 46 | “MacAPL ©1987 Leptonic Systems Co.” | [bin](raw/APLi/0.bin) |
