// Loads the extracted art and sounds from original/. Palette index 0 (white) is the sprite
// background, which the original draws as transparent, so pure white is keyed out here.
import { LOOKS } from './engine/constants.js';

const ROOT = '../original/resources/Gridz f/GridzTM Data';
const QUILT = `${ROOT}/GridzTM Bits/quilt`;
const enc = p => p.split('/').map(encodeURIComponent).join('/');

async function image(path, key = true) {
  const img = new Image();
  img.src = enc(path);
  await img.decode();
  if (!key) return img;
  const c = document.createElement('canvas');
  c.width = img.width; c.height = img.height;
  const x = c.getContext('2d');
  x.drawImage(img, 0, 0);
  const d = x.getImageData(0, 0, c.width, c.height);
  for (let i = 0; i < d.data.length; i += 4) {
    if (d.data[i] === 255 && d.data[i + 1] === 255 && d.data[i + 2] === 255) d.data[i + 3] = 0;
  }
  x.putImageData(d, 0, 0);
  return c;
}

async function frames(group, count, first = 1000) {
  const out = [];
  for (let i = 0; i < count; i++) out.push(image(`${QUILT}/${group}/PICT/${first + i}.png`));
  return Promise.all(out);
}

// Sprite groups per robot type. Each sheet starts with a full turn of headings.
const ROBOT_ART = {
  0x28: ['Builder1.PICR', 24], 0x29: ['Builder2.PICR', 13], 0x2a: ['Builder3.PICR', 13],
  0x2b: ['Builder4.PICR', 13], 0x2c: ['Builder5.PICR', 13],
  0x2d: ['Striker1.PICR', 13], 0x2e: ['Striker2.PICR', 13], 0x2f: ['Striker3.PICR', 24],
  0x30: ['Striker4.PICR', 13], 0x31: ['Striker7.PICR', 24],
  0x32: ['Hacker1.PICR', 13], 0x33: ['Hacker2.PICR', 13], 0x34: ['Hacker3.PICR', 13],
  0x35: ['Hacker4.PICR', 13], 0x36: ['Hacker5.PICR', 13],
  0x37: ['SecurityTowerBase.PICR', 1],
};

export async function loadArt() {
  const art = { robots: {}, posts: [], tiles: [] };
  const jobs = [];
  // Robot sheets load on first use (robotFrames); the board needs only these up front.
  for (let look = 1; look <= 10; look++) {
    jobs.push(Promise.all([0, 9].map(k => image(`${QUILT}/Power Pole ${look}.PICR/PICT/${1000 + k}.png`)))
      .then(([planted, active]) => { art.posts[look] = { planted, active }; }));
  }
  jobs.push(frames('Damaged Posts.PICR', 1).then(f => { art.damaged = f[0]; }));
  jobs.push(frames('Token.PICR', 1).then(f => { art.token = f[0]; }));
  for (let t = 0; t < 7; t++) jobs.push(image(`${QUILT}/Board.Map/TILE/${1000 + t}.png`, false).then(i => { art.tiles[t] = i; }));
  jobs.push(robotFrames(art, 0x37));
  await Promise.all(jobs);
  return art;
}

// Returns the heading frames for a robot type, or null while they are still loading.
export function robotFrames(art, type) {
  const have = art.robots[type];
  if (Array.isArray(have)) return have;
  if (!have) {
    const [group, n] = ROBOT_ART[type];
    art.robots[type] = frames(group, n).then(f => { art.robots[type] = f; });
    return art.robots[type];
  }
  return null;
}

// Player colours, in look order (the \"bar, <colour>\" art).
export const LOOK_COLORS = {
  'light purple': '#b58cff', orange: '#ff8c1a', 'dark blue': '#2a3cff', 'hot pink': '#ff3cb4',
  yellow: '#ffe01a', 'dark purple': '#7a1fb0', 'light blue': '#5ad2ff', 'dark green': '#1f8a3a',
  red: '#e0231f', 'light green': '#7cff5a',
};
export const playerColor = n => LOOK_COLORS[LOOKS[(n - 1) % LOOKS.length]];

// Sound playback. The ids are snd resource ids; sounds.json maps them to the extracted WAVs.
export class Audio {
  constructor(manifest) {
    this.manifest = manifest;
    this.ctx = null;
    this.buffers = new Map();
    this.enabled = true;
  }
  unlock() { if (!this.ctx) this.ctx = new AudioContext(); }
  async buffer(id) {
    if (this.buffers.has(id)) return this.buffers.get(id);
    const name = this.manifest[id];
    if (!name) return null;
    const p = fetch(enc(`${ROOT}/Sound/snd/${name}`)).then(r => r.arrayBuffer()).then(b => this.ctx.decodeAudioData(b));
    this.buffers.set(id, p);
    return p;
  }
  async play(id, volume = 0.6) {
    if (!this.enabled || !this.ctx) return;
    const buf = await this.buffer(id);
    if (!buf) return;
    const src = this.ctx.createBufferSource(), gain = this.ctx.createGain();
    gain.gain.value = volume;
    src.buffer = buf; src.connect(gain).connect(this.ctx.destination); src.start();
  }
}
