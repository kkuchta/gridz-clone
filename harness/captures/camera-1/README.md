# Capture: camera wake-up, level 1, no player input

This capture uses the same script as `new-game-1` (`examples/new_game.json`), with `Camera_Thing` (code+0x1720) hooked as well as `ChangeTime` and `Random`. It is a separate recording, so its tick numbers differ slightly from `new-game-1`'s (see "Determinism" in `../../README.md`).

`camera.jsonl` has one record per `ChangeTime` call:

- `now` (the frame's time) and `lastTime`.
- `camera`: the `PGCamera` object's pointer; its position (`+0x64`); its box offset (`+0xa0`); its local box lo and hi (`+0xac`, `+0xb8`); and the world box min and max (`+0xc4`, `+0xd0`).
- `woken`: every `Camera_Thing(camera, T)` call in that frame's collision pass, as the Thing's pointer and position (`+0x64`). Each Thing appears once per frame.

It assumes `Camera_Thing` takes the camera in r3 and the Thing in r4. That fits the data: r3 is the same object on every call, and its position is the camera's.

What it shows:

- **The camera never moves without input.** It sits at (39, 11, 51) for the whole game, and the box offset is applied unrotated.
- **The camera's box is ±100 units, not ±25.** It is centred 50 units in front of the camera (offset (0, 0, −50)), so in world space it runs from (−61, −39, −99) to (139, 61, 101). That covers the whole level-1 board, whose Things lie between 0 and about 48 on x and z.
- **So every Thing is woken on every frame,** including robots that move across the board, such as one going from (6, 0, 18) to (30, 0, 12). No robot leaves the camera's range on this board.
- **Robots don't freeze outside the camera's box.** A second recording (`out/flags1`, same script, `r4flags` region in `examples/gridz_camera_regions.json`) read bytes `+0x24`–`+0x2b` of every woken Thing during play. All 4 Things that moved have `+0x28` = 1, the always-update flag that `SetAlwaysUpdates` sets and that `Thing::UpdateThing` checks alongside the camera's `+0x26`. For example, the robot at 0xdf40ab0 reads `00 00 01 01 01 01 00 00`. Static Things on the board, such as the ones sitting exactly on tile corners (likely posts), have `+0x28` = 0. This reading rests on the decompile's account of `UpdateThing`. No robot was observed actually leaving the box, because the box covers the whole board.
- **Gridz has a sound system object** (`0x100b7724` = `0x0dbaf6d0`, never null), even though the emulated Mac has no audio device. So the guide-sound random draws do happen. Gridz's own sound setting is on (see "Hooks" in `../../README.md`).

The hook logs here come from a `replay` of the recording, which matches its screens and state. The replay ran with the fix that logs a hooked call once when an interrupt re-runs its first instruction.
