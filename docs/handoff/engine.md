# Engine thread handoff

This is the state of the engine, front end and compare-capture tool as of 2026-12-22, for the thread that takes them over. The engine matches the original tick for tick on every capture that has game passes, gauges-2 included. Work stopped at a clean point: `./ci.sh` is green on main, and nothing is uncommitted. The open work is win-1 and the front-end recordings (still being recorded by the harness), the robot choice screen's abacus slide timing, and a few front-end id counts.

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
- **Robot choice screen:** everything but the movie matches robot-options-1 to the pixel at settled frames (compared at 5-bit colour depth, the emulator's thousands-of-colours mode). That covers the labels, the cyan box, the abacus and the whole button grid.
  - Abacus tokens draw in the order AddToken made them, whichever stack holds them.
  - The choice buttons copy their art whole, white included; keying white out was what made the selected Ping and the dimmed buttons look wrong.
- **Text:** Geneva 9, 12 and 18 bold come from the Geneva font on the OS 9.2.2 CD (`game/tools/extract-geneva.py`), every character included.
  - StringWidth for bold is the bitmap width + 1 per character below 12 points, and the outline font's hdmx advance + 1 from 12 up, where OS 9 smooths text. This reproduces every logged StringWidth.
  - The setup screen's name now matches menus-1 to the pixel. 235 of the 237 capture lines in `extract-glyphs.py` redraw exactly, including digits-1's "12345 + 67890". The other two are the Mac pointer and a cut-off line.
  - Monaco 12 and Geneva 36 are still measured from captures (`extract-glyphs.py`, which now leaves the three Geneva sizes alone).
- **About dialog** is cut from dialog-1 (`game/tools/extract-about-dialog.py`) at the original's centred content position (167, 75). It matches frame 10740 except the three registration lines, blanked on purpose, and OK held down matches frame 10846 except the original's cursor.
- **Debug UI** (Restart, Next level, replay buttons, help paragraph, tick readout) shows only with `?debug`, `?replay` or `?sweep`. A plain load shows the game alone.

## Open list

1. **Abacus slide timing.** During slides the engine's tokens appear about one pass ahead of robot-options-1's frames. By 20300 the engine has moved all nine blue tokens up where the original shows two still down.
   - The engine follows `AbacusController::PrivateChange` step for step, and the slides start at the logged ticks.
   - The open questions are the global it multiplies the velocity by (taken as dt; one step per pass is far worse) and which pass a 5-tick frame shows.
   - robot-options-1 can't be replayed, so the harness will record robot-options-2 with per-pass abacus fields and window-copy ticks.
2. **win-1 into `compare-capture --all`.** It needs the harness's re-record with clicks, polls and ChangeTime from launch; today it logs only ids. The re-record adds a lost level, ⌘Q and a Custom Level, plus level 2's owned-tile counts at its first pass (open item 4).
3. **Front-end screens without id counts:** other Help sets, the About and custom-keys dialogs, a Saved Game list with entries, resuming a saved game, the title after Quit. The harness's `fe4` recording covers these.
4. **Assumptions without a capture:**
   - A custom level after an earlier game gets no +1 id.
   - The loss summary costs 15 ids, from one sample.
   - A later level's new board starts its owned-tile counts at 0. operator new doesn't clear memory, so the win-1 re-record checks it.
5. **The About menu strip.** The clone's Apple menu is shorter than the original's (desk accessories), so the near-white strip it leaves under the About box is smaller than dialog-1's.
6. **The robot movie** frame depends on timing and wasn't checked.

## Pending with other threads

- **Harness** (paused by a usage limit from 12-18 to 12-22, now resuming). It will reply to this thread with the capture names.
  - The front-end session was recorded as two runs, `fe4a` (planned menus-3: hovers, About, custom keys, Options, all Help sections) and `fe4b` (planned menus-4: New Game, ⌘Q, Saved Game with an entry, resume, a second New Game). Their object-id replays, packing and push are still to do.
  - The win-1 re-record (`win2`) is part-way: two won levels, Done and a second New Game are recorded; the loss, ⌘Q and Custom Level are not. It logs clicks, key polls, Random and level 2's owned-tile counts. Whether the live session survived the orb's sleep is unknown.
  - After those: screen-mode pass logs for the screen thread, then robot-options-2 (open item 1).
- **Screen:** nothing outstanding. It now replays captures through `game/src/capture-game.js`, shared with compare-capture, and models digits-2's token and text pokes (`124a37bb`) from the fields and SetText timing this thread gave it: +0x184/+0x186 are `game.human.tokens`/`tokensCaptured`, and CheckEnergy re-sets the count text only when either changes.
- **Decompile:** nothing outstanding. No object-id rule has changed since `7d674e2`; the whip box (2, 3, 2) it settled was already in the engine.

## Next steps, in order

1. When the harness's front-end captures land: run `compare-capture --all` and check their object-id counts against `front-ids.js` and collisions.md's front-end table; fill in open item 3.
2. When the win-1 re-record lands: make sure compare-capture replays it from launch (it adds a loss after wins, ⌘Q and a Custom Level, so open item 4's assumptions get tested), and check level 2's first-pass owned-tile counts.
3. When robot-options-2 lands: fit the abacus slide timing (open item 1).

## The previous engine thread can be archived

Everything T-01a2811e-de17-7436-80b1-442628f0c626 left unpushed is on main or deliberately dropped:
- `about-dialog.png`, `main.js` and `menubar.js` are on main byte for byte (`25688b12`).
- `extract-about-dialog.py` and `about-ok-pressed.png` are on main with one change: the cursor repair is limited to the cursor's box, which fixed a pixel it had wrongly changed.
- `re/scripts/__pycache__/dis.cpython-313.pyc`, a Python bytecode cache, was dropped.

Its scratch tools lived in its own orb and weren't part of its changes.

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
| `game/tools/extract-*.py` | Cut art from captures (run with a Python that has Pillow); `extract-geneva.py` reads the OS 9 CD's Geneva font (machfs, fontTools) |
| `game/test/` | Unit tests and replays (`replays/NAME.json` with `NAME.frames.jsonl`) |

## Verification

```sh
./ci.sh                                                      # lint, typecheck, tests, replays, captures
node game/tools/compare-capture.mjs harness/captures/play-1  # one capture
node game/tools/compare-capture.mjs --all                    # every capture: grouped summary, full logs in /tmp/compare-capture/
node --test game/test
```

Scratch tools live in `.amp/in/orb-backup/` and are not in the repo:
- `ro/index.html` with `ro/cmp.py`, `ro/strip.sh`, `ro/hstrip.py`, `ro/sweep.sh` and `ro/region.py` drives the real robot choice screen through robot-options-1's passes and clicks and diffs it per frame.
- `setup/index.html` with `setup/cmp.py` renders the setup screen with a given name and diffs it against menus-1's shots.
- `checklines.py` redraws every capture text line `extract-glyphs.py` knows from `glyphs.json` and counts differing ink.
- `os9/` reads the OS 9 CD's HFS volume and Geneva's resources. The CD itself is in `/tmp/os9dl`, which is lost when the orb goes.
- `needs-g2.mjs` and `needs-trace.mjs` compare every AI think with gauges-2's `check-needs.jsonl`.
- Use `.amp/in/orb-backup/.venv/bin/python` for Pillow.

`runReplay` ignores a replay header's `menuDraws`, so a scratch script that steps a saved capture replay must draw those first, as main.js does. Serve the page with `game/tools/serve.py` and open `game/index.html`.
