# Capture: level 1, a token captured and then lost, and the original crashing after Done

A live recording at 640×480 from launch (code base `0x3e2cdc40`), with no pokes. Player 1 encloses the token on tile (6, 4), two tiles above the home tile (6, 6), and captures it. An AI robot later breaks the walls round it and the token is lost. The AI then takes player 1's home tile, the level is lost, and clicking Done on the summary **makes Gridz quit with "an error of type 2"** (an address error).

The level is not won. The AI (player 2) owned 33 of the 64 tiles by tick 17800, while player 1 owned 3. The win needs 43 (66%), and the AI's home sits deep inside its area, so player 1 had no way left to win.

## Timeline

| Tick | Input | Game |
|---|---|---|
| 0–4840 | ⌘O, New Game, OK, as in play-1. | Level 1: tokens on tiles (3, 4), (6, 4) and (3, 6). The first object of the level, the `PGSavedGame` made at 4818, gets id 364. |
| 10801–11372 | Four clicks with the post tool on post corners (6, 5), (7, 5), (6, 4) and (7, 4), the corners round tiles (6, 4) and (6, 5). | Posts planted. |
| 11524, 11618 | Wrench, then the home tile. | `PlayerMakeRobot` (builder, 0x28, 20 energy) at 11665. |
| 11900, 12151 | | The builder activates the posts; `ChangeOwner(1)` captures (6, 5), then (6, 4). |
| 12171 | | **`PlayerPieceSprite::AddToken`**: the token on (6, 4) is player 1's. The console reads "0 + 1". |
| 12272–21818 | Clicks to plant more posts on the right edge (several missed); keys ↑ to pan the camera. | The AI expands to 33 tiles and stops with no energy. |
| 21951 | | **`PlayerPieceSprite::RemoveToken`**: an AI robot has broken the walls round (6, 4), the tile is unowned again, and the console reads "0". |
| 23012 | The saw, then near the home tile. | `PlayerMakeRobot` (type 0x2d, 40 energy) at 23053. |
| 24566 | | Player 1's home tile is unowned: `PlayerPieceSprite::PlayerHasLost`. |
| 24587 | | `ShowGameSummery`: "Your domain has been destroyed.", with Done and Try Again. |
| 25474 | Done at (215, 395). | Teardown: 111 objects destroyed to 25550. Then Gridz quits with error type 2; the Finder shows the alert by 26979. |

**The crash doesn't come from the harness.** `play` of the same `inputs.json` with no hooks at all (run `token1-nohooks`, not committed) also ends on the type 2 alert by tick 26000. That run's instruction counts differ, and its random seed drifts by one from tick 15000, so its game differs in detail but takes the same path.

## Files

- `object-ids.jsonl`: every `GDCObject` made and destroyed from launch to 25560, plus `SetText` changes, `DoClick` and `ChangeTime`, in play-1's `frontend-object-ids.jsonl` format (see its README), from a replay with `examples/gridz_object_id_frontend_regions.json`. 1883 objects are made, and 484 are destroyed. An object's id is the counter at entry, `prev_r4`; the row's `id` field is the counter after the call. Ids 1–363 (363 objects) come before level 1, 364–1738 (1375) are level setup to tick 10176, 1739–1866 (128) come during play, 1867–1881 (15) build the loss summary at ticks 24590–24631, and 1882–1883 come at Done (tick 25516).
- `polls.jsonl`: from launch to tick 17905, in instruction order, every `ChangeTime` (`now`) and `DoClick` hit, and every `KeyboardSnapShot` (code+0x14490) and `CopyKeys` (code+0x147b0) hit in ticks 17800–17900, with r3, r4 and lr, from a replay of this recording.
- `tokens.jsonl`: `AddToken`, `RemoveToken` (with the player piece), `ChangeOwner` (player and tiles captured) and `Board::PlantPost` (post and the new post Thing) returns, from the same replay as `clicks.jsonl`.
- `clicks.jsonl`, `hooks.jsonl` (Random and the token hooks above), `camera.jsonl` (one row per ChangeTime, camera null): play-1's formats, from a replay with `examples/gridz_click_regions.json` to tick 25560.
- `frames/TICK.png`: every 900th tick, every 30th tick around the capture (11850–12300), the loss of the token (21750–22050) and the end (24450–25560), and the crash alert (26910–26970). PNG8, lossless.
- `state.jsonl`, `inputs.json`, `inputs_applied.jsonl`, `keys.jsonl`, `run.json`, `qemu_args.json`: the recording, which ran to 26981.

On ci.sh's skip list for now: `compare-capture` matches all 645 frames' robots, camera, posts and draws, but the 3D cursor's z differs at game frame 344 (33.10 in the original, 31.90 in the engine).
