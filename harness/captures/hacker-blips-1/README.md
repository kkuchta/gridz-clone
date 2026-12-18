# Capture: a Hacker Blip on the radar, level 21

A live recording of a new game with **Hacker Blips** ticked on the player setup screen (click at (343,128), tick 4786: `PostSprite::SetPostBlipState(1)`). A computer player's hacker damages one of player 1's posts, and the radar shows a blip there. Every tick from 11300 to 11520 is saved, from the pass before the damage until the blip is gone. After OK the player does nothing.

**This capture changes the game with two pokes,** kept in `run.json` under `pokes` (enslaver-2's recipe):

| Poke | Effect |
|---|---|
| `--poke code+0x48800:r3+0x15c=0014` | The new game starts on level 21 (tick 4938). |
| `--poke code+0x613c0:r4+0x14e=00001000` | At the first `AIPGController4::PrivateChange` (tick 10558), player 2's energy becomes 4096. It buys level-5 hackers (0x36), each with an Enslaver (0x31), from tick 10572. |

The game object is 0xdbaea40 and the code base 0x3e2cdc40.

## Files

- `frames/TICK.png`: every tick from 11300 to 11520, PNG8 (lossless for these frames). The radar is the red square at about (285–420, 20–150); the blip is at about (392–408, 127–143), next to player 1's square.
- `passes.jsonl`: for each frame, the game pass whose window blit is the last one before the screenshot.
- `blips.jsonl`: in instruction order, from 11300 to 11520: `ChangeTime`; every `PostSprite::ApplyDamage` (code+0x8bef0, `damage`); `PostSprite::ComputeMapLocation` (code+0x8c000); `PowerGridGame::MakeHackerBlip` (code+0x2fac0; r4 and r5 are the map location); its `Maker::Make` (code+0x7860); and every call on the blip Thing 0xdbb37c0: `Background::SetField` (code+0x8fd90), `SetTransferMode` (code+0x8fe70), `Thing::SetAlwaysUpdates` (code+0x20a0) and `Background::SetFrame` (code+0x8ff80). Rows on the blip carry `blip`: `type` (+0x10), `f12` (+0x12), `f20` (+0x20), `pos` (+0x64, three floats) and `raw` (0x140 bytes).
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording.

## Object ids made and destroyed during play (`play-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_play_regions.json`: the same hooks and rows as `setup-object-ids.jsonl`, plus the `GDCObject` destructor (code+0x8ab0). `GDCObjectDtor` rows give the `object`, its `id` and `vtable` at entry, `deleteFlag` (r4; above 0 frees the memory), `lr` (the class's destructor) and `caller`. A constructor row gets `dtorTick` when the same object with the same id is destroyed later in the file, and a destructor row gets `ctorTick` and `ctorCaller` when its object was made in the file. `finalClass` is read at the end of the replay, so it is only this object's class when `finalIdMatches` is true.

Rows run from tick 10548 to the end (12215). 396 objects are made (ids 2050–2445), 358 of them by 11000: the AI's first thinks (`ComputePostRatios`, `ComputeEnergyRatios`, `ComputeTilePercentRatios` collections) and the robots bought at the start. 75 objects are destroyed, 39 of them made in this stretch.

## What it shows

- **Only damage to player 1's posts makes a blip.** `PostSprite::ApplyDamage` runs on other players' posts from tick 10634. The first hit on a player-1 post is at 11323: post 0xe11b0d0 at (42, 0, 42) takes −12 from code+0x8bd98. `ApplyDamage` then calls `ComputeMapLocation`, which gives (0x70, 0x70), and `MakeHackerBlip(game, 0x70, 0x70)`.
- **The blip is a `Background` on the radar, not a sprite on the board.** `Maker::Make` makes Thing 0xdbb37c0 (type 2, +0x20 = 0x11f) at (112, 112). Its z reads 49407.0. `MakeHackerBlip` sets transfer mode 0x24, always-updates, and field 3. Neither `Sprite_gdc::AddToScene`/`Project` nor `Background::AddToScene`/`Project` runs for it in this window.
- **Its animation runs frames 1, 2, 3, 2, 1, 0.** `SetFrame` is called from code+0x5ed0c at 11338 (1), 11356 (2), 11372 (3), 11386 (2), 11400 (1), 11472 (0) and 11485 (0). The screen follows. Counting white pixels in the 16×16 box at (392,127): 0 until 11336, 4 from 11337, 18 from 11370, 4 from 11470, and 0 from 11496.

## Builder obstacle scans (`find-clear.jsonl`)

From a replay with `examples/gridz_find_clear_regions.json` over a short window, in instruction order. Rows cover `ChangeTime`, `Random` returns, and `RobotWorkerController::FindClearDirection` (code+0x67d70) at entry and return. Entry rows give the controller `r3`, its Thing (`+0xc`), the Thing's `+0x64` position, the sector weights `+0xd2` (12 shorts), repel `+0xea` and attract `+0x11a` (12 floats each), and the Thing's first 0x180 bytes as `thingBytes`. Return rows give `r3` and the controller fields again. The file also has `AddObstacle` (code+0x670f0; `dist_f1`, `angle_f2` and `weight_r4` are the arguments, with `lr`), `Board::PlantPost`, `ActivatePost`, `DamagePost` and `RepairPost` (arguments and returns), and `Worker_Post` (code+0x30ac0; `r3`, `r4` and both Things' `+0x64`).

Ticks 11120–11180. The hovering builder is controller `0xe17b920` (Thing `0xe17a7e0`), at (33.76, 5, 0.97) at 11171. All four of its `FindClearDirection` calls (11127, 11143, 11156, 11171) return 0. At 11171 the two `Random` calls from code+0x13198 come from inside controller `0xe17be80`'s call (Thing `0xe17dd50` at (44.86, 0, 29.64)), which returns 1. Draws from code+0x65d14 and code+0x65cd0 follow the failed calls of `0xe16ff20` and `0xe17b3c0`, and of `0xe17b920` itself.

## The global Thing list's slots (`thing-slots.jsonl`)

From a replay with `examples/gridz_thing_list_regions.json` over ticks 10550–11131. One row per `OrderedCollection::Add` (code+0x45e30) and `OrderedCollection::Remove` (code+0x46190) on the global Thing list (the collection at `0x100b7660`; other collections are skipped), with `ChangeTime` rows between. Add rows give the Thing (r4), the `slot` Add returned, and the caller. Remove rows give the `slot` (r4) and the Thing stored there. Both give the Thing's type `+0x10` and priority `+0x12`, read at the call, and its first 0x100 bytes as `thingBytes`. At Add, a new Thing's type is still the constructor's 0x11 (or 0x16, 0x1, 0); the real type is set later.

- Builder 5's Thing `0xe17a7e0` (controller `0xe17b920`) is added at 10697 into slot 297.
- Player 5's builder Thing `0xe17dd50` (controller `0xe17be80`) is first added at 10906 into slot 312 and removed at 11060 (type then 0x27). At 11126 it is added again, **into slot 296**, so it updates before Builder 5 from 11127 on.
- Slot 296 was freed at 10965, when `0xdd2c4d0` (type 1, priority 1) was removed; that Thing went back in at 10966, into slot 294. Free slots are reused: 287 (freed 10929) at 10964, 294 at 10966, 287 at 11026, 295 at 11060, then 296, 300 and 301 at 11126–11127.

## Level setup on the global Thing list (`setup-thing-slots.jsonl`, `thing-slots-after-setup.jsonl`)

From a replay with `examples/gridz_thing_slots_snapshot_regions.json` over ticks 4900–10595, which covers the whole level setup. `setup-thing-slots.jsonl` has the same rows as `thing-slots.jsonl` in hacker-blips-1: every `OrderedCollection::Add` (code+0x45e30) and `Remove` (code+0x46190) on the global Thing list, in instruction order, with `ChangeTime` rows between. Each row names the Thing's class from its vtable (the vtable word + 0x25375c0 is its address in `re/decomp/vtables.tsv`). Two vtables there have no name, so they take their destructor's class: 0x100b5798 is `Foreground` and 0x100b3698 is `ForegroundDirect`.

`thing-slots-after-setup.jsonl` is the list read at `CheckGuages` (code+0x3b2c0) at tick 10569, after setup. Its first row is the list header (`capacity_0c` 1024); each further row is a slot holding a Thing: `slot`, `thing`, `vtable`, `class`, type `+0x10` and priority `+0x12`. It reads slots 0–511 only, priorities 0 and 1. Slots start at `priority · (capacity >> 2)`, so the priority 2 and 3 Things (FastBoard and a Sprite_gdc in 512–513, a Sprite_gdc and a PieceSprite in 768–769) appear only in the Add rows. Replaying the Add and Remove rows up to tick 10569 gives exactly the snapshot's 164 Things in slots 0–511, at the same slots.

After setup, hacker-blips-1 (10 players) holds 163 priority-0 Things and the priority-1 `PGCamera`: 40 PostSprite, 30 PieceSprite, 26 Foreground, 20 SensorSprite2, 13 Sprite_gdc, 10 VerticalGuageDirect, 10 PlayerPieceSprite, 5 AnimGauge, 4 ForegroundDirect, 3 TextBackground, and one each of PGCamera, EnergyBarDirect and RedBallDirect. Compared with play-1, each player adds 4 PostSprite, 2 SensorSprite2, 1 VerticalGuageDirect and 1 PlayerPieceSprite; PieceSprite goes from 17 to 30, which is not a per-player multiple. The Foreground, Sprite_gdc, AnimGauge, ForegroundDirect, TextBackground, EnergyBarDirect and RedBallDirect counts match play-1. Setup removes 50 Things, including a first PGCamera.

## Object ids made during setup (`setup-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_setup_regions.json` that hooks `GDCObject::GetNextObjectID` (code+0x8df0), the `GDCObject` constructor (code+0x89e0) and `GDCObject::SetObjectID` (code+0x8d40), ending at tick 10570 with `--memsave 0xd800000:0xe400000`. Rows run from tick 4894 on, in instruction order:

- `ChangeTime` rows give the id counter global (`0x100aed48`, runtime `0xdb77788`) and its mask. The first row is the last frame before setup, at 4893.
- `GDCObjectCtor` rows give the new `object`, the `id` it took (the counter, stored at `+6`), and the base `GDCObject` vtable it has then. `lr` is the constructor that called it (such as `__ct__5ThingFv`, `__ct__10ControllerFv`, `__ct__9OffScreenFv` or `__ct__14Collection_gdcFv`), and `caller` is one frame further up, the class's own constructor. `finalVtable` and `finalClass` come from memory at the end of the replay; `finalIdMatches` is false when the object no longer carries its id there (freed or reused), and then the final class is not this object's.
- `GetNextObjectID` rows follow each constructor call: `high_r3` (entry r3), `prev_r4` (the previous counter, entry r4), `id` (the return, which becomes the new counter), `lr` (always the `GDCObject` constructor here) and `caller` (that constructor's caller).
- `SetObjectID` rows would give the object, its vtable, the new id and the caller, but setup never calls it.

The counter is 365 at 4893 and 2050 at 10548. Setup constructs 1752 objects with ids 365–2116 (ticks 4926–10558), one per call, in order. Every id comes from the constructor's `GetNextObjectID(0, counter)`: the high bits are 0 and no id is skipped as in use. 35 objects no longer hold their id at 10570.

By final class: 692 AnimWorld, 150 SharedCollection, 132 Controller, 127 Collection_gdc, 80 MultiWorld, 65 TrailSprite, 65 TrailController, 53 PieceSprite, 50 PostSprite, 50 BulletSprite, 50 BulletController, 26 Foreground, 24 FollowController, 20 SensorSprite2, 17 TextBackground, 15 Sprite_gdc, 11 TowerController, 10 VerticalGuageDirect, 10 PlayerPieceSprite, 10 PGButtonController, 9 AIPGController4, 7 OffWorld, and 6 or fewer of each other class.
