# Capture: a level-1 game at difficulty 3 (Smarter Enemies)

A live recording of a new level-1 game with **Smarter Enemies** ticked on the player setup screen, so the computer player runs `AIPGController5` instead of `AIPGController4`. After OK the player does nothing for about 11,000 ticks of play. It uses no pokes. `PowerGridGame+0xa60` (0xdbaf4a0; the game object is 0xdbaea40) reads 3 at tick 11017; `run.json` records it as `aiType`. The code base is 0x3e2cdc40.

The setup screen took three clicks. The ones at (397,77), press 4770, and (398,83), press 4948, left the option off. The one on the label at (440,84), press 5198, turned it on, and a screenshot about 90 ticks later shows "Smarter Enemies" lit with the cursor elsewhere. OK (555,432) is pressed at 5412. Level 1 has one computer player, player 2.

## Files

- `ai.jsonl`: every hit of the frame hooks, in order: `ChangeTime` (code+0x5d7d0, `now`; the gap between passes is the difference of consecutive `now` values); `MakeRobot` (code+0x30040); `AIPGController4::PrivateChange` (code+0x613c0), which `AIPGController5` inherits; and the `AIPGController5` entry points `HandleNextAIEvent` (code+0x94cd0), `AddAIEvent` (code+0x94eb0), `BuildRobotAtLocation` (code+0x95030), `ComputeNeeds` (code+0x950f0), `CheckNeeds` (code+0x95380), `PossibleTarget` (code+0x95830), `PostAttacked` (code+0x95b40), `CheckAggression` (code+0x95c50) and `DoRandomMove` (code+0x95f40). Each has `tick`, `icount`, r3–r6 and `lr`.
- `hooks.jsonl`: every `Random` (code+0xa2c88) result.
- `robots.jsonl`: every `MakeRobot` from a replay with its return hooked: `thing` (the result), `type`, `player`, `lr`.
- `robots-state.jsonl`: one row per ChangeTime pass from tick 9987, from a replay with `examples/gridz_diff3_robot_state_regions.json` (0x140 bytes of each of the 8 robots, read at entry to ChangeTime). In enslaver-2's format: `pass`, `frame`, `tick`, `icount`, `now`, and `robots`, each with `thing`, `type`, `owner`, `pos` (+0x64), `heading` (+0x74), `f70` and `f78`, as `value` and `hex`. A robot appears from the pass after it is made.
- `keys.jsonl`: every `KeyMap` change (only ⌘O).
- `frames/`: 4800 (the setup screen), 10020, 10500, 12000, 14400, 16800, 19200, 19920 and 21000, PNG8.
- `state.jsonl` (every 30 ticks), `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.

## What it shows

- **Player 2 runs `AIPGController5`.** `HandleNextAIEvent`, `ComputeNeeds`, `CheckNeeds` and `CheckAggression` run 275 times each, from tick 10229, `PossibleTarget` 490 times, and `DoRandomMove` 196 times from 10894. `PrivateChange` runs 1393 times. `PostAttacked` never runs.
- **It builds six robots through `BuildRobotAtLocation`** (6 `AddAIEvent` calls): builders (0x28) at 10230 and 14886, hackers (0x32) at 19402, 19918 and 20948, and a striker (0x2d) at 19879. The two home robots (0x37) are made at 9987 (player 1) and 10112 (player 2).
