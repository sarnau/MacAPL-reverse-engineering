* SaveChanges.r -- ALRT 326 "Save changes?" (kAlertSaveChanges), RMaker 2.0 source.
* MacAPL asks for it but doesn't have it: CloseWorkspace (CODE 6) calls Alert(326) when
* a changed workspace is closed and the "MacAPL Key" file is there, after
* ParamText(window title, "", "", ""). MacAPL's file has only the alert's items, DITL 327
* "Chg": 1 Yes, 2 No, 3 Cancel, 4 the text 'Save "^0" before closing?', ^0 being the
* workspace's name. So the key file supplied the ALRT; this one is a reconstruction.
* CloseWorkspace saves on 1 (Yes, through CODE 47), keeps the window on 3 (Cancel) and
* closes without saving on anything else (No).
* save_changes.py reads this file for the key file (tools/make_key.py) and the saver
* build (consulair/link/build_app.py --saver), and checks it with RMaker.

SaveChanges.rsrc
RSRC????

TYPE ALRT
* ALRT 326 "Chg", purgeable, as MacAPL's other alerts. The rectangle holds DITL 327
* (its items reach (104,223)) with MacAPL's margins, centred on a 512-pixel screen;
* stages 4444 as all of MacAPL's alerts: the box drawn, item 1 (Yes) the default, no
* sound
Chg,326 (32)
80 130 196 380
327
4444
