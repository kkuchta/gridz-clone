# Capture: a drag selection over two frozen builders, then an unselect click

A live recording of a new level-1 game. Player 1 buys two builders, picks the Select tool, drags a box over the home tile, and then clicks empty board. Every tick from 11495 to 11720 is saved.

**This capture changes the game with three pokes,** kept in `run.json` under `pokes`:

| Poke | Effect |
|---|---|
| `--poke 'code+0x3b2c0#700:r3+0x30a>0x14>0x0>0x14e=00001000'` | Player 1's energy becomes 4096 (tick 10795), so both purchases go through. |
| `--poke 'code+0x32e20#1:0x3e332e70=4e800020'` | At the first `PlayerMakeRobot` (tick 11281), code+0x65230 (`RobotWorkerController::PrivateChange`) becomes `blr`. No robot worker changes state, so the builders stay on the home tile instead of walking off. |
| `--poke 'code+0x29c30#9:0x3e332e70=93e1fffc'` | At the 9th `DoClick` (tick 11719, after the window) the original instruction comes back. |

The game object is 0xdbaea40 and the code base is 0x3e2cdc40.

## Files

- `frames/TICK.png`: every tick from 11495 to 11720, PNG8 (lossless for these frames).
- `passes.jsonl`: for each frame, the game pass whose window blit is the last one before the screenshot.
- `selection.jsonl`: in instruction order, `ChangeTime`; every `PieceSprite::AddToScene` (code+0x89e40) with `thing` and `selFlag`, the 2-byte read at Thing+0x14a; and every `OffScreen::CopyTo` whose source image is `PieceSelector.PICR`, `RectSelection.PICR` or `SelectionButton.PICR`, with `this`, `dest`, the arguments and the rects at r6, r7 and r8.
- `ball-inside.jsonl`: the scanner ball's draws: `DrawInsideRobot` (code+0xd690, ball frame +0x16c and scale +0x170), its `CopyTo` call and the copies into the ball's port.
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording.

## Timeline

| Tick | Input |
|---|---|
| 11198, 11258 | Click the builder (160,172), then the home tile (320,345): the first builder. |
| 11350, 11412 | The same again: the second builder. |
| 11478 | Click the Select tool (96,172). |
| 11502 | Press at (215,250). The cursor moves to (430,405), at most 30 px a tick. |
| 11525 | Release. |
| 11683 | Click empty board at (560,450). |

## What it shows

- **`PieceSelector.PICR` is drawn five times,** at 11500, 11509, 11517, 11526 and 11536, always from the same rect (168, 302, 217, 370 in QuickDraw order). `SelectionButton.PICR` is drawn about every 8 ticks through the whole window.
- **Thing+0x14a isn't a selection flag.** Pieces that can't be selected carry values such as 0x5d, 0xdf and 0xff there. On builder 0xe128940 the 0x0100 bit is already set at 11500, before the press, and clears at 11545, 20 ticks after the release; the other builder, 0xe127930, never has it. The same bit cleared 10 ticks after the release in an earlier run of these inputs with the builders unfrozen.
- **The screenshots show no selection ring or highlight** on either builder after the drag. This capture doesn't establish which robots the drag selected; the selection state lives somewhere these hooks don't read.
