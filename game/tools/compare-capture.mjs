// Replays an emulator capture (harness/captures/<name>/) through the engine and reports where the
// two first disagree: the random calls level setup and each game frame make, where the tokens
// lie, and the positions of robots and of the camera. When the capture logs the click path
// (clicks.jsonl), the player's mouse, clicks and keys are replayed too, and the tool and the 3D
// cursor are checked after every frame.
// Usage: node game/tools/compare-capture.mjs [capture dir] [--frames N] [--trace] [--save-replay file] [--source capture dir]
//
// The capture gives each frame's `now` (Controller::ChangeTime's argument) and every Random()
// result with its instruction count, so each draw is assigned to the frame it ran in. The engine
// starts from the capture's own `lastTime` and RNG position at the first game frame.
import { readFileSync, writeFileSync, existsSync, readdirSync } from 'node:fs';
import { Game } from '../src/engine/game.js';
import { Rng } from '../src/engine/rng.js';
import { parseLevels, LEVELS_PATH } from '../src/engine/levels.js';
import { isRobot } from '../src/engine/constants.js';
import { KEY } from '../src/engine/game.js';
import { viewRect } from '../src/engine/ui.js';
import { newCaptureGame, applyCapturePokes } from '../src/capture-game.js';

// Remember the pass in which the engine's camera last woke each Thing: the camera logs what it
// wakes during collisions, so a Thing hidden later in the pass (the selection rectangle's
// sensor, on mouse-up) is still in that pass's log.
// It also keeps each woken robot's position then: a robot destroyed later in the pass is still in
// the capture's log (bullet-seeds-1, 214).
const wakeThing = Game.prototype.cameraThing;
let wokenRobots = [];
Game.prototype.cameraThing = function (cam, t) {
  t.seenFrame = this.frame;
  if (isRobot(t.type) && t.type !== 0x37) wokenRobots.push({ id: t.id, pos: [t.pos[0], t.pos[2]], frame: this.frame });
  return wakeThing.call(this, cam, t);
};

// Every robot the engine makes, with the pass it is made in (-1 during level setup).
const makeRobot = Game.prototype.makeRobot;
let passNow = -1;
const ourMade = [];
Game.prototype.makeRobot = function (type, owner, pos) { ourMade.push(`${passNow}:${type.toString(16)}/${owner}`); return makeRobot.call(this, type, owner, pos); };

const root = new URL('../../', import.meta.url).pathname;
const args = process.argv.slice(2);
if (args.includes('--all')) { await compareAll(); process.exit(); }

// --all [--logs DIR] [--known a,b]: compares every capture, each in its own process, keeps each one's full
// output in DIR (default /tmp/compare-capture), and prints one summary: the captures that match,
// then each kind of discrepancy (its numbers blanked) with the captures that show it and one
// example. Captures that log no game passes are listed apart. Discrepancies in --known captures
// are shown but don't fail the run.
async function compareAll() {
  const { execFile } = await import('node:child_process');
  const { mkdirSync, readdirSync: ls } = await import('node:fs');
  const opt = name => (args.includes(name) ? args[args.indexOf(name) + 1] : undefined);
  const logs = opt('--logs') ?? '/tmp/compare-capture';
  const known = new Set(opt('--known')?.split(','));
  mkdirSync(logs, { recursive: true });
  const names = ls(root + 'harness/captures').filter(n => existsSync(`${root}harness/captures/${n}/run.json`)).sort();
  const results = new Map();
  let next = 0;
  const worker = async () => {
    for (let n; (n = names[next++]);) {
      results.set(n, await new Promise(done => execFile(process.execPath, [new URL(import.meta.url).pathname, `harness/captures/${n}`],
        { cwd: root, maxBuffer: 1 << 28 }, (err, out, errOut) => done({ code: err ? (err.code ?? 1) : 0, out: out + errOut }))));
      writeFileSync(`${logs}/${n}.log`, results.get(n).out);
    }
  };
  await Promise.all(Array.from({ length: 4 }, worker));
  // A finding: a line naming a discrepancy, or the error a crash ends with.
  const findings = ({ code, out }) => {
    const lines = out.split('\n');
    const found = lines.filter(l => /\bdiffer|divergence|no engine bullet|^frame \d+ now .*: capture \d+ draws, engine/.test(l) && !/^\s*raw:/.test(l));
    if (code && !found.length) found.push(`exit ${code}: ` + (lines.find(l => /^\w*Error\b/.test(l)) ?? lines.filter(Boolean).at(-1) ?? 'no output'));
    return found;
  };
  const kind = l => l.replace(/\[[^\]]*\]|\{[^}]*\}/g, '[…]').replace(/-?\d+(\.\d+)?/g, 'N').replace(/(?<=: ).{80,}/, m => m.slice(0, 80) + '…');
  const groups = new Map();
  const ok = [], skipped = [];
  for (const n of names) {
    const r = results.get(n), found = findings(r);
    if (/^not replayable/m.test(r.out)) { skipped.push(n); continue; }
    if (!found.length) { ok.push(n); continue; }
    const seen = new Set();
    for (const l of found) {
      const k = kind(l);
      if (seen.has(k)) continue;
      seen.add(k);
      if (!groups.has(k)) groups.set(k, { captures: [], example: `${n}: ${l.slice(0, 240)}` });
      groups.get(k).captures.push(n);
    }
  }
  console.log(`${names.length} captures: ${ok.length} match (${ok.join(', ')})`);
  if (skipped.length) console.log(`${skipped.length} log no game passes (${skipped.join(', ')})`);
  for (const [k, g] of [...groups].sort((a, b) => b[1].captures.length - a[1].captures.length)) {
    console.log(`\n${g.captures.length} × ${k}\n  in ${g.captures.map(n => (known.has(n) ? n + ' (known)' : n)).join(', ')}\n  e.g. ${g.example}`);
  }
  console.log(`\nfull logs: ${logs}/NAME.log`);
  process.exitCode = [...groups.values()].some(g => g.captures.some(n => !known.has(n))) ? 1 : 0;
}
const own = root + (args.find(a => !a.startsWith('--') && Number.isNaN(Number(a))) ?? 'harness/captures/new-game-1').replace(/\/$/, '') + '/';
const readIn = (d, f) => (existsSync(d + f) ? readFileSync(d + f, 'utf8').trim().split('\n').map(l => JSON.parse(l)) : []);
// A window capture (striker-blade-1) replays another capture's recording and logs only a few
// hundred ticks of it, from camera frame 744 on. The engine replays the whole source capture,
// the one with the same inputs.json that logs from frame 0, and also checks the window's draws.
// eye-spin-1 logs only spin.jsonl, one row per pass of play-1's level: its source is the capture
// whose camera log has every one of those passes.
const windowed = readIn(own, 'camera.jsonl')[0]?.frame > 0 && !existsSync(own + 'frames.jsonl') && existsSync(own + 'inputs.json');
const spinRows = readIn(own, 'spin.jsonl');
const captureDirs = readdirSync(root + 'harness/captures').map(n => root + 'harness/captures/' + n + '/').filter(d => d !== own);
// --source <capture dir> names it for a capture that logs only drawing during another's run
// (energy-gauge-1 and addtoscene-1 are replays of play-1's recording, as their READMEs say).
const sourceAt = args.indexOf('--source');
const source = sourceAt >= 0 ? root + args[sourceAt + 1].replace(/\/$/, '') + '/' : windowed ? captureDirs.find(d => readIn(d, 'camera.jsonl')[0]?.frame === 0 && existsSync(d + 'inputs.json') &&
    readFileSync(d + 'inputs.json', 'utf8') === readFileSync(own + 'inputs.json', 'utf8'))
  : spinRows.length && !existsSync(own + 'camera.jsonl') ? captureDirs.find(d => {
    const nows = new Set(readIn(d, 'camera.jsonl').map(c => c.now));
    return nows.size && spinRows.every(r => nows.has(r.now));
  }) : undefined;
const dir = source || own;
if (source) console.log(`logs part of ${source.slice(root.length)}'s run: replaying that capture`);
// Each blade MakeBlade makes, as the window's draws show it: the type 0x11 Things first drawn
// after the first MakeBlade, by the camera frame of the pass that drew them.
const firstBlade = source ? readIn(own, 'strike.jsonl').find(h => h.hook === 'MakeBlade')?.icount ?? Infinity : Infinity;
const windowDraws = source ? readIn(own, 'draws.jsonl').filter(r => r.hook === 'Sprite_gdc::AddToScene:CopyFrameCall' && r.type === 0x11) : [];
const bladeThings = new Set(windowDraws.filter(r => r.icount > firstBlade).map(r => r.thing));
for (const r of windowDraws) if (r.icount < firstBlade) bladeThings.delete(r.thing);
const bladeDraws = new Map(windowDraws.filter(r => bladeThings.has(r.thing)).map(r => [r.frame, r.pos]));
// spin.jsonl: each home eye's rotation +0x74 after the pass; its first float is the heading.
const spinAfter = new Map(spinRows.map(r => [r.now, [r.p1, r.p2]]));
const maxFrames = Number(args[args.indexOf('--frames') + 1]) || Infinity;
const trace = args.includes('--trace');
const showAi = args.includes('--ai');
const readJsonl = f => (existsSync(dir + f) ? readFileSync(dir + f, 'utf8').trim().split('\n').map(l => JSON.parse(l)) : []);

const run = JSON.parse(readFileSync(dir + 'run.json', 'utf8'));
// The computer players' AI: run.json's aiType (PowerGridGame +0xa60) when the capture records it.
const AI_TYPE = Number(process.env.AI ?? run.aiType ?? 2);
// The screen mode: these captures pick the largest the display offers, which
// Window::CheckScreenMode caps at its width / 160 (6 for 960x720 on a 1024x768 screen).
const SCREEN_MODE = Number(process.env.SCREEN_MODE ?? Math.min(6, Math.max(4, Math.trunc(parseInt(run.machine?.resolution ?? '640') / 160))));
const CODE = BigInt(run.code_base ?? '0x3e2cdc40');
// A level poke writes the level index into the game's +0x15c from GetLastLevel (code+0x48800).
const levelPoke = (run.pokes ?? []).find(p => p.addr === 'r3+0x15c');
const LEVEL = levelPoke ? parseInt(levelPoke.bytes, 16) : 0;
const CHANGE_TIME = Number(CODE + 0x5d7d0n);
// camera-1 logs ChangeTime in camera.jsonl instead of frames.jsonl.
/** @typedef {{ icount?: number, now: number, lastTime: number, draws: number[], cam?: any, dup?: boolean, input?: object, idx?: number, seeds?: number[], bullets?: number[][], sites?: (number | null)[] }} Frame */
/** @type {Frame[]} */
// Without a lastTime region (robot-options-1), lastTime on entry is the previous call's now.
let frames = readJsonl('frames.jsonl').filter(f => f.pc === CHANGE_TIME)
  .map((f, i, all) => ({ icount: f.icount, now: f.now ?? f.r3, draws: [],
    lastTime: f.regions.lastTime ? parseInt(f.regions.lastTime, 16) : (all[i - 1]?.now ?? all[i - 1]?.r3 ?? 0) }));
let cam = readJsonl('camera.jsonl');
// TickCount (a pass's `now`) runs a fixed offset from the capture's tick, which state.jsonl's
// lowmem Ticks gives (91486 in every capture).
const TICK_OFFSETS = new Set(readIn(own, 'state.jsonl').filter(r => r.lowmem?.Ticks).map(r => parseInt(r.lowmem.Ticks, 16) - r.tick));
const TICK_OFFSET = TICK_OFFSETS.size === 1 ? [...TICK_OFFSETS][0] : undefined;
// smarter-enemies-1 logs its passes only in ai.jsonl: ChangeTime with `now`, whose lastTime on
// entry is the previous call's now.
if (!frames.length && !cam.length) {
  const ct = readJsonl('ai.jsonl').filter(h => h.hook === 'ChangeTime');
  frames = ct.map((c, i) => ({ icount: c.icount, now: c.now, lastTime: ct[i - 1]?.now ?? 0, draws: [] }));
}
// clicks.jsonl has one ChangeTime record per camera.jsonl record. Each gives the game's mouse
// (+0x30, v then h), the click flags (+0x0c is a click in the view) with the click point (+0x22,
// relative to the view's corner, VIEW.top and VIEW.left on the screen), the tool and the cursor as the pass began.
// The machine's display, when larger than the mode's (screen-mode6-1's 1024 x 768 stand-in).
const SCREEN = run.machine?.resolution ? run.machine.resolution.split('x').slice(0, 2).map(Number) : undefined;
const VIEW = viewRect(SCREEN_MODE, SCREEN);
const clickLog = readJsonl('clicks.jsonl');
const passes = clickLog.filter(r => r.hook === 'ChangeTime');
// scanner-1 logs its passes only in clicks.jsonl: one ChangeTime record each, as the camera log's.
if (!frames.length && !cam.length && passes.length) {
  cam = passes.map(r => ({ frame: r.frame, tick: r.tick, icount: r.icount, now: r.now, lastTime: parseInt(r.lastTime, 16) }));
}
// Board::PlantPost calls (player, corner), each in the pass whose ChangeTime came last before it.
const plantsIn = passes.map(() => []);
// Only a log with Board::PlantPost hooks says where posts were planted.
const plantsLogged = clickLog.some(h => h.hook === 'Board::PlantPost');
for (const r of clickLog.filter(h => h.hook === 'Board::PlantPost')) {
  let k = -1;
  while (k + 1 < passes.length && passes[k + 1].icount <= r.icount) k++;
  if (k >= 0) plantsIn[k].push(`${r.player}:${r.px},${r.py}`);
}
// Arrow states from CheckArrowKeys, by the pass they were logged in.
const arrowsIn = passes.map(() => new Set());
for (const h of clickLog) {
  if (h.hook !== 'CheckState' || h.lr !== 'code+0x40ad8') continue;
  let k = -1;
  while (k + 1 < passes.length && passes[k + 1].icount <= h.icount) k++;
  if (k >= 0) arrowsIn[k].add(h.r4);
}
// play-1 names its KeyMap log keys-measured.jsonl.
const keyLog = readJsonl('keys.jsonl').length ? readJsonl('keys.jsonl') : readJsonl('keys-measured.jsonl');
// polls.jsonl (play-1, enslaver-1): MPKeyTask's CopyKeys polls and each pass's KeyboardSnapShot.
const pollLog = readJsonl('polls.jsonl');
const copyPolls = pollLog.filter(h => h.hook === 'CopyKeys').map(h => h.icount);
const snapshots = pollLog.filter(h => h.hook === 'KeyboardSnapShot').map(h => h.icount);
const ARROWS = [KEY.LEFT, KEY.RIGHT, KEY.DOWN, KEY.UP];
// Selector drags: each StartDrag to the EndDrag(1) its mouse-up sends, by instruction count.
const drags = [];
for (const h of clickLog) {
  if (h.hook === 'StartDrag') drags.push({ start: h.icount, end: Infinity });
  else if (h.hook === 'EndDrag' && h.r4 === '0x1' && h.lr === 'code+0x2dbf8' && drags.at(-1)?.end === Infinity) drags.at(-1).end = h.icount;
}
const events = existsSync(dir + 'inputs.json') ? JSON.parse(readFileSync(dir + 'inputs.json', 'utf8')).events : [];
const downs = events.filter(e => e.type === 'button' && e.down), doClicks = clickLog.filter(r => r.hook === 'DoClick');
const pt = hex => { const v = parseInt(hex.slice(0, 4), 16) << 16 >> 16, h = parseInt(hex.slice(4), 16) << 16 >> 16; return [h, v]; };
const f32s = hex => [0, 1, 2].map(i => Buffer.from(hex.slice(8 * i, 8 * i + 8), 'hex').readFloatBE(0));
// The button is down between its events. The arrow keys reach Gridz some ticks after inputs.json
// says, so they come from the camera instead: each held arrow moves it 1.2 in that pass.
// Without the click log (camera-1, new-game-1), the mouse rests where inputs.json last moved it
// before the pass's tick, which puts the 3D cursor in the view when that is over the board.
const restingMouse = (/** @type {number} */ tick) => {
  const to = events.filter(e => e.type === 'mouse_to' && e.tick < tick).pop();
  return to ? { mouse: [to.x, to.y] } : {};
};
function inputAt(i) {
  const r = passes[i];
  // Its arrows still come from the polls when they are logged (screen-mode5-1, screen-mode6-1).
  if (!r) {
    const input = restingMouse(cam[i]?.tick ?? 0);
    const keys = cam[i]?.icount !== undefined ? polledKeys(cam[i].icount) : null;
    if (keys?.length) input.keys = keys;
    return input;
  }
  const end = passes[i + 1]?.tick ?? r.tick;
  const input = { mouse: pt(r.gameMouse) };
  // gameClickFlags is +0xc (a click in the view) then +0xd (on the radar); gameLastClick is
  // relative to the view's or the radar port's corner (0x120, 5 in the window).
  if (r.gameClickFlags.startsWith('01')) { const [h, v] = pt(r.gameLastClick); input.click = [h + VIEW.left, v + VIEW.top]; }
  else if (r.gameClickFlags.slice(2, 4) === '01') { const [h, v] = pt(r.gameLastClick); input.click = [h + 0x120 + VIEW.console[0], v + 25 + VIEW.console[1]]; }
  const button = events.filter(e => e.type === 'button' && e.tick < end).pop();
  // StillDown is false while a mouse-up waits in the event queue. Gridz takes each click about 25
  // ticks late (DoClick), so a mouse-up stays queued until the next press is taken, even when
  // that press is already down (selection-1: the Select click's mouse-up at 11482 is still queued
  // in the 11515 pass, whose palette button acts although the drag's press went down at 11503).
  const k = downs.indexOf(button);
  const queuedUp = k > 0 && doClicks.length === downs.length && doClicks[k].icount > (passes[i + 1]?.icount ?? Infinity);
  if (button?.down && !queuedUp) input.down = true;
  // While a selector drag is on, Gridz polls StillDown at the end of each pass and ends the drag
  // with the mouse-up (EndDrag(1) from code+0x2dbf8), which can come passes after the release
  // (hacker-1: released at 12993, inside the slow 12866 pass; EndDrag(1) at 13110). So with the
  // drag hooks logged, the button is down until the pass whose mouse-up ends the drag.
  const nextIcount = passes[i + 1]?.icount ?? Infinity;
  const drag = drags.find(d => d.start < r.icount && d.end >= r.icount);
  if (drag) { if (drag.end < nextIcount) delete input.down; else input.down = true; }
  // With keys.jsonl, the arrows come from the KeyMap itself. MPKeyTask's CopyKeys ORs GetKeys into
  // MyKeyMap every 32 ms, and GetInputs' KeyboardSnapShot copies and clears it once per pass, so a
  // pass sees a key that was down at any moment since the previous pass's snapshot: a release
  // shows one pass late (enslaver-1, ↑ up at 15730 inside the 15720 pass, still held at 15759).
  const polled = polledKeys(r.icount);
  if (polled) {
    if (polled.length) input.keys = polled;
    return input;
  }
  if (keyLog.length) {
    const from = passes[i - 1]?.icount ?? -Infinity, down = new Set();
    const before = keyLog.filter(k => k.icount <= from).pop();
    for (const k of [before, ...keyLog.filter(k => k.icount > from && k.icount <= r.icount)]) {
      if (k) for (const code of ARROWS) if (isDown(k, code)) down.add(code);
    }
    if (down.size) input.keys = ARROWS.filter(code => down.has(code));
    return input;
  }
  const a = cam[i - 1]?.camera?.pos, b = cam[i]?.camera?.pos, keys = [];
  // CheckArrowKeys (code+0x40ad8) logs ↑ as state 0x33b and ↓ as 0x33c late in the pass, from the
  // same keyboard the piece read; the camera can't show them on a pass a radar click moves it.
  const arrows = arrowsIn[i] ?? new Set();
  if (a && b && Math.abs(Math.abs(b[0] - a[0]) - 1.2) < 1e-3) keys.push(b[0] > a[0] ? KEY.RIGHT : KEY.LEFT);
  if (arrows.has('0x33b')) keys.push(KEY.UP);
  else if (arrows.has('0x33c')) keys.push(KEY.DOWN);
  else if (a && b && Math.abs(Math.abs(b[2] - a[2]) - 1.2) < 1e-3) keys.push(b[2] > a[2] ? KEY.DOWN : KEY.UP);
  if (keys.length) input.keys = keys;
  return input;
}
const isDown = (k, code) => (Buffer.from(k.KeyMap, 'hex')[code >> 3] >> (code & 7)) & 1;
// With the polls logged, a pass sees exactly the KeyMaps CopyKeys read between the previous
// pass's snapshot and its own: a key down and up between two polls never shows. Null without them.
function polledKeys(icount) {
  if (!keyLog.length || !snapshots.length) return null;
  const to = snapshots.filter(c => c <= icount).pop() ?? -Infinity, from = snapshots.filter(c => c < to).pop() ?? -Infinity;
  const down = new Set();
  for (const c of copyPolls) {
    if (c <= from || c > to) continue;
    const k = keyLog.filter(k => k.icount <= c).pop();
    if (k) for (const code of ARROWS) if (isDown(k, code)) down.add(code);
  }
  return ARROWS.filter(code => down.has(code));
}
// GetRandomFromSeed calls Random on a bullet's own seed; the hook logs that call too, so the
// Random entry right before each GetRandomFromSeed is not a draw from the global stream.
const hookLog = readJsonl('hooks.jsonl');
const draws = hookLog.filter((h, i) => h.hook === 'Random' && hookLog[i + 1]?.hook !== 'GetRandomFromSeed');
// A draw's call site: Random's return address against the code base, when the hook logs it.
// A draw through GetRandom (Random's caller at code+0x13198) is named by GetRandom's caller,
// entry_caller, where the hook logs it.
const siteOf = d => {
  if (d.entry_lr === undefined) return null;
  const lr = Number(BigInt(d.entry_lr) - CODE);
  if (lr !== 0x13198) return lr;
  return d.entry_caller === undefined ? null : Number(BigInt(d.entry_caller) - CODE);
};
let pre = [];
if (frames.length) {
  // Assign each draw to the last ChangeTime before it, by instruction count.
  let k = -1;
  for (const d of draws) {
    while (k + 1 < frames.length && frames[k + 1].icount <= d.icount) k++;
    (k < 0 ? pre : frames[k].draws).push(d.short);
    if (k >= 0) (frames[k].sites ??= []).push(siteOf(d));
  }
} else if (cam[0]?.icount !== undefined) {
  // camera.jsonl records with instruction counts: assign each draw to the last one before it.
  frames = cam.map((c, i) => ({ icount: c.icount, now: c.now, lastTime: c.lastTime, cam: c, draws: [], input: inputAt(i), idx: i }));
  let k = -1;
  for (const d of draws) {
    while (k + 1 < frames.length && frames[k + 1].icount <= d.icount) k++;
    (k < 0 ? pre : frames[k].draws).push(d.short);
    if (k >= 0) (frames[k].sites ??= []).push(siteOf(d));
  }
} else {
  // camera-1 logs no instruction counts. A hook's `frame` counts every breakpoint hit: one per
  // ChangeTime record, then one per Camera_Thing call (each entry in `woken`).
  frames = cam.map((c, i) => ({ now: c.now, lastTime: c.lastTime, cam: c, draws: [], input: inputAt(i), idx: i }));
  const start = []; let hits = 0;
  for (const c of cam) { start.push(hits); hits += 1 + c.woken.length; }
  let k = -1;
  for (const d of draws) {
    while (k + 1 < cam.length && start[k + 1] <= d.frame) k++;
    (k < 0 || d.frame < 0 ? pre : frames[k].draws).push(d.short);
  }
}
// Passes logged only in frames.jsonl or ai.jsonl (new-game-1, smarter-enemies-1) carry no input:
// the mouse rests where inputs.json left it, by the pass's clock.
if (!cam.length && !passes.length && TICK_OFFSET !== undefined) for (const f of frames) f.input ??= restingMouse(f.now - TICK_OFFSET);
// Each shot draws twice from its bullet's own seed (GetRandomFromSeed, bullet-seeds-1). The second
// draw's seedAfter is the seed the bullet keeps, so after that pass some engine bullet must hold it.
const seedDraws = hookLog.filter(h => h.hook === 'GetRandomFromSeed' && h.regions?.seedAfter);
if (frames[0]?.icount !== undefined) {
  let k = -1;
  for (const [n, d] of seedDraws.entries()) {
    while (k + 1 < frames.length && frames[k + 1].icount <= d.icount) k++;
    if (k >= 0 && n % 2 === 1) (frames[k].seeds ??= []).push(parseInt(d.regions.seedAfter, 16) >>> 0);
  }
}
// bullets.jsonl (bullet-seeds-1): each bullet's position as its controller's Change starts, so
// where the previous pass left it, unless it was fired earlier in this pass.
if (frames[0]?.icount !== undefined) {
  let k = -1;
  for (const b of readJsonl('bullets.jsonl')) {
    while (k + 1 < frames.length && frames[k + 1].icount <= b.icount) k++;
    if (k >= 0) (frames[k].bullets ??= []).push(b.pos);
  }
}
// A breakpoint sometimes reports one ChangeTime call twice: the second record has the same now
// and the same entry lastTime, so ChangeTime had not returned in between. Merge it into the first.
frames = frames.filter((f, i) => {
  const p = frames[i - 1];
  if (i === 0 || f.now !== p.now || f.lastTime !== p.lastTime) return true;
  let j = i - 1; while (frames[j].dup) j--;
  frames[j].draws.push(...f.draws); f.dup = true;
  if (f.sites) (frames[j].sites ??= []).push(...f.sites);
  if (!frames[j].cam?.camera) frames[j].cam = f.cam;
  return false;
});

// Game frames start at the first ChangeTime after the level loads (the clock jumps).
// A custom game's robot options screen also follows a jump; level-start.json names its first pass.
const levelStart = existsSync(dir + 'level-start.json') ? JSON.parse(readFileSync(dir + 'level-start.json', 'utf8')) : null;
// robot-options-1 logs no clicks, so its level 1 can't be replayed; it is hacker-1's level 1,
// whose draws it repeats. Its game starts at the next level, set up as the robot options screen's
// OK left it: the first pass after that level's first MakeRobot, with the bank and the choices.
const optionsLog = readJsonl('options.jsonl');
const shownOptions = optionsLog.find(h => h.hook === 'ShowRobotOptions');
const afterOptions = shownOptions && optionsLog.find(h => h.hook === 'MakeRobot' && h.icount > shownOptions.icount);
const g0 = levelStart ? frames.findIndex(f => f.now === levelStart.now)
  : afterOptions ? frames.findIndex(f => f.icount > afterOptions.icount)
  : frames.findIndex((f, i) => i > 0 && f.now - frames[i - 1].now > 600);
const game = frames.slice(g0);
// Drawing-, menu- and id-only captures log no game passes.
if (!game.length) { console.log('not replayable: the capture logs no game passes'); process.exit(0); }
const before = pre.length + frames.slice(0, g0).reduce((n, f) => n + f.draws.length, 0);
// A later level starts where the clock jumps again: the summary screen's button (state 0x354
// Next Level, 0x355 Try Again) clears the level, and the next one loads before its first pass.
// That setup's draws come after the button's CheckState, so they belong to the new level's first
// pass, where the engine makes them. Its bullet pool is the seed snapshot taken at TestBullets.
const levelStarts = [0];
const seedSnaps = readJsonl('seed-snapshots.jsonl');
for (let i = 1; i < game.length; i++) {
  if (game[i].now - game[i - 1].now <= 600) continue;
  levelStarts.push(i);
  const prev = game[i - 1], f = game[i];
  const button = clickLog.find(r => r.hook === 'CheckState' && (r.r4 === '0x354' || r.r4 === '0x355') &&
    r.icount > (prev.icount ?? 0) && r.icount < (f.icount ?? Infinity));
  if (button) {
    const k = draws.filter(d => d.icount > prev.icount && d.icount < f.icount && d.icount > button.icount).length;
    f.draws.unshift(...prev.draws.splice(prev.draws.length - k, k));
    // So do the new level's home posts.
    if (prev.idx !== undefined) {
      const n = clickLog.filter(r => r.hook === 'Board::PlantPost' && r.icount > button.icount && r.icount < f.icount).length;
      plantsIn[f.idx].unshift(...plantsIn[prev.idx].splice(plantsIn[prev.idx].length - n, n));
    }
  }
  const snap = seedSnaps.find(s => s.label.includes('TestBullets') && s.icount > (prev.icount ?? 0) && s.icount < (f.icount ?? Infinity));
  f.input = { ...f.input, nextLevel: snap ? { bulletSeeds: snap.seeds.map(x => parseInt(x.seed, 16)) } : {} };
}
const levelOf = i => levelStarts.filter(s => s <= i).length - 1;
const per = game.map(f => f.draws);

const levels = parseLevels(readFileSync(root + LEVELS_PATH));
// A Custom Level capture (custom-level-1) starts a custom game: level-start.json gives the
// board, the players, the bank and the robot choices its robot options screen kept, so the
// engine goes from that screen's OK straight to the level.
// +0xa9c holds palette button ids: 0x759 is Builder 1 (type 0x28), in type order.
const typeOfButton = (/** @type {number} */ id) => (id ? id - 0x759 + 0x28 : 0);
const customLog = readJsonl('custom-level.jsonl');
const start = levelStart;
const custom = customLog.some(h => h.hook === 'SetBoardSize' || h.hook === 'AnotherLevel') && start
  ? { custom: { boardSize: start.boardSize_31c, enemies: start.enemyCount_316 - 1 }, tokens: [start.budget_aa8],
      robotChoices: start.robotChoices_a9c.map(c => typeOfButton(parseInt(c, 16))) } : null;
const allPre = [...pre, ...frames.slice(0, g0).flatMap(f => f.draws)];
// The title screen and menus draw once per sound set they load (InitSoundSet's GetRandom(6)),
// which the engine doesn't model: four on the usual path, more after the Options screen. Their
// count is the one after which the engine's level setup reproduces the capture's draws.
const lastOptions = afterOptions && optionsLog.filter(h => h.choicesA9C && h.icount < afterOptions.icount).pop();
// The hooks read +0xa9c on entry, so a last Don't Use still lists its robot; the spent count
// +0xaac doesn't, so drop the choice whose price is the difference (robot-options-1: Builder 2,
// leaving (0, 0x75e, 0x763, 0x765, 0, 0) as the README's live read at OK has it).
const price = id => [0, 5, 10, 20, 40][(id - 0x759) % 5];
const finalChoices = row => {
  const ids = row.choicesA9C.slice(), over = ids.reduce((n, id) => n + (id ? price(id) : 0), 0) - row.aac;
  const k = over > 0 ? ids.findLastIndex(id => id && price(id) === over) : -1;
  if (k >= 0) ids[k] = 0;
  return ids;
};
const nextLevel = lastOptions ? { tokens: [lastOptions.aa8], robotChoices: finalChoices(lastOptions).map(typeOfButton) } : {};
const GAME_LEVEL = afterOptions ? LEVEL + 1 : LEVEL;
// The object id counter at the first level's setup: the first object an id log shows, which is
// made as setup starts (play-1 and hacker-1 start at 364, not 363).
// A log from launch (object-ids.jsonl) has the front end's objects first, so take the record's.
const idLog = ['setup-object-ids.jsonl', 'play-object-ids.jsonl', 'object-ids.jsonl'].map(readJsonl).find(l => l.length) ?? [];
// Hacker Blips was ticked on the setup screen when the capture logs a blip being made.
const BLIPS = readJsonl('blips.jsonl').some(r => r.hook === 'PowerGridGame::MakeHackerBlip');
const ctors = idLog.filter(r => r.hook === 'GDCObjectCtor');
const FIRST_ID = afterOptions ? undefined : (ctors.find(r => /SavedGameFile/.test(r.caller)) ?? ctors[0])?.id;
// The game as the capture set it up; --save-replay writes it into the replay's header.
const SETUP = { level: GAME_LEVEL, aiType: AI_TYPE, sound: true, screenMode: SCREEN_MODE, screen: SCREEN, firstObjectId: FIRST_ID, blips: BLIPS,
  lastTime: game[0].lastTime, ...(custom ? { custom: custom.custom, tokens: custom.tokens, customChoices: custom.robotChoices } : {}), ...nextLevel };
function setUp(menuDraws) {
  const rng = new Rng(1);
  for (let i = 0; i < menuDraws; i++) rng.random('menus');
  rng.trace = [];
  const g = newCaptureGame(levels, SETUP, rng);
  const ok = rng.trace.every((t, i) => t[3] === allPre[menuDraws + i]) && before === menuDraws + rng.trace.length;
  return { rng, g, ok };
}
let SETUP_BEFORE = 4, made = setUp(4);
for (let k = before; k >= 0 && !made.ok; k--) { const m = setUp(k); if (m.ok) { SETUP_BEFORE = k; made = m; } }
const { rng, g } = made;
const setup = rng.trace.length;
// Where each engine bullet is as its controller's Change starts, for bullets.jsonl.
let bulletStarts = [];
const bulletController = Object.getPrototypeOf(g.bullets[0]?.controller ?? {});
if (bulletController.change) {
  const change = bulletController.change;
  bulletController.change = function (t, gg) { bulletStarts.push([...t.pos]); return change.call(this, t, gg); };
}

console.log(`capture: ${frames.length} ChangeTime calls, game from #${g0} (now ${game[0].now}, lastTime ${game[0].lastTime}),`,
  `${before} draws before it; engine setup made ${SETUP_BEFORE + setup}`);
// Level setup must reproduce the capture's draws in order.
const setupRaw = rng.trace.map(t => t[3]);
const setupOk = setupRaw.every((v, i) => v === allPre[SETUP_BEFORE + i]);
console.log(`setup draws ${setupOk ? 'match' : 'differ'}:`, rng.trace.map(t => `${t[0]}(${t[1]})=${t[2]}`).join(', '));
if (!setupOk) process.exitCode = 1;
if (before !== SETUP_BEFORE + setup) {
  console.log(`the capture makes ${before} draws before the first game frame, the engine ${SETUP_BEFORE + setup}`);
  process.exitCode = 1;
}

let firstBad = null, firstPos = null, firstState = null;
// robots-state.jsonl: every robot's type, owner and float32 position, read at entry to each
// ChangeTime, so after the pass before it. Robots are matched as a multiset, without addresses.
// It is checked only when it covers every robot robots.jsonl made: enslaver-2's covers only the
// ones its regions read.
const stateRows = readJsonl('robots-state.jsonl'), stateThings = new Set(stateRows.flatMap(r => r.robots.map(t => t.thing)));
const madeRobotsAll = readJsonl('robots.jsonl');
const madeRobots = madeRobotsAll.filter(r => r.thing);
const robotStates = new Map(madeRobots.length && madeRobots.every(r => stateThings.has(r.thing)) ? stateRows.map(r => [r.now, r.robots]) : []);
const robotKey = (type, owner, pos) => `${type}/${owner}/${pos.join(',')}`;
// The 3D cursor and the Thing made with it (TestCursor3dSprite) are ground-level Things too:
// drop each woken entry that sits where the cursor ended that pass (camera.jsonl rounds to 4 places).
for (const f of game) {
  const r = passes[f.idx + 1];
  if (!r || !f.cam?.woken) continue;
  const c = f32s(r.cursorPos);
  f.cam.woken = f.cam.woken.filter(w => [1, 2, 3].some(j => Math.abs(w[j] - c[j - 1]) > 1e-3));
}
// Ground-level Things (y = 0) that move: those present on the first game frame are computer
// player pieces, and those that appear later are robots. Sensors and shadows sit higher up.
// Each level is a new world, so a Thing is first seen per level.
const firstSeen = new Map(), moving = new Set(), pieces = new Set();
game.forEach((f, i) => { for (const [ptr, x, y, z] of f.cam?.woken ?? []) {
  if (y !== 0) continue;
  const key = `${levelOf(i)}:${ptr}`, p = firstSeen.get(key);
  if (!p) firstSeen.set(key, [x, z, i]); else if (p[0] !== x || p[1] !== z) (levelStarts.includes(p[2]) ? pieces : moving).add(ptr);
} });
// A robot made near the end of the capture may never move in it (level21-1's last robot, 758).
// So a ground Thing that first shows up after its level starts, off the tile centres (tokens) and
// post corners, is a robot too. A level's last pass is left out: the end of a level brings up
// still Things of its own (bullet-seeds-1 967, play-1 338).
for (const [key, [x, z, i]] of firstSeen) {
  if (levelStarts.includes(i) || i === game.length - 1 || levelStarts.includes(i + 1) || ((x - 3) % 6 === 0 && (z - 3) % 6 === 0) || (x % 6 === 0 && z % 6 === 0)) continue;
  const ptr = key.slice(key.indexOf(':') + 1);
  if (!pieces.has(ptr)) moving.add(ptr);
}
// Tokens: Things the camera wakes that never move, on the ground at a tile centre, other than the
// home robots. Only captures with camera.jsonl list them.
if (cam.length) {
  const key = (x, z) => `${x},${z}`;
  const homes = new Set([...g.world.each()].filter(t => t.type === 0x37).map(t => key(t.pos[0], t.pos[2])));
  const theirTokens = [...new Set([...firstSeen].filter(([k, [x, z]]) => k.startsWith('0:') && !moving.has(k.slice(2)) && !pieces.has(k.slice(2)) &&
    (x - 3) % 6 === 0 && (z - 3) % 6 === 0 && !homes.has(key(x, z))).map(([, [x, z]]) => key(x, z)))].sort();
  // The camera logs only the Things inside its box (camera + (0, 0, -50), +-100), so on a big
  // board compare only the engine's tokens inside some level-0 pass's box (the camera can move,
  // as enslaver-1's radar click moves it).
  const boxes = [...new Set(game.filter((f, i) => levelOf(i) === 0 && f.cam?.camera).map(f => f.cam.camera.pos.join()))].map(c => c.split(',').map(Number));
  const seen = p => boxes.some(c => Math.abs(p[0] - c[0]) <= 100 && Math.abs(p[2] - (c[2] - 50)) <= 100);
  const ourTokens = [...g.world.each()].filter(t => t.token && seen(t.pos)).map(t => key(t.pos[0], t.pos[2])).sort();
  const same = theirTokens.join(' ') === ourTokens.join(' ');
  console.log(`tokens ${same ? 'match' : 'differ'}: capture ${theirTokens.join(' ')}; engine ${ourTokens.join(' ')}`);
  if (!same) process.exitCode = 1;
}

// The capture's pokes (capture-game.js says what each does), as game passes: CheckGuages runs once
// in each ChangeTime pass from launch, so its nth call is in pass n - 1 (selection-1 and -2: 700,
// tick 10795), and DoClick counts from launch, menu clicks included, so the thaw comes from
// clicks.jsonl.
const energyPoke = (run.pokes ?? []).find(p => p.pc === Number(CODE + 0x613c0n) && p.addr === 'r4+0x14e');
const typePokes = (run.pokes ?? []).filter(p => p.pc === Number(CODE + 0x32e20n) && p.addr === 'r4');
const gaugePoke = (run.pokes ?? []).find(p => p.pc === Number(CODE + 0x3b2c0n) && p.addr === 'r3+0x30a' && p.deref?.join() === '0x14,0x0,0x14e');
const STEP = '0x' + (CODE + 0x65230n).toString(16);
const freeze = (run.pokes ?? []).find(p => p.addr === STEP && p.bytes === '4e800020' && p.pc === Number(CODE + 0x32e20n));
const thaw = (run.pokes ?? []).find(p => p.addr === STEP && p.bytes !== '4e800020' && p.pc === Number(CODE + 0x29c30n));
const at = (/** @type {bigint} */ off) => (run.pokes ?? []).filter(p => p.pc === Number(CODE + off));
const int = p => parseInt(p.bytes, 16) | 0;
const fieldPokes = at(0x29c30n).filter(p => ['0x184', '0x186'].includes(p.deref?.join()));
const reg = (ps, r) => ps.find(p => p.addr === r);
const textPokes = [0x41088n, 0x77e80n, 0x77e98n, 0x3f5e8n, 0x3f610n, 0x3f6d4n, 0x3f78cn].flatMap(at);
const byHit = ps => Object.fromEntries(ps.map(p => [p.hit, int(p)]));
const pairHits = [...new Set(at(0x77e98n).map(p => p.hit))];
const summary = {
  ...(at(0x3f5e8n).length ? { split: true } : {}),
  ...(reg(at(0x3f610n), 'r5') ? { collected: int(reg(at(0x3f610n), 'r5')) } : {}),
  ...(reg(at(0x3f610n), 'r6') ? { left: int(reg(at(0x3f610n), 'r6')) } : {}),
  ...(at(0x3f6d4n).length ? { total: int(at(0x3f6d4n)[0]) } : {}),
  ...(at(0x3f78cn).length ? { percent: int(at(0x3f78cn)[0]) } : {}),
};
const POKES = {
  ...(fieldPokes.length ? { tokenFields: fieldPokes.map(p => [game.findIndex(f => doClicks[p.hit - 1]?.icount < f.icount), p.deref[0] === '0x184' ? 'tokens' : 'tokensCaptured', int(p)]) } : {}),
  ...(textPokes.length ? { texts: { level: byHit(at(0x41088n)), count: byHit(at(0x77e80n)),
    pair: Object.fromEntries(pairHits.map(n => { const ps = at(0x77e98n).filter(p => p.hit === n); return [n, [int(reg(ps, 'r5')), int(reg(ps, 'r6'))]]; })), summary } } : {}),
  ...(energyPoke ? { p2Energy: parseInt(energyPoke.bytes, 16) } : {}),
  ...(typePokes.length ? { robotTypes: Object.fromEntries(typePokes.map(p => [p.hit, parseInt(p.bytes, 16)])) } : {}),
  ...(gaugePoke ? { gaugeEnergy: [gaugePoke.hit - 1 - g0, parseInt(gaugePoke.bytes, 16)] } : {}),
  ...(freeze ? { freeze: [freeze.hit, thaw ? game.findIndex(f => doClicks[thaw.hit - 1]?.icount < f.icount) : -1] } : {}),
};
const beforePass = applyCapturePokes(g, POKES);
// robots.jsonl: every MakeRobot, as (pass, type, player) in order; the same in every capture's
// format (type and player, or entry_r4 and entry_r5).
const theirMade = madeRobotsAll.map(r => {
  const type = Number(r.type ?? r.entry_r4), player = Number(r.player ?? r.entry_r5);
  return `${game.findLastIndex(f => f.icount !== undefined && f.icount <= r.icount)}:${type.toString(16)}/${player}`;
});
// draw-sites.json: each engine draw label's call sites in the original, as code offsets of
// Random's return address. --learn-sites adds the sites of draws whose values match.
const SITES_PATH = new URL('draw-sites.json', import.meta.url);
const SITES = existsSync(SITES_PATH) ? JSON.parse(readFileSync(SITES_PATH, 'utf8')) : {};
const learnSites = args.includes('--learn-sites');
let firstSite = null;
// Capture pieces paired with engine robots without a position (address -> engine name).
const pairOf = new Map();
let firstCursor = null, firstBullet = null, firstSeed = null, firstSpin = null, firstBlade_ = null, firstCam = null, firstUi = null, firstPlant = null, firstSel = null;
// The selection (selection-2's and selection-3's logs): selector.jsonl's UIPGSelector records carry
// the cursor's list of selected pieces (+0xf8: count and addresses, duplicates kept). The first
// StartDrag or HandleDragRect of a pass runs before anything selects in it, so it shows the list
// the pass before left. selection.jsonl's PieceSprite::AddToScene gives each drawn piece's select
// flag (bit 0x100 of the logged short) at the pass's draw, before its click handling. A capture address is
// tied to an engine robot by position, through camera.jsonl's woken Things.
const selectorLog = readJsonl('selector.jsonl'), selectionLog = readJsonl('selection.jsonl');
const listAt = new Map(); // now of the pass before -> [addresses]
{
  let now = null, prev = null, seenThis = false;
  for (const r of selectorLog) {
    if (r.hook === 'ChangeTime') { prev = now; now = r.now; seenThis = false; continue; }
    if (seenThis || r.at === 'return' || !r.collData || prev === null) continue;
    if (r.hook !== 'UIPGSelector::StartDrag' && r.hook !== 'UIPGSelector::HandleDragRect') continue;
    seenThis = true;
    listAt.set(prev, Array.from({ length: r.selectedCount }, (_, k) => '0x' + r.collData.slice(8 * k, 8 * k + 8).replace(/^0+/, '')));
  }
}
const flagsAt = new Map(); // now -> Map(address -> selected)
{
  let now = null;
  for (const r of selectionLog) {
    if (r.hook === 'ChangeTime') { now = r.now; continue; }
    if (r.hook !== 'PieceSprite::AddToScene' || now === null) continue;
    if (!flagsAt.has(now)) flagsAt.set(now, new Map());
    flagsAt.get(now).set(r.thing, (r.selFlag & 0x100) !== 0);
  }
}
const pieceAddrs = new Set([...[...listAt.values()].flat(), ...[...flagsAt.values()].flatMap(m => [...m.keys()])]);
const addrOf = new Map(); // engine robot -> capture address
const ourPlants = [];
// Every level builds a new Board, so watch the class.
const BoardProto = Object.getPrototypeOf(g.board), boardPlant = BoardProto.plantPost;
BoardProto.plantPost = function (px, py, p, kind) { ourPlants.push(`${p}:${px},${py}`); return boardPlant.call(this, px, py, p, kind); };
// An allocation log (allocs-*.jsonl: operator new and delete) checks the heap model: each
// PieceSprite the original makes (new 334 from code+0x89198) is labelled with the earlier piece in
// the log whose freed block (delete from code+0x89134) it reuses, or -1, and the engine's pieces
// in the same passes must carry the same labels.
const allocFile = (await import('node:fs')).readdirSync(dir).find(n => /^allocs.*\.jsonl$/.test(n));
const pieceLabels = rows => { // rows: [frame, 'alloc' | 'free', addr] for pieces only
  const last = new Map(), freed = new Set(), out = new Map();
  let k = 0;
  for (const [frame, op, addr] of rows) {
    if (op === 'free') { if (last.has(addr)) freed.add(last.get(addr)); continue; }
    const j = last.has(addr) && freed.has(last.get(addr)) ? last.get(addr) : -1;
    if (!out.has(frame)) out.set(frame, []);
    out.get(frame).push(j);
    last.set(addr, k++);
  }
  return out;
};
const allocRows = allocFile ? readJsonl(allocFile) : [];
// The check stops before the first allocation the engine doesn't model: a direct malloc (one not
// from operator new at code+0x9c380) or a NewPtr chunk, other than the camera's view list growing
// (OrderedCollection::Expand: its two arrays, from code+0x4687c and code+0x45ca4, the NewPtr
// they need, and the old arrays' frees from code+0x46a40 and code+0x45ff0).
const EXPAND = new Set(['code+0x4687c', 'code+0x45ca4', 'code+0x46a40', 'code+0x45ff0']);
const expandChunk = new Set(allocRows.filter((r, k) => r.hook === 'NewPtr' && EXPAND.has(allocRows[k - 1]?.lr)));
const unmodelled = allocRows.find(r => (r.hook === 'malloc' && r.lr !== 'code+0x9c380' && !EXPAND.has(r.lr)) || (r.hook === 'NewPtr' && !expandChunk.has(r)));
// It happens while the scene is built, after that pass's collisions, so that pass still counts.
const heapFrom = allocRows[0]?.frame ?? Infinity, heapTo = unmodelled ? unmodelled.frame : allocRows.at(-1)?.frame ?? -Infinity;
const theirHeap = [];
for (const r of allocRows) {
  if (r === unmodelled) break;
  if (r.hook === 'new' && r.size === 334 && r.lr === 'code+0x89198') theirHeap.push([r.frame, 'alloc', r.result]);
  if (r.hook === 'delete' && r.lr === 'code+0x89134') theirHeap.push([r.frame, 'free', r.addr]);
}
const ourHeap = [];
// The object id counter (play-object-ids.jsonl): each pass's ChangeTime logs it as the pass's
// clock is read, which the engine's counter before the same pass must equal. A level's first
// ChangeTime runs while its setup is still making objects, so that pass is not checked.
const idsAt = new Map();
for (const r of [...readJsonl('play-object-ids.jsonl'), ...readJsonl('object-ids.jsonl')]) if (r.hook === 'ChangeTime' && !idsAt.has(r.now)) idsAt.set(r.now, r.counter);
let firstIds = null;
for (let i = 0; i < game.length && i < maxFrames; i++) {
  const f = game[i];
  g.heap.log = [];
  rng.trace = [];
  ourPlants.length = 0;
  wokenRobots = [];
  // The select flags as the pass's draw saw them: AddToScene logs them there.
  const drawnSel = new Map();
  bulletStarts = [];
  passNow = i;
  let blades = [];
  beforePass(i);
  if (i > 0 && !levelStarts.includes(i) && idsAt.has(f.now) && firstIds === null && idsAt.get(f.now) !== g.world.nextId) {
    firstIds = i;
    console.log(`object ids differ before frame ${i}: capture counter ${idsAt.get(f.now)}, engine ${g.world.nextId}`);
  }
  g.step({ now: f.now, ...f.input }, gg => {
    for (const t of gg.world.each()) drawnSel.set(t, !!t.selected);
    blades = [...gg.world.each()].filter(t => t.controller?.constructor.name === 'BladeController').map(t => [...t.pos]);
  });
  if (f.bullets && firstBullet === null) {
    const near = (p, q) => p.every((v, j) => Math.abs(v - q[j]) < 2e-4);
    const lost = f.bullets.filter(p => !bulletStarts.some(q => near(p, q)));
    if (lost.length) { firstBullet = i; console.log(`bullets differ in frame ${i}: the capture updates one at ${JSON.stringify(lost[0])}; engine ${JSON.stringify(bulletStarts)}`); }
  }
  if (f.seeds && firstSeed === null) {
    const ours = new Set([...g.bullets, ...g.world.each()].filter(t => t.controller?.scatter).map(t => t.controller.scatter.seed >>> 0));
    const missing = f.seeds.filter(x => !ours.has(x));
    if (missing.length) { firstSeed = i; console.log(`bullet seeds differ after frame ${i}: no engine bullet holds ${missing.map(x => x.toString(16)).join(', ')}`); }
  }
  const spinWant = spinAfter.get(f.now);
  if (spinWant && firstSpin === null) {
    const eyes = [1, 2].map(n => [...g.world.each()].find(t => t.homeEyes && t.owner === n));
    const bad = spinWant.findIndex((p, n) => p.rotAfter && (!p.ran || !eyes[n] || Math.abs(p.rotAfter[0] - eyes[n].rot[1]) > 1e-4));
    if (bad >= 0) {
      firstSpin = i;
      console.log(`player ${bad + 1}'s eyes differ after frame ${i}: capture heading ${spinWant[bad].rotAfter[0]}, engine ${eyes[bad]?.rot[1]}`);
    }
  }
  const bladeWant = f.cam && bladeDraws.get(f.cam.frame);
  if (bladeWant && firstBlade_ === null && !blades.some(p => p.every((v, j) => Math.abs(v - bladeWant[j]) < 1e-4))) {
    firstBlade_ = i;
    console.log(`blade differs at frame ${i}: capture draws one at ${JSON.stringify(bladeWant)}, engine has ${JSON.stringify(blades)}`);
  }
  // The log files a pass's allocations under the camera frame of the ChangeTime that follows it.
  const camFrame = f.cam ? f.cam.frame + 1 : undefined;
  if (camFrame >= heapFrom && camFrame <= heapTo) for (const [kind, op, addr] of g.heap.log) if (kind === 'piece') ourHeap.push([camFrame, op, addr]);
  const want = robotStates.get(game[i + 1]?.now);
  if (want && firstState === null) {
    const theirs = want.map(r => robotKey(r.type, r.owner, r.pos.map(c => c.value))).sort();
    const ours = [...g.world.each()].filter(t => isRobot(t.type) && t.alive).map(t => robotKey(t.type, t.owner, [...t.pos])).sort();
    if (theirs.join(' ') !== ours.join(' ')) {
      firstState = i;
      console.log(`robot states differ after frame ${i}: capture ${theirs.filter(k => !ours.includes(k)).join(' ')}; engine ${ours.filter(k => !theirs.includes(k)).join(' ')}`);
    }
  }
  const mine = rng.trace.map(t => t[2]);
  const raw = rng.trace.map(t => t[3]);
  const theirs = per[i];
  const same = raw.length === theirs.length && raw.every((v, j) => v === theirs[j]);
  // Each draw must come from a call site its label is known to use (draw-sites.json): equal values
  // from another caller mean the engine's state drifted (hacker-blips-1: two robots updating in
  // swapped slot order draw the same numbers from each other's sites).
  if (same && f.sites?.length === raw.length && firstSite === null) {
    for (const [j, site] of f.sites.entries()) {
      const label = rng.trace[j][0], known = SITES[label];
      if (learnSites && site !== null && !known?.includes(site)) (SITES[label] ??= []).push(site);
      // A label no matching capture has drawn yet is not checked.
      if (learnSites || site === null || !known || known.includes(site)) continue;
      firstSite = i;
      console.log(`draw ${j} of frame ${i} ("${label}") comes from code+${site.toString(16)} in the capture; the label's known call sites are ${known.map(k => 'code+' + k.toString(16)).join(', ') || 'none'}`);
      break;
    }
  }
  if (trace || (!same && firstBad === null)) {
    console.log(`frame ${i} now ${f.now} dt ${g.dt}: capture ${theirs.length} draws, engine ${raw.length}`,
      rng.trace.map(t => `${t[0]}(${t[1]})=${t[2]}`).join(', '));
    if (!same) console.log(`  raw: capture ${theirs.join(' ')}\n       engine  ${raw.join(' ')}`);
  }
  if (!same && firstBad === null) {
    firstBad = i;
    if (firstPos !== null && !trace) break;
    console.log('robots:', [...g.world.each()].filter(t => isRobot(t.type)).map(r =>
      `${r.type.toString(16)}/${r.owner} (${r.pos.map(v => v.toFixed(2)).join(',')}) stbl ${r.controller.stbl}`).join('; '));
    if (!trace && !f.cam) break;
  }
  if (showAi) {
    const c = g.players[1].controller;
    console.log(`  ai: timer ${c.moveTimer}/${c.moveTime} stbl ${c.stbl} need ${[...c.need]} rect ${c.haveRect} cur ${c.cur} dir ${c.rectWalkDir} e ${g.players[1].energy} wait ${c.waitEnergyTimer}`);
  }
  if (f.cam?.camera && firstCam === null && f.cam.camera.pos.some((v, j) => Math.abs(v - g.camera.pos[j]) > 1e-4)) {
    firstCam = i;
    console.log(`camera differs at frame ${i}: capture ${JSON.stringify(f.cam.camera.pos)}, engine ${JSON.stringify(g.camera.pos)}`);
  }
  // The run can stop while the camera is still logging its last pass (level18-1 ends with 62 of
  // ~150 Things), so the final record's positions are not checked when it lists fewer Things
  // than the record before it.
  const cutShort = f.idx === cam.length - 1 && f.cam?.woken && f.cam.woken.length < (cam[f.idx - 1]?.woken?.length ?? 0);
  if (f.cam?.camera && !cutShort) {
    // Robots in the capture are the woken Things that move during the game. Pair each with the
    // nearest engine robot (home robots stand still and are left out on both sides).
    // The original reuses a deleted Thing's memory, so an address that moves later can be a post
    // now: drop entries on a post corner (multiples of 6, or Board::PlantPost's 0.01 nudge at 0, 0).
    // Only ground Things count: a striker's blade (MakeBlade, 0.5 up) can take a dead robot's memory.
    const onCorner = w => (w[1] % 6 === 0 && w[3] % 6 === 0) || (w[1] === 0.01 && w[3] === 0.01);
    const theirs = [...new Map(f.cam.woken.filter(w => w[2] === 0 && moving.has(w[0]) && !onCorner(w)).map(w => [w[0], [w[1], w[3]]])).values()];
    // A robot the player bought this pass is made after the camera wakes Things, so the capture
    // lists it from the next pass.
    const bought = new Set(g.events.filter(e => e.type === 'built' && e.frame === g.frame).map(e => e.id));
    // The camera wakes a Thing whose box overlaps its own: camera + (0, 0, -50), +-100 in x and z.
    const cp = f.cam.camera.pos, lo = [cp[0] - 100, cp[2] - 150], hi = [cp[0] + 100, cp[2] + 50];
    const inBox = t => t.min[0] <= hi[0] && lo[0] <= t.max[0] && t.min[2] <= hi[1] && lo[1] <= t.max[2];
    const ours = [...new Map(wokenRobots.filter(w => w.frame === g.frame && !bought.has(w.id)).map(w => [w.id, w.pos])).values()];
    // The selection rectangle's segments, and its sensor while shown (type 0x19), are ground Things
    // the camera wakes (this pass, per the hook above). One may never move (segment 0 stays on the drag's start), so the capture's
    // movers cannot tell them apart: each must sit on a logged ground Thing, which then leaves the
    // robot comparison. Like the capture side, skip any at the origin or on the cursor.
    const cur = passes[f.idx + 1] && f32s(passes[f.idx + 1].cursorPos);
    const rect = [...g.world.each()].filter(t => t.rectPart && t.seenFrame === g.frame && (t.pos[0] !== 0 || t.pos[2] !== 0) &&
      !(cur && [0, 1, 2].every(j => Math.abs(t.pos[j] - cur[j]) <= 1e-3))).map(t => [t.pos[0], t.pos[2]]);
    const onRect = ([x, z]) => rect.some(([a, c]) => Math.abs(a - x) < 2e-4 && Math.abs(c - z) < 2e-4);
    // Hacker5 and the Enslaver bring ground-level parts the engine does not model as Things yet
    // (Hacker5's second part, the whip), so with them around each engine robot only has to sit on
    // a ground Thing the capture logs.
    const loose = [...g.world.each()].some(t => t.type === 0x31 || t.type === 0x36);
    const near = (list, mine) => {
      if (loose) return Math.max(0, ...mine.map(([a, c]) => Math.min(Infinity, ...theirGround.map(([x, z]) => Math.hypot(a - x, c - z)))));
      let e = list.length === mine.length ? 0 : Infinity;
      for (const [x, z] of list) e = Math.max(e, Math.min(Infinity, ...mine.map(([a, c]) => Math.hypot(a - x, c - z))));
      return e;
    };
    const theirGround = f.cam.woken.filter(w => w[2] === 0).map(w => [w[1], w[3]]);
    // Without a click log, the 3D cursor is checked through the camera too: when the camera wakes
    // it, the capture must wake a Thing where it is (screen-mode5-1's parked mouse puts it on the
    // ground, below mode 4's view).
    const cursor = g.cursor;
    if (!passes.length && firstCursor === null && cursor.seenFrame === g.frame &&
      !f.cam.woken.some(w => [0, 1, 2].every(j => Math.abs(w[j + 1] - cursor.pos[j]) < 1e-3))) {
      firstCursor = i;
      console.log(`the 3D cursor differs at frame ${i}: the capture wakes nothing at ${JSON.stringify(cursor.pos)}`);
    }
    // A piece and its sensor share a position, so compare unique positions, and check only that
    // each engine AI piece sits where some capture piece does (the capture has extra movers).
    const uniq = l => [...new Map(l.map(p => [p.join(','), p])).values()];
    // Each engine AI piece in the camera's box must sit on some ground Thing the capture logs.
    const theirPieces = uniq(f.cam.woken.filter(w => w[2] === 0).map(w => [w[1], w[3]]));
    const ourPieces = g.players.slice(1).filter(p => inBox(p)).map(p => [p.pos[0], p.pos[2]]);
    const pieceErr = Math.max(0, ...ourPieces.map(([a, c]) => Math.min(Infinity, ...theirPieces.map(([x, z]) => Math.hypot(a - x, c - z)))));
    // The camera wakes a Thing whose box overlaps its own, so an AI piece just outside the box
    // shows up through its sensor and, moving, looks like a robot: drop what sits on an engine piece.
    const onPiece = ([x, z]) => g.players.slice(1).some(p => Math.abs(p.pos[0] - x) < 1e-3 && Math.abs(p.pos[2] - z) < 1e-3);
    const rectErr = Math.max(0, ...rect.map(([a, c]) => Math.min(Infinity, ...theirGround.map(([x, z]) => Math.hypot(a - x, c - z)))));
    const err = Math.max(near(uniq(theirs).filter(q => !onPiece(q) && !onRect(q)), ours), theirPieces.length ? pieceErr : 0, rectErr);
    if (trace) console.log(`  positions: capture ${JSON.stringify(theirs)} ${JSON.stringify(theirPieces)} engine ${JSON.stringify(ours.map(p => p.map(v => +v.toFixed(4))))} ${JSON.stringify(ourPieces)}${rect.length ? ` rect ${JSON.stringify(rect.map(p => p.map(v => +v.toFixed(4))))}` : ""}`);
    if (err > 0.01 && firstPos === null) {
      firstPos = i;
      console.log(`positions differ at frame ${i} by ${err.toFixed(4)}: capture robots ${JSON.stringify(theirs)} pieces ${JSON.stringify(theirPieces)}; engine robots ${JSON.stringify(ours)} pieces ${JSON.stringify(ourPieces)}`);
    }
  }
  if (passes.length && plantsLogged && firstPlant === null && ourPlants.join(' ') !== plantsIn[f.idx].join(' ')) {
    firstPlant = i;
    console.log(`posts planted differ at frame ${i}: capture ${plantsIn[f.idx].join(' ') || 'none'}, engine ${ourPlants.join(' ') || 'none'}`);
  }
  // The next pass's record shows the tool and the cursor this pass left.
  // Before a level change it shows the new level's start instead, which the engine checks after
  // the change.
  const next = passes.length && game[i + 1] && !levelStarts.includes(i + 1) ? passes[game[i + 1].idx] : null;
  if (next && firstUi === null) {
    const cur = f32s(next.cursorPos), tool = parseInt(next.gameTool, 16);
    if (tool !== g.tool || cur.some((v, j) => v !== g.cursor.pos[j])) {
      firstUi = i;
      console.log(`tool or cursor differs at frame ${i}: capture tool ${tool.toString(16)} cursor ${JSON.stringify(cur)}, engine tool ${g.tool.toString(16)} cursor ${JSON.stringify(g.cursor.pos)}`);
    }
  }
  if (pieceAddrs.size) {
    if (f.cam?.woken) for (const r of g.world.each()) {
      if (!isRobot(r.type) || addrOf.has(r)) continue;
      const w = f.cam.woken.find(w => pieceAddrs.has(w[0]) && Math.abs(w[1] - r.pos[0]) < 1e-3 && Math.abs(w[3] - r.pos[2]) < 1e-3 && w[2] === r.pos[1]);
      if (w && ![...addrOf.values()].includes(w[0])) addrOf.set(r, w[0]);
    }
    const name = t => addrOf.get(t) ?? `engine#${t.id}`;
    const want = listAt.get(f.now), ours = g.cursor.controller.selected.map(name);
    // A piece the camera never logs (selection-2's builder frozen on the home tile) has no position
    // to tie it to an engine robot, so it may pair with one unplaced engine robot, for good.
    const placed = new Set(addrOf.values());
    const sameList = l => l.length === ours.length && l.every((a, k) => {
      const n = ours[k];
      if (a === n) return true;
      if (!n.startsWith('engine#') || placed.has(a)) return false;
      if (!pairOf.has(a)) { if ([...pairOf.values()].includes(n)) return false; pairOf.set(a, n); }
      return pairOf.get(a) === n;
    });
    if (want && firstSel === null && !sameList(want)) {
      firstSel = i; console.log(`selection list differs after frame ${i}: capture [${want}], engine [${ours}]`);
    }
    const flags = flagsAt.get(f.now);
    if (flags && firstSel === null) for (const [t, a] of addrOf) {
      if (flags.has(a) && flags.get(a) !== drawnSel.get(t)) { firstSel = i; console.log(`select flag of ${a} differs at frame ${i}: capture ${flags.get(a)}, engine ${drawnSel.get(t)}`); break; }
    }
  }
  void mine;
}
if (pieceAddrs.size) console.log(firstSel === null ? `selection matches (${listAt.size} lists, ${[...flagsAt.values()].reduce((n, m) => n + m.size, 0)} flags; robots ${[...addrOf.values()].join(' ')})` : `selection first differs at game frame ${firstSel}`);
if (robotStates.size) console.log(firstState === null ? `robot states match (${robotStates.size} passes)` : `robot states first differ after game frame ${firstState}`);
if (cam.length) console.log(firstPos === null ? 'robot positions match' : `robot positions first differ at game frame ${firstPos}`);
if (cam.length) console.log(firstCam === null ? 'camera positions match' : `camera positions first differ at game frame ${firstCam}`);
if (passes.length) console.log(firstUi === null ? 'tool and cursor match' : `tool or cursor first differs at game frame ${firstUi}`);
if (idsAt.size) console.log(firstIds === null ? 'object ids match' : `object ids first differ before game frame ${firstIds}`);
if (passes.length && plantsLogged) console.log(firstPlant === null ? 'planted posts match' : `planted posts first differ at game frame ${firstPlant}`);
let firstHeap = null;
if (allocFile) {
  const theirs = pieceLabels(theirHeap), ours = pieceLabels(ourHeap);
  for (const fr of [...new Set([...theirs.keys(), ...ours.keys()])].sort((a, b) => a - b)) {
    const a = JSON.stringify(theirs.get(fr) ?? []), b = JSON.stringify(ours.get(fr) ?? []);
    if (a !== b) { firstHeap = fr; console.log(`piece memory reuse differs at camera frame ${fr}: capture ${a}, engine ${b}`); break; }
  }
  console.log(firstHeap === null ? `piece memory reuse matches ${allocFile} through camera frame ${heapTo} (${theirHeap.filter(r => r[1] === 'alloc').length} pieces, ${theirHeap.filter(r => r[1] === 'free').length} frees)` : `piece memory reuse first differs at camera frame ${firstHeap}`);
}
if (bladeDraws.size) console.log(firstBlade_ === null ? `the window's ${bladeDraws.size} blade draws match` : `blades first differ at game frame ${firstBlade_}`);
if (spinAfter.size) console.log(firstSpin === null ? `the eyes' headings match after all ${spinAfter.size} passes` : `the eyes first differ at game frame ${firstSpin}`);
if (seedDraws.length) console.log(firstSeed === null ? `all ${seedDraws.length / 2} shots leave their bullets' seeds as the capture's` : `bullet seeds first differ at game frame ${firstSeed}`);
let firstMade = null;
if (theirMade.length) {
  const upTo = Math.min(game.length, maxFrames) - 1, ours = ourMade.filter(m => parseInt(m) <= upTo), theirs = theirMade.filter(m => parseInt(m) <= upTo);
  const k = theirs.findIndex((m, j) => m !== ours[j]);
  if (k >= 0 || ours.length !== theirs.length) {
    firstMade = k >= 0 ? k : theirs.length;
    console.log(`robot ${firstMade} made differs: capture ${theirs[firstMade] ?? 'none'}, engine ${ours[firstMade] ?? 'none'} (pass:type/player)`);
  } else console.log(`all ${theirs.length} robots are made in the same passes`);
}
if (game.some(f => f.bullets)) console.log(firstBullet === null ? `all ${game.reduce((n, f) => n + (f.bullets?.length ?? 0), 0)} bullet updates start where the engine's bullets are` : `bullets first differ at game frame ${firstBullet}`);
if (!passes.length && cam.some(c => c.woken)) console.log(firstCursor === null ? 'the 3D cursor is where the capture wakes it' : `the 3D cursor first differs at game frame ${firstCursor}`);
if (per.some((_, i) => game[i]?.sites)) console.log(firstSite === null ? 'draw call sites match' : `draw call sites first differ at game frame ${firstSite}`);
if (learnSites) writeFileSync(SITES_PATH, JSON.stringify(Object.fromEntries(Object.entries(SITES).sort()), null, 0).replace(/\],/g, '],\n') + '\n');
if (firstSite !== null || firstCursor !== null || firstMade !== null || firstBullet !== null || firstSeed !== null || firstSpin !== null || firstBlade_ !== null || firstHeap !== null || firstBad !== null || firstPos !== null || firstCam !== null || firstUi !== null || firstPlant !== null || firstIds !== null || firstSel !== null || firstState !== null) process.exitCode = 1;
console.log(firstBad === null ? `all ${Math.min(game.length, maxFrames)} frames match` : `first divergence at game frame ${firstBad}`);
// --save-replay <file> writes the capture's game passes as a replay the browser can load
// (game/?replay=<file>&tick=<T>), each tagged with the capture tick it ran at, so the clone can
// be drawn at the moment of any screenshot in frames/.
const saveAt = args.indexOf('--save-replay');
if (saveAt >= 0) {
  // A pass's capture tick is its camera log's, or else its clock's (TICK_OFFSET).
  const out = game.map(f => ({ now: f.now, ...f.input, tick: f.cam?.tick ?? (TICK_OFFSET === undefined ? undefined : f.now - TICK_OFFSET) }));
  // What the browser's replay can't reproduce yet, which game/tools/sweep.mjs reports instead of
  // sweeping: pokes capture-game.js doesn't model, and passes without a capture tick. The bank
  // poke before a robot options screen (robot-options-1's +0xa78) shows in the bank that screen's
  // OK kept, which the setup carries.
  const carried = new Set([levelPoke, energyPoke, ...typePokes, gaugePoke, freeze, thaw, ...fieldPokes, ...textPokes,
    ...(lastOptions ? (run.pokes ?? []).filter(p => p.addr === 'r3+0xa78') : [])]);
  const missing = [...(run.pokes ?? []).filter(p => !carried.has(p)).map(p => `the poke at code+0x${(BigInt(p.pc) - CODE).toString(16)} (${p.addr})`),
    ...(out.some(f => f.tick === undefined) ? ['capture ticks'] : [])];
  const header = { seed: 1, ...SETUP, menuDraws: SETUP_BEFORE, ...POKES, ...(missing.length ? { missing } : {}) };
  // passes.jsonl says which pass each screenshot shows, per window rect: the view and the radar
  // (DuplicateToWindow) and each Console piece (CopyTo straight to the screen) can each come from
  // a different pass. shots maps a screenshot's tick to [top, left, bottom, right, pass] rects.
  // A DuplicateToWindow copies top down at about 2400 instructions per 640-pixel row, so a
  // screenshot taken while it runs shows only its first rows, and the pass before below them
  // (bullet-seeds-1's every-tick frames); such a rect gets that row count as a sixth element. A
  // Console piece's CopyTo straight to the screen is caught the same way (the scanner ball at 10909).
  // The rate varies from about 1900 to 5000 instructions a row (selection-3's copy at 12487 had
  // reached about 230 of its 324 rows by 12488, 911k instructions in), so a copy counts as possibly
  // still running until the slowest rate would have finished it; the estimate stays at 2400.
  // A row costs at least about 400 instructions however narrow: the 24 × 41 spring shows part of
  // its copy 12,502 to 19,670 instructions in (selection-3 12554, 12864; hacker-blips-1 11468) and
  // none of it at 14,165 (selection-3 12455), and the 100 × 100 scanner ball part of it at 41,456
  // (bullet-seeds-1 12210). The top coil gauge, 76 × 16, still lacks its last rows 16,241
  // instructions in (selection-3 12394), so the slowest counts 1100.
  const ROW_ICOUNT = 2400, ROW_SLOWEST = 5000, ROW_MIN = 400, ROW_MIN_SLOWEST = 1100;
  const copied = (r, b) => {
    const share = (b.rect[3] - b.rect[1]) / 640, h = b.rect[2] - b.rect[0], spent = r.icount - b.icount;
    const rows = Math.floor(spent / Math.max(ROW_MIN, ROW_ICOUNT * share));
    return r.icount !== undefined && b.icount !== undefined && spent < Math.max(ROW_MIN_SLOWEST, ROW_SLOWEST * share) * h ? [Math.max(0, Math.min(h - 1, rows))] : [];
  };
  // Every screenshot in frames/ gets its pass log's rects, or none: then it shows the last pass
  // begun before it, whole. Both are the capture's own, even when it replays a source's run.
  const rows = existsSync(own + 'passes.jsonl') ? readFileSync(own + 'passes.jsonl', 'utf8').trim().split('\n').map(l => JSON.parse(l)) : [];
  const logged = Object.fromEntries(rows.map(r => [r.tick, [...(r.blits ?? []).filter(b => b.pass).map(b => [...b.rect, b.pass.tick, ...copied(r, b)]), ...(r.console ?? []).map(c => [...c.rect, c.pass, ...copied(r, c)])]]));
  // Some screenshots can't be drawn, and the sweep lists them instead of counting them:
  // - one taken before the first game pass (the menus, robot-options-1's options screen);
  // - a logged one during the game whose row has no window blit, so its pass is unknown: the view
  //   was copied before the blit hooks began (hacker-blips-1 11300, the first row of its window) or
  //   while they were off (screen-mode6-2 after 16800);
  // - one taken longer after the last pass than any pass took: the game had stopped (token-lost-1
  //   26100 on, Gridz's crash alert in the Finder).
  const ticks = out.map(f => f.tick).filter(t => t !== undefined), first = Math.min(...ticks), last = Math.max(...ticks);
  const longest = Math.max(0, ...ticks.slice(1).map((t, i) => t - ticks[i]));
  const skipped = {}, shots = {};
  for (const t of (existsSync(own + 'frames') ? readdirSync(own + 'frames') : []).filter(n => /^\d+\.png$/.test(n)).map(n => parseInt(n, 10))) {
    const row = rows.find(r => r.tick === t);
    if (t < first) skipped[t] = 'before the game started';
    else if (row && !(row.blits ?? []).some(b => b.pass)) skipped[t] = 'the pass log has no view copy for it';
    else if (t > last + longest) skipped[t] = 'after the game stopped';
    else shots[t] = logged[t] ?? [];
  }
  writeFileSync(args[saveAt + 1], JSON.stringify({ header, frames: out, shots, skipped }));
}
