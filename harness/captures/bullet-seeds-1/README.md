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
- **The snapshot runs agree on 48 of the 50 level-1 values.** Index 16 (0xff92–0xffb7) and index 41 (0xffb7–0xffcb) vary between runs; everything else is identical in all 35 first-level dumps (this run, `enslaver-2`, `hacker-1`, `level21-1`, and the 31 new games). The values look like leftover data (0x49494848, 0x8f8f8f8f, small words such as 8) rather than seeds anyone chose.

## Files

- `bullet-seeds.jsonl`: this run's `PoolDump` (tick, collection, `count`, and per bullet `index`, `thing`, `controller`, `seed` and `seedHex`) and every `GetRandomFromSeed` call: `frame` (ChangeTime count), `tick`, `range` (r3), `seedPtr` (r4), `seedBefore`, `seedAfter` (the word at r4 when the call returns), `result`, and the caller.
- `pools.jsonl`: every pool dump from this run, from hooked replays of `enslaver-2`, `hacker-1` (levels 1 and 2), and `level21-1`, and from 31 new games started on levels 1–31, labelled by `run` and `boot` (the new games also carry `level` and `poke`).
- `frames/`: 10860 (the Striker4), 11010, 12180 (the Builder4), 14130.
- `hooks.jsonl` (Random results, pokes, and GetRandomFromSeed returns), `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: as in the other captures.
