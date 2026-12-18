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

`PowerGridGame::CheckArrowKeys` also sends states 0x33b (↑) and 0x33c (↓) to the game controller every frame. Only Game Control's Stbl 1008, the Custom Level screen, handles them: methods 0x1b6 and 0x1b7 add or subtract 1 from its token count, bank item 0 (10 with Option), clamped to 0–180 ([gridz-reference.md](gridz-reference.md), "Tokens, robot choices, and custom levels"). During play the states fall through and do nothing.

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
2. `IsMouseVisible` is true: the cursor controller's flag `+0xe9`. `UIGroundLocation::PrivateChange` @ `0x10073d00` sets it each frame only when the game is not over (`+0xea`), the mouse is inside the game view (`HalfScene::IsPointInView`, scene rect `+0x3c`), and, in view-local coordinates, **v ≥ 56** (0x38) and **h > 0**. The top 56 rows of the view sit under the palette strip, so a click there never plants.
3. The tile is `GetTileOwner` of `World2Tile` of the **cursor's position** (truncation, so the tile that contains the cursor). The cursor's position is computed as described in the next section.
4. The owner picks the action. The player's own tile buys a robot. An unowned tile (0) plants a post. An enemy tile or off-map (0xfe) does nothing.

`PowerGridGame::PlantPost` @ `0x1002f800` takes the **nearest** corner: it adds half a tile (the float at `r2+0x5378`, `0x100b7748`, the same one `TileCenter2World` adds) to the cursor's x and z, then calls `World2Tile` (`fadds` at `0x1002f85c` and `0x1002f860`; Ghidra's output drops them). So px = trunc((x + 3) / 6) and py = trunc((z + 3) / 6). The owner check in step 3 above uses the cursor's own tile, without the half-tile shift. It checks `IsPostOnMap` (0 ≤ px ≤ N and 0 ≤ py ≤ N), then calls `Board::PlantPost(px, py, 1, 10)`. The board rules, and the failure sound 0x6985, are in [gridz-reference.md](gridz-reference.md) under Building.

The post tool (method 0x51f, state 0x73b, `0x1002d9f8`) adds an energy check first. It calls `TakeEnergy(GetEnergyCost(0x27), 0)`, where the cost of a post is 1, and stops if the player has less than 1 energy. If the plant then fails, `RestoreEnergy` gives the point back.

So a clone rejects the same clicks as the original only when it plants at the cursor's tile, not the click point, and applies the visibility, owner, energy, and board checks in this order.

## The cursor projects the mouse onto the ground from the camera

The cursor is a Thing (type 0x18, command 0x321) with a `UIPGSelector` controller, a subclass of `UIGroundLocation`. Its `FollowController` part targets the camera with follow distance (0, 0, 0) and `FollowTargetFacing(1)`. So each frame it first takes the camera's position and rotation. In single-player play that is `piece + (0, 5, 0)` and rotation (0, 0, −0.0). `UIGroundLocation::PrivateChange` @ `0x10073d00` then moves it onto the ground (y = 0).

The constants are globals, not literals:

| Name | Address | Set by | Value in play |
|---|---|---|---|
| `sX`, `sY`, `sZ` | `0x100b7764`, `0x100b7760`, `0x100b775c` (`r2+0x5394`, `+0x5390`, `+0x538c`) | `SetScale(x, y, z)` @ `0x100130d0`, from `PowerGridGame::Setup`, `SetupScene`, and `ClearGame` (data at `0x100a4174`) | 64, −64, 2 |
| `dist` | `0x100b7758` (`r2+0x5388`) | `SetCameraDistance` @ `0x10013150`. `Camera::Camera` sets −0.2 (`0x100a3254`), then `SpriteCamera::SpriteCamera` sets −6.0 (`0x100a3248`). | −6 |

`SpriteGame::Setup` sets the scale to (64, −64, 1.9) first, and the `PowerGridGame` calls replace it with (64, −64, 2).

The mouse point is `Game+0x30`. `Game::Update` samples it **after** `PrivateUpdate`, using `GetMousePosition`, the window's local-to-global conversion, and then `MakePointScreenRelative`. So the cursor in frame N uses the mouse as it was at the end of frame N − 1. `IsPointInView` subtracts the view rect's top and left, giving `v` and `h` (shorts; `+0xdc` = v, `+0xde` = h). `regH` is the h of `HalfScene::GetRegistrationPoint` @ `0x10006390` (vtable slot 0x44): the middle of the scene rect `+0x22`, which `UseWindow(…, 640, 324)` makes 0..640, so regH = 320.

Every step is float32 (`fmuls`, `fdivs`, `fsubs`) in this order:

```text
camY = cursor.position.y                         // = camera y, 11 in play-1
f    = ((-camY * sY) * dist) / sZ                // -2112 when camY = 11
dz   = f / float(v + 1)
dx   = ((dz * sZ) / dist) * float(h - regH)
dx   = dx / sX
dy   = -camY
cursor.MoveBy(dx, dy, dz) in the cursor's own frame  // r7 = 0: ComputeRelativeVector, then add
```

Each line rounds to float32 after every operation. The `FastCosDegrees` and `FastSinDegrees` of the camera's y rotation are computed but not used. With the play-1 constants this simplifies to dz = −192·camY / (v + 1) and dx = camY·(h − regH) / (v + 1), but a clone should keep the float32 order above. `+0xb4`, `+0xb8`, and `+0xbc` keep dx, dy, and dz.

**The view's screen offset is 154 down, 0 across.** `PGScene::SetViewOffset(0, 0x86, 4)` @ `0x10006b30` puts the view rect's top at 20 + 134 = 154 and its left at 0, and regH is 320. With these values the formula reproduces 328 of the 329 cursor positions logged in play-1's `clicks.jsonl` bit for bit.

### A click uses the cursor as moved in the same frame

The tool fires after `UpdateThings`, so a click acting in frame N uses the cursor that frame N's `UIGroundLocation::PrivateChange` just computed. The harness confirmed it in play-1's `clicks.jsonl`, which hooks the cursor's `MoveBy` (`code+0x73eb8`) and `Board::PlantPost` (`code+0x7eac0`):

| Frame | Mouse in view (v, h) | Cursor at PlantPost | Board::PlantPost (px, py) |
|---|---|---|---|
| 553 (tick 10446) | 231, 512 | (48.103, 0, 41.897) | (8, 7) |
| 558 (tick 10540) | 71, 365 | (45.875, 0, 21.667) | (8, 4) |

In both frames `MoveBy` runs before `PlantPost`, and the cursor equals the camera plus that move. Both corners are trunc((x + 3) / 6, (z + 3) / 6).

## A board click acts in the first frame after the OS hands it over

Clicks reach the game in two ways:

- **Mouse events.** `EventLoopCarbon` @ `0x10010df0` calls `WaitNextEvent` whenever `EventAvail` sees an event, or when 54 ticks have passed, then calls `Game::Update` once per loop. A mouseDown in the game window goes `HandleMouseDown` → `SpriteGame::DoClick` @ `0x10029c30`. That sets `+0xc` = point-in-view (or `+0xd` = point-in-radar) and `Game::DoClick` stores the point in `+0x22`. Game Control's in-game Stbl 1001 has no entry for state 0x321, so that `CheckState` does nothing.
- **InputSprocket.** When ISp is on, `PowerGridGame::HandleISpEvent` @ `0x100454a0` fires the current tool from `GetInputs`, at the start of `Update` and before any Thing updates. The tool is `CheckState(+0x2f8)`, or method 0x516 with the modifier.

In the next `Update`, the frame runs in this order:
1. `PowerGridGame::PrivateUpdate` @ `0x1002f4a0` reads `+0xc` and `+0xd` before anything else.
2. `SpriteGame::PrivateUpdate` updates the Things (the cursor among them), builds the scene, and clears `+0xc` and `+0xd`. While the scene builds, each clickable sprite under the click point calls `CheckClickedThing`. A hit sets `Game+0x26` (pressed Thing) and `+0x3e` (button held) and sends 0x579.
3. If `+0x26` is 0 and the click was in view, the current tool fires: `CheckState(+0x2f8)`. The wrench tool's state 0x73c runs method 0x520, which is `PlayerMakeRobot(0x28, 20)`.
4. When a pressed Thing is released (`+0x3e` cleared by `StillDown` being false), `Game::Update` takes its command (`ClickSelf`, vtable slot 0x40), sends it 0x57b, clears `+0x26`, and runs the command through `CheckState`. A palette button selects its tool this way, through method 0x515, which sets `+0x2f8` and plays 0x6983.

So a board click is **one-shot**. It buys in the first `Update` after the event is handled, or never. The purchase runs after that frame's `UpdateThings`, so the new robot first moves in the next frame. The game has no queue or timer that holds a click back. In play-1 the wrench was picked at 10609–10612 and took effect at the end of frame 562 (tick 10646), before the board click at 10659. A purchase in frame 567 (tick 10746) therefore means one of two things: the mouseDown reached the game (`DoClick` or ISp) only just before frame 567, or something else triggered the tool then. Neither the game code nor the capture settles which. Hooks at `Game::DoClick` (`code+0x26ff0`), `PowerGridGame::HandleISpEvent` (`code+0x454a0`), and `PlayerMakeRobot` (`code+0x32e20`) on a replay of play-1 would show it. Until then, a clone should apply a click in the frame when the capture shows its effect, not the frame of the button press.

## A rectangle drag selects the player's robots whose boxes touch it

**A robot is selected when it belongs to player 1 and, in the frame the button comes up, its collision box overlaps the dragged ground rectangle or the cursor's own box.** The selected flag is `PieceSprite+0x14a` (`SetSelect` @ `0x1008a0f0`, `GetSelect` @ `0x1008a490`). The list is a `KeyedCollection` at `UIPGSelector+0xf8`, keyed by object ID. The cursor's controller is the `UIPGSelector`, and `Game+0x264` points to it.

### Starting a drag needs the selection tool and empty ground

A board click fires the current tool (see above). Only state 0x743, the selection tool (palette state 0x711 picks it), runs method 0x516, which calls `UIPGSelector::StartDrag` @ `0x10074c00` and stores its result (always 1) in `Game+0x368`. Holding Option (KeyMap byte 7, bit 2) sends method 0x516 directly, whatever the tool. With any other tool, a drag is just a click.

`StartDrag` sets `+0xe8` (dragging). Then:

- If `+0xe0` holds a robot, the cursor was touching one of the player's robots (`Cursor_Robot`, kept while within 3 units; [collisions.md](collisions.md)). The drag selects that robot and becomes a guide drag that aims it. No rectangle.
- Otherwise, unless the game is over (`+0xea`), it stores the cursor's ground position in `+0x104` as the first corner, sets `+0xf7` (rectangle mode), and clears the selection.

`UnselectPieces` does nothing while Shift (KeyMap byte 7, bit 0) is held, so Shift adds to the selection.

### Each frame the rectangle is rebuilt, and collisions refill the selection

While `+0xe8` is set, the cursor's `UIGroundLocation::PrivateChange` calls `EndDrag(0)` after it moves the cursor, which runs `HandleDragRect(0)` @ `0x100753e0`:

```text
(x1, z1) = cursor position if the mouse is in view (+0xe9), else the last stored corner (+0x110, +0x118)
dx = x1 - x0;  dz = z1 - z0                       // (x0, z0) = +0x104, +0x10c
cx = min(x0, x1) + 0.5·|dx|;  cz = min(z0, z1) + 0.5·|dz|     // f32 each step
sensor.MoveTo(cx, 0, cz)
sensor box: lo = -(0.5·|dx|, 8, 0.5·|dz|), hi = +(0.5·|dx|, 8, 0.5·|dz|)
UnselectPieces()                                  // unless Shift
ShowSelectionRect(): sensor type 0x19, visible, always changes
```

The sensor (`+0x120`, made by `MakeSelectionRectSensor` with `Maker` 0xad/0x49) follows the cursor. As type 0x19 it is tested against every Thing in the global list in that frame's collision pass. For each robot it overlaps, `Sensor_Sprite` calls the cursor controller's `PossibleTarget`. That function ignores robots whose owner is not 1. While dragging, it calls `CheckForAnotherSelection`, which in rectangle mode calls `SelectPiece(robot, 0)`: set `+0x14a`, add to the list.

A robot's box is `pos + (−1, −0.1, −1)` to `pos + (1, 3.5, 1)`, and the test is inclusive, so **a robot is selected when |robot.x − cx| ≤ 0.5·|dx| + 1 and |robot.z − cz| ≤ 0.5·|dz| + 1** (with the f32 box corners). A robot only needs to touch the rectangle, not lie inside it. The robot state 0x3e9 check applies only to the hover target, not to rectangle selection.

**The cursor selects too.** While dragging, the cursor (type 0x18, a `Sprite_gdc` with box (−2, −0.1, −2) to (2, 4, 2)) still collides with robots and their shadows: `Cursor_Robot` and `Cursor_Shadow` call the same `PossibleTarget`, which in rectangle mode also goes to `SelectPiece`. So a player-1 robot with |robot.x − cursor.x| ≤ 3 and |robot.z − cursor.z| ≤ 3 is selected even outside the rectangle, and a robot whose shadow touches the cursor box is selected as well. The cursor is the rectangle's moving corner, so this adds a 3-unit margin around that corner. `selection-2` shows both paths: `Cursor_Robot` (`code+0x330e4`) selected the two builders on passes 11649–11722, before the rectangle reached them, and `Sensor_Sprite` (`code+0x8f564`) from 11667 to the release.

**`SelectPiece` does not check for duplicates.** `AddWithKey` adds a robot again when both the sensor and the cursor report it in one frame, so the list can hold a robot twice (`selection-2` reached a count of 4 for two builders). The next frame's `UnselectPieces` empties the list. The flag at `+0x14a` is just set to 1 again.

The rectangle has no effect in the press frame. `StartDrag` runs after that frame's collisions, and the sensor stays type 0 until the next frame's `HandleDragRect`.

### Releasing keeps the last frame's selection

In the release frame, the cursor's update runs `EndDrag(0)` once more: it clears the selection, and the collision pass refills it from the final rectangle. After the update, `PowerGridGame::PrivateUpdate` sees `+0x368` set and `StillDown` false and sends 0x57b. Method 0x532 clears `+0x368` and calls `EndDrag(1)`, whose `HandleDragRect(1)` moves the sensor once more, clears `+0xe8`, and hides the sensor (type 0) without clearing the selection. `EndDrag` then clears `+0xf7`. So the selection is the set of robots the rectangle or the cursor touched in the release frame. `selection-2` shows that order in one pass: `HandleDragRect(0)` and `UnselectPieces` at 11755, the sensor reselecting both builders, then `HandleDragRect(1)` at 11762 with 2 entries left.

**A short click selects nothing and clears the selection.** Gridz handles a press 20 to 30 ticks after the button event. When the button is already up by then, the same pass runs `StartDrag`, which clears the selection unless Shift is held, and then `EndDrag(1)` from the 0x57b check. No frame calls `HandleDragRect(0)`, so the sensor never becomes type 0x19. `selection-1` did this: the button was released at 11525, `StartDrag` ran at 11540 and `HandleDragRect(1)` at 11541, and nothing was selected.
