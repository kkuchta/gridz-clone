# Capture: the command menu's item edges (fitted rule E17)

A live recording at 640×480 from launch (code base `0x3e2cdc40`). A level-1 game buys a builder, holds the button on it with the Select tool until its command menu opens, and then moves the cursor around inside the open menu without releasing. Gridz recomputes the highlighted item every frame while the menu is open, so hovering maps the item edges exactly, and the release sends whatever was highlighted on the last frame.

**Each item hits only inside its own 54 px box, not across the menu's width.** The menu is 80 px wide (the selector's `+0x146` width for this type), so its rect, with a 4 px margin on each side, is 88 px wide (h 361–448). The items "Stop" and "Work" are both hit at h 378–431, 54 px centred on the menu's centre (405): h 405 − 27 ≤ h < 405 + 27. The 17 px on each side between an item and the rect's edge keep the menu open but highlight nothing (item −1). Vertically, item k (from 1) is hit at v from its centre − 7 up to, but not including, its centre + 7; the centres are 14 px apart, and the rect adds 8 px above and below.

## How the release picks an item

`UIPGSelector::CheckCommandMenu` (code+0x75ad0) runs every frame. With `release` 0, while the menu is open, it asks the item collection which item holds the cursor's view point and stores the 1-based index (or −1) in `+0x126`. With `release` 1 (from `EndDrag`, code+0x74820) it does no hit test: it calls `SetCommandNumber` and `GetCommand(type, +0x126)` with the item from the previous frame, and sends that command to the controller. If the cursor moves between the last frame and the release, the earlier highlight wins.

The release at 16829 was at view (85, 377), 1 px left of "Stop" and inside the rect. The item was −1, and `CheckState` sent state 0 to the builder's controller `0xe1269b0` at 16829, so the builder got no command. An earlier live run released at the centre of "Stop" and sent 0x853.

## Timeline

| Tick | Input | Game |
|---|---|---|
| 0–10433 | ⌘O, New Game (345, 180), OK (555, 432), as in `play-1`. | Level 1. |
| 10443–11015 | Wrench (160, 172), then the home square (320, 345). | A builder, Thing `0xe126850`, controller `0xe1269b0`. |
| 11181–11287 | Select (96, 172), then the cursor onto the builder. | The selector's target `+0xe0` becomes `0xe126850`. |
| 11287 | Button down, held until 16819. | `StartDrag` at 11287. The menu opens at 11300 with rect (v, h) (70, 361)–(114, 449). The builder's current command is Work (item 2), so the menu opens with Work under the cursor at (99, 405). |
| 11300–13617 | A slow sweep, about 1 px per frame, along both rows to each side and down the middle. | See `command-menu.jsonl`. |
| 13617–16818 | The cursor parks on single pixels around every edge, for two frames each. | See `edge-probes.jsonl`. |
| 16819 | Button up at (85, 377). | `EndDrag(1)` at 16828; `CheckState(0xe1269b0, 0)` at 16829. |
| 16819–20092 | Attempts to reopen the menu. | The builder Thing is destroyed (its id reads 0xffff by 18892). Nothing in this stretch concerns the menu. |

## Files

- `command-menu.jsonl`: every `CheckCommandMenu` call (`release`; the cursor's view point `view` as (v, h); `start`, where the press began; `target`; `open` `+0x124`; `item` `+0x126`, read at entry, so it is the previous frame's result; `rect` `+0x128` as top, left, bottom, right; `width` `+0x146`), plus `StartDrag`, `EndDrag` (`r4` 1 is the release) and every `CheckState` from code+0x21ac (controller and state). Screen y = view v + 154 and screen x = view h.
- `edge-probes.jsonl`: the parked probes. Each row gives the view point, held for two frames, and `item` read after them. This is the exact map: (85, 377) −1, (85, 378) 1, (85, 431) 1, (85, 432) −1; the same at v 99 for item 2; at h 405, v 77 −1, 78–91 item 1, 92–105 item 2, 106 −1.
- `frames/TICK.png`: every 30th tick from 11280 to 16900, PNG8 (lossless). The highlighted item is dark red; the others are grey.
- `hooks.jsonl` (`Random` returns), `keys.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording.

Not an engine check in `ci.sh`: `state.jsonl` has no game regions, and the capture is about the menu's geometry.
