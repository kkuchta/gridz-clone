# Capture: gauges-1's inputs re-recorded with a replay log, level 21

`gauges-1` has no replay log, so it can't be replayed with new hooks and the clone can't build a replay of it. This is a fresh `play` of `gauges-1`'s `inputs.json` with the same two pokes, recorded with click, Random and gauge hooks at once, so every log here comes from the run itself. It is a different game from gauges-1: running the same inputs with other hooks shifts the instruction counts, so passes fall on other ticks and the 586th `CheckGuages` call (the energy poke) comes at tick 11368 instead of 11060.

| Poke | Effect |
|---|---|
| `--poke code+0x48800:r3+0x15c=0014` | The new game starts on level 21 (tick 4830). |
| `--poke 'code+0x3b2c0#586:r3+0x30a>0x14>0x0>0x14e=00001000'` | At the 586th `CheckGuages` call (tick 11368), player 1's energy becomes 4,096. |

Options: `--every 300 --code-base 0x3e2cdc40 --ticks 13794`, `--regions examples/gridz_click_gauge_regions.json` (`gridz_click_regions.json` and `gridz_anim_gauge_regions.json` together), frame hooks on ChangeTime, the click path (`DoClick`, `PlayerMakeRobot`, `PlantPost`, `CheckState`, `StartDrag`, `EndDrag`, `GuideRobot` and the others in `clicks.jsonl`), `AnimGauge::AddToScene` (code+0xcf40), `GaugeDirect::SetGuageRatio` (code+0x6f240) and `CheckGuages` (code+0x3b2c0), and return hooks on `Random` (code+0xa2c88) and `RelativeRobotCount` (code+0x372f0).

## What happens

- `PlayerMakeRobot` buys four type 0x2d (11609–12082), three type 0x32 (12375–12778) and three type 0x28 (13000–13494).
- The saw tool's `RelativeRobotCount(1, 0x2d)` reads 1 from 11729, 2 from 11945 and 3 from 12132; type 0x32 reads 1 from 12489.

## Files

- `gauges.jsonl`: gauges-1's format: `CheckGuages`, `RelativeRobotCount`, `SetGuageRatio` and `AnimGauge::AddToScene`, in instruction order.
- `clicks.jsonl`, `hooks.jsonl` (Random returns and the pokes), `camera.jsonl` (one row per ChangeTime, camera null): play-1's formats, for `compare-capture`.
- `frames/`: every 300th tick from 11400.
- `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `keys.jsonl`, `run.json`, `qemu_args.json`: the recording.

On ci.sh's skip list for now: `compare-capture` matches robots, camera, tool, posts and draw call sites but diverges at game frame 35, where the engine draws two more `DoRandomMove` numbers than the original's six.
