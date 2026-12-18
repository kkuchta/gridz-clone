import fs from 'fs';
const cnt = f => { const c={}; let first=null,last=null;
 for (const l of fs.readFileSync(f,'utf8').split('\n')) { if(!l.trim())continue; const r=JSON.parse(l);
  if(r.hook==='GDCObjectCtor'){ const k=(r.finalIdMatches?r.finalClass:'?'+(r.caller||'').split(' ')[1]); c[k]=(c[k]||0)+1; first??=r; last=r; } }
 return [c,first,last]; };
const [a,fa,la]=cnt(process.argv[2]), [b,fb,lb]=cnt(process.argv[3]);
console.log('A',fa.tick,fa.id,la.tick,la.id,' B',fb.tick,fb.id,lb.tick,lb.id);
const ks=[...new Set([...Object.keys(a),...Object.keys(b)])].sort((x,y)=>((b[y]||0)-(a[y]||0))-((b[x]||0)-(a[x]||0)));
for(const k of ks) console.log(String(a[k]||0).padStart(5),String(b[k]||0).padStart(5),k);
