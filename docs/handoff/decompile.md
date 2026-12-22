# Decompile thread handoff

This is the state of the Gridz 1.5.1 decompilation as of 2026-12-18, for the thread that takes it over. The game logic is mapped and documented in `docs/decompile/`. What remains is answering the engine, screen and harness threads as new captures expose gaps, plus three items below that wait on recordings.

The thread before this one is [T-01a28b1c-6990-7091-bf8e-066a4dd373e3](https://ampcode.com/threads/T-01a28b1c-6990-7091-bf8e-066a4dd373e3), and before it [T-01a280db-1a0a-752f-9485-3d07fd13b011](https://ampcode.com/threads/T-01a280db-1a0a-752f-9485-3d07fd13b011). Their histories are long, so read this page and the docs rather than those threads.

## Ground rules

- **The binary is PowerPC (PEF), not 68k.** `re/bin/Gridz.pef` is the data fork of Gridz™ 1.5.1, and `re/bin/Gridz.rsrc` is its resource fork. Functions keep their CodeWarrior names.
- This thread writes `docs/decompile/`, `docs/handoff/decompile.md` and `re/`. It only reads `original/`, `assets/`, `harness/` and `game/`. Engine fixes go to the engine thread as rules or diffs, and that thread applies them. To try a change, test on a scratch copy of `game/` outside the repo.
- Push finished doc work to `origin/main` after fetching and rebasing (standing authorization from the owner). After each push, subscribe to CI for that commit and reply in one sentence when it reports. Don't add a `Co-authored-by: Amp` trailer.

| Thread | ID |
|---|---|
| Coordinator (Space) | T-01a280d0-b25d-77ba-9e87-1b4aa4139b76 |
| Engine (`game/src/engine`) | T-01a28b1a-ee64-7128-8642-44e2c914cfe5 |
| Harness (emulator captures) | T-01a28b1b-1beb-7396-a475-597f590433a0 |
| Screen and render | T-01a28b1b-0d78-7673-89be-9ab9fcc18c53 |

## Where each topic is documented

| Topic | Where |
|---|---|
| Binary layout, TOC, naming | gridz-reference.md, "The binary is PowerPC" |
| Main loop, pass order, controller clock, tick timing | gridz-reference.md, "Main loop and timing" |
| Movement integration, float precision, `AddAngle`, spins | gridz-reference.md, "Movement integrates…", "Float precision", token spin under "Tokens" |
| Sprite projection, view angle, `#Img` header (stored/turn), draw order, clipping, ground stepping | gridz-reference.md, "Rendering…" through "The ground is stepped…" |
| Console, gauges, palette, help line, summary screens, screen modes | gridz-reference.md, under "Main loop and timing" |
| Input: menus, keys, mouse | gridz-reference.md, "Input"; player.md (piece, camera, cursor, clicks, drag selection) |
| Random numbers: `Random()`, wrappers, seeding | gridz-reference.md, "Random numbers"; every call site in robots.md and ai-players.md "Random-number calls" |
| Levels: `Lvls` 1000, custom games, setup order, starting tiles | gridz-reference.md, "Levels" |
| Tokens (ownership, spin, ring colour), banking, robot choice screen, Custom Level screen | gridz-reference.md, "Tokens, robot choices, and custom levels" |
| Done after a loss, and its crash | gridz-reference.md, "Done after a loss…" |
| Owned-tile counts and when they update; ChangeOwner's tile bytes | gridz-reference.md, "Board" |
| Non-robot control scripts and the `DoMethod` handler of each method | gridz-reference.md, "Control scripts and the methods they run" |
| Board, building, energy income, scoring, game over | gridz-reference.md, "Board" through "Scoring and game over" |
| Heap model (next-fit in 64 KB chunks), view-list growth | gridz-reference.md, "Memory" |
| Thing slots and update order, setup Thing list (10n + 63) | collisions.md, first section |
| Object ids: level, front end, play, summaries | collisions.md, "Object ids" and the front-end table after it |
| Area grid, changed-only tests, boxes, handler table, wake rules, pushes, motion limits | collisions.md |
| Robot controllers, stats, scripts, obstacles, probes, whip, bullets, robot RNG | robots.md |
| Computer players (AIPG2–5): fields, think order, needs, rectangles, robot purchase | ai-players.md |
| Every clone rule that was fitted or guessed, with the real rule and status | fitted-rules.md |
| Stbl/Alst control scripts, decoded | `re/decomp/control_scripts.txt` |

## Settled

These were read from the code and match the harness captures. Don't revisit them without new contrary evidence.

- Main loop, controller clock, animation step timing, movement integration.
- `Random()` and its seeding (launch seed 1), and every game call site found so far.
- Level records, setup order, tokens and banking, the robot choice and Custom Level screens.
- Thing slots and setup list (E19): hacker-blips-1 matches on all 72 frames.
- Object ids: the first-level, later-level and second-New-Game formulas; in-play costs; win summary 47 then 45; front-end screen costs and the text-growth rule. The engine matches the counter on play-1, hacker-blips-1, hacker-1, level18-1, custom-level-1 and win-1.
- Token spin (6°/tick about y) and the ring colour rule: each animation step boundary stores plain 0x24, because the token's own owner `+0x134` is 0.
- `#Img` header fields and the four-range frame layout (ActiveToken: 7 stored, 24 turn).
- AIPG4's needs formulas, including `ComputeRatio`, player lists and clamp order. They match the engine's `ai.js` exactly.
- Menu bar, help line, selection rectangles 1 and 2, `FindClearDirection`, drag-rectangle markers.
- **A level's first pass reads 0 owned tiles.** Only `Board::DrawMap`, in each pass's scene build, writes the counts, so every pass sees the previous draw's tiles and the first pass sees none. This was the AIPG4 territory gap in gauges-2: with it, the engine matches `check-needs.jsonl` think for think and all 161 frames (sent to the engine; it needs one line removed in `game.js`).
- **ChangeOwner's +500 / −250 tile bytes never fire.** They live in Ground's tile map, which `InitNewBoard` zeroes; no `tilm` resource exists to load another.
- **Console pieces lose each row's last `width & 3` columns** on the 1:1 transparent copy (`PixMapCopy8to16_Transparent`). This explains YellowRingTop's 168 and YellowRingRight's 52 columns. It was sent to the screen thread (gridz-reference.md, under the console's draw order).
- Non-robot control scripts mapped to their `DoMethod` handlers, and the whip's box (lo = hi = (2, 3, 2)).
- **Done after a loss crashes in the original** through a call to freed whip piece 1448 inside `UseThing(0)`. The clone shows the main menu instead and doesn't copy the crash.

## Inferred, not confirmed

- Drag-rectangle markers' draw order flips come from the slot pile-up (no draw-order log for selection-3).
- Help-page Previous probably costs the destination page's own count, not a flat 92 (one sample).
- The loss summary's 15 ids assume its panels' art is new. After an earlier win in the same session it would likely be 13 (two panels at 4). Only token-lost-1 has a loss.
- A custom level started after an earlier game gets no +1 (it makes no saved-game record). This is the engine's assumption, and it follows the docs.
- What a later level's first pass reads from its new board's uncleared tile counts (0 on a session's first level). Asked of the harness with the re-recorded win-1.
- Which list still holds whip piece 1448 at the Done crash. Candidates are `DisposeInUseThings`, the sensor, trail, bullet and post pools, and `Board::RemovePlayer`.
- Bullet seeds (E18) and R11 can't be derived from the code. They come from captures.

## Open list, in priority order

Every item left waits on a harness recording. The harness thread is rebuilding its emulator, so none has started.

1. **Front-end recording** (harness queue #4): hovers, About and custom keys, screens opened twice, every Help section with Previous from several pages, a skipped title, a second New Game, and Saved Game with entries and resume. Check it against collisions.md's front-end table with `frontend-steps2.mjs`. It settles Help Previous (one sample so far) and the skipped title.
2. **Re-recorded win-1** (harness queue #5), with full click and Random logs, a loss after a win (⌘Q to leave), and a Custom Level after an earlier game. It settles the loss summary's 15 against 13, the Custom Level's +1, and the first-pass tile counts on level 2. Check ids with `id-landmarks2.mjs` and `id-runs.py`.
3. **Crash back chain** (harness queue #6, low priority). The old harness thread's unsent chain read UseThing ← `ArmController::DisposeWhip` (code+0x7b204); gridz-reference.md argues `DisposeWhip`'s `ValidateObjectID` should reject a zeroed block, so check it against the fault-time memory. Update gridz-reference.md "Done after a loss" when it lands.

## Pending with other threads

- **Asked of the harness:** items 1–3 above, including Saved Game entries with resume and the level-2 tile counts (both added on 2026-12-18).
- **Sent to the engine:** remove the setup `tallyOwnedTiles()` call (game.js line 511), regenerate `level1-posts.frames.jsonl`, and take gauges-2 off ci.sh's skip list. No reply was requested.
- **Waiting with the screen thread:** whether camera-1 14340 matches once the renderer tracks each token's step deadline `+0x22`. No reply was requested.
- **Asked of the screen thread:** whether YellowRingRight's last source row (row 166) is index 0 in its PICR, or whether something drawn later covers it. The copy writes that row (screen-mode6-2 shows window y 143 black). If the answer is neither, look for the overdraw next.
- **Nothing else is owed by this thread.** The thread stopped at a wind-down point on 2026-12-22, and none of the three recordings above had landed. Next: answer the screen thread's row question, then work the open list as each recording arrives.

## Key files

- `re/bin/Gridz.pef`, `re/bin/Gridz.rsrc`: the binary.
- `re/ghidra/Gridz.gpr`: the Ghidra 12.2 project; `re/scripts/rebuild.sh` regenerates it and `re/decomp/`.
- `re/decomp/raw/all.c` (all functions, each headed `// ==== .Name @ address ====`), `vtables.tsv` (class, slot, method), `control_scripts.txt` (Stbl/Alst).
- `re/reference/gridz.mjs`: JS transcriptions of the RNG, movement and energy income.
- `harness/captures/<name>/`: `object-ids.jsonl`, `hooks.jsonl` (Random calls with `entry_caller`), `frames/`, and per-capture extras. Each has a README.
- `game/src/engine/` (`ai.js`, `robots.js`, `game.js`, `rng.js`) and `game/tools/compare-capture.mjs`: the clone, read-only here.

## Commands

Run these from the repo root.

```sh
# Disassemble an address range (needs capstone)
python3 -I re/scripts/dis.py re/bin/Gridz.pef 0x10061510 0x10061670

# Callers of a function (bl sites)
python3 -I re/scripts/blscan.py re/bin/Gridz.pef 10089300

# Decompiled C of one function
awk '$0 ~ "^// ==== .CheckNeeds__15AIPGController4" {p=1;print;next} p&&/^\/\/ ====/{exit} p' re/decomp/raw/all.c

# Vtable slot of a class
grep -P "^PieceSprite\t0x6c\t" re/decomp/vtables.tsv

# stw to a field offset (hex), and li of an immediate (hex), with the containing function
python3 -I re/scripts/stwscan.py re/bin/Gridz.pef re/decomp/raw/all.c 158
python3 -I re/scripts/liscan.py  re/bin/Gridz.pef re/decomp/raw/all.c 353

# Float or C string in the data section (TOC base r2 = 0x100b23d0; TOC words are
# section offsets, so add 0x10000000 before reading)
python3 re/scripts/pstr.py f0x100a4868

# Object-id checks on a capture
node re/scripts/id-landmarks2.mjs harness/captures/win-1/object-ids.jsonl 2998 3674
node re/scripts/frontend-steps2.mjs harness/captures/play-1/frontend-object-ids.jsonl
node re/scripts/play-clusters.mjs harness/captures/play-1/play-object-ids.jsonl 9621 12000
node re/scripts/ctor-range.mjs harness/captures/win-1/object-ids.jsonl 1860 1910
python3 -I re/scripts/id-runs.py harness/captures/win-1/object-ids.jsonl 2998 3679

# What each control-script method runs (every non-robot script, or name some)
python3 -I re/scripts/domethod-dispatch.py re/bin/Gridz.pef re/decomp/raw/all.c re/decomp/control_scripts.txt "Game Control"

# Align the engine's labelled Random calls with a capture's call sites
node re/scripts/lr-vs-label.mjs harness/captures/play-1 300

# Compare the clone with a capture (--ai prints player 2's AI state each frame). To log engine
# internals, such as every AIPG4 think, copy game/ to a scratch dir, symlink harness, re and
# original next to it, and wrap the method in a module imported first by the copy's compare-capture.
node game/tools/compare-capture.mjs harness/captures/play-1

# Push doc work
git fetch -q origin && git rebase -q origin/main && git push -q origin HEAD:main
```

`re/README.md` lists every script in `re/scripts/`.
