# Harness thread handoff

The harness runs the original Gridz 1.5.1 under Mac OS 9.2.2 on QEMU `mac99` and turns its runs into captures under `harness/captures/`, which the clone checks itself against. This page is for whoever takes the harness over: how to rebuild the machines, how to record and hook, what every capture holds, and what is still queued. [`harness/README.md`](../../harness/README.md) is the reference for the harness itself; this page doesn't repeat it.

Disk images, QEMU builds and run directories (`harness/work*/`, `harness/out/`) are never committed. **A rebuilt machine can't replay a recording made on another machine**, because QEMU's replay log starts from that machine's own `start` snapshot. So every committed capture can be read, but only captures recorded on the machine you have can be replayed with new hooks.

## Threads

| Thread | ID |
|---|---|
| Coordinator (Space) | T-01a280d0-b25d-77ba-9e87-1b4aa4139b76 |
| Engine (`game/src/engine`) | T-01a28b1a-ee64-7128-8642-44e2c914cfe5 |
| Screen and render | T-01a28b1b-0d78-7673-89be-9ab9fcc18c53 |
| Decompile (`docs/decompile`, `re/`) | T-01a28b1c-6990-7091-bf8e-066a4dd373e3 |
| Harness (this one) | T-01a28b1b-1beb-7396-a475-597f590433a0 |

Older threads (paused, don't message them): harness T-01a280db-2310-733f-b303-ab1e91393bbc, engine T-01a2811e-de17-7436-80b1-442628f0c626, screen T-01a28171-44a3-71e4-9e06-7c5e986ed509, decompile T-01a280db-1a0a-752f-9485-3d07fd13b011.

Standing rules: push captures to `main` at will, keeping `./ci.sh` green. Send each result to the thread that asked for it with `send_thread_message`.

## Building the machines

1. `harness/fetch_gridz.sh`, `harness/fetch_macos9.sh` and `harness/build_qemu.sh` (about 5 minutes on 4 cores; needs `ninja-build libglib2.0-dev libpixman-1-dev meson flex bison`). Run them in the foreground or tmux, not as `amp orb service`s: a service restarts its command when it exits, which reruns the unzip mid-way and corrupts the ISO. Check the ISO's MD5 after.
2. **Install Mac OS 9 with nobody at VNC.** Start QEMU with the install command in the README plus `-qmp unix:/tmp/os9qmp.sock,server=on,wait=off`, in tmux. Drive it with [`harness/tools/vmctl.py`](../../harness/tools/vmctl.py) (`shot PNG`, `to X Y` steers the cursor in closed loop by reading MTemp at physical 0x4828, `click`, `dclick`, `key COMBO`, `type TEXT`) and look at each `shot` before the next step. The Finder comes up at 640×480 about 50 s after start. Steps, in Mac screen coordinates:

   | Step | Input |
   |---|---|
   | Open Utilities, then Drive Setup | `to 330 215`, `dclick`; `to 187 178`, `dclick` |
   | Select `<not initialized>`, Initialize, confirm | `to 225 141`, `click`; `to 412 286`, `click`; `to 427 278`, `click`; wait 10 s |
   | Quit Drive Setup, close Utilities | `key meta_l-q`, `key meta_l-w` |
   | Mac OS Install | `to 203 158`, `dclick`; `key ret` three times (Welcome, Read Me, destination "untitled") |
   | License | `key ret`, then Agree: `to 448 306`, `click` |
   | Start | `key ret`; about 7 minutes |

   Then quit the installer and shut down (Special → Shut Down), and stop QEMU.
3. `prepare` installs Gridz and saves snapshot `start` (see the README). It holds QEMU's QMP socket, so drive the guest with `vmctl.py` only while `prepare` waits at its Enter prompt, with `QMP=harness/work/qmp.sock`. Register with serial `4USJEXHM`.
4. Bigger screens: `harness/make_machine.py` (README, "Bigger displays"). For 960×720, `--inspect` to find `--menu-y`, then without `--icon` to find the icon, then the full build.
5. Find the code base before recording with hooks (README, "Finding the code base"). The machine the old captures used loaded Gridz at `0x3e2cdc40` (TOC r2 `0xdb7ae10`); cold-booted machines at `0x3e37dc40`. Pass the base to the packers as `GRIDZ_BASE`.

## Recording and hooks

- `play SCRIPT` records a scripted run; `live` records by hand through [`harness/tools/live.py`](../../harness/tools/live.py) (`run N`, `to X Y`, `click`, `drag X Y`, `key K`, `shot`, `stop`). Run `live` under `amp orb service start` so it survives, with the command wrapped as `sh -c '… live …; sleep infinity'`: a service restarts its command when it exits, and a restarted `live` wipes `out/NAME`, recording included. Stop the service only after `stop` has returned. [`harness/tools/step.py`](../../harness/tools/step.py) runs one logged step of a `live` session (click, hover, key, menu pick or wait) with a screenshot after it, in menus-1's `steps.jsonl` format; a menu pick holds the button 30 ticks before moving to the item, or the menu doesn't open in time.
- `replay RUN --name N` re-runs a recording with other hooks; `--window A:B` saves every tick in a range, `--window-hook` arms a hook only there, `--memsave` dumps logical memory. `compare A B` checks two runs.
- Hook offsets used most (code+): ChangeTime 0x5d7d0, Random return 0xa2c88, DoClick 0x29c30, PlayerMakeRobot 0x32e20, PlantPost 0x2f800, Board::PlantPost 0x7eac0, CheckState 0x5e8c0, CheckNeeds 0x61670, AIPG4 PrivateChange 0x613c0, GetLastLevel 0x48800 (level poke), MakeTokens 0x3b930 (energy poke), GDCObject ctor 0x89e0 / dtor 0x8ab0 / GetNextObjectID 0x8df0 / SetObjectID 0x8d40 (as `--ret-hook`s, with `examples/gridz_object_id_frontend_regions.json`), ProjectedZSort 0x1880, RenderThing 0x14c0, DuplicateToWindow 0x54390, OffScreen::CopyTo 0x50c60, StringWidth glue 0xa1b48, DrawString 0xa1908, TextFont/Size/Face 0xa16e0/0xa16f8/0xa1710, SetPort 0xa1728, TextMode 0xa1b60, TextBackground's StringWidth return 0x90a68. Region files for each job are in `harness/examples/` and named after it.
- The click-log hook set (for `compare-capture`) is `harness/tools/pack_clicks.py`'s `NAMES` with `examples/gridz_click_regions.json`; the recording command for win-1 was `live --every 30 --frame-pc` ChangeTime, DoClick, PlayerMakeRobot, 0x3f2d0, 0x8c9e0, 0x3eea0, 0x3f070, MakeTokens `--ret-hook Random=… AddToken=code+0x8cd40 RemoveToken=code+0x8cd90 ChangeOwner=code+0x7f4a0` plus the three energy pokes.
- Packers in [`harness/tools/`](../../harness/tools/): `pack_clicks.py` and `pack_engine_logs.py` (clicks.jsonl, hooks.jsonl, camera.jsonl stub for `compare-capture`), `pack_passes.py` (passes.jsonl), `pack_draworder.py`, `pack_ids.py` (object ids; needs `replay --memsave 0xd800000:…` for final classes, and its `VT` is `0x100b23d0 − r2`), `pack_stringwidth.py`, `crash_chain.py` (stack back chain at a breakpoint).
- Gotchas: two fresh recordings of one script drift apart within 10 s, so the recording, not the script, is the reference. `dt` in frames depends on which hooks are armed. QEMU's `sendkey` holds, releases, then waits the hold again before the next key. Done on a lost level's summary crashes Gridz; ⌘Q there returns to the main menu. A long front-end session runs out of memory (error −108). Merging region files with `jq -s '.[0]+.[1]'` lets the later file win.

## Captures

Every capture's README says how it was made and what each file holds. All were recorded on the original 640×480 machine (code base `0x3e2cdc40`) except screen-mode5-1 (800×600), screen-mode6-1 (1024×768) and screen-mode6-2 (960×720), which used `make_machine.py` machines at `0x3e37dc40`.

| Capture | What it is |
|---|---|
| new-game-1, camera-1 | Four minutes of level 1 with no input; camera-1 adds the camera log |
| play-1 | Hand-played level 1; clicks, polls, passes, object ids, draw order, StringWidth |
| hacker-1, digits-1, digits-2 | Poked hackers win level 1; digits-* poke every digit (digits-2 re-recorded with logs) |
| level18-1, level21-1, enslaver-1, enslaver-2 | Later levels and Enslavers (level and type pokes) |
| scanner-1, energy-gauge-1, eye-spin-1, addtoscene-1 | Console and sprite timing from play-1 replays |
| bullet-seeds-1, striker-blade-1 | Bullet scatter seeds; strikers' blades on level 21 with draw order at passes 18242 and 18301 |
| gauges-1, gauges-2 | Console gauges on level 21; gauges-2 has check-needs.jsonl (AI needs, ticks 10494–10790) |
| selection-1/2/3 | Drag selection; selection-3 has draw-order.jsonl |
| hacker-blips-1, smarter-enemies-1 | Setup-screen options |
| robot-options-1, custom-level-1, token-lost-1, win-1 | Between-level screens, Custom Level, a lost level (Done crash), two wins and a second New Game |
| menus-1, menus-2, command-menu-1, dialog-1 | Front end, menu bar, command menu, About and custom keys; menus-1 has front-end ids and StringWidth |
| menus-3, menus-4 | The fourth front-end recording, made on the rebuilt machine: every Help section, hovers, About, custom keys and Options twice, a title cut short (menus-3); a saved game resumed and a second New Game (menus-4); object ids throughout |
| screen-mode5-1, screen-mode6-1, screen-mode6-2 | Screen modes 5 and 6; screen-mode6-2 has passes.jsonl |

`ci.sh` runs `compare-capture --all`, which checks every capture that logs game passes and lists the rest (front-end, drawing-only and id-only captures such as menus-1…4, dialog-1 and win-1) apart.

## Queue

The machines in this orb (`harness/work/`, 640×480, and `harness/work-960x720/`) were rebuilt from scratch on 2026-12-18 and load Gridz at `0x3e2cdc40` and `0x3e37dc40`. **No capture recorded before then can be replayed with new hooks**, so requests for new hooks on old captures need fresh recordings.

Done:

1. gauges-2's territory need from the level's first pass (`check-needs.jsonl`), sent to engine.
2. striker-blade-1 draw order at passes 18242 and 18301 (9eb37615), sent to screen.
3. StringWidth logs in menus-1 and play-1, sent to engine. Engine's correction: on menus-1 `moveToH` (r29+0x10a) is the TextBackground's positioning mode (0x11, centred), not a pen position; the READMEs say so.
4. The fourth front-end recording: menus-3 and menus-4. Decompile's extra ask (Saved Game with an entry, and a resume) is in menus-4.
5. screen-mode6-2's `passes.jsonl` (screen's ask): rows outside the hooked windows no longer name a stale pass (2096970e).

Still to do, in order:

1. **win-1 re-record (decompile and engine).** A run, `harness/out/win2` (not committed, lost with this orb), won levels 1 and 2 with 5 and 13 poked-energy hackers, pressed Done on the won summary and started a second New Game, but was stopped at tick 48885 before the computer player took the home tile. Record again from launch with `.amp/in/orb-backup/win2_live.sh`'s hooks (click set, key polls, Random, token returns, energy pokes on MakeTokens hits 1 and 2, `examples/gridz_owned_tiles_regions.json` at `UIPGController::CheckEnergy` code+0x67bd0 for decompile's level-2 owned-tile counts). After the wins: lose a level faster than waiting (for example, Custom Level against several computer players, or plant nothing and let level 1 run), leave the loss summary with ⌘Q, then start a Custom Level. Then replay with the object-id hooks, pack with `pack_engine_logs.py`, `pack_fe.py`/`link_dtors.py` and `pack_polls.py`, check that `compare-capture --all` now counts win-1 as matching, and tell engine and decompile.
2. **Stack back chain at the crash after Done on a lost level (decompile, low priority).** Not sent yet. Found by the previous thread in token-lost-1: the fault is at tick 25550 in `UseThing`, called with r3 = 0xe0f0450, with the chain UseThing ← `ArmController::DisposeWhip`+0x54 (code+0x7b204) ← `ArmController::~ArmController`+0x2c (code+0x7ab0c) ← `Thing::~Thing`+0x48 (code+0x288) ← `Background::~Background`+0x30 (code+0x8fb70) ← `Sprite_gdc::~Sprite_gdc`+0x30 (code+0x84f20). Objects: Thing 0xe0f0020 (id 1444), controller 0xe0f0180 (id 1445). Send this to decompile; a fresh lost-level recording is needed for more.
3. **Pass logs (screen).** A fresh 960×720 capture with window copies hooked for the whole game (`.amp/in/orb-backup/mode6_play.sh` plays screen-mode6-2's inputs on `work-960x720`; it was stopped unfinished). Screen also wants `passes.jsonl` for custom-level-1, token-lost-1, screen-mode5-1, screen-mode6-1, digits-2 and selection-2's Console copies, all needing fresh recordings; custom-level-1 and token-lost-1 matter most. The Space approved replaying a fresh win-1 re-record with the window copies hooked instead; tell screen when it lands.
4. **Board tile cells after an explosion (screen, for enslaver-2).** A fresh recording with Board cells (Board+0x2c2, 20 bytes each, row stride +0x2c6; +4 image, +8 owner, +0xc dirty, +0x0f–0x13 animation bytes), the tile collection's item pointers (FastBoard+0x12e, items 0–6) and the draw order with window rects, around any robot explosion, with a screenshot or two afterwards.
5. **robot-options-2 (engine).** Re-record robot-options-1's inputs and pokes, logging both AbacusControllers at every ChangeTime (+0x7e, +0x92, +0x96, +0x9a, shorts +0x9e…+0xa8), the moving token's y (Thing +0x64+4), the velocity global `AbacusController::PrivateChange` (code+0x6a2f0) multiplies by, and each pass's window copy.

## The previous harness thread's leftovers

The previous thread, T-01a280db-2310-733f-b303-ab1e91393bbc, can be archived. Each change it hadn't pushed is now either on `main` or deliberately dropped:

| Change | Where it went |
|---|---|
| `examples/gridz_checkneeds_regions.json` (adds `aiController` at PrivateChange) and the untracked `examples/gridz_stringwidth_glue_regions.json` | On main (6e859dc1) |
| gauges-2 `check-needs.jsonl` rewrite (the failed merge) | Dropped. The merge was redone from its packed rows (`needs2.jsonl`), on main in 6e859dc1 |
| Packed StringWidth logs (play-1, 873 rows) and the unpacked menus-1 StringWidth replay | Packed and on main as `stringwidth.jsonl` in menus-1 and play-1 (6e859dc1) |
| Helper scripts in its `.amp/in/orb-backup/` | The ones still in use are on main in `harness/tools/` (live, vmctl, step, pack_clicks, pack_engine_logs, pack_passes, pack_draworder, pack_blade_do, pack_fe, link_dtors, pack_ids, pack_polls, pack_needs, pack_text, pack_stringwidth, crash_chain). One-off packers and command files were dropped: their recordings can't be replayed on a rebuilt machine anyway |
| Crash back chain log (`chain_log.txt`) and the unfinished `chain2` probe | The chain is written up under "Still to do" item 2 above; the probe printed nothing useful and was dropped |
| Its disk images and `harness/out/` runs | Dropped. They are never committed, and a rebuilt machine replays only its own recordings |

## Verification

- `./ci.sh` after `npm ci`: lint, typecheck, tests, engine replays and `compare-capture` for every capture not on the skip list. Run it before every push; a capture with a malformed file breaks it.
- `node game/tools/compare-capture.mjs harness/captures/NAME` checks the clone against one capture.
- After a push, subscribe to CI for that commit.
