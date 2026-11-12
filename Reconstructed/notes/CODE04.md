# CODE 4 notes

## Headers
- `ReportAPLError(err, line, pos)`: `line` and `pos` are the frame slots of the line shown and its caret position. The reconstruction uses the parameters as those variables.

## New bugs
- `DrawFnLineNumbers` ($40E04) tests `hText[teLength-1] == CR`. With empty text this reads the byte before the text.

## Uncertain
- `ToggleZoom` copies portRect into an unused local. The copy is left out because it is a dead store.
