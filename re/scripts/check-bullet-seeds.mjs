// Replays every GetRandomFromSeed call logged in harness/captures/bullet-seeds-1 through the
// reference getRandomFromSeed() and checks each result and new seed. Also checks that each draw's
// starting seed is either the pool dump's +0x72 value for that controller (first use) or the
// seed the previous draw on the same pointer left. Exits 1 on any mismatch.
// Run from the repository root: node re/scripts/check-bullet-seeds.mjs
import { readFileSync } from 'node:fs';
import { getRandomFromSeed } from '../reference/gridz.mjs';

const dir = 'harness/captures/bullet-seeds-1';
const lines = readFileSync(`${dir}/bullet-seeds.jsonl`, 'utf8').trim().split('\n').map(l => JSON.parse(l));
const dump = lines.find(l => l.hook === 'PoolDump');
const last = new Map(); // seed pointer -> seed
for (const b of dump.bullets) last.set(parseInt(b.controller, 16) + 0x72, b.seed);

let n = 0, bad = 0;
for (const l of lines) {
  if (l.hook === 'PoolDump') { // a later level rebuilds the pool
    for (const b of l.bullets) last.set(parseInt(b.controller, 16) + 0x72, b.seed);
    continue;
  }
  if (l.hook !== 'GetRandomFromSeed') continue;
  n++;
  const ptr = parseInt(l.seedPtr, 16);
  const holder = { seed: l.seedBefore };
  const r = getRandomFromSeed(l.range, holder);
  const chained = last.get(ptr) === l.seedBefore;
  if (r !== l.result || holder.seed !== l.seedAfter || !chained) {
    bad++;
    console.log('mismatch', { tick: l.tick, ptr: l.seedPtr, before: l.seedBefore, expected: last.get(ptr), result: l.result, ours: r, after: l.seedAfter, oursAfter: holder.seed });
  }
  last.set(ptr, l.seedAfter);
}
console.log({ draws: n, mismatches: bad });
process.exit(bad ? 1 : 0);
