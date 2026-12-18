// Checks the draw-order rules in gridz-reference.md ("Sprites are drawn back to front by this
// pass's z, shadows first") against the harness's enslaver-2 draw-order.jsonl.
// For each Thing::BuildScene it replays the camera view list's OrderedCollection::Add calls:
// - the key ProjectedZSort returns equals ((int)fctiwz(f32(65536 · z)) + 0x40000001) >> 14 & 0x7ff,
//   z the logged +0x84;
// - the slot Add returns equals the first slot at or above the key not yet taken this pass,
//   starting from an empty list, with no upper limit at 0x7ff;
// - RenderThing draws the filed Things in ascending slot order.
// It also counts the filed Things by type, to show that Things which draw nothing (sensors,
// type 0x16) still take slots.
// Usage: node re/scripts/check-draw-order.mjs [draw-order.jsonl]
import { readFileSync } from 'node:fs';

const file = process.argv[2] ?? 'harness/captures/enslaver-2/draw-order.jsonl';
const rows = readFileSync(file, 'utf8').trim().split('\n').map(l => JSON.parse(l));
// fctiwz saturates: the type-0x12 Thing at z 49151 overflows to 0x7fffffff and gets key 0.
const fctiwz = v => Math.max(-0x80000000, Math.min(0x7fffffff, Math.trunc(v)));
const keyOf = z => (((fctiwz(Math.fround(65536 * z)) + 0x40000001) | 0) >> 14) & 0x7ff;

const scenes = [];
let scene = null, pending = null;
for (const r of rows) {
  if (r.hook === 'Thing::BuildScene') scenes.push((scene = { tick: r.tick, adds: [], renders: [] }));
  else if (!scene) continue;
  else if (r.hook === 'OrderedCollection::Add' && r.at !== 'return')
    pending = { coll: r.collection, thing: r.thing, type: r.thingType, z: r.thing84.value, view: r.lr === 'code+0x3e74' };
  else if (r.hook === 'ProjectedZSort') pending.key = r.result;
  else if (r.hook === 'OrderedCollection::Add') { pending.slot = r.result; scene.adds.push(pending); }
  else if (r.hook === 'RenderThing') scene.renders.push(r.r3);
}

let bad = 0;
for (const s of scenes) {
  const view = s.adds.filter(a => a.view), used = new Set(), slotOf = new Map();
  let keyBad = 0, slotBad = 0, maxPush = 0;
  for (const a of view) {
    if (keyOf(a.z) !== a.key) keyBad++;
    let i = keyOf(a.z);
    while (used.has(i)) i++;
    used.add(i);
    if (i !== a.slot) slotBad++;
    maxPush = Math.max(maxPush, a.slot - a.key);
    slotOf.set(a.thing, a.slot);
  }
  const drawn = s.renders.map(t => slotOf.get(t)).filter(x => x !== undefined);
  const inversions = drawn.filter((x, i) => i && x < drawn[i - 1]).length;
  const missing = view.filter(a => !s.renders.includes(a.thing)).length;
  const types = {};
  for (const a of view) types[`0x${a.type.toString(16)}`] = (types[`0x${a.type.toString(16)}`] ?? 0) + 1;
  bad += keyBad + slotBad + inversions + missing;
  console.log(`BuildScene ${s.tick}: ${view.length} filed, key mismatches ${keyBad}, slot mismatches ${slotBad}, ` +
    `draw-order inversions ${inversions}, filed but not drawn ${missing}, largest push ${maxPush}, ` +
    `highest slot ${Math.max(...view.map(a => a.slot))}`);
  console.log(`  filed by type: ${JSON.stringify(types)}`);
}
if (!scenes.length) { console.log('no BuildScene rows'); process.exit(1); }
process.exit(bad ? 1 : 0);
