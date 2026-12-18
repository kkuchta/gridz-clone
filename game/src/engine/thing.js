// Things, the global Thing list, the area grid, and the per-frame update.
// See docs/decompile/collisions.md for slot order, boxes, and the grid.
import { integrate, fmadds } from '../../../re/reference/gridz.mjs';

const f32 = Math.fround;
const DEG = f32(0.017453); // 0x3c8ef998, the literal FastSin/FastCosDegrees use, not pi/180
export const fastSin = a => f32(Math.sin(f32(a * DEG))); // FastSinDegrees @ 0x10014320
export const fastCos = a => f32(Math.cos(f32(a * DEG))); // FastCosDegrees @ 0x10014380

// ComputeRelativeVector @ 0x100019f0: v turned into world axes by the Thing's rotation, with
// BuildRotationMatrix @ 0x10008510 (a, b, c = -rx, -ry, -rz) and RwTransformPoint @ 0x10008150
// (gridz-reference.md, "Moves in a Thing's own frame"). The matrix's w is exactly 1.
/** @param {number[]} rot @param {number[]} v */
export function relativeVector(rot, v) {
  const [rx, ry, rz] = rot, [x, y, z] = v;
  const sa = fastSin(-rx), ca = fastCos(-rx), sb = fastSin(-ry), cb = fastCos(-ry), sc = fastSin(-rz), cc = fastCos(-rz);
  const m0 = f32(cb * cc), m1 = f32(cb * sc), m2 = sb;
  const m4 = fmadds(sa, f32(sb * cc), f32(ca * sc));
  const m5 = fmadds(ca, cc, -f32(sb * f32(sa * sc)));
  const m6 = -f32(sa * cb);
  const m8 = -fmadds(ca, f32(sb * cc), -f32(sa * sc));
  const m9 = fmadds(sb, f32(ca * sc), f32(sa * cc));
  const m10 = f32(ca * cb);
  return [f32(fmadds(z, m8, fmadds(y, m4, f32(x * m0))) + 0), f32(fmadds(z, m9, fmadds(y, m5, f32(x * m1))) + 0),
    f32(fmadds(z, m10, fmadds(y, m6, f32(x * m2))) + 0)];
}

// Collision boxes (lo, hi) per class, from the constructors listed in collisions.md.
export const BOX = {
  thing: [[-0.75, -0.75, -0.75], [0.75, 0.75, 0.75]],
  sprite: [[-2, -0.1, -2], [2, 4, 2]],           // Sprite_gdc: shadows (UnderSprite)
  piece: [[-1, -0.1, -1], [1, 3.5, 1]],          // robots, posts
  sensor: [[-20, -5, -20], [20, 5, 20]],         // SensorSprite's own; robots and AI pieces resize it
  camera: [[-100, -50, -100], [100, 50, 100]], // Camera::SetCollisionBox (PGCamera's ±25 override is dead code)
};

export class Thing {
  constructor(type, owner, pos, box = BOX.thing) {
    this.id = -1;              // GDCObject id; -1 once deleted
    this.type = type;
    this.owner = owner;        // PieceSprite +0x134
    this.priority = 0;         // +0x12, picks the slot range (priority * capacity/4)
    this.pos = pos.map(f32);
    this.prior = this.pos.slice();
    this.vel = [0, 0, 0];      // +0x44
    this.accel = [0, 0, 0];    // +0x2c
    this.rot = [0, 0, 0];      // degrees; y is the heading
    this.rotVel = [0, 0, 0];   // +0x50
    this.rotAccel = [0, 0, 0]; // +0x38
    this.moves = false;        // controller +0x12
    this.rotates = false;      // controller +0x13
    this.controller = null;
    this.alive = true;
    this.lo = box[0]; this.hi = box[1];
    this.min = [0, 0, 0]; this.max = [0, 0, 0];
    this.cell = -1;
    this.offset = null;        // +0xa0, box centre offset rotated by the heading (camera only)
    this.force = false;        // +0x25: rebuild the box and join the changed list every update
    this.woken = false;        // +0x26: set by the camera's box for `countdown` updates
    this.alwaysUpdates = false;// +0x28: SetAlwaysUpdates; robots, posts, and home robots lack it
    this.alwaysInScene = false;// +0x27: filed into the camera's list every pass, woken or not
    this.pieceSprite = false;  // made as Maker class 0x9f (a PieceSprite), which RemovePieces deletes
    this.homeEyes = false;     // the home robot's eyes piece
    this.countdown = 0;        // +0x14
    this.visible = true;       // SetVisible
    this.rectPart = false;     // one of the selector's rectangle Things (ui.js)
    this.armor = 0; this.maxArmor = 0; this.weapons = 0; this.gears = 0;
  }

  // Thing::BuildCollisionBox @ 0x100015b0: axis-aligned, no rotation. Moves the Thing between
  // area cells (Area::ChangeAreas) when its type is 0x10 or above.
  // Inferred: the offset turns with the heading the way MoveByZ moves (only the camera has one).
  buildBox(world) {
    let c = this.pos;
    if (this.offset) {
      const a = (this.rot[1] * Math.PI) / 180, [ox, oy, oz] = this.offset;
      c = [f32(this.pos[0] + f32(ox * Math.cos(a) + oz * Math.sin(a))), f32(this.pos[1] + oy),
        f32(this.pos[2] + f32(oz * Math.cos(a) - ox * Math.sin(a)))];
    }
    for (let i = 0; i < 3; i++) { this.min[i] = f32(c[i] + this.lo[i]); this.max[i] = f32(c[i] + this.hi[i]); }
    world.grid?.change(this);
  }

  // Thing::MoveBy(x, y, z, flag) @ 0x10000460 and ImpetusBy/ImpetusTo: `local` (flag 0) turns
  // the vector by the Thing's rotation first; flag 1 is world axes.
  moveRel(v, local = true) {
    const d = local ? relativeVector(this.rot, v) : v;
    for (let i = 0; i < 3; i++) this.pos[i] = f32(this.pos[i] + d[i]);
  }
  impetusBy(v, local = true) {
    const d = local ? relativeVector(this.rot, v) : v;
    for (let i = 0; i < 3; i++) this.vel[i] = f32(this.vel[i] + d[i]);
  }
  impetusTo(v, local = true) { this.vel = local ? relativeVector(this.rot, v) : v.map(f32); }

  moveBy(dt) { // Thing::MoveBy(dt) @ 0x10000780, through the checked integrate()
    const d = integrate(this.accel, this.vel, dt);
    for (let i = 0; i < 3; i++) this.pos[i] = f32(this.pos[i] + d[i]);
  }
  rotateBy(dt) { // @ 0x10000a80
    const d = integrate(this.rotAccel, this.rotVel, dt);
    for (let i = 0; i < 3; i++) this.rot[i] = f32(this.rot[i] + d[i]);
  }

  // PieceSprite::ApplyDamage @ 0x1008a4d0: negative is damage, positive repairs up to max.
  // Returns true when the piece is destroyed.
  applyDamage(n) {
    this.armor = (this.armor + n) << 16 >> 16;
    if (n < 1) {
      if (this.armor < 1) { this.armor = -1; return true; }
    } else if (this.armor > this.maxArmor) this.armor = this.maxArmor;
    return false;
  }
}

// Area grid (Area::MakeAreas @ 0x100887e0): n x n cells, each an ordered list of Things.
export class AreaGrid {
  constructor(n, cellW) { this.n = n; this.cellW = f32(cellW); this.cells = Array.from({ length: n * n }, () => []); }
  cellOf(x, z) {
    const c = v => Math.min(Math.max(Math.trunc(f32(v / this.cellW)), 0), this.n - 1);
    return [c(x), c(z)];
  }
  // Area::ChangeAreas @ 0x10088b70
  change(t) {
    if (t.type < 0x10) { this.remove(t); return; }
    const [cx, cz] = this.cellOf(t.pos[0], t.pos[2]);
    const k = cx + this.n * cz;
    if (t.cell === -1) { if (t.pos[0] !== 0 || t.pos[2] !== 0) { this.cells[k].push(t); t.cell = k; } }
    else if (t.cell !== k) { this.remove(t); this.cells[k].push(t); t.cell = k; }
  }
  remove(t) {
    if (t.cell === -1) return;
    const list = this.cells[t.cell], i = list.indexOf(t);
    if (i >= 0) list.splice(i, 1);
    t.cell = -1;
  }
}

// The global Thing list: an OrderedCollection of slots, made once in Thing::Init, so its capacity
// carries across levels. A new Thing takes the first free slot at or above
// priority * (capacity >> 2) (Thing::PrioritySort), which is often one a destroyed Thing freed;
// probing past the capacity grows it by 100 (OrderedCollection::Add @ 0x10045e30).
// Ids only order same-type collision pairs. They come from GetNextObjectID @ 0x10008df0, one
// counter for every GDCObject from launch that carries across levels: an object takes the counter
// and advances it, masked to 0x7fff, so after 0x7fff comes 0, skipping ids still in use. Level 1's
// first object gets 363 after ⌘O, New Game and OK (menus-2's object-ids.jsonl), the start used
// here. Objects the engine does not make take ids too, so they are skipped: the rest of level
// setup (Game.populate), each AI player's first think and its lazy post-spot list (AIController),
// the selector's list (UISelector) and the level summary. During play each Thing made takes 2,
// itself and its controller; pooled bullets and trails take none (collisions.md "Object ids").
export const FIRST_OBJECT_ID = 363;
export class World {
  constructor(capacity = 1024, nextId = FIRST_OBJECT_ID) { this.things = []; this.nextId = nextId; this.wrapped = false; this.grid = null; this.capacity = capacity; this.playing = false; }
  // `id` is a new GDCObject id unless a pooled Thing (a trail, a bullet) comes back with its own.
  // Once setup has counted its ids (`playing`), a new Thing's controller takes the next id too.
  add(thing, id) {
    if (id === undefined) { id = this.newId(); if (this.playing) this.newId(); }
    thing.id = id;
    thing.alive = true;
    let i = thing.priority * (this.capacity >> 2);
    while (i < this.things.length && this.things[i]) if (++i >= this.capacity) this.capacity += 100;
    while (this.things.length < i) this.things.push(null);
    this.things[i] = thing;
    return thing;
  }
  // Ids that objects the engine does not model take.
  skipIds(n) {
    for (let k = 0; k < n; k++) this.newId();
  }
  newId() {
    for (;;) {
      const id = this.nextId;
      this.nextId = (id + 1) & 0x7fff;
      if (this.nextId === 0) this.wrapped = true;
      if (!this.wrapped || !this.things.some(t => t?.alive && t.id === id)) return id;
    }
  }
  remove(thing) {
    if (!thing.alive) return;
    thing.alive = false;
    thing.id = -1;
    this.grid?.remove(thing);
    const i = this.things.indexOf(thing);
    if (i >= 0) this.things[i] = null;
  }
  *each() { for (const t of this.things) if (t && t.alive) yield t; }
}

// Controller::Change @ 0x1005d690: privateChange, then (if the Thing survived) the animation
// script step and the motion integration with the shared frame delta. Returns "changed".
export class Controller {
  constructor() {
    this.script = null;                                   // a Control file's { stbl, alst }, scripts.js
    this.stbl = 1000; this.savedStbl = 1000;              // +0x3e, +0x68
    this.alst = 1000; this.idx = 0; this.repeat = 0;      // +0x1e, +0x20, +0x26
    this.nextStep = 0;                                    // +0x22
    this.savedAlst = 1000; this.savedIdx = 0;             // +0x6a, +0x6c
  }
  privateChange(_thing, _game) { return false; }
  doMethod(_thing, _game, _m, _arg) {}
  resetLimits(_thing, _game) {} // Thing::ResetLimits; robots keep x and z limits (robots.js)

  // ---- state scripts (robots.md, "How scripts run") ----
  // Controller::CheckState @ 0x1005e8c0. The method comes from the record in the table that was
  // current when the state arrived; a state missing from it runs that table's default method.
  checkState(r, g, id) {
    if (!this.script) return;
    id = Math.abs(id);
    const tab = this.script.stbl[this.stbl], rec = tab.states[id];
    let m = tab.method, arg = tab.arg;
    if (rec) {
      const [next, anim, idx] = rec;
      m = rec[3]; arg = rec[4];
      if (anim !== 0) {
        if (anim === 999) this.changeAnimList(this.savedAlst, this.savedIdx);
        else this.changeAnimList(anim, idx);
        this.resetLimits(r, g);
        this.getStepInfo();
        this.nextStep = (g.lastTime + this.step()[0]) >>> 0; // ChangeSteps
      }
      if (next !== 0) this.stbl = next === 999 ? this.savedStbl : next;
    }
    if (m) this.doMethod(r, g, m, arg);
  }
  step() { return this.script.alst[this.alst][this.idx]; }
  // ChangeAnimList @ 0x1005eb60 hands the list's picture to Sprite_gdc::SetAnimation, whose
  // BuildAnimationSequence (0x100857d0) calls the Thing's ResetLimits (vtable 0x80): a robot
  // (PieceSprite::ResetLimits) loses any limits a collision set before its LimitMotion
  // (level21-1 pass 185). The callers that have the Thing call `resetLimits` after it.
  changeAnimList(list, idx) {
    this.alst = list; this.idx = idx;
    const n = this.script.alst[list].length;
    while (this.idx >= n) this.idx -= n;
  }
  getStepInfo() { // @ 0x1005ec80
    const n = this.script.alst[this.alst].length;
    while (this.idx >= n) this.idx -= n;
    this.repeat = this.step()[1];
  }
  // Controller::CheckNextStep @ 0x1005dee0: a step's method fires when the step ends, at most one
  // step per frame, and the next deadline counts from this frame.
  checkNextStep(r, g) {
    if (!this.script || g.lastTime < this.nextStep) return;
    const [, , , , m, arg] = this.step();
    this.repeat = (this.repeat - 1) << 16 >> 16;
    if (this.repeat < 1) {
      const [, , jump, adv] = this.step();
      if (jump === 0) this.idx = (this.idx + adv) << 16 >> 16;
      else { this.changeAnimList(jump, adv); this.resetLimits(r, g); }
      this.getStepInfo();
    }
    this.nextStep = (g.lastTime + this.step()[0]) >>> 0;
    if (m) this.doMethod(r, g, m, arg);
  }

  change(thing, game) {
    thing.prior = thing.pos.slice();
    const changed = this.privateChange(thing, game);
    if (!thing.alive) return changed;
    this.checkNextStep(thing, game);
    if (thing.moves) thing.moveBy(game.dt);
    if (thing.rotates) thing.rotateBy(game.dt);
    return changed;
  }
}

// A sensor follows the Thing it was attached to (AttachSensorToRobot, CreateOtherPlayer) and
// reports every robot its box overlaps to that Thing's controller (SensorSprite::Sensor_Sprite).
// Inferred: the sensor is type 0x19, sits on its target, and counts as changed every frame.
// `offset` is its FollowController's follow distance: AttachSensorToRobot sets (0, 2, 0), so a
// robot's sensor rides 2 above the robot (0x100426e8).
export class SensorController extends Controller {
  constructor(target, offset = [0, 0, 0]) { super(); this.target = target; this.offset = offset; }
  privateChange(sensor, game) {
    // FollowController::PrivateChange @ 0x10076850 only returns false once the target is gone: the
    // sensor stays in its slot, frozen, for the rest of the level (bullet-seeds-1's 0xe124860).
    if (!this.target.alive) return false;
    sensor.pos = this.target.pos.map((v, i) => f32(v + this.offset[i]));
    return true;
  }
}

// The shadow under a hovering robot (MakeRobot, Builder 5 and Hacker 5): an UnderSprite of type
// 0x1a. ShadowController::SetFollowPosition @ 0x10086870 moves it to the robot's x and z at y 0
// (0x100ab3e0). It runs only while the camera has it woken; on its first update after the robot
// is gone, PrivateChange @ 0x10086930 deletes the shadow (UseThing(0), then its destructor).
export class ShadowController extends Controller {
  constructor(target) { super(); this.target = target; }
  privateChange(shadow, game) {
    if (!this.target.alive) { game.removeThing(shadow); return false; }
    shadow.pos = [this.target.pos[0], 0, this.target.pos[2]];
    return true;
  }
}
