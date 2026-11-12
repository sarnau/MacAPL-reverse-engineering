/* MENU resources of MacAPL, decompiled by Converted/tools/derez.py. */
#include "Types1986.r"

/* : About MacAPL…, APL Reference, - */
resource 'MENU' (317, "Desk", preload) {
	317,
	142, 48,  /* width, height (as last computed when saved) */
	textMenuProc,
	$F726,  /* low word of the menuProc handle placeholder */
	0b1111111111111111111111111111011,  /* items 1-31 (item n is bit n-1 from the right); disabled: 3 */
	enabled,
	apple,
	{
		/* [1] */ "About MacAPL\0xC9", noIcon, noKey, noMark, plain  /* About MacAPL… */,
		/* [2] */ "APL Reference", noIcon, "R", noMark, plain,
		/* [3] */ "-", noIcon, noKey, noMark, plain  /* disabled */
	}
};

/* File: New, Open…, Close, Save, Save As…, -, Page Setup…, Page Format…, Print Text…, Print Objects…, -, Quit */
resource 'MENU' (318, "File", preload) {
	318,
	148, 192,  /* width, height (as last computed when saved) */
	textMenuProc,
	$F726,  /* low word of the menuProc handle placeholder */
	0b1111111111111111101100111011111,  /* items 1-31 (item n is bit n-1 from the right); disabled: 6, 10, 11 */
	enabled,
	"File",
	{
		/* [1] */ "New", noIcon, "N", noMark, plain,
		/* [2] */ "Open\0xC9", noIcon, "O", noMark, plain  /* Open… */,
		/* [3] */ "Close", noIcon, "L", noMark, plain,
		/* [4] */ "Save", noIcon, "S", noMark, plain,
		/* [5] */ "Save As\0xC9", noIcon, "A", noMark, plain  /* Save As… */,
		/* [6] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [7] */ "Page Setup\0xC9", noIcon, "G", noMark, plain  /* Page Setup… */,
		/* [8] */ "Page Format\0xC9", noIcon, "F", noMark, plain  /* Page Format… */,
		/* [9] */ "Print Text\0xC9", noIcon, "T", noMark, plain  /* Print Text… */,
		/* [10] */ "Print Objects\0xC9", noIcon, "P", noMark, plain  /* disabled */  /* Print Objects… */,
		/* [11] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [12] */ "Quit", noIcon, "Q", noMark, plain
	}
};

/* Edit: Undo, -, Cut, Copy, Paste, Clear, -, APL Clipboard, -, Send to Back */
resource 'MENU' (319, "Edit", preload) {
	319,
	137, 160,  /* width, height (as last computed when saved) */
	textMenuProc,
	$CE3A,  /* low word of the menuProc handle placeholder */
	0b1111111111111111111010010000000,  /* items 1-31 (item n is bit n-1 from the right); disabled: 1, 2, 3, 4, 5, 6, 7, 9, 10 */
	enabled,
	"Edit",
	{
		/* [1] */ "Undo", noIcon, "Z", noMark, plain  /* disabled */,
		/* [2] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [3] */ "Cut", noIcon, "X", noMark, plain  /* disabled */,
		/* [4] */ "Copy", noIcon, "C", noMark, plain  /* disabled */,
		/* [5] */ "Paste", noIcon, "V", noMark, plain  /* disabled */,
		/* [6] */ "Clear", noIcon, "B", noMark, plain  /* disabled */,
		/* [7] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [8] */ "APL Clipboard", noIcon, "D", noMark, plain,
		/* [9] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [10] */ "Send to Back", noIcon, "-", noMark, plain  /* disabled */
	}
};

/* Commands: State Indicator, Interrupt Execution, -, Edit Object…, Copy Objects…, Lock Objects…, Hide Objects…, Expunge Objects… */
resource 'MENU' (320, "Cmds", preload) {
	320,
	178, 128,  /* width, height (as last computed when saved) */
	textMenuProc,
	$CE3A,  /* low word of the menuProc handle placeholder */
	0b1111111111111111111111111101011,  /* items 1-31 (item n is bit n-1 from the right); disabled: 3, 5 */
	disabled,
	"Commands",
	{
		/* [1] */ "State Indicator", noIcon, "I", noMark, plain,
		/* [2] */ "Interrupt Execution", noIcon, ".", noMark, plain,
		/* [3] */ "-", noIcon, noKey, noMark, plain  /* disabled */,
		/* [4] */ "Edit Object\0xC9", noIcon, "E", noMark, plain  /* Edit Object… */,
		/* [5] */ "Copy Objects\0xC9", noIcon, "Y", noMark, plain  /* disabled */  /* Copy Objects… */,
		/* [6] */ "Lock Objects\0xC9", noIcon, "K", noMark, plain  /* Lock Objects… */,
		/* [7] */ "Hide Objects\0xC9", noIcon, "H", noMark, plain  /* Hide Objects… */,
		/* [8] */ "Expunge Objects\0xC9", noIcon, "U", noMark, plain  /* Expunge Objects… */
	}
};
