// BulletSprite and BulletController: the pooled shots Builder4, Striker4, and the Boomer fire
// (docs/decompile/robots.md, "Bullets damage enemy robots").
import { Thing, Controller } from './thing.js';
import { world2Tile } from './board.js';
import { getRandomFromSeed } from './rng.js';
import { BULLET_SCRIPT } from './scripts.js';
import { T } from './constants.js';

const f32 = Math.fround;

// The scatter seeds (+0x72) nothing initializes offline: leftover heap words read in the
// emulator right after PopulateLevel1 built the pool (gridz-reference.md, Seeding). Indices 16
// and 41 vary between runs; these are bullet-seeds-1's. Only levels 1 and 2 were captured, so
// later levels reuse level 1's words, which is a guess.
const SEEDS = [
  `49494848 6d6d6c6c 73737272 55555454 00000008 00000008 654f7665 000040f9 00000000 00000000
   00000000 00004334 00000000 00000008 c6c80dbb 00000000 0000ff98 00000000 00000000 5bf80000
   0000439f 6fc80dd8 00000000 00000008 13b80dd9 00000000 00000008 00000000 8f8f8f8f 8f8f8fdc
   ffffffff dddddddd ffffffff 5f080dd8 67676666 cccccccc 00000008 00000000 00000008 a4f80dd8
   00000000 0000ffc9 0000fdfd 00000000 00000008 00000000 00000008 00000000 00000008 b7b80dd8`,
  `cdcdcccc afafaeae 91919090 73737272 4f4f4e4e 55555454 37373636 13131212 36373839 00000000
   aa00eb00 00000000 00000000 ccccffff 99993333 33339999 ffffffff 00003333 91919090 97979696
   73737272 55555454 37373636 00000000 00000000 00000000 00000000 00000000 6b8f8f8f 0000ff1a
   00310000 00000000 00004389 7f000000 00000000 60004070 00003f80 01920000 00000000 00019b49
   0000ff1a 00000000 00000000 00000000 002a0000 00000000 00000000 00000000 79797878 5b5b0000`,
].map(s => s.trim().split(/\s+/).map(w => parseInt(w, 16) >>> 0));
export const BULLET_POOL = 50; // TestBullets("Bullet Control", 0x32)

// BulletSprite @ 0x1008e140: type 0x10, box ±1, priority 1, always updates. Pooled bullets keep
// their GDCObject id; these are out of the robots' range and only compared for the shooter.
export class Bullet extends Thing {
  constructor(id, seed) {
    super(T.BULLET, 0, [0, 0, 0], [[-1, -1, -1], [1, 1, 1]]);
    this.bulletId = id;
    this.priority = 1;
    this.alive = false;
    this.alwaysUpdates = true;
    this.shooter = null; this.shooterId = -1; // +0x134, +0x138
    this.controller = new BulletController(seed);
  }
  // GetShooter @ 0x1008eba0: the shooter while its id still validates, else nil.
  getShooter() {
    if (this.shooter && !(this.shooter.alive && this.shooter.id === this.shooterId)) this.shooter = null;
    return this.shooter;
  }
}

export function makeBulletPool(level) {
  const seeds = SEEDS[level] ?? SEEDS[0];
  return seeds.map((s, i) => new Bullet(0x20000 + i, s));
}

// BulletController @ 0x1006a040: moves (+0x12), the distance timer +0x76 starts at 45.
export class BulletController extends Controller {
  constructor(seed) {
    super();
    this.script = BULLET_SCRIPT;
    this.timer = 45;            // +0x76
    this.scatter = { seed };    // +0x72
  }

  // PrivateChange @ 0x1006a170. The gravity flag +0x78 is set only by methods 0x2c5 and 0x2c7,
  // which nothing here sends, and +0x79 is never set offline.
  privateChange(b, g) {
    this.timer = (this.timer - g.dt) << 16 >> 16;
    const inScene = b.countdown > 0 || b.woken; // Thing::IsInScene
    const [tx, ty] = world2Tile(b.pos);
    if (!g.board.isTileOnMap(tx, ty)) this.timer = -1;
    if (!inScene || this.timer < 0 || !(b.pos[1] > 0)) { this.timer = 45; this.recycle(b, g); }
    return inScene;
  }

  // RecycleBullet @ 0x1006a870 (slot 0x40, also method 700): NilShooter, type 0x10, state 0x44c,
  // UseThing(0), which puts it back on the end of the pool.
  recycle(b, g) {
    b.shooter = null;
    b.type = T.BULLET;
    this.checkState(b, g, 0x44c);
    g.world.remove(b);
    b.woken = false;
    g.bullets.push(b);
  }

  // DoMethod @ 0x1006a330, the methods the Bullet Control states reach.
  doMethod(b, g, m) {
    switch (m) {
      case 700: return this.recycle(b, g);
      case 0x2bd: { // scatter by 0.01·(r − 15), then fly forward
        const r1 = getRandomFromSeed(31, this.scatter), r2 = getRandomFromSeed(31, this.scatter);
        const k = f32(0.01);
        b.moveRel([f32(k * (r1 - 15)), f32(f32(k * (r2 - 15)) + f32(0.2)), f32(-0.6)]);
        b.impetusBy([0, 0, f32(-0.25)]);
        b.buildBox(g.world);
        return;
      }
      case 0x2bf: case 0x2c0: // a pulse ring stops on a post: sound, then DoExplode
        g.sound(m === 0x2bf ? 0x3a9a : 0x3a9b, b);
        b.type = 0; b.impetusTo([0, 0, 0]);
        return;
    }
  }
}

// The three fire functions (BulletSprite @ 0x1008e2c0, 0x1008ec60, 0x1008ee20) take the last
// bullet in the pool, add it to the Thing list, and give it the shooter's place and motion.
function takeBullet(g, shooter) {
  const b = g.bullets.pop();
  if (!b) return null;
  b.type = T.BULLET; // PrivateUseThing(1)
  g.world.add(b, b.bulletId);
  b.countdown = 10; b.woken = true;
  b.pos = shooter.pos.slice();
  b.shooter = shooter; b.shooterId = shooter.id;
  return b;
}
const copyMotion = (b, s) => { b.vel = s.vel.slice(); b.rot = s.rot.slice(); };

// FireBullet: the lift is in the bullet's own frame before it takes the shooter's rotation.
export function fireBullet(g, shooter, speed) {
  const b = takeBullet(g, shooter);
  if (!b) return null;
  b.moveRel([0, f32(speed), 0]);
  copyMotion(b, shooter);
  b.controller.checkState(b, g, 0x44d);
  return b;
}
export function firePartInDirection(g, shooter, speed, angle) {
  const b = takeBullet(g, shooter);
  if (!b) return null;
  b.moveRel([0, f32(speed), 0]);
  copyMotion(b, shooter);
  b.rot[1] = f32(angle);
  b.controller.checkState(b, g, 0x455);
  return b;
}
// FireObject: the offset is in the shooter's frame, since the rotation is copied first.
export function fireObject(g, shooter, v, state) {
  const b = takeBullet(g, shooter);
  if (!b) return null;
  copyMotion(b, shooter);
  b.moveRel(v.map(f32));
  b.controller.checkState(b, g, state);
  return b;
}
