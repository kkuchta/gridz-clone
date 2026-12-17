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
