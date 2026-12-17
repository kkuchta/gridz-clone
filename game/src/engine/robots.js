// Robot controllers, transcribed from docs/decompile/robots.md and collisions.md.
//
// Exact as documented: the frame step, the state tables, obstacle sectors, FindClearDirection,
// DoRandomMove, the forward/turn/backward moves, HomeIn, TurnToBestDirection, both board scans,
// targets, boredom (which turns relative to the camera heading), guiding, hacking, pushes, and
// motion limits. Not yet ported: the level-specific subclasses (Builder3-5, Striker4, Boomer,
// Enslaver, Hacker2, Hacker5), which run their base class here.
import { Thing, Controller, BOX } from './thing.js';
import { fmadds } from '../../../re/reference/gridz.mjs';
import { world2Tile } from './board.js';
import { T, SND, isBuilder, isStriker, isHacker, isRobot, robotLevel } from './constants.js';

const f32 = Math.fround;
const PROBE = 3.0;       // 0.5 * world-per-tile
const WPT = 6.0;
const DEG = f32(Math.PI / 180);

// AddAngle @ 0x10013990: f32(a+b) wrapped into [0, 360) with fused multiply-adds.
export function addAngle(a, b) {
  const s = f32(a + b);
  if (s < 0) return fmadds(360, f32(1 - Math.trunc(f32(s / 360))), s);
  if (s >= 360) return fmadds(-360, Math.trunc(f32(s / 360)), s); // fnmsubs
  return s;
}
export const fastSin = a => f32(Math.sin(f32(a * DEG))); // FastSinDegrees @ 0x10014320
export const fastCos = a => f32(Math.cos(f32(a * DEG)));

// AngleToTarget @ 0x10013d00
export function angleToTarget(from, to) {
  const dx = f32(to[0] - from[0]), dz = f32(to[2] - from[2]);
  if (dz === 0) return dx > 0 ? 0 : 180;
  const a = f32(f32(Math.atan(f32(dx / dz))) * f32(57.2958));
  return addAngle(dz > 0 ? f32(a + 180) : a, 0);
}
// GetDistanceTo @ 0x10013bb0: single-precision squares and sums, double sqrt.
export function distance(a, b) {
  const dx = f32(b[0] - a[0]), dy = f32(b[1] - a[1]), dz = f32(b[2] - a[2]);
  const s = dy === 0 ? f32(f32(dx * dx) + f32(dz * dz)) : f32(f32(dx * dx) + f32(dy * dy)) + f32(dz * dz);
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

const COMMAND_STATES = new Set([0x85d, 0x85e, 0x85f, 0x867, 0x868, 0x869, 0x86a, 0x86b, 0x86c, 0x871, 0x872, 0x873]);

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
    this.target = null; this.lock = 0; this.blacklist = null;
    this.stbl = 1000; this.savedStbl = 1000;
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
  preScan() {}

  // CheckTileOwner @ 0x100663b0: a robot on another player's tile is destroyed.
  checkTileOwner(r, g) {
    const o = g.board.getTileOwnerAt(r.pos);
    if (o !== 0 && o !== 0xfe && o !== r.owner) {
      g.removeThing(r, 'fire');
      g.sound(isHacker(r.type) ? SND.HACKER_DEATH : SND.BUILDER_DEATH, r);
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
  // ApplyPush @ 0x10067540: integer-truncated steps, then deceleration.
  applyPush(r, g) {
    if (!this.pushing) return;
    const t = f32(g.dt);
    const s = f32(this.pushSpeed * t + f32(f32(0.5 * this.pushDecel) * f32(g.dt * g.dt)));
    if (s > 0) {
      const o = g.board.getTileOwnerAt(r.pos);
      if (o === r.owner || o === 0) {
        r.pos[0] = f32(r.pos[0] - Math.trunc(s * fastSin(this.pushAngle)));
        r.pos[2] = f32(r.pos[2] - Math.trunc(s * fastCos(this.pushAngle)));
      } else this.pushSpeed = 0;
    }
    this.pushSpeed = f32(-f32(this.pushDecel * t - this.pushSpeed));
    if (this.pushSpeed <= 0) { this.pushSpeed = 0; this.pushing = false; }
  }

  // ---- state tables (control_scripts.txt), shared layout ----
  checkState(r, g, id) {
    const s = this.stbl;
    if (id === 0x837) return this.tick(r, g);
    if (COMMAND_STATES.has(id)) { this.stbl = 1000; this.setTargetPriority(r, g, id); return; }
    if (id === 0x853) { this.stbl = 1007; return; }
    switch (s) {
      case 1000:
        if (id === 0x83c) { this.stbl = 1003; this.tAvoid = 11 + g.rng.getRandom(20, 'robot 0x7d9'); }
        else if (id === 0x82b) { this.savedStbl = s; this.stbl = 1004; this.c0 = r.rot[1]; this.stopAndSetTimer(r, this.boredStop()); }
        else if (id === 0x838) { this.stbl = 1002; this.target = null; }
        else if (id === 0x835) { this.savedStbl = s; this.stbl = 1001; }
        else if (id === 0x839 && isHacker(r.type)) this.startHack(r, g);
        break;
      case 1001: if (id === 0x836) this.stbl = this.savedStbl; break;
      case 1002:
        if (id === 0x836) { this.stbl = 1000; this.playGuideEndSound(r, g); }
        break;
      case 1003: if (id === 0x83b) this.stbl = 1000; break;
      case 1004: if (id === 0x82c) this.stbl = 1005; break;
      case 1005: if (id === 0x836) this.stbl = 1006; break;
      case 1006: if (id === 0x82d) this.stbl = this.savedStbl; break;
      case 1008: if (id === 0x83a) { this.stbl = 1000; this.anim = null; } break;
    }
  }
  boredStop() { return 240; }

  tick(r, g) {
    switch (this.stbl) {
      case 1000: return this.doNormalMove(r, g);
      case 1001: this.tBored = 900; r.rot[1] = addAngle(r.rot[1], f32(10 * r.gears)); return; // spin
      case 1002: return this.doDirectionMove(r, g);
      case 1003: return this.c4 === 0 ? this.doForward(r, g) : this.cd === 0 ? this.doForwardTurn(r, g) : this.doBackwardTurn(r, g);
      case 1004: return this.doTurnToDirection(r, g, false);
      case 1006: return this.doTurnToDirection(r, g, true);
    }
  }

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
  isDirectionSafe(dist, rel) { return dist <= this.repel[this.sector(rel)]; }
  isForwardClear(r, g, dist) {
    if (this.isDirectionClear(r, g, dist, 0)) return true;
    const m30 = this.isDirectionClear(r, g, PROBE, -30), p30 = this.isDirectionClear(r, g, PROBE, 30);
    if (m30 !== p30) this.cc = m30 ? 1 : 0;
    else {
      const m60 = this.isDirectionClear(r, g, PROBE, -60), p60 = this.isDirectionClear(r, g, PROBE, 60);
      if (m60 !== p60) this.cc = m60 ? 1 : 0;
    }
    return false;
  }

  // ---- motion ----
  cmd(r, g, base) { return f32(f32(r.gears * base) * f32(g.dt)); }
  moveByZ(r, d) {
    const a = r.rot[1];
    r.pos[0] = f32(r.pos[0] + f32(d * fastSin(a)));
    r.pos[2] = f32(r.pos[2] + f32(d * fastCos(a)));
  }
  rotateByY(r, t) { r.rot[1] = addAngle(r.rot[1], t); }
  turn(r, dir) { this.rotateByY(r, f32(f32(10 * r.gears) * dir)); } // ignores dt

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
    if (this.isForwardClear(r, g, -d) && this.isDirectionSafe(-d, 0)) this.moveByZ(r, d);
    else { this.c4 = this.cc ? 1.5 : -1.5; this.cd = 0; }
  }
  doForwardTurn(r, g) {
    const t = f32(this.c4 * g.dt), d = this.cmd(r, g, -0.2);
    if (this.isDirectionClear(r, g, -d, t) && this.isDirectionSafe(-d, t)) { this.rotateByY(r, t); this.moveByZ(r, d); }
    else { this.c4 = -this.c4; this.cd = 1; }
  }
  doBackwardTurn(r, g) {
    const t = f32(this.c4 * g.dt), d = this.cmd(r, g, this.back);
    if (this.isDirectionClear(r, g, d, 180) && this.isDirectionSafe(d, 180)) { this.moveByZ(r, d); this.rotateByY(r, t); }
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
      else if (g.rng.random('DoRandomMove stop') < 0) this.dir = 0;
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
  guide(r, g, angle, ticks) { // GuideRobot @ 0x10065fa0
    this.tStop = ticks | 0;
    r.rot[1] = addAngle(angle, 0);
    r.vel = [0, 0, 0];
    this.playGuideStartSound(r, g);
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
  // PlayGuideStartSound @ 0x10066b70 and PlayGuideEndSound @ 0x10066c60 draw only with sound on.
  // Inferred: start runs on GuideRobot, end when the guided move ends. IsSoundFinished is
  // assumed true, since the simulation has no audio clock.
  playGuideStartSound(r, g) {
    if (!g.soundOn) return;
    if (g.rng.getRandom(10, 'PlayGuideStartSound') < 3) {
      this.guideSound = SELECT_SND[r.type] ?? 0;
      if (this.guideSound) g.sound(this.guideSound, r);
    }
  }
  playGuideEndSound(r, g) {
    if (!g.soundOn || !this.guideSound) return;
    if (g.rng.getRandom(10, 'PlayGuideEndSound') < 3 && COMMAND_SND[r.type]) g.sound(COMMAND_SND[r.type], r);
    this.guideSound = 0;
  }

  // ---- targets ----
  setTarget(t) { this.target = t; this.lock = 300; }
  checkTarget(r, g) {
    const t = this.target;
    if (!t) return;
    if (!t.alive || t.owner === r.owner) { this.target = null; return; }
    this.lock -= g.dt;
    if (this.lock <= 0) { this.blacklist = t; this.lock = -120; this.target = null; }
  }
  offer(r, g, t) { // FollowController::PossibleTarget keeps the nearest
    if (t === this.blacklist) { this.lock += g.dt; if (this.lock > 0) this.blacklist = null; return; }
    if (!this.target || distance(r.pos, t.pos) < distance(r.pos, this.target.pos)) this.setTarget(t);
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
    if (this.spread()) { this.addObstacle(r, d, addAngle(a, 30), wgt); this.addObstacle(r, d, addAngle(a, -30), wgt); }
    this.afterContact(r, o, g, wgt);
  }
  afterContact() {}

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
        const p = [cx * 3, 0, cy * 3];
        const d = distance(r.pos, p);
        if (f32(16 - d) > 0) this.addObstacle(r, d, angleToTarget(r.pos, p), Math.trunc(f32(w * f32(16 - d))));
      }
    }
  }
}

// AttackerRobotController (strikers).
export class AttackerController extends WorkerController {
  constructor(robot) { super(robot); this.cooldown = 0; this.bored = robot?.type === 0x2f ? 210 : 150; this.guard = null; }
  defaultPriority() { return 0x867; }
  boredStop() { return 120; }
  spread() { return false; }
  preScan(r, g) { this.checkTileObstacles(r, g); }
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

  setTargetPriority(r, g, id) {
    this.priority = id;
    if (id === 0x867) this.guard = null;
    if (id === 0x86c || id === 0x869) this.saved = r.pos.slice();
  }

  doNormalMove(r, g) { // @ 0x100711e0
    r.vel = [0, 0, 0];
    if (this.isPinned(r, g)) return;
    this.tBored = 900;
    this.checkTarget(r, g);
    if (this.target) this.homeIn(r, g, this.target.pos, 0);
    else if (this.guard?.alive) this.homeIn(r, g, this.guard.pos, WPT);
    else if (this.findClearDirection(r, g)) { /* moved */ }
    else if (this.priority === 0x86c) this.homeIn(r, g, this.saved, 0.5);
    else this.doRandomMove(r, g);
  }
}

// RobotBreakerController (hackers).
export class BreakerController extends WorkerController {
  constructor(robot) { super(robot); this.minW = 100; this.reach = robot?.type === 0x36 ? 3.0 : 2.5; this.anim = null; }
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
    if (g.board.timedPosts) A = f32(A * 0.25);
    const b = g.board, [tx, ty] = world2Tile(r.pos);
    let best = -Infinity, pick = null;
    for (let cy = ty * 2 - 8; cy <= ty * 2 + 6; cy += 2) {
      for (let cx = tx * 2 - 8; cx <= tx * 2 + 6; cx += 2) {
        if (cx < 0 || cy < 0 || cx >= b.stride || cy >= b.stride) continue;
        const i = b.idx(cx, cy), o = b.owner[i];
        if (o === 0 || o === 0xfe || o === r.owner) continue;
        const f = b.flags[i];
        let w;
        if (f & 2) w = A;
        else if (f & 1) w = b.ownedTileAdjacent(cx / 2, cy / 2, o) ? C : B;
        else continue;
        if (f & 4) w = f32(w + D);
        const p = [cx * 3, 0, cy * 3];
        const d = distance(r.pos, p), a = angleToTarget(r.pos, p);
        const score = f32(48 - d) !== 0 ? f32(w * f32(48 - d)) : w;
        this.addObstacle(r, d, a, Math.trunc(score));
        if (!this.target && score > best && this.isDirectionSafe(d, addAngle(a, -r.rot[1]))) { best = score; pick = b.thing[i]; }
      }
    }
    if (!this.target && pick) this.setTarget(pick);
  }

  doNormalMove(r, g) { // @ 0x100721b0
    this.tBored = 900;
    this.checkTarget(r, g);
    if (this.target && !this.isDirectionSafe(distance(r.pos, this.target.pos), addAngle(angleToTarget(r.pos, this.target.pos), -r.rot[1]))) {
      this.target = null; this.checkState(r, g, 0x83a);
    }
    if (!this.target) { if (!this.isPinned(r, g) && !this.turnToBestDirection(r, g)) this.doRandomMove(r, g); }
    else { this.lock = 300; if (this.homeIn(r, g, this.target.pos, this.reach)) this.checkState(r, g, 0x839); }
  }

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

  // State 0x839: Stbl 1008 and animation list 1003 (steps of 5, 5, 5, 5, 10 ticks).
  startHack(r, g) { this.stbl = 1008; this.anim = { step: 0, next: g.lastTime + 5 }; }
  checkNextStep(r, g) {
    const DUR = [5, 5, 5, 5, 10];
    while (this.anim && g.lastTime >= this.anim.next) {
      this.anim.step = (this.anim.step + 1) % 5;
      this.anim.next = g.lastTime + DUR[this.anim.step];
      if (this.anim.step === 2) this.doHitPost(r, g);
      else if (this.anim.step === 4) this.checkState(r, g, 0x83a);
    }
  }

  doHitPost(r, g) { // @ 0x10072430
    this.checkTarget(r, g);
    const post = this.target;
    if (!post) { this.checkState(r, g, 0x83a); return; }
    const destroyed = post.applyDamage(-r.weapons);
    g.postAffected(post.owner, post, r);
    g.postAffected2(post.owner, post, r.type);
    const [px, py] = world2Tile(post.pos);
    if (!destroyed) g.board.damagePost(px, py);
    else {
      g.board.destroyPost(px, py, true);
      this.target = null;
      this.checkState(r, g, 0x83a);
      if (r.owner > 1) g.players[r.owner - 1]?.controller.postSpotAvailable?.(px, py);
    }
    g.sound(post.owner === 1 ? SND.ENEMY_HACKER_ATTACK : SND.HACKER_ATTACK, r);
  }
}

export function controllerFor(type, robot) {
  if (isBuilder(type)) return new WorkerController(robot);
  if (isStriker(type)) return new AttackerController(robot);
  if (isHacker(type)) return new BreakerController(robot);
  return new Controller(); // home robot: Controller 6, stands still
}
