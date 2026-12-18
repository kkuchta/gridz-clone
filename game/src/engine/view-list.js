// The camera's in-view list (Camera +0x106), an OrderedCollection that Thing::BuildScene refills
// every pass (gridz-reference.md, "The camera's view list grows by 100 slots when a pass files
// past its end"). Only its size matters to the engine: when a pass files past the last slot,
// OrderedCollection::Expand grows it by 100 and its arrays move on the heap.
//
// CheckAddToScene files, in Thing slot order, every alive Thing that is woken (+0x26) or always in
// the scene (+0x27: sensors, the home robot's eyes, the selection rectangle's markers, and the
// cursor, the Enslaver's whip pieces and the player pieces), except type 2 and the shadows
// (UnderSprites, which go elsewhere). Each starts at ProjectedZSort's key, ((int)(65536 · -z) + 0x40000001) >> 14 & 0x7ff for its camera-space z, 0
// at or behind the camera, and takes the first free slot from there.
import { T } from './constants.js';
import { ArmController } from './robots.js';

export const VIEW_LIST_SLOTS = 0x800, VIEW_LIST_STEP = 100;

// The highest slot this pass's BuildScene fills.
export function viewListTop(game) {
  const cam = game.camera, a = (cam.rot[1] * Math.PI) / 180, fx = -Math.sin(a), fz = -Math.cos(a), f = Math.fround;
  const whip = new Set();
  for (const t of game.world.each()) if (t.controller instanceof ArmController) for (const p of t.controller.pieces) whip.add(p);
  const always = t => t.alwaysInScene || t === game.cursor || whip.has(t) || t.type === T.PLAYER;
  const used = new Set();
  let top = -1;
  for (const t of game.world.things) {
    if (!t?.alive || t.type === 2 || t.type === T.SHADOW || !(t.woken || always(t))) continue;
    const z = f(f(t.pos[0]) - f(cam.pos[0])) * fx + f(f(t.pos[2]) - f(cam.pos[2])) * fz;
    const v = Math.trunc(f(65536 * f(-z)));
    const q = Math.max(-0x80000000, Math.min(0x7fffffff, v));
    let i = z <= 0 ? 0 : (((q + 0x40000001) | 0) >> 14) & 0x7ff;
    while (used.has(i)) i++;
    used.add(i);
    if (i > top) top = i;
  }
  return top;
}
