/*
	AUTOMATE.h — scripted input for Mini vMac (added for the Defender of the Crown
	recompilation project; this copy extended for MacAPL's screenshots: keymod, more
	characters for type). Included by OSGLUCCO.m; Automate_Tick() runs once per
	emulated tick from DoneWithDrawingForTick().

	Script file: $MVM_SCRIPT, one command per line:
		wait N            wait N emulated ticks
		key HEX           press and release Mac key code HEX (MKC_*)
		cmd C             Command-C (C = letter or digit)
		type TEXT         type ASCII text: the printable characters of a US keyboard
		                  (Shift added where needed)
		keymod MODS HEX   press Mac key code HEX with modifiers MODS (any of s, o, c:
		                  Shift, Option, Command; - for none), release all next tick
		ret               Return key
		mouse H V         move the mouse to (H,V)
		click             mouse click (down one tick, up next tick)
		down / up         mouse button down / up
		shot PATH         write the screen as a PBM file
		dump PATH         write the emulated RAM to PATH
		fast / slow       emulation speed all-out / 1x
		log TEXT          append TEXT to $MVM_LOG
		quit              force the emulated Mac off and exit

	While a script runs, the host mouse and keyboard are ignored (AutomateOwnsInput,
	declared in OSGLUCCO.m by setup_minivmac.sh): otherwise moving the host pointer while
	Mini vMac is the active app moves the emulated mouse, and a scripted click lands there.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern ui3p RAM;
#ifdef kRAM_Size
#define AUTO_RAM_SIZE kRAM_Size
#elif defined(kRAMa_Size) && defined(kRAMb_Size)
#define AUTO_RAM_SIZE (kRAMa_Size + kRAMb_Size)
#elif defined(kRAMa_Size)
#define AUTO_RAM_SIZE kRAMa_Size
#else
#define AUTO_RAM_SIZE 0x400000
#endif
LOCALVAR FILE *auto_f = NULL;
LOCALVAR unsigned char auto_prev_screen[vMacScreenWidth / 8 * vMacScreenHeight];
LOCALVAR long auto_idle_need = 0, auto_idle_count = 0, auto_idle_timeout = 0;
LOCALVAR unsigned long auto_mac_target = 0;
LOCALVAR int auto_mac_wait = 0;
LOCALVAR int auto_inited = 0;
LOCALVAR long auto_wait = 0;
LOCALVAR long auto_tick = 0;
LOCALVAR int auto_rel_key = -1, auto_rel_cmd = 0, auto_rel_shift = 0, auto_rel_opt = 0, auto_rel_mouse = 0;
LOCALVAR char auto_type[256];
LOCALVAR int auto_type_pos = 0, auto_type_len = 0;

LOCALPROC Automate_Log(const char *s)
{
	char *p = getenv("MVM_LOG");
	if (p) {
		FILE *f = fopen(p, "a");
		if (f) { fprintf(f, "[%ld] %s\n", auto_tick, s); fclose(f); }
	}
}

LOCALFUNC int Automate_CharKey(int c, int *shift)
{
	static const unsigned char letters[26] = {
		MKC_A, MKC_B, MKC_C, MKC_D, MKC_E, MKC_F, MKC_G, MKC_H, MKC_I, MKC_J, MKC_K, MKC_L, MKC_M,
		MKC_N, MKC_O, MKC_P, MKC_Q, MKC_R, MKC_S, MKC_T, MKC_U, MKC_V, MKC_W, MKC_X, MKC_Y, MKC_Z };
	static const unsigned char digits[10] = {
		MKC_0, MKC_1, MKC_2, MKC_3, MKC_4, MKC_5, MKC_6, MKC_7, MKC_8, MKC_9 };
	*shift = 0;
	if (c >= 'a' && c <= 'z') return letters[c - 'a'];
	if (c >= 'A' && c <= 'Z') { *shift = 1; return letters[c - 'A']; }
	if (c >= '0' && c <= '9') return digits[c - '0'];
	switch (c) {
		case ' ': return MKC_Space;
		case '.': return MKC_Period;
		case ',': return MKC_Comma;
		case '/': return MKC_Slash;
		case '-': return MKC_Minus;
		case '_': *shift = 1; return MKC_Minus;
		case '=': return MKC_Equal;
		case '+': *shift = 1; return MKC_Equal;
		case ';': return MKC_SemiColon;
		case ':': *shift = 1; return MKC_SemiColon;
		case '\'': return MKC_SingleQuote;
		case '"': *shift = 1; return MKC_SingleQuote;
		case '[': return MKC_LeftBracket;
		case '{': *shift = 1; return MKC_LeftBracket;
		case ']': return MKC_RightBracket;
		case '}': *shift = 1; return MKC_RightBracket;
		case '\\': return MKC_BackSlash;
		case '|': *shift = 1; return MKC_BackSlash;
		case '`': return MKC_Grave;
		case '~': *shift = 1; return MKC_Grave;
		case '<': *shift = 1; return MKC_Comma;
		case '>': *shift = 1; return MKC_Period;
		case '?': *shift = 1; return MKC_Slash;
		case '!': *shift = 1; return MKC_1;
		case '@': *shift = 1; return MKC_2;
		case '#': *shift = 1; return MKC_3;
		case '$': *shift = 1; return MKC_4;
		case '%': *shift = 1; return MKC_5;
		case '^': *shift = 1; return MKC_6;
		case '&': *shift = 1; return MKC_7;
		case '*': *shift = 1; return MKC_8;
		case '(': *shift = 1; return MKC_9;
		case ')': *shift = 1; return MKC_0;
	}
	return -1;
}

LOCALFUNC unsigned long Automate_MacTicks(void)
{
	unsigned char *p = RAM + 0x16A;
	return ((unsigned long)p[0] << 24) | ((unsigned long)p[1] << 16) | (p[2] << 8) | p[3];
}

LOCALPROC Automate_Dump(const char *path)
{
	FILE *f = fopen(path, "wb");
	if (f) {
		fwrite(RAM, 1, AUTO_RAM_SIZE, f);
		fclose(f);
	}
}

LOCALPROC Automate_Shot(const char *path)
{
	FILE *f = fopen(path, "wb");
	if (f) {
		fprintf(f, "P4\n%d %d\n", vMacScreenWidth, vMacScreenHeight);
		fwrite(GetCurDrawBuff(), 1, vMacScreenWidth / 8 * vMacScreenHeight, f);
		fclose(f);
	}
}

LOCALPROC Automate_Tick(void)
{
	char line[512];

	if (! auto_inited) {
		char *p = getenv("MVM_SCRIPT");
		auto_inited = 1;
		if (p) auto_f = fopen(p, "r");
		if (auto_f) { AutomateOwnsInput = trueblnr; Automate_Log("automation started"); }
	}
	if (! auto_f) return;
	auto_tick++;

	/* release keys / mouse pressed in the previous tick */
	if (auto_rel_key >= 0 || auto_rel_mouse) {
		if (auto_rel_key >= 0) Keyboard_UpdateKeyMap(auto_rel_key, falseblnr);
		if (auto_rel_cmd) Keyboard_UpdateKeyMap(MKC_Command, falseblnr);
		if (auto_rel_shift) Keyboard_UpdateKeyMap(MKC_Shift, falseblnr);
		if (auto_rel_opt) Keyboard_UpdateKeyMap(MKC_Option, falseblnr);
		if (auto_rel_mouse) MyMouseButtonSet(falseblnr);
		auto_rel_key = -1; auto_rel_cmd = auto_rel_shift = auto_rel_opt = auto_rel_mouse = 0;
		auto_wait = 2;      /* give the Mac a moment between keystrokes */
		return;
	}
	if (auto_wait > 0) { auto_wait--; return; }
	if (auto_mac_wait) {
		if (Automate_MacTicks() < auto_mac_target) return;
		auto_mac_wait = 0;
	}
	if (auto_idle_need > 0) {
		unsigned char *scr = (unsigned char *)GetCurDrawBuff();
		{
			int k, diff = 0;
			for (k = 0; k < (int)sizeof(auto_prev_screen); k++)
				if (scr[k] != auto_prev_screen[k]) diff++;
			/* a blinking text caret changes a dozen bytes or so: count as idle */
			if (diff <= 24) auto_idle_count++;
			else auto_idle_count = 0;
			memcpy(auto_prev_screen, scr, sizeof(auto_prev_screen));
		}
		if (--auto_idle_timeout <= 0) { Automate_Log("waitidle timeout"); auto_idle_need = 0; }
		else if (auto_idle_count < auto_idle_need) return;
		auto_idle_need = 0;
	}

	/* pending typed characters */
	if (auto_type_pos < auto_type_len) {
		int shift, k = Automate_CharKey(auto_type[auto_type_pos++], &shift);
		if (k >= 0) {
			if (shift) Keyboard_UpdateKeyMap(MKC_Shift, trueblnr);
			Keyboard_UpdateKeyMap(k, trueblnr);
			auto_rel_key = k; auto_rel_shift = shift;
		}
		return;
	}

	while (fgets(line, sizeof(line), auto_f)) {
		char *nl = strchr(line, '\n');
		if (nl) *nl = 0;
		if (line[0] == 0 || line[0] == '#') continue;
		if (0 == strncmp(line, "wait ", 5)) { auto_wait = atol(line + 5); return; }
		if (0 == strncmp(line, "key ", 4)) {
			int k = (int)strtol(line + 4, NULL, 16);
			Keyboard_UpdateKeyMap(k, trueblnr); auto_rel_key = k; return;
		}
		if (0 == strncmp(line, "keymod ", 7)) {
			/* keymod MODS HEX: modifiers down, then the key; all up next tick */
			char mods[8] = "", *end;
			int k;
			char *q = line + 7;
			while (*q == ' ') q++;
			{ int n = 0; while (*q && *q != ' ' && n < 7) mods[n++] = *q++; mods[n] = 0; }
			k = (int)strtol(q, &end, 16);
			if (end != q) {
				if (strchr(mods, 'c')) { Keyboard_UpdateKeyMap(MKC_Command, trueblnr); auto_rel_cmd = 1; }
				if (strchr(mods, 's')) { Keyboard_UpdateKeyMap(MKC_Shift, trueblnr); auto_rel_shift = 1; }
				if (strchr(mods, 'o')) { Keyboard_UpdateKeyMap(MKC_Option, trueblnr); auto_rel_opt = 1; }
				Keyboard_UpdateKeyMap(k, trueblnr); auto_rel_key = k;
				return;
			}
			Automate_Log(line);   /* malformed: log it */
			continue;
		}
		if (0 == strcmp(line, "ret")) { Keyboard_UpdateKeyMap(MKC_Return, trueblnr); auto_rel_key = MKC_Return; return; }
		if (0 == strncmp(line, "cmd ", 4)) {
			int shift, k = Automate_CharKey(line[4] | 0x20, &shift);
			if (k >= 0) {
				Keyboard_UpdateKeyMap(MKC_Command, trueblnr);
				Keyboard_UpdateKeyMap(k, trueblnr);
				auto_rel_key = k; auto_rel_cmd = 1;
			}
			return;
		}
		if (0 == strncmp(line, "type ", 5)) {
			strncpy(auto_type, line + 5, sizeof(auto_type) - 1);
			auto_type_len = (int)strlen(auto_type); auto_type_pos = 0;
			return;
		}
		if (0 == strncmp(line, "mouse ", 6)) {
			int h = 0, v = 0;
			sscanf(line + 6, "%d %d", &h, &v);
			MyMousePositionSet(h, v);
			continue;
		}
		if (0 == strcmp(line, "click")) { MyMouseButtonSet(trueblnr); auto_rel_mouse = 1; return; }
		if (0 == strcmp(line, "down")) { MyMouseButtonSet(trueblnr); return; }
		if (0 == strcmp(line, "up")) { MyMouseButtonSet(falseblnr); return; }
		if (0 == strncmp(line, "shot ", 5)) { Automate_Shot(line + 5); continue; }
		if (0 == strncmp(line, "dump ", 5)) { Automate_Dump(line + 5); continue; }
		if (0 == strncmp(line, "waitidle ", 9)) {
			sscanf(line + 9, "%ld %ld", &auto_idle_need, &auto_idle_timeout);
			auto_idle_count = 0; memset(auto_prev_screen, 0, sizeof(auto_prev_screen));
			return;
		}
		if (0 == strncmp(line, "waitmac ", 8)) {
			auto_mac_target = Automate_MacTicks() + strtoul(line + 8, NULL, 10); auto_mac_wait = 1; return;
		}
		if (0 == strcmp(line, "logticks")) {
			char b[64]; sprintf(b, "mac ticks %lu", Automate_MacTicks()); Automate_Log(b); continue;
		}
		if (0 == strcmp(line, "fast")) { SpeedValue = (ui3b) -1; continue; }
		if (0 == strcmp(line, "slow")) { SpeedValue = 0; continue; }
		if (0 == strncmp(line, "log ", 4)) { Automate_Log(line + 4); continue; }
		if (0 == strcmp(line, "quit")) {
			Automate_Log("quit");
			fclose(auto_f); auto_f = NULL; AutomateOwnsInput = falseblnr;
			ForceMacOff = trueblnr;
			return;
		}
		Automate_Log(line);   /* unknown command: log it */
	}
	/* end of script: stop processing */
	fclose(auto_f); auto_f = NULL;
	Automate_Log("end of script");
}
