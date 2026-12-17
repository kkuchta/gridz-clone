# Capture: the robot options screen between level 1 and level 2

A live recording that replays `hacker-1`'s inputs to win level 1 with two hackers. It pokes player 1's token bank to 30 so that `CheckRobotOptions` shows the robot options screen instead of starting level 2. The new game's ↑ presses never reach the bank: the arrow keys act only in the Game Options state, and `CheckRobotOptions` runs only on the next-level path (game method 0x1ba).

**This capture changes the game with three pokes,** kept in `run.json` under `pokes`:

| Poke | Effect |
|---|---|
| `--poke code+0x32e20#1:r4=00000032` | The first purchase is a level-1 hacker, as in hacker-1. |
| `--poke code+0x32e20#2:r4=00000036` | The second purchase is a level-5 hacker. |
| `--poke 'code+0x3eea0#1:r3+0xa78>0x14>0x0=0000001e'` | At entry to `CheckRobotOptions` (tick 16993), token bank item 0 (`game+0xa78`, collection data at +0x14) becomes 30. A poke at the first purchase is wiped: the bank resets to 0 at level end (tick 14368). |

The game object is 0xdbaea40. The recording drifts from hacker-1 because of the poked bank, but its own replay is identical.

## Timeline

| Tick | Event |
|---|---|
| 16960 | Click "next level" on the summary. |
| 16993 | `CheckRobotOptions`; 17008 `ShowRobotOptions`. |
| 17542–17543 | Setup: three `UseRobot(0)` calls, then `StartTokenSlide` and `ChangeTokenCount` −3 and −9 on the two abacus controllers. |
| 17710 | The screen finishes loading (the screenshots stop cycling the loading cursor). |
| 18673–19224 | The requested clicks at the given window coordinates. Most miss: the window's content starts 20 px lower. Only Don't Use (press 19220) lands, `UnuseRobot` at 19253 (no robot selected; the bank slides back +3/+9). |
| 19443–19982 | The same sequence at y + 20, which works: Builder 2 (19443), Use (press 19544 → `UseRobot(1)` at 19576, cost 5), Hacker 3 (19655), Use (19770 → `UseRobot(1)` at 19810, total 15), Builder 2 (19877), Don't Use (19978 → `UnuseRobot` at 20023, total 10). |
| 20361 | OK. Level 2 loads and starts with 30 tokens shown (MakeRobot of the home robots at 20961). |

At OK the choices at `game+0xa9c..+0xaa6` are (0, 0x75e, 0x763, 0x765, 0, 0), `+0xaa8` is 30 and `+0xaac` is 10 (read live at tick 20367).

## Files

- `frames/`: every 5th tick from 17000 to 20500, plus every 300th tick. Re-encoded as 8-bit-palette PNGs; each matches the replay's screenshot pixel for pixel.
- `options.jsonl`: every `CheckRobotOptions` (code+0x3eea0), `ShowRobotOptions` (code+0x3bb40), `UseRobot` (code+0x3d490), `UnuseRobot` (code+0x3d630), `StartTokenSlide` (code+0x3d940), `ChangeTokenCount` (code+0x7a280) and `MakeRobot` hit from tick 16900 on, with `r3`, `r4` (signed), `lr`, `choicesA9C` (six shorts), `aa8`, `aac`, and `tokenBank0`, all read at entry.
- `frames.jsonl`, `hooks.jsonl`: the raw hook logs, from a replay with `examples/gridz_robot_options_regions.json`. `hooks.jsonl` has every `GetRandom` (code+0x13180) and `Random` call with `entry_lr`. Only one of each falls while the screen is up.
- `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
