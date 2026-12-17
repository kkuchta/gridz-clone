# Capture: bullet scatter seeds, from the pool at level start to every shot

Offline, nothing sets a bullet controller's scatter seed (+0x72), so it starts as whatever the heap held. This capture reads it for every bullet in the pool right after `PopulateLevel1`'s `TestBullets("Bullet Control", 0x32)`, and logs every `GetRandomFromSeed` draw in a game where a Striker4 and a Builder4 fire.

**This capture changes the game with pokes,** so the clone has to apply them too. It plays `hacker-1`'s inputs, but pokes the two purchases into a Striker4 and a Builder4:

| Poke | Effect |
|---|---|
| `--poke code+0x32e20#1:r4=00000030` | The first purchase (tick 10838) becomes a Striker4. |
| `--poke code+0x32e20#2:r4=0000002b` | The second purchase (tick 12168) becomes a Builder4. |

Other options: `--every 30 --code-base 0x3e2cdc40`; frame hooks on ChangeTime (code+0x5d7d0), the instruction after the `TestBullets` call (code+0x2c484, the first one with r2 restored), `GetRandomFromSeed` (code+0x131f0), `MakeRobot` (code+0x30040), `PlayerMakeRobot` (code+0x32e20), and `DoClick` (code+0x29c30); `--ret-hook Random=code+0xa2c88 --ret-hook GetRandomFromSeed=code+0x131f0`; and `--regions examples/gridz_bullet_seed_regions.json`.

## Findings

- **The pool is the global `DAT_100b8ae0` at r2+0x6710.** At level start it holds 50 bullets. `FireBullet` takes the last item and removes it from the collection, so shots use indices 49, 48, 47, … and a bullet goes back to the end of the pool when it's done.
- **A bullet keeps its seed across shots.** Index 49's seed starts at 0xb7b80dd8 and carries on through every shot that reuses that bullet.
- **Every shot draws twice:** `GetRandomFromSeed(31, &ctl+0x72)` from code+0x6a3a4, then again from code+0x6a3e4, on the same pointer in the same frame.
- **A seed of 0 stays 0** and every draw returns 0 (index 47 here).
- **Each level rebuilds the pool.** In `hacker-1`, level 2's dump (tick 13943) has a new collection, 50 new Things, and different leftover values.
- **The pool depends on what ran earlier in the session, not on the level number.** A new game started on any level from 1 to 31 (`--poke code+0x48800:r3+0x15c=NN`, `new_game.json`, dumps labelled `new-game-level-N`) gets the same collection, the same 50 Things, and the same 48 values as level 1. hacker-1's level 2, reached by winning level 1, has a new collection and different values. So the first level of a session always gets the values below, and later levels get whatever the earlier levels left on the heap.
- **A cold boot moves the heap and changes 23 of the 50 level-1 values.** In a session cold-booted from the disk image (`cold-boot-2` in `pools.jsonl`), the TOC is at 0xdbaac40, the pool at 0xdbe0910, and the Things about 0x30000 higher than in the snapshot runs. Indices 0–13, 15–18, 20, 22, 23, 25–27 and 44–46 hold the same values as the snapshot runs; the rest differ, and several of those look like halves of heap pointers that moved with the heap (0xc4f80dbe against 0xc6c80dbb at index 14). So the values depend on the boot as well as the session, and the clone can only match them by copying a dump.
- **The snapshot runs agree on 48 of the 50 level-1 values.** Index 16 (0xff92–0xffb7) and index 41 (0xffb7–0xffcb) vary between runs; everything else is identical in all 35 first-level dumps (this run, `enslaver-2`, `hacker-1`, `level21-1`, and the 31 new games). The values look like leftover data (0x49494848, 0x8f8f8f8f, small words such as 8) rather than seeds anyone chose.

## How the original draws the Builder4's pulse rings

A third replay (`replay fire4 --ticks 12220 --regions examples/gridz_pulse_ring_regions.json --window 10920:10930,12185:12215`) hooked the sprite draw path on the window ticks only (`--window-hook`), and logged every hit to `draws.jsonl`.

- **Bullets and rings don't go through `AnimWorld::DrawFrame`.** Neither DrawFrame overload (code+0x57ad0, code+0x58040) nor `SpriteScene::RenderImage` draws them. `Sprite_gdc::AddToScene` calls slot 0x48 at code+0x850e8, which is `MultiWorld::CopyFrame` (code+0x59550), with f1 = the camera scale, r4 = the destination offscreen, r5 = 0x24 (the transfer mode), r6/r7 = Thing +0xf6 and +0x132, and the Point (v, h) and the Rect* (Thing + 0x10c) on the stack at r1+0x38.
- **The cannonball (control) takes the AnimWorld path:** `MultiWorld::CopyFrame` → `AnimWorld::CopyFrame` → `OffScreen::CopyTo` (code+0x51940) → `OffScreen::Copy` mode 0x24 → the scaler at code+0x4e7d0, through the table at code+0x51f68. At tick 10923 it scales the 24×24 cell (source rect 48,0–72,24 of a sheet with scale 3.0) to 11×11 at (v 71, h 199).
- **The rings take the trimmed path:** `MultiWorld::CopyFrame` → `OffScreen::CopyTo` (code+0x51940, from code+0x598d0) → `OffScreen::Copy(UChar*, …)` (code+0x54990) → one of four scalers called from code+0x54dd0 (code+0x4e000, +0x4e260, +0x4e530 or +0x4e7d0). Their source rows are packed: row bytes equal the width (51, 67, 31), and other sprites use rows padded to 32.
- **The scaled block starts at the top-left corner of the rect CopyFrame computes,** with no offset inside it. When the block is shorter than the rect, the view's bottom edge (v 324) cuts it off. For a clipped draw, the scaler also gets fewer source rows (67×22 for 34×11 at 12201).

| Tick | Thing | Scale | Point (v, h) | Rect (t, l, b, r) | Source → destination | Block at (v, h) |
|---|---|---|---|---|---|---|
| 12185 | 0xdd8b730 | 2.4528 | 259, 438 | 245, 427, 282, 447 | 51×91 → 20×37 | 245, 427 |
| 12185 | 0xdd8b550 | 2.6690 | 236, 402 | 223, 390, 256, 415 | 67×90 → 25×33 | 223, 390 |
| 12194 | 0xdd8b370 | 2.5339 | 251, 403 | 237, 390, 272, 416 | 67×90 → 26×35 | 237, 390 |
| 12194 | 0xdd8b550 | 2.1658 | 291, 456 | 275, 445, 317, 468 | 51×91 → 23×42 | 275, 445 |
| 12194 | 0xdd8b730 | 1.9981 | 318, 508 | 300, 500, 346, 515 | 31×48 → 15×24 (clipped) | 300, 500 |
| 12201 | 0xdd8b370 | 1.9195 | 331, 467 | 313, 450, 359, 484 | 67×22 → 34×11 (clipped) | 313, 450 |

The other ring draws at 12201 and 12209 fall outside the view, so no scaler runs for them.

## How the scanner ball sizes the robot inside

`RedBallDirect::DrawInsideRobot` (code+0xd690) draws the current tool's frame into the ball's 100×100 offscreen (row bytes 112). It reaches `OffScreen::CopyTo(OffScreen*, s, Rect*, Rect*)` at code+0xda44, then `OffScreen::Copy(UChar*, …)` and a scaler. `scanner-inside.jsonl` logs every hit in instruction order. Each row has the ball's state (`frame16c`, `mode16a`, `flag16e`, `insideScale170`, `world15e`, read at entry and again at the call), the rects as passed (`dstRect_local50`, `srcRect_local48`), the transfer mode (0x24), and the scaler's srcW/srcH/dstW/dstH with `dstPoint`, its (v, h) in the ball offscreen. No float goes into the call: `this+0x170` only sizes the destination rect.

- **The rule, checked against every unclipped draw (66 of 66):** `sw = trunc(srcW × scale)` and `sh = trunc(srcH × scale)`, each multiply in single precision (`fmuls`). Then `left = 50 − sw/2`, `top = 50 − sh/2`, `right = left + sw`, `bottom = top + sh`, where 50 is the centre of the inset rect (18, 18, 82, 82) and `/2` truncates. Single precision matters: 90 × 0.7f rounds to 63.0, not 62.99999.
- **A frame wider or taller than the inset is clipped.** The source rect passed is already trimmed, and the destination can end one pixel past the inset (to 83). These rows have the exact rects; 32 draws take that branch.
- **The scaled block always lands at the destination rect's top-left** (`dstPoint` = (top, left)).
- **Here the Builder4 is drawn at 0.9, not 0.7.** From tick 12174 to 12209 the ball shows the builder world (0xe0a6610, frames 18–23) with `this+0x170` = 0.9, left over from the post tool. scanner-1 shows the same world at 0.7 after clicking the wrench. Every frame is 72–74 wide, so every draw is clipped to about 64×64. From 12217 the ball holds the post (24×38 → 21×34 at (33, 40)).

The replay ran with `--window 12175:12220` on these hooks and `--regions examples/gridz_scanner_inside_regions.json`.

## Files

- `scanner-inside.jsonl`: every `DrawInsideRobot` draw and the copy chain under it (see above).

- `bullet-seeds.jsonl`: this run's `PoolDump` (tick, collection, `count`, and per bullet `index`, `thing`, `controller`, `seed` and `seedHex`) and every `GetRandomFromSeed` call: `frame` (ChangeTime count), `tick`, `range` (r3), `seedPtr` (r4), `seedBefore`, `seedAfter` (the word at r4 when the call returns), `result`, and the caller.
- `pools.jsonl`: every pool dump from this run, from hooked replays of `enslaver-2`, `hacker-1` (levels 1 and 2), and `level21-1`, and from 31 new games started on levels 1–31, labelled by `run` and `boot` (the new games also carry `level` and `poke`).
- `bullets.jsonl`: every `BulletController::PrivateChange` call (code+0x6a170), one row per bullet per pass, from a second replay with the same inputs and pokes: `frame` (ChangeTime count), `tick`, `icount`, `controller` (r3), `thing` (r4), the caller, `type` (Thing +0x10), `pos` (Thing +0x64), `inScene` (8 bytes at Thing +0x24), `timer` (the 16-bit word at controller +0x76), and raw bytes `thingF0` (Thing +0xf0..+0x120) and `ctl30` (controller +0x30..+0x7a).
- `draws.jsonl`: every draw-path hook hit in ticks 10920–10930 and 12185–12215, in instruction order, each tied to the `thing` being drawn where `Sprite_gdc::AddToScene` drew it (code+0x850e8 and the instruction after it). It covers `MultiWorld::CopyFrame`, `AnimWorld::CopyFrame` (with the AnimWorld's sheet scale +0xa0, offset +0xa4/+0xa6, frame count +0x5c, cell stride +0x66, cell rect +0x6a and byte +0x82), both CopyFrames' `CopyTo` calls (with the Rect at r6), `OffScreen::CopyTo` (code+0x51940), `OffScreen::Copy` (code+0x51b10: mode, source and destination rects, row offset), `OffScreen::Copy(UChar*, …)` (code+0x54990: the Rect at r8), the mode-0x24 table call (code+0x51f68, with its target), the scalers (srcW, srcH, srcRowBytes, src, dstW, dstH, dstRowBytes, dst, and `dstPoint` for the 656-byte game view based at 0xdeb3c50), and `Sprite_gdc::Project` (code+0x85160) with Thing +0xf0..+0x120 before and after. Window hooks also carry all 32 GPRs (`gprs`).
- `camera.jsonl`: from that replay, as in `camera-1`: one record per ChangeTime with the camera and the Things it wakes.
- `clicks.jsonl`: from that replay, as in the other click logs: ChangeTime, DoClick, CursorMoveBy, StartDrag, EndDrag, Board::PlantPost, PlayerMakeRobot, and CheckState.
- `frames/`: 10860 (the Striker4), 11010, 12180 (the Builder4), 14130, and every tick in 10885–10960, 11005–11060 and 12165–12230, where the first bullets fly. That replay used `--regions examples/gridz_bullet_render_regions.json`, frame hooks on the click hooks plus `Camera_Thing` (code+0x1720) and code+0x6a170, and `--window 10885:10960,11005:11060,12165:12230`.
- `hooks.jsonl` (Random results, pokes, and GetRandomFromSeed returns), `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.

- `addtoscene-gates.jsonl`: ticks 12160–12200, from a replay with `examples/gridz_addtoscene_gates_regions.json`, in instruction order. ChangeTime rows (`frame`), `FastBoard::AddToScene` (code+0x848d0, with the board's +0x32c), and for robots only (types 0x28–0x36): `CheckAddToScene` (code+0x1db0: `b26`, `b27`, `camera`, `cameraPos` +0x64), `RenderThing` (code+0x14c0: `b29`), `PieceSprite::AddToScene` (code+0x89e40: `pos64`, `f7c` +0x7c, `prior88`, `camera`, `cameraPos`, `board32c`), and the gates inside it, attributed to the preceding entry: `IsLocationVisible` (code+0x89e8c, its result in `r3`), `f2` (code+0x89e94, the Thing's +0xf2), `scale` (code+0x89ed4, f31), `point` (code+0x89f50, the two shorts at r1+0x40), and `image` (code+0x89f64, `r3`). Floats have `value` and `hex`. The board pointer is the global at 0x100b8abc (`r2+0x66ec`). The Thing's global-slot index is not logged.
