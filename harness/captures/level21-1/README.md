# Capture: level 21, played by the computer players

The only change from ordinary play is the level: `--poke code+0x48800:r3+0x15c=0014` starts the new game on level 21. That level has an 8-tile board, nine computer players, AI move time 15, and robot levels 1 5 1 5 1 5. The decompile thread picked it as the level most likely to show hackers and Enslavers early. Nothing else is poked, and after the opening clicks the player does nothing.

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `ArmController::PrivateChange` (code+0x7ab80), `EnslaverRobotController::StartWhip` (code+0x6c9b0), `Whip_Piece` (code+0x342f0), `MakeRobot` (code+0x30040), `PlayerMakeRobot` (code+0x32e20), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. It runs 22,930 ticks.

The inputs are ⌘O, New Game, and OK as in `play-1`, plus a click on the toolbar at (226, 174) and the home square at 11,100 meant to buy a hacker. That purchase didn't happen: `PlayerMakeRobot` never ran.

## Files

- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `robots.jsonl`: every `MakeRobot` call: tick, `type`, and `player` (1 = you).
- `camera.jsonl`, `hooks.jsonl`, `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures. Each ChangeTime record carries its instruction count (`icount`), so every `Random()` result in `hooks.jsonl` can be placed in its frame exactly.
- `frames/`: 10500 (the board), 10830, 13200, 15840 (the first hacker), 18000, 18270 (strikers), 20010, 22920.

## What it shows

- **The computer players buy only level-1 robots in the first 12,000 ticks of play.** After the ten home robots (0x37) and nine starting builders at about tick 10,860, they buy hackers (0x32) at 15827 and 19974, eight strikers (0x2d) between 17921 and 22666, and two more builders.
- **No Enslaver and no level-5 robot appeared,** so `ArmController`, `StartWhip`, and `Whip_Piece` never ran. A level-5 purchase needs the buyer to hold the full price at that moment: 203 energy for an Enslaver, 304 for a level-5 hacker. The players' energy bars stayed around 20–50.
- **The camera's box covers the whole 8-tile board,** as on level 1: between 8 and 200 Things are woken per frame, and the camera never moves.

`replay` of this recording reproduces every screen, state, Random result, and hook: `compare` reports identical.
