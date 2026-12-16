# Gridz reference harness

This harness runs the original Gridz 1.5.1 in QEMU's PowerMac (`mac99`) under Mac OS 9. It plays a recorded input script and captures every 60 Hz tick: a screenshot, Mac OS low memory (Ticks, mouse, button, KeyMap, RndSeed), CPU registers, and any memory regions you name. With `--frame-pc` it also logs every pass of the game's update loop with its tick delta. The JS clone checks itself against these captures.

Gridz 1.5.1 is a PowerPC Carbon app: a PEF binary that imports only CarbonLib. Mini vMac and Basilisk II emulate 68k Macs and can't run it, so the harness uses QEMU.

## What you need to provide

| Item | Source | License |
|---|---|---|
| QEMU 10.0.13, patched | `build_qemu.sh` downloads and builds it | GPLv2. The firmware is OpenBIOS (GPL), bundled with QEMU. **No Apple ROM is needed**: Mac OS 9 loads its own "Mac OS ROM" file from the System Folder. |
| Gridz 1.5 CD image | `fetch_gridz.sh` downloads `gridz15.img_.zip` from [Macintosh Repository](https://www.macintoshrepository.org/4710-gridz) and checks its SHA-1 | Freeware/donationware from Green Dragon Creations. Serial numbers are listed on that page. Not committed. |
| **A bootable Mac OS 9 disk image** | **You.** Install Mac OS 9.1 to 9.2.2 (these ship CarbonLib, which Gridz requires) onto a disk image QEMU can read, from install media you're licensed to use. | Apple copyright. It isn't redistributable, so the harness doesn't download it. |

Nothing Apple-owned is in this repository or was used to build it.

## Why the run is exact

QEMU runs with `-icount` (each instruction takes a fixed virtual time, with no host timing), and `play` runs under QEMU record/replay. A GDB watchpoint on the low-memory global Ticks (`0x16A`) stops the VM each time the tick counter changes. While the VM is stopped the harness captures state and injects that tick's input, so every input lands at the same instruction count on every run.

Stock QEMU needs two fixes for this, both in `qemu-deterministic-input.patch`:

- It drops input sent while the VM is paused. The patch queues that input instead.
- With `-icount sleep=off` under record/replay, it never delivers queued input or disk events to the guest. The patch delivers them.

Playing the same script twice gives identical captures, and replaying the log reproduces them exactly, frame logs included. This was verified on a synthetic guest (OpenBIOS running a Forth loop that stores to Ticks and echoes keys). **Gridz itself hasn't been run yet**, because that needs a Mac OS 9 disk.

## Use

```sh
harness/fetch_gridz.sh          # Gridz CD image -> harness/work/gridz15.img
harness/build_qemu.sh           # patched QEMU -> harness/work/qemu/ (about 5 minutes)
pip install --user machfs       # optional, only for inspecting HFS images

# Boot your Mac OS 9 disk with the Gridz CD attached. Connect a VNC client to :5901,
# install Gridz from the CD, enter a serial number, and stop at the screen where
# recordings should start. Press Enter in the terminal to save snapshot "start".
python3 harness/gridz_harness.py prepare --os-disk /path/to/macos9.img

# Play a script from the snapshot and capture each tick.
python3 harness/gridz_harness.py play harness/examples/click_and_type.json --name run1

# Re-run its replay log, then compare the two runs tick by tick.
python3 harness/gridz_harness.py replay run1 --name run1-replay
python3 harness/gridz_harness.py compare run1 run1-replay
```

`prepare` writes `work/machine.qcow2`, an overlay on your disk, so your disk image is never modified. Every `play` starts from a fresh copy of it.

## Input scripts

An input script is JSON with `ticks` (how many to capture) and `events`. Each event fires on the tick (counted from 0 at the snapshot) given by `tick`:

| `type` | Fields | Effect |
|---|---|---|
| `move` | `dx`, `dy` | Relative mouse motion. Mac OS applies acceleration. |
| `mouse_to` | `x`, `y`, `max_step` | Steers the cursor to a screen point over the next ticks, reading the real position back from `MTemp`. |
| `button` | `down` | Mouse button down or up. |
| `key` | `key`, `hold_ms` | Press and release one QEMU key, such as `spc`, `ret`, `a`, or the combo `meta_l-q` (Command-Q). |
| `type` | `text` | Types text, one key every 4 ticks. |

## Output (`harness/out/<name>/`)

- `frames/NNNNNN.png`: the screen at each captured tick.
- `state.jsonl`: one record per captured tick, with `tick`, `guest_ticks`, `icount`, `mouse`, `button_down`, raw `lowmem`, `regs`, `regions`, and `screen_sha1`.
- `frames.jsonl`: written with `--frame-pc`. Each record is one game-loop pass, with `frame`, `guest_ticks`, `dt` (ticks since the previous pass), `icount`, and `regions`.
- `inputs_applied.jsonl`: the input actually sent on each tick, with its instruction count.
- `replay.bin`: QEMU's replay log. `qemu_args.json` holds the exact command line, and `run.json` holds the settings.

Useful options for `play`: `--every N` captures every Nth tick, `--no-screens` skips screenshots, and `--regions regions.json` captures named memory ranges (`{"score": {"addr": "0x1234", "size": 4}}`).

## Per-frame tick deltas and the RNG

Gridz has no fixed tick: each pass of its event loop advances the world by however many ticks passed since the previous pass (often 0, 1, or 2). Energy income per frame is sqrt(k·dt), so the clone has to replay the same per-frame time sequence. Random() also has to match call by call. The decompile thread gave these addresses as offsets into PEF section 0 (code); Ghidra address = 0x10000000 + offset.

| Hook | Offset | What it logs |
|---|---|---|
| `Controller::ChangeTime(now)` | `code+0x5d7d0` | Runs once per frame. r3 = `now` (TickCount). Logged as `r3` in `frames.jsonl`. |
| `Random` glue | `code+0xa2c88` | Each call's result, r3 at the caller's return address, in `hooks.jsonl` (`short` is the signed 16-bit value). |
| dt, lastTime | `r2+0x668c`, `r2+0x6690` | r2 is the app's TOC (data section + 0x8000) while stopped in ChangeTime. At entry these still hold the **previous** frame's values. |

Steps:

1. With Gridz running in the `start` snapshot, run `python3 harness/gridz_harness.py locate "<path to the Gridz™ data fork>"` to print the code section's base in guest RAM. The data fork can be extracted from the CD image with `7z x`.
2. Play with the hooks:

```sh
python3 harness/gridz_harness.py play script.json --name rng \
  --code-base 0x<base> --frame-pc code+0x5d7d0 --ret-hook Random=code+0xa2c88 \
  --regions harness/examples/gridz_time_regions.json
```

The current frame's dt is `r3 − lastTime` from the same `frames.jsonl` record. The exception is the first frame: lastTime is 0 there, and the game leaves dt at 0. The game writes the current dt at `code+0x5d80c`, and the `dt` region at entry still shows the previous frame's dt. `frames.jsonl`'s own `dt` field is the change in the Ticks global between hook hits; it is not the game's dt.

If `randSeed` starts at 1, the first five Random results are 16807, 15089, −21287, 3114, −18558 (`re/reference/gridz.mjs` `qdRandom()` generates the rest). Robot guide sounds draw `GetRandom(10)` only when sound is available, so record the game's sound setting with each capture.

The frame sequence belongs to this emulated machine, whose speed `--icount-shift` sets, so the clone should take `now` from the capture rather than from its own clock.

Region addresses can be absolute (`0x904`) or relative to a register at the stop (`r2+0x668c`). Register-relative addresses only make sense in `frames.jsonl`, where the stop is inside the game's own code.

A breakpoint costs a few round trips per hit. Hook code that runs about once per frame, not inside an inner loop.
