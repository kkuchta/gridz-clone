# Capture: two poked hackers win level 1, then level 2

**This capture changes the game with two pokes**, so the clone has to apply them too. Both rewrite the robot type in r4 at the entry of `PowerGridGame::PlayerMakeRobot` (code+0x32e20), at the player's first and second purchase:

| Poke | Effect |
|---|---|
| `--poke code+0x32e20#1:r4=00000032` | The first purchase becomes a level-1 hacker (0x32). |
| `--poke code+0x32e20#2:r4=00000036` | The second purchase becomes a level-5 hacker (0x36). |

Both purchases were made with the wrench, so each costs a builder's 20 energy (r5) instead of a hacker's price. `run.json` keeps the pokes under `pokes`, and `hooks.jsonl` logs each write with its tick and instruction count (10854 and 12181). `replay` repeats them, and a replay of this recording matches every screen, state, Random result, and poke.

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), Camera_Thing (code+0x1720), `MakeRobot` (code+0x30040), `PlayerMakeRobot`, and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88`; and `--regions examples/gridz_camera_regions.json`. It runs 16,768 ticks on the ordinary level 1, without a level poke.

| Input tick | Action | What Gridz did |
|---|---|---|
| 5, 2439, 4809 | ⌘O, New Game, OK. | |
| 10655, 10828 | Wrench (160, 172), then the home square (320, 345). | `PlayerMakeRobot` at 10854 makes a level-1 hacker. |
| 11985, 12158 | Wrench, then the home square. | `PlayerMakeRobot` at 12181 makes a level-5 hacker. |
| 12423 | Select tool (96, 172). | |
| 12652–12993 | Holds the button on the home square at (320, 325) and drags to (170, 215), toward the computer player's corner. | `DoClick` at 12665. |
| | | The computer player's home is destroyed between ticks 12600 and 12900; your two hackers are your only robots. By 13200 the level-summary screen is up: "This grid has been cleared. All enemy domains have been destroyed." |
| 13778 | Clicks "next level" at (420, 388). | `DoClick` at 13783. Level 2 loads (the Toolbots picture at 14400), with two computer players. |
| 15377, 15558 | Wrench, then the home square. | A builder (0x28), unpoked, at 15590. |

## Where level 2's bullet seeds come from

A replay up to tick 14000 hooked operator new (code+0x9c350), operator delete (code+0x9c3e0), and the NewPtr, DisposePtr, NewHandle and DisposeHandle glue (code+0xa1428, +0xa1440, +0xa1f38, +0xa1668). It also read 0x40 bytes on either side of each of level 2's 50 seed addresses (controller + 0x72) at three points: the last level-1 ChangeTime before the summary appears (tick 13093; the summary draws at 13109), entry to `PrivateClearGame` (code+0x2ff50, tick 13812), and level 2's `TestBullets` call (code+0x2c47c, tick 13939). The level-2 pool's addresses match the earlier dump (pool 0xdbb0d80), so no bullet moved.

- **Every level-2 seed is a word left over from level 1.** The 50 words at entry to `PrivateClearGame` equal level 2's seeds exactly. Only 3 change after the last gameplay frame (indices 29 and 40: 0xff4a → 0xff1a; index 39: 0x197a5 → 0x19b49), because the summary screen still runs.
- **28 seeds sit inside level-1 objects that `PrivateClearGame` deletes** at ticks 13812–13813: 17 in 284-byte blocks from code+0x92cd8 (freed from code+0x92c04), 5 in 554-byte blocks from code+0x90c58, 3 in 118-byte blocks from code+0x5edc8, and one each in 230-, 334- and 304-byte blocks (code+0x7aed8, +0x89198, +0x6f908). The seed's offset within each block is fixed per kind (0x72 in most 284-byte blocks, 0x1c2 in the 554-byte ones).
- **The other 22 sit in 64 KB `NewPtr` chunks from code+0x9ddd0** (operator new's backing store): indices 0–15 in a chunk allocated at tick 12961, and 20, 21, 22, 38, 43 and 49 in one from tick 8725. No `new` block logged after tick 5223 covered them, so their last owner came from earlier or from inside the allocator.

## What draws the Console's coil

The five yellow rings left of the red ball are five `AnimGauge`s that `PowerGridGame::MakeGuages` (code+0x32120) makes, not part of `Console.PICR`. Each pass, `AnimGauge::AddToScene` (code+0xcf40) does this:

1. It copies `BaseGuage.PICR` frame `this+0x15a` (0–4, one per gauge) into the gauge's 76×16 `BaseGaugeSize.PICR` offscreen, with mode 0 (code+0xcf74).
2. It steps `this+0x15c` one frame toward `trunc(ratio × frames)`. The ratio is the float at `this+0x156`, and `Guage.PICR` has 7 frames.
3. It copies `Guage.PICR` frame `this+0x15c` over that offscreen, with mode 0x24 (transparent; code+0xd030, through `ScalePixMapTransparent` at 76×16 → 76×16).
4. It copies the offscreen to the window through `OffScreen::CopyTo(GrafPtr, s, Rect*, s)` (code+0xd040 → code+0x6f7ec → `OffScreen::Copy(GrafPtr, GDHandle, …)` at code+0x50d2c).

The window rects are (top, left, bottom, right) (25, 454, 41, 530), (49, 443, 65, 519), (75, 436, 91, 512), (101, 437, 117, 513) and (128, 446, 144, 522). A sixth AnimGauge with `RedBallBase1.PICR`/`RedBall.PICR` draws the red ball at (39, 524, 139, 624).

- **The ratio is always 0.5 in this run.** `PowerGridGame::CheckGuages` (code+0x3b2c0, called from `PrivateUpdate`) sets it each pass through `GaugeDirect::SetGuageRatio` (code+0x6f240). It derives the ratio from `RelativeRobotCount` for five robot types, chosen by the game mode at `this+0x2f8`. The gauges start at 1.0 when the level is built.
- **The coil animates over the first three passes, then holds.** The gauge frame starts at 0 and steps once per pass toward trunc(0.5 × 7) = 3. Level 1 draws frames 1, 2 and 3 at ticks 9644, 9663 and 9677, and level 2 at 14572, 14589 and 14606. In the screenshots, the coil region (x 426–540, y 0–134) has 1,873 blue pixels after frame 1, 277 after frame 2, and 520 from frame 3 on. So `Console.PICR`'s blue tubes stay visible only until the gauges cover them.
- Tick 12900 falls in a stretch with no ChangeTime (ticks 12880–12910 only load art), so nothing draws there. `gauges.jsonl` covers every pass in the run instead.

## Files

- `text.jsonl`: from a replay with `examples/gridz_stringwidth_regions.json`, one row per centred `TextBackground::SetText(PUc)` at the instruction after its `StringWidth` call (code+0x90a68): `text`, `width` (StringWidth's result), `portRect` (the TextBackground's offscreen, `local_30`..`local_2a`), `font`, `size`, `style`, and `moveToH`, the pen's h, `(right - left) / 2 - width / 2 + 1`. The offscreen's width comes from the character count, size × (characters + 1) × 2 / 3, not from the string. The summary's red line is set twice, first in Geneva 9 bold, then again in 12 bold after `SetTextTraits`.
- `clicks.jsonl`: the click path in `play-1`'s format, from a replay with `examples/gridz_click_regions.json` and the same hooks: one `ChangeTime` record per pass (`gameMouse`, `gameClickFlags`, `gameLastClick`, `gameTool`, `gameDragFlag`, `cursorPos`, and the rest), plus every `DoClick`, `CursorMoveBy`, `PlayerMakeRobot`, `PlantPost`, `Board::PlantPost`, `Controller::CheckState`, `StartDrag`, `EndDrag`, `GuideRobot`, and `HandleISpEvent` hit, in instruction-count order. The replay applies the recording's pokes, if any, and matched its Random results and screens.
- `events.jsonl`: every `DoClick`, `PlayerMakeRobot` (type after the poke, and cost), and `MakeRobot` (type and player).
- `camera.jsonl`, `hooks.jsonl`, `state.jsonl`: from the replay. The rest is from the recording. Each ChangeTime record carries its instruction count (`icount`), so every `Random()` result in `hooks.jsonl` can be placed in its frame exactly.
- `allocs.jsonl`: every hooked allocation call from the level-1 pool dump (tick 5223) to the level-2 one (tick 13943): `hook`, `tick`, `frame` (ChangeTime count), `icount`, the caller (`lr`), and `size` and `result`, or `addr` for frees.
- `seed-snapshots.jsonl`: the four snapshots, `a-last-level1-frame`, `a2-last-ChangeTime-before-PrivateClearGame` (tick 13798, under the summary), `b-PrivateClearGame` and `c-level2-TestBullets`, each with per index `seedAddr`, `from` (seedAddr − 0x40), 0x84 `bytes`, and `seed`.
- `console-draws.jsonl`: every blit in ticks 9600–9700 and 12895–12905, from a replay with `examples/gridz_console_draw_regions.json`, in instruction order. It covers `CopyBits`, `DrawPicture`, the four `OffScreen::Copy` statics, every `OffScreen::CopyTo` overload, `HalfScene::RenderImage`/`RenderBackground`, and the scalers. Each row has `callers` (five return addresses up the stack), the rects, the transfer mode, and, for `CopyTo`, `thisName`/`arg4Name`, the PICR each OffScreen was loaded from. `console-draws-names.json` maps every OffScreen this run loaded to its PICR.
- `gauges.jsonl`: every `AnimGauge::AddToScene` (`ratio`, `baseFrame`, `guageFrame` at entry, before the step, `guageFrameCount`, `rect`) and every `SetGuageRatio` (`gauge`, `ratio`, `caller`) in the run, from a replay with `examples/gridz_anim_gauge_regions.json`.
- `frames/`: 10500 (level 1), 10860 (level-1 hacker), 11400, 12210 (level-5 hacker), 12600 and 12780 (the enemy home exploding), 12900, 13200 (level summary), 14400 (loading), 14700 and 15000 (level 2 begins), 16740.
- `gauge-lost.jsonl`: ticks 12800–13300, from a replay with `examples/gridz_gauge_lost_regions.json`, in instruction order: `ChangeTime` (`now`), `VerticalGuageDirect::AddToScene` (code+0x6e140: r3, 4 bytes from +0x15a, 4 bytes from +0x1c), `UIPGController::ClearBar` (code+0x78590: r3, 4 bytes from +0x8a), `PlayerPieceSprite::PlayerHasLost` (code+0x8c9e0: r3, 4 bytes from +0x134 and from +0x190) and `PowerGridGame::CheckGameOver` (code+0x35760: the game's +0xa5c byte). The computer player's gauge is 0xdf411b0; its word at +0x15c reads 0x10 (16) from 12842. `PlayerHasLost(0xdf40ab0)` runs at 12885 and `ClearBar(0xdf40c50)` (whose +0x8a is that gauge) at 12893, after that pass's gauge draw at 12881. No gauge draws again until 13106, so frame 12900 still shows "16". From 13106 the gauge's +0x15a..+0x15d read `ffffffff` (−1) and its +0x1c long goes from 1 to 0, and the frames from 13106 on, including the summary at 13200, show no number. `CheckGameOver` reads +0xa5c = 0 through 12885 and 1 from 13110.

## Object ids made and destroyed during play (`play-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_play_regions.json`: the same hooks and rows as `setup-object-ids.jsonl`, plus the `GDCObject` destructor (code+0x8ab0). `GDCObjectDtor` rows give the `object`, its `id` and `vtable` at entry, `deleteFlag` (r4; above 0 frees the memory), `lr` (the class's destructor) and `caller`. A constructor row gets `dtorTick` when the same object with the same id is destroyed later in the file, and a destructor row gets `ctorTick` and `ctorCaller` when its object was made in the file. `finalClass` is read at the end of the replay, so it is only this object's class when `finalIdMatches` is true.

Rows run from tick 4800 to the end (16767), so they cover level 1's setup, play, the level end and level 2's setup (about ticks 13500–14500). 2265 objects are made (ids 364–2628) and 851 destroyed, 785 of them made in the file. Most destructions come at the level change: `Background`, `SharedCollection`, `SpinController`, `Thing`, `OffWorld` and `BulletController` objects.
