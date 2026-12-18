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
