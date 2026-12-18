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

## The title sequence's drawing (`first-passes-blits.jsonl`)

From a replay with `examples/gridz_radar_copy_regions.json` over ticks 1140–1310. **These are the title sequence's passes, not the game's**: the level starts at 9621. One row per hit of `ChangeTime`, `ForegroundDirect::AddToScene` (code+0x6f750), `HalfScene::RenderBackground` (code+0x5220), `PGScene::RenderBackground` (code+0x67b0), `OffScreen::Copy` (code+0x54990), `DuplicateToWindow` (code+0x54390) and every `OffScreen::CopyTo` overload. Rects are `[top, left, bottom, right]`. Each pass copies background `0xdbbc7a0` into the screen buffer `0xdbb5f60` and then five part copies, and duplicates `0xdbb5f60` to the window at `[20, 0, 480, 640]` (code+0x50ac). The `OffScreen::Copy` from 1295 draws the red robot.

## The level's first passes and the radar marker (`level-start-blits.jsonl`, fitted rule R10)

From a replay with `examples/gridz_radar_level_regions.json` over ticks 9600–9710, which covers the level's first passes (`ChangeTime` at 9621, 9651, 9665, 9681 and 9694). It logs the same calls, plus `Background::AddToScene` (code+0x8fbd0) and `AnimWorld::DrawFrame` (code+0x58040), with DrawFrame's point (`r1+0x38`) and the out-rect it fills (`*(r1+0x3c)`, read at its return). Each `ChangeTime` row has the scene `0xdbb1e30`'s radar `AlignWorld` (`+0x34`) and `+0x68`.

- **The radar AlignWorld is `0xdeaa8c0`,** and scene `+0x68` is 3 in every pass. `CreateRadar` ran before this window.
- **The marker draws into the radar offscreen.** In each pass, MultiWorld `0xdf40940`'s `DrawFrame` (from code+0x59d64) calls `CopyTo(OffScreen*, s, Rect*, s)` (code+0x51150, from code+0x5827c) with source `0xdf40940` and destination `0xdeaa8c0`. Frame 0, r5 = 36, r10 = 17.
  - 9643: point (v 112, h 112), rect `[104, 104, 120, 120]`.
  - 9661, 9676, 9691 and 9704: point (v 128, h 96), rect `[120, 88, 136, 104]`. **That rect runs 8 pixels past the radar's 128-pixel bottom edge**, so this is the case the 127 × 127 clip covers.
  - No `OffScreen::Copy` follows these calls: `CopyTo` blits by itself.
- At those calls the AlignWorld's `+0x90` and `+0x96` both hold `0x0deac7c0`, `+0xa2` is 0 and `+0xa6` is 1 (as shorts; `destWords` keeps the raw words).
- **The radar reaches the window** through `DuplicateToWindow(0xdeaa8c0 → [25, 288, 153, 416])` from code+0x50ec, once per pass after the scene is drawn (9648, 9664, …).
- `Background::AddToScene` runs three times a pass, on `0xe0fb340`, `0xe122e80` and `0xe1234c0`. Each calls `DrawFrame` into the view offscreen `0xdeaa750` (from code+0x8fc8c) with points (v 44, h 38), (20, 50) and (20, 36). Their out-rects are `[44, 38, 58, 248]`, `[6, 50, 20, 80]` and `[13, -69, 27, 141]`.

## Level setup on the global Thing list (`setup-thing-slots.jsonl`, `thing-slots-after-setup.jsonl`)

From a replay with `examples/gridz_thing_slots_snapshot_regions.json` over ticks 4900–9695, which covers the whole level setup. `setup-thing-slots.jsonl` has the same rows as `thing-slots.jsonl` in hacker-blips-1: every `OrderedCollection::Add` (code+0x45e30) and `Remove` (code+0x46190) on the global Thing list, in instruction order, with `ChangeTime` rows between. Each row names the Thing's class from its vtable (the vtable word + 0x25375c0 is its address in `re/decomp/vtables.tsv`). Two vtables there have no name, so they take their destructor's class: 0x100b5798 is `Foreground` and 0x100b3698 is `ForegroundDirect`.

`thing-slots-after-setup.jsonl` is the list read at `CheckGuages` (code+0x3b2c0) at tick 9648, after setup. Its first row is the list header (`capacity_0c` 1024); each further row is a slot holding a Thing: `slot`, `thing`, `vtable`, `class`, type `+0x10` and priority `+0x12`. It reads slots 0–511 only, priorities 0 and 1. Slots start at `priority · (capacity >> 2)`, so the priority 2 and 3 Things (FastBoard and a Sprite_gdc in 512–513, a Sprite_gdc and a PieceSprite in 768–769) appear only in the Add rows. Replaying the Add and Remove rows up to tick 9648 gives exactly the snapshot's 87 Things in slots 0–511, at the same slots.

After setup, play-1 (2 players) holds 86 priority-0 Things and the priority-1 `PGCamera`: 26 Foreground, 17 PieceSprite, 13 Sprite_gdc, 8 PostSprite, 5 AnimGauge, 4 SensorSprite2, 4 ForegroundDirect, 3 TextBackground, 2 VerticalGuageDirect, 2 PlayerPieceSprite, and one each of PGCamera, EnergyBarDirect and RedBallDirect. Setup removes 41 Things (23 PieceSprite, 14 TextBackground, 2 PostSprite, 2 Sprite_gdc). Two more Things (a PieceSprite and a SensorSprite2 in slots 86–87) are added at 9665, after the snapshot.

## Object ids made during setup (`setup-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_setup_regions.json` that hooks `GDCObject::GetNextObjectID` (code+0x8df0), the `GDCObject` constructor (code+0x89e0) and `GDCObject::SetObjectID` (code+0x8d40), ending at tick 9649 with `--memsave 0xd800000:0xe400000`. Rows run from tick 4826 on, in instruction order:

- `ChangeTime` rows give the id counter global (`0x100aed48`, runtime `0xdb77788`) and its mask. The first row is the last frame before setup, at 4825.
- `GDCObjectCtor` rows give the new `object`, the `id` it took (the counter, stored at `+6`), and the base `GDCObject` vtable it has then. `lr` is the constructor that called it (such as `__ct__5ThingFv`, `__ct__10ControllerFv`, `__ct__9OffScreenFv` or `__ct__14Collection_gdcFv`), and `caller` is one frame further up, the class's own constructor. `finalVtable` and `finalClass` come from memory at the end of the replay; `finalIdMatches` is false when the object no longer carries its id there (freed or reused), and then the final class is not this object's.
- `GetNextObjectID` rows follow each constructor call: `high_r3` (entry r3), `prev_r4` (the previous counter, entry r4), `id` (the return, which becomes the new counter), `lr` (always the `GDCObject` constructor here) and `caller` (that constructor's caller).
- `SetObjectID` rows would give the object, its vtable, the new id and the caller, but setup never calls it.

The counter is 364 at 4825 and 1735 at 9621. Setup constructs 1382 objects with ids 364–1745 (ticks 4829–9631), one per call, in order. Every id comes from the constructor's `GetNextObjectID(0, counter)`: the high bits are 0 and no id is skipped as in use. 27 objects no longer hold their id at 9649.

By final class: 595 AnimWorld, 124 SharedCollection, 76 Controller, 74 MultiWorld, 65 TrailSprite, 65 TrailController, 64 Collection_gdc, 50 BulletSprite, 50 BulletController, 40 PieceSprite, 26 Foreground, 17 TextBackground, 15 Sprite_gdc, 10 PostSprite, 10 PGButtonController, 8 FollowController, 7 OffWorld, 6 GaugeController, 5 AnimGauge, and 4 or fewer of each other class.

## Object ids made and destroyed during play (`play-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_play_regions.json`: the same hooks and rows as `setup-object-ids.jsonl`, plus the `GDCObject` destructor (code+0x8ab0). `GDCObjectDtor` rows give the `object`, its `id` and `vtable` at entry, `deleteFlag` (r4; above 0 frees the memory), `lr` (the class's destructor) and `caller`. A constructor row gets `dtorTick` when the same object with the same id is destroyed later in the file, and a destructor row gets `ctorTick` and `ctorCaller` when its object was made in the file. `finalClass` is read at the end of the replay, so it is only this object's class when `finalIdMatches` is true.

Rows run from tick 9621 to the end (16458). 88 objects are made (ids 1735–1822), mostly for robots (`Background`, `Controller::MakeObject`, `SpinController`) and the AI's collections. One object is destroyed (an `OffWorld`).

## Draw order around pass 10463 (`draw-order.jsonl`)

From a replay with `examples/gridz_draw_order_regions.json` over ticks 10440–10520, in `enslaver-2`'s format (see its README). `Thing::BuildScene` runs at 10456, 10473, 10492 and 10512; the build at 10473 is pass 10463's. The z key `thing84` is the negated depth, so the post planted at 10461 (`0xe1260d0`) files at −9.0 and the 3D cursor's two Things, the `Sprite_gdc` `0xdf41520` and the cone `PieceSprite` `0xe0a4b40`, at −9.103.

**At 10473 the cone renders after the new post because of a slot pile-up.** The cursor sprite takes slot 2011, and the posts at −9.0 (`0xe11fda0`, `0xe11ff80` and the new `0xe1260d0`) take 2012, 2013 and 2014. The cone is added after them and takes 2015, so `RenderThing` draws cursor sprite, the three posts, then the cone. At 10456 the new post was still in slot 100 and the cone took 2014. At 10492 the cursor has moved: it files at slots 1999 and 2004, and both render before the posts.

## Object ids from launch (`frontend-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_frontend_regions.json`, from launch to tick 4830, in instruction order. Rows:

- `GDCObjectCtor`: the new `object` and its `id`; `lr` (the base constructor), `caller` (the class's constructor), and `caller2` and `caller3`, one and two frames further up (read from the stack's back chain at entry). `finalClass` is read at the end of the replay and is only this object's class when `finalIdMatches` is true; `dtorTick` is set when the object is destroyed in the file.
- `GDCObjectDtor`: `object`, `id`, its `vtable` at entry, `lr`, `caller`, and `ctorTick`/`ctorCaller` when it was made in the file.
- `GetNextObjectID`, `ChangeTime` (with the id counter), `DoClick`.
- `SetText`: every `TextBackground::SetText` (code+0x90830) that changes an object's text, with the `object`, the `text` and `lr`. The help line's changes come from `CheckHelpLine` (lr `code+0x3f20c` for a hovered button's string, `code+0x3f234` for the default).

**Level 1's first object gets id 364 here and 363 in menus-2 because of one help-line change.** Some help-line changes rebuild the line's offscreen: the `OffWorld` (an `AnimWorld`) is destroyed and a new one takes the next id. In both runs the rebuilds come exactly when the new text is longer than every text before it ("None" at 2104, "Make your choice and click on it." at 2130); shorter text makes no object. In play-1 the mouse crosses Custom Level on its way to New Game, so the help line shows "Click here to setup and play any level." at 2412 and the rebuild there takes id 292. In menus-2 the mouse reaches New Game from the other side and the longest text before the player screen is "Make your choice and click on it.", so it has no such rebuild. play-1 makes 363 objects before level 1 (ids 1–363).

## What it shows

- **A click acts in the first frame after `DoClick`, at the mouse's position then, not at the click point.** Each frame the cursor first follows the camera to (39, 11, 51), then moves to the ground under the mouse, with v = mouse v − 154 and h = mouse h. The plant at 10461 uses the cursor from that same frame, (48.10, 0, 41.90), and plants corner (8, 7). The click at (432, 293) reached `DoClick` at 10540, but by the next frame the mouse was at (365, 225), heading for the wrench. So the plant at 10558 used cursor (45.88, 0, 21.67) and corner (8, 4).
- **Arrow keys pan the camera without turning it.** Each press moves the camera 1.2 units per frame, for one or two frames: ← lowers x, ↑ lowers z, and → and ↓ raise them. The box offset stays (0, 0, −50), and the box moves with the camera. The camera went from (39, 11, 51) to (36.6, 11, 48.6) and back to (39, 11, 49.8).
- **No Thing left the camera's box.** On this board every Thing stayed between x 0–58 and z −15–51, well inside the ±100 box, so this capture can't show what happens outside the box. Seeing that needs a bigger board on a later level, or an Enslaver, neither of which this game reached.
- **Gridz's sound is on throughout.** Every frame reads `soundMode` = `01 02` (sound on, music mode 2), `effectVolume` = 4, `soundSystem` = `0x0dbaf6d0`, and SoundSystem bytes `+0x12`–`+0x15` = `01 01 01 01`.

The hook logs here come from a `replay` of the recording, which matches its screens and state. The replay ran with the fix that logs a hooked call once when an interrupt re-runs its first instruction.

- `addtoscene-gates.jsonl`: ticks 15950–16010, from a replay with `examples/gridz_addtoscene_gates_regions.json`, in instruction order. ChangeTime rows (`frame`), `FastBoard::AddToScene` (code+0x848d0, with the board's +0x32c), and for robots only (types 0x28–0x36): `CheckAddToScene` (code+0x1db0: `b26`, `b27`, `camera`, `cameraPos` +0x64), `RenderThing` (code+0x14c0: `b29`), `PieceSprite::AddToScene` (code+0x89e40: `pos64`, `f7c` +0x7c, `prior88`, `camera`, `cameraPos`, `board32c`), and the gates inside it, attributed to the preceding entry: `IsLocationVisible` (code+0x89e8c, its result in `r3`), `f2` (code+0x89e94, the Thing's +0xf2), `scale` (code+0x89ed4, f31), `point` (code+0x89f50, the two shorts at r1+0x40), and `image` (code+0x89f64, `r3`). Floats have `value` and `hex`. The board pointer is the global at 0x100b8abc (`r2+0x66ec`). The Thing's global-slot index is not logged.
- `x2fix.jsonl`: every call of the Toolbox `X2Fix` glue (code+0xa1fb0) on ticks 1140–1260, 11270–11370 and 15670–15760, from a replay with `examples/gridz_x2fix_regions.json`: `lr`, the input `f1` (hex double and `f1_value`), the result `r3` (hex and signed `result`), and `x65536`, the input times 65536. All 1,497 results equal floor(x·65536 + 0.5): **X2Fix rounds to nearest, and ties go up.** DrawBoardTilesBB's calls (lr code+0x5ca7c, +0x5ca8c, +0x5ca9c) convert x 37.8 to 2477261 (2477260.75), x 36.6 to 2398618 (a tie at 2398617.5) and z 48.6 to 3185050 (a tie at 3185049.5). No negative input was a tie, so ties toward +∞ and ties away from zero are not told apart. Negative inputs round to nearest too: −1.38174 gives −90554 (−90553.54), −0.2 gives −13107 (−13107.21). The window around tick 1151 has 20 calls, none from DrawBoardTilesBB, so the z −6.4 conversion isn't in it.
- `stringwidth.jsonl`: ticks 1151–9894 (text calls from 9500, the level's first passes), from a replay with `examples/gridz_stringwidth_glue_regions.json`, in the row format of menus-1's `stringwidth.jsonl` (see its README). Every StringWidth here is Geneva 9 bold through `TextBackground::SetText`: "" 0 (port 6 wide), "None" 25 (port 30), "This is a long string to make sure" 184 (port 210), "Num" 22, "0" 7. `moveToH` is the short at r29+0x10a (4, 14, 95, 103 here); on menus-1 it holds the positioning mode, so don't read it as a pen position.
