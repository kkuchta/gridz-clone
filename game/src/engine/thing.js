// Things and the per-frame update. Thing::UpdateThings @ 0x10001250 visits the global Thing
// collection in insertion order, skipping removed slots, and runs each Thing's controller.
import { integrate } from '../../../re/reference/gridz.mjs';

const f32 = Math.fround;

export class Thing {
  constructor(type, owner, pos) {
    this.id = -1;              // set by World.add; GDCObject id
    this.type = type;
    this.owner = owner;        // PieceSprite +0x134
    this.pos = pos.map(f32);   // +0x08 (x, y, z); forward is -z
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
    this.armor = 0; this.maxArmor = 0; this.weapons = 0; this.gears = 0;
  }

  // Thing::MoveBy(dt) @ 0x10000780 through the checked integrate() from re/reference.
  moveBy(dt) {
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

  // PostSprite::SetPostActive @ 0x1008b880: active posts have twice the armor.
  setPostActive(on) {
    if (on) { this.maxArmor = (this.maxArmor << 1) << 16 >> 16; this.armor = this.maxArmor; }
    else { this.maxArmor = Math.trunc(this.maxArmor / 2); this.armor = this.maxArmor; }
    this.postActive = on;
  }
}

// The global Thing collection. Removing a Thing leaves its slot empty, and a new Thing takes the
// first empty slot (often one a destroyed robot left), so update order is slot order, not
// creation order (docs/decompile/collisions.md).
export class World {
  constructor() { this.things = []; this.nextId = 0; }
  add(thing) {
    thing.id = this.nextId++;
    const free = this.things.indexOf(null);
    if (free >= 0) this.things[free] = thing; else this.things.push(thing);
    return thing;
  }
  remove(thing) {
    if (!thing.alive) return;
    thing.alive = false;
    const i = this.things.indexOf(thing);
    if (i >= 0) this.things[i] = null;
  }
  *each() { for (const t of this.things) if (t && t.alive) yield t; }
}

// Controller::Change @ 0x1005d690: privateChange, then (if the Thing survived) the animation
// script step and the motion integration with the shared frame delta.
export class Controller {
  privateChange(_thing, _game) { return false; }
  checkNextStep(_thing, _game) {} // Alst/Stbl scripts: not decoded yet (open item 4)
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
