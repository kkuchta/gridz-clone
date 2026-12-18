# Collisions and motion limits

Once per frame, after every Thing has updated, each Thing that changed that frame is tested against the Things in the 3 × 3 block of grid cells around it. Every overlapping pair with a handler in the type table fires that handler once per direction it is tested in. This document gives the enumeration order, the box sizes and overlap test, the handler table for every pair of types, and how robot contacts turn into pushes and movement limits. Read it next to [gridz-reference.md](gridz-reference.md) for the frame order and [robots.md](robots.md) for the robot controllers.

Addresses are Ghidra addresses in `re/bin/Gridz.pef`. Every claim here was read from the disassembly unless it is marked inferred.

## Things update in slot order, and freed slots are reused

The global Thing list (`0x100b7660`, created in `Thing::Init` @ `0x10000300`) is an `OrderedCollection`: a 1,024-slot table with a used flag per slot and the sort function `Thing::PrioritySort`. `OrderedCollection::Add` @ `0x10045e30`:

```text
start = priority(+0x12) * (capacity >> 2)        // PrioritySort; capacity starts at 1024, so priority*256
i = start
while used[i]: i++; if i >= capacity: grow capacity by 100 (Expand) and keep probing
store at i, mark used
```

`Thing::UseThing(0)` frees the slot (`Remove` clears the flag). `UpdateThings` and the global collision path walk slots 0 to capacity−1 and skip free ones. So:

- **A new Thing takes the lowest free slot at or above `priority × 256`**, which is often a slot a destroyed Thing freed earlier, not the end of the list.
- **Most Things have priority 0**: robots, posts, home robots. Bullets, sensors, and trails get priority 1 when used (slots from 256), the camera 1, the horizon 2, and the selector and tool icons 0 or 3. Priority −1 means the Thing is never added.
- A Thing created during the update pass, such as a bullet fired by a robot, is updated in the same frame if its slot is after the current one, and not until the next frame if it is before.

### Level setup leaves 10n + 63 priority-0 Things, many of them UI

**After setup the list holds 10n + 63 priority-0 Things for n players, plus one per token**, plus the camera, the board, the cursor and two followers in higher ranges. About 60 of them are console pieces, gauges, text lines and leftovers that never touch a robot, but they hold slots. So every Thing made later, robots included, lands above them, and once slot 255 fills, robots spill into freed priority-1 slots. A clone must leave the same Things in the same slots, or later Things update, collide and file into the draw list in a different order. The harness logged every `Add` and `Remove` during setup for play-1 (2 players, 3 tokens) and hacker-blips-1 (10 players), and the snapshot taken at `CheckGuages` matches the replayed log slot for slot (`setup-thing-slots.jsonl`, `thing-slots-after-setup.jsonl`).

Slots after setup, in the order the Things are made. The id column is hacker-blips-1's object id, which gives the creation order across priority ranges.

| Slots (n = 10) | Things | Type | Made by | id |
|---|---|---|---|---|
| 512 | FastBoard | 0x12 | the board | 687 |
| 0–3 | player 1's piece (PlayerPieceSprite), EnergyBarDirect, VerticalGuageDirect, Foreground | 0x13, 2, 2, 2 | `NewPlayer` | 711–731 |
| 4–30 | for each player 2..n: piece, its sensor (SensorSprite2), VerticalGuageDirect | 0x13, 0x16, 2 | `CreateOtherPlayer` | 735–814 |
| 513 | the 3D cursor (Sprite_gdc) | 0x18 | the selector | 829 |
| 31–43 | 12 drag-rectangle markers (Sprite_gdc) and the rectangle sensor (SensorSprite2) | 0x11, 0 | `MakeRectSegments` @ `0x10075270` | 834–859 |
| 768, 769 | a Sprite_gdc and a PieceSprite, each with a FollowController | 2, 0x11 | | 920, 932 |
| 44 | Sprite_gdc with a FollowController | 0x11 | | 937 |
| 45–50 | 5 AnimGauge, RedBallDirect | 2 | the gauges | 939–962 |
| 51 | Hacker 5's flail ball (PieceSprite) | 0x24 | left over (below) | 1445 |
| 52–60 | the Enslaver's 9 arm pieces (PieceSprite) | 0x11 | left over (below) | 1527–1543 |
| 61–89 | 24 Foreground, 3 ForegroundDirect, Foreground, ForegroundDirect | 2 | the console | 1591–1706 |
| 90 | TextBackground | 2 | | 1709 |
| 91–160 | for each player: 4 posts (PostSprite), home robot (PieceSprite 0x37), its eyes (PieceSprite 0x11), its sensor (SensorSprite2) | 0x27, 0x37, 0x11, 0x16 | `CreateHomeTile`, `MakeRobot(0x37)` | 1744–2044 |
| after them | tokens, one PieceSprite each | 0x11 | `MakeTokens` | |
| last 2 | 2 TextBackground | 2 | | 2046, 2050 |

- The types are the snapshot's, read after setup. Text lines start at type 0 and the gauges and console at 2.
- **Two robots outlive their owners.** Between the gauges and the console, setup makes one robot of each kind and deletes it again, all in one slot (play-1 slot 27, from tick 5819 to 8783). That the purpose is preloading their art is inferred from the timing. Deleting a robot leaves Hacker 5's flail ball and the Enslaver's 9 arm pieces in the list, so they keep slots 51–60 for the whole level.
- Setup also adds and removes 14 TextBackgrounds (slots 20–33 in play-1, at 5580–5718), a post per player that it replaces at once, and moves two Sprite_gdc Things from priority 0 to 2 and 3. None of these change the final layout.
- play-1 adds a PieceSprite and SensorSprite2 at 9665, after the snapshot, in slots 86–87.

**Object ids.** Every GDCObject, Thing or not, takes the next id from the one counter (`GetNextObjectID` @ `0x10008df0`, called from the `GDCObject` constructor). No id was skipped or set by `SetObjectID`, and the camera keeps id 15 from program start. Most objects are not Things: AnimWorld, SharedCollection, Controller, MultiWorld and Collection_gdc objects, plus the bullet and trail pools. A clone does not need to model them, only to take as many ids as the original at the same points, so that the counter wraps at 0x7fff at the same moment. The counts below come from the harness's `setup-object-ids.jsonl` and `play-object-ids.jsonl` in play-1, hacker-blips-1 and hacker-1, and menus-2's `object-ids.jsonl`.

**Setup ids depend on whether the game has made the art yet.** The art objects (AnimWorld and MultiWorld) are made on first use and never destroyed, so a later level makes only the art that is new to it. Counting from the counter at the level's first setup object, with n players, t tokens and c = boardSize / 4:

| Level | Ids | Checked on |
|---|---|---|
| first level of a new game | 1259 + 2(1 + c²) + 42n + 4t, plus 10 if t > 0 | play-1, hacker-1 and menus-2 (board 8, n = 2, t = 3: 1375), hacker-blips-1 (board 8, n = 10, t = 0: 1689), level18-1 (board 32, n = 7, t = 20: 1773) |
| a later level of the same game | 604 + (1 + c²) + 29n + 4t, plus 13 for each player number the game hasn't had yet, plus 10 if this is the game's first level with tokens | hacker-1's and win-1's level 2 (n = 3, t = 3, one new player: 721) |
| the first level of a second New Game in the same session | the later-level formula, plus 1 for the new saved-game record | win-1's second game (board 8, n = 2, t = 3, no new player: 680) |

The totals include the level's last text line (4 ids), which the first gameplay pass makes. The counter read at the first pass is therefore 4 lower: 1735 in play-1 and win-1 for a 1375 level, and 2624 for win-1's 721.

The art persists across games, not just levels, so "new player number", "first level with tokens", the single area grid and the palette art count per session. After Done, win-1's second game made the later-level count plus its saved-game record.

The first-level phases:

| Phase | Ids |
|---|---|
| start (the saved-game record, the bullet and trail pools, console art) to the FastBoard | 312 + 2(1 + c²) |
| FastBoard, player 1 (`NewPlayer`) | 24 + 24 |
| AI players 2..n (`CreateOtherPlayer`); the first also loads the AI art | 10 + 9(n − 2) |
| after the players, up to the cursor | 1 + (n + 1) |
| cursor and selector to the first AnimGauge | 110 |
| gauges, to RedBallDirect | 23 |
| preview robots, to the first console Foreground | 629 |
| console, to the first post | 123 |
| homes: player 1, then each other player | 44 + 32(n − 1) |
| tokens, when t > 0; the first also loads the token art | 14 + 4(t − 1) |
| last two text lines | 8 |

- **The area grid:** an area collection and c² cells. On the first level `InitNewBoard` makes it twice, because the title screen left a different world-per-tile, and frees the first set. A later level makes it once. On a first level that comes to 35 ids on board 16 and 131 on board 32, counting the `Area` itself (custom-level-1, level18-1). level18-1 (board 32, n = 7, t = 20) takes exactly the predicted 1773.
- **A custom level takes 3 fewer ids than its formula, for three reasons** (custom-level-1: 1416 against 1419). It makes no saved-game record (PGSavedGame, −1). It skips the one text line a standard level makes just before the homes (TextBackground, OffWorld, Controller, AnimWorld, −4). And its palette has five robot buttons where the default has three (+2, next item). Its "tokens" are the robot budget (`+0xaa8`), so t = 0.
- **Each robot button makes its art (a MultiWorld) the first time the game uses it.** `MakePalette` @ `0x1002e860` makes buttons 3 to 8 from the six robot choices `+0xa9c`. An empty slot gets "Empty Button Control". A slot holding robot r gets the template named by STR# 1017 entry r − 0x757, such as "Builder 1 Button Control" or "Hacker 2 Button Control" (`MakePaletteButton` @ `0x10035f70`). The art object is made during the first button built from a given template and is never freed; later buttons from the same template reuse it.
  - The captures show this. play-1, level18-1 and hacker-blips-1 all use the default choices, Builder 1, Striker 1 and Hacker 1, and make art after buttons 3, 4 and 5 only; the levels' robot levels don't change the palette. custom-level-1 chose Builder 1, Striker 1, Hacker 1, Striker 3 (Boomer) and Hacker 2 (Crash), and also makes art after buttons 6 and 7. hacker-1's level 2 has the same three robot buttons and makes no button art at all.
  - The first-level formula counts the default palette's 3. In general, add 1 for each robot-button template the game hasn't used yet, and subtract the 3 the formula assumes if the first level's palette differs. Two slots holding the same robot sharing one art object follows from this rule, though no capture has that case.
- **A later level** costs 9 for player 1, 8 for each AI player, 20 for each home and 4 for each token. A player number new to the game adds 13: 1 for its colour in the player block and 12 for its home art. The 655 ids of first-use art on the first level are the preview robots' art, the console's and the gauges'.
- **Not yet known:** whether a second New Game after a game over or a return to the menu still pays the first-level art; nothing in the logs frees it. Also unknown: whether the AI art (the first AI player's extra 2) and player 1's home art (+12) repeat in later games.

**During play, each Thing takes 2 ids, itself and its controller.** Bullets and trails come from pools made at setup and take none. No capture shows an id for an explosion, a sound, a robot's death, a post's destruction, or a token being captured or lost (token-lost-1, `AddToken` at 12171 and `RemoveToken` at 21951).

| Event | Ids | Things made |
|---|---|---|
| a post planted, by any player | 2 | PostSprite |
| a builder, attacker or other plain robot | 4 | robot, sensor |
| Builder 5 | 6 | robot, sensor, shadow (UnderSprite) |
| Hacker 5 | 8 | robot (FlailPieceSprite), flail ball, sensor, shadow |
| Enslaver | 24 | robot, sensor, arm, 9 arm pieces |
| a Hacker Blip on the radar, when the option is on | 2 | the blip (a Background, `MakeHackerBlip`) |
| each AI player's first think in a level | 7 | collections in `ComputeEnergyRatios` @ `0x100621b0`, `ComputeTilePercentRatios` and `ComputePostRatios` @ `0x10063c50` |
| each AI player's first `CheckPostSpots` @ `0x10064e60` or `PostSpotAvailable` @ `0x10064f50` in a level | 1 | `CreateCollection(+0x18c)` |
| the first time player 1's selection list is filled in a level | 2 | `UIPGSelector+0xf8` KeyedCollection and its collection; freed at the level's end |
| the level summary after a win | 47 the first time in a session, then 45 | panels and 7 text items; win-1 (2 and 3 players) |
| the level summary after a loss | 15 | panels and one text line, "Your domain has been destroyed."; token-lost-1 |

- These counts reproduce play-1's play exactly: 77 ids from 1746 to 1822, made up of 5 robots, 27 posts, one first selection and one AI's `CheckPostSpots`.
- The level end frees the level's Things, controllers and collections but not the art. The next level's setup starts with the counter as the summary left it.
- Both summaries start with two panels of 4 ids each, plus 1 for each panel whose art the session hasn't loaded yet. That came to 4 + 5 = 9 in token-lost-1's loss summary, and 5 + 5 in win-1's first win summary. The loss summary then makes one text line of 6: TextBackground, a buffer for its empty text, Controller, a buffer for the 34-character template, and a third buffer when `MakeTextLine` sets the real text. The third rebuild happens although the text (31) is shorter than the template, which fits `MakeTextLine` changing the font size first, since `SetText` also rebuilds when the buffer is too short. The win summary is the panels plus 37 for 7 text items of 5 or 6 ids each: 47 the first time in a session, 45 after that. win-1's second win summary, on level 2 with 3 players, took 45 with the same text items, so the player count doesn't change them.
- In token-lost-1, Done on the loss summary was followed by a PostSprite and its controller (2 ids, tick 25516) during the teardown, and then Gridz quit with error type 2, also without hooks. So a loss followed by Done can't yet be followed further.

**The front end takes a fixed number of ids per screen, plus one for each help text that grows.** From `frontend-object-ids.jsonl` in play-1, menus-1 and menus-2, which log every object from launch. The counts include each screen's default help text, and exclude hover texts (next item):

| Step | Ids |
|---|---|
| launch, the opening screens and the title, up to and including the first main menu | 291 (176 up to the title's last step) |
| each later return to the main menu: Quit from a game, Done on a won summary (win-1), Options' Done, the Help hub's DONE, Saved Game's or Custom Level's Cancel | 115 |
| New Game: the player setup screen | 71 |
| OK on the player setup screen | 0; level setup starts with its saved-game record |
| Options | 33 |
| Help hub | 60 (also when Done on a page returns to it) |
| How To Play, then each Next | 76, then 84, 89, 77, 117, 84, 83, 106, 134, 160, 113, 88, 101, 89, 81, 79, 92, 68, 92, 31 (the Last Contact ad); Next on the last page makes 0; Previous made 92 |
| Saved Game, with an empty list | 185 |
| Custom Level | 105 |

- **Hovering adds ids:** on each screen, a hovered button's help text takes 1 id when it is longer, in characters, than every help text shown on that screen so far, including the default. On the main menu the default is "Make your choice and click on it." (33), so "Click here to setup and play any level." (39, Custom Level) adds 1 and "Click here to start a new game." (31) adds none. Every main-menu return in menus-1 hovered such a button, so each took 116.
- The counts are the same each time a step repeats in these runs: four returns to the main menu and three runs from launch. Help pages differ from page to page because each page builds its own text and pictures.
- **Text growth: `TextBackground::SetText` @ `0x10090830` takes 1 id when the new text is longer than the text the object's buffer was last built for.** Its buffer (an AnimWorld at `+0xf2`) fits trunc(size · (length + 1) · 2 / 3) pixels by size + (size + 1) / 2, where size is the font size `+0x21a` and length is the Pascal string's length. If the buffer is narrower or shorter than that, `SetText` frees it and makes a new one; the first `SetText` makes the first. For one object at one size this means: an id whenever the length beats the length the buffer was built for, and none otherwise.
  - The help line on each new screen starts from its template text "None" (4), so its default text takes 1 id, and the hover rule above follows.
  - **This is why play-1 and hacker-1 start level 1 at 364 and menus-2 at 363.** All three take the same ⌘O, New Game, OK path, but play-1's pointer crosses Custom Level on its way to New Game (tick 2412). The 39-character help text rebuilds the buffer and takes id 292. menus-2's pointer never shows a text longer than 33.
  - On the player setup screen the help line goes "None", then 51 characters (1 id). The name line is built for its template text "This is a long string to make sure" (34), so typing a longer name takes 1 id (menus-1, 41 characters) and a shorter one none.
  - The same rule covers text in play: the level summary's text items, pausing (⌘P) and the help line over the console.
- **Not covered yet:** About and the custom-keys dialog opened from the main menu, a Saved Game list with saved games in it, resuming a saved game, opening a screen a second time other than the main menu, and a second New Game after Quit. A further harness recording covers these.

A clone that makes the Things in the order above gets the same relative id order among Things, which is what the `SameType` handlers and the selection list compare. With the counts above it also takes the same absolute ids, so its counter wraps at 0x7fff when the original's does.

## Only Things that changed this frame are tested

`Thing::UpdateThing` @ `0x100012d0` appends a Thing to the changed list (`0x100b7664`, a plain `Collection_gdc`) and rebuilds its box when its controller's `Change` returned true or its force flag `+0x25` is set. `RobotWorkerController::PrivateChange` returns true on every frame with `dt > 0` unless the robot was destroyed, so **on a frame with `dt == 0` robots are not tested at all**.

`Thing::CheckForCollisions` @ `0x10000f60` runs after `UpdateThings` and both `ScanBoard` calls:

```text
for A in changedList (in the order UpdateThing appended them):          // Collection_gdc::Do
    if no area grid, or type(A) is 0xf (camera), 0x12, or 0x19 (sensor):
        for B in global list, in slot order: Test(A, B)
        remove A from the area grid
    else:
        (ax, az) = A's grid cell
        for x in max(ax-1, 0) .. min(ax+1, n-1):          // x outer
            for z in max(az-1, 0) .. min(az+1, n-1):      // z inner
                if area grid is gone: stop
                for B in cell (x, z), in cell order: Test(A, B)
changedList.Clear()
```

`Thing::CheckThingForCollision` @ `0x10001100`, which is `Test(A, B)`:

```text
if A == B, or the collider is missing, or objectID(A) == -1, or objectID(B) == -1: skip
h = table[type(A)][type(B)]; if h == nil: skip
if A.min.x <= B.max.x && B.min.x <= A.max.x &&
   A.min.z <= B.max.z && B.min.z <= A.max.z &&
   A.min.y <= B.max.y && B.min.y <= A.max.y:
    h(A, B)
```

The overlap test is inclusive on all three axes, and it does not check whether a handler destroyed A or B earlier in the same pass. **Only `table[type(A)][type(B)]` is consulted.** For a pair whose reverse entry is empty, the handler fires only while the Thing whose type is the row is the one that changed. Robots change every frame, so robot pairs are found from the lower type's side. When both robots are the same type, the pair is tested from both sides, and the `SameType` handlers below drop one of the two calls.

## The area grid has boardSize/4 cells per side

`Board::InitNewBoard` @ `0x10081460` sets `n = boardSize / 4` (signed divide rounding toward zero) and calls `SetMapSize(boardSize)`. `Ground::SetMapSize` @ `0x1007d9b0` sets the world limits and calls `Area::MakeAreas(0, maxX, 0, maxZ, n)` @ `0x100887e0`:

```text
maxX = maxZ = boardSize * worldPerTile     // SetWorldLimits @ 0x10012fe0
cellW = maxX / n;  cellD = maxZ / n
```

`MakeAreas` keeps the old grid when the width, depth, and `n` are unchanged.

**The grid is built twice per board, and the second build uses 6.0.** Boards come from `Board::InitFromFile` @ `0x1007e460`, which calls `Ground::LoadMap(path)` and then `Ground::LoadMap()` @ `0x1007ce90`. Gridz has no `tilm` 1000 resource, so `ReadMap` returns −1 and `LoadMap` runs:

1. `InitDefaultMap` (slot 0x90), which for a `Board` is `InitNewBoard`. That calls `SetMapSize(boardSize)` at `0x100814a4` while world-per-tile still holds the previous screen's value (25.0 after the title screen), and then `SetWorldPerTile(6.0)`.
2. `SetMapSize(1 << map[+2])` (slot 0xa4) at `0x1007cf38`. `InitNewBoard` sets `map[+2]` to log2 of the board size, and board sizes are 8, 16, or 32, so the size is the same. This time world-per-tile is 6.0.

So the grid every game plays on has 24-unit cells (4 tiles), whatever ran before. `Board::SetMapSize` also calls `CreatePieces`, which frees and re-clears the post and wall lattice; nothing has been planted by then, so the second call loses nothing. The emulator harness saw exactly these two `MakeAreas` calls on level 1, with world-per-tile 25.0 and then 6.0.

`Area::ChangeAreas` @ `0x10088b70`, called from `BuildCollisionBox` for every Thing of type 0x10 or above:

```text
cx = clamp(trunc(x / cellW), 0, n-1);  cz = clamp(trunc(z / cellD), 0, n-1)
if Thing is in no cell: if x != 0 || z != 0: append to cell (cx, cz)
elif its cell changed: remove from the old cell (later entries shift down); then the same append
```

Each cell is therefore ordered by when each Thing last moved into it. A Thing at exactly x = 0 and z = 0 is never put in a cell. Types below 0x10 are removed from the grid.

## Boxes are axis-aligned and ignore rotation

`Thing::BuildCollisionBox` @ `0x100015b0`: `min = pos + lo(+0xac)` and `max = pos + hi(+0xb8)`, stored at `+0xc4` and `+0xd0`. When the rotation-centre offset `+0xa0` is nonzero, `pos` is first replaced by that offset rotated by the Thing's rotation plus the position. No class in Gridz sets that offset (inferred), so boxes never rotate.

| Class | `lo` | `hi` | Set in |
| --- | --- | --- | --- |
| Thing default | (−0.75, −0.75, −0.75) | (0.75, 0.75, 0.75) | `Thing::Thing` @ `0x10000020` |
| `Sprite_gdc` | (−2, −0.1, −2) | (2, 4, 2) | `0x10084e00` |
| `PieceSprite`: robots, posts (`PostSprite` derives from it), flail ball | (−1, −0.1, −1) | (1, 3.5, 1) | `0x10088fc0` |
| `BulletSprite`: bullets, pulse rings, missiles | (−1, −1, −1) | (1, 1, 1) | `0x1008e140` |
| `SensorSprite` | (−20, −5, −20) | (20, 5, 20) | `0x1008f370` |
| whip, flail ball, selection rectangle | set by `SetBLLnFUROffsets(lo, hi)` | | `ArmController::MakeWhip` @ `0x1007afe0`, `Hacker5Controller::MakeFlailBall` @ `0x10073250`, `UIPGSelector` |

`SetBLLnFUROffsets` @ `0x100023d0` stores `lo` negated, and skips either vector when it is (0, 0, 0). The flail ball passes (0, 3.5, 0) for both, so its box is x and z ±0 and y from −3.5 to +3.5 around its position (inferred from the call's arguments; check the vector order before relying on it).

**Walls are not Things.** `Board::CreateWallX` and `CreateWallZ` (`0x1007f1a0`, `0x1007f2f0`) only mark the cell's flags and owner and store a nil Thing pointer. The `Robot_WallX` and `Robot_WallZ` handlers therefore never fire in a normal game, and walls stop robots only through tile ownership: the tile limits below and the probes in [robots.md](robots.md).

## The handler table

`PowerGridGame::SetupCollider` @ `0x1002e4e0`, then `AddRobotCollisions` @ `0x1003a0f0` (120 entries; the decompiler drops two of them, (0x2d, 0x2e) and (0x2f, 0x2f), which are read from the disassembly):

| Row (A) | Column (B) | Handler |
| --- | --- | --- |
| builders 0x28-0x2c | post 0x27 | `Worker_Post` |
| robots 0x28-0x36 | walls 0x20, 0x21 | `Robot_WallX`, `Robot_WallZ` (never fire) |
| whip 0x23 | robots | `Whip_Piece` |
| bullet 0x10 | robots | `Bullet_Piece` |
| sensors 0x16, 0x19 | robots | `Sensor_Sprite` |
| cursor 0x18 | robots / shadow 0x1a | `Cursor_Robot` / `Cursor_Shadow` |
| pulse ring 0x22 | post 0x27 | `PulseRing_Post` |
| flail ball 0x24 | post 0x27 | `FlailBall_Post` |

Robot against robot, with the row type ≤ the column type (empty below the diagonal):

| A \ B | builders 0x28-0x2c | striker 0x2d | striker 0x2e | boomer 0x2f | 0x30-0x36 |
| --- | --- | --- | --- | --- | --- |
| builders 0x28-0x2c | same type `Robot_Robot_SameType`, else `Robot_Robot` | `Robot_Striker` | `Robot_Striker` | `Robot_Boomer` | `Robot_Robot` |
| striker 0x2d | | `Striker_Striker_SameType` | `Striker_Striker` | `Striker_Boomer` | `Striker_Robot` |
| striker 0x2e | | | `Striker_Striker_SameType` | `Striker_Boomer` | `Striker_Robot` |
| boomer 0x2f | | | | `Boomer_Boomer` | `Boomer_Robot` |
| 0x30-0x36 | | | | | same type `Robot_Robot_SameType`, else `Robot_Robot` |

Strikers level 4 and 5 (0x30, 0x31) sit in the plain-robot group, so they never ram. A level 1 or 2 striker rams them with `Striker_Robot`, but they do not ram back.

## What each handler does

- `Robot_Striker(A, B)` = `Striker_Robot(B, A)`, and `Boomer_Robot(A, B)` = `Robot_Boomer(B, A)`. The striker or boomer is always passed second to the wrapped handler.
- `Striker_Robot(S, R)` @ `0x10030d00`: if the owners match, `Robot_Robot(S, R)`. Otherwise, if `S.CanAttack()` (30-tick cooldown), `R.ApplyDamage(-S.weapons)`, and a destroyed `R` explodes, plays its sound, and is deleted.
- `Striker_Striker(A, B)` @ `0x10034a20`: A hits B, then B hits A, each gated by its own cooldown.
- `Robot_Boomer(R, B)` and `Striker_Boomer(S, B)`: if the owners differ, the boomer's `DoBoom` sets its fire flag. Then `Robot_Robot(R, B)` or `Striker_Robot(S, B)`.
- `Boomer_Boomer(A, B)` @ `0x1008acb0` runs only when **B's address is below A's** (`cmplw`, an unsigned heap pointer compare). Different owners make both boom, then `Robot_Robot(A, B)`. A port can pick either fixed order, since the two orders differ only by which side of `Robot_Robot` each boomer is on.
- The `SameType` handlers run their inner handler only when `objectID(A) < objectID(B)`.
- `Worker_Post(W, P)` @ `0x10030ac0`, same owner only (and in network play only for player 1): `P.ApplyDamage(+W.weapons)` (repair), `P.CheckState(0x7d4)`, `PostAffected`, `Board::ActivatePost`, `Board::RepairPost`, and a sound when the post activates.
- `Whip_Piece(whip, R)` @ `0x100342f0`, offline: if the owners differ, `R.SetOwner(whip owner)` (slot 0x84), so **the enslaver converts the robot**. If the whip belongs to player 1 it then draws **`GetRandom(10)`** and plays sound 0x697d when the result is below 3. This draw does not depend on the sound setting. Once converted, the owners match and the draws stop. In network play the master instead deals 32 damage and recreates the robot for the whip's owner.
- `Bullet_Piece` and `Sensor_Sprite`: see [robots.md](robots.md).
- `PulseRing_Post(ring, P)` @ `0x1008ba50` (Builder4's pulses, type 0x22): it asks the ring for its shooter (`BulletSprite::GetShooter`, slot 0x8c) and does nothing if the shooter is gone. **Same owner** (and in network play only player 1): the post is repaired exactly as in `Worker_Post`, with the shooter's weapons, and **only if the post activates** does the ring get state 0x44f and stop. A ring that touches an own post that was already active passes through and can repair the next post. **Different owner:** the ring gets 0x44f and is absorbed, with no damage.
- `FlailBall_Post(ball, P)` @ `0x1008bcd0` (Hacker5's flail, type 0x24): only for an enemy post. The ball's type is set to 0, which disables it until Hacker5 restores 0x24 after 45 ticks ([robots.md](robots.md)). Offline, `P.ApplyDamage(-ball.weapons)` (the ball copies its hacker's weapons), then `PostAffected2(owner, P, 0x36)`. A surviving post gets state 0x7d3; **unlike a hack, there is no `Board::DamagePost`**, so the cell's damaged flag 4 is not set. A destroyed post gets 0x83a and `Board::DestroyPost(x, z, 1)`, with **no `AIPGController4::PostSpotAvailable`** call. It plays sound 0x697f, then 0x698d (player 1's post) or 0x6989.
- `Cursor_Robot(cursor, R)` @ `0x100330b0` passes `R` to the cursor's `UIPGSelector::PossibleTarget` @ `0x100745f0`. It considers only player 1's robots, and none whose state is 0x3e9. It keeps the one nearest the cursor and replaces the kept robot only when the new one is strictly nearer. The distance is `f32(sqrt(fma(dz, dz, fma(dx, dx, f32(dy·dy)))))`, where (dx, dy, dz) = cursor − robot rounded to float32 per axis and each `fma` is one `fmadds` rounding. This differs from `GetDistanceTo` ([robots.md](robots.md)), which adds dz² in double precision. `ValidateClosestThing` @ `0x10074fe0` drops the kept robot once `GetDistanceTo(cursor, robot) > 3` (0.5·wpt, `0x100b7748`). While the selection flag `+0xe4` is set, `PossibleTarget` also hands the kept robot to slot 0x40 of the selected Thing's controller. This is mouse selection: it only changes game state through what the player does with the selection.
- `Cursor_Shadow(cursor, S)` @ `0x10042ea0` asks the shadow's controller for its target (slot 0x3c, the robot it follows; `MakeRobot` gives every robot a type-0x1a shadow) and passes that robot to the same `PossibleTarget`. Pointing at a robot's shadow selects the robot.

## The camera wakes only Things that do not always update

`Collider::Init` @ `0x100088b0` fills row 0xf (camera) with `Thing::Camera_Thing` @ `0x10001720` for every type 1-127:

```text
Camera_Thing(camera, T): T.woken(+0x26) = 1; T.countdown(+0x14) = 10
```

`Thing::UpdateThing` runs a Thing's controller only when `+0x26` or `+0x28` is set (checked in the disassembly at `0x100012f4`). After each update it decrements `+0x14`, and it clears `+0x26` once the countdown drops below 1. Only `SetAlwaysUpdates` @ `0x100020a0` sets `+0x28`.

**Robots always update.** Every case of `MakeRobot` @ `0x10030040` branches to a shared tail at `0x10030960`, which Ghidra's output leaves out. That tail calls `SetAlwaysUpdates(robot, 1)` at `0x100309d0`, so robots run their controllers every frame wherever the camera is. The computer players, the cursor, bullets, sensors, and pulses also have the flag.

Things without the flag include posts, the Enslaver's whip segments (`ArmController::MakeWhip` @ `0x1007afe0`), Hacker 5's flail ball (`MakeFlailBall` @ `0x10073250`), and **the Enslaver's arm Thing itself**. Neither `MakeWhip` nor `MakeFlailBall` calls `SetAlwaysUpdates`. The arm is a `PieceSprite` (Maker class 0x9f, type 0x11) that `MakeRobot` creates with `Maker::Make(..., 0x9f, 0x33)` at `0x1003067c` and stores at `0x54(r1)`. The shared tail flags only the robot at `0x40(r1)`, `Maker::Make` @ `0x10007860` never touches `+0x28`, and the `Thing` constructor clears it (`stb r6=0, 0x28` at `0x10000088`). The only other stores to `+0x28` are in `SetAlwaysUpdates` and the sensor, text-background, and horizon sprite constructors. So **`ArmController::PrivateChange` runs only on frames when the arm Thing is awake**: the arm stops following the Enslaver, the whip stops advancing its frame timer, and the tip stops moving once the camera has not touched the arm for 10 updates. Those Things run their own controllers only while the camera wakes them.

The camera is a `PGCamera`, the only one `PowerGridGame::Setup` creates. Its constructor sets the force-rebuild flag, so the camera joins the changed list every frame. Its type is 0xf, so it is tested against every Thing in slot order. **Its box is ±100 units in x and z and ±50 in y, around a point 50 units in front of the camera** along its own −z (the `+0xa0` offset rotated by the camera's rotation). The box does not depend on the board; it comes from constants:

- `Camera::Camera` calls `SetCameraDistance`, which calls `SetCollisionBox` through vtable slot 0x80 (`0x10003c64`). The call runs inside the base constructor, while the object still has `Camera`'s vtable, so it reaches **`Camera::SetCollisionBox` @ `0x10003b80`**. That function reads the TOC table at `0x100a3250` (0, −0.2, −50, −100, 100, 50) and sets offset (0, 0, −50), low corner (−100, −50, −100), and high corner (100, 50, 100).
- `PGCamera::SetCollisionBox` @ `0x10004130` (offset (0, 0, −12.5), ±25) is dead code: nothing calls it directly, and `SetCameraDistance` runs only from the `Camera` and `SpriteCamera` constructors, before `PGCamera`'s vtable is installed.

The emulator harness measured the same box (`harness/captures/camera-1/camera.jsonl`). With no input the camera never moves, and on level 1 the box covers the whole board.

- The camera wakes Things during the collision pass, after the update pass, so a Thing entering the box runs from the next frame on.
- The countdown is in updates, not ticks: `UpdateThing` decrements it once per frame even when `dt` is 0.
- The harness's `enslaver-1` capture shows this. The camera last woke the arm at the end of the 17513 frame. The arm's `PrivateChange` then ran on exactly 10 more frames (17556 to 17815) and stopped. The camera came back at 18987 and woke the arm in that frame's collision pass. The arm next ran at 19002, the frame after. The countdown is the short at `+0x14`, outside the `+0x24`–`+0x2b` flag bytes, so `+0x26` reads 1 on every call while it runs down. Meanwhile the Enslaver robot, which always updates, kept calling `StartWhip`.
- The camera still takes part in collision testing every frame, so a clone must keep it in the changed list in the right slot. The heading also feeds robot turns (`DoTurnToDirection` in [robots.md](robots.md)).

## Robot contacts push or block

`PieceSprite::Robot_Robot(A, B)` @ `0x10089390`, with the constants at `0x100a4a28`:

```text
(vB, dirB) = LastVelocity(B); (vA, dirA) = LastVelocity(A)
toA = AngleToTarget(B.pos, A.pos)
pushed = false
r = AddAngle(toA, -dirB)
if r <= 45 || r >= 315:              A.controller.StartPush(vB * mass(B) * 0.3, dirB); pushed = true   // B drove into A
r = AddAngle(AddAngle(toA, 180), -dirA)
if !(45 < r && r < 315):             B.controller.StartPush(vA * mass(A) * 0.3, dirA); pushed = true   // A drove into B
if !pushed:                                                                                           // block instead
    if A.x <= B.x: A.limit.maxX = B.box.min.x; B.limit.minX = A.box.max.x
    else:          B.limit.maxX = A.box.min.x; A.limit.minX = B.box.max.x
    if A.z <= B.z: A.limit.maxZ = B.box.min.z; B.limit.minZ = A.box.max.z
    else:          B.limit.maxZ = A.box.min.z; A.limit.minZ = B.box.max.z
```

`PieceSprite::ComputeLastVelocity` @ `0x1008a740` gives speed `= distance(prior position +0x88, position +0x64) / dt`, or the table constant when `dt` is 0, and direction `= AngleToTarget(prior, position)`. The prior position is saved at the start of the robot's own `Controller::Change` (and again in `DoRandomMove`), so this is how far the robot moved during its last update. **Every Thing has mass 1.0** (`+0xe4`, set in the Thing constructor and never changed), so a push starts at 0.3 × speed and slows by 0.1 per tick (see `ApplyPush` in [robots.md](robots.md)). A push never carries a robot onto an enemy or off-map tile: `ApplyPush` checks the owner of the tile at the pushed position, and on a foreign tile it skips the move and ends the push. A robot standing still has speed 0, and the angle test against direction 0 can still start a zero-speed push. That push ends on the next `ApplyPush` and blocks the limit branch.

## Motion limits clamp a robot's box once per frame

Every `Sprite_gdc` carries limits `min (+0x118)` and `max (+0x124)`. During a frame they collect constraints in this order:

1. At the end of the previous frame's `LimitMotion`, `PieceSprite::ResetLimits` (slot 0x80) @ `0x100898d0` sets them to the world limits, `(0, −50, 0)` to `(size·wpt, −50, size·wpt)` (`SetWorldLimits` @ `0x10012fe0`). The y limits do not matter because the clamp only touches x and z.
2. In the collision pass, `Robot_Robot`'s block branch overwrites single faces. A later contact in the same pass overwrites an earlier one, with no min or max.
3. In the robot's next `PrivateChange`, after its movement step, `LimitMotion` @ `0x10065530` runs:

```text
AdjustLimitsForCurrentTile():                                 // 0x1008a8f0, only when the robot stands on its own tile
    (tx, tz) = World2Tile(pos); c0 = TileCorner2World(tx, tz); c1 = TileCorner2World(tx+1, tz+1)
    if owner(tx, tz-1) not in {mine, 0}: minZ = max(minZ, c0.z)
    if owner(tx, tz+1) not in {mine, 0}: maxZ = min(maxZ, c1.z)
    if owner(tx-1, tz) not in {mine, 0}: minX = max(minX, c0.x)
    if owner(tx+1, tz) not in {mine, 0}: maxX = min(maxX, c1.x)
(lo, hi) = limits; ResetLimits()
p = position; (bmin, bmax) = current box                     // box from the last BuildCollisionBox
if bmin.x < lo.x: p.x += lo.x - bmin.x
if bmax.x > hi.x: p.x -= bmax.x - hi.x
if bmin.z < lo.z: p.z += lo.z - bmin.z
if bmax.z > hi.z: p.z -= bmax.z - hi.z
if owner(World2Tile(p)) in {0, mine}: MoveTo(p)
BuildCollisionBox()
```

The box used is the one built after the previous frame's update, unless the movement step rebuilt it. The tile owner check uses `World2Tile`, which truncates `x / wpt` toward zero. **Enemy neighbour tiles act as walls only while the robot stands on its own tile**, and an unowned neighbour never blocks. `IsPinned` (both limit extents below 2.0) is measured right after `ResetLimits`, so it sees the next frame's limits, which are mostly the world limits plus this frame's collisions (inferred from the call order).

## Starting positions

The engine thread decoded `PowerGridGame::GetStartingPosition(player, &x, &z)` @ `0x10039980`, which Ghidra could not follow. Three of its cases were checked against capstone disassembly of the PEF: 3 players, 4 players, and all of 10 players. The outer jump table at `r2−0x1f0c` (`0x100b04c4`) is keyed by the player count `+0x316`; counts 0 and 1 call `ErrorTerminate`. For 8, 9, and 10 players a second jump table keyed by player number picks the case. With `S` the board size `+0x31c` and `h = trunc(S/2)`, results are tile `(x, z)`:

| Players | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 2 | (1, 1) | | | | | | | | |
| 3 | (h, 1) | (1, h) | | | | | | | |
| 4 | (1, 1) | (S−2, 1) | (1, S−2) | | | | | | |
| 5-8 | (h, 1) | (h, S−2) | (1, h) | (S−2, h) | (1, 1) | (S−2, 1) | (1, S−2) | | |
| 9 | as 8 | | | | | | | (h−1, h−1) | |
| 10 | (h, 0) | (h, S−1) | (0, h) | (S−1, h) | (1, 1) | (S−2, 1) | (1, S−2) | (trunc(S/3)+1, h) | (trunc(2S/3), h−1) |

Player 1 is always `(S−2, S−2)`. A player number with no case returns without writing `x` or `z`. In network play (`+0x3a` set) the player number is first mapped through `NetGame::RemoveSkippedFromOrder`.

## Settled former open items

- Where the camera sits each frame is in [player.md](player.md), "The camera copies the piece's position and rotation in the same frame". Its heading stays 0 in single-player play.
- The whip's box: `ArmController::MakeWhip` @ `0x1007afe0` builds both vectors of `SetBLLnFUROffsets` from the floats at `0x100a488c + 0xc` and `+0x10` (2.0 and 3.0), so `lo` = `hi` = (2, 3, 2), on the last segment only (`+0xc6`), which it also sets to always change. [robots.md](robots.md) has the whip's segment order.
