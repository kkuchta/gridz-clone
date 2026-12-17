// PowerGridGame: level setup and the per-frame simulation step. Rendering never writes here.
//
// A replay is a session header plus one record per pass of the original event loop:
//   header: { seed, sound, level, gameType, aiType, timedTicks, gridWpt }
//   frame:  { now, cam?, keys?, cmds? }
// `now` is TickCount() for the pass. The controller clock (Controller::ChangeTime @ 0x1005d7d0)
// sets dt = now - lastTime, except on the first pass, where lastTime is 0 and dt keeps its
// previous value, which starts at 0. A frame may give `dt` instead of `now` for synthetic runs.
// `sound` and `cam` are simulation inputs: guide sounds draw random numbers only with sound on,
// and bored robots turn relative to the camera's heading (docs/decompile/robots.md). `gridWpt`
// is the world-per-tile value left from before the board (25 on the first board of a session,
// 6 after), which sizes the collision area grid and so the order pairs are tested in.
import { Rng } from './rng.js';
import { Board, tileCenter2World, world2Tile } from './board.js';
import { World, Thing, Controller, AreaGrid, SensorController, BOX } from './thing.js';
import { Robot, controllerFor, angleToTarget, addAngle, distance } from './robots.js';
import { AIController } from './ai.js';
import { levelSettings } from './levels.js';
import { energyTick } from '../../../re/reference/gridz.mjs';
import {
  T, GAME, STATE, SND, START_ENERGY, ENERGY_ACCUM_RATE, ENERGY_MAX,
  getRobotCost, getStartingPosition, isBuilder, isRobot, isStriker, isHacker,
} from './constants.js';

// Player piece (PlayerPieceSprite). Its controller is the human's UIPGController or an AI.
class Player extends Thing {
  constructor(n, pos) {
    super(T.PLAYER, n, pos);
    this.energy = START_ENERGY;  // +0x14e
    this.remainder = 0;          // +0x152
    this.inGame = true;          // +0x18e
    this.hasLost = false;        // +0x190
    this.home = null;            // home tile [tx, ty]
    this.pct = 0;                // UIPGController +0xa6
    this.robots = new Int16Array(0x38); // +0x110 + 2*type (AddRobot / RemoveRobot)
    this.activePosts = 0;        // +0x182
    this.inactivePosts = 0;      // +0x180
  }
  restoreEnergy(n) { this.energy += n; } // @ 0x1008cf80
  // GetClassCount @ 0x1008ceb0: level-weighted count of builders (0), strikers (1) or hackers (2).
  classCount(c) {
    const b = 0x28 + 5 * c, r = this.robots;
    return (r[b] + r[b + 1] * 2 + r[b + 2] * 3 + r[b + 3] * 4 + r[b + 4] * 5) << 16 >> 16;
  }
  // PlayerPieceSprite::TakeEnergy @ 0x1008c500
  takeEnergy(n, force) {
    if (this.energy < n) { if (force) { this.energy = 0; return true; } return false; }
    this.energy -= n; return true;
  }
  addEnergyUnits(n) { // PlayerPieceSprite::AddEnergy @ 0x1008c440
    this.remainder = (this.remainder + n) >>> 0;
    while (this.remainder >= ENERGY_ACCUM_RATE) {
      this.remainder -= ENERGY_ACCUM_RATE;
      this.energy = Math.min(this.energy + 1, ENERGY_MAX);
    }
  }
}

// UIPGController::CheckEnergy for the human; AI controllers run it after their decision.
class HumanController extends Controller {
  privateChange(p, game) { game.checkEnergy(p); return false; }
}

class Post extends Thing {
  constructor(px, py, owner) {
    super(T.POST, owner, [px * 6, 0, py * 6], BOX.piece);
    this.armor = this.maxArmor = 1; // armor doubles on activation; base value not read yet
    this.postActive = false;
  }
  // PostSprite::SetPostActive @ 0x1008b880: active posts have twice the armor, and the owner's
  // post counts move from inactive to active.
  setPostActive(on, game) {
    const pl = game.players[this.owner - 1];
    if (pl) { if (on) { pl.activePosts++; pl.inactivePosts--; } else { pl.inactivePosts++; pl.activePosts--; } }
    if (on) this.maxArmor = (this.maxArmor << 1) << 16 >> 16;
    else this.maxArmor = this.maxArmor >> 1;
    this.armor = this.maxArmor;
    this.postActive = on;
  }
}

export class Game {
  constructor({ levels, level = 0, seed = 1, sound = true, gameType = GAME.BASE, aiType = 2,
    timedTicks = 18000, gridWpt = 25, rng = null, lastTime = 0, dt = 0 } = {}) {
    this.gridWpt = gridWpt;
    this.rng = rng ?? new Rng(seed);
    this.soundOn = sound;
    this.gameType = gameType;
    this.aiType = aiType;
    this.settings = levelSettings(levels, level);
    this.level = level;
    this.lastTime = lastTime;   // global 0x100b8a60, kept across levels
    this.dt = dt;               // global 0x100b8a5c
    this.frame = 0;
    this.cam = 0;               // camera heading (degrees), an input
    this.keys = new Set();
    this.events = [];           // sounds and effects for the front end, drained each frame
    this.result = null;         // { winner } once +0xa5c is set
    this.warning = false;       // +0x369
    this.timer = gameType === GAME.TIMED ? timedTicks : 0; // GetGameTimer; start value not read yet
    this.state = STATE.PLAYING;
    this.populate();
  }

  // PowerGridGame::PopulateLevel1 @ 0x1002c420, in order. Steps 4-6 consume random numbers.
  populate() {
    const s = this.settings, size = s.boardSize;
    this.world = new World();
    // Board::InitNewBoard: n = size/4 cells per side, sized with the previous world-per-tile.
    const cells = Math.trunc(size / 4);
    this.world.grid = new AreaGrid(cells, Math.fround(Math.fround(size * this.gridWpt) / cells));
    this.board = new Board(size, this);
    this.players = [];
    const n = Math.min(s.players, 10);
    this.target = this.gameType === GAME.PERCENT ? 66 : 0; // +0x334

    // NewPlayer: the human is player 1.
    const p1 = this.addPlayer(1, new HumanController());
    // CreateOtherPlayer(p, aiType) for p = 2..n.
    for (let p = 2; p <= n; p++) {
      const pl = this.addPlayer(p, new AIController(this.aiType, this.rng, s));
      pl.controller.setTileLocation(pl.home);
      this.attachSensor(pl);
    }
    // For each player: CreateHomeTile, then MakeRobot(0x37) at the home tile centre.
    for (const pl of this.players) {
      const [tx, ty] = pl.home;
      this.board.createHomeTile(pl.owner, tx, ty);
      this.makeRobot(T.HOME, pl.owner, tileCenter2World(tx, ty));
    }
    this.makeTokens(s.tokens);
    this.board.tallyOwnedTiles();
    this.human = p1;
  }

  addPlayer(n, controller) {
    const size = this.settings.boardSize;
    const home = getStartingPosition(this.settings.players, n, size);
    const pl = new Player(n, tileCenter2World(home[0], home[1]));
    pl.home = home;
    pl.controller = controller;
    this.world.add(pl);
    pl.buildBox(this.world);
    this.players.push(pl);
    return pl;
  }

  // MakeTokens @ 0x1003b930: RandomTile until the tile is away from homes and free.
  makeTokens(count) {
    for (let k = 0; k < count; k++) {
      let tx, ty;
      for (;;) {
        tx = this.rng.getRandom(this.settings.boardSize, 'RandomTile x');
        ty = this.rng.getRandom(this.settings.boardSize, 'RandomTile y');
        if (!this.board.nearHomeTile(tx, ty) && !this.board.getToken(tx, ty)) break;
      }
      const tok = this.world.add(new Thing(0x9f, 0, tileCenter2World(tx, ty)));
      tok.token = true;
      tok.buildBox(this.world);
      this.board.addToken(tx, ty, tok);
    }
  }

  // MakeRobot @ 0x10030040: every robot but the home robot draws GetRandom(360) for its heading.
  // Robots other than the home robot get a sensor (AttachSensorToRobot).
  makeRobot(type, owner, pos) {
    const r = new Robot(type, owner, pos);
    r.controller = controllerFor(type, r);
    this.world.add(r);
    r.controller.resetLimits?.(r, this);
    r.buildBox(this.world);
    if (type !== T.HOME) {
      r.rot[1] = Math.fround(this.rng.getRandom(360, 'MakeRobot heading'));
      this.attachSensor(r);
    }
    const pl = this.players[owner - 1];
    if (pl) pl.robots[type]++; // AddRobotToPlayer
    return r;
  }

  attachSensor(target) {
    const s = new Thing(T.SENSOR2, target.owner, target.pos, BOX.sensor);
    s.priority = 1;
    s.controller = new SensorController(target);
    this.world.add(s);
    s.buildBox(this.world);
    return s;
  }

  // ---- hooks the Board calls ----
  makePost(px, py, owner, timed) {
    const post = this.world.add(new Post(px, py, owner));
    post.timed = timed;
    post.buildBox(this.world);
    const pl = this.players[owner - 1];
    if (pl) pl.inactivePosts++; // PostSprite::SetOwner
    return post;
  }
  removeThing(t, effect) {
    if (!t.alive) return;
    const pl = this.players[t.owner - 1];
    if (pl && t.type === T.POST) { if (t.postActive) pl.activePosts--; else pl.inactivePosts--; }
    if (pl && isRobot(t.type)) pl.robots[t.type]--; // RemoveRobotFromPlayer
    this.world.remove(t);
    if (effect) this.emit('effect', { kind: effect, pos: t.pos });
  }
  sound(id, thing) { this.emit('sound', { id, pos: thing?.pos ?? null }); }
  addEnergy(p, n) { this.players[p - 1]?.addEnergyUnits(n * ENERGY_ACCUM_RATE); } // PowerGridGame::AddEnergy
  takeEnergy(p, n, force) { return this.players[p - 1]?.takeEnergy(n, force) ?? false; }
  setGameLoser(p) { const pl = this.players[p - 1]; if (pl) pl.inGame = false; }
  emit(type, data) { this.events.push({ type, frame: this.frame, ...data }); }

  // UIPGController::CheckEnergy @ 0x10077bd0 with ComputeEnergy @ 0x10078620.
  checkEnergy(pl) {
    if (this.result) return;
    pl.pct = energyTick(pl, this.board.getOwnedTiles(pl.owner), this.settings.boardSize, this.dt);
  }

  // ---- one pass of the event loop ----
  step(input = {}) {
    this.frame++;
    this.keys = new Set(input.keys ?? []);
    if (input.cam !== undefined) this.cam = Math.fround(input.cam);
    // Controller::ChangeTime
    let now = input.now;
    if (now === undefined) now = (this.lastTime + (input.dt ?? 0)) >>> 0;
    if (this.lastTime !== 0) this.dt = (now - this.lastTime) >>> 0;
    this.lastTime = now >>> 0;

    // Thing::UpdateThings: slot order, empty slots skipped. A Thing created during the pass is
    // updated this pass only if it lands in a slot after the current one. Things whose controller
    // reports a change rebuild their box and join the changed list (Thing::UpdateThing).
    const list = this.world.things, changed = [];
    for (let i = 0; i < list.length; i++) {
      const t = list[i];
      if (!t || !t.alive || !t.controller) continue;
      if (t.controller.change(t, this) && t.alive) { t.buildBox(this.world); changed.push(t); }
    }
    this.checkForCollisions(changed);
    this.board.tallyOwnedTiles(); // DrawMap during the scene build
    if (this.gameType === GAME.TIMED && !this.result) this.timer = Math.max(0, this.timer - this.dt);
    this.checkGameOver();
    // Game::Update delivers queued clicks after PrivateUpdate.
    for (const c of input.cmds ?? []) this.command(c);
  }

  // ---- input commands (player 1) ----
  command(c) {
    if (this.result || !this.human.inGame) return;
    if (c.click) this.playerClick(c.click, c.tool ?? 0x28);
    else if (c.guide) this.guideRobot(c.guide);
    else if (c.order) {
      const r = this.robotById(c.order.robot);
      if (r && r.owner === 1) r.controller.checkState?.(r, this, c.order.state);
    }
  }

  robotById(id) { for (const t of this.world.each()) if (t.id === id) return t; return null; }

  // PlayerMakeRobot @ 0x10032e20: a click on your own tile buys the chosen robot there; a click
  // on an unowned tile plants a post at World2Tile(click) (Game::PlantPost @ 0x1002f800).
  playerClick(pos, tool) {
    const owner = this.board.getTileOwnerAt(pos);
    if (owner === 1) {
      if (!isRobot(tool) || tool === T.HOME) return;
      const cost = getRobotCost(tool);
      if (this.human.takeEnergy(cost, false)) {
        const r = this.makeRobot(tool, 1, pos);
        this.emit('built', { id: r.id, type: tool });
      }
    } else if (owner === 0) {
      const [px, py] = world2Tile(pos);
      if (this.board.isPostOnMap(px, py)) this.board.plantPost(px, py, 1, 10);
    }
  }

  guideRobot({ robot, angle, ticks }) {
    const r = this.robotById(robot);
    if (r && r.owner === 1) r.controller.guide?.(r, this, angle, ticks);
  }

  // ---- collisions (docs/decompile/collisions.md) ----
  // Thing::CheckForCollisions @ 0x10000f60: each changed Thing tests the Things in the 3 x 3 area
  // cells around it (sensors test the whole list in slot order), with table[type(A)][type(B)].
  checkForCollisions(changed) {
    const grid = this.world.grid;
    for (const A of changed) {
      if (A.id === -1) continue;
      if (A.type === 0x0f || A.type === 0x12 || A.type === T.SENSOR2) {
        for (const B of this.world.things.slice()) if (B) this.testPair(A, B);
        grid.remove(A);
        continue;
      }
      const [ax, az] = A.cell >= 0 ? [A.cell % grid.n, Math.floor(A.cell / grid.n)] : grid.cellOf(A.pos[0], A.pos[2]);
      for (let x = Math.max(ax - 1, 0); x <= Math.min(ax + 1, grid.n - 1); x++) {
        for (let z = Math.max(az - 1, 0); z <= Math.min(az + 1, grid.n - 1); z++) {
          for (const B of grid.cells[x + grid.n * z].slice()) this.testPair(A, B);
        }
      }
    }
  }

  // Thing::CheckThingForCollision @ 0x10001100: inclusive box overlap on all three axes.
  testPair(A, B) {
    if (A === B || A.id === -1 || B.id === -1) return;
    const h = this.handler(A.type, B.type);
    if (!h) return;
    for (let i = 0; i < 3; i++) if (!(A.min[i] <= B.max[i] && B.min[i] <= A.max[i])) return;
    h.call(this, A, B);
  }

  // SetupCollider @ 0x1002e4e0 and AddRobotCollisions @ 0x1003a0f0. Walls are not Things, the
  // whip, bullets, cursor and flail ball are not in the game yet, so their rows are left out.
  handler(a, b) {
    const robot = t => t >= 0x28 && t <= 0x36;
    if (isBuilder(a) && b === T.POST) return this.workerPost;
    if ((a === T.SENSOR || a === T.SENSOR2) && robot(b)) return this.sensorSprite;
    if (!robot(a) || !robot(b) || b < a) return null;
    const same = a === b;
    const striker12 = t => t === 0x2d || t === 0x2e;
    if (isBuilder(a)) {
      if (same) return sameType(this.robotRobot);
      if (striker12(b)) return (A, B) => this.strikerRobot(B, A);
      if (b === 0x2f) return (A, B) => this.robotBoomer(A, B);
      return this.robotRobot;
    }
    if (striker12(a)) {
      if (same) return sameType(this.strikerStriker);
      if (striker12(b)) return this.strikerStriker;
      if (b === 0x2f) return this.strikerBoomer;
      return this.strikerRobot;
    }
    if (a === 0x2f) return same ? this.boomerBoomer : (A, B) => this.robotBoomer(B, A);
    return same ? sameType(this.robotRobot) : this.robotRobot;
  }

  // SensorSprite::Sensor_Sprite @ 0x1008f4f0: report the robot to the sensor's target.
  sensorSprite(sensor, robot) {
    const t = sensor.controller.target;
    if (t && t.alive && t !== robot && t.controller) t.controller.possibleTarget?.(t, robot, this);
  }

  // PieceSprite::ComputeLastVelocity @ 0x1008a740
  lastVelocity(t) {
    const v = this.dt === 0 ? 0 : Math.fround(distance(t.prior, t.pos) / Math.fround(this.dt));
    return [v, angleToTarget(t.prior, t.pos)];
  }

  // PieceSprite::Robot_Robot @ 0x10089390: whoever drove into the other pushes it; otherwise the
  // two block each other through their motion limits.
  robotRobot(A, B) {
    const [vB, dirB] = this.lastVelocity(B), [vA, dirA] = this.lastVelocity(A);
    const toA = angleToTarget(B.pos, A.pos);
    let pushed = false;
    let r = addAngle(toA, -dirB);
    if (r <= 45 || r >= 315) { A.controller.startPush(A, Math.fround(Math.fround(vB * B.mass) * Math.fround(0.3)), dirB); pushed = true; }
    r = addAngle(addAngle(toA, 180), -dirA);
    if (!(45 < r && r < 315)) { B.controller.startPush(B, Math.fround(Math.fround(vA * A.mass) * Math.fround(0.3)), dirA); pushed = true; }
    if (pushed) return;
    if (A.pos[0] <= B.pos[0]) { A.limMax[0] = B.min[0]; B.limMin[0] = A.max[0]; }
    else { B.limMax[0] = A.min[0]; A.limMin[0] = B.max[0]; }
    if (A.pos[2] <= B.pos[2]) { A.limMax[1] = B.min[2]; B.limMin[1] = A.max[2]; }
    else { B.limMax[1] = A.min[2]; A.limMin[1] = B.max[2]; }
  }

  // Striker_Robot @ 0x10030d00
  strikerRobot(S, R) {
    if (S.owner === R.owner) { this.robotRobot(S, R); return; }
    this.strike(S, R);
  }
  // Striker_Striker @ 0x10034a20: A hits B, then B hits A.
  strikerStriker(A, B) {
    if (A.owner === B.owner) { this.robotRobot(A, B); return; }
    this.strike(A, B);
    this.strike(B, A);
  }
  robotBoomer(R, B) { if (R.owner !== B.owner) B.controller.doBoom = true; this.robotRobot(R, B); }
  strikerBoomer(S, B) { if (S.owner !== B.owner) B.controller.doBoom = true; this.strikerRobot(S, B); }
  // Boomer_Boomer @ 0x1008acb0 runs only from one side (a heap address compare); ids stand in.
  boomerBoomer(A, B) {
    if (!(B.id < A.id)) return;
    if (A.owner !== B.owner) { A.controller.doBoom = true; B.controller.doBoom = true; }
    this.robotRobot(A, B);
  }

  strike(a, b) {
    if (a.id === -1 || b.id === -1 || !a.controller.canAttack?.(a)) return false;
    if (b.applyDamage(-a.weapons)) {
      this.emit('effect', { kind: 'explode', pos: b.pos });
      this.sound(isHacker(b.type) ? SND.HACKER_DEATH : SND.BUILDER_DEATH, b);
      this.removeThing(b);
      return true;
    }
    return false;
  }

  // Worker_Post @ 0x10030ac0: a builder touching its owner's post repairs and activates it.
  workerPost(robot, post) {
    if (robot.owner !== post.owner) return;
    post.applyDamage(robot.weapons);
    this.postAffected(post.owner, post, robot);
    const [px, py] = world2Tile(post.pos);
    const ok = this.board.activatePost(px, py, robot.owner);
    this.board.repairPost(px, py);
    if (ok) this.sound(robot.owner === 1 ? SND.ACTIVATE_POST : SND.ENEMY_ACTIVATE_POST, robot);
  }

  // PostAffected @ 0x10035e60: below difficulty 3 an AI owner hears about the actor three times.
  postAffected(owner, post, actor) {
    if (this.aiType === 3 || owner <= 1) return;
    const c = this.players[owner - 1]?.controller;
    for (let k = 0; k < 3; k++) c?.possibleTarget?.(this.players[owner - 1], actor, this);
  }
  // PostAffected2 @ 0x10045370: difficulty 3 owners get PostAttacked instead.
  postAffected2(owner, post, actorType) {
    if (this.aiType !== 3 || owner <= 1) return;
    this.players[owner - 1]?.controller?.postAttacked?.(actorType, post.pos);
  }

  postStateChanged(post, state) { if (state === 0x7d1) this.emit('effect', { kind: 'activate', pos: post.pos }); }
  tilesCaptured(p, n) { if (n) this.emit('captured', { player: p, tiles: n }); }

  // ---- PowerGridGame::CheckGameOver @ 0x10035760 ----
  checkGameOver() {
    if (this.result) return;
    const n = this.players.length;
    let winner = null;
    if (this.gameType === GAME.TIMED) {
      if (this.timer === 0) {
        let best = -1, most = 0;
        for (let i = 0; i < n; i++) {
          const o = this.board.getOwnedTiles(this.players[i].owner);
          if (most < o) { best = i; most = o; }
        }
        winner = best + 1;
        this.loseAllBut(best);
      } else if (this.timer < 0xa8d) this.warning = true;
    } else if (this.gameType === GAME.PERCENT) {
      let best = -1, most = 0;
      for (let i = 0; i < n; i++) {
        const pc = this.players[i].pct >>> 0;
        if (most < pc) { best = i; most = pc; }
      }
      if (most >= this.target) { winner = best + 1; this.loseAllBut(best); }
      else this.warning = most >= this.target - 10;
    }
    if (winner !== null) this.result = { winner };
    if (!this.players[0].inGame) {
      const w = this.players.findIndex((p, i) => i > 0 && p.inGame);
      this.result = { winner: w > 0 ? w + 1 : (this.result?.winner ?? 0) };
    } else if (!this.players.some((p, i) => i > 0 && p.inGame)) {
      this.result = { winner: 1 };
    }
    if (this.result) { this.state = STATE.GAME_OVER; this.emit('gameover', this.result); }
  }

  loseAllBut(keep) {
    this.players.forEach((p, i) => { if (i !== keep) this.playerHasLost(p); });
  }

  // PlayerPieceSprite::PlayerHasLost @ 0x1008c9e0: the board and pieces of a loser go away.
  playerHasLost(p) {
    if (p.hasLost) return;
    this.board.removePlayer(p.owner);
    for (const t of this.world.each()) if (isRobot(t.type) && t.owner === p.owner) this.removeThing(t);
    p.hasLost = true;
  }

  // ---- per-frame state for comparison with the emulator harness ----
  snapshot(full = false) {
    const s = {
      frame: this.frame, now: this.lastTime, dt: this.dt, seed: this.rng.seed, draws: this.rng.draws,
      players: this.players.map(p => ({ n: p.owner, energy: p.energy, rem: p.remainder,
        tiles: this.board.getOwnedTiles(p.owner), pct: p.pct, inGame: p.inGame })),
      robots: [...this.world.each()].filter(t => isRobot(t.type)).map(r => ({
        id: r.id, type: r.type, owner: r.owner, x: r.pos[0], y: r.pos[1], z: r.pos[2], rotY: r.rot[1],
        armor: r.armor, stbl: r.controller.stbl ?? null })),
      board: boardHash(this.board),
      result: this.result,
    };
    if (full) s.cells = Array.from(this.board.owner).map((o, i) => [o, this.board.flags[i]]);
    return s;
  }
}

// The SameType handlers run their inner handler only when objectID(A) < objectID(B).
function sameType(h) { return function (A, B) { if (A.id < B.id) h.call(this, A, B); }; }

// FNV-1a over owner and flag bytes, enough to spot the first frame where boards diverge.
function boardHash(b) {
  let h = 0x811c9dc5;
  for (let i = 0; i < b.count; i++) {
    h = Math.imul(h ^ b.owner[i], 0x01000193);
    h = Math.imul(h ^ b.flags[i], 0x01000193);
  }
  return (h >>> 0).toString(16).padStart(8, '0');
}
