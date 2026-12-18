# Decompile thread handoff

This is the state of the Gridz 1.5.1 decompilation as of 2026-12-18, for the thread that takes it over. The game logic is mapped and documented in `docs/decompile/`. What remains is answering the engine, screen and harness threads as new captures expose gaps, plus a short list of unmapped items below.

The previous thread is [T-01a280db-1a0a-752f-9485-3d07fd13b011](https://ampcode.com/threads/T-01a280db-1a0a-752f-9485-3d07fd13b011). Its history is long, so read this page and the docs rather than that thread.

## Ground rules

- **The binary is PowerPC (PEF), not 68k.** `re/bin/Gridz.pef` is the data fork of Gridz™ 1.5.1, and `re/bin/Gridz.rsrc` is its resource fork. Functions keep their CodeWarrior names.
- This thread writes `docs/decompile/`, `docs/handoff/decompile.md` and `re/`. It only reads `original/`, `assets/`, `harness/` and `game/`. Engine fixes go to the engine thread as rules or diffs, and that thread applies them. To try a change, test on a scratch copy of `game/` outside the repo.
- Push finished doc work to `origin/main` after fetching and rebasing (standing authorization from the owner). After each push, subscribe to CI for that commit and reply in one sentence when it reports. Don't add a `Co-authored-by: Amp` trailer.

| Thread | ID |
|---|---|
| Coordinator (Space) | T-01a280d0-b25d-77ba-9e87-1b4aa4139b76 |
| Engine (`game/src/engine`) | T-01a2811e-de17-7436-80b1-442628f0c626 |
| Harness (emulator captures) | T-01a280db-2310-733f-b303-ab1e91393bbc |
| Screen and render | T-01a28171-44a3-71e4-9e06-7c5e986ed509 |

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
- **Done after a loss crashes in the original** through a call to freed whip piece 1448 inside `UseThing(0)`. The clone shows the main menu instead and doesn't copy the crash.

## Inferred, not confirmed

- Drag-rectangle markers' draw order flips come from the slot pile-up (no draw-order log for selection-3).
- Help-page Previous probably costs the destination page's own count, not a flat 92 (one sample).
- The loss summary's 15 ids assume its panels' art is new. After an earlier win in the same session it would likely be 13 (two panels at 4). Only token-lost-1 has a loss.
- A custom level started after an earlier game gets no +1 (it makes no saved-game record). This is the engine's assumption, and it follows the docs.
- Which list still holds whip piece 1448 at the Done crash. Candidates are `DisposeInUseThings`, the sensor, trail, bullet and post pools, and `Board::RemovePlayer`.
- Bullet seeds (E18) and R11 can't be derived from the code. They come from captures.

## Open list, in priority order

1. **AIPG4 territory need in gauges-2** (level 21, 10 players, AI type 2). At pass 10774 the original's player 9 picks 0xbb9 where the engine picks 0xbba, so the original's territory need is at least 7 higher. The formula matches. The gap must be an input: a listed player's pct or in-game flag, energies, inactive posts, or a −50/−150 rectangle penalty. The harness is logging needs at CheckNeeds over passes 10540–10790. Find the **first** think that differs (need[0] carries over).
2. **Front-end recording from the harness**: hovers, About and custom keys, screens opened twice, Saved Game with entries and resume. Check it against collisions.md's front-end table with `frontend-steps2.mjs`.
3. **Crash back chain**: the saved LR one frame above the faulting `UseThing` names the list holding the freed piece. Update gridz-reference.md "Done after a loss" when it lands. Low priority, since the clone doesn't reproduce the crash.
4. **A loss after a win in one session**, to settle the loss summary's 15 against 13, and a later level with a different player count.
5. gridz-reference.md "Open items": camera position and rotation each frame; non-robot control scripts mapped to their `DoMethod` handlers; the `Board+0x118` per-tile bonus array.
6. collisions.md "Open items": the whip's exact `lo` and `hi` from `ArmController::MakeWhip`.

## Pending with other threads

- **Asked of the harness:** the front-end recording (item 2); the crash back chain from `crash3_log.txt` or a rerun (item 3); a two-level game with a loss on the later level (item 4).
- **Asked of the engine:** the first diverging AIPG4 think in gauges-2, with its inputs (item 1).
- **Waiting with the screen thread:** whether camera-1 14340 matches once the renderer tracks each token's step deadline `+0x22`. No reply was requested.
- **Nothing is owed by this thread.** The last requests (token ring colour, AIPG4 needs check, win-1 ids) were answered, and CI passed on the last push.

## Key files

- `re/bin/Gridz.pef`, `re/bin/Gridz.rsrc`: the binary.
- `re/ghidra/Gridz.gpr`: the Ghidra 12.2 project; `re/scripts/rebuild.sh` regenerates it and `re/decomp/`.
- `re/decomp/raw/all.c` (all functions), `functions.tsv` (address, name, size), `vtables.tsv` (class, slot, method), `control_scripts.txt` (Stbl/Alst).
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

# Align the engine's labelled Random calls with a capture's call sites
node re/scripts/lr-vs-label.mjs harness/captures/play-1 300

# Compare the clone with a capture
node game/tools/compare-capture.mjs harness/captures/play-1

# Push doc work
git fetch -q origin && git rebase -q origin/main && git push -q origin HEAD:main
```

`re/README.md` lists every script in `re/scripts/`.
