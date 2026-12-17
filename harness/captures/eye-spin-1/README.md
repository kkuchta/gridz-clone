# Capture: the home robots' spinning eyes in play-1, from level start to the end

The rotation of both home eye Things on every ChangeTime from level start (tick 9621) to the end of `play-1` (tick 16457), with whether each eye's `SpinController` ran that frame.

A `replay` of `play1` (the recording behind `captures/play-1/`): `replay play1 --every 30 --regions examples/gridz_spin_regions.json --frame-pc code+0x5d7d0 --frame-pc code+0x6ffa0`. code+0x6ffa0 is `SpinController::PrivateChange(controller r3, Thing r4)`. Its regions are read at entry: the Thing's rotation at +0x74 (three floats), its position at +0x64, the controller's rate (+0x76, float) and axis flags (+0x7a..+0x7c), and the frame's `dt` (r2+0x668c).

## Findings

- **Two eye Things spin at level start.** `p1` is 0xe120340 at (39, 3, 39), above player 1's home tower: play-1's posts go in next to it. `p2` is 0xe121de0 at (9, 3, 9). Both have rate 3.75 and only the third axis flag (+0x7c) set, which turns the first rotation component, the heading.
- **Both controllers ran on every ChangeTime frame, all 339 of them, once each.**
- **Each heading step is exactly `heading + dt × 3.75`, wrapped to [0, 360),** for all 338 steps, with `dt` in ticks and no clamp.
- **The first frame's dt is 4796 ticks.** At 9621, `dt` still covers the whole level load, so the first turn takes the heading from 0 to 345 (4796 × 3.75 = 17985 ≡ 345). Every later heading is offset by that 345. The next frame is at 9651 (dt 30), and the heading becomes 97.5.
- **The y component stays at 0.0.** The third component does change, but the controller doesn't change it: p1 is 0, then −6 for one frame, then 0, then 1.2 at 11303, 2.4 from 11323, and back to 1.2 at 15700 and 0 at 15722. p2 is the same 30 lower, starting from −36.
- **Headings in the screenshots** (each shows the last frame's finished turn):

  | Screenshot tick | Last ChangeTime | p1 heading | p2 heading |
  |---|---|---|---|
  | 10470 | 10463 | 262.5 | 262.5 |
  | 12330 | 12322 | 33.75 | 33.75 |
  | 13290 | 13287 | 52.5 | 52.5 |

## Files

- `spin.jsonl`: one row per ChangeTime from 9621, with `tick`, `icount`, and `now` (r4). Each row also has `p1` and `p2` objects:
  - `ran` says whether that eye's `PrivateChange` ran in that frame.
  - `dt` and `rate` are read at entry.
  - `rotBefore` is +0x74 at entry, before this frame's `RotateBy`.
  - `rotAfter` is the next frame's `rotBefore`. Nothing else turns the heading between frames.
- `frames/`: the replay's screenshots at 10470, 12330, and 13290.
- `run.json`, `qemu_args.json`: as in the other captures.
