# Capture: digits-1's poked texts, re-recorded with click and blit logs

The same inputs and the same 14 pokes as `digits-1` (see its README for what each poke shows), recorded again so the clone can be checked against the whole run, not only the texts. **It is a different playthrough from digits-1.** Gridz is not deterministic across fresh recordings of the same inputs, so this one draws 665 Random numbers and reaches the summary at tick 14507, while digits-1 shows the summary by tick 13110. digits-1 stays unchanged.

A first attempt (`play` with every-30th-tick frames) drifted so far that the hackers never cleared the level and the summary pokes never ran. This capture comes from an earlier fresh recording of the same inputs that did win (`digits1-rand`), replayed with frames and logs. The replay matched that recording's Random results and pokes.

Code base `0x3e2cdc40`, 640×480. The pokes ran at these ticks:

| Tick | Poke | Shows |
|---|---|---|
| 9164 | `code+0x41088:r5` | "Level 1234567890" |
| 9604, 10658 | `code+0x77e80#1`, `#2:r4` | token count "1234567890" |
| 10657 | `code+0x29c30#3:…>0x184=0005` | 5 tokens |
| 10846, 12168 | `code+0x32e20#1:r4=32`, `#2:r4=36` | the two purchases become hackers 1 and 5 |
| 11995 | `code+0x29c30#5:…>0x186=0001`, `code+0x77e98:r5`, `r6` | "2345 + 67890" |
| 14507 | `code+0x3f5e8:r0`, `code+0x3f610:r5`, `r6` | the summary's Tokens Collected line |
| 14543 | `code+0x3f6d4:r4` | Total Tokens |
| 14575 | `code+0x3f78c:r4` | Percent of Gridz Owned "98765" |

## Files

- `frames/TICK.png`: every 30th tick, plus every tick in 9590–9700 (the level label and first token count), 11990–12060 (the "N + M" form) and 14490–14700 (the summary). PNG8, lossless.
- `clicks.jsonl`: play-1's click-path format: one `ChangeTime` record per pass (`dt`, `lastTime`, `gameMouse`, `gameClickFlags`, `gameTool`, `cursorPos`, `randCaller` and the rest) plus every `DoClick`, `CheckState`, `CursorMoveBy`, `PlayerMakeRobot`, `Board::PlantPost`, `StartDrag` and `EndDrag` hit, in instruction order. From `examples/gridz_digits_regions.json`.
- `camera.jsonl`: one row per ChangeTime (`tick`, `icount`, `now`, `lastTime`); the camera is not logged (null).
- `hooks.jsonl`: Random returns with `entry_caller`, the `Render` returns, and the pokes.
- `passes.jsonl`: for each screenshot inside the every-tick windows, the game pass whose window blit (`DuplicateToWindow`, the `CopyTo` overloads and the scan-line copies) landed last before it, as in selection-3. Screenshots outside the windows have no row.
- `inputs.json`, `inputs_applied.jsonl`: from the recording. `keys.jsonl`, `run.json` (with the pokes), `qemu_args.json`, `state.jsonl`: from the replay.
