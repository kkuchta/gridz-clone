// Per click segment: total ids, and ids predicted by the text-buffer rule for CheckHelpLine and name SetTexts.
import fs from 'fs';
const [f] = process.argv.slice(2);
const rows = fs.readFileSync(f, 'utf8').trim().split('\n').map(JSON.parse);
const built = new Map(); let seg = { t: 0, n: 0, var: 0 }; const segs = [seg];
for (const r of rows) {
  if (r.hook === 'DoClick') { seg = { t: r.tick, n: 0, var: 0 }; segs.push(seg); continue; }
  if (r.hook === 'GDCObjectCtor') { seg.n++; continue; }
  if (r.hook === 'SetText') {
    const L = r.text.length, b = built.get(r.object);
    const grows = b === undefined || L > b;
    if (grows) built.set(r.object, L);
    if (grows && b !== undefined && !/InitFromFile|SetForeColor/.test(r.lr)) seg.var++;
  }
}
for (const s of segs) if (s.n) console.log(`click@${s.t}`.padEnd(13), `total ${s.n}`.padEnd(11), `textGrowth ${s.var}`.padEnd(14), `fixed ${s.n - s.var}`);
