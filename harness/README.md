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

Gridz has no fixed tick: each pass of its event loop advances the world by however many ticks passed since the previous pass (often 0, 1, or 2). Energy income per frame is sqrt(k·dt), so the clone has to replay the same dt sequence. Capture that sequence like this:

1. Run `python3 harness/gridz_harness.py locate "<path to the Gridz™ data fork>"` with Gridz running in the `start` snapshot. It prints where the PEF code section sits in guest RAM. The data fork can be extracted from the CD image with `7z x`.
2. Add the offset of the update function (from `docs/decompile/`) to that base, and pass the sum as `--frame-pc 0x...`.

`frames.jsonl` then holds each frame's `dt`. The dt sequence belongs to this emulated machine, whose speed `--icount-shift` sets, so the clone should take dt from the capture rather than from its own clock.

`RndSeed` (`0x156`) in low memory is the system's seed. `Random()` uses QuickDraw's `randSeed` in the app's QuickDraw globals, and its address is still unknown. Once it's found, add it as a region and capture with `--frame-pc`. The first record then shows the seed at launch, which settles whether it starts at 1.

A breakpoint costs one round trip per hit. Put `--frame-pc` on code that runs once per frame, not inside an inner loop.
