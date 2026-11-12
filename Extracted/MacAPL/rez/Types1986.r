/* Types1986.r - resource templates as of 1986 (Inside Macintosh I-III, MPW Types.r).
 * Written by Converted/tools/derez.py. These are the original formats: ALRT, DLOG
 * and WIND have no auto-position word, and SIZE is the 10-byte MultiFinder 1.0 form. */

type 'STR '  { pstring; };
type 'STR#'  { integer = $$CountOf(strings); array strings { pstring; }; };
type 'APLi'  {                 /* MacAPL's signature resource, read by quad-VERSION */
	pstring;                       /* owner string */
	longint; longint;              /* version */
	longint;                       /* serial number */
};

type 'WIND' {
	rect;
	integer documentProc, dBoxProc, plainDBox, altDBoxProc, noGrowDocProc,
		zoomDocProc = 8, zoomNoGrow = 12, rDocProc = 16;
	byte invisible, visible;
	fill byte;
	byte noGoAway, goAway;
	fill byte;
	unsigned hex longint;          /* refCon */
	pstring;                       /* title */
};

type 'DLOG' {
	rect;
	integer documentProc, dBoxProc, plainDBox, altDBoxProc, noGrowDocProc,
		zoomDocProc = 8, zoomNoGrow = 12, rDocProc = 16;
	byte invisible, visible;
	fill byte;
	byte noGoAway, goAway;
	fill byte;
	unsigned hex longint;          /* refCon */
	integer;                       /* DITL id */
	pstring;                       /* title */
};

type 'ALRT' {
	rect;
	integer;                       /* DITL id */
	array [4] {                    /* stages 4, 3, 2, 1 (high nibble first) */
		boolean OK, Cancel;
		boolean invisible, visible;
		unsigned bitstring[2] silent, sound1, sound2, sound3;
	};
};

type 'DITL' {
	integer = $$CountOf(items) - 1;
	array items {
		fill long;                 /* handle placeholder */
		rect;
		switch {
		case UserItem:
			boolean enabled, disabled;
			key bitstring[7] = 0;
			fill byte;
		case Button:
			boolean enabled, disabled;
			key bitstring[7] = 4;
			pstring;
		case CheckBox:
			boolean enabled, disabled;
			key bitstring[7] = 5;
			pstring;
		case RadioButton:
			boolean enabled, disabled;
			key bitstring[7] = 6;
			pstring;
		case Control:
			boolean enabled, disabled;
			key bitstring[7] = 7;
			byte = 2;
			integer;
		case StaticText:
			boolean enabled, disabled;
			key bitstring[7] = 8;
			pstring;
		case EditText:
			boolean enabled, disabled;
			key bitstring[7] = 16;
			pstring;
		case Icon:
			boolean enabled, disabled;
			key bitstring[7] = 32;
			byte = 2;
			integer;
		case Picture:
			boolean enabled, disabled;
			key bitstring[7] = 64;
			byte = 2;
			integer;
		};
		align word;
	};
};

type 'MENU' {
	integer;                       /* menu id */
	integer; integer;              /* width, height: recomputed by the Menu Manager */
	integer textMenuProc = 0;      /* with the next word: the menuProc handle placeholder */
	unsigned hex integer;
	unsigned hex bitstring[31] allEnabled = 0x7FFFFFFF;
	boolean disabled, enabled;     /* the menu title */
	pstring apple = "\0x14";
	array {
		pstring;
		byte noIcon;
		char noKey = "\0x00";
		char noMark = "\0x00", check = "\0x12";
		byte plain;
	};
	byte = 0;
};

type 'CNTL' {
	rect;
	integer;                       /* value */
	byte invisible, visible;
	fill byte;
	integer;                       /* max */
	integer;                       /* min */
	integer pushButProc, checkBoxProc, radioButProc, scrollBarProc = 16;
	unsigned hex longint;          /* refCon */
	pstring;                       /* title */
};

type 'SIZE' {
	unsigned hex integer;          /* flags */
	unsigned longint;              /* preferred size */
	unsigned longint;              /* minimum size */
};

type 'FREF' { literal longint; integer; pstring; };

type 'BNDL' {
	literal longint;               /* signature */
	integer;                       /* version */
	integer = $$CountOf(types) - 1;
	array types {
		literal longint;
		integer = $$CountOf(maps) - 1;
		array maps { integer; integer; };   /* local id, resource id */
	};
};

type 'FOND' {                  /* font family (Inside Macintosh IV-36) */
	unsigned hex integer;          /* ffFlags */
	integer;                       /* ffFamID */
	integer; integer;              /* ffFirstChar, ffLastChar */
	integer; integer; integer;     /* ffAscent, ffDescent, ffLeading */
	integer;                       /* ffWidMax */
	longint; longint; longint;     /* ffWTabOff, ffKernOff, ffStylOff (0: no tables) */
	array [9] { integer; };        /* ffProperty */
	array [2] { integer; };        /* ffIntl */
	integer;                       /* ffVersion */
	integer = $$CountOf(assoc) - 1;
	array assoc { integer; integer; integer; };   /* size, style, FONT id */
};

type 'ICON' { hex string[128]; };
type 'ICN#' { array { hex string[128]; }; };
