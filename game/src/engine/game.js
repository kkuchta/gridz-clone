// PowerGridGame: level setup and the per-frame simulation step. Rendering never writes here.
//
// A replay is a session header plus one record per pass of the original event loop:
//   header: { seed, sound, level, gameType, aiType, bulletSeeds? }
//   (bulletSeeds: the bullet pool's 50 starting seeds, for a level a capture reached by winning)
//   frame:  { now, keys?, mouse?, click?, down?, cmds?, nextLevel? }
// `now` is TickCount() for the pass. The controller clock (Controller::ChangeTime @ 0x1005d7d0)
// sets dt = now - lastTime, except on the first pass, where lastTime is 0 and dt keeps its
// previous value, which starts at 0. A frame may give `dt` instead of `now` for synthetic runs.
// `keys` are the Mac key codes held during the pass (GetCurrentKeyboardSnapShot): the arrows
// (KEY) slide the human's piece, and the camera follows it (docs/decompile/player.md).
// `mouse` is the game's mouse point (+0x30) during the pass, [h, v] in screen pixels (the 640 x 480
// screen, menu bar included). The original samples it at the end of the previous pass; it stays
// put until a frame gives a new one. `click` is the point of a mouseDown that DoClick handled
// before this pass, and `down` says whether the button is still held (StillDown) when the pass
// ends; it defaults to false.
// `nextLevel: { bulletSeeds? }` leaves the ended level through its summary screen's button before
// the pass (see nextLevel).
// `sound` is an input too: guide sounds draw random numbers only with sound on.
import { Rng } from './rng.js';
import { viewListTop, VIEW_LIST_SLOTS, VIEW_LIST_STEP } from './view-list.js';
import { Heap, SIZE, ROBOT_CONTROLLER, block } from './heap.js';
import { Board, tileCenter2World, world2Tile } from './board.js';
import { World, Thing, Controller, AreaGrid, SensorController, ShadowController, BOX, fastSin, fastCos } from './thing.js';
import { makeCursor, makePalette, paletteButtonAt, inView, radarPoint, toolType, TOOL_POST, TOOL_SELECT, DEFAULT_ROBOT_CHOICES, viewRect, DEFAULT_CONTROLS, CTL } from './ui.js';

const f32 = Math.fround;

// Mac virtual key codes the piece reads: SetDefaultControls @ 0x1000c200, plus Shift and Caps Lock.
export const KEY = { LEFT: 0x7b, RIGHT: 0x7c, DOWN: 0x7d, UP: 0x7e, SHIFT: 0x38, CAPS: 0x39 };

// PGCamera's CameraController @ 0x1006fa90, a FollowController on the human's piece: the piece's
// rotation, and its position moved by (0, 5, 0) in the piece's frame. The piece never turns, so
// that is +5 in y with heading 0 (roll -(5 * spin) = -0). The camera is priority 1 (slot 256 on),
// so it updates after the piece and sees this frame's move.
class CameraController extends Controller {
  privateChange(cam, g) {
    const p = g.human.pos;
    cam.pos = [f32(p[0] + 0), f32(p[1] + 5), f32(p[2] + 0)];
    cam.rot = [g.human.rot[0], g.human.rot[1], -0];
    return true;
  }
}
import { Robot, controllerFor, angleToTarget, addAngle, distance } from './robots.js';
import { AIController, ROBOT_COMMANDS } from './ai.js';
import { levelSettings, customSettings } from './levels.js';
import { TRAIL_SCRIPT, POST_SCRIPTS, TOKEN_SCRIPT, BLADE_SCRIPT } from './scripts.js';
import { makeBulletPool } from './bullets.js';
import { RobotOptions } from './robot-options.js';
import { energyTick, fmadds } from '../../../re/reference/gridz.mjs';
import {
  T, GAME, STATE, SND, START_ENERGY, ENERGY_ACCUM_RATE, ENERGY_MAX,
  getRobotCost, getEnergyCost, getStartingPosition, isBuilder, isRobot, isHacker, robotLevel,
} from './constants.js';

// TokenController @ 0x10079c30, a SpinController turning y at 6 degrees a tick, on Token Control.
// Each update it reads the owner of the tile under the token: owned sends state 0x7d1, whose
// method 701 credits that owner (AddToken, sound 0x6987); unowned sends 0x7d2, whose method 702
// debits the owner it was credited to (RemoveToken, sound 0x6988) before +0x7e is cleared. A tile
// taken straight from one owner by another sends 0x7d1 again, which the script ignores.
// The token's transfer mode is `t.modeOwner`: the player whose colour SetTransferMode put in it
// (GetPlayerColor(owner) | 0x24), or 0 for the plain 0x24 that draws it red. A new animation step
// puts back the plain mode: a capture or a freeing (CheckState changes the list) or the step's
// deadline (+0x22, `controller.nextStep`, ten ticks on) reached on this update.
class TokenController extends Controller {
  constructor() { super(); this.script = TOKEN_SCRIPT; this.player = 0; } // +0x7e
  privateChange(t, g) {
    const o = g.board.getTileOwnerAt(t.pos);
    const list = this.alst;
    if (o === 0) { this.checkState(t, g, 0x7d2); this.player = 0; }
    else { t.modeOwner = o; this.player = o; this.checkState(t, g, 0x7d1); }
    if (this.alst !== list) t.modeOwner = 0;
    const d = f32(g.dt * 6);
    t.rot = [addAngle(t.rot[0], 0), addAngle(t.rot[1], d), addAngle(t.rot[2], 0)];
    return true;
  }
  checkNextStep(t, g) {
    if (g.lastTime >= this.nextStep) t.modeOwner = 0;
    super.checkNextStep(t, g);
  }
  doMethod(t, g, m) {
    const pl = g.players[this.player - 1];
    if (m === 702) { g.sound(SND.LOSE_TOKEN); if (pl) pl.tokensCaptured = (pl.tokensCaptured - 1) << 16 >> 16; }
    else if (m > 700 && m < 702) { g.sound(SND.CAPTURE_TOKEN); if (pl) pl.tokensCaptured = (pl.tokensCaptured + 1) << 16 >> 16; }
  }
}

// The home robot's eyes (MakeRobot case 0x37, Maker 0x9f / 0x2b): a SpinController that also
// follows the home robot 3 units up and turns y at 3.75 degrees a tick (0x100ab1c4 + 0x54).
class HomeEyesController extends Controller {
  constructor(home) { super(); this.target = home; }
  privateChange(t, g) {
    if (!this.target.alive) return false;
    t.pos = [this.target.pos[0], f32(this.target.pos[1] + 3), this.target.pos[2]];
    t.rot = [t.rot[0], addAngle(t.rot[1], f32(g.dt * 3.75)), t.rot[2]];
    return true;
  }
}

// A SensorSprite2 made with no target (the home robot's): FollowController::PrivateChange has
// nothing to follow, so it never changes and never tests collisions.
class IdleSensorController extends Controller {
  privateChange() { return false; }
}

// A FollowController on the camera at distance (0, -5, -12) in the camera's frame: on the title
// screen, facing 180, play-1 logs it at (23.9994, 10, 5.6) for the camera at (24, 15, -6.4); in
// play, at (45, 6, 33) and then (39, 6, 39) a pass after the camera reaches (45, 11, 45), (39, 11, 51).
class CameraFollowController extends Controller {
  constructor(camera) { super(); this.camera = camera; }
  privateChange(t) {
    const c = this.camera, a = c.rot[1], sn = fastSin(a), cs = fastCos(a);
    t.pos = [f32(c.pos[0] + f32(-12 * sn)), f32(c.pos[1] - 5), f32(c.pos[2] + f32(-12 * cs))];
    return true;
  }
}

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
    this.gauge = START_ENERGY;   // the energy gauge's number, VerticalGuageDirect +0x15a
    this.robots = new Int16Array(0x38); // +0x110 + 2*type (AddRobot / RemoveRobot)
    this.activePosts = 0;        // +0x182
    this.inactivePosts = 0;      // +0x180
    this.tokens = 0;             // +0x184, carried in (SetTokens from the token bank)
    this.tokensCaptured = 0;     // +0x186, held on this level (AddToken / RemoveToken)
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

// UIPGController::PrivateChange @ 0x10077930 for the human's piece (docs/decompile/player.md).
// AI controllers run CheckEnergy after their decision instead.
// BladeController @ 0x1006fbc0 (a SpinController that moves): each update it turns the blade
// 2.5 x (dt + 3) degrees, sets its velocity to (0, 0.03, -0.2) in its own frame, and deletes it
// once more than 45 ticks have passed (+0x7e). Like any Thing without the always-update flag it
// updates only while the camera wakes it, so an off-screen blade stays where MakeBlade left it.
class BladeController extends Controller {
  constructor() { super(); this.script = BLADE_SCRIPT; this.ticks = 0; }
  privateChange(t, g) {
    t.rot[1] = addAngle(t.rot[1], f32(f32(2.5) * (g.dt + 3)));
    t.impetusTo([0, 0.03, -0.2]);
    this.ticks = (this.ticks + g.dt) >>> 0;
    if (this.ticks > 45) g.removeThing(t);
    return false;
  }
}

class HumanController extends Controller {
  constructor() {
    super();
    this.countdown = 2;  // +0xb6: the first update does not move
    this.limits = null;  // the piece's limits, stored by the previous LimitMotion's ResetLimits
  }
  privateChange(p, g) {
    let changed = false; // the first update returns a stale register; treat it as unchanged
    if (--this.countdown < 1) {
      this.countdown = 0;
      // UI3DController::PrivateChange: the spin flags are off, then ComputeMoveRates @ 0x10073740
      // and MoveBy relative to rotation 0. The distance does not depend on dt.
      const k = g.keys;
      let rx = f32(0.3), rz = f32(0.3);
      if (k.has(KEY.SHIFT)) { rx = f32(rx * 2); rz = f32(rz * 2); }
      if (k.has(KEY.CAPS)) { rx = f32(rx * 2); rz = f32(rz * 2); }
      const c = g.controls;
      const dx = k.has(c[CTL.RIGHT]) ? rx : k.has(c[CTL.LEFT]) ? -rx : 0;
      const dz = k.has(c[CTL.DOWN]) ? rz : k.has(c[CTL.UP]) ? -rz : 0;
      p.pos[0] = f32(p.pos[0] + f32(dx * 4));
      p.pos[2] = f32(p.pos[2] + f32(dz * 4));
      changed = true;
    }
    if (p.inGame) g.checkEnergy(p);
    this.limitMotion(p, g);
    return changed;
  }
  // LimitMotion @ 0x10077aa0: clamp x and z to the previous frame's limits, widened in z by
  // ExpandLimits @ 0x100780d0 by tiles that depend on the screen mode (table 0x100ab374 + 8):
  // 3.2 and 1.075 for mode 4, 4.0 and 0.85 for 5, 4.8 and 0.72 for 6; modes 2 and 3 leave them.
  // The first call has no limits yet; the home-tile move that follows overwrites x and z anyway.
  limitMotion(p, g) {
    const prev = this.limits, wpt = 6, m = f32(g.settings.boardSize * wpt);
    this.limits = [[0, 0], [m, m]]; // ResetLimits: the world limits (x, z)
    if (!prev) return;
    const [a, b] = EXPAND_LIMITS[g.screenMode] ?? [0, 0];
    const lo = [prev[0][0], a ? fmadds(f32(a), wpt, prev[0][1]) : prev[0][1]];
    const hi = [prev[1][0], b ? fmadds(f32(b), wpt, prev[1][1]) : prev[1][1]];
    if (p.pos[0] < lo[0]) p.pos[0] = lo[0];
    if (p.pos[2] < lo[1]) p.pos[2] = lo[1];
    if (p.pos[0] > hi[0]) p.pos[0] = hi[0];
    if (p.pos[2] > hi[1]) p.pos[2] = hi[1];
  }
}

const EXPAND_LIMITS = { 4: [3.2, 1.075], 5: [4.0, 0.85], 6: [4.8, 0.72] };

// A pooled TrailSprite (SpriteGame::BuildTrails @ 0x1002a290): Thing type 1 at priority 1,
// so while in use it holds a slot from 256 up, where sensors and bullets also go. It does not
// always update, so it plays only while the camera wakes it. Pool trails were made at start and
// keep their GDCObject id; the ids here are out of the robots' range and never compared.
class Trail extends Thing {
  constructor(id) {
    super(1, 0, [0, 0, 0]);
    this.trailId = id;
    this.throwOwner = 0; // owner whose colour a thrown spark or part takes, for drawing
    this.priority = 1;
    this.alive = false;
    this.moves = true; // TrailController's constructor sets +0x12
    this.controller = new TrailController();
  }
}

// TrailController::PrivateChange @ 0x1006bcf0. A trail at or below y = 0 takes state 0x6ad and
// does not count as changed. Otherwise it follows its target while that still exists
// (FollowController::PrivateChange; the offset is not turned with the target), falls if it uses
// gravity, counts down its ticks, and at 0 takes state 0x6a5, which starts its animation.
const GRAVITY = f32(0.0021777779329568148); // 0x100b275c
class TrailController extends Controller {
  constructor() {
    super();
    this.script = TRAIL_SCRIPT;
    this.target = null; this.targetId = -1; this.follow = [0, 0, 0]; this.ticks = 0;
    this.gravity = false; // +0xa8, UseGravity
  }
  privateChange(t, g) {
    if (!(t.pos[1] > 0)) { this.checkState(t, g, 0x6ad); return false; }
    if (this.target && this.target.id !== this.targetId) this.target = null; // CheckTarget
    if (this.target) t.pos = this.target.pos.map((v, i) => f32(v + this.follow[i]));
    // Controller::ApplyGravity @ 0x1005ee30: ImpetusBy(0, -(0.0021777779 x dt), 0).
    if (this.gravity) t.vel[1] = f32(t.vel[1] - f32(GRAVITY * f32(g.dt)));
    if (this.ticks > 0) this.ticks = (this.ticks - g.dt) << 16 >> 16;
    if (this.ticks < 1) { this.ticks = 0; this.checkState(t, g, 0x6a5); }
    return true;
  }
  doMethod(t, g, m) { if (m === 700) g.releaseTrail(t); }
}

const BLIP_SCRIPT = { stbl: { 1000: { method: 0, arg: 0, states: {} } },
  alst: { 1000: [0, 1, 2, 3, 2, 1, 0].map((f, i) => [5, 0, 0, 1, i === 6 ? 700 : 0, 0, f]) } };
class BlipController extends Controller {
  constructor() { super(); this.script = BLIP_SCRIPT; }
  doMethod(t, g, m) { if (m === 700) g.removeThing(t); }
}

class Post extends Thing {
  constructor(px, py, owner, armor) {
    // Board::PlantPost and ForcePlantPost move the (0, 0) corner's post to (0.01, 0.01), so it
    // still gets an area cell (a Thing at exactly x = 0, z = 0 never does).
    const c = px === 0 && py === 0 ? 0.01 : 0;
    super(T.POST, owner, [px * 6 + c, 0, py * 6 + c], BOX.piece);
    this.armor = this.maxArmor = armor; // set by Board::PlantPost; doubles on activation
    /** @type {Game | null} */ this.game = null; // for the radar blip (makeHackerBlip)
    this.postActive = false;
    // Power Pole N Control: 0x7d1 (activated) loops Alst 1001's frames 0-9 then 4-9, 0x7d3 (hit)
    // holds Alst 1002, 0x7d4 (repaired) restarts Alst 1001. Posts do not always update, so the
    // animation steps only on passes the camera has the post awake. The ten poles' scripts
    // differ only in Alst 1002's frame, so every post runs Pole 1's; see frame().
    this.controller = new Controller();
    this.controller.script = POST_SCRIPTS[0];
  }
  // PostSprite::ApplyDamage @ 0x1008bef0: with Hacker Blips on, damage to one of the human's
  // posts first makes a blip on the radar at its map location.
  applyDamage(n) {
    if (n < 0 && this.game?.blips && this.owner === 1) this.game.makeHackerBlip(this);
    return super.applyDamage(n);
  }
  // The picture of Power Pole `pole` (1-10) the post shows now.
  frame(pole = 1) { const c = this.controller; return POST_SCRIPTS[pole - 1].alst[c.alst][c.idx][6]; }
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
  /** @param {{ levels?: object[], [option: string]: any }} [options] */
  constructor({ levels, level = 0, seed = 1, sound = true, gameType = GAME.BASE, aiType = 2,
    rng = null, lastTime = 0, dt = 0, bulletSeeds = undefined, tokens = [0],
    robotChoices = DEFAULT_ROBOT_CHOICES, timedPosts = false, blips = false, screenMode = 4, screen = undefined, controls = DEFAULT_CONTROLS, custom = null, resume = false, firstObjectId = undefined, art = null } = {}) {
    this.rng = rng ?? new Rng(seed);
    // The object id counter at the first level's setup: 363 after ⌘O, New Game and OK; a capture
    // that reached the game another way gives its own (play-1 and hacker-1 start at 364).
    this.firstObjectId = firstObjectId;
    // The art earlier games of the session made (collisions.md "Object ids"): it is never freed,
    // so a later New Game makes only what is new to the session. Plain data, so a replay keeps it.
    this.artMade = art && { players: art.players, tokens: art.tokens, buttons: new Set(art.buttons), winSummary: !!art.winSummary };
    // GDCPrefs::GetScreenMode as the game reads it (the options screen's monitor, 2-6, after
    // Window::CheckScreenMode clamps it to the display's width / 160). It widens the piece's z
    // limits (ExpandLimits) as well as the view, so replays record it.
    this.screenMode = screenMode;
    // The control table the palette and scrolling keys come from; an input's `controls` replaces
    // it (the Controls menu).
    this.controls = controls;
    // The 3D view's screen rect and the Console's offset; `screen` is a display larger than the
    // mode's own (a capture's stand-in machine).
    this.view = viewRect(screenMode, screen);
    this.heap = new Heap(); // addresses for the blacklist (heap.js)
    // Camera::Init's view list, made once in Game::Setup: its capacity and, once it has grown,
    // its two arrays' blocks (the first ones predate the model).
    this.viewSlots = VIEW_LIST_SLOTS;
    this.viewArrays = null;
    this.soundOn = sound;
    this.gameType = gameType;
    this.aiType = aiType;
    this.levels = levels;
    this.timedPosts = timedPosts; // the setup screen's Timed Nodes box (Board::SetTimedPosts)
    this.blips = blips; // its Hacker Blips box (PostSprite::SetPostBlipState)
    // +0xa78, the token bank: item p - 1 is what player p carries into the next level. A new game
    // starts it at the player screen's token count (MakeTokenButtons adds 0 when it is empty).
    this.tokenBank = tokens.slice();
    this.robotChoices = robotChoices.slice(); // +0xa9c, the palette's six robot slots
    this.options = null;        // the robot options screen while it is up
    this.lastTime = lastTime;   // global 0x100b8a60, kept across levels
    this.dt = dt;               // global 0x100b8a5c
    this.frame = 0;
    this.keys = new Set();      // Mac key codes held this pass, an input
    this.mouse = [-1, -1];      // +0x30, the mouse point [h, v] the pass sees, an input
    this.events = [];           // sounds and effects for the front end, drained each frame
    // A custom game ({ boardSize, enemies } from the Custom Level screen) is one level built by
    // AnotherLevel's custom branch, then CheckRobotOptions, as its OK (method 0x1ba) runs them.
    this.custom = custom && customSettings(custom, this.tokenBank[0] ?? 0, this.rng);
    // A saved campaign resumed from the Saved Game screen goes through CheckRobotOptions too
    // (its OK is method 0x1ba); a new game's bank is empty, so it starts the level directly.
    if (this.custom || resume) { this.level = level; this.checkRobotOptions(level, bulletSeeds); }
    else this.loadLevel(level, bulletSeeds);
  }

  // LoadNextLevel @ 0x1003f070 reads the level's record; PopulateLevel1 then builds a new board,
  // players, palette and pools. The clock (lastTime, dt) and the random stream carry over.
  loadLevel(level, bulletSeeds) {
    this.settings = this.custom ? { ...this.custom, robotLevels: this.custom.robotLevels.slice() } : levelSettings(this.levels, level);
    this.level = level;
    this.tool = TOOL_POST;      // +0x2f8, the palette tool's state
    this.pressed = null;        // +0x26, the palette button the mouse went down on
    this.pressedFrame = 0;
    this.dragFlag = false;      // +0x368, a selector drag is under way
    this.movedHome = false;     // +0xbf5, MovePlayerToHomeTile has run
    this.result = null;         // { winner } once +0xa5c is set
    this.warning = false;       // +0x369
    // StartGame @ 0x1002c000: a timed game's clock (+0x338) starts at (trunc(size / 8)² + 1) · 3600
    // ticks: 7200 on 8 tiles, 18000 on 16, 61200 on 32.
    this.timer = this.gameType === GAME.TIMED ? (Math.trunc(this.settings.boardSize / 8) ** 2 + 1) * 3600 : 0;
    this.state = STATE.PLAYING;
    this.gauges = [1, 1, 1, 1, 1]; // the Console coil's five AnimGauge ratios (+0x156), 1.0 when built
    this.bulletSeeds = bulletSeeds; // the pool's 50 starting seeds, when a capture gives them
    this.populate();
  }

  // The summary screen's button once a level ends: after a win, ShowGameSummery @ 0x1003f2d0 has
  // advanced the saved level (SavedGameFile::NextLevel) and offers Next Level (state 0x354);
  // after a loss it offers Try Again (0x355) on the same level. A later level's bullet seeds
  // depend on the heap the earlier levels left, so a replay supplies them.
  // Both buttons run method 0x1ba: AnotherLevel, then CheckRobotOptions @ 0x1003eea0, which with
  // fewer than 5 banked tokens resets the robot choices to builder, striker and hacker I and
  // starts the level, and otherwise shows the robot options screen (robot-options.js) first.
  nextLevel(bulletSeeds) {
    // AnotherLevel @ 0x10040290 ends the campaign after the last record; stay on it.
    const level = Math.min(this.level + (this.result?.winner === 1 ? 1 : 0), this.levels.length - 1);
    this.checkRobotOptions(level, bulletSeeds);
  }

  // CheckRobotOptions @ 0x1003eea0.
  checkRobotOptions(level, bulletSeeds) {
    if ((this.tokenBank[0] ?? 0) < 5) {
      this.robotChoices = DEFAULT_ROBOT_CHOICES.slice();
      this.loadLevel(level, bulletSeeds);
      return;
    }
    this.options = new RobotOptions(this.tokenBank[0], this.robotChoices, level, bulletSeeds);
    this.initSoundSet(1003); // ShowRobotOptions: the Robot Choices sound set
  }

  // A pass on the robot options screen: the clock runs, and only its buttons take clicks. OK
  // (method 0x1bd) keeps the choices and loads the level; Cancel goes back to the title (the
  // main menu, 0x193, is not ported).
  optionsPass(input) {
    const o = this.options;
    o.step(this, input);
    if (o.done === 'ok') {
      this.options = null;
      this.robotChoices = o.choices;
      this.initSoundSet(1000); // StartGame
      this.loadLevel(o.level, o.bulletSeeds);
    } else if (o.done === 'cancel') {
      this.options = null;
      this.emit('quit', {});
    }
  }

  // PowerGridGame::PopulateLevel1 @ 0x1002c420, in order. Steps 4-6 consume random numbers.
  populate() {
    const s = this.settings, size = s.boardSize;
    // The Thing list's capacity and the object id counter carry across levels.
    const old = this.world;
    this.world = new World(old?.capacity, old?.nextId ?? this.firstObjectId);
    if (old?.wrapped) this.world.wrapped = true;
    const firstId = this.world.nextId;
    // TrailSprite's pool (0x100b8ac4), last in first out: BuildTrails(0x40) makes 1 + 64 trails.
    this.trails = Array.from({ length: 65 }, (_, i) => new Trail(0x10000 + i));
    // BulletSprite's pool (0x100b8ae0), rebuilt each level; shots take the last one.
    this.bullets = makeBulletPool(this.bulletSeeds);
    // PowerGridGame::Setup creates the camera before any level Thing, so it takes slot 256.
    this.camera = new Thing(0x0f, 0, [0, 0, 0], BOX.camera);
    this.camera.priority = 1;
    this.camera.offset = [0, 0, -50];
    this.camera.force = true;
    this.camera.alwaysUpdates = true;
    this.camera.controller = new CameraController();
    this.world.add(this.camera);
    // The 3D cursor (TestCursor3dSprite): priority 2, so it updates after the camera.
    // The original's level setup also files UI Things in the global list: the console's gauges,
    // its text lines, followers, and parts left by the robot previews. They have no controller and
    // sit unseen at the origin, but they hold slots, which decides where robots land and so the
    // update order (collisions.md "Level setup leaves 10n + 63 priority-0 Things", E19).
    const ui = (type, pri = 0) => { const t = new Thing(type, 0, [0, 0, 0]); t.priority = pri; return this.world.add(t); };
    ui(0x12, 2); // FastBoard
    this.cursor = this.world.add(makeCursor());
    ui(2, 3); ui(0x11, 3); // FollowController sprites
    // Area grid: n = size/4 cells per side of 24 units (Ground::LoadMap sizes it at 6 per tile).
    const cells = Math.trunc(size / 4);
    this.world.grid = new AreaGrid(cells, Math.fround(Math.fround(size * 6) / cells));
    this.board = new Board(size, this);
    this.board.timedPosts = this.timedPosts;
    this.players = [];
    const n = Math.min(s.players, 10);
    this.target = this.gameType === GAME.PERCENT ? 66 : 0; // +0x334

    // NewPlayer @ 0x10030ff0: the human is player 1. Offline its piece starts 6 up, 3 units in
    // from the far corner, until MovePlayerToHomeTile runs after the first frame's updates.
    const p1 = this.human = this.addPlayer(1, new HumanController());
    ui(2); ui(2); ui(2); // EnergyBarDirect, VerticalGuageDirect, Foreground
    const far = f32(f32(size * 6) - 3);
    p1.pos = [far, 6, far];
    p1.buildBox(this.world);
    // CreateOtherPlayer(p, aiType) for p = 2..n.
    for (let p = 2; p <= n; p++) {
      const pl = this.addPlayer(p, new AIController(this.aiType, this.rng, s));
      pl.controller.setTileLocation(pl.home);
      // CreateOtherPlayer sizes the piece's sensor with SetBLLnFUROffsets to (12, 12, 8) each way
      // (0x100a4160 + 0x6c, + 0x70).
      this.attachSensor(pl, [[-12, -12, -8], [12, 12, 8]]);
      ui(2); // VerticalGuageDirect
    }
    // TestCursor3dSprite, after MakePlayerHooks: the selector's rectangle segments and sensor.
    this.cursor.controller.makeRect(this.world, this.cursor);
    // MakePalette: 10 buttons, each drawing its door timer.
    this.palette = makePalette(this.rng, this.robotChoices, getRobotCost);
    // The first Sprite_gdc here follows the camera 5 below and 12 ahead (play-1's camera log), a
    // pass behind since it updates first; it files at the camera's depth for draw order.
    const follower = ui(0x11);
    follower.controller = new CameraFollowController(this.camera);
    for (let k = 0; k < 6; k++) ui(2); ui(0x24); for (let k = 0; k < 9; k++) ui(0x11);
    for (let k = 0; k < 30; k++) ui(2);
    // For each player: CreateHomeTile, then MakeRobot(0x37) at the home tile centre.
    for (const pl of this.players) {
      const [tx, ty] = pl.home;
      this.board.createHomeTile(pl.owner, tx, ty);
      this.makeRobot(T.HOME, pl.owner, tileCenter2World(tx, ty));
    }
    this.makeTokens(s.tokens);
    ui(2); ui(2);
    // Setup's GDCObjects, Things and others; the ids the engine has not used go to the others
    // (collisions.md "Object ids"). The art is made on first use and never freed, so a later level
    // of the game makes only what is new to it: art for player numbers the game has not had (13
    // each), and the token art on its first level with tokens. The area grid takes 1 + c² ids, and
    // twice that on the first level (boards 8 and 32 confirmed).
    const t = s.tokens, area = 1 + Math.trunc(size / 4) ** 2, art = this.artMade;
    // MakePalette's first button from each robot's template makes that template's art (1 id); the
    // first-level count includes the default three. A custom level makes no saved-game record (-1)
    // and not the text line before the homes (-4).
    const buttons = new Set(art?.buttons);
    for (const r of this.robotChoices) if (r) buttons.add(r);
    const buttonArt = buttons.size - (art?.buttons.size ?? 3);
    // A later game's first level pays the later-level count plus its saved-game record (win-1's
    // second game: 680 on board 8 with 2 players and 3 tokens).
    const record = art && !old && !this.custom ? 1 : 0;
    const ids = buttonArt + record + (!art
      ? 1259 + 2 * area + 42 * n + 4 * t + (t > 0 ? 10 : 0) - (this.custom ? 5 : 0)
      : 604 + area + 29 * n + 4 * t + 13 * Math.max(0, n - art.players) + (t > 0 && !art.tokens ? 10 : 0));
    this.artMade = { players: Math.max(n, art?.players ?? 0), tokens: t > 0 || !!art?.tokens, buttons, winSummary: !!art?.winSummary };
    this.world.skipIds(((firstId + ids - this.world.nextId) & 0x7fff));
    this.world.playing = true;
  }

  addPlayer(n, controller) {
    const size = this.settings.boardSize;
    const home = getStartingPosition(this.settings.players, n, size);
    const pl = new Player(n, tileCenter2World(home[0], home[1]));
    pl.home = home;
    pl.controller = controller;
    pl.tokens = (this.tokenBank[n - 1] ?? 0) << 16 >> 16; // NewPlayer, CreateOtherPlayer: SetTokens(item n - 1)
    pl.alwaysUpdates = true; // NewPlayer, CreateOtherPlayer
    this.world.add(pl);
    pl.buildBox(this.world);
    this.players.push(pl);
    return pl;
  }

  // PowerGridGame::SavePlayerTokens @ 0x1003ba90, from ShowGameSummery when player 1 won: the
  // bank is cleared, then each player in order adds what it carried plus what it captured.
  savePlayerTokens() {
    this.tokenBank = this.players.map(p => (p.tokens + p.tokensCaptured) << 16 >> 16);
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
      // A PieceSprite (Maker class 0x9f, template 0x5f); Sprite_gdc::__ct gives it type 0x11.
      const tok = this.world.add(new Thing(0x11, 0, tileCenter2World(tx, ty)));
      tok.token = true;
      tok.modeOwner = 0;
      tok.controller = new TokenController();
      tok.buildBox(this.world);
      this.board.addToken(tx, ty, tok);
    }
  }

  // MakeRobot @ 0x10030040: robots other than the home robot get a sensor (AttachSensorToRobot)
  // and draw GetRandom(360) for their heading. AttachSensorToRobot @ 0x10042660 sets the
  // sensor's follow distance to (0, 2, 0), so it rides 2 above the robot, and sizes its box to
  // +-(level + 1) * 4.5 in x and z (0.75 world-per-tile, 0x100b7744) and +-2 in y (SetBLLnFUROffsets): each class's case subtracts its own base (0x26 for builders, 0x2b
  // for strikers, 0x30 for hackers), so every level-1 robot senses 9 units around it.
  makeRobot(type, owner, pos) {
    const r = new Robot(type, owner, pos);
    r.pieceSprite = type !== 0x36; // Maker class 0x9f; Hacker 5 is a FlailPieceSprite (0xa1)
    // Maker::Make allocates the piece (Hacker 5's a FlailPieceSprite), then its controller
    // (heap.js). Hacker 5's controller makes its flail ball as it attaches.
    this.allocate(r, type === 0x36 ? SIZE.flail : SIZE.piece, ROBOT_CONTROLLER[type]);
    r.controller = controllerFor(type, r);
    // Parts made with the controller, such as Hacker5's flail ball, join the Thing list before the
    // robot does, so they take the lower slot (enslaver-2's camera wakes each ball just before its
    // hacker).
    r.controller.attach?.(r, this);
    this.world.add(r);
    r.controller.resetLimits?.(r, this);
    r.buildBox(this.world);
    if (type === T.HOME) this.makeHomeParts(r);
    if (type !== T.HOME) {
      const k = f32(f32(4.5) * (robotLevel(type) + 1));
      this.attachSensor(r, [[-k, -2, -k], [k, 2, k]], [0, 2, 0]);
      // Builder 5 and Hacker 5 hover, so they get a shadow (Make 0xb2, template 0x4a) after it.
      if (type === 0x2c || type === 0x36) this.makeShadow(r);
      r.controller.attachArm?.(r, this); // the Enslaver's arm and whip
      r.rot[1] = Math.fround(this.rng.getRandom(360, 'MakeRobot heading'));
    }
    // The shared tail at 0x10030960 sets the always-update flag on every robot, so robots run
    // wherever the camera is. Robots other than the home robot then get command number 2 and its
    // state (SetRobotCommands stores 2 for every type), which takes them out of Stbl 1007.
    r.alwaysUpdates = true;
    const pl = this.players[owner - 1];
    if (pl) pl.robots[type]++; // AddRobotToPlayer
    if (type !== T.HOME) r.controller.checkState?.(r, this, ROBOT_COMMANDS[type][1]);
    return r;
  }

  // MakeRobot case 0x37, after the home piece: its eyes (a PieceSprite 3 units up, always updating
  // and in the scene) and a SensorSprite2 with no target. hacker-1's allocs.jsonl (9391) has their
  // blocks: 334 and 170 for the eyes, 308 and 166 for the sensor. The sensor sits 3 up and 24
  // toward -z and never moves: enslaver-2's camera wakes every home's at (x, 3, z - 24), the
  // block after its eyes' (0xe13a9a0 at (45, 3, 3) for the home at (45, 0, 27)).
  makeHomeParts(home) {
    const [x, y, z] = home.pos;
    const eyes = new Thing(0x11, home.owner, [x, f32(y + 3), z]);
    this.allocate(eyes, SIZE.piece, SIZE.eyesController);
    eyes.alwaysUpdates = eyes.alwaysInScene = true;
    eyes.homeEyes = eyes.pieceSprite = true;
    eyes.controller = new HomeEyesController(home);
    this.world.add(eyes);
    eyes.buildBox(this.world);
    const s = new Thing(T.SENSOR, 0, [x, 3, f32(z - 24)], BOX.sensor);
    this.allocate(s, SIZE.sensor, SIZE.follow);
    s.alwaysUpdates = s.alwaysInScene = true;
    s.controller = new IdleSensorController();
    this.world.add(s);
    s.buildBox(this.world);
  }

  attachSensor(target, box = BOX.sensor, offset = [0, 0, 0]) {
    // SensorSprite2's constructor @ 0x1008f840 sets type 0x16, always-update and always-in-scene.
    // The sensor keeps priority 0, so it takes a robot-range slot: level21-1's camera log (slot
    // order) has c540's sensor c840 between robots, and it reports bfa0 before bfa0's own
    // collisions kill it in pass 247.
    const s = new Thing(T.SENSOR, target.owner, target.pos.map((v, i) => v + offset[i]), box);
    // SensorSprite2 and its FollowController. A dead robot's sensor is never deleted.
    this.allocate(s, SIZE.sensor, SIZE.follow);
    s.alwaysUpdates = s.alwaysInScene = true;
    s.controller = new SensorController(target, offset);
    this.world.add(s);
    s.buildBox(this.world);
    return s;
  }

  // MakeRobot's shadow: Maker::Make class 0xb2 (UnderSprite) with a ShadowController (0x4a) at
  // the robot's x and z on the ground, then SetPositioningMode(0x11), SetType(0x1a) and
  // SetTarget(robot). Priority 0 like the sensor, and no always-update flag.
  makeShadow(r) {
    const s = new Thing(T.SHADOW, 0, [r.pos[0], 0, r.pos[2]], BOX.sprite);
    this.allocate(s, SIZE.shadow, SIZE.follow);
    s.controller = new ShadowController(r);
    this.world.add(s);
    s.buildBox(this.world);
    return s;
  }

  // MakeHackerBlip @ 0x1002fac0 at ComputeMapLocation's point: the post's tile scaled to the
  // 128-pixel radar (128 · tile / board size). The blip always updates and plays Hacker Blip
  // Control's one list, HackerBlip.PICR frames 0-3-0 at 5 ticks a step, whose last step's
  // method 700 deletes it.
  makeHackerBlip(post) {
    const [tx, tz] = world2Tile(post.pos), N = this.settings.boardSize;
    const b = this.allocate(new Thing(0, 0, [Math.trunc((128 * tx) / N), Math.trunc((128 * tz) / N), 0]), SIZE.blip, SIZE.controller);
    this.world.add(b);
    b.blip = true;
    b.alwaysUpdates = true;
    b.controller = new BlipController();
    b.controller.nextStep = (this.lastTime + BLIP_SCRIPT.alst[1000][0][0]) >>> 0;
  }

  // ---- hooks the Board calls ----
  makePost(px, py, owner, timed, armor) {
    const post = this.world.add(new Post(px, py, owner, armor));
    this.allocate(post, SIZE.post, SIZE.postController);
    post.game = this;
    post.timed = timed;
    post.buildBox(this.world);
    const pl = this.players[owner - 1];
    if (pl) pl.inactivePosts++; // PostSprite::SetOwner
    return post;
  }
  // Gives a Thing its object's block and its controller's (heap.js); t.addr is the object's.
  allocate(t, size, controllerSize) {
    t.mem = [this.heap.alloc(size, size === SIZE.piece ? 'piece' : 'object')];
    if (controllerSize) t.mem.push(this.heap.alloc(controllerSize, 'ctl'));
    t.addr = t.mem[0].addr;
    return t;
  }
  // The deleting destructor frees the controller, then the object.
  deallocate(t) {
    const [obj, ctl] = t.mem ?? [];
    if (ctl) this.heap.release(ctl, 'ctl');
    if (obj) this.heap.release(obj, obj.size === block(SIZE.piece) ? 'piece' : 'object');
    t.mem = null;
  }
  // Striker_Robot, Striker_Striker and Board::DestroyPost delete the Thing in the same collision
  // pass that kills it, after its explosion and sound (UseThing(0), then the destructor), so its
  // memory is free for anything made later in that pass or after.
  removeThing(t) {
    if (!t.alive) return;
    this.deallocate(t);
    const pl = this.players[t.owner - 1];
    if (pl && t.type === T.POST) { if (t.postActive) pl.activePosts--; else pl.inactivePosts--; }
    if (pl && isRobot(t.type)) pl.robots[t.type]--; // RemoveRobotFromPlayer
    if (t.controller?.ball) { this.deallocate(t.controller.ball); this.world.remove(t.controller.ball); t.controller.ball = null; }
    this.world.remove(t);
  }
  sound(id, thing) { this.emit('sound', { id, pos: thing?.pos ?? null }); }
  // SoundSystem::StartSoundEffectIfInScene @ 0x10012040 plays only while Thing::IsInScene
  // @ 0x100018f0 holds for the Thing (+0x14 > 0 || +0x26), read at the call.
  soundIfInScene(id, thing) {
    this.emit('sound', { id, pos: thing.pos, inScene: thing.countdown > 0 || thing.woken });
  }
  addEnergy(p, n) { this.players[p - 1]?.addEnergyUnits(n * ENERGY_ACCUM_RATE); } // PowerGridGame::AddEnergy
  takeEnergy(p, n, force) { return this.players[p - 1]?.takeEnergy(n, force) ?? false; }
  setGameLoser(p) { const pl = this.players[p - 1]; if (pl) pl.inGame = false; }
  emit(type, data) { this.events.push({ type, frame: this.frame, ...data }); }

  // UIPGController::CheckEnergy @ 0x10077bd0 with ComputeEnergy @ 0x10078620.
  checkEnergy(pl) {
    if (this.result) return;
    pl.pct = energyTick(pl, this.board.getOwnedTiles(pl.owner), this.settings.boardSize, this.dt);
    // SetEnergyValue: the console draws this number later in the pass, so energy a click spends
    // after the player's update shows on the next pass (energy-gauge-1, tick 10461).
    pl.gauge = pl.energy;
  }

  // ---- one pass of the event loop ----
  // `draw(game)`, when given, runs at the pass's render point (SpriteGame::PrivateUpdate's scene
  // build and draw, after the updates and collisions): what it reads is what the original drew.
  // Everything after it (the radar click, the tool, the home move, the drag's release, the palette
  // doors, game over, the gauges and Game::Update's button release) shows from the next pass.
  step(input = {}, draw = null) {
    // A level change happens between passes, on the summary screen.
    if (input.nextLevel) this.nextLevel(input.nextLevel.bulletSeeds);
    this.frame++;
    this.keys = new Set(input.keys ?? []);
    if (input.controls) this.controls = input.controls;
    if (input.mouse) this.mouse = input.mouse;
    // Controller::ChangeTime
    let now = input.now;
    if (now === undefined) now = (this.lastTime + (input.dt ?? 0)) >>> 0;
    if (this.lastTime !== 0) this.dt = (now - this.lastTime) >>> 0;
    this.lastTime = now >>> 0;
    if (this.options) { this.optionsPass(input); draw?.(this); return; }

    // The palette buttons were made before the level's Things, so they update first.
    for (const b of this.palette) b.change(this);
    // Thing::UpdateThings: slot order, empty slots skipped. A Thing created during the pass is
    // updated this pass only if it lands in a slot after the current one.
    // Thing::UpdateThing @ 0x100012d0: the controller runs only while the camera has the Thing
    // woken or it always updates. Things that changed, or force it, rebuild their box and join
    // the changed list. The wake countdown drops once per update, even when dt is 0.
    const list = this.world.things, changed = [];
    for (let i = 0; i < list.length; i++) {
      const t = list[i];
      if (!t || !t.alive) continue;
      const ran = t.controller && (t.woken || t.alwaysUpdates) ? t.controller.change(t, this) : false;
      if (!t.alive) continue;
      if (ran || t.force) { t.buildBox(this.world); changed.push(t); }
      t.countdown = (t.countdown - 1) << 16 >> 16;
      if (t.countdown < 1) t.woken = false;
    }
    this.checkForCollisions(changed);
    // DrawMap during the scene build is the only writer of the owned-tile counts, so a level's
    // first pass reads 0 for every player (gauges-2: every AI think matches check-needs.jsonl).
    this.board.tallyOwnedTiles();
    // The scene build lets the palette button under the click take it (CheckClickedThing).
    // A closed button takes the press too: CheckClickedThing asks only IsClickable and the rect,
    // so its tool holds for one pass until CheckPaletteButtons sends it back (level21-1, 11259).
    const button = input.click ? paletteButtonAt(this.palette, input.click, this.view) : null;
    if (button) { this.pressed = button; this.pressedFrame = this.frame; }
    for (const top = viewListTop(this); top >= this.viewSlots;) this.growViewList();
    draw?.(this);
    // PowerGridGame::PrivateUpdate @ 0x1002f4a0, after the draw: with no Thing pressed, a radar
    // click moves the piece, and a click in the view fires the current tool (0x1002f5a4). Once the
    // summary is up, its signs are clickable Things too, so a click on one fires no tool.
    this.radarClick(input.click);
    if (input.click && !button && inView(input.click, this.view) && !this.summarySignAt(input.click)) this.fireTool();
    this.movePlayerToHomeTile();
    // The mouse-up state 0x57b ends a drag the tool started (EndDrag(1)).
    if (this.dragFlag && !input.down) { this.dragFlag = false; this.cursor.controller.endDrag(this.cursor, this, true); }
    this.checkPaletteButtons();
    if (this.gameType === GAME.TIMED && !this.result) this.timer = Math.max(0, this.timer - this.dt);
    this.checkGameOver();
    this.checkGauges();
    // Game::Update: a pressed button acts once StillDown is false on a later pass.
    if (this.pressed && this.pressedFrame < this.frame && !input.down) {
      const b = this.pressed;
      this.pressed = null;
      this.clickButton(b);
    }
    // Commands from scripted replays and the front end's robot steering.
    for (const c of input.cmds ?? []) this.command(c);
  }

  // PowerGridGame::PrivateUpdate, after the scene build and before MovePlayerToHomeTile: with no
  // palette button down, a click on the radar (flag +0xd) moves your piece over that tile's centre
  // at its own height. Board::MapToTile @ 0x10080ee0 scales each coordinate by board size over the
  // port's width, in integer division (enslaver-1 17513: (10, 14) on 32 tiles is tile (2, 3)).
  radarClick(click) {
    const p = click && !this.pressed && !inView(click, this.view) ? radarPoint(click, this.view) : null;
    if (!p) return;
    const N = this.settings.boardSize, tx = Math.trunc((N * p[0]) / 128), ty = Math.trunc((N * p[1]) / 128);
    const [cx, , cz] = tileCenter2World(tx, ty);
    this.human.pos[0] = cx;
    this.human.pos[2] = cz;
  }

  // OrderedCollection::Expand @ 0x10045f90, when BuildScene's Add reaches the view list's end: a
  // Thing array of 4 bytes a slot and a used map of 1 byte a slot, 100 slots bigger, then the old
  // ones freed. At level21-1 18838 neither fits the heap's chunks, so they open a new one.
  growViewList() {
    const cap = this.viewSlots + VIEW_LIST_STEP;
    const arrays = [this.heap.alloc(4 * cap, 'viewList', true), this.heap.alloc(cap, 'viewList', true)];
    for (const b of this.viewArrays ?? []) this.heap.release(b, 'viewList');
    this.viewArrays = arrays;
    this.viewSlots = cap;
  }

  // PowerGridGame::MovePlayerToHomeTile @ 0x10044310, once, after the first pass's updates: x is
  // the home tile's centre and z is two tiles past it (two fadds of world-per-tile); y stays.
  movePlayerToHomeTile() {
    if (this.movedHome) return;
    this.movedHome = true;
    const [cx, , cz] = tileCenter2World(...this.human.home);
    this.human.pos[0] = cx;
    this.human.pos[2] = f32(f32(cz + 6) + 6);
  }

  // ---- the palette and the tools ----
  // ClickSelf @ 0x1006ae40: the button's command picks its tool and plays Button Click (method 0x515).
  clickButton(b) {
    if (b.tool === null) return;
    this.tool = b.tool;
    this.sound(SND.BUTTON_CLICK, null);
  }

  // CheckPaletteButtons @ 0x100363c0: each button opens or closes for the human's energy, and
  // once the current tool's button closes, the Post button clicks itself.
  checkPaletteButtons() {
    for (const b of this.palette) b.checkButtonDoor(this.human.energy);
    const cur = this.palette.find(b => b.tool === this.tool);
    if (cur && !cur.active) this.clickButton(this.palette[1]);
  }

  // ShowGameSummery's signs: EndGameButton (62 x 82) at the view's registration column - 100 and
  // NextLevelButton (61 x 65) or TryAgainButton (62 x 84) at + 100, centred on the view's row 0xff.
  summarySignAt([h, v]) {
    if (!this.result) return false;
    const y = this.view.top + 0xff, c = this.view.regH;
    const signs = [[c - 100, 62, 82], this.result.winner === 1 ? [c + 100, 61, 65] : [c + 100, 62, 84]];
    return signs.some(([x, w, ht]) => h >= x - (w >> 1) && h < x - (w >> 1) + w && v >= y - (ht >> 1) && v < y - (ht >> 1) + ht);
  }

  // CheckState(tool), at the 3D cursor as this pass left it. The post tool (method 0x51f,
  // 0x1002d9f8) pays GetEnergyCost(0x27) and plants without the visibility or owner checks,
  // refunding a failed plant; robot tools run PlayerMakeRobot.
  fireTool() {
    const pos = this.cursor.pos, visible = this.cursor.controller.visible;
    if (this.tool === TOOL_POST) {
      const cost = getEnergyCost(0x27);
      if (!this.human.takeEnergy(cost, false)) return;
      if (!this.plantPost(pos)) this.human.restoreEnergy(cost);
    } else if (toolType(this.tool)) {
      const type = toolType(this.tool);
      this.playerMakeRobot(type, getRobotCost(type), pos, visible);
    } else if (this.tool === TOOL_SELECT) {
      // Game Control's Stbl 1001 sends 0x743 to method 0x516: StartDrag on the selector.
      this.dragFlag = this.cursor.controller.startDrag(this.cursor, this);
    }
  }

  // PlayerMakeRobot @ 0x10032e20, at the cursor: your own tile buys the robot there, an
  // unowned tile plants a post for free. A new robot becomes the selector's target, and a drag
  // starts on it (ForceTarget, StartDrag).
  playerMakeRobot(type, cost, pos, visible) {
    if (!visible) return;
    const owner = this.board.getTileOwnerAt(pos);
    if (owner === 1) {
      if (!this.human.takeEnergy(cost, false)) return;
      const r = this.makeRobot(type, 1, pos.slice());
      this.emit('built', { id: r.id, robot: type });
      const sel = this.cursor.controller;
      sel.target = r;
      this.dragFlag = sel.startDrag(this.cursor, this);
    } else if (owner === 0) {
      this.plantPost(pos);
    }
  }

  // PowerGridGame::PlantPost @ 0x1002f800: the corner nearest the point, World2Tile of the point
  // moved half a tile (0x100b7748) in x and z.
  plantPost(pos) {
    const [px, py] = world2Tile([f32(pos[0] + 3), pos[1], f32(pos[2] + 3)]);
    return this.board.isPostOnMap(px, py) && this.board.plantPost(px, py, 1, 10) !== null;
  }

  // The camera's heading, which bored robots turn relative to. It is always 0 offline.
  get cam() { return this.camera.rot[1]; }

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
        this.emit('built', { id: r.id, robot: tool });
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
        // The camera tests every Thing, in slot order; Things created meanwhile are seen too.
        for (const B of this.world.things.slice()) if (B) this.testPair(A, B);
        grid.remove(A);
        continue;
      }
      // Area::CheckCollisions @ 0x10088da0 tests nothing for a Thing in no cell: one at x = z = 0,
      // or one whose box was last built while its type was below 0x10 (a resting flail ball).
      if (A.cell < 0) continue;
      const [ax, az] = [A.cell % grid.n, Math.floor(A.cell / grid.n)];
      for (let x = Math.max(ax - 1, 0); x <= Math.min(ax + 1, grid.n - 1); x++) {
        for (let z = Math.max(az - 1, 0); z <= Math.min(az + 1, grid.n - 1); z++) {
          // Collection_gdc::Do @ 0x10046e00 re-reads the cell's count and array every step, and
          // Area::RemoveThing @ 0x10088a70 shifts later entries down: a Thing a handler removes
          // makes the walk skip the one after it, and one ChangeAreas appends is seen.
          const cell = grid.cells[x + grid.n * z];
          for (let j = 0; j < cell.length; j++) this.testPair(A, cell[j]);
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

  // SetupCollider @ 0x1002e4e0 and AddRobotCollisions @ 0x1003a0f0. Walls are not Things, so
  // their rows are left out.
  handler(a, b) {
    const robot = t => t >= 0x28 && t <= 0x36;
    if (a === 0x0f) return b >= 1 && b <= 127 ? this.cameraThing : null;
    if (a === T.BULLET && robot(b)) return this.bulletPiece;
    if (a === T.PULSE_RING && b === T.POST) return this.pulseRingPost;
    if (a === T.WHIP && robot(b)) return this.whipPiece;
    if (a === T.FLAIL_BALL && b === T.POST) return this.flailBallPost;
    if (isBuilder(a) && b === T.POST) return this.workerPost;
    if ((a === T.SENSOR || a === T.SENSOR2) && robot(b)) return this.sensorSprite;
    if (a === T.CURSOR && robot(b)) return this.cursorRobot;
    if (a === T.CURSOR && b === T.SHADOW) return this.cursorShadow;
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

  // PowerGridGame::Whip_Piece @ 0x100342f0, offline: the whip converts an enemy robot
  // (PieceSprite::SetOwner moves it between the players' robot counts). Player 1's whip then
  // draws GetRandom(10) and makes a sound on 0 to 2, whatever the sound setting.
  whipPiece(whip, robot) {
    if (whip.owner === robot.owner) return;
    this.players[robot.owner - 1] && this.players[robot.owner - 1].robots[robot.type]--;
    robot.owner = whip.owner;
    this.players[robot.owner - 1] && this.players[robot.owner - 1].robots[robot.type]++;
    if (whip.owner === 1 && this.rng.getRandom(10, 'Whip_Piece') < 3) this.soundIfInScene(0x697d, robot);
  }

  // ---- TrailSprite effects (0x100875b0-0x10088460). Each takes the last trail in the pool and
  // adds it to the Thing list (UseThing(1)), so it holds a slot from 256 until it is released.
  // With the pool empty the effect does nothing, and draws no random numbers.
  useTrail() {
    const trail = this.trails.pop();
    if (!trail) return null;
    this.world.add(trail, trail.trailId);
    return trail;
  }
  // The scatter Fire, Spark, ThrowSpark, and ThrowPart share: 0.1 x GetRandom(6) in x and z and
  // 2 + 0.1 x GetRandom(6) up from t, and the trail follows t at that offset.
  scatter(trail, t) {
    const rx = this.rng.getRandom(6, 'Trail'), ry = this.rng.getRandom(6, 'Trail'), rz = this.rng.getRandom(6, 'Trail');
    const c = trail.controller;
    c.follow = [f32(0.1 * rx), f32(fmadds(f32(0.1), ry, 2)), f32(0.1 * rz)];
    trail.pos = t.pos.map((v, i) => f32(v + c.follow[i]));
    c.target = t; c.targetId = t.id;
  }
  // Fire @ 0x100875b0 (a robot on an enemy tile, a loser's posts) and Spark @ 0x10088460 (a
  // destroyed post, the whip tip, an explosion) differ only in Spark's colour remap: both sit
  // still and play Alst 1001, 36 ticks of Sparks frames, from their first pass.
  fire(t) {
    const trail = this.useTrail();
    if (!trail) return;
    const c = trail.controller;
    this.scatter(trail, t);
    trail.vel = [0, 0, 0]; c.ticks = 0; c.gravity = false;
    trail.buildBox(this.world);
    c.checkState(trail, this, 0x6a4);
  }
  spark(t) { this.fire(t); }
  // FloatUp @ 0x10087b30, Builder 4's boredom puff (method 0x1f5): 3 above t, rising 0.1 and
  // drifting -0.02 in z a tick, Alst 1004 (54 ticks). It sets no target, offset, or gravity, so
  // those stay as the trail's last user left them.
  floatUp(t) {
    const trail = this.useTrail();
    if (!trail) return;
    const c = trail.controller;
    trail.pos = [t.pos[0], f32(3 + t.pos[1]), t.pos[2]];
    trail.vel = [0, f32(0.1), f32(-0.02)];
    trail.buildBox(this.world);
    c.ticks = 0;
    c.checkState(trail, this, 0x6af);
  }
  // PieceSprite::ExplodePiece @ 0x1008a5e0: a spark, three thrown sparks, three thrown parts.
  explodePiece(t) {
    this.spark(t);
    for (let i = 0; i < 3; i++) this.throwSpark(t);
    for (let i = 0; i < 3; i++) this.throwPart(t);
  }
  // ThrowSpark @ 0x10087cf0: waits 16 ticks, flying 0.0025 x (GetRandom(41) - 20) a tick in x
  // and z, then plays Alst 1002.
  throwSpark(t) {
    const trail = this.useTrail();
    if (!trail) return;
    const c = trail.controller;
    this.scatter(trail, t);
    c.ticks = 0x10; c.gravity = false;
    trail.throwOwner = t.owner; // drawn in the owner's colour (+0xf6, AdjustTransferMode(0x24))
    const a = this.rng.getRandom(41, 'ThrowSpark'), b = this.rng.getRandom(41, 'ThrowSpark');
    trail.vel = [f32(f32(0.0025) * (a - 20)), 0, f32(f32(0.0025) * (b - 20))];
    trail.buildBox(this.world);
    c.checkState(trail, this, 0x6a6);
  }
  // ThrowPart @ 0x10087fb0: a falling part that flies for 4 + GetRandom(16) ticks before its
  // animation starts, and is released when it reaches the ground (state 0x6ad).
  throwPart(t) {
    const trail = this.useTrail();
    if (!trail) return;
    const c = trail.controller;
    this.scatter(trail, t);
    c.ticks = 4 + this.rng.getRandom(16, 'ThrowPart'); c.gravity = true;
    trail.throwOwner = t.owner;
    const a = this.rng.getRandom(41, 'ThrowPart'), b = this.rng.getRandom(21, 'ThrowPart'), d = this.rng.getRandom(41, 'ThrowPart');
    const k = f32(0.003);
    trail.vel = [f32(k * (a - 20)), f32(k * (b + 30)), f32(k * (d - 20))];
    trail.buildBox(this.world);
    c.checkState(trail, this, 0x6a7 + this.rng.getRandom(6, 'ThrowPart'));
  }
  // TrailController::DoMethod 700: ResetStateAndAnim, NilTarget, UseThing(0); the trail goes
  // back on the end of the pool (TrailSprite::PrivateUseThing).
  releaseTrail(trail) {
    const c = trail.controller;
    c.stbl = c.savedStbl = 1000; c.changeAnimList(1000, 0); c.savedAlst = 1000; c.savedIdx = 0;
    c.target = null; trail.throwOwner = 0;
    this.world.remove(trail);
    this.trails.push(trail);
  }

  // Thing::Camera_Thing @ 0x10001720: wake the Thing for its next 10 updates.
  cameraThing(_cam, t) { t.woken = true; t.countdown = 10; }

  // SensorSprite::Sensor_Sprite @ 0x1008f4f0: report the robot to the sensor's target.
  sensorSprite(sensor, robot) {
    const t = sensor.controller.target;
    if (t && t.alive && t !== robot && t.controller) t.controller.possibleTarget?.(t, robot, this);
  }

  // PowerGridGame::Cursor_Robot @ 0x100330b0: offer the robot to the cursor's selector.
  cursorRobot(cursor, robot) { cursor.controller.possibleTarget(cursor, robot, this); }
  // PowerGridGame::Cursor_Shadow @ 0x10042ea0: offer the shadow's robot instead. GetTarget
  // validates it, so a shadow left behind by a dead robot offers nothing.
  cursorShadow(cursor, shadow) {
    const r = shadow.controller.target;
    if (r.alive) cursor.controller.possibleTarget(cursor, r, this);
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

  // Striker_Robot @ 0x10030d00: a hit that does not destroy the robot leaves the pair to
  // Robot_Robot; one that does explodes it and drops the striker's target.
  strikerRobot(S, R) {
    if (S.owner === R.owner) { this.robotRobot(S, R); return; }
    if (!this.hit(S, R)) { this.robotRobot(S, R); return; }
    this.destroy(R);
    S.controller.setTarget?.(null, this);
  }
  // Striker_Striker @ 0x10034a20: A hits B, then B hits A (even if A's hit destroyed it). Then A
  // is exploded if destroyed (its own target dropped), then B (A's target is not touched), and
  // only then is A removed. Robot_Robot runs only when neither was destroyed.
  strikerStriker(A, B) {
    if (A.owner === B.owner) { this.robotRobot(A, B); return; }
    const bDead = this.hit(A, B), aDead = this.hit(B, A);
    if (aDead) { this.explode(A); A.controller.setTarget?.(null, this); }
    if (bDead) { this.explode(B); B.controller.setTarget?.(null, this); this.removeThing(B); }
    if (aDead) this.removeThing(A);
    if (!aDead && !bDead) this.robotRobot(A, B);
  }
  robotBoomer(R, B) { if (R.owner !== B.owner) B.controller.doBoom = true; this.robotRobot(R, B); }
  strikerBoomer(S, B) { if (S.owner !== B.owner) B.controller.doBoom = true; this.strikerRobot(S, B); }
  // Boomer_Boomer @ 0x1008acb0 runs only when A's address is above B's (`cmplw r29, r30; ble`
  // at 0x1008acc8, unsigned).
  boomerBoomer(A, B) {
    if (!(A.addr > B.addr)) return;
    if (A.owner !== B.owner) { A.controller.doBoom = true; B.controller.doBoom = true; }
    this.robotRobot(A, B);
  }

  // A striker's attack in Striker_Robot and Striker_Striker: if its controller CanAttack, a
  // level-1 striker throws a blade, then the target takes the striker's weapons as damage.
  // Returns whether that destroyed it.
  hit(a, b) {
    if (!a.controller.canAttack?.(a)) return false;
    if (a.type === T.STRIKER1) this.makeBlade(a);
    return b.applyDamage(-a.weapons);
  }
  explode(b) {
    this.explodePiece(b);
    this.soundIfInScene(isHacker(b.type) ? SND.HACKER_DEATH : SND.BUILDER_DEATH, b);
  }
  destroy(b) { this.explode(b); this.removeThing(b); }

  // MakeBlade @ 0x100328a0: a Sprite_gdc (Maker class 0x9c, so type 0x11, which no collision
  // handler takes) with a BladeController (0x27), made on the striker, turned to its heading,
  // moved (0, 0.5, -1.5) and given velocity (0, 0.03, -0.3), both in its own frame. Sound 27003.
  makeBlade(s) {
    // Each throw makes a new Sprite_gdc and BladeController; the last blade's freed block is
    // usually the rover, so it lands at the same address (level21-1 allocs, 18248 and 18251).
    const b = this.allocate(new Thing(0x11, s.owner, s.pos), SIZE.blade, SIZE.bladeController);
    this.world.add(b);
    b.controller = new BladeController();
    b.moves = true;
    b.buildBox(this.world);
    b.rot = s.rot.slice();
    b.moveRel([0, 0.5, -1.5]);
    b.impetusTo([0, 0.03, -0.3]);
    this.soundIfInScene(0x697b, s);
  }
  // Worker_Post @ 0x10030ac0: a builder touching its owner's post repairs and activates it.
  workerPost(robot, post) {
    if (robot.owner !== post.owner) return;
    post.applyDamage(robot.weapons);
    post.controller.checkState(post, this, 0x7d4);
    this.postAffected(post.owner, post, robot);
    const [px, py] = world2Tile(post.pos);
    const ok = this.board.activatePost(px, py, robot.owner);
    this.board.repairPost(px, py);
    if (ok) this.soundIfInScene(robot.owner === 1 ? SND.ACTIVATE_POST : SND.ENEMY_ACTIVATE_POST, robot);
  }

  // PulseRing_Post @ 0x1008ba50 (Builder4's pulses): repairs an own post like Worker_Post, and
  // stops only if that activates it. An enemy post absorbs the ring without damage.
  pulseRingPost(ring, post) {
    const shooter = ring.getShooter();
    if (!shooter || !shooter.alive) return;
    if (shooter.owner !== post.owner) { ring.controller?.checkState?.(ring, this, 0x44f); return; }
    post.applyDamage(shooter.weapons);
    post.controller.checkState(post, this, 0x7d4);
    this.postAffected(post.owner, post, shooter);
    const [px, py] = world2Tile(post.pos);
    const ok = this.board.activatePost(px, py, shooter.owner);
    this.board.repairPost(px, py);
    if (ok) {
      this.soundIfInScene(shooter.owner === 1 ? SND.ACTIVATE_POST : SND.ENEMY_ACTIVATE_POST, shooter);
      ring.controller?.checkState?.(ring, this, 0x44f);
    }
  }

  // PieceSprite::Bullet_Piece @ 0x10089b90: an enemy robot takes the shooter's weapons as damage
  // and explodes if destroyed; the bullet then gets state 0x452 and distance timer 0, so it is
  // recycled on its next update with dt > 0.
  bulletPiece(bullet, robot) {
    const shooter = bullet.getShooter();
    if (!shooter || shooter.owner === robot.owner) return;
    if (robot.applyDamage(-shooter.weapons)) {
      this.explodePiece(robot);
      this.soundIfInScene(isHacker(robot.type) ? SND.HACKER_DEATH : SND.BUILDER_DEATH, robot);
      this.removeThing(robot);
    }
    bullet.controller.checkState(bullet, this, 0x452);
    bullet.controller.timer = 0;
  }

  // FlailBall_Post @ 0x1008bcd0 (Hacker5's flail): damages an enemy post, then switches itself
  // off (type 0) until Hacker5 restores it. No damaged flag and no PostSpotAvailable.
  flailBallPost(ball, post) {
    if (ball.owner === post.owner) return;
    ball.type = 0;
    const dead = post.applyDamage(-ball.weapons);
    this.postAffected2(post.owner, post, 0x36);
    const [px, py] = world2Tile(post.pos);
    if (!dead) post.controller.checkState(post, this, 0x7d3);
    else {
      post.controller.checkState(post, this, 0x83a);
      this.board.destroyPost(px, py, true);
    }
    this.soundIfInScene(0x697f, ball);
    // Your own post's alarm plays wherever it happens; the attack sound only in the scene.
    if (post.owner === 1) this.sound(SND.ENEMY_HACKER_ATTACK, ball);
    else this.soundIfInScene(SND.HACKER_ATTACK, ball);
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

  postStateChanged(post, state) {
    post.controller.checkState(post, this, state);
    if (state === 0x7d1) this.emit('effect', { kind: 'activate', pos: post.pos });
  }
  tilesCaptured(p, n) { if (n) this.emit('captured', { player: p, tiles: n }); }

  // ---- PowerGridGame::CheckGameOver @ 0x10035760 ----
  checkGameOver() {
    if (this.result) return;
    // CheckForLosing over the players: one that lost its home tile leaves the board now.
    for (const p of this.players) if (!p.inGame) this.playerHasLost(p);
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
    if (this.result) {
      this.state = STATE.GAME_OVER;
      this.emit('gameover', this.result);
      // Game Control 0x359 → ShowGameSummery: load "Background Only", then, when you won,
      // StopPiece @ 0x1008a840 sends 0x853 to every robot (types 0x28-0x36), in slot order.
      this.initSoundSet(1004);
      // The summary's two panels and its text lines: 7 after a win, the same for any player count,
      // one ("Your domain has been destroyed.") after a loss (token-lost-1).
      if (this.result.winner !== 1) this.world.skipIds(15);
      if (this.result.winner === 1) {
        // Each of its two panels makes its art the first time in the session: 47, then 45 (win-1).
        this.world.skipIds(this.artMade?.winSummary ? 45 : 47);
        if (this.artMade) this.artMade.winSummary = true;
        for (const t of [...this.world.each()]) if (t.type >= 0x28 && t.type < 0x37) t.controller?.checkState?.(t, this, 0x853);
        this.savePlayerTokens();
      }
    }
  }

  // CheckGuages @ 0x1003b2c0, after CheckGameOver in PrivateUpdate: with a robot tool, the coil's
  // gauge k shows RelativeRobotCount(1, level k of the tool's class) as f32(count + 50) / 100;
  // with the post or select tool every count is 0, so each gauge is 0.5.
  checkGauges() {
    const type = toolType(this.tool), base = type && type !== 0x27 ? 0x28 + 5 * Math.floor((type - 0x28) / 5) : 0;
    for (let k = 0; k < 5; k++) {
      const c = base ? this.relativeRobotCount(1, base + k) : 0;
      this.gauges[k] = f32(f32(c + 50) / f32(100));
    }
  }
  // RelativeRobotCount @ 0x100372f0: player p's robots of a type, less the all-player average
  // (short division, toward zero), over the level's player count.
  relativeRobotCount(p, type) {
    let mine = 0, sum = 0;
    for (const pl of this.players) { const n = pl.robots[type]; if (pl.owner === p) mine = n; sum += n; }
    return (mine - Math.trunc(sum / this.players.length)) << 16 >> 16;
  }

  // PGSoundSystem::InitSoundSet @ 0x10012bb0: an Slst whose list starts with −2 (1001 Title,
  // 1003 Robot Choices, 1004 Background Only) picks its background sound with GetRandom(6),
  // one of 29001-29006. With sound off there is no sound system to draw.
  initSoundSet(id) {
    let background = 0;
    if (this.soundOn && (id === 1001 || id === 1003 || id === 1004)) background = 29001 + this.rng.getRandom(6, 'InitSoundSet');
    this.emit('soundSet', { id, background });
  }

  loseAllBut(keep) {
    this.players.forEach((p, i) => { if (i !== keep) this.playerHasLost(p); });
  }

  // PlayerPieceSprite::PlayerHasLost @ 0x1008c9e0: the board and pieces of a loser go away.
  playerHasLost(p) {
    if (p.hasLost) return;
    this.board.removePlayer(p.owner);
    // RemovePieces @ 0x10089a40 -> RemovePiece @ 0x10089ac0: every object of class exactly 0x9f
    // (a PieceSprite) the player owns, with no explosion: robots and the home robot but not Hacker
    // 5 (FlailPieceSprite, 0xa1), the home robot's eyes, and the Enslaver's arm and whip pieces.
    // Blades (Sprite_gdc, 0x9c), sensors and shadows stay.
    for (const t of [...this.world.each()]) {
      if (t.owner === p.owner && t.pieceSprite) this.removeThing(t);
    }
    p.hasLost = true;
  }

  // ---- per-frame state for comparison with the emulator harness ----
  snapshot(full = false) {
    // A custom game with 5 or more tokens opens on the robot options screen, before any level.
    if (!this.board) return { frame: this.frame, now: this.lastTime, dt: this.dt, seed: this.rng.seed, draws: this.rng.draws, options: true };
    const s = {
      frame: this.frame, now: this.lastTime, dt: this.dt, seed: this.rng.seed, draws: this.rng.draws,
      players: this.players.map(p => ({ n: p.owner, energy: p.energy, rem: p.remainder,
        tiles: this.board.getOwnedTiles(p.owner), pct: p.pct, inGame: p.inGame })),
      robots: [...this.world.each()].filter(t => isRobot(t.type)).map(r => ({
        id: r.id, type: r.type, owner: r.owner, x: r.pos[0], y: r.pos[1], z: r.pos[2], rotY: r.rot[1],
        armor: r.armor, stbl: r.controller.script ? r.controller.stbl : null, awake: r.woken })),
      // Each token's credited player (+0x7e), transfer mode owner (+0xf6) and step deadline (+0x22).
      tokens: [...this.world.each()].filter(t => t.token).map(t => ({
        id: t.id, player: t.controller.player, modeOwner: t.modeOwner, nextStep: t.controller.nextStep })),
      camera: { x: this.camera.pos[0], y: this.camera.pos[1], z: this.camera.pos[2], rotY: this.camera.rot[1] },
      board: boardHash(this.board),
      tool: this.tool,
      gauges: this.gauges.slice(),
      cursor: this.cursor.pos.slice(),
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
