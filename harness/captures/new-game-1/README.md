# Capture: new game, level 1, no player input

Recorded with `examples/new_game.json` and the hook command in `../../README.md` (code base `0x3e2cdc40`). Gridz 1.5.1 runs on Mac OS 9.2.2 in QEMU `mac99` at `-icount shift=5`, with a 640×480 screen. The script presses ⌘O at tick 5, clicks New Game at tick 2500, and clicks OK on the player screen at tick 4900. The board appears at about tick 10,300, and the capture ends at tick 14,400. Ticks are counted from the `start` snapshot.

The screenshots are every 60th tick, a selection of the full run:

| Tick | Screen |
|---|---|
| 2400 | Main menu |
| 4740 | Player setup |
| 8940 | Toolbots loading screen |
| 12000 | Level 1, early |
| 14340 | Level 1, about 70 seconds in, with the opponent's territory growing on the minimap |

What the hooks found:

- **Random() starts from seed 1.** The first results are 16807, 15089, −21287, 3114, −18558, −9528, −28968, 2558, 12099, 1101: the first two come on the title screen, and the rest follow in order. `hooks.jsonl` has all 403 calls, each with the frame it ran in.
- **Frames are slow on this emulated machine.** During play, `now − lastTime` is mostly 6 or 7 ticks, for example 101987, 101994, 102001, 102009, 102016, 102022. ChangeTime ran 1,232 times, starting at tick 1237 on the title screen, and every call has a later `now` than the one before.
- **The collision grid is built twice for the first board.** At tick 5492, `MakeAreas` runs from `InitNewBoard`'s `SetMapSize` call with `worldPerTile` = 25.0, left over from the title screen. Then `SetWorldPerTile(6.0)` runs, and at tick 5493 `MakeAreas` runs again, from the same return address in `Ground::SetMapSize` (code+0x7da4c), with `worldPerTile` = 6.0. So the 25.0-sized grid is replaced before play starts. The decompile thread traced the second call to `Ground::LoadMap`, which calls `SetMapSize` itself after `InitDefaultMap`, so every board plays on 24-unit cells.

The hook logs here come from a `replay` of the recording, which matches its screens and state. The replay ran with the fix that logs a hooked call once when an interrupt re-runs its first instruction.
