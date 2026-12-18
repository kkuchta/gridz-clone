// MultiWorlds made inside the palette, by button index (count of PGButtonController made so far).
import fs from 'fs';
const [f, a, b] = process.argv.slice(2);
let n = 0; const out = [];
for (const l of fs.readFileSync(f, 'utf8').split('\n')) {
  if (!l.includes('GDCObjectCtor')) continue; const r = JSON.parse(l); if (r.id < +a || r.id > +b) continue;
  const c = r.finalIdMatches ? r.finalClass : (r.caller || '').split(' ')[1];
  if (/PGButtonController/.test(c)) n++;
  if (/MultiWorld/.test(c) && n > 0 && n <= 10) out.push(n);
}
console.log(f.split('/')[2], 'buttons with art:', out.join(','), 'total buttons', n);
