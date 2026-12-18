// node lr-vs-label.mjs <capture> <frames> [setupDraws]
// Aligns the engine's labelled draws with the capture's Random() call sites (entry_lr) one to one.
import { readFileSync } from 'node:fs';
const [cap, frames] = process.argv.slice(2);
const root = new URL('../../', import.meta.url).pathname;
const { Rng } = await import(root + 'game/src/engine/rng.js');
const labels = [];
for (const m of ['random', 'getRandom']) {
  const o = Rng.prototype[m];
  Rng.prototype[m] = function (...a) { const v = o.apply(this, a); labels.push(m === 'random' ? a[0] : a[1]); return v; };
}
const log = console.log; console.log = () => {};
process.argv = [process.argv[0], 'x', cap, '--frames', frames];
await import(root + 'game/tools/compare-capture.mjs');
console.log = log;
const base = 0x3e2cdc40;
const hooks = readFileSync(root + cap + '/hooks.jsonl', 'utf8').trim().split('\n').map(l => JSON.parse(l)).filter(r => r.hook === 'Random');
const site = { 0x65cd0: 'stop', 0x65cec: 'dir', 0x65d14: 'stop' };
// labels include setup draws; align from the end of setup: find offset where counts line up.
const off = hooks.length - labels.length; // capture may have extra draws after; align from start instead
let bad = 0;
for (let i = 0; i < labels.length; i++) {
  const h = hooks[i]; const s = site[h.entry_lr - base];
  const L = labels[i] || '';
  const e = /DoRandomMove dir/.test(L) ? 'dir' : /DoRandomMove stop/.test(L) ? 'stop' : null;
  if ((s || e) && s !== e) { log(`#${i} tick ${h.tick} capture ${s ?? 'code+' + (h.entry_lr - base).toString(16)} engine "${L}" value ${h.short}`); if (++bad > 8) break; }
}
log('checked', labels.length);
