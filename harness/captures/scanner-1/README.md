# Capture: the scanner ball through five tool changes on level 1

The scanner ball (`RedBallDirect`, at window (524, 19), 100×100) shuts and reopens whenever the tool changes. This capture saves one screenshot per game frame across five palette clicks. Each frame comes with its ChangeTime and the ball's state as `DrawInsideRobot` sees it.

Recorded with `live` on an ordinary level 1, with no pokes: ⌘O, New Game, and OK as in `play-1`, then nothing until energy reached 47. Options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), `RedBallDirect::DrawInsideRobot` (code+0xd690), `SetGuages` (code+0x32720), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_scanner_regions.json`. It runs 13,284 ticks.

| Click (input tick) | Button | `DoClick` | `SetGuages` (tool) |
|---|---|---|---|
| 12134 | wrench (160, 172) | 12138 | 12151 (0x73c) |
| 12318 | saw (193, 172) | 12325 | 12340 (0x746) |
| 12526 | select (96, 172) | 12536 | 12549 (0x743) |
| 12714 | post (128, 172) | 12719 | 12732 (0x73b) |
| 12898 | wrench (164, 172) | 12907 | 12920 (0x73c) |

No robot was bought.

## Files

- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `scanner.jsonl`: every hook hit from tick 12108 to 13100, in order. It has 146 frames.
  - `ChangeTime` rows carry `frame` (ChangeTime count from 0), `icount`, `now`, `lastTime`, and `screenshot`.
  - `RedBallDirect::DrawInsideRobot` rows carry `ball` (r3) and `bytes156`, the ball's bytes `+0x156`–`+0x16f` as hex: the swap time, the current and pending pictures, the inside frame `+0x16c`, and its direction `+0x16e`.
  - `SetGuages` rows carry `tool` (r4), and `DoClick` rows carry the click point.
- `frames/`: one screenshot per frame, 146 in all. A frame's screenshot is taken at the start of the tick when the next frame's ChangeTime runs, so its drawing is complete and the next frame's hasn't begun. Files are named by that tick. They come from a `replay` that saved every tick (`--every 1`).
- `hooks.jsonl`, `state.jsonl` (every 30th tick), `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.

The replay matches the recording's screens and state at every tick both captured, and its Random results match.
