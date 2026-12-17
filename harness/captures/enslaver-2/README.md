# Capture: a computer player buys Enslavers on level 21

**This capture changes the game with two pokes,** which `run.json` keeps under `pokes` and `hooks.jsonl` logs with their tick and instruction count:

| Poke | Effect |
|---|---|
| `--poke code+0x48800:r3+0x15c=0014` | The new game starts on level 21 (tick 4828). |
| `--poke code+0x613c0:r4+0x14e=00001000` | At the first `AIPGController4::PrivateChange` call (tick 10472), r4 is player 2's `PlayerPieceSprite`; its energy, the 32-bit value at `+0x14e`, becomes 4,096. |

Unlike `enslaver-1`, which rewrote the player's own purchase, here the computer player buys its Enslavers through its own code: `AIPGController4` reads the new energy at its next decision. With 4,096 energy, every purchase clears the 203 an Enslaver costs. A first attempt with 512 energy (not kept) bought one level-5 hacker (0x36) and then a level-1 hacker, leaving too little for an Enslaver.

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `ArmController::PrivateChange` (code+0x7ab80), `EnslaverRobotController::StartWhip` (code+0x6c9b0), `Whip_Piece` (code+0x342f0), `MakeRobot` (code+0x30040), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. After ⌘O, New Game, and OK, the player does nothing. It runs 15,342 ticks.

## Files

- `push.jsonl`: ticks 10600–10800 of a replay with `examples/gridz_push_regions.json`. ChangeTime rows (`now`, `dt`); every `PieceSprite::Robot_Robot` (code+0x89390) with `r3`, `r4`, the caller, and each Thing's type, `pos` (+0x64), `prior` (+0x88), and `box` (+0xc4..+0xd8); every `RobotWorkerController::StartPush` (code+0x67770) with `r3`, its Thing, `f1` (speed), and `f2` (angle); and every `ApplyPush` (code+0x67540) with `r3`, its Thing, its position, and +0x14a (speed), +0x14e (angle), +0x152 (mass term), and the active byte +0x156, at `entry` and at `exit` (when the call returns).
- `text.jsonl`: from a replay with `examples/gridz_stringwidth_regions.json`, one row per centred `TextBackground::SetText(PUc)` at the instruction after its `StringWidth` call (code+0x90a68): `text`, `width` (StringWidth's result), `portRect` (the TextBackground's offscreen, `local_30`..`local_2a`), `font`, `size`, `style`, and `moveToH`, the pen's h, `(right - left) / 2 - width / 2 + 1`. The offscreen's width comes from the character count, size × (characters + 1) × 2 / 3, not from the string. The summary's red line is set twice, first in Geneva 9 bold, then again in 12 bold after `SetTextTraits`.
- `workers.jsonl`: from a replay with `examples/gridz_robot_regions.json`, hooking ChangeTime, `RobotWorkerController::PrivateChange` (code+0x65230) at entry and return, and `SensorSprite::Sensor_Sprite` (code+0x8f4f0). ChangeTime rows carry `now` and `dt`. Each `RobotWorker` row has `controller` (r3), `robot` (the Thing, r4), and `entry` and `exit` objects: `type` (+0x10), `owner` (+0x134), `pos` (+0x64), `rot` (+0x74), `stbl` (the controller's Stbl id, +0x3e), `tStop` (+0xa6), `dir` (+0xaa), `tAvoid` (+0xac), `tRand` (+0xb4), `tBored` (+0xb8), `priority` (+0x158), and the sectors `w` (+0xd2), `repel` (+0xea), and `attract` (+0x11a), 12 each. `result` is the call's return value. The hook logs every call the game makes, wherever the camera is: each robot's controller runs on every pass from its first call to its last.
- `sensors.jsonl`: every `Sensor_Sprite(sensor, other)` hit: the sensor Thing and its robot (the sensor controller's target, +0x7e), the sensor's position, and the other Thing's type, owner, and position. A sensor also hits its own robot; `Sensor_Sprite` ignores that hit.
- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `robots-state.jsonl`: from a replay with `examples/gridz_enslaver2_robot_state_regions.json` (0x140 bytes of each of the 72 Things `MakeRobot` made, read on entry to ChangeTime, code+0x5d7d0), one row per pass from pass 0 (tick 10462) to tick 13300: `pass`, `frame`, `tick`, `icount`, `now`, and `robots`. Each robot has `thing`, `type` (+0x10), `owner` (+0x134), `pos` (+0x64, three floats), and `heading` (+0x74). Every float comes as `value` (full double of the single) and `hex` (its bits). The heading is the only rotation float: `f70` (+0x70) and `f78` (+0x78), also logged, are 0 for every robot on every pass, and +0x7c onward is the position relative to the camera. **The sample is taken when ChangeTime starts, so each row holds the state the previous pass left, after its collisions.** Only robots whose `RobotWorker` controller is running (see `workers.jsonl`) are listed.
- `robots.jsonl`: every `MakeRobot` call: tick, instruction count, `type`, and `player`.
- `events.jsonl`: every hit of the arm, whip, and click hooks, in order. `ArmController::PrivateChange` records carry the arm Thing's position and bytes `+0x24`–`+0x2b`, as in `enslaver-1`.
- `camera.jsonl`: one record per ChangeTime, with its `icount`, in `camera-1`'s format with `sound`.
- `hooks.jsonl`, `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
- `frames/`: 10530 (the board), 10830 (player 2's robots streaming out), 11400, 12000 (Enslavers whipping), 12600, 13200, 13800, 14400, 14700, 15000 ("Your domain has been destroyed"), 15330.

## What it shows

- **Player 2 buys a level-5 hacker and an Enslaver escort together.** Between ticks 10503 and 10795 it buys eight pairs: a hacker 0x36, then an Enslaver 0x31 one tick later. After that it buys two level-1 builders. The other eight computer players buy only level-1 builders.
- **The Enslavers whip and convert.** `StartWhip` runs 74 times from tick 11986, and whip tips hit robots 8 times (`Whip_Piece`). `ArmController::PrivateChange` runs 540 times. The 8-tile board fits inside the camera's box, so the arms never leave it.
- **You lose.** With no robots of your own, your home is destroyed between ticks 14700 and 15000. The losing screen reads "Your domain has been destroyed" and offers "done" and "try again".

## Why the hacker tool never opened in `level21-1`

The player's palette takes its robots from the first three robot levels in the level record. On level 21 (1 5 1 5 1 5) that's a level-1 builder (20 energy), a level-5 striker, which is the Enslaver (203), and a level-1 hacker (60). A palette button opens only while you can afford its robot. In `level21-1` your energy peaked at about 52, so the hacker button stayed shut. This rule comes from the clone's port of `MakePalette` and `CheckButtonDoor` (`game/src/render.js`, `paletteTools` and `doorFrame`), which matches `play-1` frame for frame. The decompile docs don't cover it.

`replay` of this recording, pokes included, reproduces every screen, state, Random result, and poke: `compare` reports identical.
