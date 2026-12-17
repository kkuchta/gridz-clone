# Capture: where PieceSprite::AddToScene puts player 1's home eyes and tower (play-1)

A `replay` of `play1` with hooks at `PieceSprite::AddToScene` entry (code+0x89e40, Thing = r3) and at code+0x89f50 (0x10089f50), the instruction after the screen point is finished, with ChangeTime as well. `replay play1 --every 30 --window 12890:13000 --regions examples/gridz_addtoscene_regions.json --frame-pc code+0x5d7d0 --frame-pc code+0x89e40 --frame-pc code+0x89f50`.

## How AddToScene places a piece

At 0x10089f50, r31 is the Thing and f31 is `GetScale(this+0x84)`. The local Point at r1+0x40 starts as a base point that the scene's slot 0x44 fills in, which is (h 320, v 0) here. Then:

```
x = trunc(this[+0x7c] * TOC[+0x5394] / scale)   // TOC+0x5394 = 64.0, stored at r1+0x5c
y = trunc(this[+0x80] * TOC[+0x5390] / scale)   // TOC+0x5390 = -64.0, stored at r1+0x64
point.h += x;  point.v += y
```

`fctiwz` truncates toward zero, and the divide is single precision (`fdivs`). The piece is skipped when the scale is ≤ the float at `[TOC−0x6fc4]+4`. AddToScene doesn't call `Project`. The +0x7c..+0x84 it reads is the Thing's position minus the camera's, set before AddToScene runs.

## Findings at 13200–13300 and 16400–16450

**AddToScene ran for both the eyes (0xe120340) and the tower (0xe120160) on every pass,** and each time it reached the screen point. Both get the same scale. The eyes' point is exactly 60 px above the tower's, which is 3 world units × 64 / 3.2:

| Pass (tick) | Thing | Position | +0x7c, +0x80, +0x84 | Scale | x, y | Point (h, v) |
|---|---|---|---|---|---|---|
| 13263, 13282 | tower | (39, 0, 39) | (2.4, −11, −9.6) | 3.2 | 48, 220 | (368, 220) |
| 13263, 13282 | eyes | (39, 3, 39) | (2.4, −8, −9.6) | 3.2 | 48, 160 | (368, 160) |
| 16433 | tower | (39, 0, 39) | (0, −11, −10.8) | 3.6 | 0, 195 | (320, 195) |
| 16433 | eyes | (39, 3, 39) | (0, −8, −10.8) | 3.6 | 0, 142 | (320, 142) |

The scale is −(+0x84)/3. The camera is at (36.6, 11, 48.6) at 13290 and (39, 11, 49.8) at 16433. The eyes' 10 px and 16 px offset, and their larger size, must therefore come after this point: from the image's own offset (slot 0x28 on the image, `GetOffset`, into r1+0x46/+0x44), or from how the scene scales the image by `scale`.

## Post plants at 12899 and 12986

Both plants are `Board::PlantPost(5, 5, player 1, 10)`, the same post. **No post appears at that corner in any screenshot from 12890 to 13000.** Post (5, 5) is world (30, 0, 30), which projects to scene point (252, 114), a grid crossing that stays empty. The screen changes only in bursts of about four ticks, finishing at 12900, 12923, 12946, 12966, and 12987, just after each ChangeTime pass draws. This replay doesn't log PlantPost's return value.

## Files

- `addtoscene.jsonl`: ChangeTime rows (`now`), and for the eyes and tower, an `AddToScene` row at entry followed by a `point` row. The point row has `pos`, `camPoint` (+0x7c..+0x84), `scale` (f31), `x` and `y` (the two ints), `screenH` and `screenV` (the final Point), and `factors` (TOC+0x5390, +0x5394). It covers ticks 13200–13300 and 16400–16450.
- `frames/`: a screenshot at every tick from 12890 to 13000. `state.jsonl` holds the matching state records.
- `run.json`, `qemu_args.json`: as in the other captures.
