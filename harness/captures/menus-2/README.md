# Capture: the menu bar during a game: every menu and item, Pause, and an AM clock

Gridz 1.5.1 on Mac OS 9.2.2 at 640×480, on the machine built by `make_machine.py 640x480 --rtc-base 1998-01-01T09:00:00 --name 640x480-am` (`GRIDZ_WORK=harness/work-640x480-am`). Its clock starts at 9:00 AM, so the menu-bar clock reads 9:13 AM to 9:15 AM. Gridz loads its code at `0x3e37dc40` on this machine, as on every cold-booted one; every address in `run.json` uses this base.

Level 1 starts with no pokes. Every menu is opened during the game, every enabled item is chosen, and then Quit returns to Gridz's main menu, where the menus are opened again. Ticks count from ⌘O.

## What each menu does

`HandleMenu` (code+0xfbe0) gets `r3 = menu << 16 | item`. Menu 0x81 is File, 0x85 is Controls. Releasing on a menu title, on a disabled item or on a Help or Serial Number item gives `r3 = 0`.

| Menu | Item | In the game | Result |
|---|---|---|---|
| File (0x81) | 1 Pause ⌘P | enabled | Pauses: the "paused" banner shows, the console label reads ENERGY, and the menu bar's clock shows. Choosing it again resumes. ⌘P does the same (`HandleMenu` from code+0x10c58 instead of code+0x10a2c). |
| | 3 Quit ⌘Q | enabled | Ends the game and returns to Gridz's main menu. |
| Edit | Undo, Cut, Copy, Paste, Clear | disabled | |
| | Serial Number | enabled | `r3 = 0`: nothing happens, in the game and on the main menu. |
| Controls (0x85) | 1 Use Default Controls | enabled | `HandleMenu` returns at once. No check mark next to either controls item. |
| | 2 Set Custom Controls | enabled | Opens the "Tool Palette Keys" dialog (keys 1–8; scrolling keys UP, LFT, RGT, DWN). `HandleMenu` returns when Cancel (277,403) closes it. |
| | Set InputSprocket Controls | disabled | |
| Help | About Balloon Help… | system item | The Mac OS shows a blank dialog and the game stops until Return closes it. Then `HandleMenu` gets `r3 = 0`. |
| | Show Balloons | system item | `r3 = 0`. No balloons appear and the item still reads Show Balloons. |

**While the game runs, Gridz's pull-down menus are blue**, with black enabled items and grey disabled ones, under the standard grey menu bar. **While it is paused, they are the Mac OS's standard grey menus**, and Pause has a check mark. During play the console's yellow ring covers the right end of the menu bar, clock included. Paused, the menu bar is drawn whole and the clock shows; it also shows on the main menu. On the main menu, File still lists Pause and Quit, and both look enabled; neither was chosen there.

The titles sit at x 52 (File), 90 (Edit), 141 (Controls) and 195 (Help), y 9. Item 1's row is at y 28, item 2's at y 44–49, and Serial Number at y 120.

## Object ids (`object-ids.jsonl`, audit E15)

From a third replay with a return hook on `GDCObject::GetNextObjectID` (code+0x8df0) from launch. Every call comes from the `GDCObject` constructor (code+0x8a58), with base 0, so the rows count every `GDCObject` made, menus included. Each row has `prev` (the counter at entry), the returned `id`, and `counter` and `mask` read at the return (TOC `r2-0x3688` and `r2-0x3686`).

- The counter starts at 1: the first object made (tick 325, Gridz's opening screens) gets id 1. Each constructor gives the object the current counter and then advances it.
- **Level 1's first object gets id 363** on this path: ⌘O, New Game, OK, with no other screens opened. 362 objects were made before it, on the title, main menu and player screens. Other paths through the menus give other starting values.
- The level's setup makes 1375 objects (ids 363–1737), running to tick 9918. The AI's first think at 9918 makes 7 collections (ids 1738–1744). Play, including the menus above, makes 72 more (ids 1745–1816), and Quit 116 more; the last id is 1932 at tick 17210. (`id` in each row is the returned counter, one past the object's own id.)
- The mask is `0x7fff`. No call skipped an id in use, and the counter never wrapped in this run. By the code, after 0x7fff the next id is `(0x7fff + 1) & 0x7fff = 0`, then 1, skipping any id still in the object collection.

## Timeline

| Tick (button down–up) | Input | `HandleMenu` entry → return |
|---|---|---|
| 0 | ⌘O launches Gridz. | |
| 2432, 4800 | New Game (345,180), then OK (555,432). | |
| 10524–10565, 10644–10685, 10768–10809, 10896–10937 | Each title is pressed and released on itself: File, Edit, Controls, Help. | 10569, 10689, 10814, 10941: `r3 = 0` |
| 11042–11114 | File → Pause. | 11136 → 11136: 0x810001 |
| 11391–11432 | File opened while paused, released on the title. | 11435: 0 |
| 11495–11567 | File → Pause again: resumes. | 11588 → 11590: 0x810001 |
| 11848–11920 | Edit → Serial Number. | 11924: 0 |
| 12617–12689 | Controls → Use Default Controls. | 12711 → 12712: 0x850001 |
| 13064–13105 | Controls, released on the title. | 13110: 0 |
| 13170–13242, 13689 | Controls → Set Custom Controls, then Cancel. | 13264 → 13706: 0x850002 |
| 13989–14061, 15022 | Help → About Balloon Help…, then Return. | 15044 → 15046: 0 |
| 15344–15416 | Help → Show Balloons, then the mouse moves over the board and console. | 15420 → 15421: 0 |
| 16021–16062 | Help, released on the title. | 16066: 0 |
| 16123, 16379 | ⌘P twice: pause, resume. | 16136, 16389: 0x810001 |
| 16681–16753 | File → Quit. | 16775 → 17204: 0x810003 |
| 18032–18073, 18158–18199, 18274–18315 | On the main menu: File, Edit, Controls, each released on its title. | 18077, 18203, 18319: 0 |
| 18398–18470 | Edit → Serial Number. | 18475: 0 |

## Files

- `frames/TICK.png`: every 30th tick from 0 to 19080, plus 87 extra ticks while menus are held and after each choice: 722 in all. PNG8 where that is lossless; the rest, mostly the desktop before Gridz starts, are kept as captured.
- `handle-menu.jsonl`: one row per `HandleMenu` call: entry `tick` and `icount`, `r3` and its `menu` and `item`, the caller `lr`, and `returnTick` and `returnIcount`.
- `object-ids.jsonl`: every `GetNextObjectID` call from launch (see above).
- `polls.jsonl`: from launch, in instruction order, every `ChangeTime` (`now`), `DoClick`, `KeyboardSnapShot` and `CopyKeys` hit, with r3, r4 and lr.
- `keys.jsonl`: every KeyMap change, per tick.
- `inputs.json`, `inputs_applied.jsonl` (the live recording), `run.json`, `qemu_args.json` (the hook replay), `state.jsonl` (the screenshot replay).

The screenshots come from a second replay with the extra ticks. Its 637 screenshots at the shared ticks are byte-identical to both the hook replay's and the recording's.

## Object ids from launch (`frontend-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_frontend_regions.json`, from launch to tick 19161, in instruction order. Rows:

- `GDCObjectCtor`: the new `object` and its `id`; `lr` (the base constructor), `caller` (the class's constructor), and `caller2` and `caller3`, one and two frames further up (read from the stack's back chain at entry). `finalClass` is read at the end of the replay and is only this object's class when `finalIdMatches` is true; `dtorTick` is set when the object is destroyed in the file.
- `GDCObjectDtor`: `object`, `id`, its `vtable` at entry, `lr`, `caller`, and `ctorTick`/`ctorCaller` when it was made in the file.
- `GetNextObjectID`, `ChangeTime` (with the id counter), `DoClick`.
- `SetText`: every `TextBackground::SetText` (code+0x90830) that changes an object's text, with the `object`, the `text` and `lr`. The help line's changes come from `CheckHelpLine` (lr `code+0x3f20c` for a hovered button's string, `code+0x3f234` for the default).

The run covers launch, ⌘O, New Game, OK, level 1 with the menu bar, and Quit back to the main menu. It makes 1932 objects and destroys 1090. Level 1's first object is id 363 (see play-1's README for why play-1's is 364). This machine was cold-booted, so its code base is `0x3e37dc40` and its data sit 0x2fe30 above the committed snapshot's; `vtableClass` and `finalClass` allow for that.
