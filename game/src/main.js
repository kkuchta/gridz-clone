// Browser front end. The simulation runs once per animation frame with `now` = 60 Hz ticks since
// load, like TickCount(); a frame may advance 0, 1, 2 or more ticks. Every input the simulation
// reads goes through the Recorder, so a session can be saved and replayed tick for tick.
import { parseLevels, LEVELS_PATH } from './engine/levels.js';
import { Game } from './engine/game.js';
import { Recorder, runReplay } from './engine/replay.js';
import { GAME, getRobotCost, isRobot } from './engine/constants.js';
import { loadArt, Audio, playerColor } from './assets.js';
import { render, screenToWorld, VIEW } from './render.js';

const $ = s => document.querySelector(s);
const canvas = $('#board'), ctx = canvas.getContext('2d');
canvas.width = canvas.height = VIEW;

/** @type {[string, number][]} */
const TOOLS = [
  ['Post', 0x27], ['Builder 1', 0x28], ['Builder 2', 0x29], ['Builder 3', 0x2a],
  ['Striker 1', 0x2d], ['Striker 2', 0x2e], ['Hacker 1', 0x32], ['Hacker 2', 0x33],
];

$('#message').textContent = 'Loading art…';
const levels = parseLevels(new Uint8Array(await (await fetch('../' + encodeURI(LEVELS_PATH))).arrayBuffer()));
const [art, manifest] = await Promise.all([loadArt(), fetch('src/sounds.json').then(r => r.json())]);
const audio = new Audio(manifest);
const params = new URLSearchParams(location.search);

const ui = { tool: 0x28, selected: null, texture: 0 };
let game, recorder, t0, pending = [], cam = 0, camPos = null, camMoved = false, paused = false, replaying = null;

function start(level) {
  const header = { seed: 1, sound: audio.enabled, level, gameType: Number(params.get('type') ?? GAME.BASE), aiType: 2 };
  game = new Game({ levels, ...header });
  camPos = game.camPos.slice(); camMoved = true;
  recorder = new Recorder(header);
  t0 = performance.now();
  replaying = null;
  ui.selected = null;
  $('#level').textContent = level + 1;
  $('#message').textContent = '';
}

function ticks() { return 1 + Math.floor(((performance.now() - t0) * 60) / 1000); }

function frame() {
  if (game && !paused) {
    let input;
    if (replaying) {
      input = replaying.frames[replaying.i++];
      if (!input) { replaying = null; $('#message').textContent = 'Replay finished'; }
    } else {
      input = { now: ticks(), cam, cmds: pending };
      if (camMoved) { input.camPos = camPos.slice(); camMoved = false; }
      pending = [];
      recorder.push(input);
    }
    if (input) {
      game.step(input);
      for (const e of game.events) {
        if (e.type === 'sound') audio.play(e.id);
        if (e.type === 'gameover') $('#message').textContent = e.winner === 1 ? 'You win!' : `Player ${e.winner} wins`;
      }
      game.events.length = 0;
    }
  }
  if (game) { render(ctx, game, art, ui); hud(); }
  requestAnimationFrame(frame);
}

function hud() {
  const rows = game.players.map(p => `<tr style="color:${playerColor(p.owner)}">
    <td>${p.owner === 1 ? 'You' : 'CPU ' + p.owner}</td><td>${p.energy}</td>
    <td>${game.board.getOwnedTiles(p.owner)}</td><td>${p.pct}%</td><td>${p.inGame ? '' : 'out'}</td></tr>`);
  $('#players').innerHTML = rows.join('');
  $('#tick').textContent = `frame ${game.frame} · tick ${game.lastTime} · dt ${game.dt} · draws ${game.rng.draws}`;
}

// Tool palette.
for (const [name, type] of TOOLS) {
  const b = document.createElement('button');
  b.textContent = type === 0x27 ? name : `${name} (${getRobotCost(type)})`;
  b.dataset.type = String(type);
  b.onclick = () => { ui.tool = type; paint(); };
  $('#tools').append(b);
}
function paint() { for (const b of $('#tools').children) b.classList.toggle('on', Number(b.dataset.type) === ui.tool); }
paint();

// A click on your own tile buys the chosen robot; on an empty tile it plants a post at the
// nearest corner (World2Tile of the click). Clicking one of your robots selects it, and a
// right-click then steers it toward that point for two seconds.
canvas.addEventListener('mousedown', e => {
  audio.unlock();
  if (replaying || !game) return;
  const r = canvas.getBoundingClientRect();
  const w = screenToWorld(game, (e.clientX - r.left) * (VIEW / r.width), (e.clientY - r.top) * (VIEW / r.height));
  if (e.button === 2) {
    if (ui.selected !== null) {
      const robot = game.robotById(ui.selected);
      if (robot) {
        const angle = (Math.atan2(-(w[0] - robot.pos[0]), -(w[2] - robot.pos[2])) * 180) / Math.PI;
        pending.push({ guide: { robot: ui.selected, angle: (angle + 360) % 360, ticks: 120 } });
      }
    }
    return;
  }
  const hit = [...game.world.each()].find(t => isRobot(t.type) && t.type !== 0x37 && t.owner === 1 && Math.hypot(t.pos[0] - w[0], t.pos[2] - w[2]) < 2);
  if (hit) { ui.selected = hit.id; return; }
  if (ui.tool === 0x27) pending.push({ click: [Math.round(w[0] / 6) * 6 + 0.01, 0, Math.round(w[2] / 6) * 6 + 0.01] });
  else pending.push({ click: w, tool: ui.tool });
});
canvas.addEventListener('contextmenu', e => e.preventDefault());

addEventListener('keydown', e => {
  if (e.key === 'ArrowLeft') cam = (cam + 345) % 360;
  if (e.key === 'ArrowRight') cam = (cam + 15) % 360;
  // The camera's position is a simulation input (it wakes Things without the always-update flag).
  const step = { ArrowUp: [0, -6], ArrowDown: [0, 6], a: [-6, 0], d: [6, 0] }[e.key];
  if (step && camPos) {
    const r = (cam * Math.PI) / 180, m = game.settings.boardSize * 6;
    camPos[0] = Math.min(Math.max(camPos[0] + step[0] * Math.cos(r) + step[1] * Math.sin(r), 0), m);
    camPos[2] = Math.min(Math.max(camPos[2] + step[1] * Math.cos(r) - step[0] * Math.sin(r), 0), m);
    camMoved = true;
    e.preventDefault();
  }
  if (e.key === 'p') paused = !paused;
  const n = Number(e.key);
  if (n >= 1 && n <= TOOLS.length) { ui.tool = TOOLS[n - 1][1]; paint(); }
});

$('#next').onclick = () => start(Math.min(game.level + 1, levels.length - 1));
$('#restart').onclick = () => start(game.level);
$('#sound').onchange = e => { audio.enabled = e.target.checked; start(game.level); };
$('#save').onclick = () => {
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([JSON.stringify(recorder)], { type: 'application/json' }));
  a.download = `gridz-level${game.level + 1}.json`;
  a.click();
};
$('#load').onchange = async e => {
  const rep = JSON.parse(await e.target.files[0].text());
  game = new Game({ levels, ...rep.header });
  replaying = { frames: rep.frames, i: 0 };
  $('#message').textContent = 'Replaying';
};
$('#verify').onclick = () => {
  const a = runReplay(levels, recorder.toJSON()).frames.at(-1);
  const same = JSON.stringify(a) === JSON.stringify(game.snapshot());
  $('#message').textContent = same ? `Replay matches at frame ${a.frame}` : 'Replay diverged';
};

start(Number(params.get('level') ?? 1) - 1);
requestAnimationFrame(frame);
