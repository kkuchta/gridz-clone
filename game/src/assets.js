// Loads the extracted art from original/. Palette index 0 (white) is the sprite
// background, which the original draws as transparent, so pure white is keyed out here.
import { BLADE_SCRIPT, BULLET_SCRIPT, ROBOT_SCRIPTS, TRAIL_SCRIPT } from './engine/scripts.js';
import { SCREEN_SHEETS } from './menus.js';

export const ROOT = '../original/resources/Gridz f/GridzTM Data';
const QUILT = `${ROOT}/GridzTM Bits/quilt`;
const COMMON = `${ROOT}/Graphics/Common`;
export const enc = p => p.split('/').map(encodeURIComponent).join('/');
// The portal proxy stalls some requests for seconds when hundreds share one HTTP/2 connection
// (250 at once: slowest 24 s; 6 at a time: all in 2 s), so art and sound load 6 files at a time.
// A finishing load hands its slot straight to the next one waiting.
let active = 0;
const waiting = [];
export async function limited(f) {
  if (active < 6) active++;
  else await new Promise(r => waiting.push(r));
  try { return await f(); } finally { const next = waiting.shift(); if (next) next(); else active--; }
}
const json = path => limited(async () => (await (await fetch(enc(path))).json()).decoded);

/** @returns {Promise<HTMLCanvasElement>} */
async function image(path, key = true) {
  const img = new Image();
  await limited(() => { img.src = enc(path); return img.decode(); });
  const c = document.createElement('canvas');
  c.width = img.width; c.height = img.height;
  const x = c.getContext('2d');
  x.drawImage(img, 0, 0);
  if (!key) return c;
  const d = x.getImageData(0, 0, c.width, c.height);
  for (let i = 0; i < d.data.length; i += 4) {
    if (d.data[i] === 255 && d.data[i + 1] === 255 && d.data[i + 2] === 255) d.data[i + 3] = 0;
  }
  x.putImageData(d, 0, 0);
  return c;
}

// A Quilt PICR group: one PICT holding several frames (1000.fNN.png), or one PICT per frame.
async function group(name, count, key = true) {
  const frms = await json(`${QUILT}/${name}/frms/1000.json`);
  if (frms.length > 1) return Promise.all(frms.map((_, i) => image(`${QUILT}/${name}/PICT/1000.f${String(i).padStart(2, '0')}.png`, key)));
  const out = [];
  for (let i = 0; i < count; i++) out.push(image(`${QUILT}/${name}/PICT/${1000 + i}.png`, key));
  return Promise.all(out);
}

// A sheet's #Img header (AnimWorld::IOffScreen) is [stored headings, headings per turn, ?,
// animation frames, ?, scale as 16.16 fixed point in words 5-6, anchor offset down, anchor
// offset right]. Frames go animation-major, and a sheet that stores 13 of 24 (or 7 of 12)
// headings mirrors the rest. Heading 0 faces the camera. The offsets are in art pixels.
async function header(name) {
  const [stored, turn, , anims, , hi, lo, dy, dx] = await json(`${QUILT}/${name}/_Img/1000.json`);
  return { stored, turn, anims, scale: hi + (lo & 0xffff) / 65536, dx, dy };
}
// A sheet's frames were cropped to their pixels (AnimWorld::TrimPICTs), which left a PNT# of
// where each crop sat in the uncropped frame, as Mac Points (v, h), and then the uncropped size
// (height, width). A frame's anchor is the uncropped frame's bottom centre, so each frame gets
// `anchor`, that point in its own pixels. Sheets without a PNT# anchor at their bottom centre.
async function sheet(name) {
  const h = await header(name);
  const [frames, pnt] = await Promise.all([group(name, h.stored * h.anims), json(`${QUILT}/${name}/PNT_/1000.json`).catch(() => null)]);
  const [H, W] = pnt?.[pnt.length - 1] ?? [];
  frames.forEach((f, i) => {
    f.anchor = pnt?.[i] ? [W / 2 - pnt[i][1], H - pnt[i][0]] : [f.width / 2, f.height];
    f.center = pnt?.[i] ? [W / 2 - pnt[i][1], H / 2 - pnt[i][0]] : [f.width / 2, f.height / 2]; // mode 0x11
    f.full = pnt?.[i] ? [W, H] : [f.width, f.height]; f.crop = pnt?.[i] ? [pnt[i][1], pnt[i][0]] : [0, 0];
  });
  return { ...h, frames };
}

// Player looks, from STR# 2000 (six strings per look: tile control, tile, bar, hook, post control,
// colour number). The human takes look 0 and each computer player the next one.
/** @type {[string, number, number, string][]} */
const LOOK_TABLE = [
  ['red', 2, 0, '#ff0000'], ['light green', 5, 3, '#99ff00'], ['light purple', 4, 6, '#cc66ff'],
  ['orange', 3, 8, '#ff9900'], ['dark blue', 10, 4, '#0033ff'], ['hot pink', 7, 5, '#ff3399'],
  ['yellow', 1, 9, '#ffff00'], ['dark purple', 8, 2, '#9900cc'], ['light blue', 6, 10, '#33ccff'],
  ['dark green', 9, 7, '#009900'],
];
export const LOOKS = LOOK_TABLE.map(([name, pole, number, color]) =>
  ({ name, pole, number, color, rgb: [1, 3, 5].map(i => parseInt(color.slice(i, i + 2), 16)) }));
// The human takes the look the setup screen chose (PowerGridGame +0xa4c, STR# 2000) and each
// computer player the next one, wrapping after the last (NewPlayer, CreateOtherPlayer). Tile
// textures go the same way from the chosen one (+0xa92, STR# 1900; GetPlayerTextures).
let lookBase = 0, textureBase = 0;
export function setPlayerLooks(art, look = 0, texture = 0) {
  if (look === lookBase && texture === textureBase) return;
  lookBase = look; textureBase = texture;
  if (art) art.ownedTex = [];
}
export const lookOf = owner => LOOKS[(lookBase + owner - 1) % LOOKS.length];
export const playerColor = owner => lookOf(owner).color;

// Tile texture names, STR# 1900, handed out in player order from the first.
const TEXTURES = ['rain', 'Lightning Tile', 'straight', 'Tile 4', 'Tile 5', 'cerial', 'Tile 7', 'Tile 8', 'Tile 9', 'circles', 'heavy'];
const IN_COMMON = new Set(['rain', 'straight', 'cerial', 'circles', 'heavy']);

// The art is drawn in reds, and the original recolours it per player by drawing with transfer
// mode colour·256 | 0x24 (OffScreen::Copy). That remaps 42 palette indices, the reds listed at
// code 0xa4338, through a table InitPixelReMaps builds from ColorSwatches.PICR: frame k holds,
// in the 9-pixel cell of each index, the colour that index becomes. Colour numbers 0 and 1 draw
// unchanged, and colour c ≥ 2 uses frame c − 1. Each map here goes from source RGB to target RGB.
const REDS = [7, 13, 14, 15, 20, 21, 22, 27, 28, 29, 34, 35, 57, 63, 64, 65, 70, 71, 93, 95, 99, 100, 101,
  106, 107, 135, 136, 137, 142, 143, 178, 179, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224];
let remaps = null;
// Board::SetMapColors: a player's radar colour is palette index 0x47 through its remap
// (TranslateColorIndex(0x47, colour)), so the radar shows the art's red as that player recolours it.
// Unowned tiles (owner 0) take palette index 0xdb.
const mapColors = [];
let mapEmpty = '#880000';
export const mapColor = owner => owner === 0 ? mapEmpty : mapColors[lookOf(owner).number] ?? playerColor(owner);
export function loadRemaps() {
  return (remaps ??= Promise.all(Array.from({ length: 10 }, (_, k) =>
    image(`${QUILT}/ColorSwatches.PICR/PICT/1000.f${String(k).padStart(2, '0')}.png`, false).then(pixels)))
    .then(frames => {
      const cell = (f, b) => f[((b >> 4) * 9 + 2) * 144 + (b & 15) * 9 + 2];
      const maps = [];
      for (let c = 2; c <= 10; c++) maps[c] = new Map(REDS.map(b => [cell(frames[0], b), cell(frames[c - 1], b)]));
      for (let c = 0; c <= 10; c++) {
        const v = cell(frames[Math.max(0, c - 1)], 0x47);
        mapColors[c] = `rgb(${v & 255},${(v >> 8) & 255},${(v >> 16) & 255})`;
      }
      const e = cell(frames[0], 0xdb);
      mapEmpty = `rgb(${e & 255},${(e >> 8) & 255},${(e >> 16) & 255})`;
      remaps = maps;
    }));
}
function tint(src, color) {
  const map = remaps[color];
  if (!map) return src;
  const c = document.createElement('canvas');
  c.width = src.width; c.height = src.height;
  const x = c.getContext('2d');
  x.drawImage(src, 0, 0);
  const d = x.getImageData(0, 0, c.width, c.height), p = new Uint32Array(d.data.buffer);
  for (let i = 0; i < p.length; i++) { const v = map.get(p[i]); if (v !== undefined) p[i] = v; }
  x.putImageData(d, 0, 0);
  return c;
}
const tintCache = new WeakMap();
export function tinted(src, owner, look = lookOf(owner)) {
  if (!src) return src;
  let m = tintCache.get(src);
  if (!m) tintCache.set(src, (m = new Map()));
  if (!m.has(look)) m.set(look, tint(src, look.number));
  return m.get(look);
}

const pixels = c => new Uint32Array(c.getContext('2d').getImageData(0, 0, c.width, c.height).data.buffer);

// Robot types 0x28-0x36 run "<Class> <n> Control"; each animation list names its sheet (ANAM)
// and the sheet frame of each step.
const CLASS = ['Builder 1', 'Builder 2', 'Builder 3', 'Builder 4', 'Builder 5', 'Striker 1', 'Striker 2',
  'Striker 3', 'Striker 4', 'Striker 7', 'Hacker 1', 'Hacker 2', 'Hacker 3', 'Hacker 4', 'Hacker 5'];

const robotArt = type => controlArt(`${CLASS[type - 0x28]} Control`, Object.keys(ROBOT_SCRIPTS[type - 0x28].alst));
async function controlArt(name, ids) {
  const control = `${QUILT}/${name}`;
  const lists = {}, sheets = {};
  await Promise.all(ids.map(async id => {
    const [words, anam] = await Promise.all([json(`${control}/Alst/${id}.json`), json(`${control}/ANAM/${id}.json`)]);
    // Each step names its sheet frame (word 3) and transfer mode (word 4; -1 keeps the current one).
    const frames = [], modes = [];
    for (let k = 0; k < words[3]; k++) { frames.push(words[4 + 11 * k + 3]); modes.push(words[4 + 11 * k + 4]); }
    sheets[anam] ??= sheet(anam);
    lists[id] = { frames, modes, sheet: anam };
  }));
  for (const n in sheets) sheets[n] = await sheets[n];
  for (const id in lists) lists[id].sheet = sheets[lists[id].sheet];
  return lists;
}

export async function loadArt() {
  const art = { robots: {}, posts: [], textures: [], buttons: {} };
  const jobs = [];
  const put = (p, f) => jobs.push(p.then(f));
  jobs.push(loadRemaps());
  put(image(`${QUILT}/Console.PICR/PICT/1000.png`, false), c => { art.console = c; });
  put(image(`${QUILT}/Board.Map/TILE/1000.png`, false), c => { art.board = pixels(c); });
  TEXTURES.forEach((n, i) => put(image(IN_COMMON.has(n) ? `${COMMON}/${n}/PICT/1000 ${n}.png` : `${QUILT}/${n}/PICT/1000.png`, false),
    c => { art.textures[i] = c; }));
  for (let pole = 1; pole <= 10; pole++) {
    put(sheet(`Power Pole ${pole}.PICR`), ({ frames }) => { art.posts[pole] = { planted: frames[0], active: frames[9], frames }; });
  }
  put(header('Power Pole 1.PICR'), h => { art.postPlace = h; });
  put(sheet('Damaged Posts.PICR'), s => { art.damaged = s.frames[0]; art.damagedPosts = s.frames; });
  put(sheet('Token.PICR'), s => { art.token = s; });
  put(sheet('SecurityTowerBase.PICR'), s => { art.towerBase = s; });
  put(sheet('SecurityTowerEyes.PICR'), s => { art.towerEyes = s; });
  put(group('RedBall.PICR', 7), f => { art.ball = f; });
  put(image(`${QUILT}/RedBallBase.PICR/PICT/1000.png`), c => { art.ballBase = c; });
  put(image(`${QUILT}/EnergyRingBase.PICR/PICT/1000.png`, false), c => { art.ringBase = c; });
  put(image(`${COMMON}/Line.PICR/PICT/1000.png`), c => { art.line = c; });
  put(sheet('Arrow.PICR'), s => { art.arrow = s; });
  put(group('MapLocation.PICR', 1), f => { art.mapLocation = f[0]; });
  put(sheet('PieceSelector.PICR'), s => { art.selector = s; });
  put(sheet('Pulse.PICR'), s => { art.pulse = s; }); // MakeWhipPulse's whip pieces
  // FlailPieceSprite::InitFlailImages: Hacker 5's rotor and its flail chain.
  put(sheet('HeloBlades.PICR'), s => { art.heloBlades = s; });
  put(sheet('Hacker5Chain.PICR'), s => { art.flailChain = s; });
  put(sheet('ShadowDither.PICR'), s => { art.shadow = s; }); // Builder 5's and Hacker 5's shadow
  put(Promise.all([1000, 1001, 1002, 1003].map(id => image(`${COMMON}/HackerBlip.PICR/PICT/${id}.png`))), f => { art.blip = f; });
  put(sheet('RectSelection.PICR'), s => { art.rectMark = s; }); // the selection rectangle's markers
  put(controlArt('Trail Control', Object.keys(TRAIL_SCRIPT.alst)), l => { art.trails = l; }); // sparks, fire, debris
  put(controlArt('Striker 1 Missile Control', Object.keys(BLADE_SCRIPT.alst)), l => { art.blade = l; }); // MakeBlade's blade
  // Bullet Control's lists, less 1005 (EyeBall.PICR, the missile, which nothing fires offline and
  // whose art was not extracted).
  put(controlArt('Bullet Control', Object.keys(BULLET_SCRIPT.alst).filter(id => id !== '1005')), l => { art.bullets = l; });
  put(group('GreenDots.PICR', 2), f => { art.greenDots = f; });
  put(group('BaseGuage.PICR', 5, false), f => { art.gaugeBases = f; }); // the coil's five AnimGauges
  put(group('Guage.PICR', 7), f => { art.gauges = f; });
  put(group('Spring.PICR', 4, false), f => { art.spring = f; });
  put(image(`${QUILT}/RobotNames.PICR/PICT/1000.png`, false), c => { art.robotNames = c; });
  put(image(`${QUILT}/YellowRingTop.PICR/PICT/1000.png`), c => { art.yellowRingTop = c; });
  put(image(`${QUILT}/YellowRingBottom.PICR/PICT/1000.png`), c => { art.yellowRingBottom = c; });
  put(group('SpringBall.PICR', 4, false), f => { art.springBall = f; });
  put(group('ButtonDoor.PICR', 9), f => { art.doors = f; });
  put(group('EnergyRings.PICR', 10), f => { art.rings = f; });
  put(group('TinyMonacoNumbers.PICR', 10, false), f => { art.digits = f; });
  art.bars = {}; art.hooks = {};
  for (const look of LOOKS) {
    put(image(`${QUILT}/bar, ${look.name}.PICR/PICT/1000.png`), c => { art.bars[look.name] = c; });
    put(image(`${QUILT}/hook, ${look.name}.PICR/PICT/1000.png`), c => { art.hooks[look.name] = c; });
  }
  const BUTTONS = { select: 'SelectionButton', 0x27: 'PostButton' };
  for (const [i, c] of CLASS.entries()) BUTTONS[0x28 + i] = c.replace(' ', '') + 'Button';
  for (const [tool, name] of Object.entries(BUTTONS)) {
    put(group(`${name}.PICR`, 4).catch(() => null), f => { art.buttons[tool] = f; });
  }
  // ShowGameSummery's sign buttons (frame 0 up, 1 down) and its lines, STR# 1022.
  art.summary = {};
  for (const [key, name] of [['done', 'EndGameButton'], ['next', 'NextLevelButton'], ['again', 'TryAgainButton']]) {
    put(group(`${name}.PICR`, 1), f => { art.summary[key] = f[0]; });
  }
  put(fetch(enc('../original/resources/Gridz f/GridzTM/STR_/1022 Win Lose Messages.json')).then(r => r.json()), s => { art.summary.text = s.decoded; });
  put(fetch('src/glyphs.json').then(r => r.json()), g => { art.glyphs = g; }); // game/tools/extract-glyphs.py
  await Promise.all(jobs);
  return art;
}

// The Toolbots picture StartGame shows while a level loads.
export const loadLoadingPicture = () => image(`${COMMON}/Loading2.PICR/PICT/1000 loading screen.png`, false);

// Title screen art: the picture, the letters, the four robots, and the version string.
export async function loadTitleArt() {
  const [, bg, letters, robots, vers] = await Promise.all([
    loadRemaps(),
    image(`${QUILT}/TitleScreen.PICR/PICT/1000.png`, false),
    Promise.all([...'GRIDZ'].map(c => group(`Letter${c}.PICR`, 1).then(f => f[0]))),
    Promise.all(['Builder1', 'Striker1', 'Hacker2', 'Striker3'].map(n => sheet(`${n}.PICR`))),
    fetch(enc('../original/resources/Gridz f/GridzTM/vers/1.json')).then(r => r.json()),
  ]);
  return { bg, letters, robots, version: vers.decoded.short };
}

// The tile texture of each player's owned tiles, as pixels, in the player's colour.
export function playerTexture(art, owner) {
  art.ownedTex ??= [];
  return (art.ownedTex[owner] ??= pixels(tinted(art.textures[(textureBase + owner - 1) % art.textures.length], owner)));
}

// Returns a robot type's animation lists, or null while they are still loading.
export function robotLists(art, type) {
  const have = art.robots[type];
  if (have && !(have instanceof Promise)) return have;
  if (!have) art.robots[type] = robotArt(type).then(l => { art.robots[type] = l; });
  return null;
}

// The robot options screen (ShowRobotOptions): its background, the 15 choice buttons (frames up,
// down, disabled), the chosen slots' big icons (frame 0 empty, then one per robot), Use and Don't
// Use (up, down, disabled), OK and Cancel (up, down), the abacus's top and tokens, the robots'
// names (STR# 1016) and help line (STR# 1019, line 6), and each robot's movie as a strip of
// 160 x 120 frames (game/tools/extract-movies.sh).
const CHOICE_ART = ['BuilderChoice1', 'BuilderChoice2', 'BuilderChoice3', 'BuilderChoice4', 'BuilderChoice5',
  'StrikerChoice1', 'StrikerChoice2', 'StrikerChoice3', 'StrikerChoice4', 'StrikerChoice7',
  'HackerChoice1', 'HackerChoice2', 'HackerChoice3', 'HackerChoice4', 'HackerChoice5'];
const STR = '../original/resources/Gridz f/GridzTM/STR_';
export async function loadOptionsArt() {
  const strings = name => fetch(enc(`${STR}/${name}.json`)).then(r => r.json()).then(s => s.decoded);
  const [bg, choices, icons, use, unuse, ok, cancel, top, red, redDim, blue, blueDim, names, help, movies] = await Promise.all([
    image(`${QUILT}/Robot Options Background.PICR/PICT/1000.png`, false),
    Promise.all(CHOICE_ART.map(n => group(`${n}.PICR`, 3))),
    group('BigPaletteIcons.PICR', 17),
    group('UseButton.PICR', 3), group('DontUseButton.PICR', 3),
    group('OKButton.PICR', 2), group('CancelButton.PICR', 2),
    image(`${QUILT}/AbacusTop.PICR/PICT/1000.png`),
    image(`${QUILT}/RedToken.PICR/PICT/1000.png`), image(`${QUILT}/DimmedRedToken.PICR/PICT/1000.png`),
    image(`${QUILT}/BlueToken.PICR/PICT/1000.png`), image(`${QUILT}/DimmedBlueToken.PICR/PICT/1000.png`),
    strings('1016 Robot Names'), strings('1019 Default Help Line Strings'),
    Promise.all(CHOICE_ART.map((_, i) => image(`assets/movies/${i + 1}.png`, false))),
  ]);
  return { bg, choices, icons, use, unuse, ok, cancel, top, red, redDim, blue, blueDim, names, help: help[5], movies };
}

// The main menu (PowerGridGame::ShowChoices): its background and buttons, the three ring labels
// (STR# 1021) and the help line (STR# 1019, line 1).
export async function loadMenuArt() {
  const strings = name => fetch(enc(`${STR}/${name}.json`)).then(r => r.json()).then(s => s.decoded);
  const [bg, options, help, newGame, saved, custom, net, quit, labels, lines] = await Promise.all([
    image(`${QUILT}/Choices Background.PICR/PICT/1000.png`, false),
    // The animated buttons' frames were cropped; each keeps its crop offset (sheet's `crop`).
    sheet('MMOptions Button.PICR').then(s => s.frames), sheet('MMHelp Button.PICR').then(s => s.frames),
    group('New Game Button.PICR', 1), group('Saved Game Button.PICR', 1), group('Custom Level Button.PICR', 1),
    sheet('MMNet Play Button.PICR').then(s => s.frames), sheet('MMQuit Button.PICR').then(s => s.frames),
    strings('1021 Play Options'), strings('1019 Default Help Line Strings'),
  ]);
  return { bg, options, help, newGame, saved, custom, net, quit, labels, helpLine: lines[0] };
}

// The player-setup screen (PowerGridGame::ShowNewGameOptions): its background, the wire overlay
// (NewGameOverlay.PICR), the colour button
// and robot, the texture display, the name button, OK and Cancel (up, down), the three option
// boxes from Graphics/Common (off, on), and its help line (STR# 1019, line 3).
export async function loadSetupArt() {
  const strings = name => fetch(enc(`${STR}/${name}.json`)).then(r => r.json()).then(s => s.decoded);
  const box = n => Promise.all([1000, 1001].map(id => image(`${COMMON}/${n}.PICR/PICT/${id}.png`)));
  const [bg, overlay, color, robot, name, ok, cancel, smart, timed, blips, lines] = await Promise.all([
    image(`${QUILT}/New Game Options.PICR/PICT/1000.png`, false),
    image(`${COMMON}/NewGameOverlay.PICR/PICT/1000 pressed home.PICT.png`),
    image(`${QUILT}/PlayerColorButton.PICR/PICT/1000.png`), image(`${QUILT}/ColorRobotButton.PICR/PICT/1000.png`),
    group('Player Name Button.PICR', 1), group('OKButton.PICR', 2), group('CancelButton.PICR', 2),
    box('SmartEnemyCheckBox'), box('TimedPostCheckBox'), box('BlipsCheckBox'),
    strings('1019 Default Help Line Strings'),
  ]);
  return { bg, overlay, color, robot, name, ok, cancel, smart, timed, blips, helpLine: lines[2] };
}

// The sound and screen options (ShowOptions): its background, the speaker, the rings, Done (up,
// down) and each screen mode's monitor sheet.
export async function loadOptionsScreenArt() {
  const modes = Object.entries(SCREEN_SHEETS);
  const [bg, speaker, rings, done, ...screens] = await Promise.all([
    image(`${QUILT}/OptionsBackground.PICR/PICT/1000.png`, false),
    group('Speaker.PICR', 3), group('Sound Rings.PICR', 9), group('DoneButton.PICR', 2),
    ...modes.map(([, n]) => group(`${n}.PICR`, 7)),
  ]);
  return { bg, speaker, rings, done, screens: Object.fromEntries(modes.map(([m], i) => [m, screens[i]])) };
}
