# Gridz reference harness

This harness runs the original Gridz 1.5.1 under Mac OS 9.2.2 on QEMU's emulated PowerMac (`mac99`). It plays an input script and captures every 60 Hz tick: a screenshot, Mac OS low memory (Ticks, mouse, button, KeyMap, RndSeed), CPU registers, and named memory regions. Breakpoint hooks also log each game frame's `now` time and every `Random()` result. The JS clone checks itself against these captures.

Gridz 1.5.1 is a PowerPC Carbon app: a PEF binary that imports only CarbonLib. Mini vMac and Basilisk II emulate 68k Macs and can't run it, so the harness uses QEMU.

Twenty-two captures are committed. [`captures/new-game-1/`](captures/new-game-1/) launches Gridz, starts a new game, and plays four minutes of level 1 with no player input. [`captures/camera-1/`](captures/camera-1/) repeats that game, logging the camera and the Things it wakes each frame. [`captures/play-1/`](captures/play-1/) is played by hand: it buys builders, plants posts, captures tiles, and pans the camera, and it keeps the title and loading screens. `ci.sh` skips it until the clone replays player input. [`captures/level18-1/`](captures/level18-1/) starts a game on level 18, a 32-tile board, and [`captures/enslaver-1/`](captures/enslaver-1/) adds an Enslaver to test what the camera's box does to its whip. [`captures/hacker-1/`](captures/hacker-1/) pokes two purchases into hackers, which win level 1 and lead on to level 2. [`captures/level21-1/`](captures/level21-1/) lets nine computer players play level 21 unmodified. [`captures/enslaver-2/`](captures/enslaver-2/) pokes one computer player's energy so that it buys Enslavers itself. [`captures/scanner-1/`](captures/scanner-1/) saves every frame of the scanner ball through five tool changes. [`captures/energy-gauge-1/`](captures/energy-gauge-1/) logs, in instruction order, when the red energy gauge takes and draws its number around a planted post in play-1. [`captures/eye-spin-1/`](captures/eye-spin-1/) logs the home robots' spinning eyes on every frame of play-1's level. [`captures/addtoscene-1/`](captures/addtoscene-1/) logs where `PieceSprite::AddToScene` places player 1's home eyes and tower, and saves every tick around two post plants. [`captures/digits-1/`](captures/digits-1/) pokes the token count, level label, and summary values so every digit shows. [`captures/bullet-seeds-1/`](captures/bullet-seeds-1/) reads every bullet's scatter seed at level start and logs each shot's draws, with a poked Striker4 and Builder4. [`captures/gauges-1/`](captures/gauges-1/) logs the Console gauges' inputs on level 21 while you hold more robots than the other players. [`captures/robot-options-1/`](captures/robot-options-1/) records the robot options screen between levels 1 and 2. [`captures/striker-blade-1/`](captures/striker-blade-1/) saves every tick of two strikers' thrown blades on level 21. [`captures/selection-1/`](captures/selection-1/) saves every tick of a drag selection over two builders and an unselect click. [`captures/menus-1/`](captures/menus-1/) walks Options, every Help page, Saved Game, Custom Level and the player name dialog, one screenshot per step. [`captures/selection-2/`](captures/selection-2/) repeats selection-1 with a drag held long enough to select both builders. [`captures/hacker-blips-1/`](captures/hacker-blips-1/) saves every tick of a Hacker Blip on the radar, after a poked computer player's hacker damages one of your posts. [`captures/smarter-enemies-1/`](captures/smarter-enemies-1/) plays level 1 at difficulty 3, where the computer player runs `AIPGController5`.

## What it uses and what you need

| Item | Source | License |
|---|---|---|
| QEMU 10.0.13, patched | `build_qemu.sh` downloads and builds it | GPLv2. The firmware is OpenBIOS (GPL), bundled with QEMU. **No Apple ROM is needed**: Mac OS 9 loads its own "Mac OS ROM" file from the System Folder. |
| Gridz 1.5 CD image | `fetch_gridz.sh` downloads `gridz15.img_.zip` from [Macintosh Repository](https://www.macintoshrepository.org/4710-gridz) and checks its SHA-1 | Freeware/donationware from Green Dragon Creations. Serial numbers are listed on that page. |
| Mac OS 9.2.2 Universal install CD (April 2002) | `fetch_macos9.sh` downloads it from a Macintosh Garden mirror and checks it against the SHA-1 Macintosh Repository publishes | **Apple copyright, never licensed for redistribution.** The project owner approved using this abandonware image. Anyone who wants a clean license should use their own Mac OS 9.1–9.2.2 disc instead (CarbonLib, which Gridz needs, ships with 9.1 and later). |

None of these files are committed. `work/` and `out/` are ignored by git.

## Setup

```sh
harness/fetch_gridz.sh          # Gridz CD image -> work/gridz15.img
harness/fetch_macos9.sh         # Mac OS 9.2.2 install CD -> work/os9/macos-922-uni.iso
harness/build_qemu.sh           # patched QEMU -> work/qemu/ (about 5 minutes)
```

**Install Mac OS 9** (one time, interactive over VNC). Create a 2 GB disk and boot the install CD:

```sh
work/qemu/bin/qemu-img create -f qcow2 work/os9/macos922.qcow2 2G
work/qemu/bin/qemu-system-ppc -M mac99,via=pmu -m 256 -g 800x600x32 -boot d \
  -prom-env 'auto-boot?=true' -prom-env 'vga-ndrv?=true' -device usb-kbd -device usb-mouse \
  -drive file=work/os9/macos922.qcow2,format=qcow2,if=none,id=hd -device ide-hd,drive=hd,bus=ide.0,unit=0 \
  -drive file=work/os9/macos-922-uni.iso,format=raw,if=none,id=cd,read-only=on -device ide-cd,drive=cd,bus=ide.1,unit=0 \
  -net none -display vnc=127.0.0.1:1
```

In the guest: Utilities → Drive Setup → Initialize the blank disk, then run Mac OS Install with the defaults, then Special → Shut Down. The whole install takes about 6 minutes.

**Install Gridz and save the start snapshot:**

```sh
python3 harness/gridz_harness.py prepare --os-disk harness/work/os9/macos922.qcow2
```

Over VNC (`:5901`): quit the Setup Assistant, drag `Gridz ƒ` from the Gridz CD to the hard disk, launch Gridz™, and register with a serial number from the download page (the committed capture used `4USJEXHM`). Quit Gridz with ⌘Q, leaving its icon selected in the Finder so ⌘O relaunches it, then press Enter in the terminal. `prepare` saves snapshot `start`, then runs `settle` (see below) and saves it again.

`prepare` writes `work/machine.qcow2`, an overlay on the OS disk, so the OS disk is never modified. Every `play` starts from a fresh copy of the overlay.

**Bigger displays (Gridz screen modes 5 and 6).** Gridz can't use a screen bigger than the Mac's, and Mac OS keeps 640×480 from `work/machine.qcow2`. `make_machine.py` builds a second machine with no one at VNC: it cold-boots that disk at a bigger size, picks the size from the Control Strip, selects the Gridz™ icon and saves its own `start` snapshot. Point any command at it with `GRIDZ_WORK`:

```sh
python3 harness/make_machine.py 800x600 --menu-y 334 --icon 150,145
python3 harness/make_machine.py 1024x768 --menu-y 346 --icon 164,162
python3 harness/make_machine.py 960x720 --menu-y 334 --icon 158,160
python3 harness/make_machine.py 640x480 --menu-y 306 --icon 140,130 --rtc-base 1998-01-01T09:00:00 --name 640x480-am
GRIDZ_WORK=harness/work-800x600 python3 harness/gridz_harness.py live --name mode5
```

`--inspect` stops with the resolution menu open and saves `menu.png`, to find `--menu-y`; leaving out `--icon` saves `desktop.png`, to find the icon. Stock QEMU offers Mac OS no 960×720 mode. `build_qemu.sh` adds one: `qemu-960x720.patch` marks 960×720 as supported in the display's EDID when QEMU runs with `-g 960x720`, and the script rewrites the 640×350 entry in QEMU's Mac display driver to 960×720. So `work-960x720` runs mode 6 at its real size. Older mode 6 captures ran on the 1024×768 machine, where Gridz centres its 960×720 window. `--rtc-base` sets the Mac's clock at boot. `work-640x480-am` starts at 9:00 AM, so the menu-bar clock shows AM times. `--name` names the work directory. Every machine built from a cold boot loads Gridz at code base `0x3e37dc40` (physical `0xa71fc40`), not at the original 640×480 machine's `0x3e2cdc40`.

## Recording

```sh
python3 harness/gridz_harness.py play harness/examples/new_game.json --name game1 --every 60 \
  --code-base 0x3e2cdc40 \
  --frame-pc code+0x5d7d0 --frame-pc code+0x887e0 --frame-pc code+0x814a4 --frame-pc code+0x81518 \
  --ret-hook Random=code+0xa2c88 --regions harness/examples/gridz_time_regions.json
python3 harness/gridz_harness.py replay game1 --name game1-replay
python3 harness/gridz_harness.py compare game1 game1-replay
```

`examples/new_game.json` presses ⌘O, clicks New Game, clicks OK on the player screen, and records 14,400 ticks (4 minutes of guest time). It takes about 3 minutes to run.

**Playing by hand.** `live` takes the same options as `play`, without the input script and `--ticks`, and records until told to stop. A client sends one JSON request per connection to `out/<name>/live.sock` and reads back one JSON line with the current tick and cursor:

| Request | Effect |
|---|---|
| `{"cmd": "run", "ticks": N}` | Runs N ticks, capturing as `play` does. |
| `{"cmd": "event", ...}` | Queues an input event (the fields of an input script event, without `tick`) for the next tick. |
| `{"cmd": "shot", "path": P}` | Saves the current screen to P. |
| `{"cmd": "state"}` | Returns the tick and cursor without running. |
| `{"cmd": "read", "addr": A, "size": N}` | Returns N bytes of guest virtual memory at A, in hex. |
| `{"cmd": "hmp", "line": L}` | Runs a QEMU monitor command, such as `gva2gpa 0x...`. |
| `{"cmd": "sample", "ms": N}` | Lets the guest run freely for N ms, stops it, and returns its registers, to find the app's TOC (r2) or a code address. The ticks that pass aren't counted, so a replay of the session no longer lines up after it. |
| `{"cmd": "stop"}` | Writes `inputs.json` with each event's tick, finishes the recording, and exits. |

Run `live` as a supervised service, because the session lives as long as the process. `replay` and `compare` work on a live recording as on any other.

**Changing hooks after the fact.** `replay` accepts `--frame-pc`, `--regions`, `--ticks`, and `--every`, which replace the recording's frame hooks, regions, and capture rate, and stop early. `--window FROM:TO[,FROM:TO...]` also saves every tick in those ranges, and `--window-hook ADDR` arms a `--frame-pc` only on those ticks, for code that runs too often to hook everywhere (its frame records then carry all 32 GPRs as `gprs`), and `--ret-hook NAME=ADDR` adds a return hook. `--dump-ram` saves physical RAM after the last tick, and `--memsave FROM:TO` saves guest logical memory through the MMU to `virt.bin` (unmapped pages read as zeros). Mac OS maps the heap page by page, so read objects by address from `virt.bin`, not `ram.bin`. A region may name the hooks it is read at (`"at": ["code+0x..."]`); with `"ret": true` it is read when that hooked call returns, with the registers the call had at entry (see `examples/gridz_whip_regions.json`). Hooks only stop and read the guest, so the replay still follows the recording. For example, this logs who called each `Random()` in the first 10,000 ticks of `game1`:

```sh
python3 harness/gridz_harness.py replay game1 --name rng-callers --ticks 10000 \
  --frame-pc code+0xa2c88 --regions harness/examples/random_callers_regions.json
```

**Starting on a later level.** Gridz has no level select, but a new game reads its level from `SavedGameFile+0x15c`, a 0-based short, the first time it calls `SavedGameFile::GetLastLevel` (code+0x48800, r3 = the saved game). `--poke code+0x48800:r3+0x15c=0011` writes 17 there on that call, so the new game opens on level 18. A poke runs once, at the first hit of its address; `run.json` keeps it, and `replay` repeats it at the same instruction, so the recording still replays exactly. A poke can also write a register (`code+0x32e20:r4=00000031` turns the first robot purchase into an Enslaver, type 0x31), and `PC#N:…` picks the Nth call instead of the first. Once every poke at an address has run, the harness removes that breakpoint unless another hook uses it, so a poke in a function that runs every frame costs nothing afterwards. Captures made with pokes say so in their README, because ordinary play can't reach those states.

## Determinism

QEMU runs with `-icount` (each instruction takes a fixed 32 ns of virtual time, independent of the host), and `play` runs under QEMU record/replay. A GDB watchpoint on the Ticks global stops the VM each time the 60 Hz tick counter changes. While the VM is stopped the harness captures state and injects that tick's input.

**A recording replays exactly.** Replaying `game1`'s log reproduces every screenshot, low-memory value, register, instruction count, frame hook, and Random result. `compare` checks this.

**Two fresh recordings of the same script do not match on Mac OS 9.** They drift apart within the first 10 seconds, even with no hooks set, probably because disk reads complete on host time. Record/replay logs those completions, which is why a replay matches its own recording. So treat one recording, not the input script, as the reference.

Stock QEMU needs three fixes for this, all in `qemu-deterministic-input.patch`:

- It drops input sent while the VM is paused. The patch queues that input instead.
- With `-icount sleep=off` under record/replay, it never delivers queued input or disk events to the guest. The patch delivers them.
- Recording from a snapshot saved outside record mode trips an assertion on the instruction counter. The patch adopts the snapshot's count.

The harness works around two more guest-side quirks:

- **Low memory lives at physical `0x4000`.** The CPU is often stopped in nanokernel code where logical page 0 is unmapped, so the harness reads low memory physically (`--lowmem-phys`).
- **An interrupt can cut short the step over a hook breakpoint.** The guest then returns to the hooked instruction and stops there again. The harness spots this (the step didn't end at pc + 4) and logs that call only once.
- **Mac OS 9 ignores USB input for about 5,000 ticks after loading a snapshot taken from a free-running VM.** `settle` steps the VM until a 10-pixel mouse probe moves the cursor, undoes the probe, and re-saves `start`. The settled snapshot accepts input from its first tick.

## Input scripts

An input script is JSON with `ticks` (how many to capture) and `events`. Each event fires on the tick (counted from 0 at the snapshot) given by `tick`:

| `type` | Fields | Effect |
|---|---|---|
| `move` | `dx`, `dy` | Relative mouse motion. Mac OS applies acceleration. |
| `mouse_to` | `x`, `y`, `max_step` | Steers the cursor to a screen point over the next ticks, reading the real position back from `MTemp`. |
| `button` | `down` | Mouse button down or up. |
| `key` | `key`, `hold_ms` | Press and release one QEMU key, such as `spc`, `ret`, `a`, or the combo `meta_l-o` (⌘O). |
| `type` | `text` | Types text, one key every 4 ticks. |

## Output (`out/<name>/`)

- `frames/NNNNNN.png`: the screen at each captured tick.
- `state.jsonl`: one record per captured tick, with `tick`, `guest_ticks`, `icount`, `mouse`, `button_down`, raw `lowmem`, `regs`, absolute `regions`, and `screen_sha1`.
- `frames.jsonl`: one record per `--frame-pc` hit, with `frame`, `tick`, `pc`, `lr` (return address), `r3`, and `regions`. Its `dt` field is the change in Ticks between hook hits, not the game's dt.
- `hooks.jsonl`: one record per `--ret-hook` call, with the result in `r3` and as a signed 16-bit `short`, plus `entry_r3`, `entry_r4`, `entry_r5` and `entry_lr` (the first three arguments and the return address at entry), and `entry_caller`, the return address one frame further up (the LR saved in the caller's caller's frame). For `Random`, `entry_lr` is code+0x13198 for every draw through `GetRandom`, and `entry_caller` names the function that called `GetRandom`. Regions marked `ret` add `regions`.
- `inputs_applied.jsonl`: the input sent on each tick, with its instruction count.
- `keys.jsonl`: every change of the guest's `KeyMap`, read on every tick: `tick`, `guest_ticks`, `icount`, `KeyMap`, and the Mac key codes that went `down` and `up`. Use it for when a key really changed. A `key` input is QEMU's `sendkey KEY HOLD`, which presses, waits HOLD, releases, then waits HOLD again before the next queued key event. So a key sent within one hold of the previous release reaches the guest late: in `enslaver-1` the ↑ sent at 16032 goes down at 16933, 1203 ticks after the first release at 15730. Captures recorded before the harness logged keys got `keys.jsonl` from a replay of their recording; `play-1` and `enslaver-1` also have `polls.jsonl`, every `ChangeTime`, `DoClick`, `KeyboardSnapShot` (code+0x14490) and `CopyKeys` (code+0x147b0) hit in instruction order, with r3, r4 and lr.
- `replay.bin`: QEMU's replay log. `qemu_args.json` holds the exact command line, and `run.json` holds the settings.

Other `play` options: `--every N` captures every Nth tick, `--no-screens` skips screenshots, and `--dump-ram` saves guest RAM at the end for `locate --ram`.

`compare A B` compares the ticks both runs captured, so runs with different `--every` or `--window` can be compared. Its `frames.jsonl`/`hooks.jsonl` check only means something when both runs used the same hooks.

## Which pass each screenshot shows (`captures/*/passes.jsonl`)

Each pass reaches the screen through several copies, at different times. `DuplicateToWindow` (code+0x54390) copies the 3D view to rect (154, 0, 478, 640) and the radar to (25, 288, 153, 416). The Console's pieces (the scanner ball at (39, 524, 139, 624), the five gauges, the energy bars, and the tool icons) are each copied straight to the screen device by `OffScreen::CopyTo(GrafPtr, s, Rect*, s)` (code+0x50c60) with a null port, which copies through `GetCurrentScreenDevice` if a global flag and the Thing's visibility check allow it. The ball's copy runs right after `DrawInsideRobot`, before that pass's view copy. So one screenshot can show the Console, the view and the radar from different passes.

Each capture except `digits-1` and `gauges-1`, whose recordings are gone, has a `passes.jsonl` with one row per `frames/T.png`. It comes from a replay of the capture's recording with ChangeTime and every window copy hooked (`examples/gridz_window_blit_regions.json`); every screenshot in that replay matched the capture's byte for byte.

- `tick`, `icount`: the screenshot.
- `blits`: the last window copy to each rect before the screenshot, in order: `fn`, `rect` (top, left, bottom, right), `src` (the offscreen's GrafPort), `tick`, `icount`, and `pass`, the ChangeTime it followed (`tick`, `guest_ticks` as the game's `now`, `dt`, `icount`).
- `console`: the last null-port `CopyTo` to each Console rect before the screenshot, in order: `rect`, `src` (the OffScreen), `tick`, `icount`, and `pass` (the ChangeTime tick it followed). It logs entry to `CopyTo`, so a copy the visibility check skips would still appear.
  In `selection-3` and `bullet-seeds-1`, `blits` also holds these copies, as `fn` `OffScreen::CopyTo(GrafPtr,s,Rect*,s)` with the same fields as the window copies (`pass` included), and `blits` is in instruction order.
- `pass`: the pass of the last `DuplicateToWindow`.
- `next_pass_started`: present when a later ChangeTime had already run but its copies hadn't reached the window yet.
- `render_return`: the last return from `HalfScene::Render` (code+0x4fd0) before the screenshot.

## Hooks

Addresses are offsets into PEF section 0 (code), as the decompile gives them (Ghidra address − 0x10000000). `--code-base` turns `code+0x…` into a guest virtual address. Region addresses can be absolute or relative to a register at the stop, such as `r2+0x537c` (r2 is the app's TOC inside its own code). Register-relative regions are only read at hook stops. A region `{"fpr": N}` reads floating-point register fN as an 8-byte double. A region with `"deref": [o1, o2, …]` follows a pointer chain: it reads the word at the address and adds `o1`, then reads the word there and adds `o2`, and so on. An offset can be `rN*S`, register rN times S, to index an array: `{"addr": "r3+0x14", "deref": ["r4*4", "0"]}` reads item r4 of the word array that `r3+0x14` points to. A region that can't be read at a stop is logged as `null`.

| Hook | Offset | What it logs |
|---|---|---|
| `Controller::ChangeTime(now)` | `code+0x5d7d0` | r3 = `now`. `lastTime` and `dt` regions still hold the **previous** frame's values at entry, so this frame's dt is `now − lastTime` (0 on the first frame). |
| `Random` glue | `code+0xa2c88` | Each result. |
| `Area::MakeAreas` | `code+0x887e0` | `worldPerTile` when the collision grid is built. |
| `InitNewBoard` → `SetMapSize` call | `code+0x814a4` | |
| `InitNewBoard` → `SetWorldPerTile(6.0)` call | `code+0x81518` | |
| `Thing::Camera_Thing(camera, T)` | `code+0x1720` | Runs once per Thing inside the camera's box each frame. With `examples/gridz_camera_regions.json`, logs `camera`, the camera object's 0x78 bytes from `+0x64` (position at `+0x64`, box `+0xa0`–`+0xdc`), and the woken Thing's position (`r4pos`) and flags (`r4flags`, `+0x24`). |

Both example region files also log Gridz's sound settings:

| Region | Address | Value throughout `play-1` |
|---|---|---|
| `soundSystem` | `r2+0x5354`, the global at `0x100b7724` | non-null (`0x0dbaf6d0`). Gridz draws extra random numbers for robot voice lines only when it is non-null. |
| `soundSystemBytes12` | `*soundSystem + 0x12`, 4 bytes | `01 01 01 01` |
| `soundMode` | GDCPrefs (global `0x100b76b8`, `r2+0x52e8`) `→ +0x4e` handle `→ *` `+ 0x230`, 2 bytes | `01 02`: sound on (`+0x230`), music mode 2 (`+0x231`) |
| `effectVolume` | the same prefs record, `+0x252` | 4 |

**Finding the code base.** The code base is a virtual address, and it changes if the snapshot is re-made. Run `play --dump-ram`, then `locate --ram out/<name>/ram.bin "<Gridz™ data fork>"` to find the code's physical address. With Gridz running, translate a sampled `NIP` from the QEMU monitor (`info registers`, then `gva2gpa <NIP>`): when the physical result falls inside the code, code base = NIP − (physical − physical base). For the committed snapshot, the physical base is `0xaa7fc40` and the virtual base is `0x3e2cdc40`.

A breakpoint costs a few round trips per hit. Hook code that runs about once per frame, not an inner loop.

## Emulated speed

At `--icount-shift 5` the guest runs about 31 million instructions per second. Gridz then gets about 9 frames per second: in-game dt is mostly 6 or 7 ticks. A 1998 G3 Mac was several times faster, so it probably ran mostly 1–2 tick frames. `--icount-shift` (set at `prepare`) changes the emulated speed. The clone should take its `now` sequence from the capture either way.

The emulated machine has no audio device, but Gridz still creates its sound system object (`0x100b7724` is non-null) and keeps sound switched on in its preferences, so the robot voice-line random draws happen. QEMU's `mac99` offers no audio device Mac OS 9 has a driver for. The Mac's own sound chip exists only in the unmerged "screamer" QEMU fork, and `usb-audio` is untested.
