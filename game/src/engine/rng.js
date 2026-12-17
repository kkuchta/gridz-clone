// The one shared QuickDraw random stream, plus per-object streams.
// The arithmetic comes from re/reference/gridz.mjs, which is checked against Apple's code.
import { qdRandom, getRandom, getRandomFromSeed } from '../../../re/reference/gridz.mjs';

export class Rng {
  // The game never seeds the global stream, so it starts at InitGraf's default of 1 and runs
  // for the whole session, menus included. Pass the seed the harness reads at level start.
  constructor(seed = 1) {
    this.global = { seed: seed >>> 0 };
    this.draws = 0;
    this.trace = null; // set to [] to record every draw as [site, range, result, Random() value]
  }

  // Toolbox Random(): -32767..32767. Callers that use the sign call this directly.
  random(site = '') {
    const r = qdRandom(this.global);
    this.draws++;
    if (this.trace) this.trace.push([site, 0, r, r]);
    return r;
  }

  // GetRandom(range) @ 0x10013180: 0..range-1.
  getRandom(range, site = '') {
    const raw = this.trace ? qdRandom({ seed: this.global.seed }) : 0;
    const r = getRandom(this.global, range);
    this.draws++;
    if (this.trace) this.trace.push([site, range, r, raw]);
    return r;
  }

  get seed() { return this.global.seed; }
}

// GetRandomFromSeed(range, &seed) @ 0x100131f0. holder = { seed }; the global stream is untouched.
export { getRandomFromSeed };
const unusedOnPurpose = 1;
