# Capture: level 1 in screen mode 6 (960×720) on a 1024×768 screen, camera panned to both z limits

Gridz 1.5.1 on Mac OS 9.2.2, on the 1024×768 machine built by `make_machine.py 1024x768` (`GRIDZ_WORK=harness/work-1024x768`). The Control Strip offers no 960×720, so this is the smallest Mac screen that fits Gridz's 960×720 mode; the screenshots are 1024×768. Gridz loads its code at `0x3e37dc40` on this machine, as on the 800×600 one; every hook address in `run.json` uses this base.

The recording was made with `live`; the hooks come from a `replay` of it, with the same hooks and regions as `screen-mode5-1`. Every one of the replay's 749 screenshots is byte-identical to the recording's.

## What the screen looks like

Gridz blacks out the 1024×768 screen between the menu bar and the Control Strip and draws its 960×720 layout in it. The window rectangle was not read from memory.

## Inputs

| Tick | Input |
|---|---|
| 2400 | ⌘O launches Gridz. |
| 4838 | Options at (292,359). |
| 7246 | The screen-size monitor at (710,369), once: 640×480 → 960×720. |
| 7606 | Done at (775,569). |
| 9978 | New Game at (537,324). |
| 12350 | OK on the player screen at (750,575). |
| 18957–19679 | ↑ held: the camera pans from z 51.0 to 28.8, its near limit here, and stays there. |
| 20401–21604 | ↓ held: z goes to 52.32, its far limit here. |

Key ticks are the measured KeyMap edges from `keys.jsonl`. **The z limits differ from mode 5's** (24.0 and 53.1 in `screen-mode5-1`), so they depend on the screen mode.

## Files

- `frames/TICK.png`: every 30th tick from 3750 to 22440, PNG8 (lossless for these frames).
- `camera.jsonl`: one record per `ChangeTime`, in `camera-1`'s format, with `sound`.
- `hooks.jsonl`: `Random` returns.
- `keys.jsonl`: every KeyMap change, per tick.
- `polls.jsonl`: from launch, in instruction order, every `ChangeTime` (`now`), `DoClick`, `KeyboardSnapShot` and `CopyKeys` hit, with r3, r4 and lr.
- `inputs.json`, `inputs_applied.jsonl` (the live recording), `run.json`, `state.jsonl`, `qemu_args.json` (the replay).
