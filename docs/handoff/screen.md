# Screen thread handoff

The screen thread owns the renderer (`game/src/render.js` and the drawing in `game/src/main.js`) and the pixel sweep against the original's screenshots. Fifteen captures draw identically to the original, and four more are within 700 pixels. Nearly all of what remains comes from captures without a pass log, which the harness is recording.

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
node game/tools/sweep.mjs                # every capture, about 6 minutes
node game/tools/sweep.mjs selection-3 play-1   # named captures, space-separated
node game/tools/sweep.mjs --reuse ...    # keep the replays already built
node game/tools/sweep.mjs cap --ticks 11500,11502   # also save pictures of these shots
```

It builds each capture's replay with `compare-capture.mjs --save-replay`, starts `serve.py` and headless Chrome (agent-browser's), and runs `game/?replay=…&sweep=<capture>` three tabs at a time. The page draws every screenshot's moment and counts the pixels that differ at the 5 bits per channel the capture keeps, leaving out the Mac's pointer. Everything lands in `.sweep/`, which is untracked:

- `summary.md`: one run over every capture. It lists the captures at 0 px, then per capture the total, the shots that differ, the change since the last run, and the largest groups. A group is a set of clusters of differing pixels that overlap across shots, so a discrepancy that recurs over 40 frames reads as one line with its worst shot. "Shots not drawn" lists, without counting them, the shots taken before the game started, those whose pass log has no view copy, and those taken after the game stopped.
- `pictures/<capture>-<tick>.png`: each group's worst shot, as ours | the original's | the original dimmed with the differing pixels in red.
- `<capture>.json`: every shot's totals and clusters, for drill-down.

Coordinates are the game window's. The screenshot's y is 20 more, for the menu bar. Don't edit `game/` while a sweep runs, because the server serves the files live.

`game/src/capture-game.js` sets up a capture's game and applies its pokes. Both compare-capture and the browser's replay use it, and its header comment lists every poke it models: the level, player 2's energy, robot types, the gauge energy, the builder freeze, digits-2's token fields and texts, and the custom game. The replay header's `missing` lists any poke the module doesn't model. Without a camera log, a pass's capture tick is `now − 91486`, the offset from state.jsonl's lowmem Ticks.

## Sweep totals

From the full sweep after this batch, in differing pixels over all of a capture's shots. screen-mode6-1 was measured before the ring fix, so it should now be a little lower.

| Capture | Pixels | What's left |
|---|---|---|
| bullet-seeds-1, camera-1, energy-gauge-1, enslaver-1, eye-spin-1, gauges-2, hacker-1, hacker-blips-1, level18-1, level21-1, new-game-1, play-1, selection-3, smarter-enemies-1, striker-blade-1 | 0 | |
| addtoscene-1 | 1 | one Console pixel at (524, 20), 12897 |
| scanner-1 | 2 | one row segment, 12814 |
| enslaver-2 | 56 | the far grid line breaking into dashes at 14700 and 15000; waiting on the harness |
| selection-1 | 353 | 11500–11502, two robots a few pixels off around the freeze's thaw; not investigated |
| screen-mode6-2 | 688 | YellowRingRight's last row (660) and 28 px near (685, 30); see open items |
| robot-options-1 | 1,488 | one shot, 22800 (frames.jsonl only, no pass log) |
| selection-2 | 4,236 | six shots (11744 and others) where the next pass's Console landed before its view copy; the log has no Console rows |
| custom-level-1 | 56,526 | no pass log: placement by `DRAW_AT` |
| token-lost-1 | 167,209 | no pass log; the loss pass at 24527 runs past 24600 |
| screen-mode5-1 | 295,310 | no pass log |
| screen-mode6-1 | 352,983 | no pass log; the 1024×768 stand-in for mode 6 |
| digits-2 | 593,530 | the shots outside its every-tick windows have no pass log. Every poked text (level label, count, "N + M", summary) matches. |

Not swept: command-menu-1, dialog-1, digits-1, gauges-1, menus-1, menus-2 and win-1 log no game passes, so compare-capture can't replay them.

## Open items

- **Captures without a pass log** (requested from the harness). custom-level-1, token-lost-1, screen-mode5-1, screen-mode6-1 and most of digits-2 place each shot by `DRAW_AT`, so whole passes differ. I checked token-lost-1's tile owners and loss against tokens.jsonl, and the engine matches. Re-sweep when the logs land. Don't fit renderer rules to these captures before then.
- **screen-mode6-2: YellowRingRight's last row** (window y 143, x 811–832, 660 px). The copy writes every row (decompile thread), so either source row 166 of YellowRingRight.PICR is index 0 or something later covers it. Next step: read that row's indices from the PICT. If it isn't 0, tell the decompile thread, which offered to look for the overdraw. Also 28 px near (685, 30), not looked at.
- **enslaver-2's grid line** (waiting on the harness's fresh recording with Board cell, tile collection and draw-order logs). Ruled out so far: sprites, tile owners, the reset texture, the 8×8 buffer wrap and the cull.
- **striker-blade-1** is at 0. The window-mapped draw log was for its post-and-debris order, which needs nothing more unless a new capture shows it.
- **selection-1 11500–11502** (353 px) and **robot-options-1 22800** (1,488 px): small, not investigated.
- **The token ring's colour** is done: it reads the engine's `t.modeOwner`, and the step deadline is `t.controller.nextStep`.

## Pending requests to other threads

- Harness: pass logs (DuplicateToWindow plus the Console pieces' CopyTo, as in selection-3) for custom-level-1 and token-lost-1 first, then screen-mode5-1, screen-mode6-1, digits-2 outside its windows, and Console rows for selection-2. Fresh recordings where the machine is gone. It will message this thread when a log lands.
- Harness: the fresh enslaver-style recording with Board cell, tile collection and draw-order logs, for enslaver-2's grid line.
- Decompile: only if YellowRingRight's row 166 isn't transparent (see above).
- Nothing is pending with the engine thread.

## The old screen thread is fully accounted for

[T-01a28171-44a3-71e4-9e06-7c5e986ed509](https://ampcode.com/threads/T-01a28171-44a3-71e4-9e06-7c5e986ed509) pushed everything through cc6c166. It stopped with two uncommitted render.js changes, the post drawn at its Thing's position and the ground read through the 8×8 tile buffer, and both are on main as 6384b653. Its other experiments were reverted on purpose and are not on main: lifting the sprite cull to 1024, shifting the eye spin by ±15°, and keeping a lost player's eyes. Each made the sweep worse. Its untracked `.amp/*.html` pages were scratch files. Nothing else is outstanding, so it can be archived.

## How the screenshot is composed

The capture's `passes.jsonl` says which pass each window rect shows: the view and radar (`DuplicateToWindow`) and each Console piece (`CopyTo` to the screen). `compare-capture.mjs` turns it into the replay's `shots`, with a row count when a copy was still running at the screenshot. The sweep puts each rect back as its own pass drew it. For a copy in progress it fits the split, up to twice the estimated rows plus a partial row, since the copy runs left to right along each row (selection-3's last 30 differing shots were all such rows). Without a pass log, a screenshot shows the last pass begun before `DRAW_AT` (0.75) of the way to the next.

## Key files

- `game/src/render.js`: `drawGround` (DrawBoardTilesPPC_BoardBuffer_NoRotation @ 0x1005cb30), `drawSprites` (filing and draw order), the HUD, gauges and ball.
- `game/src/main.js`: `showCaptureTicks` composes a capture's screenshot; `sweepCapture` and `diffClusters` count and cluster differences; `BALL_RECT`, `DRAW_AT`.
- `game/tools/sweep.mjs`, `game/tools/compare-capture.mjs` (`--save-replay`, `--source`), `game/src/capture-game.js` (a capture's setup and pokes).
- `harness/captures/<capture>/{passes,draw-order,camera}.jsonl` and each README.
- `docs/decompile/gridz-reference.md`, "Rendering…" onward: projection, filing (`OrderedCollection::Add`, pile-ups), clipping, ground.
