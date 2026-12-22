# Gridz 1.5.1 game logic reference

Gridz runs a **variable timestep**: each pass through the event loop advances the world by the number of 60 Hz ticks (`TickCount()`) since the previous pass, which is often 0, 1, or 2 on a fast machine. A tick-exact clone must replay the same sequence of per-frame tick deltas, the same input on the same frames, and the same order of calls into one shared QuickDraw random stream.

This document covers what the decompiled code shows about the main loop, timing, input, random numbers, level loading, the board, energy, scoring, and collisions. Each section names the original functions and addresses, so you can read the annotated output under `re/decomp/` next to it. The last section lists what is still open. Three companion documents go deeper: [robots.md](robots.md) for the builder, striker, and hacker controllers, [ai-players.md](ai-players.md) for the computer players, and [collisions.md](collisions.md) for collision order, boxes, pushes, and motion limits.

## The binary is PowerPC, with its original names

Gridz 1.5.1 has no 68k `CODE` resources. The application is a Carbon PEF container (`Joy!peffpwpc`) in the data fork, and the resource fork holds only UI, `Lvls`, `STR#`, and similar resources.

| File | Source | SHA-1 |
| --- | --- | --- |
| `re/bin/Gridz.pef` | data fork of `Gridz™`, from `gridz15.img` (Macintosh Garden, MD5 `ec970a9a5e4fb7b56cd4048fdafa30d9`) | `28d32427882d1141fbacb5f3a42dc5ac600f3a55` |
| `re/bin/Gridz.rsrc` | resource fork of `Gridz™` | `9d5f6d833479e7dd9579daf79baa7c5d9c00d78c` |

The PEF is byte-identical to `original/resources/Gridz f/GridzTM/data_fork.pef` on `origin/main`, and both `vers` resources read 1.5.1.

CodeWarrior left a traceback table after every function, so 2,788 of the 2,905 functions carry their original mangled C++ names, such as `PowerGridGame::CheckGameOver()`. C++ virtual calls all go through `__ptr_glue` (`FUN_100a3200`). The annotation pass recovers 137 vtables (`re/decomp/vtables.tsv`) and puts a `VCALL slot 0xNN: A | B | ...` comment above each of the 1,654 virtual call sites, naming every method that occupies that slot in any class. Pick the candidate whose class matches the object.

Conventions in this document:

- Offsets such as `+0x31c` are byte offsets into the object named in the heading (`this`).
- The global `Game*` lives at `0x100b7720` and the global `Board*` at `0x100b8abc`. The TOC register r2 is `0x100b23d0` everywhere.
- Integer types follow the original code: `short` is 16-bit signed, `long` and `UInt32` are 32-bit. Floats are IEEE single precision, and PowerPC single-precision ops round after every step (see "Float precision").

## Main loop and timing

### The event loop runs one game update per pass, with no frame cap

`EventLoopCarbon()` @ `0x10010df0`:

```c
pending = 0; nextWNE = 0;
while (!quit) {                        // quit = byte 0x100b7717
    realTime = byte 0x100b7716;        // "real-time mode", on during play
    now = TickCount();
    GiveISpTime();                     // InputSprocket, no-op in Carbon builds
    if (pending > 0 || nextWNE < now || !realTime || EventAvail(everyEvent, &ev)) {
        got = WaitNextEvent(everyEvent, &ev, /*sleep*/ realTime ? 0 : 1, nil);
        pending--;
        nextWNE = TickCount() + 54;    // poll the OS at least every 54 ticks
    }
    if (got && (n = HandleEvent(&ev)) > pending) pending = n;
    if (!quit && game) game->Update();  // Game::Update @ 0x10027070
}
```

Nothing limits the frame rate. The game updates as fast as the machine renders, and the tick delta each frame carries all of the timing.

### Each frame runs in a fixed order

`Game::Update()` @ `0x10027070` (when not paused, `+0x254 == 0`):

1. `GetInputs()` (InputSprocket, empty under Carbon) and `GetCurrentKeyboardSnapShot()` (a `GetKeys` KeyMap).
2. `now = GetGameTime()` @ `0x10027e40`: `TickCount()`, or the net game clock in network play.
3. Virtual `PrivateUpdate(now)` (vtable slot 0x28) runs `PowerGridGame::PrivateUpdate` @ `0x1002f4a0`.
4. Deliver any queued click (`+0x26`, `+0x2a`), reset the click point, and read the mouse position into `+0x30`.
5. Cmd-Shift-3 (KeyMap bytes 6 bit 7, 7 bit 0, and 2 bit 4) turns real-time mode off.

`PowerGridGame::PrivateUpdate(now)`:

1. `SpriteGame::PrivateUpdate(now)` @ `0x100286d0`, or `NoCameraUpdate` before the camera exists. This is the simulation step:
   1. `Thing::UpdateThings(now)` @ `0x10001250` sets the controller clock and then updates every Thing (below).
   2. Two virtual `ScanBoard`/`UpdateNetwork` calls (slot 0x7c).
   3. `Thing::CheckForCollisions()` @ `0x10000f60`.
   4. Build and render both scenes. Rendering does not change game state.
2. `CheckArrowKeys`, `UpdateVictoryConditionString`, `CheckHelpLine`, and `UpdateMacCursor`.
3. Tool-palette state changes, `MovePlayerToHomeTile`, `CheckPaletteButtons`, and the four deferred commands (flags `+0xa56..+0xa59` send controller states 0x32a, 0x353, 0x32b, and 0x323).
4. `CheckGameOver()`, `CheckCursorIcon()`, `CheckGuages()`, and `PieceSprite::SetSelectionFrame(now)`.

### Rendering draws this pass's positions, for Things the camera has woken

`SpriteGame::PrivateUpdate` @ `0x100286d0` renders after `UpdateThings` and `CheckForCollisions`, in this order: `BuildScene(camera +0x25c)`, `RenderThings(camera +0x25c, 0)`, `BuildScene(camera +0x12)`, `RenderThings(camera +0x12, 1)`, then the scene's draw.

- **`Thing::BuildScene(camera)`** @ `0x10001d40` walks the global Thing list in slot order with `CheckAddToScene` @ `0x10001db0`. That function skips a Thing unless `+0x27` (always in scene) or `+0x26` (woken) is set. Otherwise it calls `Project(camera)` (slot 0x34). Then it calls `Camera::AddToView` @ `0x10003e50`, which appends the Thing to the camera's view list `+0x106`; a Thing with `+0x10 == 2` goes to the list at `r2+0x528c` instead. `+0x26` is set by `Camera_Thing` in this pass's collision pass ([collisions.md](collisions.md)). `UpdateThing` clears it only after 10 updates without a camera contact, so **a robot is added in every pass where the camera's box touched it within the last 10 updates, including the pass of the first contact.**
- **`RenderThings(camera, flag)`** @ `0x100013f0` runs `RenderInViewThings` @ `0x10003ec0`, which applies `RenderThing` @ `0x100014c0` to the view list in the order it was filled (slot order). `RenderThing` calls `AddToScene` (slot 0x2c) only when `+0x29` (visible) is set. The `Thing` constructor sets `+0x29 = 1`, and only `SetVisible` changes it: script methods 0xafb (show) and 0xafc (hide) in `Controller::DoMethod`, bullets, the whip, and UI code. No robot script uses 0xafb or 0xafc.
- **A robot's `Project` is `Sprite_gdc::Project`** @ `0x10085160`, slot 0x34 of `PieceSprite`'s vtable at `r2+0x2b74`; `PieceSprite::zProject` is unused. It reads the Thing's **current** position `+0x64..+0x6c`, as left by this pass's update, and the camera's current position. It stores the camera-relative point in `+0x7c..+0x84`, the x and z rotated by the camera's heading, and picks the sprite frame from the viewing angle. Nothing else writes a sprite's `+0x7c`. It does not read the prior position `+0x88`. Its other branch, taken when the byte at `0x100b7658` is set, skips `+0x7c`, but no code writes that byte.
- **`PieceSprite::AddToScene`** @ `0x10089e40` draws nothing when any of these fail, in this order:
  1. `board->IsLocationVisible(x, z)` (slot 0xb0) on the Thing's current x and z.
  2. The anim world `+0xf2` is non-null.
  3. The scale from `+0x84` is above the threshold at `[r2−0x6fc4]+4` (`0x100a4a2c`, 0.0). See the next section.
  4. The scene returns an image for field `+0xfc` (slot 0x48).

  The screen point then comes from `+0x7c` and `+0x80` (harness `addtoscene-1`).
- **The game board is a `FastBoard`, and its visibility test uses the camera position from the board's own last draw.** `FastBoard::IsLocationVisible` @ `0x10084cd0` takes the row distance `(board+0x334 − z)/wpt`, rejects it when below the float at `0x100ab3cc`, and compares `|board+0x32c − x|` with a per-row half-width table (`+0x3d4`, built by `CreateClippingOffsetsBuffer`). `board+0x32c..+0x334` is a copy of the camera's position. Only `FastBoard::AddToScene` @ `0x100848d0` writes it, so the copy is from this pass if the board drew earlier in this render, and from the previous pass otherwise. The order depends on the board's slot. A robot whose slot comes before the board's is culled against the previous pass's camera position; this matters only when the camera moved.
- **A robot bought by a click is created after this pass's render.** The palette tool fires after `SpriteGame::PrivateUpdate` returns (see Main loop above and [player.md](player.md)). So the robot is updated, woken, and drawn no earlier than the next pass. In that pass it is drawn at the position its first update left it.

**The harness confirms these rules** (`addtoscene-gates.jsonl` in `harness/captures/bullet-seeds-1` and `play-1`). `FastBoard::AddToScene` ran before every robot's `AddToScene` in every logged pass, so culling used the current camera. bullet-seeds-1's new Builder 4 (0xe127d60) is added and drawn in its first woken pass, which starts at tick 12170. `IsLocationVisible` returns 1, and the draw is computed at tick 12174 from its current position (39.47, 0, 40.54), at v 201, h 328. play-1's builder bought at 15964 (0xe128c20) is first drawn in the next pass (tick 15967), at its current position (43.26, 0, 42.26), not its prior position (42.30, 0, 41.89).

**A screenshot shows a pass's image only several ticks after the pass starts.** A pass draws over several ticks, and the image reaches the screen at the end. In bullet-seeds-1 the screen is unchanged from 12169 to 12176 and changes at 12177–12179, for the pass that started at 12170. It changes at 12188–12190 for the pass at 12181, and at 12196–12198 for the pass at 12189. So the screenshot at tick T shows the last pass whose image finished by T. That is usually the pass before the one whose start tick is closest to T. To compare a clone's render with a capture, match each screenshot to the pass whose image had landed by its tick, using the screen-change ticks, not the nearest pass start.

### Sprites are placed by float32 division, truncated toward zero

**Every sprite's screen point is `reg + trunc(f32(f32(offset · scale) / depth))`, with depth computed in float32 from the camera-relative z.** It is a true `fdivs`, not a multiplication by a reciprocal, and `fctiwz` truncates toward zero, not down. `PieceSprite::AddToScene` @ `0x10089e40` (robots, posts, tokens, the home tower) and `Sprite_gdc::AddToScene` @ `0x10084f80` (the 3D cursor, its tool icon, bullets, trails, pulse rings) run the same instructions (`0x10089f00`–`0x10089f4c` and `0x10085004`–`0x10085054`). They differ only in the visibility test before it and the depth threshold: the float at `[r2−0x6fc4]+4` = 0.0 for PieceSprite and `[r2−0x6ff8]+0x14` = 0.0 for Sprite_gdc.

The constants are the globals in [player.md](player.md)'s cursor table: `sX` = 64, `sY` = −64, `sZ` = 2 (`SetScale`) and `dist` = −6 (`SetCameraDistance`). Every line below rounds to float32:

```text
// Sprite_gdc::Project @ 0x10085160, with s = camera+0x114 (FastSinDegrees of its heading),
// c = camera+0x118 (FastCosDegrees); heading 0 offline, so s = 0, c = 1 and x, z are dx, dz.
dx = thing.x - cam.x;  dy = thing.y - cam.y;  dz = thing.z - cam.z      // fsubs
x  = fmadds(dx, c, dz * -s)          // +0x7c; fmadds rounds once
y  = dy                              // +0x80
z  = fmadds(dx, s, dz * c)           // +0x84
// Camera::GetScale @ 0x10003cc0
depth = z <= -0.2f ? (z * sZ) / dist : 0     // fmuls, fdivs: (z · 2) / −6
if !(depth > 0) draw nothing
// AddToScene
h = regH + trunc((x * sX) / depth)           // fmuls, fdivs, fctiwz
v = regV + trunc((y * sY) / depth)
```

`reg` is `HalfScene::GetRegistrationPoint` (slot 0x44): view-local v = 0 (the view's top row, screen row 154 on the Mac) and h = 320. The image's own offset (slot 0x28 of the frame) is added to that point next, and `MultiWorld::CopyFrame` lays the frame out from there.

In real arithmetic the offsets are 192 · dx / −dz and 192 · −dy / −dz. Float32 rounding of `depth`, then of the quotient, decides which side of a whole pixel a near-integer quotient lands on:

| Case | Quotient (division rule) | Placed at | Exact quotient | Reciprocal `f32(192 · f32(1/−z)) · r` |
|---|---|---|---|---|
| enslaver-1 17850, post 13.2 ahead (camera (15, 11, 19.2)) | 160 | v 160 | 159.99999 → 159 | 160 |
| enslaver-1 17850, post 19.2 ahead | 110 | v 110 | 109.99999 → 109 | 110 |
| camera-1 14340, cursor, mouse at view v 278 (camera (39, 11, 51)) | 279 | v 279 | 278.99998 → 278 | 279 |
| play-1 13290, cursor, mouse at view (111, 229) (camera (36.6, 11, 48.6)) | 111.99999 | v 111 | 111.99999 → 111 | 112 |
| play-1 13290, tool icon 2 units above that cursor, h offset | −90.99999 | h 320 − 90 | −90.99999 → −90 | −91 |

Only the division rule fits all five. The cursor's offset sits next to a whole row by construction: `UIGroundLocation::PrivateChange` sets dz = −2112 / (v + 1), so the projection back is 704 / depth ≈ v + 1, and rounding picks v or v + 1. The reciprocal and division rules agree on every post on the tile grid at all 66 camera positions in the captures, and on random robot positions. They differ near ties: with the camera at z 29.6 and height 11, a point on the ground at z 12 lands on v 120 by division and on 119 by the reciprocal. The truncation goes toward zero, so a negative offset (left of centre, or above the registration row) rounds toward the centre, not down.

`re/scripts/check-sprite-projection.mjs` recomputes the depth and point of every `PieceSprite::AddToScene` logged in the captures' `addtoscene-gates.jsonl`. All 4 depths match the logged f31 bit for bit, and all 4 points match the logged shorts. Those 4 draws don't separate the rules; the table above does.

### A sprite's view comes from half its bearing, and its size from float32 divisions

**View.** `Sprite_gdc::Project` takes the bearing as f32(atan(f32(dx / dz))) · 57.2957763671875 · 0.5, adding 180 when dz > 0; the bearing is 0 when dz = 0. It passes AddAngle(AddAngle(heading, 180), −bearing) to `AnimWorld::ChangeFrame` @ `0x10057830`. `AddAngle` @ `0x10013990` returns a value in [0, 360). `ChangeFrame` picks k = trunc(0.5 + f32(angle / step)) mod turn, where step is `+0xa8`, turn is `+0x98` and stored is `+0x96`.

**Mirroring.**
- When turn = 2·(stored − 1), as for the robot sheets (13 stored, 24 headings), k < stored is drawn as is, and otherwise the sheet draws turn − k mirrored.
- Any other layout with stored < turn, such as HeloBlades (4 stored, 12 headings), splits k into four ranges:
  - k < stored is drawn as is.
  - stored ≤ k < 2(stored − 1) draws turn/2 − k, mirrored.
  - 2(stored − 1) ≤ k < 3(stored − 1) draws k − 2(stored − 1).
  - k ≥ 3(stored − 1) draws turn − k, mirrored.
- In that layout the mirror flag is written only in the two mirrored ranges and never cleared.
- The frame is k + stored · frameRow.
- **The sheet header gives stored and turn as its first two shorts.** `AnimWorld::IOffScreen` @ `0x10056fb0` reads `#Img` 1000 as: stored `+0x96`, turn `+0x98`, rows `+0x9a`, `+0x9c` and `+0x9e`, then a long for the scale, and `+0xa4`, `+0xa6`. It requires the frame count `+0x5c` to equal `+0x9c` · stored · rows. Its step is `+0xa8` = 360 / turn (360.0 at `0x100a43b4`). The fifth short is not the turn. ActiveToken.PICR's header [7, 24, 1, 1, 12, …] has 7 stored frames and 24 turn steps of 15°. That is the four-range layout: frames 0–6 cover 0° to 90° (frame 6, the thin sliver, is exactly edge-on), and the other three quarters reuse them, mirrored or not. A sheet with a single frame (`+0x5c` = 1) always draws frame 0.

**Size.** `MultiWorld::CopyFrame` @ `0x10059550` computes s = f32(cameraScale / sheetScale). It then turns the full frame size, the crop size and the crop offset into pixels as trunc(f32(n / s)). A centred frame's left is h + trunc(offH / s) − (trunc(fullW / s) >> 1). Its top subtracts half the full height when centred (`0x10`) or all of it when standing (`0x20`).

**The selection ring takes the robot's mirror flags.** When a robot is selected (`+0x14a`), `PieceSprite::AddToScene` draws PieceSelector.PICR before the robot, centred (mode 0x11). It passes the robot's own flip bytes `+0x116` and `+0x117` (`0x1008a018`, `0x1008a01c`), so the ring is mirrored whenever the robot's view is. bullet-seeds-1's hooked draws at 10923 show the ring going through the mirrored scaler `0x1004fb50`.

**Hacker 5.** `FlailPieceSprite::AddToScene` @ `0x1008b150` draws at the robot's point in this order: the selection ring, HeloBlades (frame `+0x156`, flip `+0x15a`), the robot, then Hacker5Chain (frame `+0x158`, flip `+0x15c`). The blade and chain angles are the sprite's own accumulators, independent of the camera.

### Sprites are drawn back to front by this pass's z, shadows first

**A sprite files into the camera's view list by the z its own `Project` wrote in the same pass, just before it is filed.** `CheckAddToScene` @ `0x10001db0` calls vtable slot 0x34 and then `Camera::AddToView`. Slot 0x34 is `Sprite_gdc::Project` @ `0x10085160` in both `PieceSprite`'s vtable (`0x100b4f78`) and `Sprite_gdc`'s (`0x100b4b44`), so robots, posts, tokens, whip pieces, the cursor and bullets all file by a fresh z.

- **The key is `ProjectedZSort` @ `0x10001880`:** `((int)fctiwz(f32(65536 · z)) + 0x40000001) >> 14 & 0x7ff`, where z is `+0x84`, the camera-relative z after heading rotation, negative ahead. That gives 4 slots per unit, with farther sprites on lower slots. The 65536 is the float at `[r2−0x736c]+0x20` (`0x100a3238`).
- **`OrderedCollection::Add` @ `0x10045e30` takes the first free slot at or above the key.** The list starts empty each pass and has no ceiling at 0x7ff: a pushed Thing can land at 2048 or above. `RenderInViewThings` draws every filed Thing in ascending slot order, so nearer sprites draw later and on top. A Thing filed later in Thing-list order whose slot is taken moves up past every Thing holding the run of slots above it.
- **Every Thing the camera has woken (`+0x26`) or that is always in the scene (`+0x27`) files, whether or not it draws anything.** `CheckAddToScene` @ `0x10001db0` sends only type-2 Things elsewhere, and `Camera::AddToView` @ `0x10003e50` files the rest unconditionally. So sensors (type 0x16, one right after each robot and player piece), player pieces (0x13), the Enslaver's arm, hidden selection-rectangle markers (0x11), Things whose type is set to 0, Hacker 5's flail ball (0x24), and posts and robots that `IsLocationVisible` later culls all take slots. Culling happens in the Thing's own draw, after filing. A Thing with z ≥ 0 gets key 0, and `fctiwz` saturates, so the type-0x12 Thing at z 49151 also keys 0.
- **The pile-ups are long.** In enslaver-2, 251 to 276 Things file per pass. 215 to 245 of them are pushed off their key, by up to 249 slots, and the highest slot reaches 2105. Many Things share a key: every robot and its sensor sit at the same z, and the 12 rectangle markers all sit at z −51. So a near Thing filed late can draw under farther ones filed early, and vice versa.
- **The drag rectangle's markers file like any sprite.** `MakeRectSegments` @ `0x10075270` makes the 12 markers as plain `Sprite_gdc` (class 0x9c, template 6) and keeps them in the collection at `UIPGSelector+0x100`. `HandleDragRect` @ `0x100753e0` moves them only through `Thing::MoveTo` @ `0x10000560`, which writes `+0x64..+0x6c` and nothing else, and then calls `BuildCollisionBox`. So each marker files by the current z from `Sprite_gdc::Project`. When a marker draws behind a farther sprite, the cause is the pile-up: the farther sprite files later in Thing-list order and gets pushed above the marker's slot.
- **Shadows draw first.** `UnderSprite::Project` @ `0x10085bc0` saves the real z in `+0x134` and files by −99.0 (TOC −0x6ff4 → `0x100ab3dc` → `0x100a49a4`), key 1652. Real sprites file at z ≥ −72 (key ≥ 1760) in enslaver-2, so a shadow draws before them. `UnderSprite::AddToScene` restores the real z before drawing.

**The harness confirms these rules** (`harness/captures/enslaver-2/draw-order.jsonl`, five BuildScenes from tick 11254 to 14397). `re/scripts/check-draw-order.mjs` replays every `Add` from an empty list: all 1,304 keys and slots match, and `RenderThing` runs in ascending slot order with no exceptions. Both enslaver-2 cases that looked wrong come from long pile-ups, which the clone shortens by filing only what it draws:

- At BuildScene 11350, the Enslaver (0xe178b80, z −13.67, key 1993) files 238th. Slots 1993 to 2067 are already taken, so it lands at 2068 and its sensor at 2069. Its own whip segments (z −13.01 to −9.24) file right after, at 2070 to 2078, and its arm Thing files last at 2079 ([robots.md](robots.md)). So the Enslaver draws over every sprite filed earlier, including nearer ones in slots up to 2067, and under its own whip.
- At BuildScene 14344, Hacker 5 (0xe16c580, z −19.69, key 1969) files 140th and gets slot 1971. The builder (0xe17a630, z −20.41, key 1966) files 227th and is pushed to 2057, so it draws over the nearer Hacker 5.

### Clipped sprites keep the source rows and columns an integer division leaves

`OffScreen::Copy(UChar*, …)` @ `0x10054990` clips the destination rect `D` to the port's bounds and shrinks the source rect `S` in proportion. The steps run one edge after another, each using the rects as the step before left them:

```text
for edge in left, right, top, bottom:            // 0x10054a64, 0x10054adc, 0x10054b54, 0x10054bcc
  c = pixels of D beyond that edge; if c <= 0 continue
  q = trunc(c * size(S) / size(D))               // mullw, divw (int32)
  drop q from S: the near end for left/top, the far end for right/bottom,
                 the opposite end when the frame is mirrored on that axis
  D loses c on that edge
```

The kept source size is `ceil((D − c) · S / D)`. The port's h bounds are offset by the gap between the view's pixel buffer and its 32-byte-aligned start (`AlignWorld::MakeOffScreen` @ `0x1005a670` stores aligned − base in `+0xa2`; `Copy`'s caller passes `GetBaseAddr` − `baseAddr`). Every sprite's destination rect is offset by the same amount: `PieceSprite::AddToScene` (`0x10089f7c`) and `Sprite_gdc::AddToScene` (`0x10085084`) add the view's `GetOffset` (vtable 0x28 → `+0xa2`) to the screen point. The gap therefore cancels, and the clip is the view's own [0, W) in view coordinates. The gap depends on where `malloc` put the buffer; it was 16 in the 640×480 captures, so rects there read [16, 656).

The scalers then step through the kept source:
- **Normal frames** (`0x1004e000`, `0x1004e260`, `0x1004e530`, `0x1004e7d0`): the steps are `X2Fix(f32(sw / dw))` and `X2Fix(f32(sh / dh))`. Destination pixel i reads source `(i · step) >> 16` from 0.
- **Mirrored frames** (`ScalePixMapTransparentHFlip` @ `0x1004fb50`): float accumulators start at 0.0 (`[r2−0x71c8]+4`). Destination column dw − 1 − i reads `fctiwz(acc)`, then acc += `f32(sw / dw)`.
- Source byte 0 is transparent in both.

This matches every logged draw in bullet-seeds-1's `draws.jsonl`. At 12201 the bottom edge cuts 35 of 46 rows, and q = trunc(35 · 90 / 46) = 68 leaves 22 source rows for 11.

### The ground is stepped in 16.16 fixed point with floor multiplies

A FastBoard level's ground is drawn by `FastBoard::AddToScene` → `DrawBoardTilesBB` @ `0x1005ca50` → `DrawBoardTilesPPC_BoardBuffer_NoRotation` @ `0x1005cb30`. The draw has no rotation and no float math after `X2Fix`. `OffScreen::DrawGroundTilesPD` belongs to `Ground`, not to FastBoard. Every fixed-point multiply is `mulhw`/`mullw` joined to the middle 32 bits of the 64-bit product, which is floor(a·b / 65536). Everything below is 16.16 fixed point, with texels at 128 per tile (64/3 per unit):

```text
// per frame; the camera position is FastBoard+0x32c
xT  = fmul(X2Fix(camX), 0x155555);  zT = fmul(X2Fix(camZ), 0x155555)
nFH = X2Fix(camY) * -192
// per offscreen row r, from 323 (bottom) up to 32; screen row 134 + r
negD  = trunc(nFH / (r + 1))                      // divw
negDT = fmul(fmul(negD, 64 << 16), 0x5555)        // -depth in texels
if r == 323: base = negDT - (768 << 16)
if negDT - base <= 0: rows r..32 are 0xFF; stop   // depth reaches the bottom row's + 36 units
step = fmul(fmul(negD, -0x5555), 0x5555)          // texels per pixel
span = step * 320
skip = 378<<16 < span ? (trunc((span - (378<<16)) / step) + 2) >>> 2 : 0   // whole 4-pixel words
X = xT - span;  Z = zT + negDT
pixels [0, 4·skip) and [640 − 4·skip, 640) are 0xFF
pixel i in between samples world texel (X + i·step) >> 16, Z >> 16
```

The clip table `BuildRectangleOffsets` builds holds 378 (texels) in all 1024 entries. Rows 0–31 are never written by this function. The board buffer holds an 8×8-tile window that `UpdateBoardBuffer` refills around the camera's tile. Because each level's camera starts at tile (N−1, N−1), the sampled slot is the world tile's own image. Tiles off the board show item 6 of the board's tile collection. `Collection_gdc::Get` @ `0x10046b00` counts from 0, and `Ground::ReadTilesFromQuilt` @ `0x1007df40` adds Board.Map's TILE 1000, 1001, … in order, so item 6 is TILE 1006. Every byte of TILE 1006 is palette index 0xFF, which is black, the same as the draw's own fill.

`X2Fix` rounds to nearest with ties up: floor(x · 65536 + 0.5). The harness logged all 1,497 calls in play-1's `x2fix.jsonl`, including the exact ties at camera x 36.6 (→ 2398618) and z 48.6 (→ 3185050).

### A lost player's gauge keeps its bar and loses its digits

`PlayerPieceSprite::PlayerHasLost` @ `0x1008c9e0` runs once, guarded by `+0x190`. It removes the player from the board and removes its pieces, then calls `UIPGController::ClearBar` @ `0x10078590` on the piece's controller, which sets the gauge's score `+0x15a` to −1. `VerticalGuageDirect::AddToScene` @ `0x1006e140` always draws the bar from `+0x1c`, clamped to 0–100. It calls `DrawScore` only when `+0x15a ≠ −1`. `UIPGController::PrivateChange` also sets −1 each pass while `IsInGame` (`+0x18e`) is 0.

**A computer player's digits disappear from the pass after it loses.** In the losing pass, `Board::RemoveOwner` → `SetGameLoser` → `SetInGame(0)` runs during the updates and collisions, and the console draws next with the old score. `AIPGController4::PrivateChange` @ `0x100613c0` does nothing while the player is out, and it never writes −1. `PowerGridGame::CheckGameOver` @ `0x10035760` runs after the draw (called at `0x1002f738`). While the game isn't over (`+0xa5c` = 0), it first runs `CheckForLosing` on every player, which calls `PlayerHasLost` → `ClearBar` for each one not in the game. Only then does it test for game over, so the player whose loss ends the game is cleared too. The human's gauge also gets −1 from `UIPGController::PrivateChange` on every later pass, so it has no digits after the game ends. The harness confirms this in hacker-1 (`gauge-lost.jsonl`, ticks 12800–13300). The gauge reads 16 (+0x15c = 0x10). That pass draws the gauge at 12881, then `PlayerHasLost` runs at 12885 and `ClearBar` at 12893. The game draws no gauge again until 13106, so frame 12900 still shows "16". From 13106 the gauge reads −1 and its `+0x1c` goes from 1 to 0, and frames 13120, 13200 (the summary) and 13290 show no number. `+0xa5c` is 0 through 12885 and 1 from 13110.

### Palette clicks show from the next pass

`PowerGridGame::PrivateUpdate` @ `0x1002f4a0` renders first (`SpriteGame::PrivateUpdate`), then runs `CheckArrowKeys`, `UpdateVictoryConditionString`, `CheckHelpLine`, `UpdateMacCursor`, `CheckPaletteButtons`, `CheckGameOver`, `CheckCursorIcon`, `CheckGuages` and `SetSelectionFrame`, in that order. `Game::Update` handles button releases after that, so everything below lands after the pass's draw:

- **A button's click state starts its loop and moves the highlight.** The click state (0x57b) starts the loop (Alst 1002) and calls method 0x532, `StartButtonAnimation` @ `0x10036280`. That sends 0x7d2 to the previous button `+0x2fa`, stopping its loop at frame 0. It then stores the new button and calls `MoveToolHilite` @ `0x10037220`, which moves the Green Dots Thing `+0x2fe` straight to the button. The button's command sets the tool through method 0x515.
- **`CheckPaletteButtons` @ `0x100363c0` updates every door.** It calls `CheckButtonDoor(energy)` on each: energy below the button's `+0x84` calls `CloseDoor` (0x7d2); otherwise it calls `OpenDoor` (0x7d1). If the current button is now inactive, it calls `ClickSelf` on the Post button `+0x312`.

So a button whose door shuts, and the highlight that moves back to Post, both still show their old state in the pass where the change happened.

### A level's first pass repaints the console background over the console

`StartGame` @ `0x1002c000` sets `Game+0x269 = 1`, as do `ShowChoices`, `ShowOptions`, `ShowHelp`, `ShowGameOptions`, `ShowNetGameOptions` and `DoMethod` 399. `NoCameraUpdate` @ `0x1002b780` is the pass used when there is no extra camera (`+0x25c == 0`), as in play-1. It ends with `Render(camera, +0x269)` and then clears the flag. `SpriteGame::PrivateUpdate` passes 0.

The window gets each part of the screen in a fixed order (window coordinates, 20 rows below the back buffer's):

1. During the pass, the 13 console pieces (`ForegroundDirect::AddToScene` → `CopyTo(GrafPtr, …)`) draw straight to the window. They are the ring, the gauge bars, the robot names, the ball, YellowRingTop and YellowRingRight, and the spring.
2. With the flag set, `Render` calls `PGScene::RenderBackground` @ `0x100067b0`, which duplicates the clean console offscreen to `[20,0,480,640]`, centred by the horizontal shift.
3. The view offscreen goes to `[154,0,478,640]` and the radar `AlignWorld` to `[25,288,153,416]`.

**A 1:1 transparent console copy drops each row's last `width & 3` columns.** `CopyTo(GrafPtr, s, Rect*, s)` @ `0x10050c60` goes to `OffScreen::Copy` @ `0x10055410`. That function clips the destination to the device rect (bottom and right exclusive, with the source shifted to match). For transfer mode 0x24, no h-flip, and scale exactly 1 on both axes, it calls `PixMapCopy8to16_Transparent` @ `0x1005bbb0` (call at `0x10055908`). That loop copies `width >> 2` words of 4 source pixels per row (`srawi` at `0x1005bbb4`) and handles no remainder. It writes every row and skips index 0. So a piece shows `floor(w/4)·4` columns of its clipped width: YellowRingTop (169) shows 168 in every mode, and YellowRingRight (53) shows 52. The scaled and h-flipped paths (`ScalePixMapTransparent*`) copy the remainder. YellowRingRight's black last row in screen-mode6-2 does not come from this copy and is still unexplained.

So **a level's first pass shows the console background, the view and the radar, but none of the console pieces**. From the second pass, nothing covers them (play-1 `level-start-blits.jsonl`).

Two more first-pass details:

- **The help line reads "None" on the first pass.** `MakeHelpLine` @ `0x1003e050`, called from `PopulateLevel1` as `MakeHelpLine(0x32, 0x14, 4)`, makes a `TextBackground` from Maker class 0xb4, template 6. Its `InitFromFile` @ `0x10090cc0` sets the text to the template's name, "None". The name sits in the template-name strings at file offset `0xb1a11`, between "Down Button Control" and "Credits2.PICR". Tying that entry to class 0xb4 template 6 is inferred from its position. `MakeHelpLine` only stores the default, STR# 1019 entry 4, which is empty, in `+0xac0`. `CheckHelpLine` @ `0x1003f1b0` is the first call to `SetText` it, and it runs after the pass's render. It sets the hovered Thing's help string from STR# `+0xbc0` (= 1100 + 4), or the empty default. The help line is drawn into the view, which is copied after the console repaint, so "None" shows on the first pass only.
- **The spring is one animation step in on the first pass.** The spring and spring ball are made during level setup, and their first step's `nextStepTime` counts from the controller clock then. The first pass's `lastTime` covers the whole load, so `CheckNextStep` advances them one step on that pass (at most one step per pass). The cursor and Green Dots step the same way. The spring's first-pass frame is never seen, because it is a console piece and the repaint covers it. The spring ball sits in the strip under the console and shows it.

The radar marker is a `MultiWorld` drawn with `CopyTo(OffScreen*, s, Rect*, s)` into the radar `AlignWorld`. It clips to `AlignWorld::GetPortRect` @ `0x1005a920`: the GWorld's 128 × 128 bounds minus `+0xa6` rows at the bottom. `MakeOffScreen` sets `+0xa6` to 1 for widths ≥ 32. **The marker is therefore clipped to x < 128 and y < 127.** play-1's rect `[120,88,136,104]` keeps rows 120–126.

### The scanner ball redraws its base and picture every pass

`RedBallDirect::AddToScene` @ `0x1000dab0` uses `AnimGauge::AddToScene` @ `0x1000cf40` while `+0x1c` = 0. Each pass it does four things in order:
1. It copies RedBallBase frame `+0x15a` into the ball's 100×100 offscreen in mode 0, an opaque copy.
2. It steps the door frame `+0x15c` one step toward trunc(`+0x156` · frames).
3. It runs `CheckDoors`, which swaps a pending picture in once the ball is shut, then `DrawInsideRobot`, which draws the current picture `+0x15e` whenever one is set, shut or not.
4. It copies the RedBall frame in mode 0x24.

### The Custom Level board size sprite is a centred Sprite_gdc

`MakeBoardSizeButton` @ `0x100334e0` makes a plain `Sprite_gdc` (class 0x9c) in positioning mode 0x11. It is placed like any sprite. The point is h = 320 + trunc(f32(f32(x · 64) / depth)) and v = −1 + trunc(…), and `CopyFrame` lays the frame out at left = h − (trunc(w · k) >> 1), top = v + 1 − (trunc(h · k) >> 1). For the 8 board at world (28, 0, 4), that puts the 83×83 frame at (206, 235) in the 640×460 menu, which is (206, 255) on the Mac screen. All 854 coloured pixels of the frame match menus-1 34609 there.

### The controller clock gives every entity the same delta

`Controller::ChangeTime(now)` @ `0x1005d7d0`:

```c
if (lastTime != 0) {
    dt = now - lastTime;                     // UInt32, global 0x100b8a5c
    if (netGame && dt > 600) dt = 0;         // only in network play
}
lastTime = now;                              // global 0x100b8a60
```

On the first frame `dt` keeps its previous value, which starts at 0. Outside network play, `dt` is never clamped, so a long stall produces one large step.

`Thing::UpdateThings` then calls `Do(UpdateThing, now)` on the global Thing collection (`*(r2+0x5290)`). It visits Things in slot order. A new Thing takes the lowest free slot at or above `priority × 256`, so freed slots are reused and the order is not simply creation order ([collisions.md](collisions.md) has the rule). That order changes results whenever handlers consume random numbers or interact.

`Thing::UpdateThing(thing)` @ `0x100012d0`:

```c
changed = false;
if (thing->controller && (thing->woken /*+0x26, set by the camera*/ || thing->alwaysUpdates /*+0x28*/))
    changed = thing->controller->Change(thing);
if (thing->objectID != -1) {
    if (changed || thing->forceRebuild /*+0x25*/) {
        thing->dirty = 1; thing->BuildCollisionBox();
        if (spatialIndex) spatialIndex->Add(thing);   // slot 0x18
    }
    if (--thing->updateCountdown /*+0x14*/ < 1) thing->woken = 0;
}
```

`Controller::Change(thing)` @ `0x1005d690`:

1. `thing->SetPriorPosition()`.
2. Virtual `PrivateChange(thing)` (slot 0x14) runs the entity's own logic: AI, robots, posts.
3. If the Thing still exists: `CheckNextStep()` advances its animation and state script, then `MoveBy(dt)` runs if `+0x12` is set and `RotateBy(dt)` if `+0x13` is set.

### Animation steps are timed in ticks

`Controller::CheckNextStep()` @ `0x1005dee0` walks the current animation list (`+0x18`, records of 0x16 bytes, index `+0x20`). When `lastTime >= nextStepTime (+0x22)`, it decrements the repeat count `+0x26`. When that reaches 0, it either jumps to another list (record `+0x12`/`+0x14`) or advances the index by `+0x14`. It then reloads the step (`GetStepInfo`) and sets `nextStepTime = lastTime + record.duration (+0x08)`. A step's optional method `+0x16` with argument `+0x1a` is dispatched through virtual `DoMethod` (slot 0x1c) **when that step ends**, after the next step is loaded. At most one step ends per frame. The 3D cursor's Arrow animation keeps `nextStepTime` at 1, so it advances one frame every pass, before that pass's `Project` and draw (selection-3 12474–12494). That is how state scripts drive behavior; [robots.md](robots.md) gives the exact rules.

`Controller::CheckState(id)` @ `0x1005e8c0` looks up a state script (`+0x38`, records of 0x10 bytes) by id. It changes the animation list and the state collection (999 means "the saved one"), then dispatches its method. Many game actions are state ids, for example 0x349 (board size), 0x359 (game over), 0x33b and 0x33c (arrow keys), and 0x57b (mouse up). These scripts come from the `Control Files` quilt. `re/scripts/dump_control_scripts.py` decodes every Stbl and Alst record into `re/decomp/control_scripts.txt`, and its docstring gives the record layouts.

### Movement integrates velocity and acceleration each frame

`Thing::MoveBy(UInt32 dt)` @ `0x10000780`. `RotateBy(dt)` @ `0x10000a80` is identical but uses rotation fields `+0x38`/`+0x50` and does not save the prior velocity.

```text
t = (float)dt
if accel (+0x2c,+0x30,+0x34) is all zero:
    MoveBy(v.x*t, v.y*t, v.z*t)                      // v at +0x44,+0x48,+0x4c
else per axis i:
    if accel[i] != 0:
        nv[i]  = fmadds(accel[i], t, v[i])           // fused, one rounding
        avg[i] = 0.5f * (v[i] + nv[i])
    else nv[i] = avg[i] = v[i]
    MoveBy(avg.x*t, avg.y*t, avg.z*t)
    priorVelocity (+0x94..) = v;  v = nv
```

`re/reference/gridz.mjs` exports `integrate()` and a correctly rounded `fmadds()`. Random float32 tests match exact rounding in 20,000 of 20,000 cases, while plain `Math.fround(a*b+c)` gets 54 wrong.

### Moves in a Thing's own frame

`Thing::MoveBy(x, y, z, flag)` @ `0x10000460` adds a vector to the position `+0x64..6c` with three `fadds`. **The flag is in `r7`, and Ghidra hides it.** With flag 1 the vector is in world axes. With any other value, `ComputeRelativeVector` @ `0x100019f0` first rotates it by the Thing's rotation `+0x70` (rx), `+0x74` (ry), `+0x78` (rz). `ImpetusBy` and `ImpetusTo` take the same flag. `MoveByZ(d, flag)` @ `0x10002cf0` is `MoveBy(0, 0, d, flag)`.

These callers pass flag 1 (world axes): the inner moves of `MoveBy(dt)` above, `ApplyGravity`, `GuideRobot`, the `ImpetusTo` in `HomeIn`, `FloatController`, `BounceController`, `EndlessBounce`, `CheckAutoScroll`, the `TrailSprite` effects (`Fire`, `FloatUp`, `ThrowSpark`, `ThrowPart`, `Spark`), and bullet method 0x2c4. Every other caller passes 0, including all 17 `MoveByZ` calls in robot and AI movement.

`BuildRotationMatrix` @ `0x10008510` takes a = −rx, b = −ry, c = −rz and computes `ca, sa = FastCos(a), FastSin(a)` and the same for b and c. `FastSinDegrees` and `FastCosDegrees` (`0x10014320`, `0x10014380`) call libm `sin` and `cos` on `f32(deg · f32(π/180))` and round the result to float32. The matrix is stored by rows; `fma` below is one fused `fmadds` rounding:

```text
m0 = cb·cc                     m1 = cb·sc                       m2 = sb
m4 = fma(sa, sb·cc, ca·sc)     m5 = fma(ca, cc, −(sb·(sa·sc)))   m6 = −(sa·cb)
m8 = −fma(ca, sb·cc, −(sa·sc)) m9 = fma(sb, ca·sc, sa·cc)        m10 = ca·cb
m3 = m7 = m11 = m12 = m13 = m14 = 0, m15 = 1
```

`m5` comes from `fmsubs(ca, cc, sb·(sa·sc))` and `m8` from `fnmsubs(ca, sb·cc, sa·sc)`. Each product in the formulas rounds to float32 before it enters the fused step. `RwTransformPoint` @ `0x10008150` then computes, with v = (x, y, z):

```text
x' = fma(z, m8, fma(y, m4, x·m0)) + m12
y' = fma(z, m9, fma(y, m5, x·m1)) + m13
z' = fma(z, m10, fma(y, m6, x·m2)) + m14
w  = x·m3 + y·m7 + z·m11 + m15 (in double); if w != 0, divide x', y', z' by w
```

With this matrix w is exactly 1, so the division changes nothing. **When rx and rz are 0**, as for every robot and AI piece, the move reduces to the following, with s = FastSin(ry) and c = FastCos(ry):

```text
x' = fma(z, s, f32(x·c))
y' = y
z' = fma(z, c, f32(−x·s))
```

So `MoveByZ(d)` adds `f32(d·s)` to x and `f32(d·c)` to z.

### Float precision

The code uses PowerPC single-precision instructions (`fadds`, `fmuls`, `fmadds`, `fsubs`), so every intermediate result rounds to float32. In JS, wrap every float operation in `Math.fround`, and use `fmadds()` wherever the disassembly shows `fmadds`/`fmsubs`. Integer-to-float conversion uses the `0x43300000_00000000` magic double, unsigned for `UInt32` and with `^0x80000000` for signed values. Both give exact results for ticks.

**Angles convert with the literal 0.017453, not π/180.** The degree-to-radian factor is the float `0x3c8ef998` (0.017453), stored at `0x100a3378` next to its inverse 57.29578 (`0x42652ee1`), and again at `0x100a4364`. In JS use `Math.fround(0.017453)`; `Math.PI / 180` rounds to a different float (`0x3c8efa35`).

### Title, loading, and level-summary screens

- **Title.** `PowerGridGame::ShowAbout(picr)` @ `0x100393f0` sets the background to the given PICR (`0TitleScreen.PICR`) through the scene's slot 0x4c. It also creates the stationary player (slot 0xf8, `CreateStationaryPlayer`) at (24, 10, −6.4) with rotation (0, 180, 0); the harness logs the camera at (24, 15, −6.4) on the title screen. It adds a sprite (Maker class 0x88, template 6) at (320, 230, 49407), and shows the game name. It then turns the radar off and the scene on, enters real-time mode, sets world-per-tile to 25.0, and starts the game controller's timer at 1 tick. No direct call path from it reaches the RNG.
- **Title steps.** The timer is `PowerGridGameController::PrivateChange` @ `0x10077700`. While it's positive, each frame subtracts `dt`, and when it reaches ≤ 0 it is set to 0 and the game gets state 0x191. Game Control's Stbl 1005 maps 0x191 to method 0x69, which calls `NextTitleStep`. The overshoot is lost, because each step restarts the count at 60 or 300. Each time the timer fires, `NextTitleStep` @ `0x100395d0` advances `+0xa68` and adds one item. Each item is a `SpinController` sprite (class 0x9c, template 0x25) unless noted:

| Step | Adds | Spin rate | Then waits |
| --- | --- | --- | --- |
| 1 | the `vers` 1 string at (225, 385), style 0x11; "© 1997, 1998 Green Dragon Creations, Inc." at (210, 429), style 0x10, both green (`SetForeColor(0, 0xffff, 0)`); `Builder1.PICR` at (20, 7.5, 1.4) | 5 | 60 ticks |
| 2 | `Striker1.PICR` at (25.8, −12.5, 9.1), always in scene and always updating, transfer mode 0x524 | −5 | 60 ticks |
| 3 | `Hacker2.PICR` at (31.6, 4.25, 9.1), same flags, mode 0x324 | −2.5 | 60 ticks |
| 4 | `Striker3.PICR` at (13.4, −7, 9.1), same flags, mode 0x224 | −5 | 300 ticks |
| 5 | sends state 0x321 to the game (leaves the title) | | |

  The waits are 60 ticks of summed `dt`, but a step fires on a frame boundary. A new sprite is first seen in the following frame's capture. So the gaps between arrivals on screen follow the frame times, not 60 exactly. In play-1, frames 0–5 have dt 0, 98, 44, 7, 7, 5. Step 1 fires on frame 1 (tick 1249), the first frame with dt > 0, and step 2 on frame 5 (tick 1312, count 60 − 44 − 7 − 7 − 5 = −3). Steps 3 and 4 fire on frames 15 (tick 1372) and 27 (tick 1435). The camera first wakes their sprites on frames 2, 6, 16, and 28 (ticks 1293, 1317, 1379, 1440), so steps 1 and 2 appear only 24 ticks apart on screen.
  The two title-screen draws in the capture (ticks 355 and 386) come before the first `ChangeTime` (tick 1237), so they come from launch code, not from these steps. They and the two menu draws are sound-set picks (see "Level setup order").
- **Loading.** `StartGame` @ `0x1002c000` shows `Loading2.PICR` (the Toolbots loading screen) through the scene's slot 0x4c before `PopulateLevel1`. The board appears only after setup ends.
- **Level summary.** `ShowLevelSummery` @ `0x10041030` (called from `PopulateLevel1` before the tokens) only adds text. In a saved campaign (`+0xbc6` set), it adds "Level N" at (horizontal shift + 0x26, 0x2c), with N = `GetLastLevel() + 1`. In a network game, it adds chat lines and a text line at (shift + 0x26, 0x3a). It makes no RNG calls. `ShowGameSummery` @ `0x1003f2d0` (the end-of-game screen) reaches no RNG call through direct calls.

### Screen modes 5 and 6 scale the view, not the art

The screen mode m (`GDCPrefs::GetScreenMode` @ `0x1000ba40`: the prefs word `+0x228`, 4 if above 6 or below 2, then `Window::CheckScreenMode` @ `0x1004c070`, which drops it to screenWidth / 160 when 160·m is wider than the screen) is 4 for 640×480, 5 for 800×600 and 6 for 960×720. `StartGame` @ `0x1002c000` raises anything below 4 to 4. The mode changes only these sizes and positions. Every piece of art, the projection and every console offset stays as in mode 4.

| What | Rule | m = 4 | m = 5 | m = 6 (1024×768) |
|---|---|---|---|---|
| Scene rect `+0x54` | `PGScene::SetViewOffset` @ `0x10006b30`: 160m × 120m, left = trunc(trunc((portW − 160m)/2)/32)·32, top = trunc((portH + mbar − 120m)/2) + trunc(20m/4). The port is the full-screen window's, and `GetCurrentMBarHeight` @ `0x10096ee0` returns 0 here (the frames fit only 0). | (0, 20) | (0, 25) | (32, 54) |
| View offscreen | `UseWindow(window, 160m, 81m)` (HalfScene @ `0x10004de0`, from `StartGame` at `0x1002c088`) | 640×324 | 800×405 | 960×486 |
| View on screen | `SetViewOffset(0, 0x86, m)`: scene origin + (trunc(m·0/4), 134). The 134 is not scaled. | rows 154–477 | rows 159–563 | rows 188–673, x 32–991 |
| Registration point | `GetRegistrationPoint` @ `0x10006390`: (W/2, 0) of the view rect | (320, 0) | (400, 0) | (480, 0) |
| Projection | `SetScale(64, −64, 2)` (`SetupScene`, table `0x100a4174`) in every mode, so F stays 192 at depth z/3 | | | |
| Horizontal shift `+0x6c` | `ComputeShiftH` @ `0x10006a10` (called from `StartGame` at `0x1002c1d0`, after `SetViewOffset`'s own value): (160m − console art width)/2, the art 640 wide | 0 | 80 | 160 |
| Summary centre | `ShowGameSummery` @ `0x1003f2d0`: half the view offscreen's width (`GetBounds`); signs at centre ± 100 | 320 | 400 | 480 |
| Menus and title | `ClearGame` @ `0x10033ec0`, `ClearGameToFullScreen` @ `0x10037950`: `UseWindow(160m, 115m)`, `SetViewOffset(0, 0, m)` | 640×460 | 800×575 | 960×690 |

The frames confirm the scene rect: screen-mode5-1's view ends at row 563 and screen-mode6-1's at row 673, and mode 6's ground starts at x 32.

**Console pieces sit at the scene origin plus (shift + x, y).** Pieces of Maker class 0x8a, the gauges, the radar and the bars get their point from `PGScene::OffsetToView` @ `0x100069b0` (h + scene left + shift, v + scene top). Class-0x89 pieces add the shift themselves (`GetHorizontalShift` @ `0x10006d00`). So every mode-4 console coordinate holds with the shift added: ConsoleStrip (0), the palette buttons (0x52 + 0x20k), RobotNames (570, 18), Spring Ball (459, 18), YellowRingBottom (502, 36), YellowRingTop (471, −56), YellowRingRight (640, −33), Spring (242, 41), `MakeGuages`' gauges and ball (`0x10032120`), the radar (`SetRadarOffset(0x120, 5)`, PGScene @ `0x100068e0`), `ComputeBarLocation` @ `0x10035610`, and `NewPlayer`'s ring (6, 36). Text lines live in the view: "Level N" at (shift + 0x26, 0x2c), the token count at (shift + 0x24, 0x14) and the timed game's lines at (shift + 0x23c, 0x40 and 0x4c). **The help line takes no shift.** `PopulateLevel1` calls `MakeHelpLine(0x32, 0x14, 4)` with fixed numbers.

**`MakePalette` @ `0x1002e860` adds pieces in modes 5 and 6** (`0x1002eff4` onwards):
- Mode 5: Black80.PICR at (0, 0) and at (shift + 640, 0). Mode 6: Black160.PICR at the same two points. Both are class 0x89, positioning mode 0, transfer mode 0, always in the scene, and they cover the strips beside the console art.
- Mode 4: YellowRingBottomRight.PICR is class 0x8a at `OffsetToView(640, 0x84)`. Modes 5 and 6: it is class 0x89 at (shift + 640, −1.0) instead (float `0x100a41a8`), in positioning mode 0 with transfer mode 0x24.

**The ground and culling don't depend on the mode.** `DrawBoardTilesPPC_BoardBuffer_NoRotation` @ `0x1005cb30` reads its size from the view pixmap's bounds. It starts at row H − 1 with divisor H, stops at row 32, writes W/4 words per row, and uses span = step · (W/2). The far cutoff (768 texels) comes from the board buffer, and `BuildRectangleOffsets` @ `0x100849e0` fills its table with 378 · 65536 whatever the mode. `IsLocationVisible` @ `0x10084cd0` uses the same table and the board-derived `+0x3ce` (set at `0x1008430c`). So a wider view blanks more of each far row's sides, and sprites are culled at the same ±17.34 and 36 units. Sprites clip to the view's own [0, 160m) × [0, 81m) in every mode, because the alignment gap is added to both the clip bounds and the sprite rects (see "Clipped sprites keep the source rows").

## Input

The human's piece, its move keys and clamp, and how the camera follows it are in [player.md](player.md).

- **Keyboard events.** `HandleEvent` @ `0x10010bd0` sends key-down and auto-key events without Command to `HandleKeyDown` @ `0x10010b50`, which calls the game's virtual `HandleKeyDown(keyCode, charCode)` (slot 0x78). In `PowerGridGame` @ `0x100432f0`, that handler only edits the network chat line. Gameplay keys are polled instead.
- **Polled keys.** Each frame reads a `GetKeys` snapshot. In `CheckArrowKeys` @ `0x10040a90`, KeyMap byte 15 bit 6 (key code 0x7E, up arrow) sends state 0x33b to the game controller, and bit 5 (0x7D, down arrow) sends 0x33c. Key code `k` lives in byte `k >> 3`, bit `k & 7`. More polled keys live in `UIPGController::CheckDisplayKeys` (open item).
- **Mouse.** `HandleMouseDown` @ `0x100109a0` routes content clicks to the game's virtual `DoClick(point)`. `PowerGridGame::GetMousePosition` @ `0x10045760` and `CheckClickedThing` implement picking. Holding the button is polled with `StillDown()` while `+0x368` is set, and release sends state 0x57b.
- **Suspend and resume** (OS event 15) pause and unpause the game and save and restore real-time mode. The menu bar section below has the exact rules.

### The menu bar has four menus, and the same handlers run in game and in the front end

`SetUpMenus` @ `0x1000f760` inserts MENU 128 (Apple, with `AppendResMenu('DRVR')`), 129 (File), 130 (Edit), and, when the resource exists, 131 (a screen-options menu), 132 (Sound), and 133 (Controls). The file has no MENU 131 or 132, so their setup and handlers are dead code. **The game makes no Help menu.** A Help menu in a capture comes from the system and reaches `HandleMenu` @ `0x1000fbe0` with a negative menu id, which it ignores.

| Menu | Item | Key | Handler |
|---|---|---|---|
| Apple 128 | 1 About Gridz... | | `Game::AboutGame` (slot 0x3c) shows the About dialog with `vers` 1's string or the registration text. Then it calls `Refresh` (slot 0x20) and `AdjustMenus`. |
| | 2 separator (disabled) | | |
| | 3+ desk accessories | | Ignored. |
| File 129 | 1 Pause | ⌘P | Toggles pause. See below. |
| | 2 separator (disabled) | | |
| | 3 Quit | ⌘Q | Unpauses if paused (the check mark stays), then calls `CheckState(0x353)` on the game. In GameRanger net play it sends 0x35a instead, which Game Control doesn't list. |
| Edit 130 | 1 Undo, 3 Cut, 4 Copy, 5 Paste, 6 Clear | ⌘Z ⌘X ⌘C ⌘V | Nothing. They are enabled only while a desk accessory window is in front. |
| | 2, 7 separators (disabled) | | |
| | 8 Serial Number | | `GDCPrefs::InvalidateSerialNumber`, nag counter `0x100b7c64 = 10`, then `CheckState(9)`. |
| Controls 133 | 1 Use Default Controls | | `GDCPrefs::SetDefaultControls`, then `GetControls` into the key table `0x100b7798` ([player.md](player.md)). No check mark. |
| | 2 Set Custom Controls | | Copies the saved table into `0x100b7798` and runs `DoCustomControlsDialog`. Then it redraws the scene (`HalfScene` slot 0x24). OK saves the table (`SetControls`). Cancel reloads the saved table. |
| | 3 separator (disabled) | | |
| | 4 Set InputSprocket Controls | | Always disabled: `IsISpInstalled` @ `0x10096d40` returns 0. `ConfigureISp` is empty. |

Controls items go through `PowerGridGame::HandleOptionMenu(200 + item)` @ `0x100411a0`. None of them change game state other than the key table.

**Enabling.** The resources enable every item except the separators. `AdjustMenus` @ `0x1000fb20` runs before every `MenuSelect` or `MenuKey` and after About. It sets Edit items 1 and 3–6 to "front window kind < 0" (a desk accessory) and item 8 to the opposite. With the game window in front, **Undo through Clear are disabled and Serial Number is enabled.** Nothing else is ever enabled or disabled, so Pause, Quit, About, and Controls 1–2 work in every screen, including the title and the main menu.

**Command keys.** A key-down or auto-key with Command calls `AdjustMenus`, then `MenuKey(charCode)`, then `HandleMenu`. ⌘P and ⌘Q are the only command keys that do anything, because the Edit keys hit disabled items.

**Pause and its check mark.** Only `HandleMenu` sets the mark (✓, character 0x12). The handler reads the real pause flag (`Game+0x254`), not the mark:

```c
if (!game->IsGamePaused()) {            // pause
    SetItemMark(fileMenu, 1, 0x12);
    game->SetPaused(1); game->SetNetworkPause(1);
    savedRealTime(0x100b7713) = realTime(0x100b7716); realTime = 0;
} else {                                // resume
    SetItemMark(fileMenu, 1, 0);
    game->SetPaused(0); game->SetNetworkPause(0);
    game->Refresh();                    // slot 0x20
    realTime = savedRealTime;
}
ShowCursor();                           // both branches
```

`SetPaused(p)` stores `+0x254 = p` and pauses or resumes the sound system. Three other paths change the pause flag without touching the mark, so **the mark can disagree with the game**:

- Quit unpauses before `CheckState(0x353)`. If the game stays open, the mark stays checked.
- `PowerGridGame::ClearGame` @ `0x10033cd0` calls `SetPaused(0)`, and every screen change runs it. It doesn't restore real-time mode.
- Suspend (OS event 15, suspend) calls `DrawMenuBar`. If the game isn't paused, it calls `SetPaused(1)`, saves real-time mode, clears it, and sets the auto-pause flag `0x100b7712`. Resume calls `SetPaused(0)` only when that flag is set, then restores real-time mode and clears the flag. A game paused from the menu stays paused after a resume. Either way, resume calls `Refresh`.

When the mark is stale, the next Pause still toggles on the real flag. For example, with the mark checked and the game running, Pause leaves the mark checked and pauses the game.

**What Quit does depends on the screen.** `SpriteGame::CheckState(0x353)` goes to Game Control:

- In play (Stbl 1001), it moves to Stbl 1002 and runs method 403 (0x193): `FadeGammaOut`, clear `+0xa62`, `ClearGame`, `EndNetGame`, and `ShowChoices` (the main menu). **⌘Q in a game returns to the main menu.**
- In every other table, it runs method 404 (0x194): `FadeGammaOut`, `ClearGame`, and `SetProgramDone`. The app quits.

**Serial Number.** `SpriteGame::CheckState` checks registration for every state except 0x353. When the game isn't registered, it increments `0x100b7c64`, and above 2 it shows the registration dialog. Cancel calls `Terminate`. Serial Number scrambles the saved serial (adds `'7'` to prefs byte 0x205), sets the counter to 10, and sends state 9, so the dialog appears at once. Unregistered, `CheckRegistration` also counts `Game+0x38` down per check and sends 0x353 at 0. Game Control has no state 9. A clone should treat the game as registered and can make Serial Number do nothing.

**Polling after a menu.** `HandleMenu` returns 100. A menu-bar click returns 103 from `HandleMouseDown`, and a command key returns 100. The event loop then calls `WaitNextEvent` on that many passes ([Main loop](#main-loop-and-timing)). This doesn't change game state.

Input takes effect on the frame in which the loop sees it. A replay must record input per frame, not per tick.

## Random numbers

### Toolbox `Random()`

Gridz calls the Carbon `Random()` trap. Its algorithm comes from Apple's `QuickDraw/Util.a`:

```text
randSeed = (randSeed * 16807) mod 2147483647     // Park-Miller, Schrage's method
r = low 16 bits of randSeed, as a signed short
if r == -32768: r = 0                             // range -32767..32767
```

`qdRandom()` in `re/reference/gridz.mjs` transcribes the 68k code. It matches a plain BigInt Lehmer step over 160,000 steps from eight starting seeds, and it reaches the published checkpoint of 1043618065 after 10,000 steps from seed 1. The first values from seed 1 are 16807, 15089, -21287, 3114, -18558.

### Game wrappers

```c
short GetRandom(short range)                       // @ 0x10013180
{ short r = Random(); return (short)(((UInt32)abs(r) * range) >> 15); }   // 0..range-1

short GetRandomFromSeed(short range, long *seed)   // @ 0x100131f0
{ save = GetQDGlobalsRandomSeed(); SetQDGlobalsRandomSeed(*seed);
  r = Random(); *seed = GetQDGlobalsRandomSeed(); SetQDGlobalsRandomSeed(save);
  return (short)(((UInt32)abs(r) * range) >> 15); }
```

Three functions call `Random()` directly and use its sign or raw value: `RobotWorkerController::DoRandomMove` @ `0x10065ba0` (three calls), `Board::FindFarthestEmptyPostPlace` @ `0x10081080`, and `RandomController::PrivateChange` @ `0x1006da00`. These also advance the global seed.

### Seeding

- **The global seed is never set by the game.** `SetQDGlobalsRandomSeed` appears only inside `GetRandomFromSeed`, which restores the old value. The global stream therefore starts at `InitGraf`'s default of **1** and continues for the whole session, across menus and levels. Every `GetRandom` call anywhere advances it, including level setup, AI decisions, token placement, and robot behavior. **Confirmed in the emulator under Mac OS 9.2.2:** the first results are 16807, 15089, −21287, 3114, −18558, −9528, −28968, 2558, 12099, 1101. The first two are drawn on the title screen, the rest during new-game setup and level 1 (`harness/captures/new-game-1/hooks.jsonl` lists all calls with their frames). Still unverified: that CarbonLib on Mac OS X also starts at 1.
- **Per-object streams.** `BulletController::DoMethod` (@ `0x1006a330`, draws at `0x1006a390`) draws twice from the controller's private seed `+0x72` with `GetRandomFromSeed(31, &seed)` and offsets the shot by `0.01·(r − 15)` on each axis, at most ±0.15 units (robots.md, Bullets). **Offline, nothing initializes that seed.** `Controller::SetObjectID(id)` @ `0x1005fb30` sets `+0x72 = id`, but it is the virtual slot 0x10 override that only the network alias code (`MakeAlias`) calls. Neither the `Controller` constructor @ `0x1005d520` nor `SetController`/`SetControlledThing` writes `+0x72`, and no other store to a bullet controller's `+0x72` exists (the only other one is in `RobotWorkerController`'s constructor). `operator new` (`0x1009c350` → `0x1009d790`) does not clear memory. So each pooled bullet's stream starts from whatever the heap held when `TestBullets` built the pool, and it advances by two draws per scattered shot.

**The starting seeds come from the emulator** (`harness/captures/bullet-seeds-1`, `pools.jsonl` and `bullet-seeds.jsonl`). `PopulateLevel1` builds a new pool of 50 bullets each level with `TestBullets("Bullet Control", 0x32)`, in the collection at `0x100b8ae0` (`r2+0x6710`). **The values depend on what ran earlier in the session, not on the level number.** A session's first level, whatever its number, gets this pool; 35 dumps confirm it, covering new games poked to start on each of levels 1–31 and four other captures. All 35 had the same collection, the same 50 Things, and the same values except at indices 16 and 41. The +0x72 words, by index, are:

```text
 0- 9  49494848 6d6d6c6c 73737272 55555454 00000008 00000008 654f7665 000040f9 00000000 00000000
10-19  00000000 00004334 00000000 00000008 c6c80dbb 00000000 0000ff98 00000000 00000000 5bf80000
20-29  0000439f 6fc80dd8 00000000 00000008 13b80dd9 00000000 00000008 00000000 8f8f8f8f 8f8f8fdc
30-39  ffffffff dddddddd ffffffff 5f080dd8 67676666 cccccccc 00000008 00000000 00000008 a4f80dd8
40-49  00000000 0000ffc9 0000fdfd 00000000 00000008 00000000 00000008 00000000 00000008 b7b80dd8
```

- **Indices 16 and 41 vary between runs.** Across the 35 first-level dumps, index 16 was 0xff92, 0xff93, 0xff94, 0xff98, 0xffb6, or 0xffb7, and index 41 was 0xffb9 to 0xffbd, 0xffc9, or 0xffcb. The list above shows one run's values. A clone can use any of them, since a shot reaches index 41 only with 9 bullets out at once.
- **A cold boot gives different values, so the list above only holds for the harness's snapshot.** All the dumps above start from one emulator snapshot. A live cold boot (`pools.jsonl` run `cold-boot-2`) put the TOC at 0xdbaac40 and the pool collection at 0xdbe0910, with the Things about 0x30000 higher. Only 27 of 50 seeds matched: indices 0–13, 15–18, 20, 22, 23, 25–27, and 44–46. Several of the others are halves of heap pointers that moved with the heap, for example index 14: 0xc4f80dbe instead of 0xc6c80dbb. From index 41 up, the snapshot's words appear 8 places later: cold-boot 41–47 hold what the snapshot has at 33–39. So the memory behind each pool slot also changed. Index 49, the first bullet fired, was 0x0000fff9 instead of 0xb7b80dd8. The cold-boot pool is: 49494848 6d6d6c6c 73737272 55555454 00000008 00000008 654f7665 000040f9 00000000 00000000 00000000 00004334 00000000 00000008 c4f80dbe 00000000 0000ff98 00000000 00000000 5a280000 0000439f 6df80ddb 00000000 00000008 03d80ddc 00000000 00000008 00000000 008fdbdb 00000000 8fdddddd 00000000 dbdcdc00 db6b6b6b 00000000 6b6b6b6b 00000000 2afbfb81 ffffffff ffffffff 00dfdfdf 5d380ddb 67676666 cccccccc 00000008 00000000 00000008 a3280ddb 00000000 0000fff9. **Bullet scatter on a real machine therefore can't be reproduced exactly.** A clone that must match the harness captures should use the snapshot list above. Otherwise any of these lists is as faithful as another.
- **A later level in the same session inherits the heap the earlier levels left,** so its pool is not a per-level constant. The only sample is hacker-1's level 2, reached by winning level 1 (new collection `0xdbb0d80`, tick 13943), and it depends on how level 1 was played: cdcdcccc afafaeae 91919090 73737272 4f4f4e4e 55555454 37373636 13131212 36373839 00000000 aa00eb00 00000000 00000000 ccccffff 99993333 33339999 ffffffff 00003333 91919090 97979696 73737272 55555454 37373636 00000000 00000000 00000000 00000000 00000000 6b8f8f8f 0000ff1a 00310000 00000000 00004389 7f000000 00000000 60004070 00003f80 01920000 00000000 00019b49 0000ff1a 00000000 00000000 00000000 002a0000 00000000 00000000 00000000 79797878 5b5b0000. No other later-level pool has been captured.
- **A later level's seeds can't be derived from game state.** `harness/captures/hacker-1` logs every `operator new`/`delete` and `NewPtr`/`NewHandle` call from the level-1 pool to the level-2 pool (`allocs.jsonl`), and the 50 seed words at four points (`seed-snapshots.jsonl`). `re/scripts/trace-bullet-seed-origins.py` attributes each seed to the memory it reuses. All 50 seeds already have their level-2 values at `PrivateClearGame`. 47 already had them on the last level-1 frame, while the old objects were still alive. They come from:
  - **22 seeds (0–15, 20–22, 38, 43, 49) lie in 64 KB MSL malloc chunks** (`NewPtr` from `0x1009ddc0`), in bytes no logged `new` block covered. They hold leftover graphics and text data: 16-bit colour ramps, colour-cube RGB components (0x3333/0x9999/0xcccc/0xffff), and the ASCII text "6789".
  - **23 seeds (16–19, 23–26, 29–37, 40–42, 44–46) are fields of 2D overlay objects** freed at the level clear: `Foreground` (284 bytes), `ForegroundDirect` (304 bytes), and `TextBackground` (554 bytes). Seeds 29 and 40 are a Foreground's offset 0x12, which still changed after the last gameplay frame (0xff4a → 0xff1a) while the summary screen ran. The engine models none of these objects.
  - **3 seeds (28, 39, 47) are plain 118-byte `Controller` blocks.** Seed 39 also changed during the summary screen.
  - **Seed 48** is offset 0x62 of the Enslaver's `ArmController`. No constructor in its class chain writes that offset, so it holds uninitialized bytes from before the arm existed (0x79797878).
  - **Seed 27** is offset 0x82 of a level-1 `PieceSprite`, value 0. It is the only one that is a game-object field.

  Placement also depends on the exact state of MSL `malloc` and the Mac Memory Manager. Between the two pools, the original made about 7,800 allocation calls, most of them by the display and toolbox code. And the cold-boot run shows the heap layout itself changes between boots. So a clone can't compute these seeds. Treat a later level's bullet seeds as unknown, and take them from a capture when one is replayed.
- **Shots use the pool from the end.** `FireBullet` takes the last bullet, so the first shots use indices 49, 48, 47, …. A recycled bullet goes back on the end with its seed where it left off. Index 16 is used only when 34 bullets are out at once, and index 41 when 9 are.
- **Each scattered shot draws twice:** `GetRandomFromSeed(31)` from `0x1006a3a4`, then from `0x1006a3e4`, in the same frame. For example, index 49 goes 0xb7b80dd8 → 0x14953e23 (result 15) → 0x52227663 (result 28). Seeds at or above 2^31 go through `Random` unchanged as 32-bit values. **A seed of 0 stays 0 and always returns 0**, so those bullets always scatter by −0.15 on both axes.
- `re/scripts/check-bullet-seeds.mjs` replays all 46 logged draws through `getRandomFromSeed()` in `re/reference/gridz.mjs`. It checks that each starting seed is the dumped value or the previous draw's result on that bullet. All 46 match.

There are 42 `GetRandom` call sites. The ones that shape a level are listed with each mechanic below. The full list is `grep -n "_GetRandom(" re/decomp/raw/all.c`.

## Levels

### `Lvls` 1000 holds the 31 campaign levels

The resource (`Gridz.rsrc`, `Lvls` id 1000, named "Game Progression") is a big-endian `short count` followed by `count` records of 11 shorts:

| # | Field | Stored at (PowerGridGame) | Meaning |
| --- | --- | --- | --- |
| 0 | board size | `+0x31c` | Tiles per side: 8, 16, or 32 |
| 1 | enemies | `+0x316` (as value + 1) | Computer players. `+0x316` counts all players including you; clamped to 10 |
| 2 | tokens | `+0xab0` | Token rings placed on the board |
| 3 | AI move time min | `+0x324` | Ticks; see `SetMoveTime` |
| 4 | AI move time max | `+0x326` | |
| 5-10 | robot levels | `+0x328..+0x332` | Six values shuffled into each AI's builder, striker, and hacker level range |

`PowerGridGame::LoadNextLevel()` @ `0x1003f070` loads record `SavedGameFile::GetLastLevel()`: the 0-based short at `SavedGameFile+0x15c`, reached through `PowerGridGame+0xbc6`. A new game starts it at 0, and only `ShowGameSummery` advances it (`NextLevel` @ `0x10048840`, +1). The save file's data fork holds it at byte offset `0x104` (big-endian), after a 2-byte version, a 256-byte name, and a 2-byte colour (`PGSavedGameFile::ReadSavedGameData` @ `0x100939c0`). The game has no level-select or cheat key. To start on level N, set that short to N − 1 before `LoadNextLevel` runs. The Custom Level screen's token count is not a level select; see "Tokens, robot choices, and custom levels" below. `AnotherLevel()` @ `0x10040290` marks the game finished after the last record (index `count-1`) and then sets `+0xa5b`, which plays the reward sequence.

```text
size en tok  min max  r0 r1 r2 r3 r4 r5
   8  1   3   40  40   1  1  1  0  0  0     level 1
   8  2   3   40  40   1  1  1  0  0  0
   8  1   4   30  40   1  1  1  2  0  0
   8  2   5   30  40   1  1  1  2  0  0
  16  1   6   35  35   1  2  1  2  1  0
  16  2   9   35  35   1  2  1  3  1  0
   8  3   4   30  35   1  3  1  3  1  2
  16  3   7   30  35   1  2  1  4  1  0
  16  4   6   30  35   1  3  1  3  1  3
  16  6   8   25  30   1  3  1  4  1  2     level 10
  16  4   7   20  25   1  4  1  3  1  3
  16  8  10   20  25   2  4  2  3  1  3
  32  3  15   20  25   2  3  4  3  1  3
   8  6   3   20  25   1  3  1  4  1  5
  16  6  10   20  25   1  4  2  4  2  4
  16  3  15   20  20   2  3  3  4  2  5
  16  3  15   20  20   2  5  3  4  2  4
  32  6  20   20  20   3  4  2  5  2  5
  32  1  20   20  20   2  5  2  5  3  5
  32  9   4   15  15   4  5  2  5  3  5     level 20
   8  9   0   15  15   1  5  1  5  1  5
  16  9   0   15  15   3  5  2  5  3  5
  16  3   0   10  15   3  5  2  5  3  5
  16  5   0   10  10   3  5  2  5  3  5
  32  3   0   10  10   4  5  2  3  2  5
  32  5   0   10  10   4  5  2  3  2  5
  32  7   0   10  10   4  5  2  3  2  5
  32  1   0   10  10   1  5  1  5  1  5
  16  2   0   10  10   1  5  1  5  1  5
  16  4   0    5  10   2  5  2  5  2  5     level 30
   8  1   1    1   1   1  1  1  1  1  1     record 31: end marker / reward level
```

### Custom games roll their AI levels from the player's tokens

A custom level has no `Lvls` record. `AnotherLevel` builds one from the Custom Level screen's token count; the rule and its random draws are in "Tokens, robot choices, and custom levels" below.

### Level setup order

`PowerGridGame::PopulateLevel1()` @ `0x1002c420`, in order. Steps 4, 5, and 6 consume the global random stream.

1. Game-over flags cleared. Energy accumulation rate `+0xa70 = 35`. Tile total `+0xa72 = size²`. Board built (`TestFastBoard`).
2. Players clamped to 10. The percent game sets its target `+0x334 = 66`; other game types set 0. The flag game calls `MakeFlags()`.
3. `NewPlayer()` creates the human as player 1.
4. `CreateOtherPlayer(p, aiType)` for p = 2..players. For AI types 2 and 3, `SetMoveTime(min, max)` stores `min + GetRandom(max-min+1)` when `min < max`, then `SetRobotLevels(&r0)` runs (below).
5. Gauges, then the palette, then templates. **`MakePalette` draws one raw `Random()` per button**: `MakePaletteButton` @ `0x10035f70` sets each button's blink timer to `20 + trunc(r·30/65536)` (`PGButtonController::SetTimer`). Offline it builds 10 buttons (2, then 6 in a loop, then 2), so 10 draws. The timers only drive the palette display. Then, for each player: home tile (`Board::CreateHomeTile`), then `MakeRobot(0x37, owner, homeTileCenter)`, the home robot.
6. `SetMapColors`, then `MakeTokens()`. For each token, it repeats `RandomTile()` (`x = GetRandom(size)`, `y = GetRandom(size)`) until the tile is not near a home tile and holds no token.

**Draw order in the `new-game-1` capture, by caller** (the harness logged each call's return addresses):

| Draws (0-based) | Ticks | Caller |
| --- | --- | --- |
| 0–1 | 355, 386 | launch, through code+0x12c54 (one `GetRandom` site called from four places, under code+0x2dfc4 and code+0x2d178) |
| 2–3 | 1757, 2536 | menus, through code+0x12c54 (under code+0x3748c and code+0x3e9d4) |
| 4–7 | 5605–5606 | `CreateOtherPlayer`: AI constructor (3), `SetRobotLevels` (1) |
| 8–17 | 9109–9202 | `MakePalette`: 10 button timers, raw `Random()` from code+0x36118 |
| 18–31 | 9601–9675 | `MakeTokens`: 7 `RandomTile` pairs (code+0x3427c, code+0x3428c, under code+0x3b974) for 3 tokens; 2 pairs are rejected. Tokens land at tiles (3, 4), (3, 6), and (6, 4) |
| 32–33 | 9717 | first game frame: the AI's random move |

So no draws happen between level setup and the first frame other than these. Code+0x12c54 is the return address inside `PGSoundSystem::InitSoundSet` @ `0x10012bb0` (`GetRandom(6)` when the `Slst` resource's second short is −2), so all four title and menu draws pick a random sound set each time a set is loaded.

`AIPGController4::SetRobotLevels(short a[6])` @ `0x10064ae0`:

```c
s = GetRandom(6);
for (n = 0; ; ) {                      // find a zero entry, at most 6 probes
    if (a[s] == 0) break;
    if (++s > 5) s = 0;
    if (++n > 5) break;
}
// rotate the array starting at s into three (lo, hi) pairs
builderLo  = a[s];   strikerLo = a[s+1]; hackerLo = a[s+2];
builderHi  = a[s+3]; strikerHi = a[s+4]; hackerHi = a[s+5];   // indices mod 6
// each pair is swapped so lo <= hi; builder is then forced to {lo=1} or {hi=1}
builderCost = robotCost[0x28];
strikerCost = robotCost[0x2c + (strikerLo ? strikerLo : strikerHi)];
hackerCost  = robotCost[0x31 + (hackerLo ? hackerLo : hackerHi)];
```

Note the probe counter is checked after the step, exactly as written. Copy the loop as is.

### Starting tiles

`GetStartingPosition(player)` @ `0x10039980`: player 1 starts at tile `(size-2, size-2)`. Other players start at corners and edge midpoints, chosen by a jump table keyed by player count and player number. The full table is in [collisions.md](collisions.md), under "Starting positions".

## Tokens, robot choices, and custom levels

**Tokens never pay for anything. They are a budget for choosing robots between levels, and in a custom level they also set how strong the computer players' robots are.** The game keeps a token bank: a collection at `PowerGridGame+0xa78`, whose item `p − 1` is what player `p` carries into the next level. Only item 0, the human's, matters offline.

### Tokens on the board change hands with their tile

`MakeTokens` puts `+0xab0` tokens on the board (Lvls field 2; 0 in a custom level). Each runs a `TokenController` (Token Control script) and, every update, reads the owner of the tile under it:

- Owned by player `o`: state 0x7d1 and `+0x7e = o`. In Stbl 1000 that runs method 701, which plays 0x6987 and calls `AddToken` on player `+0x7e` (`PlayerPieceSprite+0x186` += 1), then moves to Stbl 1001.
- Unowned: state 0x7d2. In Stbl 1001 that runs method 702, which plays 0x6988 and calls `RemoveToken` on player `+0x7e` (`+0x186` −= 1), then moves back to Stbl 1000. `+0x7e` is then cleared.

Stbl 1001 has no entry for 0x7d1, so **a tile taken straight from one owner by another moves the token without crediting the new owner, but `+0x7e` already names the new owner.** When that tile later becomes unowned, the new owner loses a token it never gained. `+0x186` is a short and can go negative.

Each player piece holds two counts: `+0x184`, the tokens carried in (`SetTokens(bank item p − 1)` in `NewPlayer` and `CreateOtherPlayer`), and `+0x186`, the tokens held on this level. No game code reads them except the summary and the bank (below). The AI never looks at tokens.

**A token spins 6° per tick about y.** `TokenController`'s constructor @ `0x10079c30` sets the spin rate `+0x76` to 6.0 (TOC r2−0x7044 → `0x100a4868`, which replaces SpinController's default of 1.0). It leaves SpinController's axis flags as they are: `+0x7a` = 0, `+0x7b` = 1, `+0x7c` = 0, so only y turns. Each update, `TokenController::PrivateChange` @ `0x10079d40` checks the tile owner, then `SpinController::PrivateChange` @ `0x1006ffa0` calls `RotateBy(0, f32(dt · 6.0), 0)`, with dt the global at `0x100b8a5c`. `Thing::RotateBy` @ `0x100005e0` adds to the stored angle (no matrix): `+0x74 = f32(AddAngle(+0x74, d))`. `AddAngle` @ `0x10013990` works like this, with v = f32(a + b):
- if v < 0, v = f32(360 · (1 − trunc(v / 360)) + v);
- then v < 360 returns v;
- anything else returns −f32(360 · trunc(v / 360) − v).

**A token's ring takes its owner's colour only between animation steps.** A token is a PieceSprite (class 0x9f), so its transfer mode `+0xf6` has three writers:
- `TokenController::PrivateChange` sets `+0xf6 = GetPlayerColor(tileOwner) | 0x24` while the tile under the token has an owner. An unowned tile skips this, so `+0xf6` keeps its last value.
- Each animation step calls `GetStepInfo` @ `0x1005ec80`, which calls the sprite's `SetFrame(step +0xe, step +0x10)` (vtable slot 0x6c). For a PieceSprite that is `PieceSprite::SetFrame` @ `0x10089300`, which passes the mode through `AdjustTransferMode` @ `0x10089830`: `+0x136 = GetPlayerColor(+0x134)`, and the result is `+0x136 | mode`. Then `Sprite_gdc::SetFrame` @ `0x10085840` stores it in `+0xf6`, because the mode isn't −1. A token's own owner `+0x134` stays 0: the PieceSprite constructor sets it, and `MakeTokens` @ `0x1003b930` never calls `SetOwner`. `GetPlayerColor(0)` asks for collection index −1, which `Collection_gdc::Get` rejects, so it returns 0. Every step therefore stores plain 0x24, the art's own red.
- The `Sprite_gdc` constructor sets 0x24.

`SetAnimation` (reached through `ChangeAnimList`) only sets the sheet `+0xf2` and the frame count. It never touches the mode. Nothing else writes a token's mode: of the other `SetTransferMode` callers, `SetPlayerColor` changes only the options-screen swatches, and the other `AdjustTransferMode` caller is `PlayerPieceSprite::SetOwner`.

Within one update the order is as follows. `Controller::Change` @ `0x1005d690` calls `PrivateChange` (vtable slot 0x14), then `CheckNextStep` @ `0x1005dee0` if the Thing still has an id. `TokenController::PrivateChange` calls `SetTransferMode` first, then `CheckState(0x7d1)` (owned) or `CheckState(0x7d2)` (unowned), then the spin. Token Control has two state tables:
- Stbl 1000 maps 2001 to Alst 1001 and Stbl 1001.
- Stbl 1001 maps 2002 to Alst 1000 and Stbl 1000.

When a state changes the table, `CheckState` runs `ChangeAnimList`, then `GetStepInfo` (which calls `SetFrame(0, 0x24)`), then `ChangeSteps`. That stores 0x24 in the same update, right after `SetTransferMode`, and sets the deadline `+0x22 = now + ticks`. A state with no entry in the current table does nothing, so this happens only on the update when the token is captured or freed.

`CheckNextStep` does nothing while `now` (global `0x100b8a60`) is less than `+0x22`. When the deadline has passed, it decrements the repeat count `+0x26`. Both Alsts have a count of 0, so the count drops below 1 every time. The step then advances by +1, which wraps back to step 0, and `GetStepInfo` calls `SetFrame(0, 0x24)` again. `ChangeSteps` then sets `+0x22 = now + ticks`, measured from the current tick, not from the old deadline. The step's method (`+0x16`) is 0, so nothing more runs.

For an owned token, `+0xf6` at draw time is therefore:
- `color | 0x24` when that update's `CheckNextStep` didn't fire;
- plain 0x24 (no remap, the art's red) on the update when the token was captured, and on each update where `now ≥ +0x22` (Alst 1001: at least 10 ticks after the last reset).

The next update's `PrivateChange` restores the colour. A freed token gets 0x24 from the 2002 transition and keeps it. A token captured from one player by another stays in Stbl 1001, so it takes the new colour on its next update.

### The summary banks tokens only after a win

`ShowGameSummery` @ `0x1003f2d0` (Game Control state 0x359, method 0x1b0). When player 1 won (`+0xa5e == 1`) and this is not the reward level:

1. Lines show tokens carried in (`+0x184`), tokens captured (`+0x186`, or "`%d (%d left on board)`" with `+0xab0 − +0x186` when they differ), the total, and percent owned.
2. With a saved campaign (`+0xbc6`): `NextLevel` (+1), then the save file gets tokens `+0x184 + +0x186`, the six robot choices `+0xa9c`, difficulty `+0xa60`, timed posts, and hacker blips.
3. `SavePlayerTokens` @ `0x1003ba90` clears the bank and appends `+0x184 + +0x186` for every player piece in player order.

After a loss nothing is banked, the level counter stays, and Try Again replays the level with the same bank. `AnotherLevel` empties the bank (sets item 0 to 0) when the finished level was the last record.

### Done after a loss goes back to the main menu, but the original crashes there

**Done on the summary sends state 0x353, the same state as File → Quit.** `ShowGameSummery` makes it with `MakeButton(…, 0x353)` (End Game Button Control). The summary leaves Game Control in Stbl 1001, where 0x353 moves to Stbl 1002 and runs method 403: `FadeGammaOut`, `ClearGame`, `EndNetGame` and `ShowChoices`, the main menu. ⌘Q in play takes this route and works in menus-2. The only difference is where the state is sent from. Done's button-up comes from `Game::Update` @ `0x10027070` (`CheckState(0x57b)` on the button, after the frame's `PrivateUpdate`), and the call chain then returns through `Controller::CheckState` @ `0x1005e8c0`, which ends with the `DoMethod` call. So nothing on that return path reads a freed object.

**In token-lost-1 Gridz quits with error type 2 after this Done, with or without hooks.** The teardown starts at 25536, the tick of the button-up. A loss leaves dangling pointers. `PlayerHasLost` → `RemovePieces` @ `0x10089a40` → `RemovePiece` deletes every class-0x9f Thing player 1 owns with `operator delete`, at 24566–24587. Those include its robots, the home robot, the Enslaver arm pieces left from setup's preview robots, and the tool icon over the cursor. Nothing removes them from what still points at them:
- the robots' sensors, whose FollowControllers keep their targets;
- the selector's selection list (`UIPGSelector+0xf8`).

The tool icon is safe, because `CheckGameOver` clears `Game+0x354` once player 1 has lost. Normal robot deaths leave the same kind of pointers, and the code relies on freed memory still reading object id −1.

**The fault is a call through a freed whip piece.** The harness replayed token-lost-1 with breakpoints on the DSI and ISI vectors. The first fault from Gridz code is a DSI at tick 25550, 73 ticks after Done's button-up:
- SRR0 is the cross-TOC glue `0x100a3200`, and LR is `0x10001f68`. So the faulting call is the slot-0x3c call (`PrivateUseThing`) at the end of `Thing::UseThing` @ `0x10001e90`, on the `UseThing(0)` path (r30 = 0).
- r3 = r29 = `0xe0f0450`, which is id 1448 in token-lost-1's `object-ids.jsonl`. It is the second of the nine whip pieces (PieceSprites 1446, 1448, …) that `ArmController::MakeWhip` @ `0x1007afe0` made at tick 9190–9195 for setup's preview Enslaver. The arm Thing (1444) and its ArmController (1445) are never freed. `RemovePieces` freed the whip pieces at 24577–24582, after `PlayerHasLost`, because they belong to player 1.
- At the fault the block's first 0x100 bytes are zero. The vtable is 0, so the glue loads its TVector from low memory (r12 = DAR = 0x28000000).

**Zeroed memory defeats the id check.** The code expects a freed object to read id −1 (`+6`), but this block's id reads 0. `UnuseTheObject` @ `0x10013f10` and `Board::RemovePlayer` check only `id != −1`, so they pass. (`RemovePiece` also checks class 0x9f, which a zeroed block fails.) Before the final call, `UseThing(0)` also sees `+0x20 = 0`, not −1, so it calls `Area::RemoveThing` and removes in-use slot 0. `ValidateObjectID` (id equals the stored id), which `ArmController::DisposeWhip` uses, would reject the block. So the stale pointer is not the ArmController's whip array, unless the block was zeroed between its check and the call.

**The caller is not yet known.** It still holds 1448 when Done tears the level down. The teardown's `UseThing(0)` callers on lists of Things are:
- `DisposeInUseThings` @ `0x100021f0` (the in-use list, through `UnuseTheObject`);
- `DisposeSensors`, `DisposeTrails`, `DisposeBullets` and `FlushPostThingsCollection` (the same callback on their pools);
- `Board::RemovePlayer` (tile pointers).

The saved LR one frame up from the faulting `UseThing` decides it. After a won level the same teardown does not fault (win-1). That fits, since only a loss frees player 1's pieces before Done. ⌘Q on the lost summary also returns to the main menu safely.

A clone does what Done is meant to do: it clears the game and shows the main menu, as ⌘Q in play does. It does not reproduce the crash.

### The robot choice screen appears with 5 or more tokens

Next Level (state 0x354) and Try Again (0x355) both run game method 0x1ba: `AnotherLevel` @ `0x10040290`, then, if it returns true, `CheckRobotOptions` @ `0x1003eea0`. If it returns false the game goes back to the main menu (state 0x333).

`CheckRobotOptions` reads bank item 0. **Below 5 tokens** it sets the six choices to Builder I, Striker I, Hacker I and three empty slots (commands 0x759, 0x75e, 0x763, 0, 0, 0) and starts the level. Otherwise it shows `ShowRobotOptions` @ `0x1003bb40` (Game Control Stbl 1012):

- The budget `+0xaa8` = bank item 0, spent `+0xaac` = 0.
- 15 choice buttons, commands 0x759 + 5·kind + (level − 1) (builders, strikers, hackers; levels I–V), with prices **0, 5, 10, 20, 40** by level (`MakeRobotChoiceButtons` @ `0x1003c380`).
- For each of the six saved choices in order, the button is selected and kept (`UseRobot(0)`) only if `budget − spent` still covers its price.
- Selecting a button (method 0x1bb) shows its movie. **Use** (0x339 → 0x539) puts the selected robot in the first empty slot and adds its price to spent; it is refused if the robot is already chosen or no slot is empty. **Don't Use** (0x33a → 0x53a) empties its slot and refunds the price. After either, `CheckAvailable` disables every unchosen button whose price is over `budget − spent`.
- **OK** (0x329 → method 0x1bd) copies the chosen slots into `+0xa9c` (`SaveRobotChoices` @ `0x1003dc10`) and starts the level; the six slots become the robot palette. Cancel (0x333) goes to the main menu.
- **Nothing is deducted from the bank.** The same budget comes back on the next level, plus whatever that level's summary adds.

The engine's `game/src/engine/robot-options.js` implements this screen. `harness/captures/robot-options-1` records it with the bank poked to 30.

### The Custom Level screen

The main menu's Custom Level button sends state 0x327 (Stbl 1002 → Stbl 1008, method 0x1b9), which runs `ShowGameOptions` @ `0x10037de0`. It sets `+0xa5a = 1` and builds:

| Control | Rule |
| --- | --- |
| Board size (`MakeBoardSizeButton` @ `0x100334e0`, BoardSize Button Control) | Each click (release on the button, state 0x57b) steps **8 → 16 → 32 → 64 → 128 → 8** and calls `SetBoardSize` (method 0x1a5, `+0x31c`). It starts on the current `+0x31c`, which the screen does not reset: 8 after New Game options, or the last campaign level's size. |
| Computer players (`MakeComputerPlayerCountButton` @ `0x10036e90`, Enemy Count Control) | Starts at **1** (`+0x316 = 2`). Each click steps 1 → 2 → … → 9 → 1 through `SetEnemyCount(n)` (method 0x1b4, `+0x316 = n + 1`). |
| **Tokens** (`MakeTokenButtons` @ `0x1003fa10`) | More (state 0x33b) and Less (0x33c) buttons, and ↑/↓, which `CheckArrowKeys` also sends as 0x33b/0x33c. Method 0x1b6 adds 1 (10 with Option), clamped to 180; 0x1b7 subtracts 1 (10 with Option), clamped to 0. Both write bank item 0 and redraw the number. The number starts at the bank's item 0 (0 if the bank is empty). |
| Smarter Enemies, Timed Nodes, Hacker Blips (the "R" check boxes) | Each click toggles, sending 0xa2d/0xa2e (`+0xa60` = 3 / 2), 0xa29/0xa2a (`Board::SetTimedPosts`), and 0xa2b/0xa2c (`PostSprite::SetPostBlipState`). **The boxes always start unticked, but the settings keep their previous values**, so a box can show off while the option is still on from an earlier game. |
| Player colour, texture | Cosmetic. |
| OK (0x329) | Method 0x1ba, as after a level. Cancel (0x333) returns to the main menu. |

The game type is not on this screen: it stays at 1 (`ShowChoices`), the base game, whose only end conditions are elimination. Only the network options screen has game-type buttons (`MakeGameTypeRadioButtons`).

**OK with no saved campaign (`+0xbc6 == 0`)** runs `AnotherLevel`'s custom branch:

1. It returns `+0xa5a` and clears it, so this is true only straight after the Custom Level screen. **A custom game is one level: its Next Level or Try Again returns to the main menu.**
2. `+0xab0 = 0` (no tokens on the board), AI move time 20–40, robot levels `{1, 1, 1, 0, 0, 0}`.
3. With `t` = bank item 0: `t ≥ 120` sets r3..r5 = 5 and subtracts 120; else `t ≥ 60`: 4, −60; else `t ≥ 30`: 3, −30; else `t ≥ 15`: 2, −15.
4. Then with what is left: `≥ 60` sets r0, r1, r2 = `2 + GetRandom(3)` each, in that order; else `≥ 30`: `2 + GetRandom(2)` each; else `≥ 15`: 2 each. These are the only draws.

**The harness confirms this branch** (`harness/captures/custom-level-1`: board 16, 2 computer players, 95 tokens, Smarter Enemies off). `AnotherLevel` returns 1 at 8536 and draws three `GetRandom(2)`, the session's draws 5–7 (−18558, −9528, −28968 → 1, 0, 1). At the level's first pass (`level-start.json`, tick 17489), `+0x31c` = 16, `+0x316` = 3, `+0xa60` = 2, the move time is 20–40, and the robot levels are 3, 2, 3, 4, 4, 4: 95 ≥ 60 gives 4 and leaves 35, and 35 ≥ 30 gives 2 + the draws. The budget `+0xaa8` is 95. Spent `+0xaac` is 15: the three kept defaults (`UseRobot(0)` ×3 at 9089–9090) cost 0, then Striker III (0x760) costs 10 and Hacker II (0x764) costs 5. The choices `+0xa9c` are 0x759 0x75e 0x763 0x760 0x764 0.

Then `CheckRobotOptions` shows the robot choice screen when `t ≥ 5`, with the same `t` as its budget. So the Tokens control does three things at once: it makes the computer players' robots stronger, it is your robot budget, and it is shown as tokens carried on the summary. Board size and computer players go straight into `PopulateLevel1` (players clamped to 10 there). Sizes 64 and 128 occur only here; no campaign level uses them.

## Board

`Board` (global `0x100b8abc`) stores a lattice of `(2N+1) × (2N+1)` cells of 20 bytes, at `+0x2c2` with the row stride in cells at `+0x2c6`. N is the board size (`+0x280`). Cells with both coordinates even are post sites (the grid corners where you plant nodes). Cells with one odd coordinate are walls, the edges between posts. Cells with both odd are tiles. Post `(px, py)` is cell `(2px, 2py)`.

Known cell fields:

| Offset | Meaning |
| --- | --- |
| `+0` | `Thing*` of the post or wall sprite |
| `+4` | tile texture / owner graphic |
| `+8` | owner player (byte). 0 means none, 0xFE means blocked |
| `+9` | flags: 1 = active post or wall, 2 = planted, not yet active (inferred from `ActivatePost`), 4 = damaged (`DamagePost`/`RepairPost`), 0x20 = tile holds a token |
| `+10` | tile owner used by the capture flood fill (0xFF while it runs) |
| `+0xc`, `+0x10` | set to 1 and 0 when a tile is captured |
| `+0xd` | 1 when a token sits on the tile (`AddToken` @ `0x10082e60`) |

Owned-tile counts per player live at `Board+0x2d8 + 4*player` (`GetOwnedTiles`).

**The counts are a by-product of drawing the radar.** Only `Board::DrawMap` @ `0x1007fe10` writes them: it zeroes entries 0–10, then adds 1 per tile to its owner's entry while it paints the map. `Board::AddToScene` and `FastBoard::AddToScene` call it during each pass's scene build, after every controller update and the collisions. So every reader (`CheckEnergy`'s pct and income rate, the AI's percent owned, `CheckGameOver`) sees the tiles as they stood at the previous pass's draw.

**A level's first pass reads 0 tiles for everyone.** `PopulateLevel1` builds a new `FastBoard` each level (`TestFastBoard`), and neither its constructor nor `InitNewBoard` writes `+0x2d8`. Nothing draws before the first pass, so that pass's `CheckEnergy` computes pct 0 for every player, and the 1% each home gives first shows on the second pass. gauges-2 confirms it. On the first pass every AIPG4 player reads `claimedPercent` 0 and comes out at territory 74 + its player number. Player 9 reads its own `percentOwned` as 0 on the second pass too and 1 from the third, since each player's own think runs before its `CheckEnergy`. With the first pass at 0, the engine matches `check-needs.jsonl` think for think and all 161 frames; with pct 1 every player's territory need is 10 lower by the third think. `operator new` doesn't clear memory, so this 0 is the fresh heap of a session's first level. What a later level's new board holds there is unconfirmed.

### Building

- **Planting** (`Board::PlantPost(px, py, player, kind)` @ `0x1007eac0`) returns the new post Thing, or 0. Ghidra drops the success path, so these rules come from the disassembly. It succeeds only when all of these hold:
  1. The post cell's flag byte `+9` is 0: no planted or active post at that corner.
  2. `PostNextToEnemy` @ `0x100818d0` is false: none of the four tiles around the corner, (px−1, py−1), (px, py−1), (px−1, py), and (px, py), belongs to another player. Unowned (0) and off-map (0xfe) tiles don't count.
  3. Kind 0x14 (the home posts) skips the next two checks.
  4. `OwnedPostAdjacent` @ `0x10082810`: a post (planted or active) owned by the player sits at (px−1, py), (px+1, py), (px, py−1), or (px, py+1), with each neighbour inside 0..N.
  5. `OwnedTileAdjacent` @ `0x100812e0` is false: none of the same four tiles is the player's own.

  On success it makes the post Thing (type set to 0x27), sets the cell's Thing, flag 2, and owner. For player 1 it plays **0x6986 on success and 0x6985 on failure**. A post whose world position is exactly (0, 0), the corner post (0, 0), is created at (0.01, 0.01) instead (the 0.0 and 0.01 constants at `0x100a494c` and `0x100a4950`). `Area::ChangeAreas` never files a Thing at (0, 0) into the area grid ([collisions.md](collisions.md)), so without the nudge that post would never collide. It creates the post Thing from the player's post template; timed posts use template flag 0x24 instead of 6. How a click reaches this, and the click-side checks, are in [player.md](player.md).
- **Activation** (`Board::ActivatePost(px, py, player)` @ `0x1007ed80`) happens when a builder reaches a planted (flag 2) post that the player owns. The post gets state 0x7d1, flag 1, and `PostSprite::SetPostActive`. For each of the four neighbour posts that is active, owned by the same player, and has no wall between, it creates a wall (`CreateWallX` / `CreateWallZ`).
- **Capture** (`Board::ChangeOwner(player)` @ `0x1007f4a0`) scans every tile cell whose capture mark (`+10`) equals the player. It also reads a second per-tile array (`Board+0x118`, 8-byte records, byte `+0xb`, indexed by tile): value 3 gives **+500 energy** (`PowerGridGame::AddEnergy` multiplies by the accumulation rate of 35, so 17,500 units), value 2 takes **250 energy** with `force` set. Both reset the byte to 0. **In Gridz that byte is always 0, so neither fires.** `Board+0x118` is `Ground`'s tile map: a 6-byte header (tile shift 7, then log2 of the size), then 8 bytes per tile (texture at +0, bytes at +4 and +5, a short 0xffff at +6), so `+0xb` is each tile's byte +5. `Ground::LoadMap` @ `0x1007ce90` first tries `ReadMap` @ `0x1007d160`, which takes a `tilm` 1000 resource as the map. No `tilm` exists in the application, either Board.Map file, or anything else the game ships, so `ReadMap` fails and `Board::InitDefaultMap` builds the map with `InitNewBoard` @ `0x10081460`, which zeroes bytes +4 and +5 of every tile. A machine-code scan for byte stores through the +0x118 pointer finds only `InitNewBoard`, `ChangeOwner`'s clears, and `Ground::TestPatternTable`, which only `Ground::InitDefaultMap` reaches; Board overrides that slot (0x90). The clone may keep the branch, but its array never holds a 2 or 3. The tile becomes owned (`+8 = player`, `+9 = 1`), and `CheckAdjacentPosts` destroys enemy posts on its four corners. Player 1 hears sound 0x6984. It returns the number of tiles captured. The marks come from `FindTileOwner` and `CheckTileOwner` @ `0x10081fa0` / `0x10081d00`, recursive flood fills over tiles in steps of 2 cells that stop at walls.
- **Destroying a post** (`Board::DestroyPost(px, py)` @ `0x1007f740`) frees the post's Thing and destroys the walls on all four sides.

## Robots, costs, and energy

### Thing types

| Type | What |
| --- | --- |
| 0x27 | post (node), costs 1 |
| 0x28-0x2c | builders levels 1-5: 20, 30, 45, 68, 101 energy |
| 0x2d-0x31 | strikers levels 1-5: 40, 60, 90, 135, 203 |
| 0x32-0x36 | hackers levels 1-5: 60, 90, 135, 203, 304 |
| 0x37 | home robot |
| 0x20 / 0x21 | wall X / wall Z |
| 0x10, 0x16, 0x18, 0x19, 0x1a, 0x22, 0x23, 0x24 | bullet, sensor, cursor, sensor, shadow, pulse ring, whip, flail ball (from the collision table below) |

The costs come from `GetEnergyCost` @ `0x10031e80` and `SetRobotCosts` @ `0x1003da90` (table at `PowerGridGame+0x922 + 2*type`). Type 0x2d (striker level 1) also spawns a blade when it attacks (`MakeBlade`).

### Energy income depends on the share of the map you own

Every frame, for each player in the game, `UIPGController::CheckEnergy` @ `0x10077bd0` runs `ComputeEnergy` @ `0x10078620` and then `PlayerPieceSprite::AddEnergy` @ `0x1008c440`. Read from the disassembly:

```text
pct    = (ownedTiles * 100) / (mapSize * mapSize)                 // UInt32 divide
units  = trunc( f32( sqrt( f32( (floor(2*pct/3) + 1) * dt ) ) ) ) // 2p/3 via mulhwu 0xAAAAAAAB
remainder += units
while remainder >= 35: remainder -= 35; energy = min(energy + 1, 32767)
```

`energyTick()` in `re/reference/gridz.mjs` implements this. Because income is `sqrt(k·dt)` per frame, it is **frame-rate dependent**: two 1-tick frames earn 2·√k, while one 2-tick frame earns √(2k). This is the main reason the frame and tick sequence must be reproduced exactly.

Spending uses `TakeEnergy(amount, force)`. It fails when energy is short, unless `force` is set, in which case energy is zeroed. `SuckEnergy(from, to, n)` transfers n and multiplies the amount the receiver gets by the accumulation rate.

## Scoring and game over

`PowerGridGame::CheckGameOver()` @ `0x10035760` runs every frame while the game controller is in state 0x3e9 and no result exists yet. The game type is at `+0x320`:

| Type | Win condition |
| --- | --- |
| 2, percent | The first player whose percent owned reaches `+0x334` (66) wins; everyone else loses. Within 10 points, the warning flag `+0x369` is set. |
| 3, timed | When the game timer reaches 0, the player with the most owned tiles wins. Ties go to the lowest player number, and if nobody owns a tile the winner is recorded as 0. Below 2,701 ticks remaining (45 s), the warning flag is set. |
| 4, flags | When the board owner (`GetTileOwner`) under all four flags is the same non-zero player, that player wins. |
| all types | If you (player 1) are out of the game, the first remaining player wins. If every AI is out, you win. |

The result is stored as `+0xa5c = 1` and winner `+0xa5e` (1-based), then state 0x359 starts. Losers run `PlayerHasLost`, which removes their posts, walls, tiles, and robots (`Board::RemovePlayer`, `RemovePieces`). What happens to tokens and the level counter afterwards is in "Tokens, robot choices, and custom levels".

## Collisions

`Collider` holds a 128 × 128 table of handler functions indexed by the two Things' types: `handler = table[typeA][typeB]` at `+0xc + typeA*0x200 + typeB*4` (`AddCollision` / `GetCollision`). `PowerGridGame::SetupCollider` @ `0x1002e4e0` fills it:

| A | B | Handler |
| --- | --- | --- |
| 0xf (camera) | any | `Thing::Camera_Thing` |
| builders 0x28-0x2c | post 0x27 | `PowerGridGame::Worker_Post` |
| every robot 0x28-0x36 | wall 0x20 / 0x21 | `PieceSprite::Robot_WallX` / `Robot_WallZ` |
| whip 0x23 | robot | `PowerGridGame::Whip_Piece` |
| bullet 0x10 | robot | `PieceSprite::Bullet_Piece` |
| sensor 0x16, 0x19 | robot | `SensorSprite::Sensor_Sprite` |
| cursor 0x18 | robot | `PowerGridGame::Cursor_Robot` |
| cursor 0x18 | shadow 0x1a | `PowerGridGame::Cursor_Shadow` |
| pulse ring 0x22 | post | `PostSprite::PulseRing_Post` |
| flail ball 0x24 | post | `PostSprite::FlailBall_Post` |
| robot | robot | added by virtual `AddRobotCollisions` (slot 0x110): `Striker_Robot`, `Striker_Striker`, and others |

`CheckForCollisions` runs once per frame, after all Things have moved. It tests each Thing that changed this frame against the Things in the 3 × 3 area-grid cells around it, then clears the changed list. [collisions.md](collisions.md) gives the order, box sizes, the full robot-against-robot table, and how contacts push or block robots.

**Striker against another player's robot** (`Striker_Robot` @ `0x10030d00`): same owner means a plain bump (`Robot_Robot`). Otherwise, if the striker `CanAttack()`, the target takes `ApplyDamage(-weapons)` (slot 0x8c). When that destroys it, the target explodes, plays its destroy sound, has its target cleared, leaves the Thing list (`UseThing(0)`), and is deleted, all inside this handler. So **the dead robot's controller and then its piece are freed in the collision pass of the frame it dies**. In level21-1 that is frame 747: the striker's blade is allocated earlier in that frame (tick 18194 in the log) and the hacker freed at tick 18203. Log ticks inside a frame only show how far the emulator had got. **Two strikers** (`Striker_Striker` @ `0x10034a20`) both hit each other in the same call (A on B first, then B on A), and either or both can die.

## Memory: Things share one heap with text, display, and collections

**A new Thing gets a dead Thing's address only through MSL `malloc` block reuse, and the same heap serves text buffers, display objects, and collection arrays.** So a clone cannot tell from game state alone whether a robot that remembers a dead target by address will mistake a new Thing for it. The rest of this section gives the allocator's exact rules, the evidence, and what a clone can do instead.

### Things come from `operator new`, not a pool

Robots, their controllers, sensors (`SensorSprite2`), shadows, follow controllers, blades, flail pieces (`FlailPieceSprite`), and posts are all made by `Maker`/`MakeObject` through `operator new` @ `0x1009c350`, which calls `malloc` @ `0x1009d790` → `0x1009d6d0`. `operator delete` calls `free` @ `0x1009d7d0` → `0x1009d730`. Only bullets (`0x100b8ae0`) and trails (`0x100b8ac4`) are pools.

Every `malloc` caller is Gridz code; the Mac OS has its own Memory Manager and never calls it. Besides `operator new`, seven functions call `malloc` directly: `OrderedCollection::ICollection` and `Collection_gdc::ICollection` (a collection's storage array), `Buffer::InitBuffer`, `OffScreen::IOffScreen`, `OffScreen::InitFromQuilt`, `OffWorld::MakeOffScreen`, and `AlignWorld::MakeOffScreen`.

### The heap is next-fit inside 64 KB chunks

For a request of `n` bytes, `malloc` @ `0x1009d6d0` does this:

- `n == 0` returns null.
- `n < 0x4d` goes to a small-block allocator (`0x1009d3c0`) with size classes 4, 12, 28, 44, 60, and 76 (table at `0x100a4be0`). Each class takes pages of `k·(s+4) + 0x1c` bytes, where `k = min(0xfe4 / (s+4), 256)`, from the same chunks as large blocks. It shrinks `k` to fit an existing free block (no fewer than 10 items) before it makes a new chunk. A page whose last item is freed goes back to its chunk (`0x1009d580` → `0x1009d180`).
- Otherwise the block size is `max(0x60, (n + 0x17) & ~0xF)`, and the caller gets block + 8 (`0x1009cfc0`).

Chunks form a ring, and the heap remembers a current chunk (heap+0). A large request tries the current chunk first, then each chunk around the ring (chunk+4). The first chunk with a fitting block serves it and becomes current. If none fits, `NewPtr` makes a new chunk of `max(0x10000, (block + 0x2f) & ~0xF)` bytes, which becomes current (`0x1009cf30`). **Freeing does not change the current chunk.**

Inside a chunk, free blocks form a circular list with a rover, kept in the chunk's last word:

- **Allocate** (`0x1009ca30`): walk from the rover and take the first free block of at least the block size. If more than 0x5f bytes would be left over, split it: the caller gets the front part, and the rest goes into the list after it. The rover moves to the block after the winner, which is the leftover when it split.
- **Free** (`0x1009cb10`): insert the block just before the rover and make it the rover. Then merge it with the free block physically before it (the merged block becomes the rover) and with the free block physically after it. A chunk that becomes entirely free goes back to the OS with `DisposePtr` (`0x1009d180`).

So **a freed block becomes its chunk's rover, and the next large request that goes to that chunk and fits takes the dead object's address, whatever kind of object it is.**

Block sizes of the objects seen mid-game:

| Object | `new` size | Block |
| --- | --- | --- |
| `PieceSprite` (robot) | 334 | 0x160 |
| `PostSprite` | 340 | 0x160 |
| `RobotWorkerController` | 370 | 0x180 |
| `RobotBreaker` controller | 376 | 0x180 |
| Hacker 5 controller | 386 | 0x190 |
| `SensorSprite2` | 308 | 0x140 |
| `FollowController` | 166 | 0xb0 |
| `Controller` | 118 | 0x80, plus its collection array |
| `TextBackground` | 554 | 0x240 |
| `TextBackground::SetText` buffer | 172 | 0xc0 |
| `Foreground` | 284 | 0x130 |
| `MultiWorld` | 184 | 0xc0 |

A dead robot's 0x160 block fits a new robot, post, sensor, text buffer, or controller, so any of them can take its address first.

### The hacker-1 capture follows these rules

`re/scripts/check-heap-next-fit.py` replays `harness/captures/hacker-1/allocs.jsonl` through this model. It models only the chunks created during the log, which start empty. **1059 of the 1206 large `new`s that land in those chunks land exactly where next-fit predicts.** The capture hooks `operator new` and `delete`, not `malloc`, so the direct `malloc` callers above and the small-block pages are invisible to it. The misses match that: they land past the prediction by repeating gaps. A `Controller` always lands one 0xf0 block past it, most likely a collection array allocated just before it through `ICollection` (inferred).

During level-1 play (ticks 9700 to 13093), display and text code allocates from the same chunks as Things. In those ticks the capture shows 23 `SetText` buffers, 7 `TextBackground`s, `Foreground` and `MultiWorld` objects, and 21 `Controller`s, along with posts, robots, and sensors. A freed robot's block came back as a `FlailPieceSprite`, and other freed blocks as `Foreground` objects and `SetText` buffers.

### A clone can only approximate address reuse

Address equality depends on the order and size of every `malloc` and `free` since the app launched, including those made by text, menus, collections and their growth, offscreen buffers, and earlier levels. Absolute addresses don't matter, but block identity does. Matching it exactly would mean mirroring every heap allocation the original makes, in order and at its size, from launch. **That is not practical, and this reference does not attempt it.**

An approximation the clone could try: keep a next-fit model that holds only robots and their parts. When a Thing a robot has marked dies, let the next Thing whose block fits in the dead Thing's block (after merging with free neighbours) inherit the mark. Text, display, and collection allocations in between will sometimes take the block first, so this rule will be wrong some of the time.

**The level21-1 reuse follows this rule.** `harness/captures/level21-1/allocs-15800.jsonl` hooks `malloc` (`code+0x9d790`) and `free` (`code+0x9d7d0`) directly, so it sees every heap call from tick 15800 to 19500. The hacker built at 15827 got a 0x160 block at 0xe16a6a0 and its 376-byte controller the 0x180 block right after it. At 18203 both are freed, and they merge into one free block. The heap's next call is the new striker's `malloc(334)` at 18243, which takes the front 0x160 at the same address. Its 402-byte controller (block 0x1a0) does not fit the 0x180 left over and goes further on, to 0xe16b230. In the one chunk the log sees created, the checker predicts all 14 large allocations, including two direct collection `malloc`s at 18838.

### The camera's view list grows by 100 slots when a pass files past its end

The view list is an `OrderedCollection` that `Camera::Init` @ `0x100036e0` makes with 0x800 (2048) slots, once, in `Game::Setup` @ `0x10026670`. It allocates two arrays with direct `malloc`: 4 bytes per slot for the Things (`Collection_gdc::ICollection` @ `0x10046850`, 8192 bytes) and 1 byte per slot for the used map (`OrderedCollection::ICollection` @ `0x10045c70`, 2048 bytes). The `OrderedCollection` constructor @ `0x10045b30` sets the growth step `+0x18` to 0x64 (100). `ClearInView` (`OrderedCollection::Clear` @ `0x10046050`) zeroes both arrays each pass and never shrinks them.

**`Add` @ `0x10045e30` grows the list when its search for a free slot reaches the capacity `+0xc`.** It calls `Expand` (vtable 0x3c, `OrderedCollection::Expand` @ `0x10045f90`) and keeps searching at the same index, so pushed Things never wrap to slot 0. `Expand` makes four heap calls, in this order:

1. `malloc(4 · (cap + 100))`, the new Thing array (`0x1004687c`);
2. `malloc(cap + 100)`, the new used map (`0x10045ca4`);
3. `free` of the old Thing array, after copying it (`0x10046a40`);
4. `free` of the old used map, after copying it (`0x10045ff0`).

The capacity then stays at cap + 100 for the rest of the camera's life, so the next growth needs a pass that files past slot cap + 99. Each growth happens during `BuildScene`, after that pass's collisions and before its draw, at the `Add` that first reaches the end. So the engine can predict it only by filing the pass's Things the way the draw list does (see "Sprites are drawn back to front").

**level21-1 shows the first growth at tick 18838 (frame 759).** It logs `malloc(8592)`, which no existing chunk can fit. So `NewPtr(65536)` makes a new chunk at 0xe16e500, which becomes current, and the block lands at 0xe16e520. Then come `malloc(2148)` at 0xe1706c0 (the next block in the new chunk), `free(0xdbb3740)` (the old 8192-byte array) and `free(0xdbb5750)` (the old 2048-byte map) in the old chunk. From frame 760 on, robots go into the new chunk: the next builder's `malloc(334)` at 18848 takes 0xe170f30, and a dead robot's block in the old chunk is reused only once the current chunk can't fit a request. enslaver-2's view list reaches slot 2105, so it grows once there too.

## Control scripts and the methods they run

**Only 31 non-robot scripts call methods at all, listed below.** Every other non-robot script in `re/decomp/control_scripts.txt` uses method 0 in every state, so it only switches state and animation. Each method id goes to the controller's `DoMethod`, a CodeWarrior compare tree on the id; ids it doesn't test go to the base class's `DoMethod`. `re/scripts/domethod-dispatch.py` follows each tree in the machine code and lists where every id a script uses lands, with that block's first calls.

| Script | Controller | Method → what it runs |
|---|---|---|
| Game Control | `PowerGridGame` (base `SpriteGame`) | 0x69 `NextTitleStep`; 0x192 `ClearGame`, `QuitGame`; 0x193 `FadeGammaOut`, `ClearGame`, then the main menu (see "Menus"); 0x194 `SetProgramDone` (Quit); 0x195 `ShowOptions`; 0x196 `ShowNetGameOptions`; 0x197 `ShowCredits`; 0x198 `ShowMainHelp`; 0x19b `ClearGame`, `ShowAbout`; 0x19d the title screen; 0x1a6 `SetGameType`; 0x1ae, 0x1af, 0x227 `ShowHelp`; 0x1b0 `ShowGameSummery`; 0x1b5 `NextPlayerColorForButton`; 0x1b9 `ShowNetGameOptions`; 0x1ba `CheckSavedGameList`, `AnotherLevel`, `CheckRobotOptions`; 0x1bb `ChangeRobotSelect`; 0x1bc `ShowNewGameOptions`; 0x1bd `LoadNextLevel`; 0x1be `ChangePlayerName`; 0x1bf `CreateNewGame`; 0x1c0 `ShowLoadSavedGame`; 0x1c1 / 0x1c2 the list's `ScrollUp` / `ScrollDown`; 0x1c5 `TrimImageFile`; 0x1c6 `ChangeTextureChoice`; 0x515 `SetGuages`; 0x51f `GetEnergyCost`, `TakeEnergy`, `RequestPost` (the post tool); 0x520–0x524, 0x52a–0x52e, 0x534–0x538 `PlayerMakeRobot` (the 15 robot tools); 0x539 `UseRobot`; 0x53a `UnuseRobot`. 0x527 and 0x528 do nothing. |
| BoardSize, ScreenSize, Enemy Count Button | `PowerGridGame` | 0x1a5 `SetBoardSize`; 0x1a7 `GDCPrefs::SetScreenMode`; 0x1b4 `SetEnemyCount` |
| Sound Button, Sound Rings | `PowerGridGame` | 0x1ac `SoundSystem::SetEffectVolume`, then the preference |
| The 15 robot, Post, Select and Empty palette buttons | `PGButtonController` | 0x532 `PowerGridGame::StartButtonAnimation` |
| Gauge Control, Red Ball Control | `GaugeController` | 0x532 nothing; 0x533 `SetGaugeValue` |
| Button Door Control | `Controller` | 0x65 `CheckState` |
| Token Control | `TokenController` | 0x2bd `AddToken`; 0x2be `RemoveToken` (on the owner `GetPlayer` returns) |
| Trail Control | `TrailController` | 0x2bc `ResetStateAndAnim`, `NilTarget`, `UseThing(0)`: the trail returns to its pool |
| Bullet Control | `BulletController` | 0x2bc–0x2c0, 0x2c4 through a jump table (robots.md, "Bullets") |
| AI Player 2 Control | `AIPGController4` | 0x8fd `DoRandomMove`; 0x961–0x966 `DoNothing`, `BuildPosts`, `BuildBuilders`, `BuildStrikers`, `BuildHackers`, `SaveEnergy` ([ai-players.md](ai-players.md)) |

The robot scripts' methods are in [robots.md](robots.md). The controller each script runs under is the Maker template's class. Where several classes test the same ids (0x532 is tested by `PowerGridGame`, `PGButtonController` and `GaugeController`), the table gives the class the other sections already establish for that Thing.

## Open items

These are not mapped yet. Each one names where to start.

1. Which list still holds whip piece 1448 at the Done crash (see "Done after a loss"). The harness's back chain from the faulting `UseThing` names it.
