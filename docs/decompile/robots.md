# Robot controllers

Builders, strikers, and hackers all run the same steering core, `RobotWorkerController`. It reads a 12-sector "obstacle" map that is rebuilt every frame from sensor contacts and a board scan. This document gives that core and each subclass's overrides precisely enough to port tick for tick. Read it next to [gridz-reference.md](gridz-reference.md), which covers the frame order, `dt`, the RNG, and state scripts, and [ai-players.md](ai-players.md), which covers the computer players that buy and command robots.

Conventions: addresses are Ghidra addresses in `re/bin/Gridz.pef`, and offsets are into the controller unless a Thing is named. `dt` is the global tick delta (`0x100b8a5c`). `wpt` is world units per tile, set by `SetWorldPerTile`; `Board::InitNewBoard` sets it to **6.0** for every board, so `probe = 0.5·wpt = 3.0` (`0x100b7748`). `f32` arithmetic rounds after every operation. "Inferred" marks a claim that follows from the code but was not traced end to end.

## Robot types map to nine controller classes

`Maker` builds every robot as a `PieceSprite` (type 0x9f; `FlailPieceSprite` 0xa1 for hacker level 5) plus one controller:

| Type | Robot | Controller | Base class |
| --- | --- | --- | --- |
| 0x28, 0x29 | builder L1, L2 | `RobotWorkerController` | `FollowController` |
| 0x2a | builder L3 | `Builder3Controller` (reverses) | worker |
| 0x2b | builder L4 | `Builder4Controller` (fires pulses) | worker |
| 0x2c | builder L5 | `Builder5Controller` (hovers) | worker |
| 0x2d, 0x2e | striker L1, L2 | `AttackerRobotController` | worker |
| 0x2f | striker L3 | `BoomerRobotController` | attacker |
| 0x30 | striker L4 | `Striker4Controller` (cannon) | attacker |
| 0x31 | striker L5 | `EnslaverRobotController` (whip arm) | attacker |
| 0x32, 0x34 | hacker L1, L3 | `RobotBreakerController` | worker |
| 0x33, 0x35 | hacker L2, L4 | `Hacker2Controller` (backs off) | breaker |
| 0x36 | hacker L5 | `Hacker5Controller` (flail, hovers) | breaker |
| 0x37 | home robot | `Controller` 6 with a tower part | |

## Stats come from fixed tables

`PowerGridGame::SetRobotStats` @ `0x1003b540` fills the tables that `MakeRobot` @ `0x10030040` passes to `PieceSprite::SetStats`. The values were read from the store instructions:

| Type | Gears `+0x138` | Weapons `+0x13c` | Armor `+0x13e`/`+0x148` | `+0x140` | `+0x144` |
| --- | --- | --- | --- | --- | --- |
| builders L1-L5 | 0.3, 0.4, 0.5, 0.6, 0.7 | 2, 4, 8, 16, 32 | 2, 4, 8, 16, 32 | 0.05, 0.1, 0.2, 0.4, 0.8 | 0.05, 0.1, 0.2, 0.4, 0.8 |
| strikers L1-L5 | 0.3, 0.4, 0.5, 0.6, 0.7 | 2, 4, 8, 16, 32 | 2, 4, 8, 16, 32 | same | same |
| hackers L1-L5 | 0.3, 0.4, 0.5, 0.6, 0.7 | 4, 6, 8, 10, 12 | 2, 4, 8, 16, 32 | same | same |
| home 0x37 | 0.0 | 8 | 32 | 1.0 | 0.0 |

No robot code reads `+0x140` or `+0x144`. Every case of `MakeRobot` then joins a shared tail at `0x10030960`, which Ghidra's output leaves out. In order, the tail:

1. Sets the type.
2. Draws **`GetRandom(360)`** and calls `RotateByY` for the starting heading of every robot except the home robot 0x37.
3. Calls `BuildCollisionBox`.
4. Calls **`SetAlwaysUpdates(robot, 1)`** at `0x100309d0`.
5. Sets the owner (slot 0x84) and the stats.
6. If the command number is nonzero, calls `SetCommandNumber(n)` and `CheckState(GetCommand(type, n))`.

The command number comes from `+0x8ba + 2·type`. `SetRobotCommands` sets it to 2 for every robot type, and it is 0 for the home robot. The per-type command lists are in [ai-players.md](ai-players.md), under "DoMethod actions".

Gears scale all motion: `ComputeMoveDistance(base) = f32(gears·base) · f32(dt)` @ `0x100679f0`. A negative distance moves forward, because forward is −z. `PieceSprite::Turn(dir)` @ `0x1008a6a0` rotates by `10·gears·dir` degrees per call and **ignores `dt`**.

## Every frame follows one order

`RobotWorkerController::PrivateChange` @ `0x10065230`, the shared frame step (attackers first count their attack cooldown down, Hacker5 first spins its flail):

```text
if no Thing: return false
if network-controlled: decode state, return true
if dt == 0: return false
if CheckTileOwner(thing):          // slot 0x60: destroyed, skip the rest
else:
    CheckTileObstacles()           // slot 0x88: strikers only
    ScanBoard()                    // slot 0x7c: adds post weights
    tAvoid(+0xac, s16) -= dt;  if tAvoid < 1: tAvoid = 0; CheckState(0x83b)
    CheckState(0x837)              // "tick": runs the movement method of the current Stbl
    if objectID != -1:
        ApplyPush()
        tStop(+0xa6, s32) -= dt;  if tStop < 1: tStop = 0; CheckState(0x836)
        tBored(+0xb8, s32) -= dt; if tBored < 1: CheckState(0x82b)     // not reset here
    LimitMotion(thing)
ClearObstacles()                   // weights 0, distances 999
```

The sectors that `CheckState(0x837)` reads were filled by this frame's `ScanBoard` and `CheckTileObstacles` plus last frame's sensor collisions, because the collision pass runs after all Things update.

**Standing on an enemy tile kills a robot.** `CheckTileOwner` @ `0x100663b0`: unless a push is active (`+0x156`), if the tile under the robot is owned by a player other than the robot's owner, the robot fires a trail, is unused, and is deleted. This is how a capture destroys robots inside the captured area.

`LimitMotion` @ `0x10065530` clamps the robot's bounding box inside the limits for its tile (`AdjustLimitsForCurrentTile`, `GetLimits`), then `MoveTo`s the clamped position only if that tile is unowned or the robot's own, and rebuilds the collision box. `IsPinned` @ `0x100656f0` is true when both the x and z extents of those limits are below 2.0.

## State scripts switch the movement mode

Each robot class has a "Control" script (`re/decomp/control_scripts.txt`). States go through `Controller::CheckState`, and each script record names the next state table and a method run through `DoMethod`. Builders, strikers, and hackers use the same table layout:

| Stbl | Mode | `0x837` each frame runs | Leaves on |
| --- | --- | --- | --- |
| 1000 | normal | 0x7d3 `DoNormalMove` | 0x83c → 1003, 0x82b → 1004, 0x838 → 1002, 0x835 → 1001, 0x853 → 1007, hackers 0x839 → 1008 |
| 1001 | spin (unreachable offline) | 0x7d4 `DoDistortedMove` (spin) | 0x836 → saved Stbl |
| 1002 | guided by the player | 0x7d7 `DoDirectionMove` | 0x836 → 1000 with 0x7d6 `DoStandStill` |
| 1003 | avoiding | 0x7d8 forward or turn | 0x83b (`tAvoid` ran out) → 1000 |
| 1004 | bored: face the camera | 0x7c7 `DoTurnToDirection(0)` | 0x82c → 1005 |
| 1005 | bored animation | nothing | 0x836 → 1006 |
| 1006 | turn back | 0x7c7 `DoTurnToDirection(1)` | 0x82d → saved Stbl |
| 1007 | start table, and stopped (command 0x853) | nothing | a new command |
| 1008 | hacking (hackers) | animation 1003 | 0x83a → 1000 |

Every robot script marks Stbl 1007 as its start table (first short = 1), so a new robot starts there and `MakeRobot`'s command 2 moves it to 1000. In every table, command states (0x85d-0x85f, 0x867-0x86c, 0x871-0x873) return to Stbl 1000 and run method 0x7e5 with the command id. Entering Stbl 1003 runs method 0x7d9, and entering 1004 runs 0x7c9 with argument 240 (builders, and Stbl 1007 for strikers) or 120 (Stbl 1000 for strikers). The default method 107 saves the current state; "saved Stbl" (999) restores it.

**Nothing sends state 0x835 in offline play, so Stbl 1001 (the spin) is unreachable.** The value 0x835 (2101) appears in no instruction (`FindScalar`), nowhere in the initialized data or code-embedded tables (`re/scripts/FindDataValue.java`), and as no script method argument. No nearby base plus an offset builds it: 0x834 is only a cursor id in `UpdateMacCursor`. The only path that sends a state chosen at run time is `NetCheckState` @ `0x10068440`, which forwards ids that local code already sent to network peers. A clone can keep the Stbl 1001 entries but never needs to enter them.

### How scripts run

Each robot type loads its script by name from `STR#` 1014 "Piece Control Files" (`PowerGridGame::MakeObjectTemplates` @ `0x10038b80`): types 0x28-0x36 are entries 2-16, so striker level 5 (0x31) uses **"Striker 7 Control"** (inferred from the name order; there is no "Striker 5 Control").

`Controller::CheckState(id)` @ `0x1005e8c0` (a negative `id` is made positive):

- **Found in the current Stbl:** if the record's anim list is nonzero, switch to it (999 = the saved list and index) at the record's index, then `GetStepInfo` and `nextStepTime = now + step.duration`. No step method fires here. Then, if the record's Stbl is nonzero, switch to it (999 = saved). Then dispatch the record's method, if nonzero.
- **Not found:** dispatch the Stbl's **default method**. For Stbl 1000 and 1007 that is 107 (`Controller::DoMethod` 0x6b: save the current Stbl and anim list for later 999s). Every other Stbl's default is 0, so unknown states are ignored there.

So in Stbl 1000 the per-frame `0x83b` (sent while `tAvoid < 1`, which stays at 0) and `0x836` (sent while `tStop < 1`) both fall through to "save state" every frame. In the stunned, guided, bored, and hacking tables, `0x837` is ignored where it is not listed, which is what freezes movement there.

`Controller::CheckNextStep` @ `0x1005dee0` runs once per `Change`, right after `PrivateChange`:

```text
if no anim list or now(lastTime) < nextStepTime: return       // network play also clamps a deadline >600 ahead
m = current step's method, arg
repeat -= 1
if repeat < 1: advance (index += step.advance, or jump to step.jumpList at step.advance); GetStepInfo
nextStepTime = now + (new current step).duration               // from now, not from the old deadline
if m: DoMethod(m, arg)
```

**A step's method fires when that step ends**, and at most one step ends per frame. Because each deadline restarts from the frame that crossed the previous one, a script slips by up to a frame per step on uneven tick deltas.

### Robot scripts differ in only three ways

A mechanical comparison of all 15 robot scripts (`re/decomp/control_scripts.txt`) finds every builder, striker, and hacker table identical to its family's level 1, except:

1. **Hacker 5 has no Stbl 1008 and no `0x839` entry.** Its `DoNormalMove` still sends `0x839` when it reaches a post, but that falls through to "save state", so **Hacker 5 never runs the hacking cycle or `DoHitPost`**. It damages posts only with its flail ball, while it sits at the post (`HomeIn` keeps returning true).
2. **The hacking animation (Alst 1003) differs per level**, which sets the time from arrival to damage. With `T` the frame that sent `0x839`:

   | Hacker | Steps (ticks) | `DoHitPost` (0x7e4) | `CheckState(0x83a)`, back to Stbl 1000 |
   | --- | --- | --- | --- |
   | 1 | 5, 5, 5, 5, 10 | end of step 3, ≥ T+15 | end of step 5, ≥ T+30 |
   | 2 | 5, 5 | end of step 1, ≥ T+5 | end of step 2, ≥ T+10 |
   | 3 | 7, 7, 10 (step 1 plays sound 27006) | end of step 2, ≥ T+14 | end of step 3, ≥ T+24 |
   | 4 | 5, 5, 5 | end of step 1, ≥ T+5 | end of step 3, ≥ T+15 |

   Each "≥" is a lower bound: every step starts on the frame the previous one ended. Entering Stbl 1008 also runs method 0x7d1, so `tStop = 120` and the hacker stops. On `0x83a` the hacker runs method 0x7d2, which starts Hacker2 and Hacker4's 20-tick back-off. A hacker whose target is lost or unsafe sends `0x83a` itself from `DoNormalMove`.
3. Cosmetic only: builders 2, 4, and 5 show anim 1000 instead of 1002 when stunned from Stbl 1007, the stun and boredom animations differ in length, and Builder 4's boredom animation (Alst 1001, 10 × 5 ticks) ends with method 0x1f5, a trail puff. That puff draws no random numbers but takes a Thing slot ([collisions.md](collisions.md)).

Striker 1-4 and "Striker 7" share one table, including the 0x86a and 0x86b priorities. Boredom (Stbl 1004) runs method 0x7c9 with 240 ticks for builders and hackers, and with 120 ticks for strikers entering it from Stbl 1000.

`RobotWorkerController::DoMethod` @ `0x100657d0`:

| Method | Action |
| --- | --- |
| 0x7c7 | `DoTurnToDirection(arg)` |
| 0x7c8, 0x7c9 | `+0xc0 = rotY`, then `DoStopAndSetTimer(arg)` |
| 0x7d1 | `DoStopAndSetTimer(arg)`: `tStop = arg ? arg : 120`, stop |
| 0x7d2 | nothing (Hacker2 starts its back-off) |
| 0x7d3 | `DoNormalMove()` (slot 0x50) |
| 0x7d4 | `DoDistortedMove()`: `tBored = 900`, drop the follow target, spin |
| 0x7d5 | `SetTarget(nil)` |
| 0x7d6 | `DoStandStill()`: an empty function (`blr` at `0x10066120`) |
| 0x7d7 | `DoDirectionMove()`: while `tStop > 1`, drop target and move forward `CMD(-0.2)` if clear; `tBored = 900` while `tStop > 0` |
| 0x7d8 | `c4 == 0 ? DoForward() : cd == 0 ? DoForwardTurn() : DoBackwardTurn()` |
| 0x7d9 | **`tAvoid = 11 + GetRandom(20)`** |
| 0x7e4 | hackers: `DoHitPost()` (slot 0x8c) |
| 0x7e5 | `SetTargetPriority(arg)` (slot 0x80); hackers store `arg` in `+0x172` instead |
| 0x1f5 | trail float-up effect |

`DoTurnToDirection(back)` @ `0x100669a0` turns toward `(back ? +0xc0 : +0xbc) + camera rotY` by `rel·dt·0.0556` per frame, where `rel` is wrapped into (−180, 180]. Within 10° it sends 0x82c, or for `back` sets `tBored = 900` and sends 0x82d. **The camera's heading feeds the simulation here.** `+0xbc` is 180 for builders and hackers, 150 for strikers, and 210 for boomers. Boredom only starts after `tBored` runs out, which needs 900 ticks without a `DoNormalMove` reset, such as while pinned.

`GuideRobot(angle, ticks)` @ `0x10065fa0` (the player steering a robot) sets `tStop = ticks`, rotates to `angle`, stops, and sends 0x838. It plays no sound. The guide sounds, which draw RNG, come from `UIPGSelector::StartDrag` and `EndDrag`; see the RNG list at the end.

## Obstacles are 12 weighted sectors

`AddObstacle(dist, angle, weight)` @ `0x100670f0`:

```text
rel    = AddAngle(AddAngle(angle, -rotY), 15)
sector = trunc(rel) / 30                   // integer divide, 0..11; sector 0 is straight ahead
w[sector] (+0xd2, s16) += weight
if weight < 0: repel[sector]   (+0xea, f32) = min(repel, dist)
else:          attract[sector] (+0x11a, f32) = min(attract, dist)
```

`AddAngle(a, b)` @ `0x10013990` wraps `f32(a+b)` into [0, 360). Below 0 it computes `fmadds(360, 1 - trunc(s/360), s)`; at 360 and above it computes `fnmsubs(360, trunc(s/360), s)`. **Both are fused multiply-adds** and must be emulated as such. `AngleToTarget(from, to)` @ `0x10013d00` takes d = to − from per axis in float32. When `dz == 0` it returns 0 if `dx > 0`, else 180. Otherwise it computes `a = AddAngle(f32(f32(atan(f32(dx/dz))) · 57.2958), 0)`, and when `dz > 0` it returns `AddAngle(a, 180)`. **Both wraps happen**: a negative angle first becomes `f32(360 + a)` and only then gets 180 added and wrapped back, so it loses low bits that `f32(a + 180)` would keep.

`GetDistanceTo(a, b)` @ `0x10013bb0` (and `Thing::GetDistanceTo`, which passes the Thing's position) takes d = b − a per axis in float32, then:

```text
if dy == 0: return sqrt(fma(dx, dx, f32(dz·dz)))
else:       return sqrt(fma(dx, dx, f32(dy·dy)) + f32(dz·dz))   // this + is fadd, in double: no float32 rounding before sqrt
```

`fma` is one `fmadds` rounding. The result is a double, and every caller rounds it to float32 (`frsp`).

**Sensor contacts** reach `PossibleTarget` (slot 0x28), which for every robot calls `AddObstacleThing(other)`. The weight depends on the robot's class and on the other robot:

| Class | Same owner | Enemy builder Lk | Enemy striker Lk | Enemy hacker Lk | Spread |
| --- | --- | --- | --- | --- | --- |
| worker (builders) | −25 | −20k | −40k | +5k | ±30° |
| breaker (hackers) | −25 | −10k | −40k | −10k | ±30° |
| attacker, boomer, enslaver | −25 | +10k | +20k if mine is at least as high, else −20k | +40k | none |
| Striker4 | −25 | +10k + 20 | +20k + 20 | +40k + 20 | none |

"Spread" means the obstacle is added three times: at full weight at the angle, and at **half weight** at ±30°. The half is `w >> 1`, an arithmetic shift (`srawi r31, r0, 1` at `0x10067040` for workers and `0x100728d0` for breakers), so it rounds toward −∞: −20 gives −10 and −25 gives −13. Ghidra's output drops that argument. The harness's `enslaver-1` `workers.jsonl` shows it: an enemy level-1 builder enters a worker's sensor as w = −10, −20, −10. An attacker that adds a positive weight also cuts `tStop` to 4 if it was above 4. Non-robot Things weigh 0 and are skipped. Own robots, including the home robot, weigh −25.

**Board scans** add weights for posts. `Board::ScanBoardBuilder(planted, damaged)` @ `0x10082fe0` visits the robot's **own** post cells from tile·2−8 to tile·2+8 (clamped to the map) in steps of 2. Its weight is `damaged` if flag 4 is set, else `planted` if flag 2, else 0.1 if flag 1. When `16 − d > 0` it calls `AddObstacle(d, angle, trunc(w·(16−d)))`. Builders pass `(2, 1)` with priority 0x85d (build) and `(1, 2)` otherwise (repair).

**Both board scans measure to the post Thing, not to the cell's grid point.** Each visited cell holds its post's Thing pointer (`+0x0` of the 0x14-byte cell). `d` and `angle` come from `GetPosition` of that Thing: `GetDistanceTo(post, robot)` and `AngleToTarget(robot, post)`. Only one post is off its grid point. `Board::PlantPost` @ `0x1007eac0` takes the point from `TileCorner2World(px, py)`, and when both x and z are 0.0 it stores 0.01f (the float at `0x1007ebd4`) in both. So the post at corner (0, 0) sits at (0.01, 0, 0.01). selection-2 shows the difference. At tick 9993 player 2's builder at (4.72005, 1.66093) gets `d` = 4.991 and weight 22 from that post. The grid point would give 5.0037 and weight 21. The tie with sector 11 (22) then goes to sector 4, and the builder turns back to (0, 0). `ScanBoardBuilder` loops x outer, z inner, like `ScanBoardHacker`. That order only changes the sequence of `AddObstacle` calls; the weights it sums come out the same.

`Board::ScanBoardHacker(A, B, C, D)` @ `0x10083680` visits **enemy** post cells from tile·2−8 to tile·2+6, skipping cells off the map:

```text
w = flag 2 ? A : flag 1 ? (OwnedTileAdjacent ? C : B) : skip
if flag 4: w += D
score = (48 - d) != 0 ? w·(48 - d) : w          // 48 = 8·wpt
AddObstacle(d, angle, trunc(score))
if no current target && score > best && IsDirectionSafe(d, angle): best = score, pick = post
after the scan: if no current target && pick: SetTarget(pick)
```

`RobotBreakerController::ScanBoard` @ `0x10072690` sets the weights from the hacker priority `+0x172`. When `Board::ArePostsTimed()`, A is multiplied by 0.25.

| Priority | A planted | B active | C active, next to own tile | D damaged bonus |
| --- | --- | --- | --- | --- |
| 0x871 | 0.9 | 1.0 | 1.0 | 0 |
| 0x872 | 0.5 | 0.9 | 1.0 | 0.5 |
| 0x873 | 0.3 | 0.5 | 1.0 | 1.0 |

**Strikers avoid unowned tiles.** `AttackerRobotController::CheckTileObstacles` @ `0x10071ec0` adds `AddObstacle(wpt, angle, minW+5)` for each unowned neighbour tile: x−1 at 90°, x+1 at 270°, z−1 at 0°, z+1 at 180°. `minW` is `+0x168`: 20 for workers and attackers, 100 for hackers.

## Probes decide where a robot may go

`IsDirectionClear(dist, angle)` @ `0x100667d0` rotates `(0, 0, −dist)` by `(rotX, AddAngle(rotY, angle), rotZ)`, adds it to the position, and returns false if x < 0 or z < 0. Otherwise it looks up the owner of the tile at that point: 0xfe is blocked, the robot's owner or 0 is clear, and any other player is blocked. With no Thing it returns true.

`IsDirectionSafe(dist, angle)` @ `0x10067c70` returns `dist <= repel[sector]`. Unlike `IsDirectionClear`, its **angle is a world angle**, measured from world north (angle 0), not from the robot's heading. It computes `sector = trunc(AddAngle(AddAngle(angle, −rotY), 15) / 30)` (the two `AddAngle` calls at `0x10067cb0` and `0x10067cc0`; 15.0 is the table float at `0x100a4488`). So it subtracts the heading to find the robot-relative sector. The hacker scan and the hacker's `DoNormalMove` pass a world bearing from `AngleToTarget`, which fits.

`IsForwardClear(dist)` @ `0x10066520` returns `IsDirectionClear(dist, 0)`. When that fails, it also sets the turn hint `+0xcc`: 1 if −30° is clear and +30° is not, 0 if the reverse is true, and otherwise the same test at −60° and +60°. If both or neither are clear there, the hint is unchanged.

## Normal movement differs by class

`RobotWorkerController::DoNormalMove` @ `0x10065a30` (builders):

```text
if Thing && !IsPinned:
    if !FindClearDirection():                          // slot 0x84
        if priority == 0x85f: HomeIn(savedPos +0x15c, 0.5)
        else: DoRandomMove()
    tBored = 900
```

`FindClearDirection` @ `0x10067d70` picks the sector with the strongest attraction:

```text
best = 10; found = false; firstFree = -1; a = 0
for i in 0..11:
    if firstFree == -1 && w[i] >= 0: firstFree = i
    if w[i] > best && attract[i] <= repel[i]:
        if attract[i] <= probe || IsDirectionClear(probe, a): best = w[i]; found = true; dir = a
    a = AddAngle(a, 30)
if !found && firstFree != 0: found = true; dir = 30·firstFree    // -30 when every sector is negative
if found:
    cd = 0
    if dir > 180:  c4 = (dir - 360)·c8; cc = 1; thing.CheckState(0x83c); DoForwardTurn()
    elif dir <= 0: c4 = 0;               thing.CheckState(0x83c); DoForward()
    else:          c4 = dir·c8;   cc = 0; thing.CheckState(0x83c); DoForwardTurn()
    tAvoid = 21 + GetRandom(20)
return found
```

`c4` (`+0xc4`) is the turn rate in degrees per tick, and `c8` (`+0xc8`) is the turn factor: 0.025 by default, 0.035 for Builder4, and 0.05 for Builder5. `CheckState(0x83c)` from Stbl 1000 runs method 0x7d9, so a success draws **`GetRandom(20)` twice**: first inside the state change, then for the final `tAvoid`. The final value wins.

In Stbl 1003 each tick runs method 0x7d8:

- `DoForward` @ `0x10068250`: with `d = CMD(-0.2)`, if `IsForwardClear(-d)` and `IsDirectionSafe(-d, 0)`, it moves by `d`. The 0 is the world angle 0.0 (`lfs f2, 4(r31)` at `0x1006829c`), so the safety test checks the sector facing world north, which is straight ahead only when `rotY` is 0. Otherwise `c4 = cc ? 1.5 : -1.5` and `cd = 0`.
- `DoForwardTurn` @ `0x10068000`: with `t = f32(c4·dt)` and `d = CMD(-0.2)`, if the direction `t` is clear and safe at `-d`, it runs `RotateByY(t)` and then `MoveByZ(d)`. Otherwise `c4 = -c4` and `cd = 1`.
- `DoBackwardTurn` @ `0x10068130`: with `t = f32(c4·dt)` and `d = CMD(+0xce)` (back speed 0.1; 0.2 for Builder3), if 180° is clear and safe at `d`, it runs `MoveByZ(d)` and then `RotateByY(t)`. Otherwise `c4 = -c4` and `cd = 0`.

`DoRandomMove` @ `0x10065ba0`, checked instruction by instruction:

```text
if tRand(+0xb4) > 72 || !IsForwardClear(probe):
    if   IsDirectionClear(probe,  30): dir = 1;  tRand = 12
    elif IsDirectionClear(probe, -30): dir = -1; tRand = 12
    else: tRand = 72; dir = GetRandom(2) == 0 ? -1 : 1
tRand -= dt
if tRand < 1:
    tRand = 12
    if dir == 0: dir = Random() < 0 ? 1 : -1     // toolbox Random(), one call
    else if Random() < 0: dir = 0
SetPriorPosition(position)
if dir == 0:        d = CMD(-0.2);  if IsForwardClear(-d): MoveByZ(d)
elif tRand <= 12:   Turn(dir);      d = CMD(-0.15); if IsForwardClear(-d): MoveByZ(d)
else:               Turn(-dir);     d = CMD(0.1);   if IsDirectionClear(d, 180): MoveByZ(d)   // back up
```

`dir` is `+0xaa`. Exactly one toolbox `Random()` runs each time `tRand` expires.

`HomeIn(target, stopDist)` @ `0x10066160` turns by `rel·0.25` per frame (**not scaled by dt**), where `rel` is the target bearing relative to the heading, wrapped into (−180, 180]. Then:

- if `stopDist < 0`, or the target is farther than `stopDist`, it moves `CMD(-0.2)` when `IsForwardClear` allows;
- otherwise it stops and returns true.

`HomeIn(thing, stopDist)` @ `0x10065460` first runs `CheckTarget` (at `0x1006548c`) and then homes on the target's position. Every caller, the `DoNormalMove` of attackers (`0x10071244`, `0x10071264`), Striker4 (`0x1006d524`, `0x1006d54c`), Enslaver (`0x1006c734`, `0x1006c760`), and breakers (`0x100721dc`, `0x1007221c`), already ran `CheckTarget` earlier in the same pass. **So while a robot chases a target, the lock counts down by `dt` twice per update**, and a 300-tick lock runs out after 150 ticks of chasing. Breakers reset the lock to 300 between the two checks, so theirs never runs out while they home in.

**Targets.** `SetTarget(t)` @ `0x10067b90` locks a new target for 300 ticks (`+0xae`). `CheckTarget` @ `0x100678e0` drops the target when it is invalid or now has the same owner. Each check subtracts `dt` from the lock, and when the lock runs out it drops the target and blacklists it (`+0xb0`, lock = −120). Re-offering the blacklisted target adds `dt` to the lock until it passes 0, which clears the blacklist. `FollowController::PossibleTarget` @ `0x10076bc0` keeps the nearest candidate.

**Pushes.** `StartPush(speed, angle)` @ `0x10067770` sets `+0x156 = 1`, speed `+0x14a`, angle `+0x14e`, deceleration `+0x152 = 0.1·mass`, and adds a weight-50 obstacle at `angle + 180`, distance 0.5. Each frame, `ApplyPush` @ `0x10067540` does this, with the constants from the robot table at `0x100a4438` (`+4` = 0.0, `+0x14` = 0.5):

```text
if !pushing(+0x156): return
s = fmadds(speed, dt, 0.5 · decel · dt²)            // float32
if s > 0.0:
    p  = position
    p.x = p.x − float(trunc(s · FastSin(angle)))
    p.z = p.z − float(trunc(s · FastCos(angle)))
    owner = GetTileOwner(World2Tile(p))            // the PUSHED position (0x10067684, 0x1006769c)
    if owner == robot's owner || owner == 0: MoveTo(p)
    else: speed = 0.0                              // the push hits an enemy or off-map tile
speed = speed − decel · dt                         // fnmsubs
if speed <= 0.0: speed = 0.0; pushing = 0
```

A push that would end on an enemy tile (or 0xfe, off the map) does not move the robot. It zeroes the speed, and the subtraction below then ends the push in the same call. Ghidra's output builds the position but runs `World2Tile` on the unmoved one; the disassembly checks the pushed one.

Note the integer truncation. `Robot_Robot` collisions call `StartPush` ([collisions.md](collisions.md)).

### Strikers chase targets, guard, or patrol

`AttackerRobotController::DoNormalMove` @ `0x100711e0`; Striker4 and Enslaver are the same with their own distances and a weapon check:

```text
ImpetusTo(0, 0, 0)
if IsPinned: return
tBored = 900; CheckTarget()
[Striker4: CheckFiring()] [Enslaver: CheckWhipping()]
if target:                 HomeIn(target, chase)          // chase: 0, Striker4 9, Enslaver 4.5
elif guard target valid:   HomeIn(guardPos, wpt)
elif slot call succeeds:   (nothing more)   // Striker4/Enslaver call slot 0x74, which returns false for strikers;
                                            // attacker and boomer call slot 0x84, FindClearDirection
elif priority == 0x869:    if HomeIn(patrolEnd ? +0x180 : +0x15c, 0.7): toggle +0x18c
elif priority == 0x86c:    HomeIn(+0x15c, 0.5)   // Striker4/Enslaver 0.7 / 0.5 as well
else:                      DoRandomMove()
```

`SetTargetPriority` @ `0x10071840`:

- 0x867 clears the guard target.
- 0x868, for player 1, guards the next selected robot (`UIPGSelector::GetNextSelection`).
- 0x869 saves the position and patrols to `Board::FindFurthestPost`, or falls back to 0x86c when there is none.
- 0x86c saves the position and holds it.

`PossibleTarget` @ `0x10071460` filters candidates after adding the obstacle:

| Priority | Chases |
| --- | --- |
| 0x867, 0x869, 0x86c | any enemy robot |
| 0x868 guard | any enemy robot; also the first own non-striker it touches becomes the guard target |
| 0x86a | enemy non-strikers, and enemy strikers of lower level |
| 0x86b | enemy hackers only |

Striker damage happens in the `Striker_Robot` collision (gridz-reference.md, Collisions). It is gated by `CanAttack`, which allows one hit per 30 ticks (`+0x18e`, counted down in `PrivateChange`).

The striker subclasses add one weapon each:

- **Striker4** (`0x1006d270`) counts `+0x19a` down. When it expires, if `w[0] > minW + 5` and `attract[0] <= +0x192` (3·wpt = 18) it calls `FireCannon` @ `0x1006d6c0`; otherwise it leaves the timer at 0. `FireCannon` calls `FireObject(thing, 0, 3, −0.2, state 0x456)` (Ghidra drops the state argument), resets the timer to 120, and plays sound 0x698b. Its chase distance `+0x196` is 1.5·wpt = 9. Both are set in the constructor from the table at `0x100a45a8` times wpt. Online it also calls `SendFireCannon`.
- **Enslaver** (`0x1006c8d0`) counts `+0x19e` down. When it expires, if `w[0] > 0` and `attract[0] <= 9` it starts the whip (`ArmController::StartWhip`) and resets the timer to 60. The whip's swing is described below.
- **Boomer** (`0x1006cdb0`) runs the attacker move, then counts `+0x196` down. When it expires, if its target collection (`+0x192`) holds 5 or more entries, or `DoBoom` set the flag `+0x19a`, it plays sound 0x698c, calls `TrailSprite::Spark`, calls `ShootAtPiece` for each entry in order, and resets the timer to 120. Otherwise it sets the timer to 0, so it checks again every frame. **It clears the boom flag every frame**, whether or not the timer expired. Its `PrivateChange` clears the collection every frame. `PossibleTarget` (`0x1006ccd0`) runs the attacker's `PossibleTarget`, then adds every enemy Thing it is given. **`Collection_gdc::Add` keeps duplicates**, so the count is of contacts since the last clear, not of distinct enemies, and an enemy added twice is shot twice. `ShootAtPiece(target, boomer)` @ `0x1006ced0` calls `FirePartInDirection(boomer, 1.0, AngleToTarget(boomer, target))` and returns 0, so the loop never stops early.

### Hackers home in on enemy posts and hack them

`RobotBreakerController::DoNormalMove` @ `0x100721b0`:

```text
tBored = 900
CheckTarget(); if target && !IsDirectionSafe(dist, bearing): target = nil; CheckState(0x83a)
if !target: if !IsPinned && !TurnToBestDirection(): DoRandomMove()
else: lock = 300; if HomeIn(target, +0x174): thing.CheckState(0x839)   // 2.5, Hacker5 3.0
```

State 0x839 enters Stbl 1008 and animation list 1003, five steps of 5, 5, 5, 5, and 10 ticks. Step 2 runs method 0x7e4, `DoHitPost`, and step 4 runs `CheckState(0x83a)`, which returns to Stbl 1000.

`DoHitPost` @ `0x10072430` applies `post.ApplyDamage(-weapons)`:

- **If the post survives:** `Board::DamagePost` runs and the post gets state 0x7d3.
- **If it is destroyed:** the post gets 0x83a, `Board::DestroyPost(x, z, 1)` runs, and the hacker gets 0x83a. An AI owner's controller is told `AIPGController4::PostSpotAvailable`.
- **Either way:** it calls `PostAffected` and `PostAffected2` for the AI and plays sound 0x698d (player 1's post) or 0x6989.

`TurnToBestDirection` @ `0x10067220`, which hackers use, prefers attractive sectors near the heading:

```text
ahead = false
if w[0] >= minW && attract[0] < repel[0]: ahead = attract[0] <= probe || IsForwardClear(probe)
found = false; best = 0; a = 30
for i in 1..6 while !found:
    j = 12 - i
    if w[i] >= minW && attract[i] <= repel[i]:
        found = attract[i] <= probe || IsDirectionClear(probe, a); dir = a; best = i
    if w[j] >= minW && attract[j] <= repel[j] && (!found || w[i] < w[j]):
        found = attract[j] <= probe || IsDirectionClear(probe, -a); dir = -a; best = j
    if !found: a = AddAngle(a, 30)
if ahead && attract[0] <= attract[best]: found = true; dir = 0
if found:
    turn = dir·0.25; d = CMD(-0.2)
    if IsDirectionClear(-d, turn): RotateBy(0, turn, 0); MoveByZ(d)
    else: cc = turn <= 0; cd = 0; thing.CheckState(0x83c)
return found
```

The hacker subclasses change movement and add a weapon:

- **Hacker2** (`0x10072d20`): method 0x7d2 (after each hack) sets `+0x178 = 20`. While that timer runs, `DoNormalMove` backs away by `CMD(0.2)` when 180° is clear.
- **Hacker5** (`0x10073050`) homes to 3.0 instead of 2.5 and carries a flail ball, a `PieceSprite` of type 0x24. Its `PrivateChange` runs, in this order:
  1. If it has a Thing: `blades = AddAngle(blades, 30)` and `flail = AddAngle(flail, 15)` on the `FlailPieceSprite` (`+0x14e`, `+0x152`, both starting at 0). **These are per frame, not per tick**, so the flail sweeps faster at higher frame rates, even on frames with `dt == 0`.
  2. The worker `PrivateChange`.
  3. If the ball exists: `ball.MoveTo(robot)`, `ball.RotateToY(AddAngle(360, -flail))`, `ball.MoveBy(0, 1, 2.5)` in the ball's own rotated frame (the same transform as `MoveByZ`), and rebuild its box. Then the ball takes the robot's owner and weapons.
  4. Ball type: while the timer `+0x17e` is −1, a ball whose type is not 0x24 starts a 45-tick timer. Each frame after that subtracts `dt`, and when it reaches 0 or below the ball becomes 0x24 again and the timer returns to −1. `FlailBall_Post` sets the type to 0 on each hit ([collisions.md](collisions.md)).

  `DoNormalMove` runs the breaker's move, then `CheckFlight`: height changes by +0.02·dt without a target and −0.02·dt with one, clamped to [0, 5].

### Builder variants

Builder3, 4, and 5 also override `TurnToBestDirection` (slot 0x74), but no builder path calls that slot; only hackers, Striker4, and the Enslaver do. Those overrides, and Builder3's `ReverseToBestDirection` and `ForwardToBestDirection` behind them, are dead code. Only their `FindClearDirection` overrides and Builder3's method 0x7d8 matter.

- **Builder3** (reverses) keeps a mode `+0x172`, which starts forward, and a 60-tick timer `+0x174`. Its `FindClearDirection` runs `FindClearForwardDirection` in forward mode and `FindClearBackwardDirection` in reverse mode, and switches mode when the search fails and the timer has run out. It returns the inner search's result.
  - **Forward** searches sectors 0-3 and 9-11, like `FindClearDirection`.
  - **Backward** searches sectors 3-9, starting at 90°, with no fallback. At exactly 180° it calls `DoBackward` with `c4 = 0`; below 180° it uses `c4 = (dir-180)·c8` with `cc = 1`, and above 180° `c4 = (dir-180)·0.25·c8` with `cc = 0`.
  - **Both** send 0x83c and set `tAvoid = 21 + GetRandom(20)`. Method 0x7d8 then picks the backward functions in reverse mode.
  - `DoBackward` @ `0x10069490`: with `d = CMD(0.2)`, if 180° is clear and safe at `d` it moves by `d`; otherwise `c4 = cc ? 1.5 : -1.5` (table `+0x28`/`+0x2c`) and `cd = 0`.
- **Builder4** (pulses) calls `CheckFiring` before each `FindClearDirection`:
  - **Between bursts:** it counts `+0x174` down. When it expires, if `w[0] > 0` and `attract[0] <= wpt` it fires a bullet at speed 1.0, sets the burst counter `+0x172` to 2, and resets the timer to 60.
  - **During a burst:** each call fires one bullet and decrements the counter.
  - Every bullet is retyped 0x22, a pulse ring, which collides with posts rather than robots.
- **Builder5** (hovers) calls `CheckFlight(found)` after each `FindClearDirection`. Height changes by −0.05·dt if a direction was found or the attraction ahead is nearer than the repulsion, +0.05·dt if both are equal (nothing seen), and +0.1·dt otherwise. It is clamped to [0, 5].

## The Enslaver's whip is a nine-segment chain

`MakeRobot` gives the Enslaver an `ArmController` (`0x1007aa10`) that follows the robot and owns nine `PieceSprite` segments (`MakeWhipPulse`). **The nine segments take Thing-list slots before the arm Thing.** `Maker::Make` @ `0x10007860` makes the arm Thing and then its controller, and `ArmController`'s constructor builds the whip (`MakeWhip`), which lists each segment. Only after that does `Make` call the arm Thing's `Init` (vtable slot 0x14, `Thing::Init` @ `0x10000300`), which lists the arm. So the list order is robot, sensor, the nine segments, then the arm, even though the arm's memory comes first. All eight Enslavers in enslaver-2's `draw-order.jsonl` file in that order, for example 0xe178b80 (robot), 0xe178e90 (sensor), segments 0xe1792d0 to 0xe17a1d0, then the arm 0xe179080. Only the last one, at `+0xc6`, collides: its box is replaced by `SetBLLnFUROffsets((2, 3, 2), (2, 3, 2))`, a box from (−2, −3, −2) to (2, 3, 2), and it is set to always rebuild. `ArmController::PrivateChange` @ `0x1007ab80`, each frame the arm updates:

```text
FollowController::PrivateChange()                 // follow the enslaver
if the enslaver is gone: delete the whip and the arm; return
if the enslaver's owner changed: give all segments the new owner
if whipping (+0xdc):
    timer(+0xe0) -= dt
    if timer < 1:
        timer = 8; frame(+0xde) += 1
        if frame > 13: frame = 0; whipping = 0
        if the enslaver is still valid:
            if frame == 6: sound 0x697c
            if frame == 7: tip.type = 0x23; Spark(tip)       // 0x23 is the whip; only frame 7 can convert robots
            else: tip.type = 0                               // Spark draws GetRandom(6) x3 (see the RNG list)
show or hide the whip with the enslaver
a = AddAngle(enslaver.rotY, 180); s = FastSin(a); c = FastCos(a)
for i in 0..8: d = (F[frame][i].h - F[frame][0].h) / 50
               segment[i].MoveTo(x + d·s, (y - (F[frame][i].v - F[frame][0].v) / 50) + 5, z + d·c)
tip.BuildCollisionBox()
```

`StartWhip` sets `whipping = 1` and `timer = 0`, so the first frame advances at once. A swing runs frames 1 to 13, 8 ticks each, and only frame 7 is dangerous, for 8 ticks. `F` is the table at `0x100b41b8`, 14 frames of nine `(h, v)` shorts:

| Frame | Points 0-8 |
| --- | --- |
| 0 | (−37,−63) (−68,−89) (−121,−103) (−164,−63) (−159,−12) (−132,28) (−113,73) (−137,112) (−172,145) |
| 1 | (−9,−63) (−5,−94) (−28,−121) (−73,−118) (−114,−84) (−131,−48) (−122,4) (−105,46) (−119,92) |
| 2 | (23,−68) (28,−97) (17,−126) (−28,−133) (−77,−117) (−101,−88) (−109,−40) (−96,−6) (−96,40) |
| 3 | (64,−44) (72,−66) (71,−88) (54,−110) (21,−127) (−22,−130) (−67,−121) (−91,−107) (−116,−88) |
| 4 | (69,23) (84,3) (91,−25) (90,−52) (83,−72) (66,−96) (39,−115) (12,−129) (−21,−133) |
| 5 | (36,59) (52,49) (67,38) (81,16) (87,−7) (92,−39) (83,−69) (69,−87) (52,−105) |
| 6 | (0,77) (25,77) (54,71) (74,54) (92,39) (113,17) (135,−3) (163,−15) (190,−19) |
| 7 | (−3,76) (30,72) (55,64) (80,73) (101,83) (121,91) (147,96) (174,96) (195,88) |
| 8 | (−8,54) (15,49) (34,56) (55,70) (74,79) (94,86) (112,90) (133,92) (154,91) |
| 9 | (−47,45) (−43,24) (−20,25) (−3,36) (18,50) (34,65) (54,75) (74,84) (94,86) |
| 10 | (−76,23) (−82,−11) (−68,−40) (−45,−29) (−28,−10) (−18,13) (3,37) (24,56) (46,69) |
| 11 | (−60,37) (−80,29) (−107,31) (−124,7) (−106,−16) (−73,−19) (−40,−7) (−14,23) (11,45) |
| 12 | (−30,57) (−47,63) (−66,71) (−90,82) (−116,80) (−136,65) (−139,34) (−127,9) (−108,−10) |
| 13 | (−59,−10) (−79,−25) (−100,−8) (−76,33) (−62,77) (−72,109) (−102,133) (−132,143) (−173,145) |

On frame 7 the tip sits (195 − (−3)) / 50 = 3.96 units out along the enslaver's back-facing direction `rotY + 180`, at height `y + 5 − 0.24`. The arm segments are separate Things without the always-update flag, so the camera wake-up rule in [collisions.md](collisions.md) applies to them. The Thing that carries the `ArmController` lacks the flag too, so the arm and whip only update while the camera's box keeps the arm Thing awake ([collisions.md](collisions.md)). The camera box is ±100 units, so this matters only on boards larger than the box or when the camera looks away.

## Bullets damage enemy robots

`PieceSprite::Bullet_Piece` @ `0x10089b90`: when the bullet's shooter is still valid and has a different owner from the robot hit, the robot takes `ApplyDamage(-shooter.weapons)`. A destroyed robot plays its destroy sound and is deleted. The bullet then gets state 0x452 and distance timer 0.

### Firing takes a pooled bullet and lifts it by the speed

`BulletSprite::FireBullet` @ `0x1008e2c0` takes the last bullet on the free list (`r2+0x6710`) and calls `UseThing(1)` on it. It sets the bullet's `+0x14 = 10`, `+0x114 = 0`, and `+0x132 = 0`. It copies the shooter's position, then calls `MoveBy(0, speed, 0)` in the bullet's own frame, so the speed argument becomes a y offset. The bullet still has its rotation from its last use at that point, but a pure y offset ignores yaw, so the bullet rises by exactly `speed` while its x and z rotations are 0 (see gridz-reference.md, Moves in a Thing's own frame). It then copies the shooter's `+0x44..4c`, `+0x70..78`, and `+0xfe..106`, stores the shooter at `+0x134` and its id at `+0x138`, sets `+0x26 = 1`, and sends state 0x44d. Builder4 (`CheckFiring` @ `0x100697d0`) fires with speed 1.0 in bursts of 2, rearms its timer to 60, and plays sound 0x698a.

The two other fire functions take a bullet from the same list in the same way and set the same fields, shooter, and id:

- `FireObject(shooter, x, y, z, state)` @ `0x1008ee20` copies the shooter's position, velocity, rotation, and `+0xfe..106` **first**, then calls `MoveBy(x, y, z)` in the bullet's frame, which is now the shooter's frame. Then it sends `state`. Striker4 uses it with (0, 3, −0.2) and state 0x456.
- `FirePartInDirection(shooter, speed, angle)` @ `0x1008ec60` copies the shooter's position, calls `MoveBy(0, speed, 0)` in the bullet's stale frame like `FireBullet`, copies the shooter's velocity, rotation, and `+0xfe..106`, then sets the bullet's rotY (`+0x74`) to `angle` and sends state 0x455. The Boomer uses it.

`BulletController::RecycleBullet` @ `0x1006a870` clears the controller's `+0x13`, calls the bullet's slot 0x84, sets its type to 0x10, sends state 0x44c, and calls `UseThing(0)`.

### Each frame counts the distance timer down

`BulletController::PrivateChange` @ `0x1006a170` subtracts `dt` from the timer at `+0x76`. It recycles the bullet (`DoMethod` slot 0x40, which resets the timer to 45) when any of these hold:

- the bullet is out of the scene and `+0x79` is clear
- it left the map (the timer is set to −1 first)
- the timer is below 0
- its y is at or below 0.0

Otherwise it calls `SetVisible(1)`.

### State methods scatter shots by ±0.15 units

`BulletController::DoMethod` @ `0x1006a330` handles methods 700 to 712. All `MoveBy` and `ImpetusBy` calls below use the bullet's own frame except 0x2c4, which uses the world frame. Ghidra drops this frame flag (`r7`), so read it from the disassembly.

| Method | Effect |
| --- | --- |
| 0x2bd (701) | `r1 = GetRandomFromSeed(31, +0x72)`, `r2 = GetRandomFromSeed(31, +0x72)`, then `MoveBy(0.01·(r1−15), 0.01·(r2−15) + 0.2, −0.6)`, `ImpetusBy(0, 0, −0.25)`, `BuildCollisionBox` |
| 0x2c6 (710) | the same two draws, then `RotateTo(rx, AddAngle(rotY, 180), rz)`, then the same `MoveBy` and `ImpetusBy` |
| 0x2c4 (708) | `MoveBy(0, 1.0, 0)` in world space |
| 0x2be (702) | `ImpetusTo(0, −0.05, 0)`, then type 0x15 |
| 0x2c8 (712), argument n ≠ 0 | `ImpetusBy(0, 0, −0.001·n)` |

The constants come from the table at `0x100a4518`: 0.0, 0.01, 0.2, −0.6, −0.25, 0.001, 180, 0.025, −0.07, 0.37, −0.04, 0.6, −0.0625, 1.0, −0.0125, −0.1, −0.05. The draws come from the bullet's own seed (gridz-reference.md, Seeding), so they leave the global stream alone.

## Robots consume the global RNG in these places

| Where | Call | When |
| --- | --- | --- |
| `MakeRobot` | `GetRandom(360)` | every robot except the home robot |
| `DoMethod` 0x7d9 | `GetRandom(20)` | each entry to Stbl 1003 (state 0x83c) |
| `FindClearDirection`, Builder3 forward and backward | `GetRandom(20)` | each success, after the 0x7d9 draw |
| `TurnToBestDirection` | (0x7d9 draw only) | blocked branch sends 0x83c |
| `DoRandomMove` | `GetRandom(2)` | all three directions blocked |
| `DoRandomMove` | toolbox `Random()` | each time `tRand` expires |
| `PlayGuideStartSound`, `PlayGuideEndSound` | `GetRandom(10)` | called only from `UIPGSelector::StartDrag` / `EndDrag` (the player starting and ending a drag on a builder, striker, or hacker), and only when the sound system exists (`0x100b7724 != 0`) |
| `Whip_Piece` collision | `GetRandom(10)` | player 1's whip converts an enemy robot (offline) |
| `TrailSprite::Fire` @ `0x100875b0` | `GetRandom(6)` ×3 | a robot on an enemy tile (`CheckTileOwner`, robot and tower), and each post of a losing player (`Board::RemovePlayer`) |
| `TrailSprite::Spark` @ `0x10088460` | `GetRandom(6)` ×3 | Boomer boom, whip frame 7, `Board::DestroyPost`, `ExplodePiece` |
| `TrailSprite::ThrowSpark(Thing)` @ `0x10087cf0` | `GetRandom(6)` ×3, then `GetRandom(41)` ×2 | `ExplodePiece` |
| `TrailSprite::ThrowPart` @ `0x10087fb0` | `GetRandom(6)` ×3, `GetRandom(16)`, `GetRandom(41)`, `GetRandom(21)`, `GetRandom(41)`, `GetRandom(6)` | `ExplodePiece` |

### Trail effects draw from the global stream

`PieceSprite::ExplodePiece` @ `0x1008a5e0` (slot 0x90) runs `Spark`, `ThrowSpark` three times, then `ThrowPart` three times, so **every explosion draws 42 values**. A destroyed robot explodes in the strike, bullet, and flail paths. The draws in each effect come in this order:

- **Scatter (all four):** `rx, ry, rz = GetRandom(6)` ×3. The trail follows the Thing at offset `(f32(0.1·rx), fmadds(0.1, ry, 2.0), f32(0.1·rz))`, starting at position + offset (three `fadds`).
- **Fire and Spark:** `ImpetusTo(0, 0, 0)` (world), ticks 0, no gravity, then state 0x6a4. Spark also sets transfer mode 0x24.
- **ThrowSpark:** ticks 16, no gravity, then `a, b = GetRandom(41)` ×2 and `ImpetusTo(0.0025·(a−20), 0, 0.0025·(b−20))` (world), state 0x6a6.
- **ThrowPart:** ticks `4 + GetRandom(16)`, gravity on, then `a = GetRandom(41)`, `b = GetRandom(21)`, `d = GetRandom(41)`, `ImpetusTo(0.003·(a−20), 0.003·(b+30), 0.003·(d−20))` (world), then state `0x6a7 + GetRandom(6)`.

The constants come from the table at `0x100a49d8`. `FloatUp` and `ThrowSpark(RwV3d)` @ `0x100882c0` (used by `RequestPost` and `Board::SuckEnergyFromPosts`) do not draw.

**An empty pool skips the effect and its draws.** Each effect takes the last trail from the pool collection (`0x100b8ac4`) and does nothing at all when the collection is empty. `PopulateLevel1` calls `BuildTrails(0x40)` @ `0x1002a290`, which builds one trail and then 64 more, so the pool holds **65 trails**. `PrivateClearGame` disposes it. A trail goes back to the pool when its script ends (`TrailController::DoMethod` 700). So when more than 65 trails are alive at once, later effects draw nothing.

**Sound settings can change the random stream.** If the sound system object (`0x100b7724`) is absent, the guide-sound draws do not happen. The emulator harness found it present from the first frame under Mac OS 9.2.2, even with no audio device, so the draws happen. `PlayGuideEndSound` also checks `IsSoundFinished`, but that is always true: with the sound system's `+0x12` and `+0x14` flags both set (the harness reads 1 and 1), it calls `IsThisSoundFXFinished` @ `0x10012750`, which is `li r3, 1; blr`. So the end sound draws `GetRandom(10)` whenever the start sound stored a voice id (`+0x16a != 0`), and the draws do not depend on real playback timing. The harness read the prefs as sound on (`+0x230` = 1), music mode 2, effect volume 4. Bullet scatter uses per-bullet seeds and leaves the global stream alone. No other robot or weapon code calls the RNG.
