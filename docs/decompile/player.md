# Human piece and camera

The human's piece slides across the board without turning, and the camera sits 5 units above it in the same frame. The arrow keys move the piece a fixed distance per frame, whatever the frame's `dt`. Shift and Caps Lock each double that distance. `LimitMotion` then clamps the piece to the board, with extra room in z. No key turns the piece or the camera in single-player play, so the camera's heading stays 0 for the whole game.

This page covers the per-frame order, the move rates, the clamp, the first-frame placement, and the camera. Unless marked otherwise, every value was read from the disassembly.

## The piece's controller runs four steps each frame

`NewPlayer` @ `0x10030ff0` creates the piece as a `PlayerPieceSprite` (type 0x13), with `SetAlwaysUpdates(1)` and a `UIPGController` (`UIPGController` → `UI3DController` → `UISpinController` → `Controller`). `UIPGController::PrivateChange` @ `0x10077930`:

```text
before = piece.position
if --countdown(+0xb6) < 1:            // starts at 2, so the first update skips this
    countdown = 0
    UI3DController::PrivateChange      // turn (disabled), then move
if piece.position == before: CheckAutoScroll      // dead, see below
CheckDisplayKeys                       // display toggles only
if piece.IsInGame(): CheckEnergy (slot 0x48)      // energy, see gridz-reference.md
else: clear the energy and percent displays
LimitMotion(piece)
```

`UI3DController::PrivateChange` @ `0x10073680` calls `UISpinController::PrivateChange`, then `ComputeMoveRates` (slot 0x40), then `MoveBy(dx, dy, dz, 0)`.

## The piece never turns

`UISpinController::PrivateChange` @ `0x10076310` would turn the piece with the keypad keys, but only for axes whose enable flags `+0x76`, `+0x77`, and `+0x78` are set. `UI3DController`'s constructor @ `0x10073540` clears all three, and nothing else writes those offsets. So `RotateBy(0, 0, 0)` runs every frame, and the piece keeps the rotation (0, 0, 0) it was built with. No Left/Right turn handler exists for the human. ← and → slide the piece in x (below).

The harness confirms this: in `camera-1`, the camera's box offset stays unrotated at (0, 0, −50) for the whole game. Robot steering that reads the camera's heading (`DoTurnToDirection` in [robots.md](robots.md)) therefore always sees 0 in single-player play.

## The arrows move the piece a fixed amount per frame

`ComputeMoveRates(piece, &dx, &dy, &dz)` @ `0x10073740` reads `GetCurrentKeyboardSnapShot()` (KeyMap byte `k >> 3`, bit `k & 7`):

```text
dx = dy = dz = 0.0
rx = 0.3; ry = 1.0; rz = 0.3                 // +0x7a, +0x7e, +0x82, set by UIPGController's constructor
if Shift (key 0x38):     rx *= 2; ry *= 2; rz *= 2        // fmuls, float32
if Caps Lock (key 0x39): rx *= 2; ry *= 2; rz *= 2        // both together: ×4
if key[ctl[0xe]] (→):  dx = rx   else if key[ctl[0xa]] (←): dx = -rx
if +0x87:  (never set; the piece has no vertical move)
           if key 0x0c: dy = ry   else if key 0x07: dy = -ry
if key[ctl[0xc]] (↓):  dz = rz   else if key[ctl[0xb]] (↑): dz = -rz
dx *= 4.0; dy *= 4.0; dz *= 4.0
CheckFiring (slot 0x44): UIPGController's version returns 0
```

- **No `dt`.** One frame of → moves the piece 1.2 units (a fifth of a tile), 2.4 with Shift or Caps Lock, and 4.8 with both. The distance doesn't depend on frame length.
- **→ beats ←, and ↓ beats ↑.** Each pair is tested in that order. x and z are independent, so diagonals move 1.2 on each axis.
- **The move is relative to the piece's rotation** (`MoveBy` with flag 0 calls `ComputeRelativeVector`). The rotation is always 0, so the move is in world axes. Up (↑) is −z.
- **Key codes come from the control table** `ctl` = `0x100b7798`, which `GDCPrefs::GetControls` copies from the prefs file (offset 0x232). `SetDefaultControls` @ `0x1000c200` fills it with:

| Index | Key code | Key | Use |
| --- | --- | --- | --- |
| 0–9 | 0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x1a, 0x1c, 0x19, 0x1d | 1–9, 0 | palette tools (also InputSprocket events 0–9) |
| 0xa | 0x7b | ← | −x |
| 0xb | 0x7e | ↑ | −z |
| 0xc | 0x7d | ↓ | +z |
| 0xd | 0x0b | B | |
| 0xe | 0x7c | → | +x |
| 0xf | 0x0f | R | |
| 0x10 | 0x2d | N | |
| 0x11 | 0x31 | space | |

`PowerGridGame::CheckArrowKeys` also sends states 0x33b (↑) and 0x33c (↓) to the game controller every frame. Only Game Control's Stbl 1008, the level picker, handles them: methods 0x1b6 and 0x1b7 add or subtract 1 from the chosen level (10 with Option), clamped to 0–180. During play the states fall through and do nothing.

## `LimitMotion` clamps x and z to the board, with a margin in z

`UIPGController::LimitMotion` @ `0x10077aa0`:

```text
(lo, hi) = piece.GetLimits()               // +0x118 / +0x124, stored by the previous call's ResetLimits
piece.ResetLimits()                        // slot 0x80: limits = world limits, lo.y = 0.0
ExpandLimits(&lo, &hi)                     // slot 0x4c, the local copy only
p = piece.position
if p.x < lo.x: p.x = lo.x
if p.z < lo.z: p.z = lo.z
if p.x > hi.x: p.x = hi.x
if p.z > hi.z: p.z = hi.z
piece.MoveTo(p)                            // y is never clamped
```

The world limits are `lo = (0, −50, 0)` and `hi = (size·wpt, −50, size·wpt)` (`SetWorldLimits` @ `0x10012fe0`; wpt = 6.0 in play). `ExpandLimits` @ `0x100780d0` shifts only z, by a factor of world-per-tile that depends on the screen mode (`GDCPrefs::GetScreenMode`, default 4, and 4 when there are no prefs):

| Screen mode | `lo.z +=` | `hi.z +=` |
| --- | --- | --- |
| 4 (default) | 3.2 · wpt = 19.2 | 1.075 · wpt = 6.45 |
| 5 | 4.0 · wpt | 0.85 · wpt |
| 6 | 4.8 · wpt | 0.72 · wpt |
| 2, 3 | unchanged | unchanged |

All of these are float32 multiply-adds (`fmadds`; use `fmadds()` from `re/reference/gridz.mjs`). So in the default mode the piece's z stays within [19.2, size·6 + 6.45], and x within [0, size·6]. The clamp runs every frame, even when no key is down. Its first call reads limits that `ResetLimits` hasn't set yet. That doesn't matter here, because `MovePlayerToHomeTile` overwrites x and z later in the same frame.

## The piece starts at a corner, then jumps to its home tile

- **Created** at `(maxX − 3, 6, maxZ − 3)` offline (`NewPlayer`). In network play it starts at its starting tile's centre (`GetStartingPosition`), at y = 6.
- **Moved once** by `PowerGridGame::MovePlayerToHomeTile` @ `0x10044310`, from `PrivateUpdate` after `UpdateThings` on the first frame it runs (flag `+0xbf5`). It keeps y, sets x to the home tile centre's x, and sets z to the centre's z **plus world-per-tile twice** (two float32 `fadds` of `0x100b774c` at `0x10044398` and `0x100443a0`), so z = centre.z + 6 + 6. The piece starts two tiles toward +z from its home tile's centre, for example (39, 6, 51) for a home tile centred at (39, 39).

The harness shows both: the camera is at (45, 11, 45) on the first game frame, which is the corner start (48 − 3, 6 + 5, 48 − 3) on an 8-tile board, and (39, 11, 51) from the second on.

## Mouse auto-scroll is dead code

`CheckAutoScroll` @ `0x100782d0` would pull the piece toward the 3D cursor by 0.25 (0.5 with Shift) of the distance once that distance reaches 4.75. It runs only when `+0x96` and `+0x9a` are both set. Only `UIPGController`'s constructor writes those fields, and it writes 0, so the function always returns at once.

## The camera copies the piece's position and rotation in the same frame

`NewPlayer` gives the camera a `CameraController` that targets the piece, with `FollowTargetFacing(1)`, `RotateAroundTarget(1)`, and follow distance (0, 5, 0), and sets the camera to always update. `CameraController::PrivateChange` @ `0x1006fa90` runs each frame:

```text
CheckTarget
FollowController::PrivateChange:
    MatchTargetRotation:  camera.rotation = piece.rotation; RotateBy(followRotation = 0, 0, 0)
    SetFollowPosition:    camera.position = piece.position
                          then MoveBy((0, 5, 0)) in the piece's frame   // RotateAroundTarget
camera.rotation = (rot.x, rot.y, -(5.0 * piece.rotationMomentum.y))     // roll; the piece never spins, so -0.0
```

`UpdateThings` walks the in-use collection at `0x100b7660`, which is kept sorted by priority (`Thing::SetPriority` @ `0x100028d0` stores `+0x12` and re-inserts the Thing). The `Thing` constructor sets priority 0 and `Camera::Camera` sets 1, so the camera updates after the piece, which comes first in `camera-1`'s list. In single-player play the camera is therefore at `piece(this frame, after LimitMotion) + (0, 5, 0)` with rotation (0, 0, −0.0). `MovePlayerToHomeTile` runs after the update pass, so on the first frame the camera still sees the corner start, and it catches up on the second. The capture's (39, 11, 51) is the piece at (39, 6, 51). With this, a clone can compute the camera from the input and no longer needs it recorded. The harness's hand-played capture agrees: each arrow press moves the camera 1.2 units per frame (← lowers x, ↑ lowers z), and its box offset stays an unrotated (0, 0, −50).

## A click acts on the tile under the 3D cursor, and only some clicks do anything

A plant or buy click goes through `PowerGridGame::PlayerMakeRobot` @ `0x10032e20` (the palette-tool methods at `0x1002da74` call it). The click's own screen point is not used. Each check below that fails ends the click silently:

1. The game has a human piece (`+0x306`), a 3D cursor (`+0x260`), and a board.
2. `IsMouseVisible` is true: the cursor controller's flag `+0xe9`. `UIGroundLocation::PrivateChange` @ `0x10073d00` sets it each frame only when the mouse is inside the game view, its local h ≥ 56 (0x38, right of the palette), its v > 0, and the game is not over (`+0xea`). A click on the palette strip or outside the view never plants.
3. The tile is `GetTileOwner` of `World2Tile` of the **cursor's position** (truncation, so the tile that contains the cursor). The cursor is the Thing the camera carries: it follows the camera, then moves by (dx, −camera.y, dz), where dx and dz come from the mouse h and v and the constants at `r2+0x5388` to `r2+0x5394`. Those four constants are not dumped yet, so the exact mouse-to-ground mapping is still open.
4. The owner picks the action. The player's own tile buys a robot. An unowned tile (0) plants a post. An enemy tile or off-map (0xfe) does nothing.

`PowerGridGame::PlantPost` @ `0x1002f800` takes the post corner as the same truncated `World2Tile` of the cursor, so the corner is the tile index (its top-left corner), not the corner nearest the cursor. It checks `IsPostOnMap` (0 ≤ px ≤ N and 0 ≤ py ≤ N), then calls `Board::PlantPost(px, py, 1, 10)`. The board rules, and the failure sound 0x6985, are in [gridz-reference.md](gridz-reference.md) under Building.

The post tool (method 0x51f, state 0x73b, `0x1002d9f8`) adds an energy check first. It calls `TakeEnergy(GetEnergyCost(0x27), 0)`, where the cost of a post is 1, and stops if the player has less than 1 energy. If the plant then fails, `RestoreEnergy` gives the point back.

So a clone rejects the same clicks as the original only when it plants at the cursor's tile, not the click point, and applies the visibility, owner, energy, and board checks in this order.
