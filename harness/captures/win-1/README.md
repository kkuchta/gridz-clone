# Capture: two won levels, Done after a win, and a second New Game

A live recording at 640×480 from launch (code base `0x3e2cdc40`), every 30th tick to 29119. Player 1 wins level 1, takes Next Level, wins level 2 against two computer players, and clicks **Done on the won summary, which returns to Gridz's main menu without a crash.** From there it starts a second New Game and plays into its level 1. Ticks count from ⌘O.

**This capture changes the game with a poke**, so the clone has to apply it too. At each entry to `PowerGridGame::MakeTokens` (code+0x3b930, hits 1–3), `--poke 'code+0x3b930#N:r3+0x30a>0x14>0x0>0x14e=00001000'` sets player 1's energy (the word at +0x14e of the first player piece) to 0x1000 (4096), so the player can buy many robots. `hooks.jsonl` logs the three writes at ticks 9515, 14940 and 24050, one per level built.

## Timeline

| Input tick | Action | What Gridz did |
|---|---|---|
| 0, 2439, 4808 | ⌘O, New Game (345, 180), OK (555, 432). | Level 1 setup. The first level object, a `SavedGameFile`, gets id 364 at 4817, as in play-1. Energy poke at 9515. |
| 10816 | The fifth palette button (226, 172). | |
| 10980–11867 | Five clicks on the home tile (320, 345). | `PlayerMakeRobot` makes a level-1 hacker (0x32) at 11104, 11234, 11448, 11659 and 11874. |
| 12133, 12259 | Select tool (96, 172); drag from the home tile (320, 325) to (170, 215). | The hackers go for the computer player's home. |
| | | By 13250 the computer player owns no tiles. `ShowGameSummery` at 13272: "This grid has been cleared. All enemy domains have been destroyed." |
| 14222 | Next Level (420, 388). | Level 2 loads with two computer players. The first object of level 2 gets id 1907 at 14247. Energy poke at 14940. |
| 15780–17009 | The fifth palette button, then eight clicks on the home tile. | Eight level-1 hackers (0x32), 15880 to 17009. |
| 17206, 17291 | Select tool; drag from the home tile to (220, 215). | Both computer players are out by the summary; at 18250 one of them still owned a tile. |
| | | `ShowGameSummery` at 18601, the same won text, with Done and Next Level. |
| 20413 | **Done** (213, 398). | Teardown, then the main menu is built (ids 2811–2926, ticks 20436–20809). No crash; the menu is up in frame 021000. |
| 21081, 23458 | New Game, OK. | A new level 1. Its first object, a `SavedGameFile`, gets id 2998 at 23468. Energy poke at 24050. Play runs to 29119 with no further input. |

Done after a *lost* level crashes instead (see `token-lost-1`). ⌘Q on a lost level's summary also returns to the main menu without a crash.

## The second level 1 makes about half the objects

From `object-ids.jsonl`, the object counter at each level's first gameplay `ChangeTime` is:

| Level | First object (id, tick) | Counter at the first pass (tick) | Ids in setup |
|---|---|---|---|
| Level 1, first game | 364, 4817 | 1735 (9621) | 1371 |
| Level 2 | 1907, 14247 | 2624 (14966) | 717 |
| Level 1, second game | 2998, 23468 | 3674 (24089) | 676 |

Most of the difference is art that stays loaded: at the end of the run, 601 `AnimWorld`s and 78 `MultiWorld`s made before the second New Game are still alive. The second New Game also makes a `FastBoard` (id 2951) at 21155, on the robot-choice screen, before OK.

## Files

- `object-ids.jsonl`: every `GDCObject` made and destroyed from launch to 29119, plus `SetText` changes, `DoClick` and `ChangeTime` (with the id counter), in play-1's `frontend-object-ids.jsonl` format, from a replay with `examples/gridz_object_id_frontend_regions.json`. 3769 objects are made and 2257 destroyed. Ctor rows carry `id` (the counter at entry), the final class from a memory dump at the end, and `dtorTick`.
- `hooks.jsonl`: `Random` (with `entry_caller`), `AddToken`, `RemoveToken` and `ChangeOwner` returns, and the three pokes.
- `frames/TICK.png`: every 30th tick. PNG8, lossless. Notable: 013290 (level 1 won), 014400 (loading level 2), 015720 (level 2, two computer players), 018630 (level 2 won), 021000 (the main menu after Done), 029100 (the second game's level 1).
- `inputs.json`, `inputs_applied.jsonl`, `keys.jsonl`, `state.jsonl`, `run.json` (with the poke under `pokes`), `qemu_args.json`: the recording. The id replay matched all 971 screens and all 824 Random results.
