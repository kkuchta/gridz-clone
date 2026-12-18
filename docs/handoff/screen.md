# Screen thread handoff

The screen thread owns the renderer (`game/src/render.js` and the drawing in `game/src/main.js`) and the pixel sweep against the original's screenshots. Every capture the sweep can replay draws within a few dozen pixels of the original, and most draw identically. What remains is mostly waiting on other threads or on replays the sweep can't build yet.

The current thread is [T-01a28b1b-0d78-7673-89be-9ab9fcc18c53](https://ampcode.com/threads/T-01a28b1b-0d78-7673-89be-9ab9fcc18c53). The one before it, [T-01a28171-44a3-71e4-9e06-7c5e986ed509](https://ampcode.com/threads/T-01a28171-44a3-71e4-9e06-7c5e986ed509), is paused and very long; read this page instead.

## Ground rules

- Push to `origin/main` at will after fetching and rebasing, keeping `./ci.sh` green. After each push, subscribe to CI for that commit.
- Prove every change against the captures with the sweep. Take rules from the decompile (`docs/decompile/`, `re/decomp/raw/all.c`), not from fitting screenshots. Never ask Kevin what looks different.
- Game state, such as a token's step deadline, belongs in the engine. The engine, the decompile docs and the harness belong to other threads: send them requests with `send_thread_message`.

| Thread | ID |
|---|---|
| Coordinator (Space) | T-01a280d0-b25d-77ba-9e87-1b4aa4139b76 |
| Engine (`game/src/engine`) | T-01a28b1a-ee64-7128-8642-44e2c914cfe5 |
| Decompile (`docs/decompile`, `re/`) | T-01a28b1c-6990-7091-bf8e-066a4dd373e3 |
| Harness (emulator captures) | T-01a28b1b-1beb-7396-a475-597f590433a0 |

## Running the sweep

```sh
npm ci                                   # once
node game/tools/sweep.mjs                # every capture, about 10 minutes
node game/tools/sweep.mjs selection-3    # one or more captures
node game/tools/sweep.mjs --reuse ...    # keep the replays already built
```

It builds each capture's replay with `compare-capture.mjs --save-replay`, starts `serve.py` and headless Chrome (agent-browser's), and runs `game/?replay=…&sweep=<capture>` three tabs at a time. The page draws every screenshot's moment and counts the pixels that differ at the 5 bits per channel the capture keeps, leaving out the Mac's pointer. Everything lands in `.sweep/` (untracked):

- `summary.md`: per capture, the total, the shots that differ, the change since the last run, and the largest groups. A group is clusters of differing pixels that overlap across shots, so a discrepancy that recurs over 40 frames is one line, with its worst shot.
- `pictures/<capture>-<tick>.png`: each group's worst shot as ours | the original's | the original dimmed with the differing pixels in red.
- `<capture>.json`: every shot's totals and clusters, for drill-down.

Coordinates are the game window's: the screenshot's y is 20 more, for the menu bar. Don't edit `game/` while a sweep runs, because the server serves the files live.

A capture is not swept when compare-capture fails on it, or when its replay can't reproduce the run: `--save-replay` lists in `header.missing` a custom game, pokes other than the level, player 2's energy and the robot types, and frames without capture ticks.

## Sweep totals

From the full sweep at the time of writing (`node game/tools/sweep.mjs`), in differing pixels over all of a capture's shots:

| Capture | Pixels | Note |
|---|---|---|
| bullet-seeds-1, camera-1, energy-gauge-1, enslaver-1, eye-spin-1, hacker-1, level18-1, level21-1, play-1, selection-3, striker-blade-1 | 0 | |
| addtoscene-1 | 1 | one Console pixel at (524, 20), 12897 |
| scanner-1 | 2 | one row segment, 12814 |
| enslaver-2 | 56 | 14700 and 15000; see open items |
| hacker-blips-1 | 37,668 | all in 11300, the log's first shot (see open items); the other 220 shots match |
| screen-mode5-1 | 301,610 | no pass log: shots placed by `DRAW_AT` |
| screen-mode6-1 | 352,983 | no pass log; the 1024×768 stand-in for mode 6 |
| screen-mode6-2 | 9,912,631 | its pass log is stale after 16800; see open items |
| token-lost-1 | 1,292,763 | new; not investigated |

Not swept, with the sweep's reason:

- custom-level-1: the replay lacks the custom game (board size, players, tokens).
- selection-1, selection-2: the replay lacks the gauge energy poke (`r3+0x30a`) and the builder freeze.
- digits-2: the replay lacks its text and value pokes. digits-1's old hand-built replay (from hacker-1) was the wrong run and is gone.
- new-game-1, smarter-enemies-1, robot-options-1: the replay's frames have no capture ticks (no `camera.jsonl`), so no shot can be placed. Their earlier "0 px" compared nothing.
- gauges-2: the engine diverges at game frame 35.
- command-menu-1, dialog-1, digits-1, gauges-1, menus-2, win-1: compare-capture can't replay them (front end only, or no camera log).

## Open items

- **enslaver-2, 56 px at 14700 and 15000** (waiting on the harness). In the original, the far grid line at window y 187 (view row 53, the z = 12 tile boundary), x 276–313 (tiles x 4–6), breaks into dashes from 14700 on. It is solid at 13800, and a robot blew up there around 14400. Ours stays solid. Ruled out: sprites (our filed list at pass 14355 matches the original's 251 Things type for type, and the eyes and tower of a lost player are class 0x9f with its owner, so `RemovePiece` removes them in both); tile owners (ours don't change there); `RemovePlayer`'s reset texture (item 0 is TILE 1000, the one we draw); the 8×8 buffer wrap and the 36-unit cull (previous thread). Open lead: the original changes those tiles' texture. `Board::SetTexture(short)` @ 0x10082a90 can give a tile a multi-frame texture that `UpdateBoardBuffer` animates, but no caller has turned up. The old machine is gone, so the harness is recording a fresh game with tile-cell and draw logs instead (see pending requests). Also 13 px at (323–328, 249–252) at 15000, not looked at.
- **screen-mode6-2's pass log is stale after tick 16800** (asked of the harness thread). Every row from 16830 to 20070 names pass 16786, though the replay runs passes in between, because the blit hooks only covered 12000–12120 and 16540–16800. That is most of its 9.9M px. Once the log is fixed, rerun the sweep; screen-mode5-1 and 6-1 pass logs need fresh recordings on rebuilt machines, so ask for them only if 6-2 then checks out.
- **hacker-blips-1 11300:** the first logged shot has no view blit (it landed before the log window), so the view is composed from the wrong pass. A log edge, not a render difference.
- **token-lost-1** (new, 1.29M px): by 24570 the original's home tile has lost its red carpet while ours still draws it, and late shots differ over the whole Console. Not investigated; check the engine's tile owners against the capture before touching the renderer.
- **Replays the sweep can't build yet** (list above): carrying the custom game and the gauge, freeze and text pokes into `--save-replay`'s header and `showCaptureTicks`, and capture ticks for captures without `camera.jsonl`.
- **The token ring's colour** is done: it reads the engine's `t.modeOwner`. The engine also keeps the step deadline as `t.controller.nextStep` and lists both in `game.snapshot().tokens`.

## Pending requests to other threads

- Harness: screen-mode6-2's rows after 16800 name a stale pass (16786). The harness will drop `pass`/`blits` from the rows its hooks didn't cover, then record a fresh 960×720 capture with blits hooked for the whole game (its queue item 7). The old machine snapshots are gone, so the capture can't be re-logged.
- Harness: enslaver-2 can't be replayed for the same reason, so the harness will record a fresh game with the Board cell log (+4, +8, +0xc, +0xf–+0x13), the tile collection's item pointers and a draw log with window rects armed throughout. It will point at any broken grid line after an explosion.
- Not requested yet: screen-mode5-1 and screen-mode6-1 pass logs, which need fresh recordings on rebuilt machines. Ask once screen-mode6-2 checks out with a full log.

Nothing is pending with the engine or decompile threads.

## How the screenshot is composed

The capture's `passes.jsonl` says which pass each window rect shows: the view and radar (`DuplicateToWindow`) and each Console piece (`CopyTo` to the screen). `compare-capture.mjs` turns it into the replay's `shots`, with a row count when a copy was still running at the screenshot. The sweep puts each rect back as its own pass drew it. For a copy in progress it fits the split, up to twice the estimated rows plus a partial row, since the copy runs left to right along each row (selection-3's last 30 differing shots were all such rows). Without a pass log, a screenshot shows the last pass begun before `DRAW_AT` (0.75) of the way to the next.

## Key files

- `game/src/render.js`: `drawGround` (DrawBoardTilesPPC_BoardBuffer_NoRotation @ 0x1005cb30), `drawSprites` (filing and draw order), the HUD, gauges and ball.
- `game/src/main.js`: `showCaptureTicks` composes a capture's screenshot; `sweepCapture` and `diffClusters` count and cluster differences; `BALL_RECT`, `DRAW_AT`.
- `game/tools/sweep.mjs`, `game/tools/compare-capture.mjs` (`--save-replay`, `--source`).
- `harness/captures/<capture>/{passes,draw-order,camera}.jsonl` and each README.
- `docs/decompile/gridz-reference.md`, "Rendering…" onward: projection, filing (`OrderedCollection::Add`, pile-ups), clipping, ground.
