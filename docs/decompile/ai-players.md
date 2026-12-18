# Gridz 1.5.1 computer players: AIPGController .. AIPGController5

This file documents the computer-opponent controllers precisely enough to reimplement them tick-exactly in JS. Read it next to `docs/decompile/gridz-reference.md`. Addresses are code addresses in `re/bin/Gridz.pef`. Offsets are byte offsets into the controller object unless stated otherwise. Types: `short` = s16, `long`/`int` = s32, `UInt32` = u32, `float` = f32 (round after every op; `fmadds` where noted).

Sources: `re/decomp/by_class/AIPGController*.c`, `re/decomp/vtables.tsv`, and PowerPC disassembly of every function named below (dumped with `re/scripts/DumpAsm.java`; the disassembly overrides the decompiler wherever they disagree, and the places where they disagree are called out). Constants were read with `re/scripts/DumpWords.java`. The state tables come from `re/decomp/control_scripts.txt` and `original/resources/.../quilt/AI Player 2 Control/Stbl/*.bin`.

"Inferred" marks a claim that follows from the code but was not traced end to end. "OPEN" marks something not determined, with the address to read.

## 0. Summary

- **Difficulty → class.** `PowerGridGame::CreateOtherPlayer(p, aiType)` @ `0x10031540`, with `aiType = PowerGridGame+0xa60`:
  - 1: `AIPGController3` (alloc 0xfc), resources "AI Player 1 Control".
  - 2: `AIPGController4` (alloc 0x204), resources "AI Player 2 Control", then `SetMoveTime(+0x324,+0x326)` and `SetRobotLevels(&+0x328)`.
  - 3: `AIPGController5` (alloc 0x21c), resources "AI Player 2 Control", with the same two calls.
  - Other values call `ErrorTerminate`.
  - After that it calls virtual `SetTileLocation(startTileX, startTileZ)` (slot 0x54), `SetController`, `AddAnimationResources`, and `AddStateResources`.
  - When `+0xa5b` is set (the reward level), types 2 and 3 also get `KillPlayer()` and `SetInGame(0)`.
  - The game's `DoMethod` sets `+0xa60` to 2 (method 0xa2e) or 3 (method 0xa2d); saved games restore it from `PGSavedGameFile+0x18c`. No code path found sets it to 1, and no "AI Player 1 Control" resource exists in the quilt or in `control_scripts.txt`. The `PowerGridGame` constructor sets `+0xa60 = 2` (`li r0, 2` at `0x1002bea8`, stored at `0x1002bee4`), so a new game uses `AIPGController4` unless the player picks the other difficulty. `ShowGameSummery` saves `+0xa60` into the campaign file.
- **AIPGController3 does nothing that affects the game.** Its state methods go to `AIPGController2::DoMethod` @ `0x10060460`, which is a single `blr`. It consumes no random numbers. It only earns energy (`CheckEnergy`) and clamps its position (`LimitMotion`).
- **AIPGController4** (normal) is a utility AI. On each "move tick" it recomputes five need scores and picks the largest need over a threshold of 500 that it can afford. It then runs the matching state of the "AI Player 2 Control" script, which calls one of BuildPosts, BuildBuilders, BuildStrikers, BuildHackers, SaveEnergy, DoNothing, or DoRandomMove.
- **AIPGController5** (hard) uses AIPGController4's frame loop and helpers. It replaces the need logic: needs grow from aggression ratios and threats, and a need reaching 500 queues a build event at a tile. A ≤6-entry event queue is then executed by `HandleNextAIEvent`.
- **Random numbers.**
  - Creation, for types 2 and 3: `GetRandom(21)`, `GetRandom(360)`, `GetRandom(16)` in the AIPGController4 constructor; `GetRandom(max-min+1)` in SetMoveTime when min<max; `GetRandom(6)` in SetRobotLevels.
  - Per decision: `GetRandom(10)` in ChooseRectangle (occasionally), `GetRandom(n-1)` when a robot with more than two commands is built, and `GetRandom(3)` twice in DoRandomMove.
  - The full list is in section 4.

## 1. Class hierarchy and overrides

```
Controller
 └ UI3DController
    └ UIPGController            (human player base; energy, LimitMotion)
       └ AIPGController          ctor 0x1005ff00
          └ AIPGController2      ctor 0x10060310
             └ AIPGController3   ctor 0x10060c60   (difficulty 1)
                └ AIPGController4   ctor 0x10060ff0   (difficulty 2)
                   └ AIPGController5   ctor 0x10094950   (difficulty 3)
```

Vtable slots that matter, from `vtables.tsv` (each column is the class's own vtable):

| slot | name | AIPG | AIPG2 | AIPG3 | AIPG4 | AIPG5 |
|---|---|---|---|---|---|---|
| 0x14 | PrivateChange | **AIPG** 0x10060020 | **AIPG2** 0x10060a40 | AIPG2 | **AIPG4** 0x100613c0 | AIPG4 |
| 0x1c | DoMethod | Controller | **AIPG2** 0x10060460 (empty) | AIPG2 | **AIPG4** 0x10061fa0 | **AIPG5** 0x10095ae0 (→Controller::DoMethod) |
| 0x28 | PossibleTarget | Controller | **AIPG2** 0x10060970 | AIPG2 | **AIPG4** 0x10063eb0 | **AIPG5** 0x10095830 |
| 0x48 | CheckEnergy | UIPG 0x10077bd0 | UIPG | UIPG | UIPG | UIPG |
| 0x4c | ExpandLimits | **AIPG** 0x100601b0 (empty) | AIPG | AIPG | AIPG | AIPG |
| 0x50 | CheckMove | **AIPG** 0x10060120 (empty) | **AIPG2** 0x10060740 | AIPG2 | AIPG2 (never called) | AIPG2 (never called) |
| 0x54 | SetTileLocation | **AIPG** 0x10060160 | AIPG | AIPG | **AIPG4** 0x10064850 (same body) | AIPG4 |
| 0x58 | ResetMoveRate | **AIPG** 0x10060200 | AIPG | AIPG | **AIPG4** 0x100641b0 | **AIPG5** 0x10095a90 |
| 0x5c | BuildRobot | – | **AIPG2** 0x100604a0 | AIPG2 | **AIPG4** 0x10064200 | AIPG4 |
| 0x60 | DoTurnRight | – | **AIPG2** 0x10060670 | **AIPG3** 0x10060ed0 | AIPG3 | AIPG3 |
| 0x64 | DoTurnLeft | – | **AIPG2** 0x100608a0 | **AIPG3** 0x10060e50 | AIPG3 | AIPG3 |
| 0x68 | CannotBuildPost | – | **AIPG2** 0x10060ac0 | **AIPG3** 0x10060dc0 | AIPG3 | AIPG3 |
| 0x6c | StartNewBox | – | **AIPG2** 0x10060b40 | **AIPG3** 0x10060f50 | AIPG3 | AIPG3 |
| 0x70 | ComputeNeeds | – | – | – | **AIPG4** 0x10061510 | **AIPG5** 0x100950f0 |
| 0x74 | CheckNeeds | – | – | – | **AIPG4** 0x10061670 | **AIPG5** 0x10095380 |
| 0x78 | DoRandomMove | – | – | – | **AIPG4** 0x10064970 | **AIPG5** 0x10095f40 |
| 0x18 | DrawDebugInfo | UIPG | UIPG | UIPG | **AIPG4** | **AIPG5** (debug only) |

Non-virtual helpers:

- AIPGController3: `SetBoxSize` 0x10060d70.
- AIPGController4:
  - `LimitNeeds` 0x100617c0.
  - `Determine{Territory,Builder,Hacker,Striker,Energy}Need` 0x100618c0 / 0x10061a00 / 0x10061b60 / 0x10061cf0 / 0x10061ee0.
  - `ComputeVariables` 0x100620a0, `ComputeEnergyRatios` 0x100621b0, `ComputeTilePercentRatios` 0x10062330.
  - `AddTo` 0x10062600, `GetRobotCounts` 0x10062670, `CreateRobotRatioCollections` 0x100629c0, `ComputeRatio` 0x10062a90.
  - `DoNothing` 0x10062b80, `BuildPosts` 0x10062c40, `BuildBuilders` 0x10062df0, `BuildStrikers(UChar)` 0x10062f40, `BuildHackers` 0x10063120, `SaveEnergy` 0x10063290 (empty).
  - `ChooseRectangle` 0x100632d0, `ValidateRectangle` 0x10063480, `ChangeRectangle` 0x10063640, `PlantPostAndMove` 0x10063830, `BuildInitialRect` 0x10063b20.
  - `ComputePostRatios` 0x10063c50, `Patrol` 0x10064610.
  - `SetMoveTime` 0x100648a0, `KillPlayer` 0x10064930, `SetRobotLevels` 0x10064ae0.
  - `CheckWaitEnergyTimer` 0x10064da0, `CheckPostSpots` 0x10064e60, `PostSpotAvailable` 0x10064f50.
- AIPGController5:
  - `HandleNextAIEvent` 0x10094cd0, `GetFirstAffordableEvent` 0x10094e40, `AddAIEvent` 0x10094eb0, `BuildRobotAtLocation` 0x10095030.
  - `FindCheapestEvent` 0x10095a30, `PostAttacked` 0x10095b40, `CheckAggression` 0x10095c50, `ComputeSmartsRate` 0x10095ef0.

`this+0xc` is `Controller::controlledThing`, the AI's `PlayerPieceSprite` ("piece" below). It is also the `param_2` thing passed to `PrivateChange`.

## 2. Fields

Inherited from Controller / UIPGController (only those used here):

| off | type | name | notes |
|---|---|---|---|
| +0x0c | Thing* | piece | the AI player's PlayerPieceSprite |
| +0x38 | ptr | curStbl | current state table (Controller) |
| +0x3e | short | curStblId | 1000 at start (Stbl 1000 has first byte 1 = default) |
| +0x9e | long | ownedTiles | UIPG, set by ComputeEnergy |
| +0xa2 | long | energyRemainder | UIPG |
| +0xa6 | long | percentOwned | UIPG; `PlayerPieceSprite::GetPercentOwned` returns this via `UIPGController::GetPercentOwned` |
| +0xaa, +0xae | long | homeTileX, homeTileZ | UIPG ctor sets -1; `SetHomeTile` |

AIPGController (ctor 0x1005ff00):

| off | type | name | init |
|---|---|---|---|
| +0xc0 | long | tileX | 0, then SetTileLocation(start x) |
| +0xc4 | long | tileZ | 0, then SetTileLocation(start z) |
| +0xc8 | short | stepDZ (AIPG2 turn vector, inferred axis) | 0 |
| +0xca | short | stepDX | 0 |
| +0xcc | short | stepsLeft | 0 |
| +0xce | byte | (unused) | 0 |
| +0xd0 | long | moveTimer (ticks) | 0 |
| +0xd4 | short | moveTime (ticks) | 60 |

AIPGController2 (ctor 0x10060310). The constructor sets `+0xd8 = 0`, calls `AIPGController2::DoTurnRight` (vtable is still AIPG2's), and then sets the values below:

| off | type | name | init |
|---|---|---|---|
| +0xcc | short | stepsLeft | 4 (after DoTurnRight: heading 1 → +0xca=0, +0xc8=-1) |
| +0xd6 | short | sidesLeft (AIPG2/3) / **rectWalkDir 0..3 (AIPG4/5)** | 4 |
| +0xd8 | short | heading 0..3 | 1 after DoTurnRight |
| +0xda | short | cannotBuildCount | not initialised |
| +0xdc | short | (compared `> 10` in CheckMove, never written except here) | 0 |
| +0xde | byte | turnParity | 0 |
| +0xe0 | short | enemySightings (counted by PossibleTarget, cleared every frame) | 0 |
| +0xe2 | long | wallTimer (ticks) | 0 |
| +0xe6 | float | 0.25 (word at 0x100a4410, unused) | 0.25 |
| +0xea | short | 900 (unused) | 900 |
| +0xec, +0xf0 | long | savedTileX, savedTileZ | 0 |

AIPGController3: `+0xf4,+0xf6,+0xf8,+0xfa` short[4] boxSide, all 4 (`SetBoxSize(4)`).

AIPGController4 (ctor 0x10060ff0). These fields overlay the end of AIPG3. AIPG3 allocates 0xfc bytes, so AIPG4 never uses `+0xf4..+0xfa`.

| off | type | name | init / meaning |
|---|---|---|---|
| +0xd4 | short | moveTime | `30 + GetRandom(21) - 10`, then overwritten by SetMoveTime |
| +0xfc | short | owner | set by ComputeVariables each decision |
| +0xfe | byte | haveRect | 0 |
| +0xff | byte | rectSearchStarted | 0 |
| +0x100 | byte | rectLoopDone | (not initialised; set before use) |
| +0x102 | Rect | rect: top=z0 (+0x102), left=x0 (+0x104), bottom=z1 (+0x106), right=x1 (+0x108) | SetRect 0 |
| +0x10a | Rect | baseRect: top +0x10a, left +0x10c, bottom +0x10e, right +0x110 | SetRect 0 |
| +0x112 / +0x114 | short | startZ / startX (first perimeter post next to an owned post) | |
| +0x116 / +0x118 | short | curZ / curX (walker position on the perimeter) | |
| +0x11a | float | searchDir (degrees) | `(float)GetRandom(360)` |
| +0x11e | float | searchStep (degrees) | `(float)(GetRandom(16) + 15)` → 15..30 |
| +0x122 | float | stepAccum | 0.0 |
| +0x126 | float | searchDist (tiles) | (set to 0.0 in ChooseRectangle) |
| +0x12a | long | maxBadPerimeter = size+1 | BuildInitialRect |
| +0x12e | short | rectChanges (failed shifts since the last valid rectangle) | 0 |
| +0x130 | RwV3d | targetPos (x,y,z float) | 0,0,0; = piece position after every decision |
| +0x13c | float | buildRadius = 3.0f * WorldPerTile | |
| +0x140 | float | approachStep = 2.0f * WorldPerTile | |
| +0x144..+0x14c | short[5] | needThreshold (terr, builder, striker, hacker, energy) | 500 each, never changed |
| +0x14e..+0x156 | short[5] | prevNeed (debug only) | 0 |
| +0x158 | short | needTerritory | 0 |
| +0x15a | short | needBuilder | 0 (AIPG5: 500) |
| +0x15c | short | needStriker | 0 |
| +0x15e | short | needHacker | 0 |
| +0x160 | short | needEnergy | 0 |
| +0x162..+0x16a | short[5] | needBonus (same order), added to needs at the end of ComputeNeeds | 0 |
| +0x16c | long | energy (cached `GetCurrentEnergy`) | 0 |
| +0x170 | long | percentOwned (own) | |
| +0x174 | long | claimedPercent = own% + Σ listed players' % (own counted twice), clamped 0..100 | |
| +0x178 | long | activePosts (own) | |
| +0x17c | long | inactivePosts (own) | |
| +0x180 | long | allInactivePosts = Σ listed players' inactive posts | |
| +0x184, +0x188 | Collection* | active/inactive post ratios (written, never read) | 0 |
| +0x18c | Collection* | postSpots (cap 10; item = `(z << 16) | (x & 0xffff)`) | 0 |
| +0x190..+0x1a0 | long[5] | own builder count per level | |
| +0x1a4..+0x1b4 | long[5] | own striker count per level | |
| +0x1b8..+0x1c8 | long[5] | own hacker "counts": **all five hold the count of type 0x32** (bug, section 3.4) | |
| +0x1cc / +0x1d0 / +0x1d4 | Collection* | builder / striker / hacker ratios | 0 (created per decision) |
| +0x1d8 | Collection* | energyRatios | 0 |
| +0x1dc | Collection* | tilePercentRatios | 0 |
| +0x1e0 | byte | patrolActive | 0 |
| +0x1e2 / +0x1e4 | short | patrolZ / patrolX | |
| +0x1e6 | byte | killed (KillPlayer) | 0 |
| +0x1e8 | long | waitEnergyTimer (ticks) | 0 |
| +0x1ec | short | waitLowCost | 0 |
| +0x1ee | short | minEnergyForPosts | 1 |
| +0x1f0 / +0x1f2 | short | builderLo / builderHi | 1 / 0 |
| +0x1f4 / +0x1f6 | short | strikerLo / strikerHi | 1 / 0 |
| +0x1f8 / +0x1fa | short | hackerLo / hackerHi | 1 / 0 |
| +0x1fc / +0x1fe / +0x200 | short | builderCost / strikerCost / hackerCost (CheckNeeds affordability) | 20 / 40 / 60 |
| +0x202 | byte | underHackerAttack | 0 |

AIPGController5 (ctor 0x10094950, after the AIPG4 constructor):

| off | type | name | init |
|---|---|---|---|
| +0xd4 | short | moveTime | 120, then overwritten by SetMoveTime |
| +0x15a | short | needBuilder | 500 |
| +0x204 | Collection* | eventQueue (cap 10, at most 6 used) | 0 |
| +0x208 | RwV3d | threatPos | 0,0,0 (float at 0x100a4ae0 = 0.0) |
| +0x214 | short | hackerAggr (divisor) | 150, recomputed each decision |
| +0x216 | short | builderAggr | 15 |
| +0x218 | short | strikerAggr | 10 |
| +0x21a | short | smarts | 4 (`ComputeSmartsRate`) |

Constants (block at 0x100a4418, TOC slot r2-0x7158):

- `+0` = 2.0, `+4` = 3.0, `+8` = 0.0, `+0xc` = 100.0, `+0x10` = 360.0, `+0x14` = 1.0.
- `WorldPerTile` is the global float at 0x100b774c, set by `SetWorldPerTile` (r2+0x537c). `Board::InitNewBoard` sets it to 6.0 for every board, so `buildRadius` is 18 and `approachStep` is 12.
- `mapSize` is the global long at 0x100b7740 (r2+0x5370).
- `AddAngle` @ 0x10013990 uses 0.0/360.0/1.0 at 0x100a3340/0x100a334c/0x100a3350. `FastSin/CosDegrees` multiply by `0x3c8ef998` (π/180 as float), call libm `sin`/`cos`, and round to float.

## 3. Per-frame flow

### 3.0 Where the AI runs in a frame

- **AI piece Things.** Each AI piece is created in `CreateOtherPlayer` (players 2..N, in order, after the human). It has `SetAlwaysUpdates(1)` and `SetAlwaysInScene(1)`, so `Thing::UpdateThing` calls `Controller::Change(piece)` → `PrivateChange` every frame, in Thing-collection order.
- **Sensor Thing.** `CreateOtherPlayer` also creates a sensor Thing (`Maker::Make(..., 0xad, 0x49)`) with a `FollowController`. Its target is the AI piece, and its collision box offsets come from the floats at `PTR_DAT_100ab1c4+0x6c/+0x70`. Maker class 0xad is `SensorSprite2` (`MakeObject` @ 0x1008fa00, TOC slot 0x100aaccc), whose constructor @ 0x1008f840 sets type 0x16 and the always-update flag `+0x28`, and `CreateOtherPlayer` never changes the type. So it is a type-0x16 sensor, which `SetupCollider` pairs with every robot type 0x28..0x36, and it runs every frame wherever the camera is. During `Thing::CheckForCollisions`, which runs after all Things have updated, `SensorSprite::Sensor_Sprite(sensor, robot)` @ 0x1008f4f0 calls `targetPiece->controller->PossibleTarget(robot)` (slot 0x28) for every robot overlapping the sensor whose target is not the robot itself. This is how the AI "sees" robots: own ones and enemy ones.
- **Cursor collisions.** `Cursor_Robot` (cursor 0x18 vs robot) also calls `PossibleTarget` on the cursor's controller. Only `TestCursor3dSprite` sets type 0x18, and `PopulateLevel1` calls it once, for the human's cursor (a `UIPGSelector`), so this never reaches an AI controller.
- **PostAffected.** `PowerGridGame::PostAffected(owner, post, actor)` @ 0x10035e60 runs when a post is hit or repaired, from `Worker_Post`, `RobotBreakerController::DoHitPost`, `PulseRing_Post`, and `HammerController::DoHitPost`. If `game+0xa60 != 3` and `owner > 1`, it calls `ownerController->PossibleTarget(actor)` **three times in a row** (disassembly confirms three slot-0x28 calls). For difficulty 3, `PostAffected2(owner, post, actorType)` @ 0x10045370 instead calls `AIPGController5::PostAttacked(actorType, &postPos)`.
- **PostSpotAvailable.** When a hacker owned by player > 1 destroys a post, `RobotBreakerController::DoHitPost` @ 0x10072430 calls `AIPGController4::PostSpotAvailable(x, z)` on the hacker owner's controller (no type check).

### 3.1 Shared skeleton: `AIPGController::PrivateChange` @ 0x10060020 (used by AIPG2/3 via AIPG2::PrivateChange)

```c
// returns 0 ("not changed")
if (piece != 0 && piece->IsInGame()) {
    moveTimer += dt;                                  // long += UInt32 (global 0x100b8a5c)
    if ((UInt32)moveTimer > (UInt32)(long)moveTime)   // cmplw: UNSIGNED compare
    {   this->ResetMoveRate();                        // slot 0x58
        this->CheckMove(piece);                       // slot 0x50
    }
    this->CheckEnergy(piece);                         // slot 0x48 = UIPGController::CheckEnergy (income, see reference doc)
    UIPGController::LimitMotion(piece);               // clamp x,z into the piece's limits
}
```

`AIPGController2::PrivateChange` @ 0x10060a40 calls the function above and then sets `enemySightings(+0xe0) = 0`.

`AIPGController::ResetMoveRate` @ 0x10060200 is used by AIPG/2/3:

```c
rel = PowerGridGame::RelativeEnergy(GetOwner(piece));
      // = myEnergy - (UInt32)Σ(all players' energy) / (UInt32)numPlayers   (0x10038160)
if (rel >= 500)       moveTimer -= (moveTime*12)/10;   // signed /10, trunc toward 0
else if (rel <= -500) moveTimer -= (moveTime*8)/10;
else                  moveTimer -= moveTime;
```

The compare in PrivateChange is unsigned. A negative `moveTimer` therefore triggers again on every frame and keeps getting more negative. With moveTime 60 this happens as soon as a trigger with `rel >= 500` sees `moveTimer < 72`. From then on an AIPG3 runs CheckMove every frame. That has no visible effect (section 3.2).

### 3.2 AIPGController3 (difficulty 1): inert

`AIPGController2::CheckMove(piece)` @ 0x10060740:

```c
savedTileX = tileX; savedTileZ = tileZ;
pos = piece->GetPosition();
wall = Board::FindNearestActiveWall(&pos, GetOwner(piece), 5, 0);     // 0x10080ce0
if ((short)+0xdc > 10 || wall != 0) {
    wallTimer -= dt;                       // long, signed test
    if (wallTimer <= 0) CheckState(0x84e);
}
if (enemySightings >= 4)       CheckState(0x84f);
else if (enemySightings != 0)  CheckState(0x84d);
else                           CheckState(0x84b);
```

- **PossibleTarget.** `AIPGController2::PossibleTarget(t)` @ 0x10060970 increments `enemySightings` when `t` and the piece have different owners. It calls `GetType(t)` and discards the result.
- **States do nothing.** `CheckState` dispatches the state's method through `DoMethod`, and `AIPGController2::DoMethod` is a bare `blr`, so no state changes the game. "AI Player 1 Control" is also absent from the extracted resources.
- **Unreachable for AIPG3.** These methods have no callers on this class:
  - BuildRobot (AIPG2 @ 0x100604a0; buys at the nearest own active tile within radius 1, then 8);
  - DoTurnLeft/DoTurnRight (heading ±1 mod 4; sets the (dx,dz) step and `stepsLeft = 4`; AIPG3 then sets `stepsLeft = boxSide[sidesLeft]`, read at `this + sidesLeft*2 + 0xf2`);
  - CannotBuildPost;
  - StartNewBox (AIPG2 @ 0x10060b40 calls `Board::FindFarthestEmptyPostPlace(piece, &x, &z, 3)`, which uses raw `Random()`; AIPG3 @ 0x10060f50 adds `SetBoxSize(4)` and toggles `turnParity`).

  None of them can run, so AIPG3 consumes no random numbers.
- **What AIPG3 does.** It earns energy and stays inside its limits.

### 3.3 AIPGController4 / 5 frame: `AIPGController4::PrivateChange` @ 0x100613c0

```c
if (killed(+0x1e6) != 0) return 0;
if (piece != 0 && piece->IsInGame()) {
    moveTimer += dt;
    if ((UInt32)moveTimer > (UInt32)(long)moveTime) {    // cmplw, unsigned
        this->ResetMoveRate();          // AIPG4 0x100641b0: moveTimer -= moveTime
                                        // AIPG5 0x10095a90: moveTimer = 0
        ComputeVariables(piece);        // 0x100620a0, no RNG
        this->ComputeNeeds();           // slot 0x70
        this->CheckNeeds();             // slot 0x74 → acts (may consume RNG)
        targetPos(+0x130) = piece->GetPosition();
    }
    this->CheckEnergy(piece);           // UIPGController::CheckEnergy
    UIPGController::LimitMotion(piece);
}
return 0;
```

The "decision" path above is called a move tick.

- **AIPG4 period.** With `ResetMoveRate` subtracting `moveTime` and 1-tick frames, decisions come every `moveTime` ticks, and the excess carries over.
- **AIPG5 period.** Resetting to 0 gives a period of `moveTime + 1` ticks with 1-tick frames. In general a decision happens on the first frame where the accumulated timer exceeds `moveTime`.
- **BuildPosts speed-up.** When BuildPosts walks a rectangle it adds `moveTime >> 1` (arithmetic shift) to `moveTimer` *after* the reset, so the next decision comes about half a period sooner.
- **moveTime** = `SetMoveTime(min, max)` @ 0x100648a0: `moveTime = min; if (min < max) moveTime += GetRandom(max - min + 1);`. Both values are shorts from `PowerGridGame+0x324/+0x326` (Lvls fields 3/4, or 20/40 for custom games).

`KillPlayer` @ 0x10064930 sets `killed = 1`. From then on the controller does nothing, not even energy income.

#### ComputeVariables(piece) @ 0x100620a0

The steps run in this order:

```c
owner(+0xfc)      = GetOwner(piece);
energy(+0x16c)    = piece->GetCurrentEnergy();        // UInt32 → long
ComputeEnergyRatios();
percentOwned(+0x170) = piece->GetPercentOwned();      // = controller+0xa6 from the last CheckEnergy,
                                                      // from the previous pass's tile count (0 on a level's first pass)
ComputeTilePercentRatios();
inactivePosts(+0x17c) = (long)GetInactivePostCount(piece);   // PlayerPieceSprite+0x180
activePosts(+0x178)   = (long)GetActivePostCount(piece);     // PlayerPieceSprite+0x182
ComputePostRatios();
GetRobotCounts(piece);
```

**"Listed players".** All ratio loops are `for (short p = 1; p < GetNumPlayers(); p++) { pl = GetPlayer(p); if (pl->IsInGame()) ... }`. `GetPlayer` is 1-based (collection index `p-1`), so **the last player (number N) is never visited**, and the AI itself is visited unless it is player N. AIPG5's loops run `p = 0..N-1`; `GetPlayer(0)` returns 0 and is skipped, so the result is the same set.

`ComputeRatio(a, b)` @ 0x10062a90 (long, long → float):

```c
if (a == 0) a = 1;  if (b == 0) b = 1;     // signed compares
if (a == b) return 0.0f;
if (a > b)  return  (float)a / (float)b;   // fdivs
else        return -((float)b / (float)a);
```

Each ratio is stored in a `Collection_gdc` as `fctiwz` (truncated toward zero) long. Each collection is created on first use with capacity `numPlayers-1` (and grows if needed), and is `Clear()`ed at the start of each compute.

- **ComputeEnergyRatios.** `energyRatios(+0x1d8)`: `ratio(energy, pl.energy)` per listed player.
- **ComputeTilePercentRatios.** `claimedPercent(+0x174) = percentOwned`; per listed player: `claimedPercent += pl.GetPercentOwned()` and `tilePercentRatios(+0x1dc).Add(trunc(ratio(percentOwned, pl%)))`. Afterwards claimedPercent is clamped to `[0,100]`.
- **ComputePostRatios** @ 0x10063c50. `allInactivePosts(+0x180) = Σ pl.GetInactivePostCount()` over listed players. The two ratio collections (+0x184, +0x188) are filled with `ratio(percentOwned, pl.activePosts / pl.inactivePosts)`; note it passes percentOwned, not a post count. Neither collection is ever read.
- **GetRobotCounts(piece)** @ 0x10062670 (from the disassembly):

  ```c
  CreateRobotRatioCollections();         // CreateCollection(+0x1cc/+0x1d0/+0x1d4, numPlayers-1)
  short sum = 0;
  for (short t = 0x28; t <= 0x2c; t++) { c = GetRobotCount(piece,t); builderCnt[t-0x28] = c; sum += c*(t-0x27); }
  builderRatios.Clear(); for listed pl: builderRatios.Add(trunc(ratio(sum, GetClassCount(pl,0))));
  sum = 0;
  for (short t = 0x2d; t <= 0x31; t++) { c = GetRobotCount(piece,t); strikerCnt[t-0x2d] = c; sum += c*(t-0x2c); }
  strikerRatios.Clear(); for listed pl: strikerRatios.Add(trunc(ratio(sum, GetClassCount(pl,1))));
  sum = 0;
  for (short t = 0x32; t <= 0x36; t++) {
      c = GetRobotCount(piece, 0x32);    // BUG in original: register still holds 0x32 from the striker loop's exit value
      hackerCnt[t-0x32] = c; sum += c*(t-0x31);   // → every slot = count(0x32), sum = 15*count(0x32)
  }
  hackerRatios.Clear(); for listed pl: hackerRatios.Add(trunc(ratio(sum, GetClassCount(pl,2))));
  ```

  - `GetRobotCount(t)` = `PlayerPieceSprite + 0x110 + 2*t`.
  - `GetClassCount(c)` = Σ_{L=1..5} L·count(0x28 + 5c + L − 1).
  - On the hacker-loop bug: the disassembly at 0x10062890 passes `r30`, which the striker loop left at 0x32. The decompiler shows the same thing (`lVar11`).

`AddTo(long item, float *sum)` @ 0x10062600: `*sum = fadds(*sum, (float)item)`. `Collection::Do(AddTo, &sum)` sums a ratio collection in insertion order. Below, `Σcoll` means "start from 0.0f and Do(AddTo)".

### 3.4 AIPGController4 decision logic

#### ComputeNeeds @ 0x10061510 (AIPG4)

```c
LimitNeeds();                       // clamp each of the 5 needs to [0, 999] (short compares)
t = DetermineTerritoryNeed(); b = DetermineBuilderNeed(); s = DetermineStrikerNeed();
h = DetermineHackerNeed();    e = DetermineEnergyNeed();
prevNeed[0..4] = need[0..4];        // +0x14e.. (debug only)
need = {t, b, s, h, e};
LimitNeeds();
need[i] += needBonus[i] (i = 0..4, short add, no clamp afterwards);  needBonus[i] = 0;
```

The Determine* functions, transcribed from the disassembly. Every `short` assignment is a 16-bit wrap (`extsh`); `trunc` = `fctiwz` (toward zero); sums are float32.

```c
short DetermineTerritoryNeed() {          // 0x100618c0
  short n = needTerritory;
  n = (short)(n - trunc(Σ energyRatios));
  float tp = Σ tilePercentRatios;
  if (tp < 0.0f) n = (short)(n - trunc(tp)*5);
  n = (short)(n + (75 - claimedPercent));
  n = (short)(n - inactivePosts*inactivePosts);        // 32-bit mullw, then truncated
  return n;
}
short DetermineBuilderNeed() {            // 0x10061a00
  short n = needBuilder;
  float er = Σ energyRatios;
  if ((float)n < 0.0f) n = (short)(n + trunc(er));
  n = (short)(n + inactivePosts*5);
  short w = (short)(builderCnt[0]*10);  w = (short)(w + builderCnt[1]*20);
  w = (short)(w + builderCnt[2]*30);    w = (short)(w + builderCnt[3]*40);  w = (short)(w + builderCnt[4]*50);
  return (w != 0) ? (short)(n - w) : (short)(n + 200);
}
short DetermineStrikerNeed() {            // 0x10061cf0
  short n = needStriker;
  float er = Σ energyRatios;
  if ((float)n < 0.0f) n = (short)(n + trunc(er));
  n = (short)(n + (energy >> 6));                      // srawi: arithmetic
  float r = 0.0f; Do(hackerRatios); Do(strikerRatios); Do(builderRatios);   // ONE running sum
  long q = trunc(r) / 3;                               // signed, toward zero
  n = (short)(n - q);
  n = (short)(n + allInactivePosts);
  n = (short)(n - strikerCnt[0]); n = (short)(n - strikerCnt[1]*2); n = (short)(n - strikerCnt[2]*3);
  n = (short)(n - strikerCnt[3]*4); n = (short)(n - strikerCnt[4]*5);
  return n;
}
short DetermineHackerNeed() {             // 0x10061b60
  short n = (short)(needHacker + rectChanges*50);
  n = (short)(n + trunc(Σ energyRatios));
  n = (short)(n + (energy >> 6));
  n = (short)(n - trunc(Σ tilePercentRatios)*10);
  n = (short)(n + claimedPercent - 25);
  n = (short)(n - hackerCnt[0]); n = (short)(n - hackerCnt[1]*2); n = (short)(n - hackerCnt[2]*3);
  n = (short)(n - hackerCnt[3]*4); n = (short)(n - hackerCnt[4]*5);   // = n - 15*count(0x32), see bug above
  return n;
}
short DetermineEnergyNeed() {             // 0x10061ee0
  short n = needEnergy;
  float p = fmuls(Σ energyRatios, 100.0f);
  return (short)(n - trunc(p));
}
```

The decompiler's version of these functions misplaces the float sums (it reads the constant 0.0 instead of the summed value). Use the code above.

#### CheckNeeds @ 0x10061670 (AIPG4): pick a state

```c
long  e = energy;                       // +0x16c
short best = 0; short st = 0xbbe;       // "nothing"
long d;
if (e >= 1 && (d = needTerritory - 500) > 0)              { best = (short)d; st = 0xbb9; }
if (e >= hackerCost(+0x200) && (d = needHacker - 500) > best) { best = (short)d; st = 0xbbc; }
if (e >= strikerCost(+0x1fe)) {
    short save = best;
    if ((needHacker - 500) > best) best = (short)(needHacker - 500);   // temporary bar only
    if ((d = needStriker - 500) > best) { best = (short)d; st = 0xbbb; }
    else best = save;
}
if (e >= builderCost(+0x1fc) && (d = needBuilder - 500) > best) { best = (short)d; st = 0xbba; }
if ((needEnergy - 500) > best) st = 0xbbd;
CheckState(st);
```

All compares are signed 32-bit, between the `long` energy or the int difference and the sign-extended short `best`. The thresholds are the fields `+0x144..+0x14c`, which are always 500.

#### State script "AI Player 2 Control"

`Controller::CheckState(id)` @ 0x1005e8c0 works as follows:

1. Look `id` up in the current Stbl.
2. If found, a non-zero record stbl switches the current Stbl.
3. Then call `DoMethod(record.method, arg)`.
4. If not found, call the table's default method instead.

All six Stbls contain all six states, so the default is never used. The initial Stbl is 1000 (its resource's first byte is 1).

| state | → Stbl | method | AIPG4::DoMethod @ 0x10061fa0 |
|---|---|---|---|
| 0xbb9 | 1001 | 0x962 | `BuildPosts(piece)` |
| 0xbba | 1002 | 0x963 | `BuildBuilders()` |
| 0xbbb | 1003 | 0x964 | `BuildStrikers(0)` |
| 0xbbc | 1004 | 0x965 | `BuildHackers()` |
| 0xbbd | 1005 | 0x966 | `SaveEnergy()` (empty) |
| 0xbbe from Stbl 1000 | 1000 | 0x8fd | `DoRandomMove(piece)` (slot 0x78) |
| 0xbbe from Stbl 1001..1005 | 1000 | 0x961 | `DoNothing()` |

So the first idle decision after any other decision runs DoNothing, and later consecutive idle decisions run DoRandomMove. Other method ids go to `Controller::DoMethod`.

AIPG5 uses the same resources, but its CheckNeeds never calls CheckState, and its DoMethod forwards to `Controller::DoMethod`. The script has no effect on AIPG5.

#### PossibleTarget(t) @ 0x10063eb0 (AIPG4)

This runs on sensor contacts and from PostAffected (×3). It does nothing if `t == 0` or `piece == 0`. The case bodies at 0x10063f34..0x10064154 are a fall-through switch; read from the disassembly with jump tables 0x100b2ac0 (own robots) and 0x100b2afc (enemy things). `L` is the robot level 1..5.

| t's owner | type | effect |
|---|---|---|
| own | builder 0x28..0x2c | `needBuilder -= 30*L` |
| own | striker 0x2d..0x31 | `needStriker -= 100*L` |
| own | hacker 0x32..0x36 | `needHacker -= 30*L` |
| other | post 0x27 | `needBonus[hacker](+0x168) += 10` (no caller found that passes a post) |
| other | builder | `needBonus[striker](+0x166) += 10*L` |
| other | striker | `needBonus[striker] += 25*L`; `targetPos = t->GetPosition()` |
| other | hacker | `needBonus[striker] += 50*L`; `needBonus[builder](+0x164) += 20*L`; `targetPos = t->GetPosition()`; `waitEnergyTimer = 1`; `underHackerAttack = 1` |
| any | other types | nothing |

Each add is a separate 16-bit `lha/addi/sth`. Own-robot subtractions go straight into the needs, so they repeat on every frame of contact and accumulate.

#### DoMethod actions (AIPG4; also called from AIPG5's CheckNeeds)

```c
void BuildBuilders() {                                   // 0x10062df0
  if (builderLo == 0) BuildRobot(piece, builderHi + 0x27);
  else if (energy < GetRobotCost(builderHi + 0x27)) {
      waitLowCost = GetRobotCost(builderLo + 0x27);
      if (CheckWaitEnergyTimer()) BuildRobot(piece, builderLo + 0x27);
  } else BuildRobot(piece, builderHi + 0x27);
}
Thing* BuildStrikers(UChar escort) {                     // 0x10062f40
  Thing* r = 0; short t;
  if (strikerLo == 0) { t = strikerHi + 0x2c; r = BuildRobot(piece, t); }
  else if (energy < GetRobotCost(strikerHi + 0x2c)) {
      waitLowCost = GetRobotCost(strikerLo + 0x27);      // sic: 0x27 (builder table), not 0x2c
      if (CheckWaitEnergyTimer()) { t = strikerLo + 0x2c; r = BuildRobot(piece, t); }
  } else { t = strikerHi + 0x2c; r = BuildRobot(piece, t); }
  if (r) underHackerAttack = 0;
  if (escort && r && GetNumberOfCommands(t) > 1) {
      r->SetCommandNumber(2); r->CheckState(GetCommand(t, 2));     // Thing slot 0x44
  }
}
void BuildHackers() {                                    // 0x10063120
  Thing* r = 0;
  if (hackerLo == 0) r = BuildRobot(piece, hackerHi + 0x31);
  else if (energy < GetRobotCost(hackerHi + 0x31)) {
      waitLowCost = GetRobotCost(hackerLo + 0x27);       // sic: 0x27
      if (CheckWaitEnergyTimer()) r = BuildRobot(piece, hackerLo + 0x31);
  } else r = BuildRobot(piece, hackerHi + 0x31);
  if (r) BuildStrikers(1);                               // escort striker gets command #2
}
bool CheckWaitEnergyTimer() {                            // 0x10064da0; ONE timer shared by all three
  if (waitEnergyTimer == 0) { waitEnergyTimer = 300; return false; }
  waitEnergyTimer -= dt;                                 // this frame's dt only (not time since last call)
  if (waitEnergyTimer <= 0) { waitEnergyTimer = 0; return true; }     // signed
  if (energy > waitLowCost) BuildPosts(piece);           // signed long vs short
  return false;
}
```

**`energy` here is the controller's copy at `+0x16c`, not the piece's live energy** (`lwz r0, 0x16c(r29)` at `0x10062fb4` in BuildStrikers). `ComputeVariables` refreshes the copy once per decision, so purchases within the same decision don't lower it.
- **An escort striker can fail silently.** After a level-5 hacker, BuildStrikers still sees the pre-purchase energy, chooses `strikerHi`, and calls BuildRobot. There `TakeEnergy` reads the live energy. If that is short, no robot is made and no `GetRandom(360)` or command draw happens. The wait timer is not touched either, because the `strikerHi` branch never calls it.
- **So a hacker plus an Enslaver escort needs at least 304 + 203 = 507 live energy at that moment.** AIPG4 keeps spending 1 per post between decisions (BuildRobot's approach steps, PlantPostAndMove, CheckWaitEnergyTimer), so energy poked earlier can fall below 507 by the time it buys.
- **The harness confirmed this** in a 512-energy probe recording, not committed, with `TakeEnergy` (`code+0x8c500`) hooked. Player 2 bought a level-5 builder (TakeEnergy(101) with 514 live energy), then a 0x36 (TakeEnergy(304) with 413 live). The escort's TakeEnergy(203) then saw 109 live energy and returned 0, so no `MakeRobot` followed. All three calls came from BuildRobot (lr `code+0x643a0`).

Energy compares are signed (`long` energy vs `short` cost). The countdown only advances on decision frames that call it, by that frame's `dt`. With 1-tick frames, 300 "ticks" therefore means 300 such decisions.

```c
Thing* BuildRobot(Thing* piece, short type) {             // AIPG4 0x10064200 (slot 0x5c)
  if (!piece) return 0;
  owner = GetOwner(piece); pos = piece->GetPosition();
  float d = (float)GetDistanceTo(&targetPos, &pos);
  if (d > buildRadius) {                                  // fcmpo ... ble: strictly greater
      piece->RotateToY(AngleToTarget(&pos, &targetPos));
      piece->MoveByZ(-approachStep, 0);                   // step 2 tiles toward the target
      c = GetEnergyCost(0x27);                            // 1
      if (piece->TakeEnergy(c, 0)) {
          World2Tile(piece->GetPosition(), &x, &z);
          if (!Board::PlantPost(x, z, owner, 10)) piece->RestoreEnergy(c);
      }
      return 0;
  }
  loc = targetPos;
  if (!Board::FindNearestActiveTile(&loc, owner, 1, 1) &&
      !Board::FindNearestActiveTile(&loc, owner, 5, 1))
      TileCenter2World((short)homeTileX(+0xaa), (short)homeTileZ(+0xae), &loc);
  c = GetEnergyCost(type);
  Thing* r = 0;
  if (piece->TakeEnergy(c, 0) && !(r = MakeRobot(type, owner, &loc, 0, 0))) piece->RestoreEnergy(c);
  if (r) {
      r->RotateTo(0.0f, AngleToTarget(&loc, &targetPos), 0.0f);
      short n = GetNumberOfCommands(type);                // PowerGridGame+0x8ee+2*type
      if (n > 2) {
          short k = GetRandom(n - 1) + 2;                 // RNG
          r->SetCommandNumber(k); r->CheckState(GetCommand(type, k));   // +0x3f2 + 0x14*type + 2*k
      }
  }
  return r;
}
```

Command tables (`SetRobotCommands` @ 0x1003b760):

| type | n | commands by index 1..n+1 |
|---|---|---|
| 0x28 | 1 | 0x853, 0x85d |
| 0x29 | 2 | 0x853, 0x85d, 0x85e |
| 0x2a, 0x2b, 0x2c | 3 | 0x853, 0x85d, 0x85e, 0x85f |
| 0x2d | 1 | 0x853, 0x867 |
| 0x2e | 2 | 0x853, 0x867, 0x868 |
| 0x2f | 3 | 0x853, 0x867, 0x868, 0x86c |
| 0x30, 0x31 | 4 | 0x853, 0x867, 0x868, 0x86c, 0x869 |
| 0x32 | 1 | 0x853, 0x871 |
| 0x33 | 2 | 0x853, 0x871, 0x872 |
| 0x34, 0x35, 0x36 | 3 | 0x853, 0x871, 0x872, 0x873 |

So `GetRandom(2)` is drawn for builder L3-5, striker L3, and hacker L3-5, and `GetRandom(3)` for striker L4-5. Lower levels draw nothing. What each command state does is described in [robots.md](robots.md).

#### BuildPosts and the rectangle search

```c
void BuildPosts(Thing* piece) {                           // 0x10062c40
  GetNumPlayers();                                        // result unused
  if (!haveRect) {
      short size = (short)((125 - claimedPercent) / 40);  // signed, trunc toward 0
      if (size <= 0) size = 1;
      BuildInitialRect(size);
      haveRect = ChooseRectangle();
      if (haveRect) {
          curX = startX; curZ = startZ;
          if (curX == rect.left)        rectWalkDir = (curZ == rect.top)    ? 0 : 3;
          else if (curX == rect.right)  rectWalkDir = (curZ == rect.bottom) ? 2 : 1;
          else                          rectWalkDir = (curZ == rect.top)    ? 0 : 2;
          rectSearchStarted = 0; rectLoopDone = 0;
      }
  } else {
      PlantPostAndMove(piece);
      moveTimer += moveTime >> 1;
  }
}
void BuildInitialRect(short size) {                       // 0x10063b20
  base.left = tileX; base.right = tileX + 1; base.top = tileZ; base.bottom = tileZ + 1;   // (short) of the longs
  do {
    base.left--; base.top--; base.right++; base.bottom++;
    if (base.left < 0) base.left = 0;   if (base.top < 0) base.top = 0;
    if (base.right > mapSize) base.right = mapSize;   if (base.bottom > mapSize) base.bottom = mapSize;
  } while (!(base.right - base.left >= size && base.bottom - base.top >= size));
  maxBadPerimeter = size + 1;
}
```

`tileX/tileZ` are the start tile from `SetTileLocation` and never change for AIPG4/5. As written, the do/while never ends if the clamped board is smaller than `size` (OPEN whether that can happen: size ≤ 3 and boards are ≥ 8).

```c
bool ChooseRectangle() {                                  // 0x100632d0
  bool ok = false;
  if (!rectSearchStarted) {
      rect = base;
      searchDir = fadds(searchDir, searchStep);
      if (searchDir >= 360.0f) {
          searchDir = fsubs(searchDir, 360.0f);
          searchDir = fadds(searchDir, (float)(short)(GetRandom(10) + 6));        // RNG
      }
      searchDist = 0.0f;
      stepAccum = fadds(stepAccum, searchStep);
      if (stepAccum >= 360.0f) { stepAccum = 0.0f; needTerritory -= 150; needHacker += 150; }
      rectSearchStarted = 1;
  }
  for (short i = 0; i < 3; i++) {
      ok = ValidateRectangle();
      if (ok) { rectChanges = 0; break; }
      ChangeRectangle();
  }
  return ok;
}
void ChangeRectangle() {                                  // 0x10063640
  searchDist = fadds(searchDist, 1.0f);
  float s = FastSinDegrees(searchDir), c = FastCosDegrees(searchDir);
  short dx = (short)trunc(fmuls(searchDist, s));
  short dz = (short)trunc(fmuls(searchDist, c));
  rect.left = base.left + dx;  rect.right = base.right + dx;
  rect.top  = base.top + dz;   rect.bottom = base.bottom + dz;
  if (rect.left >= 0 && rect.top >= 0 && rect.bottom <= mapSize && rect.right <= mapSize) return;
  rect = base;
  searchDir = (float)AddAngle(searchDir, searchStep);     // wraps into [0,360)
  if (searchDir >= 360.0f) {                              // never true after AddAngle (inferred)
      searchDir -= 360.0f; searchDir += (float)(short)(GetRandom(10) + 6);
  }
  searchDist = 0.0f;
  needTerritory -= 50;
  rectChanges += 1;
}
bool ValidateRectangle() {                                // 0x10063480
  bool ok = true, found = false; short n = 0;
  for (short x = rect.left; x <= rect.right && ok; x++)
    for (short z = rect.top; z <= rect.bottom; z++) {
      if (!(x == rect.left || x == rect.right || z == rect.top || z == rect.bottom)) continue;
      short o = Board::GetPostOwner(x, z);                // 0x10082d80
      if (o == owner) { if (++n >= maxBadPerimeter) { ok = false; break; } }
      else if (o != 0) { ok = false; break; }
      else if (Board::OwnedTileAdjacent(x, z, (UChar)owner) && ++n >= maxBadPerimeter) { ok = false; break; }
      if (!found && Board::OwnedPostAdjacent(x, z, (UChar)owner)) { startX = x; startZ = z; found = true; }
    }
  return found ? ok : false;
}
void PlantPostAndMove(Thing* piece) {                     // 0x10063830
  if ((UInt32)piece->GetCurrentEnergy() < (UInt32)(long)minEnergyForPosts) return;   // cmplw
  TileCorner2World(curX, curZ, &p); piece->MoveTo(p); LimitMotion(piece);
  short o = Board::GetPostOwner(curX, curZ);
  if (o == 0) {
      if (!Board::OwnedTileAdjacent(curX, curZ, (UChar)owner)) {
          c = GetEnergyCost(0x27);
          if (piece->TakeEnergy(c, 0) && !Board::PlantPost(curX, curZ, owner, 10)) piece->RestoreEnergy(c);
      }
  } else if (o != owner) haveRect = 0;
  if (rectLoopDone) haveRect = 0;
  switch (rectWalkDir) {                                  // walk the perimeter clockwise in tile space
    case 0: if (++curX > rect.right)  { rectWalkDir = 1; curX = rect.right; curZ = rect.top;    } break;
    case 1: if (++curZ > rect.bottom) { rectWalkDir = 2; curX = rect.right; curZ = rect.bottom; } break;
    case 2: if (--curX < rect.left)   { rectWalkDir = 3; curX = rect.left;  curZ = rect.bottom; } break;
    case 3: if (--curZ < rect.top)    { rectWalkDir = 0; curX = rect.left;  curZ = rect.top;    } break;
  }
  if (curX == startX && curZ == startZ) rectLoopDone = 1;
}
```

- **Corners.** Each corner is visited twice: the turn resets the walker onto the corner it just planted.
- **Abandoning a rectangle.** After the walker returns to the start, the *next* call plants once more and then clears `haveRect`. The decision after that runs BuildInitialRect/ChooseRectangle again. Because `rectSearchStarted` is only cleared when a rectangle is accepted, a failed search continues on the next BuildPosts call from the current shifted `rect`.
- **Coordinates.** `x` is the first argument of `TileCorner2World`, `GetPostOwner`, and `PlantPost`. Post coordinates and tile coordinates are the same numbers here (post (x,z) = lattice cell (2x,2z)).

#### DoNothing, CheckPostSpots, Patrol

```c
void DoNothing() {                                        // 0x10062b80
  short builders = GetClassCount(piece, 0);
  if (!underHackerAttack && builders > 0) {
      CheckPostSpots();
      if (patrolActive) Patrol(); else BuildPosts(piece);
  }
}
void CheckPostSpots() {                                   // 0x10064e60
  CreateCollection(&postSpots, 10);
  if (postSpots && !patrolActive && postSpots.GetCount() > 0) {
      item = postSpots.Get(0); patrolZ = item >> 16; patrolX = (short)item;
      patrolActive = 1; postSpots.Remove(0);
  }
}
void PostSpotAvailable(short x, short z) {                // 0x10064f50 (from RobotBreakerController::DoHitPost)
  CreateCollection(&postSpots, 10); if (postSpots) postSpots.Add((z << 16) | (UInt16)x);   // grows past 10
}
void Patrol() {                                           // 0x10064610
  if (!patrolActive) {                                    // unreachable: DoNothing only calls Patrol when active
      patrolActive = 1; short m = GetMapSize() + 1;
      patrolX = GetRandom(m); patrolZ = GetRandom(m);
      return;
  }
  World2Tile(piece->GetPosition(), &x, &z);
  short dx = x - patrolX, dz = z - patrolZ;
  if (dx == 0 && dz == 0) { patrolActive = 0; }           // dx = dz = 0, falls through below
  else if (abs(dx) > abs(dz)) { dx = dx / dx; dz = 0; }   // sic: always +1 (moves away if x > patrolX)
  else                        { dz = dz / dz; dx = 0; }
  x += dx; z += dz;
  TileCorner2World(x, z, &p); piece->MoveTo(p); LimitMotion(piece);
  if (Board::IsPostOnMap(x, z)) {
      c = GetEnergyCost(0x27);
      if (piece->TakeEnergy(c, 0) && !Board::PlantPost(x, z, owner, 10)) piece->RestoreEnergy(c);
  }
}
```

`dx/dx` is `divw r0,r6,r6`, so the patrol step is always +1. If the spot has a lower x (or z) than the AI, it walks away until `LimitMotion` stops it. Patrol then repeats every DoNothing (OPEN: confirm in play; this is how the code reads).

#### DoRandomMove (AIPG4) @ 0x10064970

```c
short rx = GetRandom(3) - 1;        // RNG #1  (−1, 0, +1)
short rz = GetRandom(3) - 1;        // RNG #2
p = piece->GetPosition();
p.x = fmadds((float)rx, WorldPerTile, p.x);
p.z = fmadds((float)rz, WorldPerTile, p.z);
World2Tile(&p, &tx, &tz);           // trunc(x / WPT), trunc(z / WPT)
if (Board::GetTileOwner(tx, tz) == GetOwner(piece)) piece->MoveTo(p.x, p.y, p.z);
```

#### SetRobotLevels(short a[6]) @ 0x10064ae0

```c
short s = GetRandom(6), n = 0; bool done = false;
while (!done) {
  if (a[s] == 0) done = true; else if (++s > 5) s = 0;
  if (++n > 5) done = true;
}
builderLo = a[s]; s=(s+1)%6; strikerLo = a[s]; s=(s+1)%6; hackerLo = a[s]; s=(s+1)%6;
builderHi = a[s]; s=(s+1)%6; strikerHi = a[s]; s=(s+1)%6; hackerHi = a[s];
if (builderLo > builderHi) swap(builderLo, builderHi);
if (builderLo != 0) builderLo = 1; else builderHi = 1;            // builders: (1,hi) or (0,1)
builderCost = GetRobotCost(0x28);
if (strikerLo > strikerHi) swap;  strikerCost = GetRobotCost((strikerLo ? strikerLo : strikerHi) + 0x2c);
if (hackerLo  > hackerHi)  swap;  hackerCost  = GetRobotCost((hackerLo  ? hackerLo  : hackerHi ) + 0x31);
```

The probe loop increments `s` and checks `n` after the step, exactly as written. With any zero in the level array, builderLo becomes 0 and the AI only ever builds level-1 builders. The `*Cost` fields are only CheckNeeds affordability gates; the actual price is `GetEnergyCost(type)`.

#### What gates higher-level robots (AIPG4)

Only the level record and energy decide which robots an AIPG4 player buys. Tokens never enter the AI code, and elapsed time matters only through income.
- **Builders.** With no zero in the level's robot array, `builderLo` is forced to 1 and `builderHi` is the larger value of its pair. `BuildBuilders` buys `builderHi` only when energy covers its full price, for example 101 for level 5. Otherwise it waits on the shared 300-tick timer, planting posts meanwhile, and then buys a level-1 builder (20).
- **Strikers.** Bought only when CheckNeeds picks one, which takes energy ≥ the cost of `strikerLo` and `needStriker − 500` above the other needs. `BuildStrikers` makes `strikerHi` (the Enslaver, 0x31, needs `strikerHi` = 5) only when energy ≥ that robot's full cost (203 for the Enslaver). Otherwise it waits out the timer and buys `strikerLo`.
- **Hackers.** The same rule, with the hacker prices.

The striker need gains `energy >> 6` on every decision, so it hardly moves while energy is under 64. The hacker need grows with `claimedPercent − 25` and with rectangle changes.

Income is `sqrt((floor(2·pct/3) + 1)·dt)` units per frame, with 35 units per energy point, where `pct` is the percent of the whole board owned. A tile is about 1.6% of an 8-tile board but only 0.1% of a 32-tile one, so on 32-tile boards the AIs stay poor for a long time. That is why level 18 (32 tiles, levels 3 4 2 5 2 5) produced only level-1 builders in 11,000 ticks.

Level 21 (record 20: an 8-tile board, nine computer players, robot levels 1 5 1 5 1 5, move time 15) is the best unmodified candidate. Every pair is (1, 5), so every AI has striker and hacker levels 1 and 5. Each striker purchase is either an Enslaver (energy ≥ 203 at that moment) or a level-1 striker, and hackers are level 5 (304) or level 1 (60). Whether an AI ever holds 203 at a striker decision depends on play, so an Enslaver isn't guaranteed. Level 14 (8 tiles, levels 1 3 1 4 1 5) works the same way for the AIs that draw the (1, 5) striker pair.

### 3.5 AIPGController5 decision logic

The frame loop, ComputeVariables, BuildRobot, BuildPosts, and the rectangle code are AIPG4's.

```c
void ComputeNeeds() {                                     // 0x100950f0
  CheckAggression();
  short b = GetClassCount(piece, 0);
  if (inactivePosts > b) needBuilder += (short)((smarts * (inactivePosts - b)) / builderAggr);   // divw
  short s = GetClassCount(piece, 1);
  short eb = 0, es = 0, eh = 0, k = 0;
  for (short p = 0; p < GetNumPlayers(); p++) {           // effectively players 1..N-1
      pl = GetPlayer(p);
      if (pl && pl->IsInGame() && pl != piece) {
          eb += GetClassCount(pl,0); es += GetClassCount(pl,1); eh += GetClassCount(pl,2); k++;
      }
  }
  short want = (short)(es + eh*2 + eb/2 + 1);             // eb/2 rounds toward 0
  if (k > 0) want = (short)(want / k);
  if (s < want) needStriker += (short)((smarts * (want - s)) / strikerAggr);
  short h = GetClassCount(piece, 2);
  if (claimedPercent > h) needHacker += (short)((smarts * (claimedPercent - h)) / hackerAggr);
  LimitNeeds();
  need[i] += needBonus[i]; needBonus[i] = 0;              // i = 0..4
}
```

Territory and energy needs are not recomputed by AIPG5; they only change through bonuses.

```c
void CheckAggression() {                                  // 0x10095c50 (checked against the disassembly)
  long e = energy;
  if      (e < 101) { hackerAggr = 125; builderAggr = 15; strikerAggr = 10; }
  else if (e < 201) { hackerAggr = 100; builderAggr = 13; strikerAggr = 8; }
  else if (e < 301) { hackerAggr =  75; builderAggr = 11; strikerAggr = 6; }
  else if (e < 401) { hackerAggr =  50; builderAggr =  9; strikerAggr = 4; }
  else              { hackerAggr =  25; builderAggr =  7; strikerAggr = 3; }
  long sum = 0; short k = 0;
  for (p = 0; p < N; p++) { pl = GetPlayer(p); if (pl && pl->IsInGame() && pl != piece) { k++; sum += pl->GetCurrentEnergy(); } }
  if (k > 0 && e > 99 && sum/k > 0) {
      long r = e / (sum/k);
      if (r > 1) {
          if (r < 3)      { hackerAggr = hackerAggr*8/10; strikerAggr = strikerAggr*8/10; }
          else if (r < 4) { hackerAggr = hackerAggr*6/10; strikerAggr = strikerAggr*6/10; }
          else            { hackerAggr = hackerAggr*4/10; strikerAggr = strikerAggr*4/10; }
      }
  }
}
```

The disassembly matches this form on every step. Energy (`+0x16c`) is a long and every compare is signed. N comes from `GetNumberOfPlayers` (0x10035240); a player counts when `GetPlayer(p)` (0x100351b0) is non-null, `IsInGame` (0x1008c770) is true, and it is not this AI's own piece (`this+0xc`). Both divides are signed `divw`, so `sum/k` and `e/avg` truncate toward zero. Each `x*n/10` sign-extends the short, multiplies, then divides by 10 with truncation toward zero (`mulhw` by 0x66666667, `srawi` 2, add the sign bit), and stores the result back as a short. builderAggr is never scaled.

```c
void CheckNeeds() {                                       // 0x10095380
  RwV3d p;
  if (threatPos.x == 0.0f && threatPos.z == 0.0f) p = piece->GetPosition(); else p = threatPos;
  World2Tile(&p, &tx, &tz);                               // shorts
  if (needBuilder >= 500) {
      needBuilder = 0;
      t = (builderLo == 0 || energy >= GetRobotCost(builderHi+0x27)) ? builderHi+0x27 : builderLo+0x27;
      AddAIEvent((char)t, 0, (char)tx, (char)tz);
  }
  if (needHacker >= 500) needStriker += 250;
  if (needStriker >= 500) {
      needStriker = 0;
      t = (strikerLo == 0 || energy >= GetRobotCost(strikerHi+0x2c)) ? strikerHi+0x2c : strikerLo+0x2c;
      AddAIEvent((char)t, 0, (char)tx, (char)tz);
  }
  if (needHacker >= 500) {
      if (energy <= 100)      needHacker = 0;
      else if (energy <= 200) needHacker = needHacker*5/10;
      else if (energy <= 400) needHacker = needHacker*8/10;
      t = (hackerLo == 0 || energy >= GetRobotCost(hackerHi+0x31)) ? hackerHi+0x31 : hackerLo+0x31;
      AddAIEvent((char)t, 0, (char)tx, (char)tz);
  }
  if (!HandleNextAIEvent()) {
      long e0 = energy;                       // cached field; BuildPosts never changes it → always equal
      BuildPosts(piece);
      if (e0 == energy && energy > minEnergyForPosts && !haveRect) {
          if (Board::GetPostOwner(tx, tz) == 0 && !Board::OwnedTileAdjacent(tx, tz, (UChar)owner)) {
              c = GetEnergyCost(0x27);
              if (piece->TakeEnergy(c, 0) && !Board::PlantPost(tx, tz, owner, 10)) piece->RestoreEnergy(c);
          }
          this->DoRandomMove(piece);          // AIPG5 version
      }
  }
}
```

- **threatPos is sticky.** It is never cleared after a threat sets it, so from the first threat on, all events and the fallback post go to the last threat tile.
- **minEnergyForPosts** (+0x1ee) is `HandleNextAIEvent`'s "cheapest pending cost". It also gates `PlantPostAndMove`, so AIPG5 stops wall-building while it saves for a robot.

```c
void AddAIEvent(char type, char cost, char x, char z) {   // 0x10094eb0
  CreateCollection(&eventQueue, 10);
  if (!eventQueue) return;
  if (type >= 0x27) cost = (char)GetRobotCost(type);      // TRUNCATED to 8 bits: hacker L5 (304) → 48
  long ev = (UChar)type<<24 | (UChar)cost<<16 | (UChar)x<<8 | (UChar)z;
  GetHomeTileIndex(piece, &hx, &hz);                      // PlayerPieceSprite+0x156/+0x15a
  if (abs(x - hx) + abs(z - hz) <= 2 && eventQueue.GetCount() > 1) eventQueue.Insert(ev, 0);  // jump the queue
  else if (eventQueue.GetCount() <= 5) eventQueue.Add(ev);                                    // else dropped
}
bool HandleNextAIEvent() {                                // 0x10094cd0
  if (!eventQueue) return false;
  if (eventQueue.GetCount() < 1) { minEnergyForPosts = 1; return false; }
  long i = eventQueue.FindIndex(GetFirstAffordableEvent, energy);   // first ev with (UChar)cost <= energy
  if (i == -1) {
      short m = 1000; eventQueue.Do(FindCheapestEvent, &m);          // m = min((UChar)cost)
      minEnergyForPosts = m; return false;
  }
  ev = eventQueue.Get(i); bool ok = false;
  if ((UChar)(ev>>24) >= 0x28) ok = BuildRobotAtLocation(ev>>24, (UChar)(ev>>8), (UChar)ev);
  if (ok) { minEnergyForPosts = 1; eventQueue.Remove(i); }
  else      minEnergyForPosts = (UChar)(ev>>16);
  return ok;
}
bool BuildRobotAtLocation(short type, short x, short z) { // 0x10095030
  if (x != 0 || z != 0) TileCorner2World(x, z, &targetPos);
  return this->BuildRobot(piece, type) != 0;              // AIPG4::BuildRobot
}
```

- **Event semantics.** Events sit at an exact (tile x, z). The AI walks toward an event in 2-tile steps (BuildRobot's far branch), planting a post at each step, until it is within `3*WorldPerTile`. It then buys at the nearest own active tile.
- **Retries.** An event whose purchase fails (for example a truncated cost byte makes it look affordable) stays queued.

`PossibleTarget(t)` @ 0x10095830 (AIPG5) uses jump table 0x100b594c and only acts on other owners' things:

| type | effect |
|---|---|
| post | `needBonus[hacker] += 2` |
| builder | nothing |
| striker L | `needBonus[striker] += 4*L`; `targetPos = t.pos`; `threatPos = targetPos` |
| hacker L | `needBonus[striker] += 8*L`; `needBonus[builder] += 2*L`; same position copy |

`PostAttacked(short type, RwV3d* pos)` @ 0x10095b40 handles hacker types only (L = type − 0x31, for 0x32..0x36): `needBonus[striker] += 75*L`; `needBonus[builder] += 15*L`; `targetPos = threatPos = *pos`. Other types return immediately. Callers pass the hacker's type, 0x36 from FlailBall_Post, or 0x34 from HammerController.

`DoRandomMove` (AIPG5) @ 0x10095f40 is the same as AIPG4 but has **no ownership check**: it always moves `piece` by `(GetRandom(3)-1, GetRandom(3)-1) * WorldPerTile` using `fmadds`. It still calls `World2Tile` and discards the result.

## 4. Random-number calls

All calls go through `GetRandom(n)` @ 0x10013180 on the shared QuickDraw seed. In frame order:

| when | function @ addr | call | controls |
|---|---|---|---|
| level setup, `CreateOtherPlayer` for AI type 2/3 | AIPG4 ctor @ 0x10061030 | `GetRandom(21)` | `moveTime = 20 + r`; overwritten by SetMoveTime, but the draw happens |
| same | AIPG4 ctor @ 0x100610f0 | `GetRandom(360)` | `searchDir = (float)r` |
| same | AIPG4 ctor @ 0x10061124 | `GetRandom(16)` | `searchStep = (float)(r + 15)` |
| same | SetMoveTime @ 0x100648a0 | `GetRandom(max-min+1)` if `min < max` | `moveTime = min + r` |
| same | SetRobotLevels @ 0x10064b0c | `GetRandom(6)` | rotation start of the Lvls robot-level array |
| AIPG4 decision → BuildPosts (state 0xbb9, DoNothing, or CheckWaitEnergyTimer) with no rectangle and `rectSearchStarted == 0`, when `searchDir + searchStep >= 360` | ChooseRectangle @ 0x10063350 | `GetRandom(10)` | `searchDir += r + 6` after wrapping |
| AIPG5 decision → BuildPosts fallback (no event built) | same | same | same |
| any `ChangeRectangle` | @ 0x10063774 | `GetRandom(10)` | effectively unreachable (AddAngle already wraps below 360) |
| any BuildRobot that creates a robot | MakeRobot @ 0x10030040 | `GetRandom(360)` | new robot's heading; drawn before the command draw below |
| a BuildRobot that created a robot with `n = GetNumberOfCommands(type) > 2` | BuildRobot @ 0x1006456c | `GetRandom(n-1)` | initial command index `2 + r` |
| AIPG4 BuildHackers success → BuildStrikers(1) → BuildRobot | same | maybe a second `GetRandom(n-1)` | escort striker's random command (then overridden to #2) |
| AIPG4 idle decision in Stbl 1000 (state 0xbbe → 0x8fd) | DoRandomMove @ 0x10064990, 0x100649a4 | `GetRandom(3)`, then `GetRandom(3)` | x step, then z step (−1..1 tiles) |
| AIPG5 fallback with `energy > minEnergyForPosts && !haveRect` | DoRandomMove @ 0x10095f60, 0x10095f74 | `GetRandom(3)` ×2 | x step, then z step |
| never (Patrol's first-call branch is dead) | Patrol @ 0x1006466c/0x1006467c | `GetRandom(mapSize+1)` ×2 | |

Notes:

- `MakeRobot` draws `GetRandom(360)` for the new robot's heading before `BuildRobot`'s command draw, so a robot purchase costs one or two draws. Robot `CheckState(command)` runs method 0x7e5, which draws nothing. `PlantPost` makes no draws. The robots' own per-frame draws are listed in [robots.md](robots.md).
- Within one decision the order is: ComputeVariables/ComputeNeeds (no RNG), then CheckNeeds' action.
  - AIPG4 makes exactly one of: BuildPosts (≤1 draw), Build* (0..2 BuildRobot draws), DoRandomMove (2 draws), DoNothing → BuildPosts (≤1 draw), or nothing.
  - AIPG5 makes: event build (0..1 draw); else BuildPosts (≤1 draw), then optionally DoRandomMove (2 draws).
- AIPG3 never draws.
- Several AIs draw in Thing-collection order (player 2 first) on frames where more than one decides.

## 5. Things to watch when porting

1. **Unsigned move-timer compare.** `(UInt32)moveTimer > (UInt32)moveTime` in both PrivateChange functions.
2. **The timer is not wall-clock.** `CheckWaitEnergyTimer` subtracts the current frame's `dt` once per call, not the elapsed time since the previous call.
3. **Original bugs to reproduce exactly:**
   - GetRobotCounts' hacker counts (all equal the L1 count);
   - striker/hacker `waitLowCost` reads the builder cost table (`lo + 0x27`);
   - Patrol's `d/d` always yields +1;
   - AddAIEvent truncates the cost to 8 bits (hacker L5 → 48);
   - ComputePostRatios passes percentOwned (harmless);
   - every player loop skips the last player number;
   - claimedPercent counts the AI itself twice;
   - CheckNeeds AIPG5 `e0 == energy` is always true.
4. **Order inside AIPG4 CheckNeeds.** The hacker-vs-striker bar trick: the striker check compares against max(best, hackerDiff) but restores `best` when the striker loses.
5. **Needs persist between decisions.** Several things change them outside ComputeNeeds: PossibleTarget's own-robot subtractions (every contact frame, ×3 from PostAffected), ChooseRectangle (−150/+150), and ChangeRectangle (−50). AIPG4 clamps to [0,999] before and after recomputing, then adds bonuses unclamped.

## 6. Board helpers and unreachable paths

The AI's board queries index the lattice described in [gridz-reference.md](gridz-reference.md), "Board": cell `i = x + stride·y`, owner byte at `+8`, flags byte at `+9`, `N` = board size (`+0x280`), `count` = cells (`+0x2ca`). Post `(px, py)` is `i = 2px + 2py·stride`; tile `(tx, ty)` is `2tx + 1 + stride·(2ty + 1)`. The engine's `board.js` matches each of these as written.

| Helper | Rule |
| --- | --- |
| `GetPostOwner(px, py)` @ 0x10082d80 | owner of the post cell, no bounds check |
| `IsPostOnMap(px, py)` @ 0x10083610 | `0 ≤ px ≤ N` and `0 ≤ py ≤ N` (posts run to N inclusive) |
| `GetTileOwner(tx, ty)` @ 0x10080fc0 | `0xfe` when `IsTileOnMap` fails (`0 ≤ t < N`), else the tile cell's owner |
| `OwnedPostAdjacent(px, py, p)` @ 0x10082810 | true if any of the post cells `i − 2·stride` (py > 0), `i − 2` (px > 0), `i + 2·stride` (py < N), `i + 2` (px < N) is inside `[0, count)` and owned by `p`, whatever its flags |
| `OwnedTileAdjacent(px, py, p)` @ 0x100812e0 | true if any of the four tile cells `i ∓ stride ∓ 1` touching the post is owned by `p`, each guarded by `py > 0` or `py < N` and `px > 0` or `px < N` and by `[0, count)` |
| `FindNearestActiveTile(loc, p, r, mine)` @ 0x10081b30 | `(lx, lz) = World2Tile(loc)`; x from `max(lx − r, 0)` to `min(lx + r, N − 1)` (outer), z likewise (inner). A tile counts when its flags are exactly 1 and its owner equals `p` if `mine`, differs if not. Integer squared distance from `(lx, lz)`, starting bound 500, replaced only when strictly smaller, so the first tile at the minimum wins. Each new best writes its `TileCenter2World` into `loc`; returns whether one was found. |
| `Thing::RotateToY(a)` @ 0x10002cc0 | `rot.y = f32(a)`, nothing else |

`PlantPost` is in gridz-reference.md ("Planting"), and `GetDistanceTo` and `AngleToTarget`, with their rounding, are in [robots.md](robots.md).

**Difficulty 1 cannot occur, and forcing it stops the game.** Only the constructor (2) and the game methods 0xa2e (2) and 0xa2d (3) write `+0xa60`. The **Smarter Enemies** check box on the new-game setup screen sends them: its "SmartCheckBox Control" Stbl 1001 runs method 0x9c5 with argument 0xa2d when ticked, and Stbl 1003 sends 0xa2e when cleared, and saved games store the value those wrote. With 1, `AIPGController3` asks for "AI Player 1 Control": `AddStateResources` @ 0x1005e670 finds no quilt entry, falls back to `OpenResourceFile` @ 0x1005dae0, `FSpOpenResFile` of a file by that name returns −1, and it calls `ErrorTerminate`.

**`FindNearestActiveWall` @ 0x10080ce0 is unreachable offline.** Its callers are `AIPGController2::CheckMove`, which only AIPG3 runs, and `Board::SuckEnergyFromPosts`, which only game method 0x547 reaches. No Stbl entry, instruction, or data word holds 0x547 (`FindScalar`, `FindDataValue`, `control_scripts.txt`).
