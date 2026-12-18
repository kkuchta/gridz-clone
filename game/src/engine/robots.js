// Robot controllers, transcribed from docs/decompile/robots.md and collisions.md.
//
// Exact as documented: the frame step, the state tables, obstacle sectors, FindClearDirection,
// DoRandomMove, the forward/turn/backward moves, HomeIn, TurnToBestDirection, both board scans,
// targets, boredom (which turns relative to the camera heading), guiding, hacking, pushes, and
// motion limits. The state tables and animation lists run from the original's Control scripts
// (scripts.js). Every level-specific subclass is ported: Builder3, Builder4, Builder5, the Boomer,
// Striker4, the Enslaver, Hacker2 (L2 and L4), and Hacker5.
import { Thing, Controller, BOX, fastSin, fastCos } from './thing.js';
import { fmadds } from '../../../re/reference/gridz.mjs';
import { world2Tile } from './board.js';
import { SIZE } from './heap.js';
import { ROBOT_SCRIPTS } from './scripts.js';
import { fireBullet, fireObject, firePartInDirection } from './bullets.js';
import { T, SND, isBuilder, isStriker, isHacker, isRobot, robotLevel } from './constants.js';

const f32 = Math.fround;
const PROBE = 3.0;       // 0.5 * world-per-tile
const WPT = 6.0;

// AddAngle @ 0x10013990: f32(a+b) wrapped into [0, 360) with fused multiply-adds.
export function addAngle(a, b) {
  const s = f32(a + b);
  if (s < 0) return fmadds(360, f32(1 - Math.trunc(f32(s / 360))), s);
  if (s >= 360) return fmadds(-360, Math.trunc(f32(s / 360)), s); // fnmsubs
  return s;
}
export { fastSin, fastCos }; // FastSinDegrees, FastCosDegrees (thing.js)

// AngleToTarget @ 0x10013d00
export function angleToTarget(from, to) {
  const dx = f32(to[0] - from[0]), dz = f32(to[2] - from[2]);
  if (dz === 0) return dx > 0 ? 0 : 180;
  const a = addAngle(f32(f32(Math.atan(f32(dx / dz))) * f32(57.29578)), 0); // 0x42652ee1 at 0x100a3374
  return dz > 0 ? addAngle(a, 180) : a; // a negative a wraps to f32(360 + a) first, dropping low bits
}
// GetDistanceTo @ 0x10013bb0: fused single-precision sums; with dy != 0 the last add is a double fadd.
export function distance(a, b) {
  const dx = f32(b[0] - a[0]), dy = f32(b[1] - a[1]), dz = f32(b[2] - a[2]);
  const s = dy === 0 ? fmadds(dx, dx, f32(dz * dz)) : fmadds(dx, dx, f32(dy * dy)) + f32(dz * dz);
  return f32(Math.sqrt(s));
}
const wrap180 = r => (r >= 180 ? f32(r - 360) : r);

// SetRobotStats @ 0x1003b540
const GEARS = [0.3, 0.4, 0.5, 0.6, 0.7];
const POW2 = [2, 4, 8, 16, 32];
const HACKER_WEAPONS = [4, 6, 8, 10, 12];
export function robotStats(type) {
  if (type === T.HOME) return { gears: 0, weapons: 8, armor: 32 };
  const l = robotLevel(type) - 1;
  return { gears: f32(GEARS[l]), weapons: isHacker(type) ? HACKER_WEAPONS[l] : POW2[l], armor: POW2[l] };
}

export class Robot extends Thing {
  constructor(type, owner, pos) {
    super(type, owner, pos, BOX.piece);
    const s = robotStats(type);
    this.mass = 1;                 // +0xe4, never changed
    this.limMin = [0, 0]; this.limMax = [0, 0]; // Sprite_gdc limits (x, z), set by resetLimits
    this.gears = s.gears; this.weapons = s.weapons; this.armor = s.armor; this.maxArmor = s.armor;
  }
}

// SetRobotSounds @ 0x100429d0: GetRobotSelectSound reads +0x64a + 2*type, GetRobotCommandSound
// +0x67e + 2*type. Missing types store 0. The select id gates PlayGuideEndSound's draw.
const SELECT_SND = { 0x28: 28001, 0x29: 28002, 0x2a: 28003, 0x2b: 28004, 0x2d: 28006, 0x2e: 28007,
  0x30: 28009, 0x31: 28010, 0x32: 28011, 0x34: 28013, 0x35: 28014 };
const COMMAND_SND = { 0x29: 28022, 0x2a: 28023, 0x2c: 28025, 0x2d: 28026, 0x2e: 28027, 0x2f: 28028,
  0x30: 28029, 0x31: 28030, 0x33: 28032, 0x34: 28033, 0x35: 28034 };


// RobotWorkerController (builders), the base of every robot class.
export class WorkerController extends Controller {
  constructor(robot) {
    super();
    this.w = new Int16Array(12);           // +0xd2
    this.repel = new Float32Array(12);     // +0xea
    this.attract = new Float32Array(12);   // +0x11a
    this.clearObstacles();
    this.tAvoid = 0; this.tStop = 0; this.tBored = 900; this.tRand = 0; this.dir = 0;
    this.c4 = 0; this.c8 = f32(0.025); this.cc = 0; this.cd = 0;
    this.back = f32(0.1);                  // +0xce
    this.bored = 180;                      // +0xbc
    this.c0 = 0;                           // +0xc0
    this.minW = 20;                        // +0x168
    this.target = null; this.lock = 0; this.blacklist = null; this.targetDist = 0; // +0x7e, +0xae, +0xb0, +0x84
    // Control script (STR# 1014 order): every robot starts in Stbl 1007 on Alst 1000, step 0.
    this.script = robot && robot.type >= 0x28 && robot.type <= 0x36 ? ROBOT_SCRIPTS[robot.type - 0x28] : null;
    this.stbl = 1007; this.savedStbl = 1007;              // +0x3e, +0x68
    this.alst = 1000; this.idx = 0; this.repeat = 0;      // +0x1e, +0x20, +0x26
    this.nextStep = 0;                                    // +0x22
    this.savedAlst = 1000; this.savedIdx = 0;             // +0x6a, +0x6c
    this.priority = this.defaultPriority();
    this.saved = robot ? robot.pos.slice() : [0, 0, 0]; // +0x15c
    this.guideSound = 0;                   // +0x16a
    this.pushing = false; this.pushSpeed = 0; this.pushAngle = 0; this.pushDecel = 0; // +0x156..
    if (robot?.type === 0x2b) this.c8 = f32(0.035);
    if (robot?.type === 0x2c) this.c8 = f32(0.05);
  }
  defaultPriority() { return 0x85d; } // inferred: a bought builder builds

  // ---- frame step: RobotWorkerController::PrivateChange @ 0x10065230 ----
  privateChange(r, g) {
    if (g.dt === 0) return false;
    if (!(!this.pushing && this.checkTileOwner(r, g))) {
      this.preScan(r, g);
      this.scanBoard(r, g);
      this.tAvoid = (this.tAvoid - g.dt) << 16 >> 16;
      if (this.tAvoid < 1) { this.tAvoid = 0; this.checkState(r, g, 0x83b); }
      this.checkState(r, g, 0x837);
      if (r.alive) {
        this.applyPush(r, g);
        this.tStop = (this.tStop - g.dt) | 0;
        if (this.tStop < 1) { this.tStop = 0; this.checkState(r, g, 0x836); }
        this.tBored = (this.tBored - g.dt) | 0;
        if (this.tBored < 1) this.checkState(r, g, 0x82b);
        this.limitMotion(r, g);
      }
    }
    this.clearObstacles();
    return r.alive; // a destroyed robot is not added to the changed list
  }
  preScan(_r, _g) {}

  // CheckTileOwner @ 0x100663b0: a robot on another player's tile is destroyed.
  // CheckTileOwner @ 0x100663b0 compares only with 0 and the robot's owner, so a robot off the
  // map (GetTileOwner's 0xfe) or on a blocked tile is destroyed too.
  checkTileOwner(r, g) {
    const o = g.board.getTileOwnerAt(r.pos);
    if (o !== 0 && o !== r.owner) {
      g.fire(r); // no sound: the original only fires a trail and deletes the robot
      g.removeThing(r);
      return true;
    }
    return false;
  }

  // PieceSprite::ResetLimits @ 0x100898d0: the world limits.
  resetLimits(r, g) { const m = f32(g.board.N * WPT); r.limMin = [0, 0]; r.limMax = [m, m]; }

  // LimitMotion @ 0x10065530 with AdjustLimitsForCurrentTile @ 0x1008a8f0 (collisions.md).
  limitMotion(r, g) {
    const b = g.board, [tx, tz] = world2Tile(r.pos);
    if (b.getTileOwner(tx, tz) === r.owner) {
      const blocks = (x, z) => { const o = b.getTileOwner(x, z); return o !== r.owner && o !== 0; };
      const c0x = f32(tx * WPT), c0z = f32(tz * WPT), c1x = f32((tx + 1) * WPT), c1z = f32((tz + 1) * WPT);
      if (blocks(tx, tz - 1)) r.limMin[1] = Math.max(r.limMin[1], c0z);
      if (blocks(tx, tz + 1)) r.limMax[1] = Math.min(r.limMax[1], c1z);
      if (blocks(tx - 1, tz)) r.limMin[0] = Math.max(r.limMin[0], c0x);
      if (blocks(tx + 1, tz)) r.limMax[0] = Math.min(r.limMax[0], c1x);
    }
    const lo = r.limMin, hi = r.limMax;
    this.resetLimits(r, g);
    const p = r.pos.slice();
    if (r.min[0] < lo[0]) p[0] = f32(p[0] + f32(lo[0] - r.min[0]));
    if (r.max[0] > hi[0]) p[0] = f32(p[0] - f32(r.max[0] - hi[0]));
    if (r.min[2] < lo[1]) p[2] = f32(p[2] + f32(lo[1] - r.min[2]));
    if (r.max[2] > hi[1]) p[2] = f32(p[2] - f32(r.max[2] - hi[1]));
    const o = b.getTileOwnerAt(p);
    if (o === 0 || o === r.owner) r.pos = p;
    r.buildBox(g.world);
  }

  // IsPinned @ 0x100656f0: both limit extents under 2.0. A pinned robot's limits are reset.
  isPinned(r, g) {
    if (f32(r.limMax[0] - r.limMin[0]) < 2 && f32(r.limMax[1] - r.limMin[1]) < 2) { this.resetLimits(r, g); return true; }
    return false;
  }

  // StartPush @ 0x10067770
  startPush(r, speed, angle) {
    this.pushing = true; this.pushSpeed = f32(speed); this.pushAngle = f32(angle);
    this.pushDecel = f32(0.1 * r.mass);
    this.addObstacle(r, 0.5, addAngle(angle, 180), 50);
  }
  // ApplyPush @ 0x10067540: integer-truncated steps, then deceleration. The owner test reads the
  // destination tile (World2Tile on the moved position, 0x10067684), so a push off the board or onto
  // an enemy tile is dropped; Ghidra's decompile shows the current position instead.
  applyPush(r, g) {
    if (!this.pushing) return;
    const t = f32(g.dt);
    const s = fmadds(this.pushSpeed, t, f32(0.5 * f32(this.pushDecel * f32(g.dt * g.dt))));
    if (s > 0) {
      const p = [f32(r.pos[0] - Math.trunc(f32(s * fastSin(this.pushAngle)))), r.pos[1],
        f32(r.pos[2] - Math.trunc(f32(s * fastCos(this.pushAngle))))];
      const o = g.board.getTileOwnerAt(p);
      if (o === r.owner || o === 0) r.pos = p;
      else this.pushSpeed = 0;
    }
    this.pushSpeed = fmadds(-this.pushDecel, t, this.pushSpeed); // fnmsubs
    if (this.pushSpeed <= 0) { this.pushSpeed = 0; this.pushing = false; }
  }

  // RobotWorkerController::DoMethod @ 0x100657d0, falling back to Controller::DoMethod.
  doMethod(r, g, m, arg) {
    switch (m) {
      case 0x65: return this.checkState(r, g, arg << 16 >> 16);
      case 0x6a: return g.soundIfInScene(arg, r); // no random numbers
      case 0x6b: case 0x6c: this.savedStbl = this.stbl; this.savedAlst = this.alst; this.savedIdx = this.idx; return;
      case 0x1f5: return g.floatUp(r); // Builder 4's boredom puff
      case 0x7c7: return this.doTurnToDirection(r, g, arg !== 0);
      case 0x7c8: case 0x7c9: this.c0 = r.rot[1]; return this.stopAndSetTimer(r, arg);
      case 0x7d1: return this.stopAndSetTimer(r, arg);
      case 0x7d2: return this.endHack(r, g);
      case 0x7d3: return this.doNormalMove(r, g);
      case 0x7d4: this.tBored = 900; this.target = null; r.rot[1] = addAngle(r.rot[1], f32(10 * r.gears)); return; // spin
      case 0x7d5: this.target = null; return;
      case 0x7d6: return; // DoStandStill is empty
      case 0x7d7: return this.doDirectionMove(r, g);
      case 0x7d8: return this.c4 === 0 ? this.doForward(r, g) : this.cd === 0 ? this.doForwardTurn(r, g) : this.doBackwardTurn(r, g);
      case 0x7d9: this.tAvoid = 11 + g.rng.getRandom(20, 'robot 0x7d9'); return;
      case 0x7e4: return /** @type {any} */ (this).doHitPost?.(r, g);
      case 0x7e5: return this.setTargetPriority(r, g, arg);
    }
  }
  endHack(_r, _g) {} // Hacker2 and Hacker4 start their back-off here (not ported)

  stopAndSetTimer(r, arg) { this.tStop = arg ? arg : 120; r.vel = [0, 0, 0]; }

  setTargetPriority(r, g, id) { this.priority = id; }

  // ---- obstacles ----
  clearObstacles() { this.w.fill(0); this.repel.fill(999); this.attract.fill(999); }
  sector(rel) { return Math.trunc(Math.trunc(addAngle(rel, 15)) / 30); }
  // AddObstacle @ 0x100670f0; `angle` is a world bearing.
  addObstacle(r, dist, angle, weight) {
    const i = this.sector(addAngle(angle, -r.rot[1]));
    this.w[i] = (this.w[i] + weight) << 16 >> 16;
    if (weight < 0) this.repel[i] = Math.min(this.repel[i], dist);
    else this.attract[i] = Math.min(this.attract[i], dist);
  }

  // ---- probes ----
  isDirectionClear(r, g, dist, angle) {
    const a = addAngle(r.rot[1], angle);
    const x = f32(r.pos[0] - f32(dist * fastSin(a))), z = f32(r.pos[2] - f32(dist * fastCos(a)));
    if (x < 0 || z < 0) return false;
    const o = g.board.getTileOwnerAt([x, 0, z]);
    return o !== 0xfe && (o === 0 || o === r.owner);
  }
  // IsDirectionSafe @ 0x10067c70 takes a world angle, but DoForward, DoForwardTurn and the backward moves
  // pass 0, the turn amount, or 180, so their sector is taken against world north, not the heading.
  isDirectionSafe(r, dist, angle) { return dist <= this.repel[this.sector(addAngle(angle, -r.rot[1]))]; }
  isForwardClear(r, g, dist) {
    // IsForwardClear @ 0x10066520: the side probes reuse the forward distance (f31).
    if (this.isDirectionClear(r, g, dist, 0)) return true;
    const m30 = this.isDirectionClear(r, g, dist, -30), p30 = this.isDirectionClear(r, g, dist, 30);
    if (m30 !== p30) this.cc = m30 ? 1 : 0;
    else {
      const m60 = this.isDirectionClear(r, g, dist, -60), p60 = this.isDirectionClear(r, g, dist, 60);
      if (m60 !== p60) this.cc = m60 ? 1 : 0;
    }
    return false;
  }

  // ---- motion ----
  // The step constants are singles (lfs), so -0.15 is f32(-0.15), not the double (enslaver-2, pass 3).
  cmd(r, g, base) { return f32(f32(r.gears * f32(base)) * f32(g.dt)); }
  moveByZ(r, d) {
    const a = r.rot[1];
    r.pos[0] = f32(r.pos[0] + f32(d * fastSin(a)));
    r.pos[2] = f32(r.pos[2] + f32(d * fastCos(a)));
  }
  rotateByY(r, t) { r.rot[1] = addAngle(r.rot[1], t); }
  turn(r, dir) { this.rotateByY(r, f32(f32(10 * r.gears) * dir)); } // ignores dt

  // TurnToBestDirection @ 0x10067220 (slot 0x74): hackers, Striker4 and the Enslaver call it.
  turnToBestDirection(r, g) { // @ 0x10067220
    const ok = i => this.w[i] >= this.minW;
    let ahead = false;
    if (ok(0) && this.attract[0] < this.repel[0]) ahead = this.attract[0] <= PROBE || this.isForwardClear(r, g, PROBE);
    let found = false, best = 0, a = 30, dir = 0;
    for (let i = 1; i <= 6 && !found; i++) {
      const j = 12 - i;
      if (ok(i) && this.attract[i] <= this.repel[i]) { found = this.attract[i] <= PROBE || this.isDirectionClear(r, g, PROBE, a); dir = a; best = i; }
      if (ok(j) && this.attract[j] <= this.repel[j] && (!found || this.w[i] < this.w[j])) {
        found = this.attract[j] <= PROBE || this.isDirectionClear(r, g, PROBE, -a); dir = -a; best = j;
      }
      if (!found) a = addAngle(a, 30);
    }
    if (ahead && this.attract[0] <= this.attract[best]) { found = true; dir = 0; }
    if (found) {
      const turn = f32(dir * 0.25), d = this.cmd(r, g, -0.2);
      if (this.isDirectionClear(r, g, -d, turn)) { this.rotateByY(r, turn); this.moveByZ(r, d); }
      else { this.cc = turn <= 0 ? 1 : 0; this.cd = 0; this.checkState(r, g, 0x83c); }
    }
    return found;
  }

  doNormalMove(r, g) { // @ 0x10065a30
    if (!this.isPinned(r, g)) {
      if (!this.findClearDirection(r, g)) {
        if (this.priority === 0x85f) this.homeIn(r, g, this.saved, 0.5);
        else this.doRandomMove(r, g);
      }
    }
    this.tBored = 900;
  }

  findClearDirection(r, g) { // @ 0x10067d70
    let best = 10, found = false, firstFree = -1, a = 0, dir = 0;
    for (let i = 0; i < 12; i++) {
      if (firstFree === -1 && this.w[i] >= 0) firstFree = i;
      if (this.w[i] > best && this.attract[i] <= this.repel[i]) {
        if (this.attract[i] <= PROBE || this.isDirectionClear(r, g, PROBE, a)) { best = this.w[i]; found = true; dir = a; }
      }
      a = addAngle(a, 30);
    }
    if (!found && firstFree !== 0) { found = true; dir = 30 * firstFree; }
    if (found) {
      this.cd = 0;
      if (dir > 180) { this.c4 = f32(f32(dir - 360) * this.c8); this.cc = 1; this.checkState(r, g, 0x83c); this.doForwardTurn(r, g); }
      else if (dir <= 0) { this.c4 = 0; this.checkState(r, g, 0x83c); this.doForward(r, g); }
      else { this.c4 = f32(dir * this.c8); this.cc = 0; this.checkState(r, g, 0x83c); this.doForwardTurn(r, g); }
      this.tAvoid = 21 + g.rng.getRandom(20, 'FindClearDirection');
    }
    return found;
  }

  doForward(r, g) {
    const d = this.cmd(r, g, -0.2);
    if (this.isForwardClear(r, g, -d) && this.isDirectionSafe(r, -d, 0)) this.moveByZ(r, d);
    else { this.c4 = this.cc ? 1.5 : -1.5; this.cd = 0; }
  }
  doForwardTurn(r, g) {
    const t = f32(this.c4 * g.dt), d = this.cmd(r, g, -0.2);
    if (this.isDirectionClear(r, g, -d, t) && this.isDirectionSafe(r, -d, t)) { this.rotateByY(r, t); this.moveByZ(r, d); }
    else { this.c4 = -this.c4; this.cd = 1; }
  }
  doBackwardTurn(r, g) {
    const t = f32(this.c4 * g.dt), d = this.cmd(r, g, this.back);
    if (this.isDirectionClear(r, g, d, 180) && this.isDirectionSafe(r, d, 180)) { this.moveByZ(r, d); this.rotateByY(r, t); }
    else { this.c4 = -this.c4; this.cd = 0; }
  }

  doRandomMove(r, g) { // @ 0x10065ba0
    if (this.tRand > 72 || !this.isForwardClear(r, g, PROBE)) {
      if (this.isDirectionClear(r, g, PROBE, 30)) { this.dir = 1; this.tRand = 12; }
      else if (this.isDirectionClear(r, g, PROBE, -30)) { this.dir = -1; this.tRand = 12; }
      else { this.tRand = 72; this.dir = g.rng.getRandom(2, 'DoRandomMove') === 0 ? -1 : 1; }
    }
    this.tRand = (this.tRand - g.dt) | 0;
    if (this.tRand < 1) {
      this.tRand = 12;
      if (this.dir === 0) this.dir = g.rng.random('DoRandomMove dir') < 0 ? 1 : -1;
      else if (g.rng.random(this.dir < 0 ? 'DoRandomMove stop left' : 'DoRandomMove stop right') < 0) this.dir = 0;
    }
    r.prior = r.pos.slice();
    let d;
    if (this.dir === 0) { d = this.cmd(r, g, -0.2); if (this.isForwardClear(r, g, -d)) this.moveByZ(r, d); }
    else if (this.tRand <= 12) { this.turn(r, this.dir); d = this.cmd(r, g, -0.15); if (this.isForwardClear(r, g, -d)) this.moveByZ(r, d); }
    else { this.turn(r, -this.dir); d = this.cmd(r, g, 0.1); if (this.isDirectionClear(r, g, d, 180)) this.moveByZ(r, d); }
  }

  homeIn(r, g, target, stopDist) { // @ 0x10066160
    const rel = wrap180(addAngle(angleToTarget(r.pos, target), -r.rot[1]));
    this.rotateByY(r, f32(rel * 0.25));
    if (stopDist < 0 || distance(r.pos, target) > stopDist) {
      const d = this.cmd(r, g, -0.2);
      if (this.isForwardClear(r, g, -d)) this.moveByZ(r, d);
      return false;
    }
    r.vel = [0, 0, 0];
    return true;
  }

  // HomeIn(Thing, dist) @ 0x10065460 runs CheckTarget again first, so a chasing robot's lock counts
  // down twice per pass, and the target can drop here without a move.
  homeInTarget(r, g, stopDist) {
    this.checkTarget(r, g);
    return this.target ? this.homeIn(r, g, this.target.pos, stopDist) : false;
  }

  // DoTurnToDirection @ 0x100669a0: turns relative to the camera heading.
  doTurnToDirection(r, g, back) {
    const target = addAngle(back ? this.c0 : this.bored, g.cam);
    const rel = wrap180(addAngle(target, -r.rot[1]));
    this.rotateByY(r, f32(f32(rel * f32(g.dt)) * f32(0.0556)));
    const m = addAngle(target, -r.rot[1]);
    if (m < 10 || m > 350) {
      if (back) { this.tBored = 900; this.checkState(r, g, 0x82d); }
      else this.checkState(r, g, 0x82c);
    }
  }

  // ---- guiding by the player ----
  // GuideRobot @ 0x10065fa0 plays no sound: UIPGSelector's StartDrag and EndDrag do.
  guide(r, g, angle, ticks) {
    this.tStop = ticks | 0;
    r.rot[1] = addAngle(angle, 0);
    r.vel = [0, 0, 0];
    this.checkState(r, g, 0x838);
  }
  doDirectionMove(r, g) {
    if (this.tStop > 1) {
      this.target = null;
      const d = this.cmd(r, g, -0.2);
      if (this.isForwardClear(r, g, -d)) this.moveByZ(r, d);
    }
    if (this.tStop > 0) this.tBored = 900;
  }
  // PlayGuideStartSound @ 0x10066b70 and PlayGuideEndSound @ 0x10066c60, played only by
  // UIPGSelector::StartDrag (0x10074ca4) and EndDrag (0x100749fc). Their gate is the SoundSystem
  // pointer, which always exists, so they draw whatever the sound preference says.
  // IsSoundFinished (IsThisSoundFXFinished @ 0x10012750) always answers true.
  playGuideStartSound(r, g) {
    if (g.rng.getRandom(10, 'PlayGuideStartSound') < 3) {
      this.guideSound = SELECT_SND[r.type] ?? 0;
      if (this.guideSound) g.sound(this.guideSound, r);
    }
  }
  playGuideEndSound(r, g) {
    if (!this.guideSound) return;
    if (g.rng.getRandom(10, 'PlayGuideEndSound') < 3 && COMMAND_SND[r.type]) g.sound(COMMAND_SND[r.type], r);
    this.guideSound = 0;
  }

  // ---- targets ----
  // SetTarget @ 0x10067b90: null drops the target (the lock and blacklist stay); the blacklisted Thing only counts down its blacklisting; any other
  // Thing, the current target too, becomes the target with a fresh 300-tick lock.
  setTarget(t, g) {
    if (!t) { this.target = null; return; }
    if (t.addr === this.blacklist) { // compared by address (heap.js)
      this.lock = (this.lock + g.dt) << 16 >> 16;
      if (this.lock > 0) { this.lock = 0; this.blacklist = null; }
      return;
    }
    this.target = t; this.lock = 300; this.blacklist = null;
  }
  // CheckTarget @ 0x100678e0: a live target counts down its lock even when it has become an ally;
  // at 0 it is dropped and blacklisted for 120 ticks.
  checkTarget(r, g) {
    const t = this.target;
    if (!t) return;
    let ok = t.alive;
    if (ok) {
      if (t.owner === r.owner) ok = false;
      this.lock = (this.lock - g.dt) << 16 >> 16;
      if (this.lock < 1) { this.lock = -120; ok = false; this.blacklist = t.addr; }
    }
    if (!ok) this.target = null;
  }
  // FollowController::PossibleTarget @ 0x10076bc0: with no target, take this one; otherwise take
  // it if it is nearer than the target was when it was last set (+0x84), not than it is now. So
  // a robot closing on its target sets it again every pass, which renews the lock.
  offer(r, g, t) {
    if (this.target && !this.target.alive) this.target = null; // FollowController::CheckTarget
    const d = distance(r.pos, t.pos);
    if (!this.target || d < this.targetDist) { this.setTarget(t, g); this.targetDist = d; }
  }

  // Sensor contacts: PossibleTarget -> AddObstacleThing. Spread adds the weight at +-30 too.
  contactWeight(r, o) {
    if (o.owner === r.owner) return -25;
    const k = robotLevel(o.type);
    if (isBuilder(o.type)) return -20 * k;
    if (isStriker(o.type)) return -40 * k;
    if (isHacker(o.type)) return 5 * k;
    return 0;
  }
  spread() { return true; }
  possibleTarget(r, o, g) {
    if (!isRobot(o.type)) return;
    const wgt = this.contactWeight(r, o);
    if (!wgt) return;
    const d = distance(r.pos, o.pos), a = angleToTarget(r.pos, o.pos);
    this.addObstacle(r, d, a, wgt);
    // The ±30° copies weigh half (srawi 1, so -25 becomes -13): AddObstacleThing @ 0x10067040
    // for workers and @ 0x100728d0 for breakers.
    if (this.spread()) { const half = wgt >> 1; this.addObstacle(r, d, addAngle(a, 30), half); this.addObstacle(r, d, addAngle(a, -30), half); }
    this.afterContact(r, o, g, wgt);
  }
  afterContact(_r, _o, _g, _wgt) {}

  // ScanBoardBuilder @ 0x10082fe0 over the robot's own post cells within +-8 cells.
  scanBoard(r, g) {
    const [planted, damaged] = this.priority === 0x85d ? [2, 1] : [1, 2];
    const b = g.board, [tx, ty] = world2Tile(r.pos);
    const lo = v => Math.max(0, v * 2 - 8), hi = v => Math.min(b.stride - 1, v * 2 + 8);
    for (let cy = lo(ty); cy <= hi(ty); cy += 2) {
      for (let cx = lo(tx); cx <= hi(tx); cx += 2) {
        const i = b.idx(cx, cy);
        if (b.owner[i] !== r.owner) continue;
        const f = b.flags[i];
        const w = f & 4 ? damaged : f & 2 ? planted : f & 1 ? f32(0.1) : 0;
        const p = b.thing[i] ? b.thing[i].pos : [cx * 3, 0, cy * 3];
        const d = distance(r.pos, p);
        if (f32(16 - d) > 0) this.addObstacle(r, d, angleToTarget(r.pos, p), Math.trunc(f32(w * f32(16 - d))));
      }
    }
  }
}

// AttackerRobotController (strikers).
export class AttackerController extends WorkerController {
  constructor(robot) {
    super(robot); this.cooldown = 0; this.bored = robot?.type === 0x2f ? 210 : 150; this.guard = null;
    this.patrol = [0, 0, 0]; this.patrolOut = false; // +0x180, +0x18c
  }
  defaultPriority() { return 0x867; }
  spread() { return false; }
  preScan(r, g) { this.checkTileObstacles(r, g); }
  scanBoard() {} // ScanBoard @ 0x10071ba0 is empty: strikers ignore posts
  privateChange(r, g) { this.cooldown -= g.dt; return super.privateChange(r, g); }
  canAttack() { if (this.cooldown > 0) return false; this.cooldown = 30; return true; }

  contactWeight(r, o) {
    if (o.owner === r.owner) return -25;
    const k = robotLevel(o.type);
    if (isBuilder(o.type)) return 10 * k;
    if (isStriker(o.type)) return robotLevel(r.type) >= k ? 20 * k : -20 * k;
    if (isHacker(o.type)) return 40 * k;
    return 0;
  }
  afterContact(r, o, g, wgt) {
    if (wgt > 0 && this.tStop > 4) this.tStop = 4;
    if (o.owner === r.owner) {
      if (this.priority === 0x868 && !this.guard && !isStriker(o.type) && o.type !== T.HOME) this.guard = o;
      return;
    }
    if (this.priority === 0x86a && isStriker(o.type) && robotLevel(o.type) >= robotLevel(r.type)) return;
    if (this.priority === 0x86b && !isHacker(o.type)) return;
    if (o.type === T.HOME) return;
    this.offer(r, g, o);
  }

  // CheckTileObstacles @ 0x10071ec0: unowned neighbour tiles attract.
  checkTileObstacles(r, g) {
    const [tx, ty] = world2Tile(r.pos);
    for (const [dx, dy, a] of [[-1, 0, 90], [1, 0, 270], [0, -1, 0], [0, 1, 180]]) {
      if (g.board.getTileOwner(tx + dx, ty + dy) === 0) this.addObstacle(r, WPT, a, this.minW + 5);
    }
  }

  // SetTargetPriority @ 0x10071840. Patrol (0x869) saves the robot's position (+0x15c) and heads
  // for the furthest of its own posts within 4 tiles (+0x180, +0x18c set), or holds its spot
  // (0x86c) when it has none. Guard (0x868) for player 1 takes the selector's next selected robot
  // that is not a striker (GetNextSelection(1, 1) at 0x100718c4), or none; the guarded robot
  // otherwise comes from PossibleTarget.
  setTargetPriority(r, g, id) {
    this.priority = id;
    if (id === 0x867 || id === 0x869 || id === 0x86c) this.guard = null;
    if (id === 0x868 && r.owner === 1 && g.cursor) this.guard = g.cursor.controller.getNextSelection(true, 1);
    if (id === 0x86c || id === 0x869) this.saved = r.pos.slice();
    if (id === 0x869) {
      const post = g.board.findFurthestPost(r, true, null);
      if (!post) this.priority = 0x86c;
      else { this.patrol = post.pos.slice(); this.patrolOut = true; }
    }
  }

  // DoNormalMove's last resort (0x100711e0, Enslaver 0x1006c6d0, Striker 4 0x1006d4c0): a patrol
  // walks to within 0.7 of its far point or its saved one and turns back; a hold walks back to
  // within 0.5 of its saved spot; anything else moves at random.
  commandMove(r, g) {
    if (this.priority === 0x869) { if (this.homeIn(r, g, this.patrolOut ? this.patrol : this.saved, 0.7)) this.patrolOut = !this.patrolOut; }
    else if (this.priority === 0x86c) this.homeIn(r, g, this.saved, 0.5);
    else this.doRandomMove(r, g);
  }

  // GuideRobot @ 0x10071c40: a patrolling robot steered for more than a tick patrols from where it
  // is to the point its speed times the ticks ahead, along its heading before the turn.
  guide(r, g, angle, ticks) {
    if (ticks > 1 && this.priority === 0x869) {
      this.saved = r.pos.slice();
      const d = f32(r.gears * ticks), a = r.rot[1];
      this.patrol = [f32(this.saved[0] - Math.trunc(d * fastSin(a))), 0, f32(this.saved[2] - Math.trunc(d * fastCos(a)))];
      this.patrolOut = true;
    }
    super.guide(r, g, angle, ticks);
  }

  doNormalMove(r, g) { // @ 0x100711e0
    r.vel = [0, 0, 0];
    if (this.isPinned(r, g)) return;
    this.tBored = 900;
    this.checkTarget(r, g);
    if (this.target) this.homeInTarget(r, g, 0);
    else if (this.guard?.alive) this.homeIn(r, g, this.guard.pos, WPT);
    else if (this.findClearDirection(r, g)) { /* moved */ }
    else this.commandMove(r, g);
  }
}

// EnslaverRobotController (striker level 5): the attacker's move with a chase distance of 4.5,
// a whip check, and slot 0x74 where the attacker tries FindClearDirection; for strikers that slot
// returns false, so an Enslaver with nothing to chase never searches for a clear direction
// (robots.md "Strikers chase targets").
export class EnslaverController extends AttackerController {
  constructor(robot) { super(robot); this.whipTimer = 0; this.arm = null; } // +0x19e, +0x192
  // MakeRobot's case 0x31, after the sensor: Maker::Make allocates the arm Thing, then its
  // ArmController, whose constructor runs MakeWhip and lists the nine whip pieces; only then does
  // Thing::Init @ 0x10000300 list the arm. So the pieces take the next nine slots and the arm the
  // one after (enslaver-2's draw order: all eight Enslavers list robot, sensor, whip, arm).
  attachArm(r, g) {
    const arm = new Thing(ARM_TYPE, r.owner, [r.pos[0], 0, r.pos[2]]);
    arm.pieceSprite = true;
    g.allocate(arm, SIZE.arm, SIZE.armController); // then MakeWhip @ 0x1007afe0 allocates the pieces
    const c = new ArmController(r);
    arm.controller = c;
    c.makeWhip(arm, g);
    g.world.add(arm);
    arm.buildBox(g.world);
    c.setOwner(r.owner);
    this.arm = c;
  }
  doNormalMove(r, g) { // @ 0x1006c6d0
    r.vel = [0, 0, 0];
    if (this.isPinned(r, g)) return;
    this.tBored = 900;
    this.checkTarget(r, g);
    this.checkWhipping(r, g);
    if (this.target) this.homeInTarget(r, g, 4.5);
    else if (this.guard?.alive) this.homeIn(r, g, this.guard.pos, WPT);
    // Slot 0x74 here is the attacker's TurnToBestDirection, which returns false.
    else this.commandMove(r, g);
  }
  // CheckWhipping @ 0x1006c8d0: the timer counts down by dt every call. Once it is below 1, swing
  // if something attractive lies within 1.5 · 6 = 9 ahead and reset it to 60, else hold it at 0.
  checkWhipping(r, g) {
    this.whipTimer = (this.whipTimer - g.dt) | 0;
    if (this.whipTimer >= 1) return;
    if (this.w[0] > 0 && this.attract[0] <= 9) { this.arm?.startWhip(); this.whipTimer = 60; }
    else this.whipTimer = 0;
  }
}

// The arm and whip pieces are PieceSprites (Maker class 0x9f), type 0x11 until the tip is
// retyped. MakeWhipPulse gives each piece a plain Controller (class 6).
const ARM_TYPE = 0x11;
// ArmController::PrivateChange's table F @ 0x100b41b8: 14 frames of nine (h, v) points.
const WHIP_F = [
  [[-37, -63], [-68, -89], [-121, -103], [-164, -63], [-159, -12], [-132, 28], [-113, 73], [-137, 112], [-172, 145]],
  [[-9, -63], [-5, -94], [-28, -121], [-73, -118], [-114, -84], [-131, -48], [-122, 4], [-105, 46], [-119, 92]],
  [[23, -68], [28, -97], [17, -126], [-28, -133], [-77, -117], [-101, -88], [-109, -40], [-96, -6], [-96, 40]],
  [[64, -44], [72, -66], [71, -88], [54, -110], [21, -127], [-22, -130], [-67, -121], [-91, -107], [-116, -88]],
  [[69, 23], [84, 3], [91, -25], [90, -52], [83, -72], [66, -96], [39, -115], [12, -129], [-21, -133]],
  [[36, 59], [52, 49], [67, 38], [81, 16], [87, -7], [92, -39], [83, -69], [69, -87], [52, -105]],
  [[0, 77], [25, 77], [54, 71], [74, 54], [92, 39], [113, 17], [135, -3], [163, -15], [190, -19]],
  [[-3, 76], [30, 72], [55, 64], [80, 73], [101, 83], [121, 91], [147, 96], [174, 96], [195, 88]],
  [[-8, 54], [15, 49], [34, 56], [55, 70], [74, 79], [94, 86], [112, 90], [133, 92], [154, 91]],
  [[-47, 45], [-43, 24], [-20, 25], [-3, 36], [18, 50], [34, 65], [54, 75], [74, 84], [94, 86]],
  [[-76, 23], [-82, -11], [-68, -40], [-45, -29], [-28, -10], [-18, 13], [3, 37], [24, 56], [46, 69]],
  [[-60, 37], [-80, 29], [-107, 31], [-124, 7], [-106, -16], [-73, -19], [-40, -7], [-14, 23], [11, 45]],
  [[-30, 57], [-47, 63], [-66, 71], [-90, 82], [-116, 80], [-136, 65], [-139, 34], [-127, 9], [-108, -10]],
  [[-59, -10], [-79, -25], [-100, -8], [-76, 33], [-62, 77], [-72, 109], [-102, 133], [-132, 143], [-173, 145]],
];
// MakeRobot's SetFollowDistance for the arm (table 0x100a4160 +0x4c, +0x50, +0x48), applied in
// the Enslaver's frame (RotateAroundTarget).
const ARM_OFFSET = [-2.65, -1.35, -1.0].map(f32);

// ArmController @ 0x1007aa10, a FollowController on its Enslaver that swings the nine-piece whip
// (robots.md "The Enslaver's whip is a nine-segment chain"). The arm Thing lacks the
// always-update flag, so it only runs while the camera keeps it awake.
export class ArmController extends Controller {
  constructor(target) {
    super();
    this.target = target;     // +0x7e
    this.pieces = [];         // +0xa6, the nine whip pieces; the last (+0xc6) is the tip
    this.whipping = false;    // +0xdc
    this.frame = 0;           // +0xde
    this.timer = 0;           // +0xe0
    this.owner = -1;          // +0xe4
  }
  get tip() { return this.pieces[8]; }
  // MakeWhip @ 0x1007afe0: nine pieces; the tip's box is ±(2, 3, 2) and it always rebuilds.
  makeWhip(arm, g) {
    for (let i = 0; i < 9; i++) {
      const p = new Thing(ARM_TYPE, 1, arm.pos.slice(), i === 8 ? [[-2, -3, -2], [2, 3, 2]] : undefined);
      g.allocate(p, SIZE.piece, SIZE.controller);
      p.controller = new Controller();
      p.pieceSprite = true;
      g.world.add(p);
      p.buildBox(g.world);
      this.pieces.push(p);
    }
    this.tip.force = true; // SetAlwaysChanges
  }
  setOwner(o) { this.owner = o; for (const p of this.pieces) if (p.alive) p.owner = o; } // @ 0x1007b100
  startWhip() { this.whipping = true; this.timer = 0; } // @ 0x1007b2a0
  disposeWhip(g) { for (const p of this.pieces) { g.deallocate(p); g.world.remove(p); } this.pieces = []; } // @ 0x1007b1b0
  privateChange(arm, g) { // @ 0x1007ab80
    // FollowController::PrivateChange: face the Enslaver and sit at the offset in its frame.
    const t = this.target?.alive ? this.target : null;
    if (t) {
      arm.rot = t.rot.slice();
      const a = t.rot[1], s = fastSin(a), c = fastCos(a), [ox, oy, oz] = ARM_OFFSET;
      arm.pos = [f32(t.pos[0] + f32(f32(ox * c) + f32(oz * s))), f32(t.pos[1] + oy), f32(t.pos[2] + f32(f32(oz * c) - f32(ox * s)))];
    } else {
      this.target = null;
      this.disposeWhip(g);
      g.deallocate(arm);
      g.world.remove(arm);
      return true;
    }
    if (t.owner !== this.owner) this.setOwner(t.owner);
    if (this.whipping) {
      this.timer = (this.timer - g.dt) | 0;
      if (this.timer < 1) {
        this.timer = 8;
        if (++this.frame > 13) { this.frame = 0; this.whipping = false; }
        if (this.frame === 6) g.soundIfInScene(0x697c, arm);
        if (this.frame === 7) { this.tip.type = T.WHIP; g.spark(this.tip); }
        else this.tip.type = 0;
      }
    }
    // ShowWhip / HideWhip follow the Enslaver's own visibility, which the engine does not model.
    const a = addAngle(arm.rot[1], 180), s = fastSin(a), c = fastCos(a);
    const F = WHIP_F[this.frame], [h0, v0] = F[0];
    this.pieces.forEach((p, i) => {
      const d = f32((F[i][0] - h0) / 50);
      p.pos = [f32(arm.pos[0] + f32(d * s)), f32(5 + f32(arm.pos[1] - f32((F[i][1] - v0) / 50))), f32(arm.pos[2] + f32(d * c))];
    });
    this.tip.buildBox(g.world);
    return true;
  }
}

// RobotBreakerController (hackers).
export class BreakerController extends WorkerController {
  constructor(robot) { super(robot); this.minW = 100; this.reach = robot?.type === 0x36 ? 3.0 : 2.5; }
  defaultPriority() { return 0x871; }
  setTargetPriority(r, g, id) { this.hackPriority = id; }

  contactWeight(r, o) {
    if (o.owner === r.owner) return -25;
    const k = robotLevel(o.type);
    if (isBuilder(o.type)) return -10 * k;
    if (isStriker(o.type)) return -40 * k;
    if (isHacker(o.type)) return -10 * k;
    return 0;
  }

  // ScanBoardHacker @ 0x10083680 with the weights from RobotBreakerController::ScanBoard.
  scanBoard(r, g) {
    const W = { 0x871: [0.9, 1.0, 1.0, 0], 0x872: [0.5, 0.9, 1.0, 0.5], 0x873: [0.3, 0.5, 1.0, 1.0] };
    let [A, B, C, D] = (W[this.hackPriority ?? 0x871]).map(f32);
    // ScanBoardHacker asks GetTarget (FollowController's), which drops a deleted target first, so
    // a hacker whose post was just destroyed picks a new one in the same pass.
    if (this.target && !this.target.alive) this.target = null;
    if (g.board.timedPosts) A = f32(A * 0.25);
    const b = g.board, [tx, ty] = world2Tile(r.pos);
    let best = -Infinity, pick = null;
    // x is the outer loop and z the inner one, which settles ties between posts on either side
    // of the heading (level21-1 pass 278).
    for (let cx = tx * 2 - 8; cx <= tx * 2 + 6; cx += 2) {
      for (let cy = ty * 2 - 8; cy <= ty * 2 + 6; cy += 2) {
        if (cx < 0 || cy < 0 || cx >= b.stride || cy >= b.stride) continue;
        const i = b.idx(cx, cy), o = b.owner[i];
        if (o === 0 || o === 0xfe || o === r.owner) continue;
        const f = b.flags[i];
        let w;
        if (f & 2) w = A;
        else if (f & 1) w = b.ownedTileAdjacent(cx / 2, cy / 2, o) ? C : B;
        else continue;
        if (f & 4) w = f32(w + D);
        const p = b.thing[i] ? b.thing[i].pos : [cx * 3, 0, cy * 3];
        const d = distance(r.pos, p), a = angleToTarget(r.pos, p);
        const score = f32(48 - d) !== 0 ? f32(w * f32(48 - d)) : w;
        this.addObstacle(r, d, a, Math.trunc(score));
        if (!this.target && score > best && this.isDirectionSafe(r, d, a)) { best = score; pick = b.thing[i]; }
      }
    }
    if (!this.target && pick) this.setTarget(pick, g);
  }

  doNormalMove(r, g) { // @ 0x100721b0
    this.tBored = 900;
    this.checkTarget(r, g);
    if (this.target && !this.isDirectionSafe(r, distance(r.pos, this.target.pos), angleToTarget(r.pos, this.target.pos))) {
      this.target = null; this.checkState(r, g, 0x83a);
    }
    if (!this.target) { if (!this.isPinned(r, g) && !this.turnToBestDirection(r, g)) this.doRandomMove(r, g); }
    else { this.lock = 300; if (this.homeInTarget(r, g, this.reach)) this.checkState(r, g, 0x839); }
  }

  doHitPost(r, g) { // @ 0x10072430
    this.checkTarget(r, g);
    const post = this.target;
    if (!post) { this.checkState(r, g, 0x83a); return; }
    const destroyed = post.applyDamage(-r.weapons);
    g.postAffected(post.owner, post, r);
    g.postAffected2(post.owner, post, r.type);
    const [px, py] = world2Tile(post.pos);
    if (!destroyed) { g.board.damagePost(px, py); post.controller.checkState(post, g, 0x7d3); }
    else {
      post.controller.checkState(post, g, 0x83a);
      g.board.destroyPost(px, py, true);
      this.target = null;
      this.checkState(r, g, 0x83a);
      if (r.owner > 1) g.players[r.owner - 1]?.controller.postSpotAvailable?.(g, px, py);
    }
    if (post.owner === 1) g.sound(SND.ENEMY_HACKER_ATTACK, r);
    else g.soundIfInScene(SND.HACKER_ATTACK, r);
  }
}

// Builder3Controller (reverses), robots.md "Builder variants". In forward mode it searches only
// the front sectors; in reverse mode the back ones, and 0x7d8 then picks the backward moves.
export class Builder3Controller extends WorkerController {
  constructor(robot) { super(robot); this.forward = true; this.modeTimer = 0; this.back = f32(0.2); }

  findClearDirection(r, g) { // @ 0x10068db0
    this.modeTimer = (this.modeTimer - g.dt) | 0;
    const expired = this.modeTimer < 1;
    if (expired) this.modeTimer = 60;
    const found = this.forward ? this.findForward(r, g) : this.findBackward(r, g);
    if (!found && expired) this.forward = !this.forward;
    return found;
  }

  // Best sector over `sectors`, the angle stepping 30 per sector from `a0`.
  pick(r, g, sectors, a0, fallback) {
    let best = 10, found = false, firstFree = -1, a = a0, dir = 0;
    for (let i = sectors[0]; i <= sectors[1]; i++) {
      if (fallback && i >= 4 && i <= 8) { a = addAngle(a, 30); continue; }
      if (fallback && firstFree === -1 && this.w[i] >= 0) firstFree = i;
      if (this.w[i] > best && this.attract[i] <= this.repel[i]) {
        if (this.attract[i] <= PROBE || this.isDirectionClear(r, g, PROBE, a)) { best = this.w[i]; found = true; dir = a; }
      }
      a = addAngle(a, 30);
    }
    if (fallback && !found && firstFree !== 0) { found = true; dir = f32(30 * firstFree); }
    return found ? dir : null;
  }

  findForward(r, g) { // FindClearForwardDirection @ 0x10068eb0: sectors 0-3 and 9-11
    const dir = this.pick(r, g, [0, 11], 0, true);
    if (dir === null) return false;
    this.cd = 0;
    if (dir > 180) { this.c4 = f32(f32(dir - 360) * this.c8); this.cc = 1; this.checkState(r, g, 0x83c); this.doForwardTurn(r, g); }
    else if (dir <= 0) { this.c4 = 0; this.checkState(r, g, 0x83c); this.doForward(r, g); }
    else { this.c4 = f32(dir * this.c8); this.cc = 0; this.checkState(r, g, 0x83c); this.doForwardTurn(r, g); }
    this.tAvoid = 21 + g.rng.getRandom(20, 'FindClearForwardDirection');
    return true;
  }

  findBackward(r, g) { // FindClearBackwardDirection @ 0x10069150: sectors 3-9 from 90, no fallback
    const dir = this.pick(r, g, [3, 9], 90, false);
    if (dir === null) return false;
    this.cd = 0;
    if (dir === 180) { this.c4 = 0; this.checkState(r, g, 0x83c); this.doBackward(r, g); }
    else if (dir < 180) { this.c4 = f32(f32(dir - 180) * this.c8); this.cc = 1; this.checkState(r, g, 0x83c); this.doBackwardTurn(r, g); }
    else { this.c4 = f32(f32(f32(dir - 180) * f32(0.25)) * this.c8); this.cc = 0; this.checkState(r, g, 0x83c); this.doBackwardTurn(r, g); }
    this.tAvoid = 21 + g.rng.getRandom(20, 'FindClearBackwardDirection');
    return true;
  }

  doBackward(r, g) { // @ 0x10069490
    const d = this.cmd(r, g, 0.2);
    if (this.isDirectionClear(r, g, d, 180) && this.isDirectionSafe(r, d, 180)) this.moveByZ(r, d);
    else { this.c4 = this.cc ? 1.5 : -1.5; this.cd = 0; }
  }

  doMethod(r, g, m, arg) { // @ 0x10069390
    if (m !== 0x7d8) return super.doMethod(r, g, m, arg);
    if (this.forward) return this.c4 === 0 ? this.doForward(r, g) : this.cd === 0 ? this.doForwardTurn(r, g) : this.doBackwardTurn(r, g);
    return this.c4 === 0 ? this.doBackward(r, g) : this.cd === 0 ? this.doBackwardTurn(r, g) : this.doForwardTurn(r, g);
  }
}

// Builder5Controller (hovers): CheckFlight @ 0x10069b60 after each FindClearDirection. It sinks
// while it has somewhere to go or something ahead attracts it, and rises otherwise.
export class Builder5Controller extends WorkerController {
  findClearDirection(r, g) { // @ 0x10069d60
    const found = super.findClearDirection(r, g);
    const a = this.attract[0], p = this.repel[0];
    const rate = found || a < p ? f32(-0.05) : a <= p ? f32(0.05) : f32(0.1);
    flight(r, f32(rate * g.dt), 5);
    return found;
  }
}

// Hacker2Controller (hackers L2 and L4): after each hack (method 0x7d2) it backs away for 20
// ticks. It ignores 0x7d1, so a hack never stops it.
export class Hacker2Controller extends BreakerController {
  constructor(robot) { super(robot); this.backOff = 0; } // +0x178
  doNormalMove(r, g) { // @ 0x10072d20
    this.backOff = (this.backOff - g.dt) | 0;
    if (this.backOff < 1) { this.backOff = 0; super.doNormalMove(r, g); return; }
    const d = this.cmd(r, g, 0.2);
    if (this.isDirectionClear(r, g, d, 180)) this.moveByZ(r, d);
  }
  doMethod(r, g, m, arg) { // @ 0x10072e00
    if (m === 0x7d2) { this.backOff = 20; return; }
    if (m !== 0x7d1) return super.doMethod(r, g, m, arg);
  }
}

// AnimWorld::ChangeFrame @ 0x10057830 for a sheet storing `stored` of `turn` headings:
// k = trunc(0.5 + angle / step) mod turn. A sheet storing 4 of 12 mirrors k from 4 to 5 (frame
// 6 - k) and from 9 (frame 12 - k); k under 4 shows frame k and 6 to 8 frame k - 6, and those
// leave the mirror flag as it was (flip false here means "unchanged").
export function changeFrame(angle, stored, turn) {
  const k = Math.trunc(0.5 + f32(angle / f32(360 / turn))) % turn;
  if (stored === turn) return { frame: k, flip: false };
  if (k < 4) return { frame: k, flip: false };
  if (k < 6) return { frame: 6 - k, flip: true };
  if (k < 9) return { frame: k - 6, flip: false };
  return { frame: 12 - k, flip: true };
}

// Hacker5Controller (flail, hovers). The flail ball is a type-0x24 Thing that the controller
// moves every frame; FlailBall_Post (Game.flailBallPost) does its damage.
export class Hacker5Controller extends BreakerController {
  constructor(robot) {
    super(robot);
    this.blades = 0; this.flail = 0; // FlailPieceSprite +0x14e, +0x152
    // AnimWorld::ChangeFrame's results for the two sheets: frame indices +0x156 and +0x158, and
    // the blades' mirror flag +0x15a, which is set but never cleared. HeloBlades.PICR stores 4
    // of 12 headings; Hacker5Chain.PICR stores all 24, so the flail's flag (+0x15c) stays 0.
    this.bladesFrame = 0; this.flailFrame = 0; this.bladesFlip = false;
    this.ball = null;                // +0x178
    this.ballTimer = -1;             // +0x17e
  }
  // MakeFlailBall @ 0x10073250, from MakeObject, before the robot joins the Thing list.
  attach(r, g) {
    const b = new Thing(T.FLAIL_BALL, r.owner, [0, 0, 0], [[-0.5, -1, -0.5], [0.5, 1, 0.5]]);
    g.allocate(b, SIZE.piece, SIZE.controller); // a PieceSprite and a plain Controller
    b.force = true; // SetAlwaysChanges
    g.world.add(b);
    b.buildBox(g.world);
    this.ball = b;
  }
  privateChange(r, g) { // @ 0x10073050
    // Per frame, not per tick.
    this.blades = addAngle(this.blades, 30);
    this.flail = addAngle(this.flail, 15);
    const blades = changeFrame(this.blades, 4, 12), flail = changeFrame(this.flail, 24, 24);
    this.bladesFrame = blades.frame; this.flailFrame = flail.frame;
    if (blades.flip) this.bladesFlip = true;
    const changed = super.privateChange(r, g);
    const b = this.ball;
    if (b && b.alive) {
      b.pos = r.pos.slice();
      b.rot[1] = addAngle(360, -this.flail);
      const a = b.rot[1];
      b.pos[0] = f32(b.pos[0] + f32(2.5 * fastSin(a)));
      b.pos[1] = f32(b.pos[1] + 1);
      b.pos[2] = f32(b.pos[2] + f32(2.5 * fastCos(a)));
      b.buildBox(g.world);
      b.owner = r.owner; b.weapons = r.weapons;
      if (this.ballTimer === -1) { if (b.type !== T.FLAIL_BALL) this.ballTimer = 45; }
      else {
        this.ballTimer = (this.ballTimer - g.dt) | 0;
        if (this.ballTimer < 1) { this.ballTimer = -1; b.type = T.FLAIL_BALL; }
      }
    }
    return changed;
  }
  doNormalMove(r, g) { // @ 0x10073380, then CheckFlight @ 0x10073400
    super.doNormalMove(r, g);
    flight(r, f32((this.target ? f32(-0.02) : f32(0.02)) * g.dt), 5);
  }
}

// The hover step both CheckFlights share: y += delta, clamped to [0, top].
function flight(r, delta, top) {
  if (delta === 0) return;
  let y = f32(r.pos[1] + delta);
  if (y < 0) y = 0; else if (y > top) y = top;
  r.pos[1] = y;
}

// Builder4 (pulses) @ 0x10069590: CheckFiring @ 0x100697d0 before each FindClearDirection.
// Between bursts the timer +0x174 counts down; once it expires, something attractive within a
// tile ahead starts a burst: one pulse now and two more on the next two calls, then 60 ticks.
// Every shot is retyped 0x22, a pulse ring, which repairs own posts (PulseRing_Post).
export class Builder4Controller extends WorkerController {
  constructor(robot) { super(robot); this.burst = 0; this.fireTimer = 0; } // +0x172, +0x174
  checkFiring(r, g) {
    let b = null;
    if (this.burst < 1) {
      this.fireTimer = (this.fireTimer - g.dt) | 0;
      if (this.fireTimer >= 1) return;
      if (this.w[0] > 0 && this.attract[0] <= WPT) {
        b = fireBullet(g, r, 1);
        this.burst = 2; this.fireTimer = 60;
        g.soundIfInScene(0x698a, r);
      } else this.fireTimer = 0;
    } else {
      this.burst = (this.burst - 1) << 16 >> 16;
      b = fireBullet(g, r, 1);
    }
    if (b) b.type = T.PULSE_RING;
  }
  findClearDirection(r, g) { this.checkFiring(r, g); return super.findClearDirection(r, g); }
}

// Striker4 @ 0x1006d0a0: fires its cannon at range 3·wpt = 18 and chases to 1.5·wpt = 9.
export class Striker4Controller extends AttackerController {
  constructor(robot) { super(robot); this.fireTimer = 0; } // +0x19a
  // AddObstacleThing @ 0x1006d340: enemies weigh 10, 20, or 40 per level (builders, strikers,
  // hackers) plus 20; own robots -25. No ±30° copies.
  contactWeight(r, o) {
    if (o.owner === r.owner) return -25;
    const t = o.type;
    const w = t >= 0x28 && t < 0x2d ? (t - 0x27) * 10 : t >= 0x2d && t < 0x32 ? (t - 0x2c) * 20
      : t >= 0x32 && t < 0x37 ? (t - 0x31) * 40 : 0;
    return w > 0 ? w + 20 : w;
  }
  // CheckFiring @ 0x1006d270 and FireCannon @ 0x1006d6c0.
  checkFiring(r, g) {
    this.fireTimer = (this.fireTimer - g.dt) | 0;
    if (this.fireTimer >= 1) return;
    if (this.minW + 5 < this.w[0] && this.attract[0] <= 18) {
      fireObject(g, r, [0, 3, -0.2], 0x456);
      this.fireTimer = 120;
      g.soundIfInScene(0x698b, r);
    } else this.fireTimer = 0;
  }
  doNormalMove(r, g) { // @ 0x1006d4c0
    r.vel = [0, 0, 0];
    if (this.isPinned(r, g)) return;
    this.tBored = 900;
    this.checkTarget(r, g);
    this.checkFiring(r, g);
    if (this.target) this.homeInTarget(r, g, 9);
    else if (this.guard?.alive) this.homeIn(r, g, this.guard.pos, WPT);
    // Slot 0x74 here is TurnToBestDirection, which returns false for strikers.
    else this.commandMove(r, g);
  }
}

// BoomerRobotController @ 0x1006ca20. Every enemy its sensor reports joins a collection, kept
// with duplicates and cleared at the end of each PrivateChange. DoNormalMove booms once the
// timer +0x196 is out and the collection holds 5 or more, or a collision set the boom flag:
// a spark, then one part fired at each entry. A failed check leaves the timer at 0.
export class BoomerController extends AttackerController {
  constructor(robot) { super(robot); this.targets = []; this.boomTimer = 0; this.doBoom = false; } // +0x192, +0x196, +0x19a
  possibleTarget(r, o, g) {
    super.possibleTarget(r, o, g);
    if (o.owner !== r.owner) this.targets.push(o);
  }
  doNormalMove(r, g) { // @ 0x1006cdb0
    super.doNormalMove(r, g);
    this.boomTimer = (this.boomTimer - g.dt) | 0;
    if (this.boomTimer < 1) {
      if (!this.doBoom && this.targets.length < 5) this.boomTimer = 0;
      else {
        g.soundIfInScene(0x698c, r);
        g.spark(r);
        // ShootAtPiece @ 0x1006ced0
        for (const t of this.targets) firePartInDirection(g, r, 1, angleToTarget(r.pos, t.pos));
        this.boomTimer = 120;
      }
    }
    this.doBoom = false;
  }
  privateChange(r, g) { const changed = super.privateChange(r, g); this.targets.length = 0; return changed; }
}

export function controllerFor(type, robot) {
  if (type === 0x2a) return new Builder3Controller(robot);
  if (type === 0x2b) return new Builder4Controller(robot);
  if (type === 0x2f) return new BoomerController(robot);
  if (type === 0x30) return new Striker4Controller(robot);
  if (type === 0x2c) return new Builder5Controller(robot);
  if (type === 0x33 || type === 0x35) return new Hacker2Controller(robot);
  if (type === 0x36) return new Hacker5Controller(robot);
  if (isBuilder(type)) return new WorkerController(robot);
  if (type === 0x31) return new EnslaverController(robot);
  if (isStriker(type)) return new AttackerController(robot);
  if (isHacker(type)) return new BreakerController(robot);
  return new Controller(); // home robot: Controller 6, stands still
}
