// Browser front end. The simulation runs once per animation frame with `now` = 60 Hz ticks since
// load, like TickCount(); a frame may advance 0, 1, 2 or more ticks. Every input the simulation
// reads goes through the Recorder, so a session can be saved and replayed tick for tick.
import { parseLevels, LEVELS_PATH } from './engine/levels.js';
import { Game } from './engine/game.js';
import { Recorder, runReplay } from './engine/replay.js';
import { GAME, isRobot } from './engine/constants.js';
import { loadArt, loadLoadingPicture, loadTitleArt, Audio } from './assets.js';
import { render, renderLoading, renderTitle, screenToWorld, paletteHit, paletteTools, TITLE_TICKS, W, H } from './render.js';

const $ = s => document.querySelector(s);
/** @type {HTMLCanvasElement} */
const canvas = $('#board'), ctx = canvas.getContext('2d');
canvas.width = W; canvas.height = H;

// The Toolbots loading picture shows while the art loads, then the title screen plays unless
// the URL picks a level. A click or a key skips the title.
renderLoading(ctx, await loadLoadingPicture());
const levels = parseLevels(new Uint8Array(await (await fetch('../' + encodeURI(LEVELS_PATH))).arrayBuffer()));
const [art, manifest, title] = await Promise.all([loadArt(), fetch('src/sounds.json').then(r => r.json()), loadTitleArt()]);
const audio = new Audio(manifest);
const params = new URLSearchParams(location.search);
let titleStart = params.has('level') ? null : performance.now();
const firstLevel = Number(params.get('level') ?? 1) - 1;
function endTitle() { titleStart = null; start(firstLevel); }

/** @type {{ tool: number | string, selected: number | null }} */
const ui = { tool: 0x27, selected: null };
let game, recorder, t0, pending = [], cam = 0, camPos = null, camMoved = false, paused = false, replaying = null;
let lastTicks = 0;
const held = new Set();

function start(level) {
  const header = { seed: 1, sound: audio.enabled, level, gameType: Number(params.get('type') ?? GAME.BASE), aiType: 2 };
  game = new Game({ levels, ...header });
  // The original's camera follows the player piece 5 units up (NewPlayer's CameraController),
  // and the piece starts 12 units behind the human's home tile, 6 up, facing heading 0.
  const home = game.human.pos;
  cam = 0; camPos = [home[0], 11, home[2] + 12]; camMoved = true;
  recorder = new Recorder(header);
  t0 = performance.now(); lastTicks = 0;
  replaying = null;
  ui.selected = null;
  $('#message').textContent = '';
}

function ticks() { return 1 + Math.floor(((performance.now() - t0) * 60) / 1000); }

// Held keys steer the camera: Left and Right turn it, Up and Down move it along the view, A and D
// slide it. Its pose is a simulation input, so changes go into the recorded frame.
function steer(dt) {
  const turn = (held.has('ArrowLeft') ? 1 : 0) - (held.has('ArrowRight') ? 1 : 0);
  const fwd = (held.has('ArrowUp') ? 1 : 0) - (held.has('ArrowDown') ? 1 : 0);
  const side = (held.has('d') ? 1 : 0) - (held.has('a') ? 1 : 0);
  if (!dt || (!turn && !fwd && !side)) return;
  cam = (((cam + turn * 2 * dt) % 360) + 360) % 360;
  const r = (cam * Math.PI) / 180, m = game.settings.boardSize * 6, step = 0.2 * dt;
  camPos[0] = Math.min(Math.max(camPos[0] - fwd * step * Math.sin(r) + side * step * Math.cos(r), -6), m + 6);
  camPos[2] = Math.min(Math.max(camPos[2] - fwd * step * Math.cos(r) - side * step * Math.sin(r), -6), m + 6);
  camMoved = true;
}

function frame() {
  if (titleStart !== null) {
    const t = Math.floor(((performance.now() - titleStart) * 60) / 1000);
    if (t >= TITLE_TICKS) endTitle();
    else { renderTitle(ctx, title, t); requestAnimationFrame(frame); return; }
  }
  if (game && !paused) {
    let input;
    if (replaying) {
      input = replaying.frames[replaying.i++];
      if (!input) { replaying = null; $('#message').textContent = 'Replay finished'; }
    } else {
      const now = ticks();
      steer(lastTicks ? now - lastTicks : 0);
      lastTicks = now;
      input = { now, cam, cmds: pending };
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
  if (game) {
    render(ctx, game, art, ui);
    $('#tick').textContent = `frame ${game.frame} · tick ${game.lastTime} · dt ${game.dt} · draws ${game.rng.draws}`;
  }
  requestAnimationFrame(frame);
}

// A click on the palette picks a tool. In the view, a click on one of your robots selects it, and
// a right-click then steers it toward that point for two seconds. Otherwise the Post tool plants
// a post at the nearest corner, and a robot tool buys that robot on your tile.
canvas.addEventListener('mousedown', e => {
  audio.unlock();
  if (titleStart !== null) { endTitle(); return; }
  if (replaying || !game) return;
  const r = canvas.getBoundingClientRect();
  const sx = (e.clientX - r.left) * (W / r.width), sy = (e.clientY - r.top) * (H / r.height);
  const tool = paletteHit(game, sx, sy);
  if (tool !== undefined) { ui.tool = tool; return; }
  const w = screenToWorld(game, sx, sy);
  if (!w) return;
  if (e.button === 2) {
    const robot = ui.selected !== null && game.robotById(ui.selected);
    if (robot) {
      const angle = (Math.atan2(-(w[0] - robot.pos[0]), -(w[2] - robot.pos[2])) * 180) / Math.PI;
      pending.push({ guide: { robot: ui.selected, angle: (angle + 360) % 360, ticks: 120 } });
    }
    return;
  }
  const hit = [...game.world.each()].find(t => isRobot(t.type) && t.type !== 0x37 && t.owner === 1 && Math.hypot(t.pos[0] - w[0], t.pos[2] - w[2]) < 2);
  if (hit) { ui.selected = hit.id; return; }
  if (ui.tool === 0x27) pending.push({ click: [Math.round(w[0] / 6) * 6 + 0.01, 0, Math.round(w[2] / 6) * 6 + 0.01] });
  else if (typeof ui.tool === 'number') pending.push({ click: w, tool: ui.tool });
});
canvas.addEventListener('contextmenu', e => e.preventDefault());

addEventListener('keydown', e => {
  if (titleStart !== null) { endTitle(); return; }
  if (['ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', 'a', 'd'].includes(e.key)) { held.add(e.key); e.preventDefault(); }
  if (e.key === 'p') paused = !paused;
  const n = Number(e.key), tools = game ? paletteTools(game) : [];
  if (n >= 1 && n <= tools.length) ui.tool = tools[n - 1];
});
addEventListener('keyup', e => held.delete(e.key));
addEventListener('blur', () => held.clear());

$('#next').onclick = () => game && start(Math.min(game.level + 1, levels.length - 1));
$('#restart').onclick = () => game && start(game.level);
$('#sound').onchange = e => { audio.enabled = /** @type {HTMLInputElement} */ (e.target).checked; start(game.level); };
$('#save').onclick = () => {
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob([JSON.stringify(recorder)], { type: 'application/json' }));
  a.download = `gridz-level${game.level + 1}.json`;
  a.click();
};
$('#load').onchange = async e => {
  const rep = JSON.parse(await /** @type {HTMLInputElement} */ (e.target).files[0].text());
  game = new Game({ levels, ...rep.header });
  replaying = { frames: rep.frames, i: 0 };
  $('#message').textContent = 'Replaying';
};
$('#verify').onclick = () => {
  const a = runReplay(levels, recorder.toJSON()).frames.at(-1);
  const same = JSON.stringify(a) === JSON.stringify(game.snapshot());
  $('#message').textContent = same ? `Replay matches at frame ${a.frame}` : 'Replay diverged';
};

if (titleStart === null) start(firstLevel);
requestAnimationFrame(frame);
