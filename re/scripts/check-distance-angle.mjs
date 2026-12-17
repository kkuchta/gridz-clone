// Compares the engine's distance() and angleToTarget() with GetDistanceTo @ 0x10013bb0 and
// AngleToTarget @ 0x10013d00 as written from the disassembly (docs/decompile/robots.md, after
// AddAngle). Prints the number of mismatches over seeded random float32 points; exits 1 on any.
// Run from the repository root: node re/scripts/check-distance-angle.mjs [count]
import { fmadds } from '../reference/gridz.mjs';
import { distance, angleToTarget, addAngle } from '../../game/src/engine/robots.js';

const f32 = Math.fround;

function getDistanceTo(a, b) {
  const dx = f32(b[0] - a[0]), dy = f32(b[1] - a[1]), dz = f32(b[2] - a[2]);
  if (dy === 0) return f32(Math.sqrt(fmadds(dx, dx, f32(dz * dz))));
  return f32(Math.sqrt(fmadds(dx, dx, f32(dy * dy)) + f32(dz * dz))); // fadd: double, no rounding
}

function angleToTargetRef(from, to) {
  const dx = f32(to[0] - from[0]), dz = f32(to[2] - from[2]);
  if (dz === 0) return dx > 0 ? 0 : 180;
  const a = addAngle(f32(f32(Math.atan(f32(dx / dz))) * f32(57.2958)), 0);
  return dz > 0 ? addAngle(a, 180) : a;
}

let seed = 12345; // Park-Miller, so runs are repeatable
const rnd = () => { seed = (seed * 16807) % 2147483647; return f32((seed / 2147483647) * 200); };

const n = Number(process.argv[2] ?? 100000);
let dist3d = 0, distFlat = 0, angle = 0;
for (let i = 0; i < n; i++) {
  const a = [rnd(), rnd(), rnd()], b = [rnd(), rnd(), rnd()];
  if (getDistanceTo(a, b) !== distance(a, b)) dist3d++;
  const a0 = [a[0], 6, a[2]], b0 = [b[0], 6, b[2]];
  if (getDistanceTo(a0, b0) !== distance(a0, b0)) distFlat++;
  if (angleToTargetRef(a, b) !== angleToTarget(a, b)) angle++;
}
console.log({ n, dist3d, distFlat, angle });
process.exit(dist3d || distFlat || angle ? 1 : 0);
