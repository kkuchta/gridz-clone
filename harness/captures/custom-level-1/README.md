# Capture: a Custom Level (16×16, two computer players, 95 tokens, Boomer and Crash), no pokes

Level 1 of a Custom Level at 640×480, with nothing changed in the game. The code base is `0x3e2cdc40` and the game object `0xdbaea40`. The recording was made with `live`; the logs come from a `replay` of it, which reaches every saved tick at the recording's instruction count.

## Timeline

| Tick | Input | Game |
|---|---|---|
| 0 | ⌘O launches Gridz. | |
| 4729 | Custom Level at (415,298). The click at (375,243) at 2430 missed. | `DoClick` at 4752. `+0xa5a` = 1 from 5057, `+0x316` = 2. |
| 7102 | A click on the Grid Size label (250,395) does nothing. | `DoClick` at 7102, no `SetBoardSize`. |
| 7349 | The grid picture (248,288). | `SetBoardSize(16)` at 7359; `+0x31c` = 16. |
| 7827 | The computer players coil (267,120). | `SetEnemyCount(2)` at 7837; `+0x316` = 3. |
| 8029–8370 | Option-↑ ×9, then ↑ ×5. | Tokens read 95 (see `keys.jsonl`). Smarter Enemies stays unticked; `+0xa60` = 2 throughout. |
| 8520 | OK (555,432). | `AnotherLevel` at 8536 returns 1, `CheckRobotOptions` at 8536, `ShowRobotOptions` at 8545. Three `UseRobot(0)` at 9089–9090 restore the saved Builder I, Striker I, Hacker I. `AnotherLevel` clears `+0xa5a`; no `ChangeTime` runs between 8532 (`+0xa5a` = 1) and 9242, the first sample after it (`+0xa5a` = 0, and `+0x324`.. holds the rolled values). |
| 10930–11639 | Clicks on Boomer, the seesaw and a drag to the top row: none of them uses it. | `DoClick` only. |
| 12064, 12255, 12414 | Use (164,154), Crash (225,275), Use (164,154). The first Use applies to Boomer, still selected. | `UseRobot(1)` at 12079 (Boomer, 10) and 12432 (Crash, 5). Tokens show 80 left. |
| 12684 | OK (425,430). | The Toolbots loading screen, then the level. |
| 17260–17472 | | `MakeRobot` type 0x37 for players 1, 2 and 3 (the homes). |
| to 21686 | No input. | The computer players make builders at 17929, 17934 and 21416. |

## Level start (`level-start.json`)

Read at the first `ChangeTime` after the first `MakeRobot` (tick 17489):

- `+0x31c` (board size) = 16, `+0x316` = 3 (two computer players), `+0xa5a` = 0, `+0xa60` = 2.
- `+0x324`..`+0x333` = `0014 0028 0003 0002 0003 0004 0004 0004`.
- Robot choices `+0xa9c` = 0x759, 0x75e, 0x763, 0x760, 0x764, 0: Builder I, Striker I, Hacker I, Striker III (Boomer), Hacker II (Crash), empty.
- Budget `+0xaa8` = 95 (bank item 0, unchanged: nothing is deducted), spent `+0xaac` = 15.

## Files

- `frames/TICK.png`: every 30th tick from launch, PNG8, except 10 frames with more than 256 colours, kept as the original PNG. All are lossless.
- `custom-level.jsonl`: in instruction order, `DoClick`, `AnotherLevel` (code+0x40290, and its return), `CheckRobotOptions` (code+0x3eea0), `ShowRobotOptions` (code+0x3bb40), `UseRobot` (code+0x3d490), `UnuseRobot` (code+0x3d630, never called), `SetBoardSize` (code+0x31dd0), `SetEnemyCount` (code+0x43aa0) and `MakeRobot` (code+0x30040), with r3, r4, r5 and lr.
- `robots.jsonl`: every `MakeRobot` return: `thing`, and the call's r4 (type) and r5 (player) at entry.
- `robots-state.jsonl`: one row per `ChangeTime` pass from the level start, in `enslaver-2`'s format (0x140 bytes of each robot in `robots.jsonl`, read at entry to `ChangeTime`). A robot appears from the pass after it is made.
- `camera.jsonl` (with `sound`), `hooks.jsonl` (`Random`, `AnotherLevel` and `MakeRobot` returns), `keys.jsonl`.
- `inputs.json`, `inputs_applied.jsonl` (the live recording), `run.json`, `state.jsonl`, `qemu_args.json` (the replay). The replay's regions are `examples/gridz_custom_level_regions.json`, which reads the game fields at every `ChangeTime`.

The optional level-1 win with a captured token was not recorded.

## Object ids and Thing list during setup (`setup-object-ids.jsonl`, `setup-thing-slots.jsonl`)

From a replay with `examples/gridz_object_id_setup_slots_regions.json`, in the formats of level18-1's files of the same names. Both run from tick 12685, just after OK; the counter is 748 at 12684. They end at the AI's first think, the first frame where `AIPGController4::PrivateChange` runs, at 17500. The object file keeps rows through 17502.

- Setup makes 1416 objects (ids 748–2163) before the first think. The first think makes 14 more (ids 2164–2177): 6 from `CreateCollection`, 4 from `ComputePostRatios`, and 2 each from `ComputeEnergyRatios` and `ComputeTilePercentRatios`.
- The board-size part: `MakeAreas` makes 32, `CreateAreaCollection` 2 and `SetMapSize` 1.
- No `TokenController` is made. The 95 tokens set on the Custom Level screen are the robot budget (`+0xaa8`), not tokens on the board.

