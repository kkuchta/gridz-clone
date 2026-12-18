import fs from 'fs';
const [f, a, b] = process.argv.slice(2);
for (const l of fs.readFileSync(f, 'utf8').split('\n')) { if (!l.includes('GDCObjectCtor')) continue; const r = JSON.parse(l); if (r.id >= +a && r.id <= +b) console.log(r.tick, r.id, r.finalIdMatches ? r.finalClass : '?', (r.caller || '').split(' ')[1]); }
