// The main menu (PowerGridGame::ShowChoices @ 0x10037400, Game Control Stbl 1002). Front end only:
// nothing on it reaches the simulation except the choice it ends with.
//
// MakeButton puts each button's top-left at its window point (positioning mode 0); each loops its
// control's Alst 1000 from when the menu shows, one frame per step:
//   Options (-2, 0x5f), 10 frames of 10 ticks; Help (0x1a, 0x28), 15 of 5;
//   New Game (0x127, 0x7a), Saved Game (0x18e, 0x91), Custom Level (0x177, 0xf3), one frame each;
//   NetPlay (0xe, 0xfa), frames 0-11 then back down to 1, 5 ticks each;
//   Quit (0x1da, 0x12d), frames 0-12, 12 again, then down to 1, 5 ticks each.
// MakeTextLine centres the ring labels (STR# 1021) on (0x15e, 0x75), (0x1bd, 0x8b) and
// (0x19f, 0x14b); MakeHelpLine sets the help line's bottom-left at (0x32, 0x1c4).
const up = n => Array.from({ length: n }, (_, i) => i);
const BUTTONS = [
  { name: 'options', at: [-2, 0x5f], art: 'options', steps: up(10), ticks: 10 },
  { name: 'help', at: [0x1a, 0x28], art: 'help', steps: up(15), ticks: 5 },
  { name: 'new', at: [0x127, 0x7a], art: 'newGame', steps: [0], ticks: 5 },
  { name: 'saved', at: [0x18e, 0x91], art: 'saved', steps: [0], ticks: 5 },
  { name: 'custom', at: [0x177, 0xf3], art: 'custom', steps: [0], ticks: 5 },
  { name: 'net', at: [0xe, 0xfa], art: 'net', steps: [...up(12), ...up(11).reverse().slice(0, 10)], ticks: 5 },
  { name: 'quit', at: [0x1da, 0x12d], art: 'quit', steps: [...up(13), ...up(13).reverse().slice(0, 12)], ticks: 5 },
];
export const LABELS = [[0x15e, 0x75], [0x1bd, 0x8b], [0x19f, 0x14b]];
export const HELP_AT = [0x32, 0x1c4];

export class MainMenu {
  constructor() { this.ticks = 0; this.pressed = null; }
  advance(dt) { this.ticks += dt; }
  // Each visible button with its current picture.
  sprites(art) {
    return BUTTONS.map(b => {
      const k = b.steps[Math.floor(this.ticks / b.ticks) % b.steps.length];
      const img = art[b.art][Math.min(k, art[b.art].length - 1)];
      const [cx, cy] = img.crop ?? [0, 0];
      return { name: b.name, img, x: b.at[0] + cx, y: b.at[1] + cy };
    });
  }
  // The button under a window point, by its picture's opaque pixels, topmost first.
  hit(art, [h, v]) {
    for (const s of this.sprites(art).reverse()) {
      const x = h - s.x, y = v - s.y;
      if (x < 0 || y < 0 || x >= s.img.width || y >= s.img.height) continue;
      if (s.img.getContext('2d').getImageData(x, y, 1, 1).data[3]) return s.name;
    }
    return null;
  }
}

// The player-setup screen (PowerGridGame::ShowNewGameOptions @ 0x1003e920), after New Game.
// Window points are top-left corners (positioning mode 0) unless noted:
//   NewGameOverlay.PICR (292, 11), the wire to the option boxes (floats at PTR_DAT_100ab1c4+0x188);
//   colour button (0x23, 0xa2) and its robot (+0x3d, -3), both drawn in the player's colour;
//   texture display (0xd9, 0xb8), the first tile texture; name button (0x209, 0xfe);
//   the name, Geneva 18 bold yellow centred on (0x17d, 0x107); Cancel (0x1c1, 0x17f) and
//   OK (0x211, 0x17f); Smarter Enemies (0x18a, 0x38), Timed Nodes (0x16e, 0x4d) and Hacker
//   Blips (0x152, 0x62); the help line's bottom-left at (0x32, 0x17b).
// The colour button and its robot (command 0x332, NextPlayerColorForButton) step the look; the
// texture display's Next Texture button (0x351) steps the texture; the name button (0x334,
// ChangePlayerName) asks for a new name and keeps the old one when the answer is empty.
// Smarter Enemies picks AI type 3 instead of 2 (PowerGridGame +0xa60, commands 0xa2d/0xa2e) and
// Timed Nodes calls Board::SetTimedPosts and Hacker Blips PostSprite::SetPostBlipState.
export const SETUP = {
  overlay: [292, 11],
  color: [0x23, 0xa2], robot: [0x23 + 0x3d, 0xa2 - 3], texture: [0xd5 + 4, 0xb4 + 4], name: [0x209, 0xfe],
  nameText: [0x17d, 0x107], cancel: [0x1e9 - 0x28, 0x17f], ok: [0x1e9 + 0x28, 0x17f],
  smart: [0x18a, 0x38], timed: [0x16e, 0x4d], blips: [0x152, 0x62], help: [0x32, 0x17b],
};
const SETUP_BUTTONS = ['ok', 'cancel', 'smart', 'timed', 'blips', 'name', 'color', 'robot', 'texture'];
const LOOK_COUNT = 10, TEXTURE_COUNT = 11; // STR# 2000 (six strings a look) and STR# 1900

export class SetupScreen {
  constructor(name = 'Player') {
    this.name = name; this.look = 0; this.texture = 0;
    this.smart = false; this.timed = false; this.blips = false; this.pressed = null;
  }
  // The game options OK starts the first level with.
  options() { return { aiType: this.smart ? 3 : 2, timedPosts: this.timed, blips: this.blips, look: this.look, texture: this.texture }; }
  // The button whose picture covers a window point (by its bounds).
  hit(art, [h, v]) {
    return SETUP_BUTTONS.find(b => {
      const img = b === 'texture' ? { width: 41, height: 41 } : Array.isArray(art[b]) ? art[b][0] : art[b];
      const [x, y] = b === 'texture' ? [0xd5, 0xb4] : SETUP[b];
      return h >= x && v >= y && h < x + img.width && v < y + img.height;
    }) ?? null;
  }
  // A box toggles on release over it; the colour and texture step; OK, Cancel and the name button
  // return their name.
  release(art, point) {
    const b = this.pressed; this.pressed = null;
    if (!b || this.hit(art, point) !== b) return null;
    if (b === 'smart' || b === 'timed' || b === 'blips') { this[b] = !this[b]; return null; }
    if (b === 'color' || b === 'robot') { this.look = (this.look + 1) % LOOK_COUNT; return null; }
    if (b === 'texture') { this.texture = (this.texture + 1) % TEXTURE_COUNT; return null; }
    return b;
  }
}

// The sound and screen options (PowerGridGame::ShowOptions @ 0x10031bd0), from the main menu's
// Options. OptionsBackground.PICR, then three controls; the arrow keys do nothing here.
// - The screen size button (MakeScreenSizeButton, ScreenSize Button Control) is a 3D sprite at
//   world (13, 0, 4) seen from the stationary camera, the title's. Each list loops one sheet's
//   frames 0 1 2 1 0 3 4 3 at 5 ticks a step: Stbl 1000-1004 show ScreenHuge, Large, Med, Small
//   and Tiny (screen modes 6, 5, 4, 3, 2). A click (state 0x579, then 0x57b on release over it)
//   calls method 0x1a7 with the next mode: 4 -> 6 -> 5 -> 4, and from 3 or 2 to 2 and 6. The
//   clone keeps the choice but draws at 640 x 480 whatever it is.
// - The speaker (MakeFXLevelButton, Sound Button Control) loops Speaker.PICR frames 0 1 2 1, with
//   its right edge on x 265 and centred on y 320 (positioning mode 0x10). Its click passes method
//   0x1ac to the rings (Sound Rings Control), whose state 0x34c steps the effect level 0-8 and
//   plays its list, left edge on x 265 and centred on y 320 (mode 0x12). Level k shows Alst
//   1000 + (k + 1) mod 9. Method 0x1ac sets SoundSystem's effect volume to k · 32 / 256 and
//   plays sound 0x697d at it; MakeFXLevelButton steps the rings to the current level silently.
// - Done (MakeDoneButton, 0x22b, 0x17a) shows frame 1 while pressed; its command 0x329 returns
//   to the main menu.
const RING_FRAMES = [[7, 8], [1], [0, 1], [0, 2], [3, 2], [3, 4], [5, 4], [5, 6], [7, 6]]; // Alst 1000-1008
const SCREEN_NEXT = { 4: 6, 6: 5, 5: 4, 3: 2, 2: 6 };
export const SCREEN_SHEETS = { 6: 'ScreenHuge', 5: 'ScreenLarge', 4: 'ScreenMed', 3: 'ScreenSmall', 2: 'ScreenTiny' };
const SCREEN_FRAMES = [0, 1, 2, 1, 0, 3, 4, 3], SPEAKER_FRAMES = [0, 1, 2, 1];
export const OPTIONS_AT = { fx: [265, 320], done: [0x22b, 0x17a], monitor: [13, 0, 4] };

export class OptionsScreen {
  constructor(level = 4, screenMode = 4) {
    this.ticks = 0; this.level = level; this.screenMode = screenMode;
    this.ringsFrom = 0; this.screenFrom = 0; this.pressed = null;
  }
  advance(dt) { this.ticks += dt; }
  frameOf(list, from) { return list[Math.floor((this.ticks - from) / 5) % list.length]; }
  speakerFrame() { return this.frameOf(SPEAKER_FRAMES, 0); }
  ringFrame() { return this.frameOf(RING_FRAMES[(this.level + 1) % 9], this.ringsFrom); }
  screenFrame() { return this.frameOf(SCREEN_FRAMES, this.screenFrom); }
  // Each control's picture and top-left, scale and the sprite's own pixels for hit testing.
  // `monitor` is the monitor's projected { left, top, k } from the renderer.
  sprites(oart, monitor) {
    const sp = oart.speaker[this.speakerFrame()], ring = oart.rings[this.ringFrame()];
    const [fx, fy] = OPTIONS_AT.fx;
    const mon = oart.screens[this.screenMode][this.screenFrame()];
    return [
      { name: 'speaker', img: sp, x: fx - sp.width, y: fy - (sp.height >> 1), k: 1 },
      { name: 'rings', img: ring, x: fx, y: fy - (ring.height >> 1), k: 1 },
      { name: 'monitor', img: mon, x: monitor.left, y: monitor.top, k: monitor.k },
      { name: 'done', img: oart.done[this.pressed === 'done' ? 1 : 0], x: OPTIONS_AT.done[0], y: OPTIONS_AT.done[1], k: 1 },
    ];
  }
  hit(oart, monitor, [h, v]) {
    for (const s of this.sprites(oart, monitor).reverse()) {
      if (s.name === 'rings') continue;
      const x = Math.floor((h - s.x) / s.k), y = Math.floor((v - s.y) / s.k);
      if (x < 0 || y < 0 || x >= s.img.width || y >= s.img.height) continue;
      if (s.img.getContext('2d').getImageData(x, y, 1, 1).data[3]) return s.name;
    }
    return null;
  }
  // A release over the pressed control acts: 'level' and 'screen' report a changed setting and
  // 'done' leaves.
  release(oart, monitor, point) {
    const b = this.pressed; this.pressed = null;
    if (!b || this.hit(oart, monitor, point) !== b) return null;
    if (b === 'speaker') { this.level = (this.level + 1) % 9; this.ringsFrom = this.ticks; return 'level'; }
    if (b === 'monitor') { this.screenMode = SCREEN_NEXT[this.screenMode] ?? 4; this.screenFrom = this.ticks; return 'screen'; }
    return b;
  }
}
