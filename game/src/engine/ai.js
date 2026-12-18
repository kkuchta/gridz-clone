// Computer players, transcribed from docs/decompile/ai-players.md.
//
// Difficulty (+0xa60) picks the class in CreateOtherPlayer @ 0x10031540:
//   1 AIPGController3: earns energy and does nothing else; it never draws a random number.
//   2 AIPGController4: utility AI. Every moveTime ticks it scores five needs and runs one action.
//   3 AIPGController5: AIPG4's helpers with its own needs and a queue of build events.
// Short fields wrap at 16 bits (s16), float math rounds to single precision (f32), and
// trunc is fctiwz. The original's bugs that the doc lists are reproduced on purpose.
import { Controller } from './thing.js';
import { getRobotCost, getEnergyCost, robotLevel, isBuilder, isStriker, isHacker, T } from './constants.js';
import { tileCorner2World, tileCenter2World, world2Tile } from './board.js';
import { addAngle, angleToTarget, distance, fastSin, fastCos } from './robots.js';
import { fmadds } from '../../../re/reference/gridz.mjs';

const f32 = Math.fround;
const s16 = v => (v << 16) >> 16;
const trunc = v => (Number.isFinite(v) ? Math.max(-0x80000000, Math.min(0x7fffffff, Math.trunc(v))) : 0);
const sum = list => list.reduce((acc, x) => f32(acc + f32(x)), 0); // Collection::Do(AddTo)
const WPT = 6;
const TERR = 0, BUILDER = 1, STRIKER = 2, HACKER = 3, ENERGY = 4;

// ComputeRatio @ 0x10062a90
function ratio(a, b) {
  if (a === 0) a = 1;
  if (b === 0) b = 1;
  if (a === b) return 0;
  return a > b ? f32(f32(a) / f32(b)) : -f32(f32(b) / f32(a));
}

// SetRobotCommands @ 0x1003b760: command list per type, index 1..n+1.
export const ROBOT_COMMANDS = {};
const COMMANDS = ROBOT_COMMANDS;
for (const [types, list] of [
  [[0x28], [0x853, 0x85d]], [[0x29], [0x853, 0x85d, 0x85e]], [[0x2a, 0x2b, 0x2c], [0x853, 0x85d, 0x85e, 0x85f]],
  [[0x2d], [0x853, 0x867]], [[0x2e], [0x853, 0x867, 0x868]], [[0x2f], [0x853, 0x867, 0x868, 0x86c]],
  [[0x30, 0x31], [0x853, 0x867, 0x868, 0x86c, 0x869]],
  [[0x32], [0x853, 0x871]], [[0x33], [0x853, 0x871, 0x872]], [[0x34, 0x35, 0x36], [0x853, 0x871, 0x872, 0x873]],
]) for (const t of types) COMMANDS[t] = list;
const numberOfCommands = t => (COMMANDS[t] ? COMMANDS[t].length - 1 : 0);
const getCommand = (t, k) => COMMANDS[t][k - 1];

// "AI Player 2 Control": state -> [next Stbl, action].
const SCRIPT = { 0xbb9: [1001, 'buildPosts'], 0xbba: [1002, 'buildBuilders'], 0xbbb: [1003, 'buildStrikersPlain'],
  0xbbc: [1004, 'buildHackers'], 0xbbd: [1005, 'saveEnergy'] };

export class AIController extends Controller {
  constructor(aiType, rng, settings) {
    super();
    this.aiType = aiType;
    this.moveTimer = 0;   // +0xd0
    this.moveTime = 60;   // +0xd4
    this.killed = false;  // +0x1e6
    if (aiType !== 2 && aiType !== 3) return;
    // AIPGController4::__ct @ 0x10060ff0 (AIPGController5 runs it first).
    this.moveTime = s16(30 + rng.getRandom(21, 'AIPG4 ct moveTime') - 10);
    this.haveRect = false; this.rectSearchStarted = false; this.rectLoopDone = false;
    this.rect = { top: 0, left: 0, bottom: 0, right: 0 };
    this.base = { top: 0, left: 0, bottom: 0, right: 0 };
    this.start = [0, 0]; this.cur = [0, 0]; this.rectWalkDir = 0;
    this.searchDir = f32(rng.getRandom(360, 'AIPG4 ct searchDir'));
    this.searchStep = f32(rng.getRandom(16, 'AIPG4 ct searchStep') + 15);
    this.stepAccum = 0; this.searchDist = 0; this.maxBadPerimeter = 0; this.rectChanges = 0;
    this.targetPos = [0, 0, 0];
    this.buildRadius = f32(3 * WPT); this.approachStep = f32(2 * WPT);
    this.need = new Int16Array(5); this.bonus = new Int16Array(5);
    this.postSpots = null; this.patrolActive = false; this.patrol = [0, 0];
    this.waitEnergyTimer = 0; this.waitLowCost = 0; this.minEnergyForPosts = 1;
    this.underHackerAttack = false;
    this.stbl = 1000;
    if (aiType === 3) {
      // AIPGController5::__ct @ 0x10094950
      this.moveTime = 120;
      this.need[BUILDER] = 500;
      this.eventQueue = null;
      this.threatPos = [0, 0, 0];
      this.hackerAggr = 150; this.builderAggr = 15; this.strikerAggr = 10; this.smarts = 4;
    }
    this.setMoveTime(rng, settings.moveTimeMin, settings.moveTimeMax);
    this.setRobotLevels(rng, settings.robotLevels);
  }

  setTileLocation([x, z]) { this.tileX = x; this.tileZ = z; } // SetTileLocation (slot 0x54)

  // SetMoveTime @ 0x100648a0
  setMoveTime(rng, min, max) {
    this.moveTime = min;
    if (min < max) this.moveTime = s16(this.moveTime + rng.getRandom(max - min + 1, 'SetMoveTime'));
  }

  // SetRobotLevels @ 0x10064ae0, including the probe counter checked after the step.
  setRobotLevels(rng, a) {
    let s = rng.getRandom(6, 'SetRobotLevels');
    for (let n = 0, done = false; !done;) {
      if (a[s] === 0) done = true;
      else if (++s > 5) s = 0;
      if (++n > 5) done = true;
    }
    const at = k => a[(s + k) % 6];
    let bLo = at(0), sLo = at(1), hLo = at(2), bHi = at(3), sHi = at(4), hHi = at(5);
    if (bHi < bLo) [bLo, bHi] = [bHi, bLo];
    if (bLo === 0) bHi = 1; else bLo = 1;
    if (sHi < sLo) [sLo, sHi] = [sHi, sLo];
    if (hHi < hLo) [hLo, hHi] = [hHi, hLo];
    this.builderLo = bLo; this.builderHi = bHi; this.strikerLo = sLo; this.strikerHi = sHi; this.hackerLo = hLo; this.hackerHi = hHi;
    this.levels = { builder: [bLo, bHi], striker: [sLo, sHi], hacker: [hLo, hHi] };
    this.builderCost = getRobotCost(0x28);
    this.strikerCost = getRobotCost((sLo || sHi) + 0x2c);
    this.hackerCost = getRobotCost((hLo || hHi) + 0x31);
  }

  killPlayer() { this.killed = true; } // @ 0x10064930

  // AIPGController4::PrivateChange @ 0x100613c0. Difficulty 1 runs AIPGController::PrivateChange,
  // whose decisions change nothing. The timer compare is unsigned, as in the original.
  privateChange(piece, g) {
    if (this.killed || !piece.inGame) return false;
    this.moveTimer = (this.moveTimer + g.dt) | 0;
    if ((this.moveTimer >>> 0) > (this.moveTime >>> 0)) {
      if (this.aiType === 3) this.moveTimer = 0;            // AIPG5 ResetMoveRate
      else if (this.aiType === 2) this.moveTimer = (this.moveTimer - this.moveTime) | 0;
      else this.resetMoveRate1(piece, g);
      if (this.aiType === 2 || this.aiType === 3) {
        // ComputeEnergyRatios, ComputeTilePercentRatios and ComputePostRatios make their 7
        // collections on the first think of a level, while their pointers are null.
        if (!this.ratioLists) { this.ratioLists = true; g.world.skipIds(7); }
        this.computeVariables(piece, g);
        if (this.aiType === 2) { this.computeNeeds4(); this.checkNeeds4(piece, g); }
        else { this.computeNeeds5(piece, g); this.checkNeeds5(piece, g); }
        this.targetPos = piece.pos.slice();
      }
    }
    g.checkEnergy(piece);
    this.limitMotion(piece, g);
    return false;
  }

  // AIPGController::ResetMoveRate @ 0x10060200 (difficulty 1).
  resetMoveRate1(piece, g) {
    const total = g.players.reduce((a, p) => (a + p.energy) >>> 0, 0);
    const rel = piece.energy - Math.trunc(total / g.players.length);
    if (rel >= 500) this.moveTimer = (this.moveTimer - Math.trunc((this.moveTime * 12) / 10)) | 0;
    else if (rel <= -500) this.moveTimer = (this.moveTimer - Math.trunc((this.moveTime * 8) / 10)) | 0;
    else this.moveTimer = (this.moveTimer - this.moveTime) | 0;
  }

  // UIPGController::LimitMotion @ 0x10077aa0: keep the piece inside the world limits.
  limitMotion(piece, g) {
    const m = f32(g.board.N * WPT);
    piece.pos[0] = Math.min(Math.max(piece.pos[0], 0), m);
    piece.pos[2] = Math.min(Math.max(piece.pos[2], 0), m);
  }

  // Players 1..N-1 that are in the game. GetPlayer is 1-based, so player N is never visited.
  listed(g) { return g.players.slice(0, g.players.length - 1).filter(p => p.inGame); }

  // ---- ComputeVariables @ 0x100620a0 ----
  computeVariables(piece, g) {
    this.owner = piece.owner;
    this.energy = piece.energy;
    const listed = this.listed(g);
    this.energyRatios = listed.map(pl => trunc(ratio(this.energy, pl.energy)));
    this.percentOwned = piece.pct;
    let claimed = this.percentOwned;
    this.tileRatios = [];
    for (const pl of listed) { claimed += pl.pct; this.tileRatios.push(trunc(ratio(this.percentOwned, pl.pct))); }
    this.claimedPercent = Math.min(Math.max(claimed, 0), 100);
    this.inactivePosts = piece.inactivePosts;
    this.activePosts = piece.activePosts;
    this.allInactivePosts = listed.reduce((a, pl) => a + pl.inactivePosts, 0);
    // GetRobotCounts @ 0x10062670, with the original's hacker bug (every slot counts 0x32).
    const r = piece.robots;
    this.builderCnt = [0, 1, 2, 3, 4].map(i => r[0x28 + i]);
    this.strikerCnt = [0, 1, 2, 3, 4].map(i => r[0x2d + i]);
    this.hackerCnt = [0, 1, 2, 3, 4].map(() => r[0x32]);
    const weighted = cnt => s16(cnt.reduce((a, c, i) => a + c * (i + 1), 0));
    this.builderRatios = listed.map(pl => trunc(ratio(weighted(this.builderCnt), pl.classCount(0))));
    this.strikerRatios = listed.map(pl => trunc(ratio(weighted(this.strikerCnt), pl.classCount(1))));
    this.hackerRatios = listed.map(pl => trunc(ratio(weighted(this.hackerCnt), pl.classCount(2))));
  }

  limitNeeds() { for (let i = 0; i < 5; i++) this.need[i] = Math.min(Math.max(this.need[i], 0), 999); }
  addBonuses() { for (let i = 0; i < 5; i++) { this.need[i] = s16(this.need[i] + this.bonus[i]); this.bonus[i] = 0; } }

  // ---- AIPGController4 ----
  computeNeeds4() { // @ 0x10061510
    this.limitNeeds();
    const n = [this.territoryNeed(), this.builderNeed(), this.strikerNeed(), this.hackerNeed(), this.energyNeed()];
    for (let i = 0; i < 5; i++) this.need[i] = n[i];
    this.limitNeeds();
    this.addBonuses();
  }
  territoryNeed() {
    let n = this.need[TERR];
    n = s16(n - trunc(sum(this.energyRatios)));
    const tp = sum(this.tileRatios);
    if (tp < 0) n = s16(n - trunc(tp) * 5);
    n = s16(n + (75 - this.claimedPercent));
    n = s16(n - Math.imul(this.inactivePosts, this.inactivePosts));
    return n;
  }
  builderNeed() {
    let n = this.need[BUILDER];
    if (n < 0) n = s16(n + trunc(sum(this.energyRatios)));
    n = s16(n + this.inactivePosts * 5);
    let w = s16(this.builderCnt[0] * 10);
    for (let i = 1; i < 5; i++) w = s16(w + this.builderCnt[i] * 10 * (i + 1));
    return w !== 0 ? s16(n - w) : s16(n + 200);
  }
  strikerNeed() {
    let n = this.need[STRIKER];
    if (n < 0) n = s16(n + trunc(sum(this.energyRatios)));
    n = s16(n + (this.energy >> 6));
    const r = sum([...this.hackerRatios, ...this.strikerRatios, ...this.builderRatios]); // one running sum
    n = s16(n - Math.trunc(trunc(r) / 3));
    n = s16(n + this.allInactivePosts);
    for (let i = 0; i < 5; i++) n = s16(n - this.strikerCnt[i] * (i + 1));
    return n;
  }
  hackerNeed() {
    let n = s16(this.need[HACKER] + this.rectChanges * 50);
    n = s16(n + trunc(sum(this.energyRatios)));
    n = s16(n + (this.energy >> 6));
    n = s16(n - trunc(sum(this.tileRatios)) * 10);
    n = s16(n + this.claimedPercent - 25);
    for (let i = 0; i < 5; i++) n = s16(n - this.hackerCnt[i] * (i + 1));
    return n;
  }
  energyNeed() { return s16(this.need[ENERGY] - trunc(f32(sum(this.energyRatios) * 100))); }

  // CheckNeeds @ 0x10061670: the largest need over 500 that the AI can afford.
  checkNeeds4(piece, g) {
    const e = this.energy, N = this.need;
    let best = 0, st = 0xbbe, d;
    if (e >= 1 && (d = N[TERR] - 500) > 0) { best = s16(d); st = 0xbb9; }
    if (e >= this.hackerCost && (d = N[HACKER] - 500) > best) { best = s16(d); st = 0xbbc; }
    if (e >= this.strikerCost) {
      const save = best;
      if (N[HACKER] - 500 > best) best = s16(N[HACKER] - 500);
      if ((d = N[STRIKER] - 500) > best) { best = s16(d); st = 0xbbb; } else best = save;
    }
    if (e >= this.builderCost && (d = N[BUILDER] - 500) > best) { best = s16(d); st = 0xbba; }
    if (N[ENERGY] - 500 > best) st = 0xbbd;
    this.checkState(piece, g, st);
  }

  checkState(piece, g, st) {
    if (st === 0xbbe) {
      const from = this.stbl;
      this.stbl = 1000;
      if (from === 1000) this.doRandomMove4(piece, g); else this.doNothing(piece, g);
      return;
    }
    const [stbl, action] = SCRIPT[st];
    this.stbl = stbl;
    this[action](piece, g);
  }

  buildBuilders(piece, g) { // @ 0x10062df0
    if (this.builderLo === 0) this.buildRobot(piece, g, this.builderHi + 0x27);
    else if (this.energy < getRobotCost(this.builderHi + 0x27)) {
      this.waitLowCost = getRobotCost(this.builderLo + 0x27);
      if (this.checkWaitEnergyTimer(piece, g)) this.buildRobot(piece, g, this.builderLo + 0x27);
    } else this.buildRobot(piece, g, this.builderHi + 0x27);
  }
  buildStrikersPlain(piece, g) { this.buildStrikers(piece, g, false); }
  buildStrikers(piece, g, escort) { // @ 0x10062f40
    let r = null, t = 0;
    if (this.strikerLo === 0) { t = this.strikerHi + 0x2c; r = this.buildRobot(piece, g, t); }
    else if (this.energy < getRobotCost(this.strikerHi + 0x2c)) {
      this.waitLowCost = getRobotCost(this.strikerLo + 0x27); // sic: builder table
      if (this.checkWaitEnergyTimer(piece, g)) { t = this.strikerLo + 0x2c; r = this.buildRobot(piece, g, t); }
    } else { t = this.strikerHi + 0x2c; r = this.buildRobot(piece, g, t); }
    if (r) this.underHackerAttack = false;
    if (escort && r && numberOfCommands(t) > 1) r.controller.checkState(r, g, getCommand(t, 2));
    return r;
  }
  buildHackers(piece, g) { // @ 0x10063120
    let r = null;
    if (this.hackerLo === 0) r = this.buildRobot(piece, g, this.hackerHi + 0x31);
    else if (this.energy < getRobotCost(this.hackerHi + 0x31)) {
      this.waitLowCost = getRobotCost(this.hackerLo + 0x27); // sic: builder table
      if (this.checkWaitEnergyTimer(piece, g)) r = this.buildRobot(piece, g, this.hackerLo + 0x31);
    } else r = this.buildRobot(piece, g, this.hackerHi + 0x31);
    if (r) this.buildStrikers(piece, g, true);
  }
  saveEnergy() {}

  // CheckWaitEnergyTimer @ 0x10064da0: one timer for all three, counted by this frame's dt.
  checkWaitEnergyTimer(piece, g) {
    if (this.waitEnergyTimer === 0) { this.waitEnergyTimer = 300; return false; }
    this.waitEnergyTimer = (this.waitEnergyTimer - g.dt) | 0;
    if (this.waitEnergyTimer <= 0) { this.waitEnergyTimer = 0; return true; }
    if (this.energy > this.waitLowCost) this.buildPosts(piece, g);
    return false;
  }

  // Thing::MoveByZ along the piece's heading, in its own frame (flag 0), like robot moves.
  moveByZ(piece, d) {
    const a = piece.rot[1];
    piece.pos[0] = f32(piece.pos[0] + f32(d * fastSin(a)));
    piece.pos[2] = f32(piece.pos[2] + f32(d * fastCos(a)));
  }

  plantAt(piece, g, x, z) { // TakeEnergy(1), PlantPost, RestoreEnergy on failure
    const c = getEnergyCost(T.POST);
    if (piece.takeEnergy(c, false) && !g.board.plantPost(x, z, this.owner, 10)) piece.restoreEnergy(c);
  }

  // AIPGController4::BuildRobot @ 0x10064200
  buildRobot(piece, g, type) {
    const pos = piece.pos.slice();
    if (distance(this.targetPos, pos) > this.buildRadius) {
      piece.rot[1] = angleToTarget(pos, this.targetPos);
      this.moveByZ(piece, -this.approachStep);
      const [x, z] = world2Tile(piece.pos);
      this.plantAt(piece, g, x, z);
      return null;
    }
    const loc = this.targetPos.slice();
    if (!g.board.findNearestActiveTile(loc, this.owner, 1, 1) && !g.board.findNearestActiveTile(loc, this.owner, 5, 1)) {
      const c = tileCenter2World(piece.home[0], piece.home[1]);
      loc[0] = c[0]; loc[1] = c[1]; loc[2] = c[2];
    }
    const c = getEnergyCost(type);
    if (!piece.takeEnergy(c, false)) return null;
    const r = g.makeRobot(type, this.owner, loc);
    r.rot[1] = angleToTarget(loc, this.targetPos);
    const n = numberOfCommands(type);
    if (n > 2) {
      const k = g.rng.getRandom(n - 1, 'BuildRobot command') + 2;
      r.controller.checkState(r, g, getCommand(type, k));
    }
    return r;
  }

  // ---- BuildPosts and the rectangle search ----
  buildPosts(piece, g) { // @ 0x10062c40
    if (!this.haveRect) {
      let size = Math.trunc((125 - this.claimedPercent) / 40);
      if (size <= 0) size = 1;
      this.buildInitialRect(g, size);
      this.haveRect = this.chooseRectangle(g);
      if (this.haveRect) {
        const R = this.rect, [sx, sz] = this.start;
        this.cur = [sx, sz];
        if (sx === R.left) this.rectWalkDir = sz === R.top ? 0 : 3;
        else if (sx === R.right) this.rectWalkDir = sz === R.bottom ? 2 : 1;
        else this.rectWalkDir = sz === R.top ? 0 : 2;
        this.rectSearchStarted = false; this.rectLoopDone = false;
      }
    } else {
      this.plantPostAndMove(piece, g);
      this.moveTimer = (this.moveTimer + (this.moveTime >> 1)) | 0;
    }
  }

  buildInitialRect(g, size) { // @ 0x10063b20
    const m = g.board.N, B = this.base;
    B.left = this.tileX; B.right = this.tileX + 1; B.top = this.tileZ; B.bottom = this.tileZ + 1;
    do {
      B.left--; B.top--; B.right++; B.bottom++;
      if (B.left < 0) B.left = 0;
      if (B.top < 0) B.top = 0;
      if (B.right > m) B.right = m;
      if (B.bottom > m) B.bottom = m;
    } while (!(B.right - B.left >= size && B.bottom - B.top >= size));
    this.maxBadPerimeter = size + 1;
  }

  chooseRectangle(g) { // @ 0x100632d0
    let ok = false;
    if (!this.rectSearchStarted) {
      this.rect = { ...this.base };
      this.searchDir = f32(this.searchDir + this.searchStep);
      if (this.searchDir >= 360) {
        this.searchDir = f32(this.searchDir - 360);
        this.searchDir = f32(this.searchDir + s16(g.rng.getRandom(10, 'ChooseRectangle') + 6));
      }
      this.searchDist = 0;
      this.stepAccum = f32(this.stepAccum + this.searchStep);
      if (this.stepAccum >= 360) {
        this.stepAccum = 0;
        this.need[TERR] = s16(this.need[TERR] - 150);
        this.need[HACKER] = s16(this.need[HACKER] + 150);
      }
      this.rectSearchStarted = true;
    }
    for (let i = 0; i < 3; i++) {
      ok = this.validateRectangle(g);
      if (ok) { this.rectChanges = 0; break; }
      this.changeRectangle(g);
    }
    return ok;
  }

  changeRectangle(g) { // @ 0x10063640
    this.searchDist = f32(this.searchDist + 1);
    const dx = s16(trunc(f32(this.searchDist * fastSin(this.searchDir))));
    const dz = s16(trunc(f32(this.searchDist * fastCos(this.searchDir))));
    const B = this.base, m = g.board.N;
    this.rect = { left: B.left + dx, right: B.right + dx, top: B.top + dz, bottom: B.bottom + dz };
    const R = this.rect;
    if (R.left >= 0 && R.top >= 0 && R.bottom <= m && R.right <= m) return;
    this.rect = { ...B };
    this.searchDir = addAngle(this.searchDir, this.searchStep);
    if (this.searchDir >= 360) { // unreachable after AddAngle, kept as written
      this.searchDir = f32(f32(this.searchDir - 360) + s16(g.rng.getRandom(10, 'ChangeRectangle') + 6));
    }
    this.searchDist = 0;
    this.need[TERR] = s16(this.need[TERR] - 50);
    this.rectChanges = s16(this.rectChanges + 1);
  }

  validateRectangle(g) { // @ 0x10063480
    const R = this.rect, b = g.board, own = this.owner;
    let ok = true, found = false, n = 0;
    for (let x = R.left; x <= R.right && ok; x++) {
      for (let z = R.top; z <= R.bottom; z++) {
        if (!(x === R.left || x === R.right || z === R.top || z === R.bottom)) continue;
        const o = b.getPostOwner(x, z);
        if (o === own) { if (++n >= this.maxBadPerimeter) { ok = false; break; } }
        else if (o !== 0) { ok = false; break; }
        else if (b.ownedTileAdjacent(x, z, own) && ++n >= this.maxBadPerimeter) { ok = false; break; }
        if (!found && b.ownedPostAdjacent(x, z, own)) { this.start = [x, z]; found = true; }
      }
    }
    return found ? ok : false;
  }

  movePieceTo(piece, g, x, z) { piece.pos = tileCorner2World(x, z); this.limitMotion(piece, g); }

  plantPostAndMove(piece, g) { // @ 0x10063830
    if ((piece.energy >>> 0) < (this.minEnergyForPosts >>> 0)) return;
    const [x, z] = this.cur;
    this.movePieceTo(piece, g, x, z);
    const o = g.board.getPostOwner(x, z);
    if (o === 0) { if (!g.board.ownedTileAdjacent(x, z, this.owner)) this.plantAt(piece, g, x, z); }
    else if (o !== this.owner) this.haveRect = false;
    if (this.rectLoopDone) this.haveRect = false;
    const R = this.rect, c = this.cur;
    switch (this.rectWalkDir) {
      case 0: if (++c[0] > R.right) { this.rectWalkDir = 1; c[0] = R.right; c[1] = R.top; } break;
      case 1: if (++c[1] > R.bottom) { this.rectWalkDir = 2; c[0] = R.right; c[1] = R.bottom; } break;
      case 2: if (--c[0] < R.left) { this.rectWalkDir = 3; c[0] = R.left; c[1] = R.bottom; } break;
      case 3: if (--c[1] < R.top) { this.rectWalkDir = 0; c[0] = R.left; c[1] = R.top; } break;
    }
    if (c[0] === this.start[0] && c[1] === this.start[1]) this.rectLoopDone = true;
  }

  // ---- DoNothing, CheckPostSpots, Patrol, DoRandomMove ----
  doNothing(piece, g) { // @ 0x10062b80
    if (!this.underHackerAttack && piece.classCount(0) > 0) {
      this.checkPostSpots(g);
      if (this.patrolActive) this.doPatrol(piece, g); else this.buildPosts(piece, g);
    }
  }
  // CheckPostSpots and PostSpotAvailable make the list (+0x18c) on first use in a level: 1 id.
  spots(g) { if (!this.postSpots) { this.postSpots = []; g.world.skipIds(1); } return this.postSpots; }
  checkPostSpots(g) { // @ 0x10064e60
    this.spots(g);
    if (!this.patrolActive && this.postSpots.length > 0) { this.patrol = this.postSpots.shift(); this.patrolActive = true; }
  }
  postSpotAvailable(g, x, z) { this.spots(g).push([x, z]); } // @ 0x10064f50
  doPatrol(piece, g) { // Patrol @ 0x10064610; dx/dx makes every step +1
    let [x, z] = world2Tile(piece.pos);
    let dx = s16(x - this.patrol[0]), dz = s16(z - this.patrol[1]);
    if (dx === 0 && dz === 0) this.patrolActive = false;
    else if (Math.abs(dx) > Math.abs(dz)) { dx = 1; dz = 0; }
    else { dz = 1; dx = 0; }
    x += dx; z += dz;
    this.movePieceTo(piece, g, x, z);
    if (g.board.isPostOnMap(x, z)) this.plantAt(piece, g, x, z);
  }
  doRandomMove4(piece, g) { // @ 0x10064970
    const rx = g.rng.getRandom(3, 'AIPG4 DoRandomMove x') - 1;
    const rz = g.rng.getRandom(3, 'AIPG4 DoRandomMove z') - 1;
    const p = [fmadds(rx, WPT, piece.pos[0]), piece.pos[1], fmadds(rz, WPT, piece.pos[2])];
    const [tx, tz] = world2Tile(p);
    if (g.board.getTileOwner(tx, tz) === this.owner) piece.pos = p;
  }

  // ---- contacts ----
  // AIPG4 PossibleTarget @ 0x10063eb0 and AIPG5 @ 0x10095830 (sensor contacts, PostAffected).
  possibleTarget(piece, t, g) {
    if (!t || this.aiType < 2) return;
    const L = robotLevel(t.type), B = this.bonus;
    if (this.aiType === 2) {
      if (t.owner === piece.owner) {
        if (isBuilder(t.type)) this.need[BUILDER] = s16(this.need[BUILDER] - 30 * L);
        else if (isStriker(t.type)) this.need[STRIKER] = s16(this.need[STRIKER] - 100 * L);
        else if (isHacker(t.type)) this.need[HACKER] = s16(this.need[HACKER] - 30 * L);
        return;
      }
      if (t.type === T.POST) B[HACKER] = s16(B[HACKER] + 10);
      else if (isBuilder(t.type)) B[STRIKER] = s16(B[STRIKER] + 10 * L);
      else if (isStriker(t.type)) { B[STRIKER] = s16(B[STRIKER] + 25 * L); this.targetPos = t.pos.slice(); }
      else if (isHacker(t.type)) {
        B[STRIKER] = s16(B[STRIKER] + 50 * L); B[BUILDER] = s16(B[BUILDER] + 20 * L);
        this.targetPos = t.pos.slice(); this.waitEnergyTimer = 1; this.underHackerAttack = true;
      }
      return;
    }
    if (t.owner === piece.owner) return;
    if (t.type === T.POST) B[HACKER] = s16(B[HACKER] + 2);
    else if (isStriker(t.type)) { B[STRIKER] = s16(B[STRIKER] + 4 * L); this.targetPos = t.pos.slice(); this.threatPos = this.targetPos.slice(); }
    else if (isHacker(t.type)) {
      B[STRIKER] = s16(B[STRIKER] + 8 * L); B[BUILDER] = s16(B[BUILDER] + 2 * L);
      this.targetPos = t.pos.slice(); this.threatPos = this.targetPos.slice();
    }
  }

  // ---- AIPGController5 ----
  postAttacked(type, pos) { // @ 0x10095b40, hackers only
    if (this.aiType !== 3 || !isHacker(type)) return;
    const L = type - 0x31;
    this.bonus[STRIKER] = s16(this.bonus[STRIKER] + 75 * L);
    this.bonus[BUILDER] = s16(this.bonus[BUILDER] + 15 * L);
    this.targetPos = pos.slice(); this.threatPos = pos.slice();
  }

  others(piece, g) { return g.players.slice(0, g.players.length - 1).filter(p => p.inGame && p !== piece); }

  checkAggression(piece, g) { // @ 0x10095c50
    const e = this.energy;
    const t = e < 101 ? [125, 15, 10] : e < 201 ? [100, 13, 8] : e < 301 ? [75, 11, 6] : e < 401 ? [50, 9, 4] : [25, 7, 3];
    [this.hackerAggr, this.builderAggr, this.strikerAggr] = t;
    const o = this.others(piece, g);
    const total = o.reduce((a, p) => (a + p.energy) | 0, 0);
    if (o.length > 0 && e > 99 && Math.trunc(total / o.length) > 0) {
      const r = Math.trunc(e / Math.trunc(total / o.length));
      if (r > 1) {
        const k = r < 3 ? 8 : r < 4 ? 6 : 4;
        this.hackerAggr = s16(Math.trunc((this.hackerAggr * k) / 10));
        this.strikerAggr = s16(Math.trunc((this.strikerAggr * k) / 10));
      }
    }
  }

  computeNeeds5(piece, g) { // @ 0x100950f0
    this.checkAggression(piece, g);
    const N = this.need, div = (a, b) => (b === 0 ? 0 : Math.trunc(a / b));
    const b = piece.classCount(0);
    if (this.inactivePosts > b) N[BUILDER] = s16(N[BUILDER] + s16(div(this.smarts * (this.inactivePosts - b), this.builderAggr)));
    const s = piece.classCount(1);
    let eb = 0, es = 0, eh = 0, k = 0;
    for (const pl of this.others(piece, g)) { eb = s16(eb + pl.classCount(0)); es = s16(es + pl.classCount(1)); eh = s16(eh + pl.classCount(2)); k++; }
    let want = s16(es + eh * 2 + Math.trunc(eb / 2) + 1);
    if (k > 0) want = s16(Math.trunc(want / k));
    if (s < want) N[STRIKER] = s16(N[STRIKER] + s16(div(this.smarts * (want - s), this.strikerAggr)));
    const h = piece.classCount(2);
    if (this.claimedPercent > h) N[HACKER] = s16(N[HACKER] + s16(div(this.smarts * (this.claimedPercent - h), this.hackerAggr)));
    this.limitNeeds();
    this.addBonuses();
  }

  checkNeeds5(piece, g) { // @ 0x10095380
    const N = this.need, e = this.energy;
    const p = this.threatPos[0] === 0 && this.threatPos[2] === 0 ? piece.pos : this.threatPos;
    const [tx, tz] = world2Tile(p);
    const pick = (lo, hi, base) => (lo === 0 || e >= getRobotCost(hi + base) ? hi + base : lo + base);
    if (N[BUILDER] >= 500) { N[BUILDER] = 0; this.addAIEvent(piece, g, pick(this.builderLo, this.builderHi, 0x27), tx, tz); }
    if (N[HACKER] >= 500) N[STRIKER] = s16(N[STRIKER] + 250);
    if (N[STRIKER] >= 500) { N[STRIKER] = 0; this.addAIEvent(piece, g, pick(this.strikerLo, this.strikerHi, 0x2c), tx, tz); }
    if (N[HACKER] >= 500) {
      if (e <= 100) N[HACKER] = 0;
      else if (e <= 200) N[HACKER] = s16(Math.trunc((N[HACKER] * 5) / 10));
      else if (e <= 400) N[HACKER] = s16(Math.trunc((N[HACKER] * 8) / 10));
      this.addAIEvent(piece, g, pick(this.hackerLo, this.hackerHi, 0x31), tx, tz);
    }
    if (!this.handleNextAIEvent(piece, g)) {
      this.buildPosts(piece, g);
      // The original compares the cached energy with itself, so this is always taken.
      if (this.energy > this.minEnergyForPosts && !this.haveRect) {
        if (g.board.getPostOwner(tx, tz) === 0 && !g.board.ownedTileAdjacent(tx, tz, this.owner)) this.plantAt(piece, g, tx, tz);
        this.doRandomMove5(piece, g);
      }
    }
  }

  addAIEvent(piece, g, type, x, z) { // @ 0x10094eb0
    this.eventQueue ??= [];
    const cost = type >= 0x27 ? getRobotCost(type) & 0xff : 0; // truncated to 8 bits (304 -> 48)
    const ev = { type: type & 0xff, cost, x: x & 0xff, z: z & 0xff };
    const sx = (x << 24) >> 24, sz = (z << 24) >> 24;
    const [hx, hz] = piece.home;
    if (Math.abs(sx - hx) + Math.abs(sz - hz) <= 2 && this.eventQueue.length > 1) this.eventQueue.unshift(ev);
    else if (this.eventQueue.length <= 5) this.eventQueue.push(ev);
  }

  handleNextAIEvent(piece, g) { // @ 0x10094cd0
    const q = this.eventQueue;
    if (!q) return false;
    if (q.length < 1) { this.minEnergyForPosts = 1; return false; }
    const i = q.findIndex(ev => ev.cost <= this.energy);
    if (i === -1) { this.minEnergyForPosts = q.reduce((m, ev) => Math.min(m, ev.cost), 1000); return false; }
    const ev = q[i];
    let ok = false;
    if (ev.type >= 0x28) {
      if (ev.x !== 0 || ev.z !== 0) this.targetPos = tileCorner2World(ev.x, ev.z); // BuildRobotAtLocation
      ok = this.buildRobot(piece, g, ev.type) !== null;
    }
    if (ok) { this.minEnergyForPosts = 1; q.splice(i, 1); } else this.minEnergyForPosts = ev.cost;
    return ok;
  }

  doRandomMove5(piece, g) { // @ 0x10095f40: no ownership check
    const rx = g.rng.getRandom(3, 'AIPG5 DoRandomMove x') - 1;
    const rz = g.rng.getRandom(3, 'AIPG5 DoRandomMove z') - 1;
    piece.pos = [fmadds(rx, WPT, piece.pos[0]), piece.pos[1], fmadds(rz, WPT, piece.pos[2])];
  }
}
