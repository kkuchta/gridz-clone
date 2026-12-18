# Engine thread handoff

This is the state of the engine, front end and compare-capture tool as of 2026-12-18, for the thread that takes them over. The engine matches the original tick for tick on every capture CI replays; the open work is the gauges-2 AI divergence, a few front-end screens and text placement.

The current engine thread is [T-01a28b1a-ee64-7128-8642-44e2c914cfe5](https://ampcode.com/threads/T-01a28b1a-ee64-7128-8642-44e2c914cfe5). Its predecessor, [T-01a2811e-de17-7436-80b1-442628f0c626](https://ampcode.com/threads/T-01a2811e-de17-7436-80b1-442628f0c626), is paused and too long to read in full; read this page first.

## Ground rules

- This thread owns `game/` (engine, front end, tools, tests) and `docs/handoff/engine.md`. It reads but doesn't write `re/`, `docs/decompile/`, `harness/` and `original/`.
- Push to `origin/main` at will, keeping `./ci.sh` green. Subscribe to CI for each pushed commit.
- Never ask the owner what looks different. Prove every change against the original's captures.
- Net Play is out of scope.

| Thread | Owns | ID |
|---|---|---|
| Coordinator (Space) | Assigns work | T-01a280d0-b25d-77ba-9e87-1b4aa4139b76 |
| Screen and render | `game/src/render.js` drawing rules | T-01a28b1b-0d78-7673-89be-9ab9fcc18c53 |
| Decompile | `docs/decompile/`, `re/` | T-01a28b1c-6990-7091-bf8e-066a4dd373e3 |
| Harness | `harness/`, new captures | T-01a28b1b-1beb-7396-a475-597f590433a0 |

## Current state

- **Captures that match:** every capture CI replays (see `ci.sh`), including play-1, hacker-blips-1, token-lost-1 and digits-2. Skipped captures log only drawing, menus or ids, except gauges-2 (open item 1).
- **Object ids** follow the original across the front end, setup, play and summaries, including a second New Game in one session (`game.js` `populate`, `artMade`; `front-ids.js`).
- **Token transfer mode** is engine state, `t.modeOwner`: TokenController sets it to the tile owner; a capture, a freeing or the step deadline resets it to 0 (red).
- **Robot options screen** has labels, selection boxes, hover help on live controls, 4th-pass clicks and re-extracted movies.
- **Debug UI** shows only with `?debug`, `?replay` or `?sweep`.
- **About dialog** is in progress: a picture cut from dialog-1 (`game/tools/extract-about-dialog.py`) at the original's centred content position (167, 75), not yet committed.

## Open list

1. **gauges-2 divergence.** AI player 9's territory need drops by 50 in ChangeRectangle, and the next recompute ties it with the builder need at 999. The original gives the tie to territory. `harness/captures/gauges-2/check-needs.jsonl` holds the original's needs.
2. **Name and gauge text placement.** The player name is 2 px left and one gauge line 4 px off, because the original measures bold text narrower. Waiting on the harness's StringWidth log.
3. **Front-end screens without id counts:** other Help sets, the About and custom-keys dialogs, a Saved Game list with entries, resuming a saved game, the title after Quit.
4. **Assumptions without a capture:** a custom level after an earlier game gets no +1 id; the loss summary costs 15 ids from one sample.

## Pending with other threads

- **Harness:** the StringWidth replay (item 2); the front-end recording the decompile thread asked for (item 3). The older request for gauges-2 needs back to tick 10480 is answered by `check-needs.jsonl`.
- **Screen:** the ActiveToken ring should draw in `t.modeOwner`'s colour (done in `0a7ccd0e`); token step deadline field names (see the batch below).
- **Decompile:** none outstanding from this side.

## Key files

| File | Role |
|---|---|
| `game/src/engine/game.js` | Setup, id counts, TokenController, game over, summaries |
| `game/src/engine/ai.js` | AIPG4 needs, CheckNeeds, ChangeRectangle |
| `game/src/engine/robot-options.js` | Robot choice screen logic |
| `game/src/render.js` | Drawing (owned by the screen thread's rules) |
| `game/src/main.js` | The page: start, menus, dialogs, `?debug` |
| `game/src/menubar.js` | Menu bar and About dialog |
| `game/src/controls-dialog.js` | Custom keys dialog |
| `game/tools/compare-capture.mjs` | Replays a capture through the engine and compares it with the original's logs |
| `game/tools/extract-*.py` | Cut art from captures (run with a Python that has Pillow) |
| `game/test/` | Unit tests and replays (`replays/NAME.json` with `NAME.frames.jsonl`) |

## Verification

```sh
./ci.sh                                                      # lint, typecheck, tests, replays, captures
node game/tools/compare-capture.mjs harness/captures/play-1  # one capture
node --test game/test
```

Scratch tools live in `.amp/in/orb-backup/` and are not in the repo. Serve the page with `game/tools/serve.py` and open `game/index.html`.
