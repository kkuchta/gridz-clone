# Capture: an Enslaver on level 18, and its whip outside the camera's box

**This capture changes the game with two pokes.** `--poke code+0x48800:r3+0x15c=0011` starts the new game on level 18. `--poke code+0x32e20:r4=00000031` makes the first robot you buy an Enslaver (type 0x31) instead of a level-1 striker (0x2d), still at the striker's price of 40 energy. Ordinary play on this level never produced an Enslaver (see `level18-1`), so this was the way to get one. `replay` repeats both pokes at the same instructions.

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `ArmController::PrivateChange` (code+0x7ab80), `EnslaverRobotController::StartWhip` (code+0x6c9b0), `Whip_Piece` (code+0x342f0), `MakeRobot` (code+0x30040), `PlayerMakeRobot` (code+0x32e20), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. It runs 19,583 ticks.

| Input tick | Action | What Gridz did |
|---|---|---|
| 5, 2443, 4813 | ⌘O, New Game, OK. | The level poke runs at 4838. |
| 13087, 13342 | Saw (193, 172), then the home square (320, 345). | `DoClick` at 13110 and 13354; `PlayerMakeRobot` at 13375 creates type 0x31 for player 1. |
| 13709 | Select tool (96, 172). | `DoClick` at 13727. |
| 13930–14325 | Holds the button on the Enslaver at (455, 320) and drags to (30, 290). | `DoClick` at 13957. The Enslaver goes its own way, chasing robots. |
| 14526, 16032 | Holds ↑ for 20 seconds, twice. | The camera pans from z 195 to about 135. |
| 17404 | Clicks the radar at (298, 39), its top-left corner. | `DoClick` at 17513. At the next frame (17553) the camera jumps to (15, 11, 19.8), far from the Enslaver. |
| 18879 | Clicks the radar at (405, 120), near the Enslaver. | `DoClick` at 18885. The camera jumps to (177, 11, 141) by tick 18987. |

## Files

- `trails.jsonl`: from a replay with `examples/gridz_usething_regions.json`. ChangeTime rows (`now`, `dt`); every `Thing::UseThing` (code+0x1e90) on a Thing whose type is 1 at entry or return, with `r3`, `r4` (1 = use, 0 = free), the caller (`lr`), `type` and `typeAfter`, `objectID` (+0x12), `slotBefore` and `slotAfter` (+0x20 at entry and when the call returns), `pos`, and `child` (+0xe0); and every `TrailController::DoMethod` (code+0x6be20) with `r4` and its trail's Thing, type, and slot. The construction-time calls before level 1 have objectID −1 and take no slot. A spark's trail is type 0 at entry and 1 at return; freeing it sets the type back to 0.
- `workers.jsonl`: from a replay with `examples/gridz_robot_regions.json`, hooking ChangeTime, `RobotWorkerController::PrivateChange` (code+0x65230) at entry and return, and `SensorSprite::Sensor_Sprite` (code+0x8f4f0). ChangeTime rows carry `now` and `dt`. Each `RobotWorker` row has `controller` (r3), `robot` (the Thing, r4), and `entry` and `exit` objects: `type` (+0x10), `owner` (+0x134), `pos` (+0x64), `rot` (+0x74), `stbl` (the controller's Stbl id, +0x3e), `tStop` (+0xa6), `dir` (+0xaa), `tAvoid` (+0xac), `tRand` (+0xb4), `tBored` (+0xb8), `priority` (+0x158), and the sectors `w` (+0xd2), `repel` (+0xea), and `attract` (+0x11a), 12 each. `result` is the call's return value. The hook logs every call the game makes, wherever the camera is: each robot's controller runs on every pass from its first call to its last.
- `sensors.jsonl`: every `Sensor_Sprite(sensor, other)` hit: the sensor Thing and its robot (the sensor controller's target, +0x7e), the sensor's position, and the other Thing's type, owner, and position. A sensor also hits its own robot; `Sensor_Sprite` ignores that hit.
- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `whip.jsonl`: one row per `ArmController::PrivateChange` call (code+0x7ab80) from the same replay. At entry: the Enslaver (`+0x7e`), its position and rotation, the arm Thing's position, and the arm's `whipping`, `frame`, and `timer` (`+0xdc`, `+0xde`, `+0xe0`) as `before`. When the call returns: `after`, `armPosAfter`, and the nine whip segments (`+0xa6`..`+0xc6`), each with its Thing, position, and type (the tip, the last one, is 0x23 on whip frame 7). The arm runs only on passes when the camera keeps its Thing awake: 141 of the 176 passes after the Enslaver appears.
- `events.jsonl`: every hit of the non-camera hooks above, in order. `ArmController::PrivateChange` records carry the arm Thing's position (`armPos`) and its bytes `+0x24`–`+0x2b` (`armFlags`); `MakeRobot` records carry `type` and `player`; `DoClick` records carry the click point.
- `camera.jsonl`: one record per ChangeTime, in `camera-1`'s format, with `sound`. Each ChangeTime record carries its instruction count (`icount`), so every `Random()` result in `hooks.jsonl` can be placed in its frame exactly.
- `keys.jsonl`: every `KeyMap` change, from a replay of this recording. ↑ (key code 126) is down 14527–15730 and 16933–18136. The second hold was sent at 16032 but waited behind the first hold's queued trailing delay (see the harness README).
- `hooks.jsonl`: `Random()` results and both pokes. `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
- `frames/`: 12600 (before the purchase), 13020 (saw available), 13380 (the Enslaver appears), 13650 and 14520 (whipping), 15720 (camera panning), 17550 and 17850 (camera on the far corner), 18990 (camera back), 19560.

## What it shows

- **The Enslaver whips and converts.** `StartWhip` runs 21 times between 13379 and 18998, and the whip tip hits a robot once (`Whip_Piece` at 14817).
- **The arm stops updating outside the camera's box, 10 frames after its last wake.** `ArmController::PrivateChange` runs every frame from 13404 while the camera's box holds the arm. The arm Thing is last woken by the camera at 17513. After the camera jumps away (box x −85 to 115, arm at x ≈ 192), the controller still runs at the next 10 frames (17556 to 17815), and the arm keeps moving: x goes 192.38, 192.27, …, 193.68. Then it stops, and nothing calls it again until the camera returns: the next call is at 19002.
- **The robot itself keeps going while its arm is frozen.** `StartWhip` still runs at 17870, 18780, 18855, and 18998.
- **The 10 frames are the wake countdown.** Each time the camera's collision pass wakes a Thing (`Camera_Thing`), it sets `+0x26` = 1 and a countdown `+0x14` = 10. `Thing::UpdateThing` runs the controller while `+0x26` or `+0x28` is set, decrements `+0x14` after each update, and clears `+0x26` when it drops below 1 (see `docs/decompile/collisions.md`). So `+0x26` reads 1 at every logged call (`armFlags` = `01 00 01 00 00 01 00 00`), and the arm runs exactly 10 frames past its last wake at 17513.

`replay` of this recording, pokes included, reproduces every screen, state, Random result, and poke: `compare` reports identical.
