# Capture: hand-played level 1, from launch

Recorded by hand with `live` (see "Playing by hand" in `../../README.md`), with code base `0x3e2cdc40` and these hooks: `--frame-pc code+0x5d7d0` (ChangeTime), `--frame-pc code+0x1720` (Camera_Thing), `--ret-hook Random=code+0xa2c88`, and `--regions examples/gridz_camera_regions.json`. It runs 16,458 ticks from the `start` snapshot and captures every 30th tick. Gridz 1.5.1 runs on Mac OS 9.2.2 in QEMU `mac99` at `-icount shift=5`, with a 640×480 screen.

`inputs.json` holds every input with its tick. Gridz handles a click when its event loop calls `SpriteGame::DoClick` (code+0x29c30), from 3 to 133 ticks after the button went down, and acts on it at a later frame. `clicks.jsonl` (below) shows each step:

| Input tick | Action | `DoClick` tick | What Gridz did |
|---|---|---|---|
| 5 | ⌘O launches Gridz. | | |
| 2449 | Clicks New Game at (345, 180). | 2452 | |
| 4817 | Clicks OK on the player screen at (555, 432). | 4820 | |
| 10441 | Clicks (512, 385), next to the home square. | 10446 | `PlantPost` at 10461 |
| 10497 | Clicks (432, 293). | 10540 | `PlantPost` at 10558 |
| 10609 | Clicks the wrench at (160, 172). | 10670 | The wrench button tracks until mouse-up state 0x57b at 10701; the tool changes from 0x73b to 0x73c at the 10702 frame. |
| 10659 | Clicks the home square at (320, 345). | 10746 | `PlayerMakeRobot` (type 0x28, a builder) at 10772. The tool reverts to 0x73b. |
| 11265, 11301 | Holds ← then ↑ for 400 ms each: the camera pans. | | |
| 11379 | Drags from (540, 365) to (120, 330), meant to steer the builder. | 11397 | `PlantPost` at 11416: with the tool back at 0x73b, the drag planted a post instead. The builder moved on its own. |
| 12360, 12462 | Wrench, then a captured tile at (560, 420). | 12364, 12490 | `PlayerMakeRobot` (builder) at 12507 |
| 12772–13420 | Picks the post tool at (128, 172), then clicks (135, 320), (230, 265), (137, 322), and (222, 321). | 12791–13553 | `PlantPost` at 12899, 12986, 13417, and 13573. The screenshots show no new post at those spots right away. |
| 13478 | A click at (135, 462) lands on the Mac OS Control Strip and opens its Keychain menu; Esc at 13507 closes it. | none | |
| 15673, 15679 | Holds → then ↓ for 400 ms each: the camera pans back. | | |
| 15787, 15857 | Wrench, then (400, 420). | 15811, 15944 | `PlayerMakeRobot` (builder) at 15964 |
| 15995 | Drags from (400, 410) to (470, 240). | 16048 | `PlantPost` at 16068 |

Only builders were bought, and **no robot was steered**: both drags planted posts, and `GuideRobot` never ran. The striker and hacker tools never appeared in the toolbar during this game, and the game didn't reach the end of level 1.

## Files

- `camera.jsonl`: one record per ChangeTime call, in `camera-1`'s format (`now`, `lastTime`, `camera`, `woken`). Each record also has `sound`, Gridz's sound settings at that frame (see "Hooks" in `../../README.md`).
- `clicks.jsonl`: the click path, from two replays with extra hooks (`examples/gridz_click_regions.json`), merged in instruction-count order. One record per hit of:
  - `DoClick` (with the click Point as `v`, `h`).
  - `HandleISpEvent` (code+0x454a0): never hit, because InputSprocket is off.
  - `CursorMoveBy` (code+0x73eb8, the cursor's `MoveBy` call in `UIGroundLocation::PrivateChange`): `v` and `h` are `r26+0xdc` and `+0xde`, the mouse in view coordinates; `f1`–`f3` are the move (dx, dy, dz); `cursorPos` is the cursor before the move, where it has just followed the camera.
  - `PlayerMakeRobot` (r4 = type), `PlantPost` (with `cursorPos`), and `Board::PlantPost` (code+0x7eac0, with `px`, `py`, `player`, and `kind`; the second replay).
  - `Controller::CheckState` (r3 = controller, r4 = state; every controller, not only the game's), `UIPGSelector::StartDrag` and `EndDrag`, and `GuideRobot` (never hit).

  Each ChangeTime record also has the game object's mouse (`+0x30`), click flags (`+0x0c`, `+0x0d`), last click (`+0x22`), clicked button (`+0x26`), button tracking flag (`+0x3e`), tool (`+0x2f8`), drag flag (`+0x368`), the cursor Thing's position, and the window-origin and view globals. Its `frame` counts ChangeTime calls from 0.
- `keys.jsonl`: every `KeyMap` change, from a replay. ← is down 11266–11291, ↑ 11314–11340, Esc at 13508, → 15674–15698 and ↓ 15722–15746. ↑ and ↓ were sent at 11301 and 15679 but waited behind the previous key's queued delay (see the harness README).
- `hooks.jsonl`: all 1,090 `Random()` results. They follow the same seed-1 sequence as `new-game-1`.
- `state.jsonl`: low memory, registers, and the screen hash at every 30th tick.
- `frames/`: 50 screenshots, named by tick:
  - 420: the Green Dragon Creations splash.
  - 1170–1740, every 30 ticks: the title sequence.
  - The exact title timings, from a replay that saved every tick (`replay play1 --ticks 1560 --every 1`). Each event has the tick before it and the tick it happens: the title wipes in over the splash at 1154 and is complete at 1158 (1154, 1158); the red robot appears at 1297 (1296, 1297); the version and copyright text at 1298 (1298); pink at 1322 (1321, 1322); yellow at 1384 (1383, 1384); purple at 1445 (1444, 1445). So the robots arrive 25, 62, and 61 ticks apart.
  - 2400: the main menu. 4500: the player screen.
  - 4980 and 9630: the first and last captures of the Toolbots "loading…" picture.
  - 9660 and 9690: the board's zoom-in, with the "Level 1" label.
  - 10470–16440: play, around the actions above.
- `frames-level-start/`: every drawn frame from the start of level 1 (tick 9621) to 10520, 58 screenshots, from a replay that saved every tick (`--ticks 10520 --every 1`). Gridz draws each frame over several ticks, so each file is the last tick of one draw, when the screen stops changing. The palette's button doors open between 9679 and 9738. `camera.jsonl` has the matching ChangeTime rows.

There is no level-summary screen, because the level didn't end.

## The first passes' drawing (`first-passes-blits.jsonl`, fitted rule R10)

From a replay with `examples/gridz_radar_copy_regions.json` over ticks 1140–1310, which cover the first five passes (`ChangeTime` at 1151, 1249, 1293, 1300 and 1307). One row per hit, in instruction order, of `ChangeTime`, `ForegroundDirect::AddToScene` (code+0x6f750), `HalfScene::RenderBackground` (code+0x5220), `PGScene::RenderBackground` (code+0x67b0), `OffScreen::Copy` (code+0x54990), `DuplicateToWindow` (code+0x54390) and every `OffScreen::CopyTo` overload. Rects are `[top, left, bottom, right]`; `copyToRect6` is the rect in r6, and `dupRect` the one in r5.

- **`ForegroundDirect::AddToScene` and `HalfScene::RenderBackground` never run** in these passes.
- **`0xdbb5f60` is the whole-screen back buffer**, not a radar offscreen: each pass ends with `DuplicateToWindow(0xdbb5f60 → window, [20, 0, 480, 640])` from code+0x50ac. Its coordinates are the window's less the 20-pixel menu bar.
- Each pass first copies the background offscreen `0xdbbc7a0` (460 × 640) into it whole (`CopyTo` from code+0x5827c). It then copies five offscreens `0xdbbcf10`, `0xdbbd190`, `0xdbbd410`, `0xdbbd690` and `0xdbbd910` from code+0x57fd0, to `[53,113,104,168]`, `[122,113,174,168]`, `[196,130,244,151]`, `[117,269,163,314]` and `[111,332,170,384]`, the same in every pass.
- From the third pass (1293), two more offscreens come from code+0x5827c right after the background, `0xdd82770` to `[378,120,392,330]` and `0xdd83830` to `[422,210,436,462]`. One sprite is also drawn through `CopyTo` from code+0x598d4, which calls `OffScreen::Copy` from code+0x51a80. At 1295 that copy has source `[0,0,73,84]` and destination `[109,389,193,485]`; its source port is 460 × 640.
- `PGScene::RenderBackground` runs at 1153, 1244 and 1305, outside the passes. Each time it duplicates the background `0xdbbc7a0` straight to the window (code+0x687c).
- **No copy draws the radar's marker** in these passes. The radar's port is `[5, 288, 133, 416]` in the back buffer. Only the lower parts of the fourth and fifth part copies above overlap it, and those copies are the same in every pass. The earlier QuickDraw hooks (`CopyBits`, `FrameRect`, `PaintRect`, `LineTo`) never hit either. So the marker is drawn some other way, probably by writing pixels directly. The 127 × 127 clip is still unexplained.

## What it shows

- **A click acts in the first frame after `DoClick`, at the mouse's position then, not at the click point.** Each frame the cursor first follows the camera to (39, 11, 51), then moves to the ground under the mouse, with v = mouse v − 154 and h = mouse h. The plant at 10461 uses the cursor from that same frame, (48.10, 0, 41.90), and plants corner (8, 7). The click at (432, 293) reached `DoClick` at 10540, but by the next frame the mouse was at (365, 225), heading for the wrench. So the plant at 10558 used cursor (45.88, 0, 21.67) and corner (8, 4).
- **Arrow keys pan the camera without turning it.** Each press moves the camera 1.2 units per frame, for one or two frames: ← lowers x, ↑ lowers z, and → and ↓ raise them. The box offset stays (0, 0, −50), and the box moves with the camera. The camera went from (39, 11, 51) to (36.6, 11, 48.6) and back to (39, 11, 49.8).
- **No Thing left the camera's box.** On this board every Thing stayed between x 0–58 and z −15–51, well inside the ±100 box, so this capture can't show what happens outside the box. Seeing that needs a bigger board on a later level, or an Enslaver, neither of which this game reached.
- **Gridz's sound is on throughout.** Every frame reads `soundMode` = `01 02` (sound on, music mode 2), `effectVolume` = 4, `soundSystem` = `0x0dbaf6d0`, and SoundSystem bytes `+0x12`–`+0x15` = `01 01 01 01`.

The hook logs here come from a `replay` of the recording, which matches its screens and state. The replay ran with the fix that logs a hooked call once when an interrupt re-runs its first instruction.

- `addtoscene-gates.jsonl`: ticks 15950–16010, from a replay with `examples/gridz_addtoscene_gates_regions.json`, in instruction order. ChangeTime rows (`frame`), `FastBoard::AddToScene` (code+0x848d0, with the board's +0x32c), and for robots only (types 0x28–0x36): `CheckAddToScene` (code+0x1db0: `b26`, `b27`, `camera`, `cameraPos` +0x64), `RenderThing` (code+0x14c0: `b29`), `PieceSprite::AddToScene` (code+0x89e40: `pos64`, `f7c` +0x7c, `prior88`, `camera`, `cameraPos`, `board32c`), and the gates inside it, attributed to the preceding entry: `IsLocationVisible` (code+0x89e8c, its result in `r3`), `f2` (code+0x89e94, the Thing's +0xf2), `scale` (code+0x89ed4, f31), `point` (code+0x89f50, the two shorts at r1+0x40), and `image` (code+0x89f64, `r3`). Floats have `value` and `hex`. The board pointer is the global at 0x100b8abc (`r2+0x66ec`). The Thing's global-slot index is not logged.
- `x2fix.jsonl`: every call of the Toolbox `X2Fix` glue (code+0xa1fb0) on ticks 1140–1260, 11270–11370 and 15670–15760, from a replay with `examples/gridz_x2fix_regions.json`: `lr`, the input `f1` (hex double and `f1_value`), the result `r3` (hex and signed `result`), and `x65536`, the input times 65536. All 1,497 results equal floor(x·65536 + 0.5): **X2Fix rounds to nearest, and ties go up.** DrawBoardTilesBB's calls (lr code+0x5ca7c, +0x5ca8c, +0x5ca9c) convert x 37.8 to 2477261 (2477260.75), x 36.6 to 2398618 (a tie at 2398617.5) and z 48.6 to 3185050 (a tie at 3185049.5). No negative input was a tie, so ties toward +∞ and ties away from zero are not told apart. Negative inputs round to nearest too: −1.38174 gives −90554 (−90553.54), −0.2 gives −13107 (−13107.21). The window around tick 1151 has 20 calls, none from DrawBoardTilesBB, so the z −6.4 conversion isn't in it.
