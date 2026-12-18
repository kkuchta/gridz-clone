# Capture: level 1 in screen mode 5 (800×600), camera panned to both z limits

Gridz 1.5.1 on Mac OS 9.2.2, on the 800×600 machine built by `make_machine.py 800x600` (`GRIDZ_WORK=harness/work-800x600`). Gridz loads its code at `0x3e37dc40` on this machine, not at the 640×480 machine's `0x3e2cdc40`; every hook address in `run.json` uses this base.

The recording was made with `live`; the hooks come from a `replay` of it (`ChangeTime` code+0x5d7d0, `Camera_Thing` code+0x1720, `DoClick` code+0x29c30, `KeyboardSnapShot` code+0x14490, `CopyKeys` code+0x147b0, `Random` returns; regions `examples/gridz_camera_regions.json`). The replay reaches every key edge at the same instruction count as the recording. Its screenshots match the recording's through tick 14820 and then differ by a few pixels: the live run paused there to sample registers, which moved the harness's tick boundaries, not the guest's path. The frames here are the replay's.

## What the screen looks like

Gridz fills the 800×600 screen below the menu bar and above the Control Strip, with a layout of its own for this size: the toolbar, gauges and ring sit wider than at 640×480, and the board view is bigger. The window rectangle was not read from memory.

## Inputs

| Tick | Input |
|---|---|
| 0 | ⌘O launches Gridz. |
| 2418 | Options at (164,275). |
| 2922–3804 | The screen-size monitor at (570,285), clicked 8 times. It cycles 640×480 → 960×720 → 800×600 (it offers 960×720 even on an 800×600 screen); the last click leaves it on 800×600. |
| 3984 | Done at (647,485). |
| 4548 | New Game at (409,240). |
| 6916 | OK on the player screen at (620,490). |
| 12723–13024 | ↑ held: the camera pans to z 24.0, its near limit, and stays there. |
| 13844–14145 | ↓ held: z goes back to 53.1, its far limit (the level starts at 51.0). |
| 14849–15571, 16293–17496 | ↑, then ↓, held longer: the camera again stops at 24.0 and 53.1. |

Key ticks are the measured KeyMap edges from `keys.jsonl`.

## Files

- `frames/TICK.png`: every 30th tick from 1350 to 18330, PNG8 (lossless for these frames).
- `camera.jsonl`: one record per `ChangeTime`, in `camera-1`'s format, with `sound`.
- `hooks.jsonl`: `Random` returns.
- `keys.jsonl`: every KeyMap change, per tick.
- `polls.jsonl`: from launch, in instruction order, every `ChangeTime` (`now`), `DoClick`, `KeyboardSnapShot` and `CopyKeys` hit, with r3, r4 and lr.
- `inputs.json`, `inputs_applied.jsonl` (the live recording), `run.json`, `state.jsonl`, `qemu_args.json` (the replay).
