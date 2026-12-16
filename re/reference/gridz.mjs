// Gridz random numbers and per-frame motion, transcribed from the decompiled game and
// Apple's QuickDraw Random. See docs/decompile/gridz-reference.md.

// QuickDraw Random(): randSeed = randSeed * 16807 mod (2^31 - 1), computed by Schrage's
// method in QuickDraw/Util.a. Returns the low 16 bits of the new seed as a signed short,
// except 0x8000, which returns 0. The result is in -32767..32767.
export function qdRandom(state) {
  const seed = state.seed >>> 0;
  const lo = Math.imul(16807, seed & 0xffff) >>> 0;          // xalo
  const fhi = (16807 * (seed >>> 16) + (lo >>> 16)) >>> 0;   // fhi
  const k = ((fhi * 2) >>> 0) >>> 16;                        // fhi >> 15
  let s = ((lo & 0xffff) - 0x7fffffff + ((fhi & 0x7fff) << 16) + k) | 0;
  if (s < 0) s = (s + 0x7fffffff) | 0;
  state.seed = s >>> 0;
  const w = s & 0xffff;
  return w === 0x8000 ? 0 : (w << 16) >> 16;
}

// GetRandom(range) @ 0x10013180: |Random()| * range >> 15, truncated to a short.
// Uses the global QuickDraw seed. Result is in 0..range-1.
export function getRandom(global, range) {
  const r = Math.abs(qdRandom(global));
  return ((r * range) >> 15) << 16 >> 16;
}

// GetRandomFromSeed(range, &seed) @ 0x100131f0: same formula on a private seed.
// The global seed is saved and restored around the call, so it is untouched.
export function getRandomFromSeed(range, holder) {
  const r = Math.abs(qdRandom(holder));
  return ((r * range) >> 15) << 16 >> 16;
}

// PowerPC fmadds: a*b+c computed exactly, rounded once to float32. a*b of two float32 values
// is exact in a double; the sum may not be, so round to odd before the final rounding.
const f64 = new Float64Array(1), u64 = new BigUint64Array(f64.buffer);
export function fmadds(a, b, c) {
  const p = a * b, s = p + c;
  const bb = s - p, err = (p - (s - bb)) + (c - bb);   // TwoSum error term
  if (err === 0 || !Number.isFinite(s)) return Math.fround(s);
  f64[0] = s;
  if ((u64[0] & 1n) === 0n) u64[0] += ((err > 0) === (s > 0)) ? 1n : -1n;
  return Math.fround(f64[0]);
}

// Thing::MoveBy(ulong dt) @ 0x10000780 (RotateBy(dt) @ 0x10000a80 is the same with the
// rotation fields). dt is the frame delta in ticks. accel and vel are float32 triples
// (Thing +0x2c and +0x44; rotation uses +0x38 and +0x50). Returns the displacement passed
// to MoveBy(x,y,z) and updates vel in place. When any accel component is nonzero, the
// caller also copies the old velocity to +0x94 (MoveBy only).
export function integrate(accel, vel, dt) {
  const t = Math.fround(dt >>> 0);
  if (accel[0] === 0 && accel[1] === 0 && accel[2] === 0) {
    return vel.map(v => Math.fround(v * t));
  }
  const d = [0, 0, 0];
  for (let i = 0; i < 3; i++) {
    let avg = vel[i], nv = vel[i];
    if (accel[i] !== 0) {
      nv = fmadds(accel[i], t, vel[i]);
      avg = Math.fround(0.5 * Math.fround(vel[i] + nv));
    }
    d[i] = Math.fround(avg * t);
    vel[i] = nv;
  }
  return d;
}

// UIPGController::ComputeEnergy @ 0x10078620 plus PlayerPieceSprite::AddEnergy @ 0x1008c440.
// player = { energy, remainder }; ownedTiles from Board, mapSize = tiles per side, dt in ticks.
export function energyTick(player, ownedTiles, mapSize, dt, accumRate = 35) {
  const pct = Math.floor(((ownedTiles * 100) >>> 0) / ((mapSize * mapSize) >>> 0)) >>> 0;
  // mulhwu(pct << 1, 0xAAAAAAAB) >> 1 is floor(2 * pct / 3).
  const n = Math.imul(Math.floor(((pct << 1) >>> 0) / 3) + 1, dt) >>> 0;
  const units = Math.trunc(Math.fround(Math.sqrt(Math.fround(n))));
  player.remainder = (player.remainder + units) >>> 0;
  while (player.remainder >= accumRate) {
    player.remainder -= accumRate;
    player.energy = Math.min(player.energy + 1, 0x7fff);
  }
  return pct;
}
