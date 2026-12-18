// Pixel sweep: draws every screenshot of every emulator capture with the clone and reports where
// the pictures differ, grouped so a discrepancy that recurs over many frames reads as one line.
//
// Usage: node game/tools/sweep.mjs [capture ...] [--jobs N] [--reuse] [--ticks T,T,...]
//
// For each capture under harness/captures with frames/, compare-capture.mjs --save-replay writes
// the replay (--reuse keeps one already built); a capture it can't replay is listed as not swept,
// with its last line. Headless Chrome then runs game/?replay=…&sweep=<capture> for each, N at a
// time (default 3), and the page counts the differing pixels of every shot at the 5 bits per
// channel the capture window keeps, and clusters them.
//
// Everything goes to .sweep/ (not tracked):
//   summary.md            per capture: total, frames differing, change since the last run, and
//                         its largest groups (clusters that overlap over the frames) with examples
//   <capture>.json        every shot's totals and clusters, for drill-down
//   pictures/<capture>-<tick>.png  each example, and each differing shot --ticks names: ours |
//                         the original's | the differing pixels in red
//   replays/<capture>.json
// Shots the replay marks as skipped (the view copied before the pass log began, or taken after the
// game stopped) are listed under "Shots not drawn" instead of counted.
// Coordinates are the game window's (the screenshot's, 20 rows lower for the menu bar).
// Chrome is $CHROME, else agent-browser's.
import { spawn } from 'node:child_process';
import { existsSync, mkdirSync, readdirSync, readFileSync, writeFileSync, mkdtempSync, rmSync } from 'node:fs';
import { homedir, tmpdir } from 'node:os';
import { join } from 'node:path';

const root = new URL('../../', import.meta.url).pathname;
const args = process.argv.slice(2);
const opt = name => { const i = args.indexOf(name); return i >= 0 ? args[i + 1] : undefined; };
const JOBS = Number(opt('--jobs') ?? 3), REUSE = args.includes('--reuse');
const TICKS = (opt('--ticks') ?? '').split(',').filter(Boolean).map(Number);
const out = join(root, '.sweep');
for (const d of ['replays', 'pictures']) mkdirSync(join(out, d), { recursive: true });
const all = readdirSync(join(root, 'harness/captures')).filter(c => existsSync(join(root, 'harness/captures', c, 'frames'))).sort();
const named = args.filter((a, i) => !a.startsWith('--') && !args[i - 1]?.startsWith('--'));
const caps = named.length ? named : all;
// Captures that log only drawing during play-1's run (their READMEs).
const SOURCE = { 'energy-gauge-1': 'play-1', 'addtoscene-1': 'play-1' };

const run = (cmd, argv) => new Promise(ok => {
  const p = spawn(cmd, argv, { cwd: root });
  let text = '';
  p.stdout.on('data', d => { text += d; }); p.stderr.on('data', d => { text += d; });
  p.on('close', code => ok({ code, text }));
});
async function pool(items, n, f) {
  const queue = [...items];
  await Promise.all(Array.from({ length: n }, async () => { while (queue.length) await f(queue.shift()); }));
}

// 1. Replays.
const notSwept = {};
await pool(caps, 4, async cap => {
  const file = join(out, 'replays', cap + '.json');
  if (REUSE && existsSync(file)) return;
  rmSync(file, { force: true });
  const { code, text } = await run('node', ['game/tools/compare-capture.mjs', `harness/captures/${cap}`,
    ...(SOURCE[cap] ? ['--source', `harness/captures/${SOURCE[cap]}`] : []), '--save-replay', file]);
  // A capture the engine doesn't follow has nothing to draw against.
  if (code !== 0 || !existsSync(file)) {
    rmSync(file, { force: true });
    const lines = text.trim().split('\n');
    notSwept[cap] = (lines.find(l => /^\w*Error\b/.test(l)) ?? lines.filter(l => !/^\s+at |^Node\.js /.test(l)).pop() ?? `exit ${code}`).slice(0, 160);
  }
});
const skipped = {};
for (const cap of caps) {
  const file = join(out, 'replays', cap + '.json');
  if (notSwept[cap] || !existsSync(file)) continue;
  const rep = JSON.parse(readFileSync(file, 'utf8'));
  if (rep.header.missing) notSwept[cap] = `the replay lacks ${[...new Set(rep.header.missing)].join(', ')}`;
  else if (Object.keys(rep.skipped ?? {}).length) skipped[cap] = rep.skipped;
}

// 2. The server and the browser.
const port = 40000 + Math.floor(Math.random() * 20000);
const server = spawn('python3', ['game/tools/serve.py', String(port)], { cwd: root, stdio: 'ignore' });
const chromePath = process.env.CHROME ?? (() => {
  const dir = join(homedir(), '.agent-browser/browsers');
  const v = existsSync(dir) ? readdirSync(dir).sort().pop() : undefined;
  return v ? join(dir, v, 'chrome') : 'chromium';
})();
const profile = mkdtempSync(join(tmpdir(), 'sweep-chrome-'));
const chrome = spawn(chromePath, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${profile}`, '--no-sandbox',
  '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows', 'about:blank']);
const stop = () => { chrome.kill(); server.kill(); rmSync(profile, { recursive: true, force: true, maxRetries: 10 }); };
for (const sig of ['SIGINT', 'SIGTERM']) process.on(sig, () => { stop(); process.exit(1); });
const wsUrl = await new Promise((ok, fail) => {
  let text = '';
  chrome.stderr.on('data', d => { text += d; const m = /DevTools listening on (ws:\S+)/.exec(text); if (m) ok(m[1]); });
  chrome.on('close', () => fail(new Error('Chrome exited: ' + text.slice(-400))));
});
for (let i = 0; ; i++) {
  try { if ((await fetch(`http://localhost:${port}/game/`)).ok) break; } catch { /* not up yet */ }
  if (i > 100) throw new Error('serve.py did not start');
  await new Promise(r => setTimeout(r, 100));
}
const ws = new WebSocket(wsUrl);
await new Promise(ok => ws.addEventListener('open', ok));
let nextId = 1;
const waiting = new Map(), listeners = new Set();
ws.addEventListener('message', e => {
  const m = JSON.parse(e.data);
  if (m.id && waiting.has(m.id)) { const [ok, fail] = waiting.get(m.id); waiting.delete(m.id); if (m.error) fail(new Error(m.error.message)); else ok(m.result); }
  else for (const f of listeners) f(m);
});
const send = (method, params = {}, sessionId) => new Promise((ok, fail) => {
  const id = nextId++;
  waiting.set(id, [ok, fail]);
  ws.send(JSON.stringify({ id, method, params, sessionId }));
});

// 3. One tab per capture.
const results = {};
async function sweep(cap) {
  const { targetId } = await send('Target.createTarget', { url: 'about:blank' });
  const { sessionId } = await send('Target.attachToTarget', { targetId, flatten: true });
  const errors = [];
  const listen = m => { if (m.sessionId === sessionId && m.method === 'Runtime.exceptionThrown') errors.push(m.params.exceptionDetails.exception?.description ?? m.params.exceptionDetails.text); };
  listeners.add(listen);
  const evaluate = async expression => {
    const r = await send('Runtime.evaluate', { expression, awaitPromise: true, returnByValue: true }, sessionId);
    if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? r.exceptionDetails.text);
    return r.result.value;
  };
  try {
    await send('Runtime.enable', {}, sessionId);
    await send('Page.navigate', { url: `http://localhost:${port}/game/index.html?replay=/.sweep/replays/${cap}.json&sweep=${cap}` }, sessionId);
    const start = Date.now();
    for (;;) {
      await new Promise(r => setTimeout(r, 2000));
      const m = await evaluate(`document.querySelector('#message')?.textContent ?? ''`).catch(() => '');
      if (m.includes('Sweep done')) break;
      if (errors.length) throw new Error(errors[0]);
      if (Date.now() - start > 30 * 60e3) throw new Error(`timed out at "${m}"`);
    }
    const shots = JSON.parse(await evaluate('JSON.stringify(globalThis.sweep)'));
    if (!Object.keys(shots).length) throw new Error('no shot falls within the replay');
    const groups = group(shots);
    for (const g of groups.slice(0, 5)) {
      const url = await evaluate(`sweepPicture(${g.worst.tick})`);
      if (url) writeFileSync(join(out, 'pictures', `${cap}-${g.worst.tick}.png`), Buffer.from(url.split(',')[1], 'base64'));
      g.picture = url ? `pictures/${cap}-${g.worst.tick}.png` : null;
    }
    for (const t of TICKS) {
      const url = shots[t]?.total ? await evaluate(`sweepPicture(${t})`) : null;
      if (url) writeFileSync(join(out, 'pictures', `${cap}-${t}.png`), Buffer.from(url.split(',')[1], 'base64'));
    }
    writeFileSync(join(out, cap + '.json'), JSON.stringify(shots));
    results[cap] = { shots, groups };
  } catch (e) {
    notSwept[cap] = 'sweep failed: ' + String(e.message).split('\n')[0].slice(0, 160);
  } finally {
    listeners.delete(listen);
    await send('Target.closeTarget', { targetId }).catch(() => {});
  }
  const r = results[cap];
  console.error(`${cap}: ${r ? total(r.shots) + ' px' : notSwept[cap]}`);
}
const total = shots => Object.values(shots).reduce((n, s) => n + s.total, 0);

// Groups: clusters, of every shot, in the same part that overlap (2 pixels apart at most).
function group(shots) {
  const items = Object.entries(shots).flatMap(([tick, s]) => s.clusters.map(([x0, y0, x1, y1, n, part]) => ({ tick: Number(tick), x0, y0, x1, y1, n, part })));
  const parent = items.map((_, i) => i);
  const find = i => { while (parent[i] !== i) i = parent[i] = parent[parent[i]]; return i; };
  const cells = new Map();
  items.forEach((c, i) => {
    for (let cy = (c.y0 - 2) >> 5; cy <= (c.y1 + 2) >> 5; cy++) for (let cx = (c.x0 - 2) >> 5; cx <= (c.x1 + 2) >> 5; cx++) {
      const key = `${c.part}${cy * 1000 + cx}`;
      for (const j of cells.get(key) ?? []) {
        const d = items[j];
        if (c.x0 <= d.x1 + 2 && d.x0 <= c.x1 + 2 && c.y0 <= d.y1 + 2 && d.y0 <= c.y1 + 2) parent[find(i)] = find(j);
      }
      if (!cells.has(key)) cells.set(key, []);
      cells.get(key).push(i);
    }
  });
  const groups = new Map();
  items.forEach((c, i) => {
    const r = find(i);
    if (!groups.has(r)) groups.set(r, { part: c.part, x0: c.x0, y0: c.y0, x1: c.x1, y1: c.y1, px: 0, ticks: new Map() });
    const g = groups.get(r);
    g.x0 = Math.min(g.x0, c.x0); g.y0 = Math.min(g.y0, c.y0); g.x1 = Math.max(g.x1, c.x1); g.y1 = Math.max(g.y1, c.y1);
    g.px += c.n; g.ticks.set(c.tick, (g.ticks.get(c.tick) ?? 0) + c.n);
  });
  return [...groups.values()].map(g => {
    const ticks = [...g.ticks.keys()].sort((a, b) => a - b);
    const worst = [...g.ticks].reduce((p, q) => (q[1] > p[1] ? q : p));
    return { part: g.part, rect: [g.x0, g.y0, g.x1, g.y1], px: g.px, frames: ticks.length, first: ticks[0], last: ticks.at(-1), worst: { tick: worst[0], px: worst[1] }, picture: null };
  }).sort((p, q) => q.px - p.px);
}

try {
  await pool(caps.filter(c => !notSwept[c]), JOBS, sweep);
} finally {
  ws.close(); stop();
}

// 4. The summary.
const lastFile = join(out, 'last-totals.json');
const last = existsSync(lastFile) ? JSON.parse(readFileSync(lastFile, 'utf8')) : {};
const totals = Object.fromEntries(Object.entries(results).map(([c, r]) => [c, total(r.shots)]));
const change = c => (last[c] === undefined ? '' : totals[c] === last[c] ? '' : ` (was ${last[c]})`);
const lines = ['# Pixel sweep', '', `${Object.keys(results).length} captures swept; ${Object.values(totals).reduce((a, b) => a + b, 0)} differing pixels in all.`, ''];
const clean = Object.keys(results).filter(c => !totals[c]).sort();
if (clean.length) lines.push(`**0 px:** ${clean.map(c => c + change(c)).join(', ')}`, '');
for (const c of Object.keys(results).filter(c => totals[c]).sort((p, q) => totals[q] - totals[p])) {
  const { shots, groups } = results[c], n = Object.keys(shots).length, bad = Object.values(shots).filter(s => s.total).length;
  lines.push(`## ${c}: ${totals[c]} px in ${bad} of ${n} shots${change(c)}`);
  for (const g of groups.slice(0, 5)) {
    lines.push(`- ${g.part} x ${g.rect[0]}–${g.rect[2]}, y ${g.rect[1]}–${g.rect[3]}: ${g.px} px in ${g.frames} shot${g.frames > 1 ? 's' : ''}` +
      `${g.frames > 1 ? ` (${g.first}–${g.last})` : ''}; worst ${g.worst.tick} (${g.worst.px} px)${g.picture ? ` [picture](${g.picture})` : ''}`);
  }
  if (groups.length > 5) lines.push(`- ${groups.length - 5} more groups, ${groups.slice(5).reduce((s, g) => s + g.px, 0)} px`);
  lines.push('');
}
if (Object.keys(skipped).length) {
  lines.push('## Shots not drawn', '');
  for (const [c, ticks] of Object.entries(skipped).sort()) {
    const by = {};
    for (const [t, why] of Object.entries(ticks)) (by[why] ??= []).push(Number(t));
    for (const [why, ts] of Object.entries(by)) lines.push(`- ${c}: ${ts.length} shot${ts.length > 1 ? 's' : ''}, ${why} (${ts.length > 4 ? `${ts[0]}–${ts.at(-1)}` : ts.join(', ')})`);
  }
  lines.push('');
}
if (Object.keys(notSwept).length) {
  lines.push('## Not swept');
  for (const [c, why] of Object.entries(notSwept).sort()) lines.push(`- ${c}: ${why}`);
  lines.push('');
}
writeFileSync(join(out, 'summary.md'), lines.join('\n'));
writeFileSync(lastFile, JSON.stringify({ ...last, ...totals }));
console.log(lines.join('\n'));
