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

- **The drag never selected anything, because the game handled it after the button was up.** Gridz runs each click about 25–30 ticks after it happens: the Select-tool click (11478) reaches `DoClick` (code+0x29c30) at 11506, and the press at 11502 at 11532, after the release at 11525. A replay with the selector's hooks (`UIPGSelector`, the cursor's controller at 0xdf41660) shows rectangle mode starting at 11540 (+0xe8 = 1, +0xf7 = 1), `UnselectPieces` emptying the selected list at +0xf8 (count 2 → 0; `PieceSprite::UnselectPiece` runs twice, both on 0xe128940), and one `HandleDragRect(1)` at 11541. `ShowSelectionRect`, `CheckForAnotherSelection` and `SelectPiece` never run. [`selection-2`](../selection-2/) holds the press long enough and selects both builders.
- **The select flag is the byte at +0x14a** (`PieceSprite::SetSelect`, code+0x8a0f0); `selFlag` here reads two bytes, so 0x01xx means selected and the low byte is +0x14b. Builder 0xe128940 was selected by its purchase and stays selected until 11545. `PieceSelector.PICR`, the ring under it, is drawn at 11500, 11509, 11517, 11526 and 11536, always from the same rect (168, 302, 217, 370 in QuickDraw order); frame 11500 shows the ring and 11560 doesn't.
