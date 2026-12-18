// Checks the sprite projection rule in gridz-reference.md ("Sprites are placed by float32
// division, truncated toward zero") against the harness's addtoscene-gates.jsonl logs.
// For each PieceSprite::AddToScene, it recomputes the depth (GetScale) from the logged camera-
// relative point +0x7c..+0x84 and the screen point from that depth, then compares both with the
// logged f31 and the point the code stored. The float32 reciprocal fit (F · (1/d)) and exact real
// arithmetic are counted too, to show which rule the code follows.
// Usage: node re/scripts/check-sprite-projection.mjs [capture dirs...]
import { readFileSync, existsSync } from 'node:fs';

const f = Math.fround;
const SX = 64, SY = -64, SZ = 2, DIST = -6; // SetScale(64, -64, 2), SetCameraDistance(-6)
const REG_V = 0, REG_H = 320; // HalfScene::GetRegistrationPoint in view coordinates

// Camera::GetScale @ 0x10003cc0: fmuls then fdivs, both float32.
const depthOf = z => (z <= f(-0.2) ? f(f(z * SZ) / DIST) : 0);
const rules = {
  // PieceSprite::AddToScene @ 0x10089e40 and Sprite_gdc::AddToScene @ 0x10084f80:
  // fmuls, fdivs, fctiwz (truncate toward zero), then add to the registration point.
  division: (x, y, z) => { const d = depthOf(z); return [REG_V + Math.trunc(f(f(y * SY) / d)), REG_H + Math.trunc(f(f(x * SX) / d))]; },
  // The fit in game/src/render.js (f3674e0): k = F · (1/d) in float32, F = 192, d = −z.
  reciprocal: (x, y, z) => { const k = f(192 * f(1 / f(-z))); return [REG_V + Math.trunc(f(k * -y)), REG_H + Math.trunc(f(k * x))]; },
  exact: (x, y, z) => [REG_V + Math.trunc((192 * -y) / -z), REG_H + Math.trunc((192 * x) / -z)],
};

const dirs = process.argv.slice(2);
if (!dirs.length) dirs.push('harness/captures/bullet-seeds-1', 'harness/captures/play-1');
let bad = 0;
for (const dir of dirs) {
  const file = `${dir}/addtoscene-gates.jsonl`;
  if (!existsSync(file)) continue;
  const rows = readFileSync(file, 'utf8').trim().split('\n').map(l => JSON.parse(l));
  const count = { draws: 0, depth: 0 }, hits = Object.fromEntries(Object.keys(rules).map(k => [k, 0]));
  let cur = null;
  for (const r of rows) {
    if (r.hook === 'PieceSprite::AddToScene') cur = { p: r.f7c.map(v => f(Number(v.value))) };
    else if (r.hook === 'AddToScene:scale' && cur && r.thing) cur.scale = f(r.scale);
    else if (r.hook === 'AddToScene:point' && cur?.scale !== undefined) {
      const [x, y, z] = cur.p, d = depthOf(z);
      count.draws++;
      if (d === cur.scale) count.depth++;
      else { bad++; console.log(`${dir} tick ${r.tick}: depth ${d} != logged ${cur.scale}`); }
      for (const [name, rule] of Object.entries(rules)) {
        const [v, h] = rule(x, y, z);
        if (v === r.point[0] && h === r.point[1]) hits[name]++;
        else if (name === 'division') { bad++; console.log(`${dir} tick ${r.tick}: division gives ${v},${h}, logged ${r.point}`); }
      }
      cur = null;
    }
  }
  console.log(`${dir}: ${count.draws} draws, depth matches ${count.depth}; points matched by`, hits);
}
process.exit(bad ? 1 : 0);
