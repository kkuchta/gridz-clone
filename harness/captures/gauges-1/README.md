# Capture: the Console gauges on level 21 with your robot counts above the others'

`hacker-1` never gives the gauges a non-zero input, because nobody's robot count differs while a robot tool is selected. This live recording starts a game on level 21 (ten players), gives you 4,096 energy, buys robots of each kind you're offered, and selects each robot tool in turn.

**This capture changes the game with two pokes,** which `run.json` keeps under `pokes`:

| Poke | Effect |
|---|---|
| `--poke code+0x48800:r3+0x15c=0014` | The new game starts on level 21 (tick 4828). |
| `--poke 'code+0x3b2c0#586:r3+0x30a>0x14>0x0>0x14e=00001000'` | At the 586th `CheckGuages` call (tick 11060), player 1's energy (the first `PlayerPieceSprite` in the game's player collection, `+0x14e`) becomes 4,096. |

Other options: `--every 300 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), `AnimGauge::AddToScene` (code+0xcf40), `GaugeDirect::SetGuageRatio` (code+0x6f240), and `PowerGridGame::CheckGuages` (code+0x3b2c0); `--ret-hook RelativeRobotCount=code+0x372f0`; and `--regions examples/gridz_anim_gauge_regions.json`. It runs 13,794 ticks, and a replay of it is identical.

## What the gauges read

- **`CheckGuages` sets the five ratios to `(RelativeRobotCount(1, type) + 50) / 100`.** The divisor is the float at `[TOC−0x7210 table]+0x140`, which is 100. `RelativeRobotCount(player, type)` is the player's count of that type minus the sum over all players divided (as an integer) by the number of players. The game mode at `game+0x2f8` picks the types: 0x73c–0x740 (wrench) types 0x28–0x2c, 0x746–0x74a (saw) 0x2d–0x31, and 0x750–0x754 (hacker) 0x32–0x36. 0x73b, 0x743 and 0x744 give 0 for all five, and mode 0 skips the update.
- **Here the saw tool reads 1, 2 and 3 for type 0x2d (the Enslaver),** at ticks 11574, 11730 and 11903, so gauge 0's ratio goes 0.51, 0.52, 0.53. The other inputs stay 0: on level 21, ten players share the total, so one or two robots of a kind round away. trunc(0.53 × 7) is still 3, so gauge 0 still shows Guage frame 3.
- **The gauges also animate on every tool change.** Changing the mode sends the ratio to 1.0 or 0.0 for a few passes, and the Guage frame steps toward 6 or 0 one frame per pass before settling back at 3, as at 11529–11623 and 12031–12197.

## Files

- `gauges.jsonl`: in instruction order: `CheckGuages` (`gameMode`, `game130`), `RelativeRobotCount` (`player`, `robotType`, `result`), `SetGuageRatio` (`gauge`, `ratio`, `caller`), and `AnimGauge::AddToScene` (`ratio`, `baseFrame`, `guageFrame` at entry, `guageFrameCount`, `rect`).
- `frames/`: every 300th tick from 11400 to 13500.
- `hooks.jsonl` (Random results, the pokes, and RelativeRobotCount returns), `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
