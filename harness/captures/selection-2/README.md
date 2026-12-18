# Capture: a rectangle drag selecting two frozen builders, then an unselect click

[`selection-1`](../selection-1/)'s game with a slower drag. Player 1 buys two builders and picks the Select tool, then holds the button for 200 ticks while dragging a box over the home tile, and finally clicks empty board. Every tick from 11570 to 11990 is saved.

**This capture changes the game with three pokes,** kept in `run.json` under `pokes`:

| Poke | Effect |
|---|---|
| `--poke 'code+0x3b2c0#700:r3+0x30a>0x14>0x0>0x14e=00001000'` | Player 1's energy becomes 4096 (tick 10761). |
| `--poke 'code+0x32e20#1:0x3e332e70=4e800020'` | At the first `PlayerMakeRobot` (tick 11280), code+0x65230 (`RobotWorkerController::PrivateChange`) becomes `blr`, so the builders stay on the home tile. |
| `--poke 'code+0x29c30#9:0x3e332e70=93e1fffc'` | At the 9th `DoClick` (tick 11966, the unselect click) the original instruction comes back. |

The game object is 0xdbaea40, the code base 0x3e2cdc40, and the cursor's controller (`UIPGSelector`) 0xdf41660.

## Files

- `frames/TICK.png`: every tick from 11570 to 11990, PNG8 (lossless for these frames).
- `passes.jsonl`: for each frame, the game pass whose window blit is the last one before the screenshot.
- `selector.jsonl`: in instruction order, `ChangeTime`, `DoClick`, and every call of `UIPGSelector::StartDrag` (code+0x74c00), `HandleDragRect` (code+0x753e0), `ShowSelectionRect` (code+0x757b0), `UnselectPieces` (code+0x74f10), `PossibleTarget` (code+0x745f0), `CheckForAnotherSelection` (code+0x75a10), `SelectPiece` (code+0x74d30) and `PieceSprite::UnselectPiece` (code+0x8a210), with r3, r4 and lr. Selector rows carry `dragging_e8` (+0xe8), `rectMode_f7` (+0xf7), `sensor_120` (+0x120, the rectangle's sensor), and the selected-piece collection at +0xf8: `selectedCount` (the collection's +0x10), its first 0x20 bytes (`coll`) and the first 0x20 bytes of its data (`collData`). These are read at the call's entry. `SelectPiece`, `HandleDragRect` and `UnselectPieces` also have `return` rows.
- `selection.jsonl` and `ball-inside.jsonl`: as in `selection-1`. `selFlag` reads two bytes at Thing+0x14a; the select flag is the high byte (+0x14a), so 0x01xx means selected.
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording.

## Timeline

| Tick | Input | Game |
|---|---|---|
| 11198–11261, 11350–11415 | Buy two builders. | Each purchase selects its builder: `StartDrag` → `SelectPiece` at 11280 (0xe127930) and 11436 (0xe128940). |
| 11478 | Click the Select tool (96,172). | `DoClick` at 11500. |
| 11560 | Press at (215,250); the cursor moves to (430,405) at 3 px a tick. | `DoClick` at 11581, `StartDrag` at 11587: +0xe8 = 1, +0xf7 = 1, and `UnselectPieces` clears 0xe128940 (its byte goes to 0 at 11592). |
| 11589–11648 | | Each pass: `HandleDragRect(0)` → `UnselectPieces` (from code+0x75600) → `ShowSelectionRect`. The sensor reports nothing yet. |
| 11649 | | The cursor's own box reaches the builders: `Cursor_Robot` (`PossibleTarget` from code+0x330e4) → `CheckForAnotherSelection` → `SelectPiece` for 0xe127930, then 0xe128940. Both select bytes are 1 from 11651. |
| 11649–11755 | | Each pass the list is emptied and refilled. The cursor path (code+0x330e4) reports both builders on passes 11649–11722; the rectangle's sensor (code+0x8f564) does from 11667 to 11755. While both do, each builder is added twice (`SelectPiece` doesn't dedupe), so the count reaches 4 before the next pass empties it. |
| 11760 | Release. | `HandleDragRect(1)` at 11762 ends the rectangle; the list keeps 2 entries. |
| 11960 | Click empty board (560,450). | `DoClick` at 11966, `StartDrag` → `UnselectPieces` at 11973; both bytes are 0 at 11978. |

## What it shows

- **Gridz handles a click 20–30 ticks after the button event**, so a drag must hold the button longer than that. `selection-1` released after 23 ticks and selected nothing.
- **`PieceSelector.PICR` is drawn under each selected robot every pass**, 88 draws in all: at 11576 and 11584 for 0xe128940, before the drag clears it, then about two per pass from 11651 to 11969. The two builders stand almost on the same spot, so their rings overlap in the frames.
- **The rectangle is `RectSelection.PICR`**, drawn 252 times in the window.

## Builder obstacle scans (`find-clear.jsonl`)

From a replay with `examples/gridz_find_clear_regions.json` over a short window, in instruction order. Rows cover `ChangeTime`, `Random` returns, and `RobotWorkerController::FindClearDirection` (code+0x67d70) at entry and return. Entry rows give the controller `r3`, its Thing (`+0xc`), the Thing's `+0x64` position, the sector weights `+0xd2` (12 shorts), repel `+0xea` and attract `+0x11a` (12 floats each), and the Thing's first 0x180 bytes as `thingBytes`. Return rows give `r3` and the controller fields again. The file also has `AddObstacle` (code+0x670f0; `dist_f1`, `angle_f2` and `weight_r4` are the arguments, with `lr`), `Board::PlantPost`, `ActivatePost`, `DamagePost` and `RepairPost` (arguments and returns), and `Worker_Post` (code+0x30ac0; `r3`, `r4` and both Things' `+0x64`).

Ticks 10470–10610. Only controller `0xe1246e0` (Thing `0xe124580`, player 2's builder) runs `FindClearDirection`, at 10498, 10526, 10552 and 10594. Its position at 10594 is (19.42, 0, 1.0), working post `0xe1251d0` at (18, 0, 0). The first three calls return 1. **At 10594 it returns 0**, with weights `[0,1,0,0,0,10,0,0,0,0,0,0]`, and the next `Random` comes right after it (from code+0x13198). All 164 `AddObstacle` calls in the window come from this controller.

## Player 2's builder from tick 9600 (`builder-history.jsonl`)

The same hooks and format as `find-clear.jsonl`, over ticks 9600–10471 (`examples/gridz_builder_history_regions.json`). Each `ChangeTime` row also has the builder Thing `0xe124580`'s `+0x64` (`builderPos_64`), and its controller `0xe1246e0`'s Thing pointer, state table `+0x3e` (`stateTable_3e`) and `+0xac` (`tAvoid_ac`, also raw as `tAvoidHex`). Before the builder exists (9604) these read other memory. `Board::` rows give r3–r7 and the caller; `PlantPost` rows cover every player.

- The builder appears at (9, 0, 9) at 9634. Its first 11 `FindClearDirection` calls (9634–9699) return 0; it returns 1 from 9706 on.
- `+0x3e` is 1000 at 9641 and 1003 from 9711 to the end; `+0xac` reads 0 throughout.
- `ActivatePost` returns 1 at 9854 (r4 0, r5 1), 9979 (1, 0), 10146 (0, 0) and 10336 (2, 0); every other call returns 0.
