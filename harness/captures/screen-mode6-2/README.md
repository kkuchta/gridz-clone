# Capture: level 1 in screen mode 6 on a real 960×720 screen, camera panned to both z limits

Gridz 1.5.1 on Mac OS 9.2.2, on the 960×720 machine built by `make_machine.py 960x720` (`GRIDZ_WORK=harness/work-960x720`, QEMU built with `qemu-960x720.patch`). This is the real mode 6: the Mac's screen is 960×720 and Gridz fills it, so the screenshots are 960×720. `screen-mode6-1` is the earlier stand-in, which drew the same mode centred on a 1024×768 screen. Gridz loads its code at `0x3e37dc40` on this machine; every hook address in `run.json` uses this base.

The recording was made with `live`; the hooks come from a `replay` of it, with the same hooks and regions as `screen-mode6-1`. Every one of the replay's 670 screenshots is byte-identical to the recording's.

## What the screen looks like

Gridz's main menu, Options and player setup are the 1024×768 layout moved up and left by (32,24), which is half the size difference. So every click in this capture is 32 px left of and 24 px above the same click in `screen-mode6-1`. In the game, the console, radar and grid fill the screen between the menu bar and the Control Strip.

## Inputs

Ticks count from ⌘O.

| Tick | Input |
|---|---|
| 0 | ⌘O launches Gridz. |
| 2446 | Options at (260,335). |
| 4854 | The screen-size monitor at (678,345), once: 640×480 → 960×720. |
| 5214 | Done at (743,545). |
| 7584 | New Game at (505,300). |
| 9954 | OK on the player screen at (718,551). |
| 16561–17283 | ↑ held: the camera pans from z 51.0 to 28.8, its near limit, and stays there. |
| 18005–19208 | ↓ held: z goes to 52.32, its far limit. |

Key ticks are the measured KeyMap edges from `keys.jsonl`. **The z limits are the same as `screen-mode6-1`'s** (28.8 and 52.32), so the 1024×768 stand-in got the camera right.

## Files

- `frames/TICK.png`: every 30th tick from 1350 to 20070, plus every tick in 16540–16800 (the start of the ↑ pan) whose screen differs from the tick before. PNG8, lossless.
- `camera.jsonl`: one record per `ChangeTime`, in `camera-1`'s format, with `sound`.
- `hooks.jsonl`: `Random` returns.
- `keys.jsonl`: every KeyMap change, per tick.
- `passes.jsonl`: for each screenshot, the game pass whose window blit landed last before it, as in selection-3: the `DuplicateToWindow` rects (view and radar), the console's `OffScreen::CopyTo` draws straight to the window, and `next_pass_started` when a newer pass had begun. From a replay with `examples/gridz_window_blit_regions.json` and every-tick blit hooks in 12000–12120 and 16540–16800; the earlier window was still level loading and has no passes. So only the 110 frames from 16544 to 16800 have `pass`, `blits` and `console`; frames after 16800 keep `next_pass_started` and `render_return` (hooked throughout) but have no blit log. The replay's 670 shared screens matched the recording.
- `polls.jsonl`: from launch, in instruction order, every `ChangeTime` (`now`), `DoClick`, `KeyboardSnapShot` and `CopyKeys` hit, with r3, r4 and lr.
- `inputs.json`, `inputs_applied.jsonl` (the live recording), `run.json`, `state.jsonl`, `qemu_args.json` (the replay).
