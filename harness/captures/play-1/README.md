# Capture: hand-played level 1, from launch

Recorded by hand with `live` (see "Playing by hand" in `../../README.md`), with code base `0x3e2cdc40` and these hooks: `--frame-pc code+0x5d7d0` (ChangeTime), `--frame-pc code+0x1720` (Camera_Thing), `--ret-hook Random=code+0xa2c88`, and `--regions examples/gridz_camera_regions.json`. It runs 16,458 ticks from the `start` snapshot and captures every 30th tick. Gridz 1.5.1 runs on Mac OS 9.2.2 in QEMU `mac99` at `-icount shift=5`, with a 640×480 screen.

`inputs.json` holds every input with its tick. The player's actions:

| Tick | Action |
|---|---|
| 5 | ⌘O launches Gridz. |
| 2449 | Clicks New Game at (345, 180). |
| 4817 | Clicks OK on the player screen at (555, 432). |
| 10441, 10497 | Plants posts at (512, 385) and (432, 293), next to the home square. |
| 10609, 10659 | Picks the wrench (160, 172) and clicks the home square (320, 345): buys a builder. |
| 11265, 11301 | Holds ← then ↑ for 400 ms each: the camera pans. |
| 11379–11595 | Drags the builder from (540, 365) to (120, 330) to steer it. The territory grows to two tiles. |
| 12360, 12462 | Wrench, then a captured tile at (560, 420): buys a second builder. |
| 12772–13423 | Picks the post tool and clicks four spots left of the territory. No post appears where clicked, for reasons not checked. |
| 13478 | A click at (135, 462) lands on the Mac OS Control Strip and opens its Keychain menu; Esc at 13507 closes it. |
| 15673, 15679 | Holds → then ↓ for 400 ms each: the camera pans back. |
| 15787, 15857 | Wrench, then (400, 420): buys a third builder. |
| 15995–16095 | Drags a builder from (400, 410) to (470, 240), up the board. |

Only builders were bought. The striker and hacker tools never appeared in the toolbar during this game, and the game didn't reach the end of level 1.

## Files

- `camera.jsonl`: one record per ChangeTime call, in `camera-1`'s format (`now`, `lastTime`, `camera`, `woken`). Each record also has `sound`, Gridz's sound settings at that frame (see "Hooks" in `../../README.md`).
- `hooks.jsonl`: all 1,090 `Random()` results. They follow the same seed-1 sequence as `new-game-1`.
- `state.jsonl`: low memory, registers, and the screen hash at every 30th tick.
- `frames/`: 39 screenshots, named by tick:
  - 420: the Green Dragon Creations splash.
  - 1170–1740, every 30 ticks: the title sequence. The grid appears at 1170, and the four robots appear at about 1320 (red), 1350 (pink), 1410 (yellow), and 1470 (purple). A 30-tick capture can't time them more closely.
  - 2400: the main menu. 4500: the player screen.
  - 4980 and 9630: the first and last captures of the Toolbots "loading…" picture.
  - 9660 and 9690: the board's zoom-in, with the "Level 1" label.
  - 10470–16440: play, around the actions above.

There is no level-summary screen, because the level didn't end.

## What it shows

- **Arrow keys pan the camera without turning it.** Each press moves the camera 1.2 units per frame, for one or two frames: ← lowers x, ↑ lowers z, and → and ↓ raise them. The box offset stays (0, 0, −50), and the box moves with the camera. The camera went from (39, 11, 51) to (36.6, 11, 48.6) and back to (39, 11, 49.8).
- **No Thing left the camera's box.** On this board every Thing stayed between x 0–58 and z −15–51, well inside the ±100 box, so this capture can't show what happens outside the box. Seeing that needs a bigger board on a later level, or an Enslaver, neither of which this game reached.
- **Gridz's sound is on throughout.** Every frame reads `soundMode` = `01 02` (sound on, music mode 2), `effectVolume` = 4, `soundSystem` = `0x0dbaf6d0`, and SoundSystem bytes `+0x12`–`+0x15` = `01 01 01 01`.

The hook logs here come from a `replay` of the recording, which matches its screens and state. The replay ran with the fix that logs a hooked call once when an interrupt re-runs its first instruction.
