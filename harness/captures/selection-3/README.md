# Capture: a drag selecting a working builder, then an unselect click (no pokes)

Level 1 at 640×480, with nothing changed in the game: no pokes. Player 1 buys two builders and lets them leave the home tile to work. The camera is panned left so one builder is on screen. With the Select tool, the button is held for 222 ticks while the cursor sweeps a box over the lower board. Then the Select tool, still active, clicks empty board. Every tick from 12300 to 12960 is saved.

This replaces the re-record of `selection-2` with standard logs: `selection-2` needs pokes (extra energy, builders frozen on the home tile) that the clone can't model.

The code base is `0x3e2cdc40`, the game object `0xdbaea40`, and the cursor's controller (`UIPGSelector`) `0xdf41660`. The builders are `0xe126850` and `0xe127680`.

## Files

- `frames/TICK.png`: every tick from 12300 to 12960, PNG8 (lossless for these frames).
- `passes.jsonl`: for each frame, the game pass whose window blit is the last one before the screenshot.
- `hooks.jsonl` (`Random` returns), `camera.jsonl` and `clicks.jsonl`: from launch, in `play-1`'s formats. `clicks.jsonl` has `ChangeTime` (with `cursorPos` and the other click regions as hex), `DoClick`, `PlayerMakeRobot`, `CheckState`, `CursorMoveBy`, `StartDrag` and `EndDrag`.
- `keys.jsonl`: every KeyMap change, per tick.
- `selector.jsonl`, `selection.jsonl` and `ball-inside.jsonl`: ticks 12300–12960, in `selection-2`'s formats. Return rows in `selector.jsonl` give `entry_r4`, the call's r4 at entry.
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording. `clicks.jsonl` and the selector logs come from two replays of it with different hooks; both reach every tick at the same instruction count as the recording.

## Timeline

| Tick | Input | Game |
|---|---|---|
| 11192–11245, 11338–11391 | Wrench, then the home tile, twice. | `PlayerMakeRobot` (builder) at 11269 (`0xe126850`) and 11420 (`0xe127680`). Each purchase selects its builder. The builders walk off to plant posts. |
| 11934 | ← held for 2000 ms: the camera pans left. | Builder `0xe126850` works near the left posts. |
| 12338 | Click the Select tool (96,172). | `DoClick` at 12344. |
| 12365 | Press at (12,215); the cursor moves to (630,472) at 8 px a tick. | `DoClick` at 12390, `StartDrag` at 12397: `UnselectPieces` clears the purchase selection. |
| 12400–12584 | | Each pass: `HandleDragRect(0)` → `UnselectPieces` → `ShowSelectionRect`. From 12409 the rectangle's sensor (`PossibleTarget` from code+0x8f564) reports `0xe126850` every pass; the cursor's own box (code+0x330e4) does once, at 12409. `CheckForAnotherSelection` → `SelectPiece`. Its select byte is 1 from 12411. |
| 12587 | Release. | `HandleDragRect(1)` at 12590 ends the rectangle; the list keeps 1 entry. |
| 12764 | Click empty board (400,262). | `DoClick` at 12771, `StartDrag` → `UnselectPieces` at 12777; the byte is 0 at 12783. |

Builder `0xe127680` was off screen, so only one builder was selected.

## The cursor at passes 12474–12490 (`cursor-sprite.jsonl`)

From a replay with `examples/gridz_cursor_sprite_regions.json`, ticks 12468–12495, for the cursor Thing `0xdf41520` and its `UIPGSelector` `0xdf41660` only, in instruction order: `ChangeTime`; `Controller::CheckNextStep` (code+0x5dee0: the anim list `+0x18`, step `+0x20`, next step time `+0x22`, count `+0x26`, and 0x30 bytes); `Sprite_gdc::Project` (code+0x85160) and its return; and `Sprite_gdc::AddToScene` (code+0x84f80), each with the position `+0x64`, `+0x7c`, `+0x80`, the frame `+0x114` and 0x180 bytes of the Thing at entry.

| Pass | `CheckNextStep` step at entry | `Project` (tick) | frame `+0x114` | x `+0x64` | `AddToScene` (tick) |
|---|---|---|---|---|---|
| 12474 | 4 | 12474 | 5 | 30.7448 | 12477 |
| 12481 | 5 | 12482 | 0 | 31.9172 | 12485 |
| 12490 | 0 | 12491 | 1 | 33.4345 | 12494 |

The Arrow animation wraps from frame 5 to frame 0 in pass 12481's `CheckNextStep`, before that pass projects the cursor. `Project` returns 1 every pass. Each pass's `AddToScene` runs 3 ticks after its `Project`, when the scene is drawn.

### What `CopyFrame` draws (`cursor-copyframe.jsonl`)

A second replay (`examples/gridz_cursor_copyframe_regions.json`, ticks 12466–12496) adds `CheckNextStep`'s return (index `+0x20`, next step time `+0x22` and `lastTime` at entry and return), `Project`'s return, and `MultiWorld::CopyFrame` (code+0x59550) when called from the cursor's `AddToScene` (lr code+0x850ec). Each row also has the sprite's `+0x7c` vector and `+0xfc`.

| Pass | `CheckNextStep` index entry → return | `Project` x `+0x64` → `+0x7c` x after | `CopyFrame` tick | frame (r7) |
|---|---|---|---|---|
| 12474 | 4 → 5 | 30.7448 → 7.3448 | 12477 | 5 |
| 12481 | 5 → 0 | 31.9172 → 8.5172 | 12485 | **0** |
| 12490 | 0 → 1 | 33.4345 → 10.0345 | 12494 | 1 |

**The original draws Arrow frame 0 at pass 12481**, at x 31.9172. The next step time `+0x22` stays 1, so the index steps once every pass. `Project` sets `+0x7c` x to `+0x64` x less 23.4; `+0xfc` stays 0. `CopyFrame` always goes to offscreen `0xdeaa750` on MultiWorld `0xdf3f820`, with r5 = 0x24, r8 = r9 = 0 and r10 = 0x21. By the PowerPC calling convention its float argument takes the r6 slot, so r6 (500, 533, 567, 610) is not an argument. The destination point and rect are passed on the stack and were not read.

## Draw order at passes 12400–12418 (`draw-order.jsonl`)

From a replay with `examples/gridz_draw_order_regions.json` over ticks 12395–12420, in `enslaver-2`'s format: `ChangeTime`; `Thing::BuildScene` with its camera; every `OrderedCollection::Add` with the collection, the Thing, its `+0x84` z key (`thing84`) and type, and a `return` row with `result`, the slot it took; every `ProjectedZSort` return; and every `RenderThing`. `BuildScene` runs at 12400, 12409 and 12418, each from code+0x2b830 with camera `+0x12` (0xdbb1eb0), and each pass files 82 Things through `Camera::AddToView` (Add lr code+0x3e74).
