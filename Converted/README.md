# MacAPL 2.11 documents, converted to Unicode

| File | Source |
|---|---|
| `Reference.txt` | `MacAPL/Reference` (APL‑font text, CR line endings) → UTF‑8, LF |
| `MacAPL Summary.md` | `MacAPL/MacAPL Summary` (MacWrite 4.5/5 document) → Markdown |
| `images/` | The three real PICT figures from the Summary, rendered to PNG |
| `tools/` | The converter scripts (Python 3, no dependencies) |

## How the APL characters were mapped

The MacAPL "APL" font (FOND 242) stores APL symbols at Mac Roman code points.
For example, byte `0xC2` (`¬`) is drawn as `⎕` and `0xD2` (`“`) as `←`.
The byte‑to‑Unicode table in `tools/aplmap.py` was built from the symbol
headings in the Reference file. Each entry was then checked against the
glyph bitmaps in the font itself (`APL Font`, FONT 31000).

In the Summary, the APL mapping applies only to text set in the APL font.
Prose in New York is plain Mac Roman.

Glyphs that differ from what you might expect:

- `^` (0x5E) is iota `⍳`, not caret.
- `0xC9`, called "Left tack" in the Reference, is drawn as `⊢`.
  `0xBE`, called "Right tack", is drawn as `⊣`. The glyph shape was used.
- `0xEF` "locked delta" is a ∆ with a tilde through it. Unicode has no such
  character, so it is written as `∆̴` (∆ + U+0334).
- `0xEB` "Synonym" has no Unicode equivalent. It is approximated as `Ⅎ`.
- `⌾` (bullseye) is used in the documents as a placeholder for "any
  scalar dyadic function", as in `⌾/B` and `A∘.⌾B`.

## Summary conversion notes

- APL code paragraphs became ```` ```apl ```` blocks. Tabbed `⍝` comments
  are aligned at column 32.
- The 11 other "pictures" in the MacWrite file are blank full‑width
  spacers (13‑byte PICTs whose frame reads `MAGICPIC`), so they were dropped.
- The header and footer are empty.
