# Capture: the menus, Help, Saved Game, Custom Level and the setup name field

A live recording that walks Gridz's front end with the mouse and keyboard and takes a screenshot after each step. It ends when Gridz quits with error −108 (out of memory) as the new game loads, at tick 47989. It uses no pokes.

## Files

- `shots/TICK-NAME.png`: one screenshot per step, named by the tick it was taken at. All are PNG8 except `029052-cs-esc.png`, which didn't re-encode losslessly and is kept as captured.
- `steps.jsonl`: one row per step, in order: `name`, `kind` (`click`, `key` or `wait`), `x`/`y` for clicks, `key` for keys, `press` (the tick the button or key went down), `tick` and `shot`. A click steers the cursor there (at most 12 px a tick), holds the button 4 ticks, then waits.
- `keys.jsonl`: every `KeyMap` change, from a replay; typed name characters go down 1–7 ticks after they were sent; some wait behind the previous key's queued delay.
- `states.jsonl`: every `Controller::CheckState` (frame pc code+0x5e994: `this` is the controller, `newState` is r4) and every `DoClick` (code+0x29c30) in the run, with tick and icount.
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording, as for every capture. `state.jsonl` has a row per pass (ChangeTime, code+0x5d7d0).

## Timeline

| Tick | Step |
|---|---|
| 4766 | Main menu. |
| 5060–6719 | Options: ↑ ×12, ↓ ×2, Option-↑, then clicks on the left ball (45,213), the middle ball (170,228), the speaker (200,335), the dots (95,342), the screen size (525,225) six times, which cycles back to 640×480, and Done (583,425). |
| 7119 | Main menu again. |
| 7597–8482 | Help hub (85,95), then How To Play (317,75). |
| 8792–25022 | Next (375,430) on each page. Each step waits 900 ticks for the page to load. The last page, a Last Contact ad, appears at 25022; Next on it shows the same page again (25927, 26832, 27737 differ only in the menu bar clock). |
| 28668 | Previous (245,430): "how is NetGridz different from Gridz?". |
| 28992 | A click at (320,460) misses the Done ball and opens the Mac OS Control Strip's Remote Access menu; Escape closes it (29052). |
| 29467 | Done (322,449) returns to the Help hub; its DONE (460,405) returns to the main menu (29898). |
| 30340–31840 | Saved Game (448,205). The help line reads "Click here to continue a previous game." while it loads; the list is empty ("choose a saved game", no rows). |
| 33081 | Cancel (475,430) returns to the main menu. |
| 34609 | Custom Level (418,300): the game setup screen with Timed Nodes, Hacker Blips, Smarter Enemies, Tokens, Grid Size and Computer Players. |
| 35838 | Cancel. |
| 38185 | New Game (345,180): the player setup screen, name "Harness". |
| 38257–38395 | Backspace and typing do nothing: the name isn't a text field. |
| 38629 | Clicking the name ball (580,281) opens "Please enter your new name." |
| 38895–39129 | Typed "The quick brown fox Jumps over 0123456789", then OK (434,281). The setup screen draws it in its yellow bold font, clipped at the arrow after "012". |
| 39364–39732 | Name changed to "3456789 a lazy dog", which shows the remaining digits and the letters a, d, g, l, y and z. |
| 45263 | OK (555,432) starts the game. |
| 45398 | The File menu holds only Pause and Quit, so a game can't be saved from it. |
| 45485–47989 | "Error Code: −108. From: Sound Set Failed To Load." OK quits Gridz to the Finder. |

## What it shows

- **Help leaks memory, and enough of it ends the session.** Each help page makes a new controller, about 0.9 MB above the last one (`states.jsonl`: 0xdd23be0 at tick 8555, 0xe0ee3f0 at 9643, 0xeb67fa0 at 27770, 0xf172200 at 35886). After some 20 pages and the other screens, the new game can't load its sound set and Gridz quits with −108. A short session doesn't hit this; the clone needn't reproduce it.
- **Saved Game with no saved games** shows the empty list screen. This capture has no saved game to open, because the File menu can't save one.

## The name dialog's field (`name-dialog.jsonl`, fitted rule R9)

From a replay with `examples/gridz_name_dialog_regions.json` over ticks 38400–38690, one row per hit of `ChangePlayerName` (code+0x3edd0), `TextBackground::GetText`, `DoEnterStringDialog` (code+0x8d490), `ESOpenThisDialog` (code+0x8da80), `PutDlgString` (code+0xf4a0), `SetDialogItemText` and `SelectDialogItemText`, with the Pascal string each gets.

- **The code fills in the name and selects it.** At 38437 `ChangePlayerName` reads "Harness" from the setup screen and passes it to `DoEnterStringDialog`. At 38440 `PutDlgString(dlg, 3, "Harness", 1)` calls `SetDialogItemText` with "Harness" and `SelectDialogItemText(dlg, 3, 0, 0x7fff)`.
- **The field still draws empty.** In the 38629 screenshot, and in every replay frame until typing starts at 38630, the field's pixels are all #F8F8F8: no text and no selection highlight.
- The first keystroke replaces the selected "Harness": the field then reads "The quick…" with no "Harness" in it. So an empty field that typing fills matches what the player sees.
- Why "Harness" doesn't draw is unknown. Pressing an arrow key before typing, which would drop the selection, is the test that would tell.

## Object ids from launch (`frontend-object-ids.jsonl`)

From a replay of the whole run with `examples/gridz_object_id_frontend_regions.json`, in the format of play-1's `frontend-object-ids.jsonl` (see its README): every `GDCObject` made and destroyed with ids and three levels of callers, every `TextBackground::SetText` that changes text (the help line included), `DoClick` and `ChangeTime`. The game makes 3211 objects (ids 1–3211) and destroys 3198. The last id is made at tick 39786; from there to the −108 error at 47989 no object is made.

Objects made per step of `steps.jsonl` (from that step's press to the next): 291 before the main menu; Options 33, its Done 115; Help 60, How to Play 76, each further page 31–160 (the Help hub's Done 116); Saved Game 185, its Cancel 116; Custom Level 105, its Cancel 116; New Game 71; the name dialog's OK 1; the setup screen's OK 3.


## Text calls on the name steps (`stringwidth.jsonl`)

Ticks 38180–39740, from a replay of the recording with `examples/gridz_stringwidth_glue_regions.json` and the Toolbox glue hooked: `SetPort` (code+0xa1728, `port`), `TextFont`, `TextSize`, `TextFace`, `TextMode` (code+0xa16e0, 0xa16f8, 0xa1710, 0xa1b60, `value`), `DrawString` (code+0xa1908, `text`, with the current port's font, size and face), `StringWidth` (glue code+0xa1b48, `text`, `width` as returned, `returnTick`) and `TextBackground::SetText:StringWidth` (code+0x90a68, right after the call: `width`, the text, `portRect`, its TextStyle `font`/`size`/`style`, and `moveToH`, the short at r29+0x10a: on these steps the TextBackground's positioning mode, not a pen position), plus `ChangeTime` rows (`now`). Only the sample text calls StringWidth: "The quick brown fox Jumps over 0123456789" is 452 and "3456789 a lazy dog" 198 in Geneva 18 bold, both in a 504-wide port with `moveToH` 17 (0x11, centred): the engine thread places the first one's ink at x 156 = 381 − (452 >> 1) + its T's 1-pixel bearing. The two help lines, "Choose your color, enter your name, and click “OK”." and "Click here to choose a new player name.", are drawn with `DrawString` (Geneva 9 bold, caller code+0x4b788) without a StringWidth call on these steps.
