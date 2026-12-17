# Capture: camera wake-up, level 1, no player input

This capture uses the same script as `new-game-1` (`examples/new_game.json`), with `Camera_Thing` (code+0x1720) hooked as well as `ChangeTime` and `Random`. It is a separate recording, so its tick numbers differ slightly from `new-game-1`'s (see "Determinism" in `../../README.md`).

`camera.jsonl` has one record per `ChangeTime` call:

- `now` (the frame's time) and `lastTime`.
- `camera`: the `PGCamera` object's pointer; its position (`+0x64`); its box offset (`+0xa0`); its local box lo and hi (`+0xac`, `+0xb8`); and the world box min and max (`+0xc4`, `+0xd0`).
- `woken`: every `Camera_Thing(camera, T)` call in that frame's collision pass, as the Thing's pointer and position (`+0x64`). A Thing occasionally appears twice in one frame.

It assumes `Camera_Thing` takes the camera in r3 and the Thing in r4. That fits the data: r3 is the same object on every call, and its position is the camera's.

What it shows:

- **The camera never moves without input.** It sits at (39, 11, 51) for the whole game, and the box offset is applied unrotated.
- **The camera's box is ±100 units, not ±25.** It is centred 50 units in front of the camera (offset (0, 0, −50)), so in world space it runs from (−61, −39, −99) to (139, 61, 101). That covers the whole level-1 board, whose Things lie between 0 and about 48 on x and z.
- **So every Thing is woken on every frame,** including robots that move across the board, such as one going from (6, 0, 18) to (30, 0, 12). No robot can leave the camera's range on this board, so this capture can't confirm or rule out the freeze. Testing it needs a board that reaches past the box, more than about 140 units (23 tiles) from the origin with this camera position, or a camera moved well away from the robots.
- **Gridz has a sound system object** (`0x100b7724` = `0x0dbaf6d0`, never null), even though the emulated Mac has no audio device. So the guide-sound random draws do happen. Where Gridz keeps its own sound on/off setting hasn't been found.
