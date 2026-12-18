// node --test game/test   (run from the repository root)
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { parseLevels, LEVELS_PATH, customSettings } from '../src/engine/levels.js';
import { Game, KEY } from '../src/engine/game.js';
import { DEFAULT_CONTROLS } from '../src/engine/ui.js';
import { runReplay } from '../src/engine/replay.js';
import { Rng } from '../src/engine/rng.js';
import { fireObject } from '../src/engine/bullets.js';
import { FrontIds, FRONT_IDS } from '../src/front-ids.js';

const levels = parseLevels(readFileSync(LEVELS_PATH));

test('level table decodes to the rows in gridz-reference.md', () => {
  assert.equal(levels.length, 31);
  assert.deepEqual(levels[12], { boardSize: 32, enemies: 3, tokens: 15, moveTimeMin: 20, moveTimeMax: 25, robotLevels: [2, 3, 4, 3, 1, 3] });
  assert.deepEqual(levels[29].robotLevels, [2, 5, 2, 5, 2, 5]);
});

// Level 1 is 8x8; the human's home tile is (6, 6), with posts on its corners.
function ring(posts) {
  const g = new Game({ levels, level: 0 });
  for (const [x, y] of posts) assert.ok(g.board.plantPost(x, y, 1, 10), `plant ${x},${y}`);
  for (const [x, y] of posts) g.board.activatePost(x, y, 1);
  g.board.tallyOwnedTiles();
  return g.board;
}

test('closing a ring of posts captures the tiles inside', () => {
  const b = ring([[6, 5], [5, 5], [5, 6], [5, 7]]);
  assert.equal(b.getOwnedTiles(1), 3);
  assert.equal(b.getTileOwner(5, 5), 1);
  assert.equal(b.getTileOwner(5, 6), 1);
  assert.equal(b.getTileOwner(4, 5), 0);
});

test('only tiles fully closed by walls are captured', () => {
  // (5,6) joins (6,6), closing tile (5,5); tile (5,6) stays open to the bottom.
  const b = ring([[6, 5], [5, 5], [5, 6]]);
  assert.equal(b.getOwnedTiles(1), 2);
  assert.equal(b.getTileOwner(5, 5), 1);
  assert.equal(b.getTileOwner(5, 6), 0);
});

test('the clock keeps dt at 0 on the first pass, then uses tick differences', () => {
  const g = new Game({ levels, level: 0 });
  g.step({ now: 500 }); assert.equal(g.dt, 0);
  g.step({ now: 502 }); assert.equal(g.dt, 2);
  g.step({ now: 502 }); assert.equal(g.dt, 0);
});

test('energy depends on how ticks split across frames, and replays reproduce it', () => {
  const frames = (deltas) => {
    let now = 1000;
    return [{ now }, ...deltas.map(d => ({ now: (now += d) }))];
  };
  const ones = runReplay(levels, { header: { level: 4 }, frames: frames(Array(600).fill(1)) }).frames.at(-1);
  const twos = runReplay(levels, { header: { level: 4 }, frames: frames(Array(300).fill(2)) }).frames.at(-1);
  assert.equal(ones.now, twos.now);
  // Income is sqrt(k*dt) per frame: 1-tick frames earn sqrt(1)=1 unit, 2-tick frames sqrt(2)->1.
  assert.equal(ones.players[0].energy * 35 + ones.players[0].rem - 25 * 35, 600);
  assert.equal(twos.players[0].energy * 35 + twos.players[0].rem - 25 * 35, 300);
  const again = runReplay(levels, { header: { level: 4 }, frames: frames(Array(600).fill(1)) }).frames.at(-1);
  assert.deepEqual(again, ones);
});

test('a new Thing takes the slot of a destroyed one, so it updates in that position', () => {
  const g = new Game({ levels, level: 0 });
  const a = g.makeRobot(0x28, 1, [39, 0, 39]);
  const b = g.makeRobot(0x28, 1, [39, 0, 39]);
  const slot = g.world.things.indexOf(a);
  g.world.remove(a);
  const c = g.makeRobot(0x2d, 1, [39, 0, 39]);
  assert.equal(g.world.things.indexOf(c), slot);
  assert.ok(g.world.things.indexOf(c) < g.world.things.indexOf(b));
});

test('a spark trail holds a priority-1 slot until its animation ends, while a robot made meanwhile puts its sensor among the robots', () => {
  const g = new Game({ levels, level: 0 });
  const r = g.makeRobot(0x28, 1, [39, 0, 39]);
  const free = g.world.things.findIndex((t, i) => i >= 256 && !t);
  g.spark(r);
  const trail = g.world.things[free];
  assert.equal(trail?.type, 1);
  const s = g.makeRobot(0x28, 1, [39, 0, 39]);
  assert.ok([...g.world.each()].some(t => t.controller?.target === s && g.world.things.indexOf(t) < 256));
  // Pass 1 the camera wakes it, pass 2 starts Alst 1001, and at 10 ticks a pass each pass ends
  // one of its 8 steps: the last one's method 700 frees it on pass 10.
  let now = 100, passes = 0;
  g.step({ now });
  while (trail.alive && passes < 50) { g.step({ now: now += 10 }); passes++; }
  assert.equal(passes + 1, 10);
  assert.equal(g.world.things[free], null);
});

test('an exploding robot draws 42 random numbers and takes 7 trail slots, and its parts land', () => {
  const g = new Game({ levels, level: 0 });
  const r = g.makeRobot(0x28, 1, [39, 0, 39]);
  const draws = g.rng.draws, slots = () => g.world.things.filter(t => t?.alive && t.type === 1).length;
  g.explodePiece(r);
  g.removeThing(r);
  assert.equal(g.rng.draws - draws, 3 + 3 * 5 + 3 * 8);
  assert.equal(slots(), 7);
  let now = 100;
  for (let i = 0; i < 200 && slots(); i++) g.step({ now: now += 5 });
  assert.equal(slots(), 0);
});

test('the 65-trail pool runs dry, and effects past it draw no random numbers', () => {
  const g = new Game({ levels, level: 0 });
  const r = g.makeRobot(0x28, 1, [39, 0, 39]);
  for (let i = 0; i < 9; i++) g.explodePiece(r); // 63 trails
  const draws = g.rng.draws;
  g.explodePiece(r); // only the spark and the first thrown spark get a trail
  assert.equal(g.rng.draws - draws, 3 + 5);
  assert.equal(g.world.things.filter(t => t?.alive && t.type === 1).length, 65);
});

test('a cannon shot scatters from the last pooled bullet\'s seed, flies ahead, and destroys an enemy', () => {
  const g = new Game({ levels, level: 0, aiType: 1 });
  const s = g.makeRobot(0x30, 1, [20, 0, 20]), enemy = g.makeRobot(0x28, 2, [20, 0, 16.5]);
  s.rot = [0, 0, 0];
  const draws = g.rng.draws;
  const b = fireObject(g, s, [0, 3, -0.2], 0x456);
  // Index 49 starts at 0xb7b80dd8 and draws 15, then 28 (bullet-seeds-1, tick 10893).
  assert.equal(b.controller.scatter.seed, 1377990243);
  assert.deepEqual(b.pos, [20, Math.fround(3 + Math.fround(0.13 + 0.2)),
    Math.fround(Math.fround(20 + Math.fround(-0.2)) + Math.fround(-0.6))]);
  assert.deepEqual(b.vel, [0, 0, -0.25]);
  assert.equal(g.rng.draws, draws); // the global stream is untouched
  let now = 100;
  const z0 = b.pos[2];
  g.step({ now: now += 2 }); g.step({ now: now += 2 }); // the first pass has dt 0
  assert.equal(b.pos[2] < z0, true); // flies at its velocity (BulletController sets moves)
  for (let i = 0; i < 10 && enemy.alive; i++) g.step({ now: now += 2 });
  assert.ok(enemy.weapons < s.weapons && !enemy.alive); // destroyed by one shot
  g.step({ now: now + 2 });
  assert.ok(g.bullets.includes(b) && !b.alive); // recycled on its next pass
});

test('strikers do not scan their own posts, builders do', () => {
  const g = new Game({ levels, level: 0, aiType: 1 });
  const home = g.players[0].pos;
  for (const [type, attracted] of [[0x28, true], [0x2d, false], [0x30, false]]) {
    const r = g.makeRobot(type, 1, home.slice()), c = r.controller;
    c.clearObstacles();
    c.scanBoard(r, g); // AttackerRobotController::ScanBoard @ 0x10071ba0 is empty
    assert.equal(c.attract.some(d => d < 999), attracted, type.toString(16));
  }
});

test('a player who loses its home tile leaves the board at the next game-over check, and you win', () => {
  const g = new Game({ levels, level: 0, aiType: 1 });
  const ai = g.players[1], posts = ai.inactivePosts + ai.activePosts;
  const r = g.makeRobot(0x2d, 1, [21, 0, 21]);
  g.setGameLoser(2); // what RemoveOwner does when the home tile goes
  const draws = g.rng.draws;
  g.step({ now: 100 });
  assert.equal(ai.hasLost, true);
  assert.equal([...g.world.each()].some(t => t.owner === 2 && (t.type === 0x37 || t.type === 0x27)), false);
  assert.deepEqual(g.result, { winner: 1 });
  // A fire per post (3 draws each) and the summary's background sound; the striker stops.
  assert.equal(g.rng.draws - draws, 3 * posts + 1);
  assert.equal(r.controller.stbl, 1007);
});

test('Next Level after a win loads the next level and Try Again after a loss reloads the same one', () => {
  const won = new Game({ levels, level: 0, aiType: 1 });
  won.setGameLoser(2);
  won.step({ now: 100 });
  won.step({ now: 115, nextLevel: {} });
  // Level 2 has two computer players, a fresh board, and no result; the clock carries on.
  assert.equal(won.level, 1);
  assert.equal(won.players.length, 3);
  assert.equal(won.result, null);
  assert.equal(won.dt, 15);

  const lost = new Game({ levels, level: 0, aiType: 1 });
  lost.setGameLoser(1);
  lost.step({ now: 100 });
  assert.deepEqual(lost.result, { winner: 2 });
  lost.step({ now: 115, nextLevel: {} });
  assert.equal(lost.level, 0);
  assert.equal(lost.players.length, 2);
  assert.equal(lost.result, null);
});

test('an active post loops Power Pole frames 0-9 then 4-9, one step per awake pass, and shows its pole\'s hit frame', () => {
  const g = new Game({ levels, level: 0, aiType: 1 });
  const post = [...g.world.each()].find(t => t.type === 0x27 && t.owner === 1);
  const seen = [];
  for (let now = 100; seen.length < 14; now += 5) { g.step({ now }); if (post.woken) seen.push(post.frame()); }
  const k = seen.indexOf(9);
  assert.deepEqual(seen.slice(k - 2, k + 4), [7, 8, 9, 4, 5, 6]);
  post.controller.checkState(post, g, 0x7d3); // hit
  assert.equal(post.frame(3), 2);
  post.controller.checkState(post, g, 0x7d4); // repaired
  assert.equal(post.frame(3), 0);
});

test('the coil gauges show your robots of the tool\'s class against the all-player average', () => {
  const g = new Game({ levels, level: 0, aiType: 1 });
  assert.deepEqual(g.gauges, [1, 1, 1, 1, 1]); // as built, before the first pass
  g.players[0].robots[0x28] = 2; // two builder 1s against none: 2 - trunc(2/2) = 1
  g.players[1].robots[0x29] = 3; // three enemy builder 2s: 0 - trunc(3/2) = -1
  g.players[0].robots[0x2d] = 4; // strikers do not count with a builder tool
  g.tool = 0x73c;
  g.step({ now: 100 });
  assert.deepEqual(g.gauges, [0.51, 0.49, 0.5, 0.5, 0.5].map(Math.fround));
  g.tool = 0x73b; // the post tool counts nothing
  g.step({ now: 105 });
  assert.deepEqual(g.gauges, [0.5, 0.5, 0.5, 0.5, 0.5]);
});

test('computer players draw random numbers at setup only from difficulty 2 up', () => {
  const draws = aiType => {
    const g = new Game({ levels, level: 4, aiType, rng: Object.assign(new Rng(1), { trace: [] }) });
    return g.rng.trace.map(([site]) => site).filter(s => /AIPG4 ct|SetMoveTime|SetRobotLevels/.test(s));
  };
  assert.deepEqual(draws(1), []);
  const two = draws(2);
  // Each AI draws in the constructor first (21, 360, 16), then SetMoveTime, then SetRobotLevels.
  assert.deepEqual(two.slice(0, 3), ['AIPG4 ct moveTime', 'AIPG4 ct searchDir', 'AIPG4 ct searchStep']);
  assert.equal(two.at(-1), 'SetRobotLevels');
  assert.deepEqual(draws(3), two);
});

test('an AI sees an enemy hacker through its sensor and raises its striker bonus', () => {
  const g = new Game({ levels, level: 4, aiType: 2 });
  const ai = g.players[1];
  g.makeRobot(0x32, 1, ai.pos.slice());
  assert.equal(ai.controller.underHackerAttack, false);
  g.step({ now: 10 }); g.step({ now: 11 });
  assert.equal(ai.controller.underHackerAttack, true);
  assert.equal(ai.controller.waitEnergyTimer, 1);
});

test('robots keep running outside the camera box, because MakeRobot sets always-update', () => {
  // Park the camera at (500, 11, 500): its box spans x 400..600 and z 350..550, off the board.
  const g = new Game({ levels, level: 4, aiType: 1 });
  g.camera.controller = null; g.camera.pos = [500, 11, 500];
  const far = g.makeRobot(0x2d, 1, [30, 0, 40]);
  const p0 = far.pos.join(',');
  let now = 100;
  for (let i = 0; i < 120; i++) g.step({ now: now += 1 });
  assert.notEqual(far.pos.join(','), p0);
  assert.equal(far.woken, false);
});

test('a push moves a robot only when its destination tile is its own or unowned', () => {
  const g = new Game({ levels, level: 4, aiType: 1 });
  const r = g.makeRobot(0x2d, 1, [27, 0, 21]), c = r.controller;
  g.dt = 10; // 0.5 · 0.1 · 10² = 5 units
  c.startPush(r, 0, 180); // angle 180 pushes toward +z
  c.applyPush(r, g);
  assert.deepEqual(r.pos, [27, 0, 26]);
  const edge = g.board.N * 6 - 1; // 5 more would leave the board
  r.pos = [27, 0, edge];
  c.startPush(r, 0, 180);
  c.applyPush(r, g);
  assert.deepEqual(r.pos, [27, 0, edge]);
  assert.equal(c.pushing, false);
});

test('a hacker 1 hits its post when the third hack step ends, counted from each frame', () => {
  // Alst 1003 steps of 5 ticks; each deadline restarts from the frame that crossed the last one.
  const hitAt = delta => {
    const g = new Game({ levels, level: 4, aiType: 1 });
    const h = g.makeRobot(0x32, 1, [9, 0, 9]), c = h.controller;
    let hit = null;
    c.doHitPost = () => { hit = g.lastTime; };
    g.lastTime = 1000;
    c.checkState(h, g, 0x839);
    assert.equal(c.stbl, 1008);
    while (hit === null) { g.lastTime += delta; c.checkNextStep(h, g); }
    return hit - 1000;
  };
  assert.equal(hitAt(1), 15);
  assert.equal(hitAt(2), 18);
  assert.equal(hitAt(4), 24);
});

test('the arrows slide the piece a fixed step per frame, clamped, and the camera rides 5 above it', () => {
  // Level 1 (8x8): the piece starts at (45, 6, 45), then moves to (39, 6, 51) after the first
  // frame. It does not move on its first update. Each ↓ frame adds 1.2 in z whatever dt is, and
  // LimitMotion stops z at 48 + 6.45.
  const g = new Game({ levels, level: 0 });
  const zs = [];
  for (const now of [100, 101, 105, 106, 120]) {
    g.step({ now, keys: [KEY.DOWN, KEY.UP] }); // ↓ beats ↑
    zs.push(g.human.pos[2]);
  }
  assert.deepEqual(zs, [51, 52.2, 53.4, 54.45, 54.45].map(Math.fround));
  assert.deepEqual(g.camera.pos, [39, 11, Math.fround(54.45)]);
  g.step({ now: 121, keys: [KEY.LEFT, KEY.SHIFT, KEY.CAPS] }); // 0.3 x 2 x 2 x 4
  assert.equal(g.human.pos[0], Math.fround(39 - 4.8));
  assert.equal(g.cam, 0);
});

test('level setup and each AI player\'s first think take the original\'s count of object ids', () => {
  // menus-2's object-ids.jsonl: level 1 (2 players, 3 tokens) from id 363 takes 1375 ids, and the
  // AI's first think the next 7 (1738-1744); play-1 also takes 1375. hacker-blips-1's level 21
  // (10 players, no tokens) takes 1689, and level18-1's level 18 (board 32, 7 players, 20 tokens)
  // 1773. Later levels and play are checked against hacker-1's and play-1's logs (compare-capture).
  const g = new Game({ levels, level: 0, aiType: 2 });
  assert.equal(g.world.nextId, 363 + 1375);
  let now = 100;
  while (g.world.nextId === 363 + 1375) g.step({ now: now += 3 });
  assert.equal(g.world.nextId, 363 + 1375 + 7);
  assert.equal(new Game({ levels, level: 20, aiType: 2 }).world.nextId, 363 + 1689);
  assert.equal(new Game({ levels, level: 17, aiType: 2 }).world.nextId, 363 + 1773);
  // win-1: the art lasts the session, so a second New Game's level 1 takes the later-level count
  // plus its saved-game record (680 from id 2998), and a won summary takes 47 once, then 45.
  const first = new Game({ levels, level: 0, aiType: 2 });
  const art = { ...first.artMade, buttons: [...first.artMade.buttons] };
  assert.equal(new Game({ levels, level: 0, aiType: 2, firstObjectId: 2998, art }).world.nextId, 2998 + 680);
  for (const [a, ids] of [[null, 47], [{ ...art, winSummary: true }, 45]]) {
    const w = new Game({ levels, level: 0, aiType: 2, ...(a ? { art: a } : {}) });
    const before = w.world.nextId;
    w.players.slice(1).forEach(p => { p.inGame = false; });
    w.checkGameOver();
    assert.equal(w.world.nextId - before, ids);
  }
});

test('the front end brings level 1 to the original\'s first object id on each logged path', () => {
  // collisions.md's front-end table: launch to the first main menu takes 291 ids and New Game's
  // player screen 71, so menus-2's ⌘O, New Game, OK starts level 1 at 363. play-1 takes the same
  // path, but its pointer crosses Custom Level, whose help text (39 characters) is longer than
  // the menu's default (33) and rebuilds the line: 364. New Game's own (31) is shorter.
  const path = hovers => {
    const ids = new FrontIds();
    ids.screen(FRONT_IDS.launch, 'Make your choice and click on it.');
    for (const h of hovers) ids.helpText(h);
    ids.screen(FRONT_IDS.newGame, 'x'.repeat(51));
    return ids;
  };
  const custom = 'Click here to setup and play any level.', newGame = 'Click here to start a new game.';
  assert.equal(path([newGame]).next, 363);
  assert.equal(path([newGame, custom, newGame, custom]).next, 364);
  const g = new Game({ levels, level: 0, aiType: 2, firstObjectId: 364 });
  assert.equal(g.world.nextId, 364 + 1375);
  // A name longer than the line's 34-character template rebuilds it (menus-1); Quit's return to
  // the main menu takes 115 after the game's last id.
  const ids = path([]); ids.nameText('x'.repeat(34)); assert.equal(ids.next, 363);
  ids.nameText('x'.repeat(41)); assert.equal(ids.next, 364);
  ids.leaveGame(g); ids.screen(FRONT_IDS.menu); assert.equal(ids.next, 364 + 1375 + 115);
});

test('the scrolling keys come from the control table, which an input can replace mid-game', () => {
  // Set Custom Controls with ↓ on S (0x01): the old ↓ does nothing, S moves +z.
  const controls = DEFAULT_CONTROLS.slice(); controls[0xc] = 0x01;
  const g = new Game({ levels, level: 0, controls });
  g.step({ now: 100 }); g.step({ now: 101 });
  const z = g.human.pos[2];
  g.step({ now: 102, keys: [KEY.DOWN] });
  assert.equal(g.human.pos[2], z);
  g.step({ now: 103, keys: [0x01] });
  assert.equal(g.human.pos[2], Math.fround(z + 1.2));
  // Use Default Controls during play: the next pass reads the defaults.
  g.step({ now: 104, keys: [KEY.DOWN], controls: DEFAULT_CONTROLS });
  assert.equal(g.human.pos[2], Math.fround(Math.fround(z + 1.2) + 1.2));
});

test('a hacker 5 flail hits an enemy post, rests 45 ticks, and cannot hit on the pass it re-arms', () => {
  const g = new Game({ levels, level: 4, aiType: 1 });
  const post = [...g.world.each()].find(t => t.type === 0x27 && t.owner === 2 && t.pos[0] === 6 && t.pos[2] === 6);
  post.armor = post.maxArmor = 20; // the flail deals 12, so two hits
  const ball = g.makeRobot(0x36, 1, [4.5, 0, 4.5]).controller.ball; // next to the enemy home's corner post
  const hits = [];
  let now = 100, rearmed = 0;
  while (post.alive && now < 400) {
    const off = ball.type === 0;
    g.step({ now: now += 2 });
    if (g.events.some(e => e.type === 'sound' && e.id === 0x697f)) hits.push(now);
    // Hacker5 rebuilds the ball's box before restoring its type, and the ball updates before
    // its hacker, so a re-armed ball is in no grid cell until the next pass.
    else if (off && ball.type === 0x24) rearmed = now;
    g.events.length = 0;
  }
  assert.equal(post.alive, false);
  assert.equal(hits.length, 2);
  assert.ok(hits[1] - hits[0] >= 45, `second hit ${hits[1] - hits[0]} ticks after the first`);
  assert.ok(rearmed > hits[0] && hits[1] > rearmed, `re-armed at ${rearmed}, hits at ${hits}`);
});

test('a hacker 2 is not stopped by a hack step, and backs away for 20 ticks after one', () => {
  const g = new Game({ levels, level: 4, aiType: 1 });
  const h = g.makeRobot(0x33, 1, [45, 0, 45]), c = h.controller;
  h.rot[1] = 0; g.dt = 2;
  c.doMethod(h, g, 0x7d1, 0);
  assert.equal(c.tStop, 0);
  c.doMethod(h, g, 0x7d2, 0);
  const z0 = h.pos[2];
  c.doNormalMove(h, g); // heading 0 faces -z, so backing away raises z
  assert.ok(h.pos[2] > z0);
  assert.equal(c.backOff, 18);
});

test('an enslaver whip converts an enemy robot only on swing frame 7, with one GetRandom(10)', () => {
  const g = new Game({ levels, level: 0 });
  g.step({ now: 100 });
  const e = g.makeRobot(0x31, 1, [21, 0, 21]), arm = e.controller.arm;
  // Frame 7's tip lies 3.96 behind the arm, which hangs 2.65 to the Enslaver's left and 1 back.
  const spot = [Math.fround(21 - 2.65), 0, Math.fround(21 - 1 - 3.96)];
  const b = g.makeRobot(0x28, 2, spot.slice());
  arm.startWhip();
  let now = 100, frameAtConversion = null;
  for (let i = 0; i < 40 && frameAtConversion === null; i++) {
    e.pos = [21, 0, 21]; e.rot[1] = 0; b.pos = spot.slice();
    e.controller.whipTimer = 1000; // no second swing
    g.rng.trace = [];
    g.step({ now: now += 2 });
    if (b.owner === 1) frameAtConversion = [arm.frame, g.rng.trace.filter(t => t[0] === 'Whip_Piece').length];
  }
  assert.deepEqual(frameAtConversion, [7, 1]);
  assert.equal(g.players[0].robots[0x28], 1);
  assert.equal(g.players[1].robots[0x28], 0);
});

// The robot options screen (ShowRobotOptions): banked tokens are a budget for robot choices.
test('robot options spend the token budget on palette choices and keep the bank', () => {
  const g = new Game({ levels, level: 0, sound: false, tokens: [25] });
  g.step({ dt: 1 });
  g.result = { winner: 1 };
  g.step({ dt: 1, nextLevel: {} });
  assert.ok(g.options, 'a bank of 5 or more shows the screen');
  // Window points, top-left: builders at h 0x20, hackers at 200; levels at v 0xb7 + 0x35 k.
  // A button acts on the 4th pass after its click (robot-options-1).
  const press = (h, v) => { g.step({ dt: 1, click: [h + 5, v + 5 + 20], down: true }); for (let i = 0; i < 3; i++) g.step({ dt: 1 }); };
  const USE = [0x8c, 0x68], UNUSE = [0x5c, 0x68], OK = [0x166 + 0x28, 0x17f];
  press(0x20, 0xec); press(...USE);   // builder II, 5 tokens
  press(200, 0x121); press(...USE);   // hacker III, 10 tokens: 10 left
  press(200, 0x156);                  // hacker IV costs 20: disabled, so hacker III stays selected
  press(...USE);                      // already chosen: nothing
  press(0x20, 0xec); press(...UNUSE); // builder II back out: 15 left
  assert.equal(g.options.remaining, 15);
  press(...OK);
  assert.equal(g.options, null);
  assert.equal(g.level, 1);
  assert.deepEqual(g.robotChoices, [0x28, 0x2d, 0x32, 0, 0x34, 0]);
  assert.deepEqual(g.tokenBank, [25]);
  assert.equal(g.human.tokens, 25);
});

test('a bank under 5 tokens skips the screen and resets the choices', () => {
  const g = new Game({ levels, level: 0, sound: false, tokens: [4], robotChoices: [0x29, 0x2e, 0x33, 0, 0, 0] });
  g.step({ dt: 1 });
  g.result = { winner: 1 };
  g.step({ dt: 1, nextLevel: {} });
  assert.equal(g.options, null);
  assert.equal(g.level, 1);
  assert.deepEqual(g.robotChoices, [0x28, 0x2d, 0x32, 0, 0, 0]);
});

test('the screen mode moves the human piece\'s z limits (ExpandLimits)', () => {
  // Level 1's board is 8 tiles (48 units). The lower z limit is 0 + a · 6 and the upper 48 + b · 6.
  const want = { 2: [0, 48], 4: [19.2, 54.45], 5: [24, 53.1], 6: [28.8, 52.32] };
  for (const [mode, [lo, hi]] of Object.entries(want)) {
    const g = new Game({ levels, level: 0, screenMode: Number(mode) });
    let now = 100;
    g.step({ now }); g.step({ now: now += 2 });
    g.human.pos[2] = -10; g.step({ now: now += 2 });
    assert.ok(Math.abs(g.human.pos[2] - lo) < 1e-4, `mode ${mode} low ${g.human.pos[2]}`);
    g.human.pos[2] = 99; g.step({ now: now + 2 });
    assert.ok(Math.abs(g.human.pos[2] - hi) < 1e-4, `mode ${mode} high ${g.human.pos[2]}`);
  }
});

test('the screen mode places the view and moves the Console\'s hit tests with it (SetViewOffset)', () => {
  // gridz-reference.md, "Screen modes 5 and 6": view top and left, registration column, and the
  // Console's offset against mode 4.
  // Mode 6 fills a 960 x 720 screen (screen-mode6-2); on a 1024 x 768 one it moves by (32, 24)
  // (screen-mode6-1).
  const want = { 4: [154, 0, 478, 320, [0, 0]], 5: [159, 0, 564, 400, [80, 5]], 6: [164, 0, 650, 480, [160, 10]],
    '6@1024x768': [188, 32, 674, 512, [192, 34]] };
  for (const [key, [top, left, bottom, regH, consoleOff]] of Object.entries(want)) {
    const [mode, size] = key.split('@');
    const g = new Game({ levels, level: 0, screenMode: Number(mode), screen: size?.split('x').map(Number) });
    assert.deepEqual([g.view.top, g.view.left, g.view.bottom, g.view.regH, g.view.console], [top, left, bottom, regH, consoleOff]);
    // A radar click 100 pixels into the port lands on tile (6, 6) of 8, wherever the Console is.
    let now = 100;
    g.step({ now }); g.step({ now: now += 2 }); g.step({ now: now += 2 });
    g.step({ now: now + 2, click: [0x120 + 100 + consoleOff[0], 25 + 100 + consoleOff[1]] });
    assert.deepEqual([g.human.pos[0], g.human.pos[2]], [39, 39], `mode ${mode}`);
  }
});

// hacker-blips-1: the blip made in the 102806 pass steps one frame per pass (each pass is longer
// than its 5-tick steps): SetFrame 1, 2, 3, 2, 1, 0 on the next six passes, and its last step's
// method 700 deletes it in the pass after that.
test('a hacker blip steps once per pass and deletes itself after frame 0', () => {
  const g = new Game({ levels, level: 0 });
  g.step({ now: 102806 });
  g.makeHackerBlip({ pos: [42, 0, 42] });
  const blip = () => [...g.world.each()].find(t => t.blip);
  assert.deepEqual(blip().pos.slice(0, 2), [112, 112]);
  const seen = [];
  for (const now of [102823, 102841, 102857, 102870, 102884, 102957, 102970]) {
    g.step({ now });
    seen.push(blip()?.controller.step()[6] ?? 'gone');
  }
  assert.deepEqual(seen, [1, 2, 3, 2, 1, 0, 'gone']);
});

// UIPGSelector's list (selection-2, player.md): SelectPiece appends without checking, so a robot
// reported twice in one pass is listed twice; a command menu choice then reaches every listed
// robot, and item k gives the type's k-th command (item 1, Stop, sends 0x853 to Stbl 1007).
test('the selection list keeps duplicates and a menu command reaches every listed robot', () => {
  const g = new Game({ levels, level: 0 });
  g.keys = new Set();
  const a = g.makeRobot(0x28, 1, [39, 0, 39]), b = g.makeRobot(0x28, 1, [39, 0, 39]);
  const s = g.cursor.controller;
  s.dragging = true; s.rectSelect = true;
  for (const r of [a, b, a]) s.possibleTarget(g.cursor, r, g);
  assert.deepEqual(s.selected, [a, b, a]);
  assert.equal(a.controller.stbl, 1000);
  s.menu = { top: 0, n: 1, rect: { top: 0, left: 0, bottom: 0, right: 0 } };
  s.item = 1;
  s.checkCommandMenu(a, g, true);
  assert.deepEqual([a.controller.stbl, b.controller.stbl], [1007, 1007]);
});

// command-menu-1's edge probes: a builder's menu opened at (v 99, h 405) with Work under the
// mouse spans h 361-448, but its items hit only at h 378-431, rows 78-91 and 92-105.
test('a command menu item hits only in its 54-pixel box centred on the menu', () => {
  const g = new Game({ levels, level: 0 });
  const a = g.makeRobot(0x28, 1, [39, 0, 39]), s = g.cursor.controller;
  Object.assign(a, { commandNumber: 2 }); // the current command is Work
  s.view = [99, 405]; s.startView = [99, 405]; s.menuTimer = 0; g.dt = 1;
  s.checkCommandMenu(a, g, false);
  assert.deepEqual(s.menu.rect, { top: 70, left: 361, bottom: 114, right: 449 });
  const at = (v, h) => { s.view = [v, h]; s.checkCommandMenu(a, g, false); return s.item; };
  assert.deepEqual([at(85, 377), at(85, 378), at(85, 431), at(85, 432), at(99, 378), at(99, 431)], [-1, 1, 1, -1, 2, 2]);
  assert.deepEqual([at(77, 405), at(78, 405), at(91, 405), at(92, 405), at(105, 405), at(106, 405)], [-1, 1, 1, 2, 2, -1]);
});

test('a guard order takes the next selected non-striker after the selector\'s cursor, and the next order moves on', () => {
  const g = new Game({ levels, level: 0 });
  const b1 = g.makeRobot(0x28, 1, [39, 0, 39]), x = g.makeRobot(0x2e, 1, [39, 0, 39]), b2 = g.makeRobot(0x28, 1, [39, 0, 39]);
  g.cursor.controller.selected = [b1, x, b2];
  const guards = [1, 2, 3].map(() => { x.controller.setTargetPriority(x, g, 0x868); return x.controller.guard; });
  // The cursor steps before it reads, so the first pick is past entry 0, and strikers are skipped.
  assert.deepEqual(guards, [b2, b1, b2]);
});

test('a custom level rolls the computer players\' robot levels from the token count', () => {
  // A stub stream that answers range - 1 and logs each range, so every draw shows.
  const roll = t => {
    const ranges = [], rng = { getRandom: r => (ranges.push(r), r - 1) };
    const s = customSettings({ boardSize: 64, enemies: 3 }, t, rng);
    return [s.robotLevels, ranges];
  };
  assert.deepEqual(roll(14), [[1, 1, 1, 0, 0, 0], []]);
  assert.deepEqual(roll(15), [[1, 1, 1, 2, 2, 2], []]);   // the tier spends all 15
  assert.deepEqual(roll(44), [[1, 1, 1, 3, 3, 3], []]);   // 14 left over: not enough
  assert.deepEqual(roll(45), [[2, 2, 2, 3, 3, 3], []]);
  assert.deepEqual(roll(90), [[3, 3, 3, 4, 4, 4], [2, 2, 2]]);
  assert.deepEqual(roll(180), [[4, 4, 4, 5, 5, 5], [3, 3, 3]]);
  assert.deepEqual(customSettings({ boardSize: 64, enemies: 3 }, 0, null),
    { boardSize: 64, players: 4, tokens: 0, moveTimeMin: 20, moveTimeMax: 40, robotLevels: [1, 1, 1, 0, 0, 0] });
});

test('an Enslaver lists its nine whip pieces before its arm (MakeWhip runs before Thing::Init)', () => {
  const g = new Game({ levels });
  const r = g.makeRobot(0x31, 1, [39, 0, 39]);
  const things = g.world.things, slot = t => things.indexOf(t);
  const arm = r.controller.arm, pieces = arm.pieces, armThing = things.find(t => t?.controller === arm);
  assert.equal(pieces.length, 9);
  const at = slot(r);
  // robot, sensor, then the whip from the root to the tip, then the arm, in consecutive slots
  assert.deepEqual([...pieces, armThing].map(slot), Array.from({ length: 10 }, (_, i) => at + 2 + i));
});
