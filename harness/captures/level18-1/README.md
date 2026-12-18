# Capture: level 18 from launch, a 32-tile board

Recorded by hand with `live`, starting a new game on level 18 with `--poke code+0x48800:r3+0x15c=0011` (see "Starting on a later level" in `../../README.md`). The other options were `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `ArmController::PrivateChange` (code+0x7ab80), `EnslaverRobotController::StartWhip` (code+0x6c9b0), and `Whip_Piece` (code+0x342f0); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. It runs 23,006 ticks.

Level 18 is record 17 of the level table: a 32-tile board, six computer players, and robot levels 3 4 2 5 2 5. The "Level 18" label and the seven-player minimap confirm the poke took. `GetLastLevel` first runs from `LoadNextLevel` at tick 4838, where the poke writes 17.

| Input tick | Action |
|---|---|
| 5, 2441, 4811 | ⌘O, New Game, OK, as in `play-1`. The board appears at about tick 12,000. |
| 12095, 12151 | Wrench (160, 172), then the home square (320, 345): buys a builder. |
| 15499–15733 | Drags from (505, 430) to (60, 300). The post tool was selected again after the purchase, so this was a post click, not steering. |
| 18778, 18890 | Saw (193, 172), then the home square: buys a striker (type 0x2d) at tick 18975. |
| 19254 | Picks the select tool (96, 172). |
| 19473–19844 | Holds the button on the striker at (318, 322), drags to (600, 240), and releases: the striker heads up the board's right side. |

## Files

- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `camera.jsonl`: one record per ChangeTime, in `camera-1`'s format, with `sound` as in `play-1`. Each ChangeTime record carries its instruction count (`icount`), so every `Random()` result in `hooks.jsonl` can be placed in its frame exactly.
- `robots.jsonl`: every `PowerGridGame::MakeRobot` call (code+0x30040), from a replay with that hook: tick, `type` (r4), and `player` (r5, 1 = you).
- `hooks.jsonl`: 5,419 `Random()` results, plus the poke.
- `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
- `frames/`: the loading picture (9630), the board's zoom-in (9690), and play from 12060 to 22920.

## What it shows

- **Most of the board lies outside the camera's box.** The camera sits at (183, 11, 195), above your home corner, and its box spans x 83–283 and z 45–245, while the board spans 0–192. Between 62 and 158 Things are woken per frame during play.
- **The computer players built only level-1 builders.** In the 11,000 ticks of play, `MakeRobot` made every player's home robot (type 0x37), one starting builder (0x28) for each computer player, and then 7 more of their builders. Your robots were a builder and a striker (0x2d). The level's higher robot levels never showed up, so no Enslaver appeared, and `ArmController`, `StartWhip`, and `Whip_Piece` never ran. `enslaver-1` makes one instead.
- **The hacker tool never appeared**, even at 50 energy. The toolbar offered only the wrench and the saw.

`replay` of this recording, with `MakeRobot` hooked instead of the camera, matches its screens, state, and all 5,419 Random results at every tick both captured.

## Object ids and Thing list during setup (`setup-object-ids.jsonl`, `setup-thing-slots.jsonl`)

From a replay with `examples/gridz_object_id_setup_slots_regions.json`: the hooks of play-1's `setup-object-ids.jsonl` plus the `GDCObject` destructor, and play-1's Add/Remove rows on the global Thing list. Both files run from tick 4826 (the counter is 364 at 4823) and end at the AI's first think, which is the first frame where `AIPGController4::PrivateChange` (code+0x613c0) runs, at 10259. The object file keeps rows through 10261 and the slot file through 10259.

- Setup makes 1773 objects (ids 364–2136) before the first think. The first think makes 42 more (ids 2137–2178): 18 from `CreateCollection`, 12 from `ComputePostRatios`, and 6 each from `ComputeEnergyRatios` and `ComputeTilePercentRatios`.
- The board-size part: `MakeAreas` makes 128, `CreateAreaCollection` 2 and `SetMapSize` 1.
- 158 objects are destroyed in the window. The Thing list sees 204 Adds and 47 Removes.

