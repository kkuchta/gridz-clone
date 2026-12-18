# Engine thread handoff

This is the state of the engine, front end and compare-capture tool as of 2026-12-18, for the thread that takes them over. The engine matches the original tick for tick on every capture that has game passes, gauges-2 included. The open work is the robot choice screen's abacus and icons, text placement, and a few front-end screens.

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

- **Every capture with game passes matches** (25 of 34, gauges-2 included). The other 9 log only drawing, menus or ids, and `compare-capture --all` lists them apart. CI runs `--all` with no skip list.
- **AI needs:** every AIPG4 think in gauges-2's `check-needs.jsonl` (243, from the level's first pass) matches on prevNeed and need. The fix was that owned-tile counts start at 0 on a level's first pass: only Board::DrawMap writes them.
- **Object ids** follow the original across the front end, setup, play and summaries, including a second New Game in one session (`game.js` `populate`, `artMade`; `front-ids.js`).
- **Tokens:** the transfer mode is `t.modeOwner` (owner whose colour +0xf6 holds, 0 for red), the step deadline (+0x22) is `t.controller.nextStep`, and the credited player (+0x7e) is `t.controller.player`. `game.snapshot().tokens` lists all three, so replays pin them. The screen thread has the names.
- **Robot choice screen:** column headers, prices, names, the "Tokens" label and the cyan selection box match robot-options-1 to the pixel (at 5-bit colour depth, the emulator's thousands-of-colours mode) at every settled frame, across all its clicks.
- **About dialog** is cut from dialog-1 (`game/tools/extract-about-dialog.py`) at the original's centred content position (167, 75). It matches frame 10740 except the three registration lines, blanked on purpose, and OK held down matches frame 10846 except the original's cursor.
- **Debug UI** (Restart, Next level, replay buttons, help paragraph, tick readout) shows only with `?debug`, `?replay` or `?sweep`. A plain load shows the game alone.

## Open list

1. **Robot choice screen leftovers**, seen in the robot-options-1 diff:
   - The abacus: the original stacks three red tokens for 30 where the engine draws two, and the blue column sits a few pixels off.
   - The selected robot's icon shows a different frame in the original (Ping at 18000), probably an animation.
   - A few pixels differ on dimmed buttons (D'Bug, Ballistic, Flail).
   - The movie frame depends on timing and wasn't checked.
2. **Name and gauge text placement.** The player name is 2 px left and one gauge line 4 px off. The harness's StringWidth logs have landed (`menus-1/stringwidth.jsonl`, `play-1/stringwidth.jsonl`, `6e859dc1`). Geneva 9 bold: "None" 25, "Num" 22, "0" 7, "This is a long string to make sure" 184. The name screen's sample lines ("The quick brown fox Jumps over 0123456789" 452, "3456789 a lazy dog" 198, Geneva 18 bold) draw left-aligned at h 17 in a 504-wide port, not centred.
3. **Front-end screens without id counts:** other Help sets, the About and custom-keys dialogs, a Saved Game list with entries, resuming a saved game, the title after Quit.
4. **Assumptions without a capture:**
   - A custom level after an earlier game gets no +1 id.
   - The loss summary costs 15 ids, from one sample.
   - A later level's new board starts its owned-tile counts at 0. operator new doesn't clear memory, so the decompile thread asked the harness to check.
5. **The About menu strip.** The clone's Apple menu is shorter than the original's (desk accessories), so the near-white strip it leaves under the About box is smaller than dialog-1's.

## Pending with other threads

- **Harness:** the front-end recording the decompile thread asked for (item 3), and whether a later level's board starts with leftover tile counts (item 4).
- **Screen:** nothing outstanding. It has the token field names.
- **Decompile:** nothing outstanding from this side.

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
node game/tools/compare-capture.mjs --all                    # every capture: grouped summary, full logs in /tmp/compare-capture/
node --test game/test
```

Scratch tools live in `.amp/in/orb-backup/` and are not in the repo:
- `ro/index.html` with `ro/cmp.py` and `ro/strip.sh` drives the real robot choice screen through robot-options-1's passes and clicks and diffs it per frame.
- `needs-g2.mjs` and `needs-trace.mjs` compare every AI think with gauges-2's `check-needs.jsonl`.
- Use `.amp/in/orb-backup/.venv/bin/python` for Pillow.

`runReplay` ignores a replay header's `menuDraws`, so a scratch script that steps a saved capture replay must draw those first, as main.js does. Serve the page with `game/tools/serve.py` and open `game/index.html`.
