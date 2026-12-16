// PowerGridGame: level setup and the per-frame simulation step. Rendering never writes here.
//
// A replay is a session header plus one record per pass of the original event loop:
//   header: { seed, sound, level, gameType, aiType, timedTicks }
//   frame:  { now, cam?, keys?, cmds? }
// `now` is TickCount() for the pass. The controller clock (Controller::ChangeTime @ 0x1005d7d0)
// sets dt = now - lastTime, except on the first pass, where lastTime is 0 and dt keeps its
// previous value, which starts at 0. A frame may give `dt` instead of `now` for synthetic runs.
// `sound` and `cam` are simulation inputs: guide sounds draw random numbers only with sound on,
// and bored robots turn relative to the camera's heading (docs/decompile/robots.md).
import { Rng } from './rng.js';
import { Board, tileCenter2World, world2Tile } from './board.js';
import { World, Thing, Controller } from './thing.js';
import { Robot, controllerFor } from './robots.js';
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
    super(T.POST, owner, [px * 6, 0, py * 6]);
    this.armor = this.maxArmor = 1; // armor doubles on activation; base value not read yet
    this.postActive = false;
  }
}

export class Game {
  constructor({ levels, level = 0, seed = 1, sound = true, gameType = GAME.BASE, aiType = 2,
    timedTicks = 18000, rng = null, lastTime = 0, dt = 0 } = {}) {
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
    this.board = new Board(size, this);
    this.players = [];
    const n = Math.min(s.players, 10);
    this.target = this.gameType === GAME.PERCENT ? 66 : 0; // +0x334

    // NewPlayer: the human is player 1.
    const p1 = this.addPlayer(1, new HumanController());
    // CreateOtherPlayer(p, aiType) for p = 2..n.
    for (let p = 2; p <= n; p++) {
      this.addPlayer(p, new AIController(this.aiType, this.rng, s));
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
      this.board.addToken(tx, ty, tok);
    }
  }

  // MakeRobot @ 0x10030040: every robot but the home robot draws GetRandom(360) for its heading.
  makeRobot(type, owner, pos) {
    const r = new Robot(type, owner, pos);
    r.controller = controllerFor(type, r);
    this.world.add(r);
    if (type !== T.HOME) r.rot[1] = Math.fround(this.rng.getRandom(360, 'MakeRobot heading'));
    return r;
  }

  // ---- hooks the Board calls ----
  makePost(px, py, owner, timed) {
    const post = this.world.add(new Post(px, py, owner));
    post.timed = timed;
    this.players[owner - 1]?.controller && (post.look = owner);
    return post;
  }
  removeThing(t, effect) { this.world.remove(t); if (effect) this.emit('effect', { kind: effect, pos: t.pos }); }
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

    // Thing::UpdateThings: slot order, empty slots skipped. Inferred: a Thing created during the
    // pass is updated this pass only if it lands in a slot after the current one.
    const list = this.world.things;
    for (let i = 0; i < list.length; i++) {
      const t = list[i];
      if (!t || !t.alive || !t.controller) continue;
      t.controller.change(t, this);
    }
    this.checkForCollisions();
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

  // ---- collisions ----
  // Thing::CheckForCollisions runs once per frame after every Thing has moved. The collision
  // manager's pair order and box sizes are not mapped yet (gridz-reference.md, open item 2), so
  // pairs here run in collection order with a provisional radius. Handlers are transcribed.
  checkForCollisions() {
    const things = this.world.things.filter(t => t && t.alive);
    const robots = things.filter(t => isRobot(t.type));
    const posts = things.filter(t => t.type === T.POST);
    for (const r of robots) {
      if (!r.alive) continue;
      if (isBuilder(r.type)) {
        for (const p of posts) if (p.alive && near(r, p, 1.5)) this.workerPost(r, p);
      }
      for (const o of robots) {
        if (o === r || !o.alive || !r.alive) continue;
        if (near(r, o, SENSOR_RANGE)) r.controller.possibleTarget?.(r, o, this);
      }
    }
    // Striker against robot (Striker_Robot @ 0x10030d00, Striker_Striker @ 0x10034a20).
    for (const a of robots) {
      if (!a.alive || !isStriker(a.type)) continue;
      for (const b of robots) {
        if (b === a || !b.alive || !a.alive || b.owner === a.owner || !near(a, b, 2)) continue;
        if (isStriker(b.type)) { if (this.strike(a, b) | this.strike(b, a)) continue; }
        else this.strike(a, b);
      }
    }
  }

  strike(a, b) {
    if (!a.alive || !b.alive || !a.controller.canAttack?.(a)) return false;
    if (b.applyDamage(-a.weapons)) {
      this.emit('effect', { kind: 'explode', pos: b.pos });
      this.sound(isBuilder(b.type) ? SND.BUILDER_DEATH : isHacker(b.type) ? SND.HACKER_DEATH : SND.BUILDER_DEATH, b);
      this.world.remove(b);
      return true;
    }
    return false;
  }

  // Worker_Post @ 0x10030ac0: a builder touching its owner's post repairs and activates it.
  workerPost(robot, post) {
    if (robot.owner !== post.owner) return;
    post.applyDamage(robot.weapons);
    const [px, py] = world2Tile(post.pos);
    const ok = this.board.activatePost(px, py, robot.owner);
    this.board.repairPost(px, py);
    if (ok) this.sound(robot.owner === 1 ? SND.ACTIVATE_POST : SND.ENEMY_ACTIVATE_POST, robot);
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
    for (const t of this.world.each()) if (isRobot(t.type) && t.owner === p.owner) this.world.remove(t);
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

// Provisional sensor reach until the collision boxes are mapped.
const SENSOR_RANGE = 12;
function near(a, b, r) {
  const dx = a.pos[0] - b.pos[0], dz = a.pos[2] - b.pos[2];
  return dx * dx + dz * dz <= r * r;
}

// FNV-1a over owner and flag bytes, enough to spot the first frame where boards diverge.
function boardHash(b) {
  let h = 0x811c9dc5;
  for (let i = 0; i < b.count; i++) {
    h = Math.imul(h ^ b.owner[i], 0x01000193);
    h = Math.imul(h ^ b.flags[i], 0x01000193);
  }
  return (h >>> 0).toString(16).padStart(8, '0');
}
