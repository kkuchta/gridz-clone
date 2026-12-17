# Capture: level 21, played by the computer players

The only change from ordinary play is the level: `--poke code+0x48800:r3+0x15c=0014` starts the new game on level 21. That level has an 8-tile board, nine computer players, AI move time 15, and robot levels 1 5 1 5 1 5. The decompile thread picked it as the level most likely to show hackers and Enslavers early. Nothing else is poked, and after the opening clicks the player does nothing.

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `ArmController::PrivateChange` (code+0x7ab80), `EnslaverRobotController::StartWhip` (code+0x6c9b0), `Whip_Piece` (code+0x342f0), `MakeRobot` (code+0x30040), `PlayerMakeRobot` (code+0x32e20), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. It runs 22,930 ticks.

The inputs are ⌘O, New Game, and OK as in `play-1`, plus a click on the toolbar at (226, 174) and the home square at 11,100 meant to buy a hacker. That purchase didn't happen: `PlayerMakeRobot` never ran.

## Files

- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `robots.jsonl`: every `MakeRobot` call: tick, `type`, and `player` (1 = you).
- `camera.jsonl`, `hooks.jsonl`, `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures. Each ChangeTime record carries its instruction count (`icount`), so every `Random()` result in `hooks.jsonl` can be placed in its frame exactly.
- `limits.jsonl`: hacker 0xe16a6a0 (type 0x32, owner 6) and builder 0xe167ab0 (0x28, owner 4) from tick 16380 to 16520, in instruction order, from replays with `examples/gridz_limit_motion_regions.json`. `ChangeTime` rows, and every `LimitMotion` (code+0x65530), `Robot_Robot` (code+0x89390), `Robot_Robot_SameType` (code+0x8ae00) and `ResetLimits` (code+0x85360, +0x898d0, +0x8c3c0) call that involves either Thing, at entry and at return, carry both Things' `pos` (+0x64), `prior` (+0x88), `lim118` (+0x118), `lim124` (+0x124) and `f12c` (+0x12c), each float as `value` (Python repr) and `hex`. `LimitMotion` and `PrivateChange` (code+0x65230) rows carry the controller's `stbl` (+0x3e). `Sprite_gdc::BuildAnimationSequence` (code+0x857d0) rows carry five return addresses up the stack (`callers`). Returns have `result` (r3) and the entry's `r3`, `r4`, `lr`.
- `frames/`: 10500 (the board), 10830, 13200, 15840 (the first hacker), 18000, 18270 (strikers), 20010, 22920.

## What it shows

- **The computer players buy only level-1 robots in the first 12,000 ticks of play.** After the ten home robots (0x37) and nine starting builders at about tick 10,860, they buy hackers (0x32) at 15827 and 19974, eight strikers (0x2d) between 17921 and 22666, and two more builders.
- **No Enslaver and no level-5 robot appeared,** so `ArmController`, `StartWhip`, and `Whip_Piece` never ran. A level-5 purchase needs the buyer to hold the full price at that moment: 203 energy for an Enslaver, 304 for a level-5 hacker. The players' energy bars stayed around 20–50.
- **The camera's box covers the whole 8-tile board,** as on level 1: between 8 and 200 Things are woken per frame, and the camera never moves.
- **A state change clears a robot's limits before its next `LimitMotion`.** In pass 184 (tick 16454) `Robot_Robot(builder, hacker)` sets the hacker's `lim118` to (1.4875, −50, 22.0238). In pass 185 the hacker's `RobotBreakerController::DoNormalMove` calls `Thing::CheckState`, and its Stbl goes from 1000 to 1008. `Controller::CheckState` → `ChangeAnimList` → `Sprite_gdc::SetAnimation` → `Background::SetAnimation` → `BuildAnimationSequence` calls vtable slot 0x80, `PieceSprite::ResetLimits` (tick 16485), which puts `lim118` back to (0, −50, 0) before `LimitMotion` runs. The hacker stays at (1, 21.9346). `LimitMotion` applies the limits it finds, then resets them itself (the `ResetLimits` call from code+0x65578).

`replay` of this recording reproduces every screen, state, Random result, and hook: `compare` reports identical.
