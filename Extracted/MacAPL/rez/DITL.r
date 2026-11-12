/* DITL resources of MacAPL, decompiled by Converted/tools/derez.py. */
#include "Types1986.r"

/* 5 items: OK; MacAPL version ^0.^1 serial ^2 Written b; icon; A nonexclusive license is granted to all; The full MacAPL allows you to crea… */
data 'DITL' (315, "About", purgeable) {
	$"0004"  /* 5 items */
	$"0000 0000 0033 000F 0047 0046 0402" "OK"  /* [1] button {51, 15, 71, 70} */
	$"0000 0000 000B 0059 005B 01AF 88AA" "MacAPL version ^0.^1 serial ^2\0x0DWritten by Michael C. O'Connor\0x0D\0xD71987 Leptonic Systems Co. All rights reserved\0x0D405 Tarrytown Rd. #145, White Plains, NY 10607\0x0D(914) 682-0377"  /* [2] staticText {11, 89, 91, 431}, disabled: MacAPL version ^0.^1 serial ^2¶Written by Michael C. O'Connor¶◊1987 Leptonic Systems Co. All rights reserved¶405 Tarrytown Rd. #145, White Plains, NY 10607¶(914) 682-0377 */
	$"0000 0000 0011 001A 0031 003A A002 0081"  /* [3] iconItem {17, 26, 49, 58}, disabled id 129 */
	$"0000 0000 0060 0004 0091 019E 889B" "A nonexclusive license is granted to all users of MacAPL. Unmodified copies may be distributed to others, but ownership of the software is not transferred." $"65"  /* [4] staticText {96, 4, 145, 414}, disabled, pad byte $65 */
	$"0000 0000 0097 0004 00DF 01B4 88CF" "The full MacAPL allows you to create new workspaces. By sending $125 check or money order to the address above, you can obtain the latest version with a full User Guide and free software update subscription." $"70"  /* [5] staticText {151, 4, 223, 436}, disabled, pad byte $70 */
};

/* 4 items: Yes; No; Cancel; Save "^0" before closing? */
data 'DITL' (327, "Chg", purgeable) {
	$"0003"  /* 4 items */
	$"0000 0000 003A 0019 004C 0063 0403" "Yes" $"00"  /* [1] button {58, 25, 76, 99} */
	$"0000 0000 0056 0019 0068 0063 0402" "No"  /* [2] button {86, 25, 104, 99} */
	$"0000 0000 0056 008D 0068 00D7 0406" "Cancel"  /* [3] button {86, 141, 104, 215} */
	$"0000 0000 000C 0014 002D 00DF 8819" "Save \"^0\" before closing?" $"69"  /* [4] staticText {12, 20, 45, 223}, disabled, pad byte $69 */
};

/* 3 items: Cancel; OK; Close this editing window without applyi */
resource 'DITL' (328, "Undo", purgeable) {
	{
		/* [1] */ {64, 168, 84, 228}, Button { enabled, "Cancel" },
		/* [2] */ {64, 32, 84, 92}, Button { enabled, "OK" },
		/* [3] */ {2, 64, 52, 239}, StaticText { disabled, "Close this editing window without applying any of the changes you made?" }
	}
};

/* 8 items: Edit; Cancel; editText; Choose the name of an APL object from th; userItem; Or, enter the name of a new object:; Defined functio… */
data 'DITL' (332, "EdObj", purgeable) {
	$"0007"  /* 8 items */
	$"0000 0000 0060 00D0 0078 0118 0404" "Edit"  /* [1] button {96, 208, 120, 280} */
	$"0000 0000 0090 00D0 00A8 0118 0406" "Cancel"  /* [2] button {144, 208, 168, 280} */
	$"0000 0000 00E0 0010 00F0 0120 9000" ""  /* [3] editText {224, 16, 240, 288}, disabled */
	$"0000 0000 0008 0008 0037 011B 8839" "Choose the name of an APL object from the workspace \"^0\":" $"02"  /* [4] staticText {8, 8, 55, 283}, disabled, pad byte $02 */
	$"0000 0000 0050 0008 00C0 00AD 8002 084E"  /* [5] userItem {80, 8, 192, 173}, disabled, 2 data bytes */
	$"0000 0000 00C8 0008 00D8 0128 8823" "Or, enter the name of a new object:" $"10"  /* [6] staticText {200, 8, 216, 296}, disabled, pad byte $10 */
	$"0000 0000 0038 0008 0048 0088 0610" "Defined function"  /* [7] radioButton {56, 8, 72, 136} */
	$"0000 0000 0038 0098 0048 0120 0610" "Character vector"  /* [8] radioButton {56, 152, 72, 288} */
};

/* 2 items: OK; ^0^1^2^3 */
resource 'DITL' (338, "Msg", purgeable) {
	{
		/* [1] */ {5, 8, 25, 63}, Button { enabled, "OK" },
		/* [2] */ {8, 72, 40, 480}, StaticText { disabled, "^0^1^2^3" }
	}
};

/* 4 items: Print; Cancel; userItem; Select the objects you wish to print fro */
data 'DITL' (339, "PrObj", purgeable) {
	$"0003"  /* 4 items */
	$"0000 0000 0048 00E8 005C 0124 0405" "Print" $"00"  /* [1] button {72, 232, 92, 292} */
	$"0000 0000 0078 00E8 008C 0124 0406" "Cancel"  /* [2] button {120, 232, 140, 292} */
	$"0000 0000 0030 0010 00B0 00D0 8002 8300"  /* [3] userItem {48, 16, 176, 208}, disabled, 2 data bytes */
	$"0000 0000 0008 0010 0028 0128 883D" "Select the objects you wish to print from the workspace \"^0\":" $"29"  /* [4] staticText {8, 16, 40, 296}, disabled, pad byte $29 */
};

/* 4 items: Pause; Continue; Cancel; Printing in progress. To cancel, hold th */
data 'DITL' (340, "Prog", purgeable) {
	$"0003"  /* 4 items */
	$"0000 0000 007A 0009 008E 0045 0405" "Pause" $"D3"  /* [1] button {122, 9, 142, 69}, pad byte $D3 */
	$"0000 0000 007C 0057 0090 0093 0408" "Continue"  /* [2] button {124, 87, 144, 147} */
	$"0000 0000 007F 00AD 0093 00E9 0406" "Cancel"  /* [3] button {127, 173, 147, 233} */
	$"0000 0000 0008 0004 002B 0112 884D" "Printing in progress. To cancel, hold the Command key down and type a period." $"00"  /* [4] staticText {8, 4, 43, 274}, disabled */
};

/* 11 items: OK; Cancel; Display Object Sizes; Display Object Values; Include Page Numbers; Include Date and Time; Display One Object Per Pa… */
data 'DITL' (342, "Fmt", purgeable) {
	$"000A"  /* 11 items */
	$"0000 0000 0088 0138 009C 0174 0402" "OK"  /* [1] button {136, 312, 156, 372} */
	$"0000 0000 00A8 0138 00BC 0174 0406" "Cancel"  /* [2] button {168, 312, 188, 372} */
	$"0000 0000 0090 0018 00A0 00B0 0514" "Display Object Sizes"  /* [3] checkBox {144, 24, 160, 176} */
	$"0000 0000 00A0 0018 00B0 00B8 0515" "Display Object Values" $"20"  /* [4] checkBox {160, 24, 176, 184}, pad byte $20 */
	$"0000 0000 0038 0018 0048 00C8 0514" "Include Page Numbers"  /* [5] checkBox {56, 24, 72, 200} */
	$"0000 0000 0048 0018 0058 00C0 0515" "Include Date and Time" $"0C"  /* [6] checkBox {72, 24, 88, 192}, pad byte $0C */
	$"0000 0000 00B0 0018 00C0 00E8 051B" "Display One Object Per Page" $"4E"  /* [7] checkBox {176, 24, 192, 232}, pad byte $4E */
	$"0000 0000 0058 0018 0068 00D8 0516" "Include Workspace Name"  /* [8] checkBox {88, 24, 104, 216} */
	$"0000 0000 0020 0008 0032 0175 900E" "MacAPL Listing"  /* [9] editText {32, 8, 50, 373}, disabled */
	$"0000 0000 0008 0008 0019 0158 8831" "Heading and Format Options for all printed pages:" $"00"  /* [10] staticText {8, 8, 25, 344}, disabled */
	$"0000 0000 0078 0008 0088 0118 8827" "Format Options for \"Print APL Objects\0xC9\"" $"28"  /* [11] staticText {120, 8, 136, 280}, disabled, pad byte $28: Format Options for "Print APL Objects…" */
};

/* 1 items: Can't locate the reference file (or you */
resource 'DITL' (343, "RfMsg", purgeable) {
	{
		/* [1] */ {1, 1, 41, 505}, StaticText { disabled, "Can't locate the reference file (or you held the Option key while selecting from the menu). Specify a file to use or click \"Cancel\"." }
	}
};

/* 2 items: OK; Can't edit this object - ^0. Select anot */
resource 'DITL' (344, "EdErr", purgeable) {
	{
		/* [1] */ {16, 10, 36, 65}, Button { enabled, "OK" },
		/* [2] */ {5, 77, 54, 459}, StaticText { disabled, "Can't edit this object - ^0. Select another or Cancel." }
	}
};

/* 5 items: Copy; Cancel; Protected; userItem; Select the objects to copy from "^0" int */
data 'DITL' (345, "Copy", purgeable) {
	$"0004"  /* 5 items */
	$"0000 0000 0068 00C8 007C 0104 0404" "Copy"  /* [1] button {104, 200, 124, 260} */
	$"0000 0000 0098 00C8 00AC 0104 0406" "Cancel"  /* [2] button {152, 200, 172, 260} */
	$"0000 0000 0040 00C8 0050 0120 0509" "Protected" $"65"  /* [3] checkBox {64, 200, 80, 288}, pad byte $65 */
	$"0000 0000 0030 0008 00D0 00B0 8002 5F20"  /* [4] userItem {48, 8, 208, 176}, disabled, 2 data bytes */
	$"0000 0000 0008 0008 0028 0120 882F" "Select the objects to copy from \"^0\" into \"^1\":" $"20"  /* [5] staticText {8, 8, 40, 288}, disabled, pad byte $20 */
};

/* 1 items: Select the workspace file you want to co */
resource 'DITL' (346, "CopP", purgeable) {
	{
		/* [1] */ {1, 3, 17, 340}, StaticText { disabled, "Select the workspace file you want to copy from:" }
	}
};

/* 4 items: OK; Cancel; userItem; Select the objects to ^0 from "^1": */
data 'DITL' (347, "Gen", purgeable) {
	$"0003"  /* 4 items */
	$"0000 0000 0050 00C8 0064 0104 0402" "OK"  /* [1] button {80, 200, 100, 260} */
	$"0000 0000 0098 00C8 00AC 0104 0406" "Cancel"  /* [2] button {152, 200, 172, 260} */
	$"0000 0000 0030 0008 00D0 00B0 8002 0000"  /* [3] userItem {48, 8, 208, 176}, disabled, 2 data bytes */
	$"0000 0000 0008 0008 0028 0120 8823" "Select the objects to ^0 from \"^1\":" $"65"  /* [4] staticText {8, 8, 40, 288}, disabled, pad byte $65 */
};

/* 2 items: OK; Can't start printing. Make sure there is */
resource 'DITL' (348, "PrErr", purgeable) {
	{
		/* [1] */ {88, 120, 108, 180}, Button { enabled, "OK" },
		/* [2] */ {8, 8, 80, 288}, StaticText { disabled, "Can't start printing. Make sure there is a printer driver file in the System Folder, and that you have used the Chooser desk accessory to select the printer." }
	}
};

/* 2 items: OK; Can't define the function - ^0. Change l */
data 'DITL' (349, "DefErr", purgeable) {
	$"0001"  /* 2 items */
	$"0000 0000 0010 000A 0024 0041 0402" "OK"  /* [1] button {16, 10, 36, 65} */
	$"0000 0000 0005 004D 0036 01CB 8855" "Can't define the function - ^0. Change line ^1 or choose \"Undo\" from the \"Edit\" menu." $"B5"  /* [2] staticText {5, 77, 54, 459}, disabled, pad byte $B5 */
};

/* 15 items: OK; Cancel; AppleTalk; Modem port; Printer port; 300; 1200; 2400; 4800; 9600; 19200; Network Setup; staticText; User name:; edi… */
data 'DITL' (350, "NetSet") {
	$"000E"  /* 15 items */
	$"0000 0000 0040 0018 0054 0054 0402" "OK"  /* [1] button {64, 24, 84, 84} */
	$"0000 0000 0060 0018 0074 0054 0406" "Cancel"  /* [2] button {96, 24, 116, 84} */
	$"0000 0000 0020 0008 0030 0060 0609" "AppleTalk" $"00"  /* [3] radioButton {32, 8, 48, 96} */
	$"0000 0000 0020 0070 0030 00D8 060A" "Modem port"  /* [4] radioButton {32, 112, 48, 216} */
	$"0000 0000 0020 00E0 0030 0148 060C" "Printer port"  /* [5] radioButton {32, 224, 48, 328} */
	$"0000 0000 0040 0070 0050 00A8 0603" "300" $"00"  /* [6] radioButton {64, 112, 80, 168} */
	$"0000 0000 0040 00B8 0050 00F0 0604" "1200"  /* [7] radioButton {64, 184, 80, 240} */
	$"0000 0000 0040 0100 0050 0138 0604" "2400"  /* [8] radioButton {64, 256, 80, 312} */
	$"0000 0000 0050 0070 0060 00A8 0604" "4800"  /* [9] radioButton {80, 112, 96, 168} */
	$"0000 0000 0050 00B8 0060 00F0 0604" "9600"  /* [10] radioButton {80, 184, 96, 240} */
	$"0000 0000 0050 0100 0060 0140 0605" "19200" $"48"  /* [11] radioButton {80, 256, 96, 320}, pad byte $48 */
	$"0000 0000 0006 0071 0018 00DC 880D" "Network Setup" $"65"  /* [12] staticText {6, 113, 24, 220}, disabled, pad byte $65 */
	$"0000 0000 0007 00E9 0017 0131 8800" ""  /* [13] staticText {7, 233, 23, 305}, disabled */
	$"0000 0000 0086 002A 0097 0078 880A" "User name:"  /* [14] staticText {134, 42, 151, 120}, disabled */
	$"0000 0000 0085 007C 0095 012C 9000" ""  /* [15] editText {133, 124, 149, 300}, disabled */
};

/* 7 items: Send; Lookup; Message text; userItem; To send a message:; Network User List; Highlight the user(s) you want to send t */
resource 'DITL' (351, "NetMsg") {
	{
		/* [1] */ {120, 8, 140, 68}, Button { enabled, "Send" },
		/* [2] */ {120, 88, 140, 148}, Button { enabled, "Lookup" },
		/* [3] */ {80, 168, 128, 488}, EditText { disabled, "Message text" },
		/* [4] */ {24, 8, 112, 136}, UserItem { disabled },
		/* [5] */ {0, 168, 16, 488}, StaticText { disabled, "To send a message:" },
		/* [6] */ {0, 8, 16, 160}, StaticText { disabled, "Network User List" },
		/* [7] */ {24, 168, 72, 488}, StaticText { disabled, "Highlight the user(s) you want to send to.\0x0DEnter your message below then click \"Send\".\0x0DClick \"Lookup\" to update the user list." }
	}
};

/* 2 items: OK; Your network name must be nonblank and l */
resource 'DITL' (352, "BadUsr") {
	{
		/* [1] */ {67, 18, 87, 78}, Button { enabled, "OK" },
		/* [2] */ {16, 96, 88, 240}, StaticText { disabled, "Your network name must be nonblank and less than 32 characters long." }
	}
};
