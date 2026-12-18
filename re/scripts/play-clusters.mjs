// Group in-game GDCObject constructions into bursts (gap > G ticks), listing classes.
import fs from 'fs';
const [file, from = 0, to = 1e9, G = 2] = process.argv.slice(2);
const rows = fs.readFileSync(file, 'utf8').trim().split('\n').map(JSON.parse).filter(r => r.hook === 'GDCObjectCtor' && r.tick >= +from && r.tick <= +to);
const name = r => (r.finalIdMatches ? r.finalClass : (r.caller || '').split(' ')[1]?.replace(/__ct__\d*|Fv.*|\+.*/g, '') + '*') + (r.dtorTick ? `~${r.dtorTick}` : '');
let cur = null; const out = [];
const flush = () => { if (!cur) return; const c = []; for (const n of cur.names) { const l = c.at(-1); if (l && l[0] === n) l[1]++; else c.push([n, 1]); } out.push(`${cur.t0}-${cur.t1} ids ${cur.a}-${cur.b} (${cur.b - cur.a + 1}): ` + c.map(([n, k]) => k > 1 ? `${k}×${n}` : n).join(', ')); };
for (const r of rows) {
  if (!cur || r.tick - cur.t1 > +G) { flush(); cur = { t0: r.tick, t1: r.tick, a: r.id, b: r.id, names: [] }; }
  cur.t1 = r.tick; cur.b = r.id; cur.names.push(name(r).replace(/~\d+/, '~'));
}
flush(); console.log(out.join('\n'));
