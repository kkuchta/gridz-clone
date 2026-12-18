# Capture: two level-1 strikers' thrown blades on level 21

A windowed replay of `level21-1`'s recording (no new input, no pokes), with a screenshot every tick from 18160 to 18360. On level 21 the camera never moves and covers the whole board, so both blades are on screen.

| Tick | Event |
|---|---|
| 18194 | `Striker_Robot(0xe16ab70, 0xe16a6a0)`: player 4's striker hits the hacker. `MakeBlade(game, 0xe16ab70)` makes blade Thing 0xe16b060 (type 0x11) at (0.8314, 0.5, 22.9134). |
| 18234 | The blade's only draw from that throw (pass 746): `MultiWorld::CopyFrame` frame r6 = 60, scale 9.3622, dst (56, 61, 71, 92), scaler 98×49 → 31×15. |
| 18251 | `Striker_Robot(0xe16b5c0, 0xe169830)`: a second striker hits. `MakeBlade` reuses Thing 0xe16b060 at (44.9998, 0.5, 31.62). |
| 18295 | Its draw (pass 747): r6 = 379, scale 6.46, dst (82, 373, 104, 418), scaler 98×49 → 45×22. |

The blade is not drawn in later passes of the window. `strike.jsonl` has the `Striker_Robot` and `MakeBlade` hits with their instruction counts.

## Files

- `frames/`: every tick, 18160–18360.
- `draws.jsonl`: the sprite draw path in bullet-seeds-1's `draws.jsonl` format, from a replay with `examples/gridz_blade_regions.json`: `Sprite_gdc::AddToScene` (thing, type, pos, scale, world), `MultiWorld`/`AnimWorld::CopyFrame` (frame in r6, mode r5, point, sheet scale), their `CopyTo` calls with the destination rect, `OffScreen::Copy`, and the scalers (srcW, srcH, dstW, dstH, `dstPoint`), plus `Sprite_gdc::Project`. Each blade row has `thing` 0xe16b060.
- `passes.jsonl`: which pass each screenshot shows, as in the other captures.
- `camera.jsonl`: `level21-1`'s camera log for ticks 18100–18400.
- `state.jsonl`, and `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json` from `level21-1`. The replay's screens at the shared ticks match `level21-1`'s.

## Draw order at passes 18242 and 18301 (`draw-order.jsonl`)

From a replay to tick 18410 with `examples/gridz_draw_order_regions.json` merged with `examples/gridz_blade_regions.json`, with every-tick hooks over 18238–18400. In instruction order, it has selection-3's rows: `ChangeTime`, `Thing::BuildScene`, `OrderedCollection::Add` (entry: thing, +0x84 key `thing84`, `thingType`; return: the slot in `result`), `ProjectedZSort` returns and `RenderThing`, which also carries `order` (its index within that BuildScene). It adds three kinds of draw row, each tagged `renderThing`, the Thing whose `RenderThing` it falls under:
- `PieceSprite::AddToScene` and `Sprite_gdc::AddToScene`.
- The `CopyTo` calls from `MultiWorld`/`AnimWorld::CopyFrame`, with `dstRect` in the view offscreen.
- The scalers, with `dstPoint`.

Every draw into the view offscreen (OffScreen 0xdeaa750, pixels at 0xdeb3c50, 656 bytes per row) also has `windowRect` = (top, left, bottom, right) in window coordinates. The view offscreen reaches the window through `DuplicateToWindow` at (154, 0), so the window rect is the offscreen rect moved down 154 rows. Each `pos` comes from this capture's `camera.jsonl` for the same pass. The window ends at the pass 18343 `ChangeTime`; the two BuildScenes are at 18292 and 18336.

**At window h 397–401, v 226–232, the last thing drawn in pass 18301 is debris** 0xdd2b9e0 (type 1, at (45.92, 1.95, 28.95)), at window (227, 392, 237, 400), RenderThing order 136.
- It files with key −22.05, which is farther than the post at (48, 0, 30) (0xe13a1e0, key −21.0). But it filed 166th, after most slots near its key were taken, so it landed in slot 1980, past the post's slot 1966 (filed 74th). So it draws after the post. This is the pile-up rule in gridz-reference.md.
- Earlier draws on that spot in the same pass: the post at (48, 0, 24) (slot 1943, order 99), the home tower (type 0x37, slot 1960, order 116) and debris 0xdd2c3e0 (key −18.86, slot 1976, order 132).
- In pass 18242, the last draw there is the striker 0xe16b5c0 (type 0x2d, key −20.88, slot 1972, order 128).
- **The post at (48, 0, 30) itself draws at window (224, 413, 254, 423), not over h 397–401.** In pass 18242 the only later draw that overlaps it is the blade 0xe16b060 (slot 1970, order 126).
