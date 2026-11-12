# CODE 4 notes

## Reconstruction choices
- `ReportAPLError(err, line, pos)`: `line` and `pos` are the frame slots of the line shown and its caret position. The reconstruction uses the parameters as those variables.
- `ToggleZoom` copies portRect into an unused local. The copy is left out because it is a dead store.

## Bugs
- `DrawFnLineNumbers`: in ANALYSIS.md §9.
