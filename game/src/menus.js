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
  constructor() {
    this.ticks = 0; this.pressed = null;
    /** @type {string | null} the control under the mouse, for the help line */
    this.hover = null;
  }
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
// CheckHelpLine @ 0x1003f1b0, after each pass's render: over a clickable Thing (CheckClickedThing's
// +0x34) the help line shows that Thing's help string from the screen's STR# (1100 + the
// MakeHelpLine argument), else the screen's default from STR# 1019. Each control's line, by the
// strings' text: main menu STR# 1101, setup 1103, Custom Level 1102, Saved Game 1105. The robot
// beside the colour button takes the colour button's line (inferred: it does the same thing).
export const HOVER_HELP = {
  menu: { options: 3, help: 4, new: 5, saved: 6, custom: 7, net: 8, quit: 9 },
  setup: { ok: 1, cancel: 2, name: 3, color: 4, robot: 4, texture: 9, timed: 14, blips: 15, smart: 19 },
  custom: { ok: 1, cancel: 2, board: 3, color: 4, robot: 4, enemies: 5, more: 6, less: 7, textureButton: 9, timed: 14, blips: 15, smart: 19 },
  saved: { ok: 1, cancel: 2, up: 3, down: 4 },
};
/** The help line for a screen: the hovered control's string, else the default. */
export const helpLine = (screen, kind, strings, fallback) => {
  const n = HOVER_HELP[kind][screen.hover];
  return n ? strings[n - 1] ?? '' : fallback;
};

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
    /** @type {string | null} the control under the mouse, for the help line */
    this.hover = null;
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

// Help (PowerGridGame::ShowMainHelp @ 0x10038fb0 and ShowHelp @ 0x100367a0; Game Control Stbl
// 1009 for the hub and 1007 for the pages). Window points are top-left corners (mode 0).
// The hub: Help Background2.PICR; Basics (0x132, 0x2a), Commands (0xcb, 0x89), Tool Tech
// (0xa3, 0xa8) and NetGridz (0x8d, 0xc9), the red balls SubHelpButton1-4; their labels at
// (0xec, 0x2f), (0x99, 0x8e), (0x35, 0xb0) and (0x5b, 0xd1); WhatPackets (0x1a5, 0xad), the
// "ToolBots" letters; WhoseIdea (0xa6, 0x141), the "Credits" letters; Done (0x1b2, 0x166).
// Stbl 1009 maps Basics' 0x3b7 to the tutorial (method 0x227, STR# 1066) and WhatPackets'
// 0x3b8 to the robot pages (STR# 1067). Commands, Tool Tech and NetGridz send 0x3bb-0x3bd, which
// no record in 1009 takes, so they do nothing. WhoseIdea's 0x3b9 shows the credits (method
// 0x197, ShowCredits @ 0x1003e250, Stbl 1011): Credits2.PICR centred, the title sound set and
// its roar, and STR# 1020's lines (CREDIT_LINES), where any click (Game::DoClick's 0x321) goes
// back to the hub. Done (0x329) goes back to the main menu.
// A page: STR# set's string `page` names its background, drawn centred on (320, 230). Next
// (0x32d, method 0x1ae) and Prev (0x32e, 0x1af) step the page and Done (0x329, 0x198) returns to
// the hub, which starts again at page 1. Next is disabled (state 0x57c, command 0) on the set's
// last page and Prev on its first, so Next on the last page does nothing.
// The tutorial's controls are MakeNavigationCompass's: CompassBase.PICR (245, 369), Help Done
// Button (303, 421), Help Next Arrow (347, 391) with "next" at (0x193, 400) and Help Prev Arrow
// (245, 390) with "previous" at (0xbf, 399). ShowExtraTutorialStuff then adds the page's text:
// GetTextFromResource puts each string of an STR# one line, 14 rows apart, from a point.
export const HELP_HUB = {
  buttons: [
    { name: 'basics', at: [0x132, 0x2a], art: 'sub1', set: 1066 },
    { name: 'commands', at: [0xcb, 0x89], art: 'sub2' },
    { name: 'tooltech', at: [0xa3, 0xa8], art: 'sub3' },
    { name: 'netgridz', at: [0x8d, 0xc9], art: 'sub4' },
    { name: 'packets', at: [0x1a5, 0xad], art: 'packets', set: 1067 },
    { name: 'whose', at: [0xa6, 0x141], art: 'whose', view: 'credits' },
    { name: 'done', at: [0x1b2, 0x166], art: 'done' },
  ],
  labels: [['How To Play', 0xec, 0x2f], ['Controls', 0x99, 0x8e], ['Toolbot Technology', 0x35, 0xb0], ['NetGridz', 0x5b, 0xd1]],
};
export const HELP_COMPASS = {
  base: [245, 369], done: [303, 421], next: [347, 391], prev: [245, 390],
  labels: [['next', 0x193, 400], ['previous', 0xbf, 399]],
};
// ShowHelp's own controls, for every set but the tutorial: Help Next Button (408, 400), Help Prev
// Button (344, 400) and MakeDoneButton (0x236, 400).
export const HELP_BUTTONS = { next: [408, 400], prev: [344, 400], done: [0x236, 400] };
// ShowExtraTutorialStuff @ 0x100412d0: each tutorial page's lines, as [x, y, STR# id, mode].
export const TUTORIAL_TEXT = {
  1: [[0x3d, 0xa7, 1805, 0], [0xe7, 0xa3, 1833, 0], [0x1c5, 0xa3, 1834, 0], [0x67, 300, 1835, 0], [0x179, 0x119, 1836, 0]],
  2: [[0xb, 0x4b, 1800, 0], [0x138, 0xac, 1801, 0], [0x124, 0x116, 1802, 0]],
  3: [[0x93, 0x53, 1806, 0], [0x104, 0xa0, 1818, 0], [0x77, 0x119, 1819, 0]],
  4: [[0x46, 0x47, 1807, 0], [0x50, 0x7a, 1820, 0], [200, 0x9b, 1821, 0], [0x72, 0xc3, 1822, 0], [0x7c, 0xfe, 1823, 0], [0xe1, 0x132, 1824, 0]],
  5: [[0x6e, 0x5e, 1803, 0]],
  6: [[0x13c, 0x4b, 1808, 0], [0x8b, 0xa9, 1825, 0], [0xcc, 0xed, 1826, 0]],
  7: [[0x170, 0x3f, 1809, 0], [0x146, 0xf2, 1827, 0]],
  8: [[0xe0, 0x4a, 1810, 0], [0x82, 0x90, 1828, 0], [0xb4, 0xc9, 1829, 0]],
  9: [[100, 0x96, 1811, 0x11], [0x96, 0x96, 1812, 0x10]],
  10: [[100, 0x96, 1813, 0x11], [0x96, 0x96, 1814, 0x10]],
  11: [[100, 0x96, 1815, 0x11], [0x96, 0x96, 1816, 0x10]],
  12: [[0xdb, 0x47, 1817, 0], [0xdf, 0x139, 1830, 0]],
  13: [[0x1a3, 0x48, 1831, 0], [0x57, 0xa8, 1832, 0]],
  14: [[0x196, 0x56, 1837, 0], [0x196, 0x9a, 1845, 0], [0xfa, 0xef, 1846, 0], [0x8f, 0x128, 1847, 0]],
  15: [[0x1a9, 99, 1839, 0], [0x1a9, 0x8d, 1850, 0], [0x1cf, 0xde, 1851, 0], [0x1cf, 0xee, 1852, 0], [0x1ea, 0x103, 1853, 0], [300, 0x132, 1854, 0]],
  16: [[0x1a9, 99, 1839, 0], [0x1a9, 0x8d, 1860, 0], [0x1a9, 0xde, 1861, 0], [300, 0x132, 1854, 0]],
  17: [[0x97, 0x49, 1840, 0], [0x97, 0x58, 1855, 0], [0xf4, 0xc2, 1842, 0], [0xb9, 0x118, 1841, 0], [0xb9, 0x12f, 1856, 0], [0xb9, 0x148, 1857, 0]],
  18: [[0x7f, 0x79, 1843, 0], [0x7f, 0x8c, 1858, 0], [0x10a, 0xcd, 1859, 0]],
  19: [[0x6e, 0x89, 1844, 0], [0xf8, 300, 1862, 0]],
};
const TUTORIAL = 1066;
// ShowCredits' lines: [x, y, STR# 1020 index], each bottom-left on its point (mode 0x20) and
// coloured 0xcaca, 0xcaca and a blue the decompile does not show.
export const CREDIT_LINES = [
  ...[[0x52, 13], [0x60, 3], [0x6e, 4], [0x9a, 6], [0xa8, 7], [0xd9, 16]].map(([y, i]) => [0x17c, y, i]),
  ...Array.from({ length: 10 }, (_, k) => [0x17c, 0x108 + 14 * k, 18 + k]),
  ...Array.from({ length: 10 }, (_, k) => [0x1fe, 0x108 + 14 * k, 28 + k]),
];

export class HelpScreen {
  constructor() { this.view = 'hub'; this.set = 0; this.page = 1; this.pressed = null; }
  // `pages` is the open set's STR# list.
  canNext(pages) { return this.page < pages.length; }
  canPrev() { return this.page >= 2; }
  // Each control of the current view: name, picture frames (up, down, disabled) and top-left.
  controls(hart) {
    if (this.view === 'credits') return [];
    if (this.view === 'hub') return HELP_HUB.buttons.map(b => ({ name: b.name, frames: hart[b.art], at: b.at, disabled: false }));
    const pages = hart.sets[this.set];
    const nav = this.set === TUTORIAL
      ? { done: [hart.compassDone, HELP_COMPASS.done], next: [hart.nextArrow, HELP_COMPASS.next], prev: [hart.prevArrow, HELP_COMPASS.prev] }
      : { done: [hart.done, HELP_BUTTONS.done], next: [hart.nextButton, HELP_BUTTONS.next], prev: [hart.prevButton, HELP_BUTTONS.prev] };
    const enabled = { done: true, next: this.canNext(pages), prev: this.canPrev() };
    return ['done', 'next', 'prev'].map(n => ({ name: n, frames: nav[n][0], at: nav[n][1], disabled: !enabled[n] }));
  }
  // The picture each control shows now: frame 1 while pressed, 2 while disabled.
  frame(c) { return c.frames[c.disabled ? 2 : this.pressed === c.name ? 1 : 0] ?? c.frames[0]; }
  // The enabled control whose picture's rectangle holds a window point, last made first.
  hit(hart, [h, v]) {
    for (const c of this.controls(hart).reverse()) {
      const img = c.frames[0];
      if (!c.disabled && h >= c.at[0] && v >= c.at[1] && h < c.at[0] + img.width && v < c.at[1] + img.height) return c.name;
    }
    return null;
  }
  // A release over the pressed control acts. Returns 'menu' when Help closes.
  release(hart, point) {
    if (this.view === 'credits') { this.view = 'hub'; return null; }
    const b = this.pressed; this.pressed = null;
    if (!b || this.hit(hart, point) !== b) return null;
    if (this.view === 'hub') {
      if (b === 'done') return 'menu';
      const hub = HELP_HUB.buttons.find(x => x.name === b);
      if (hub?.set) { this.view = 'page'; this.set = hub.set; }
      if (hub?.view === 'credits') { this.view = 'credits'; return 'credits'; }
      return null;
    }
    if (b === 'next') this.page++;
    else if (b === 'prev') this.page--;
    else { this.view = 'hub'; this.page = 1; }
    return null;
  }
}

// The Custom Level screen (PowerGridGame::ShowGameOptions @ 0x10037de0), from the main menu's
// Custom Level. Game Options Background.PICR, then in ShowGameOptions' order:
// - Board size (MakeBoardSizeButton, BoardSize Button Control 2): a 3D sprite at world (28, 0, 4)
//   from the stationary camera, centred on its point (mode 0x11). Its lists loop GameSizeTiny2,
//   Small2 and Med2 (Graphics/Common, 5 ticks a frame) and GameSizeLarge and Huge (3 ticks).
//   A release on it steps 8 -> 16 -> 32 -> 64 -> 128 -> 8 (method 0x1a5). It starts on the
//   board size the last game used, 8 before any.
// - Colour button (399, 0xa2) and its robot (+0x3d, -3), as on the setup screen.
// - Tokens (MakeTokenButtons(0x31, 0xe9, 0x41, 0x5d)): More (0x31, 0xe9), Less (0x32, 0x146),
//   frame 1 while pressed, and the count in blue Geneva 12 bold centred on (0x3f, 0x12a). More
//   and ↑ add 1, Less and ↓ take 1 (10 with Option), within 0-180 (methods 0x1b6, 0x1b7);
//   CheckArrowKeys sends the arrows every pass they are down. The count is bank item 0.
// - Texture display (0x241, 0xb4), its picture at +4; the help line (STR# 1019 line 2: MakeHelpLine counts from 1).
// - Computer players (Enemy Count Control 2) at (240, 50): Digits32.PICR frame n, starting at 1;
//   a release steps 1 ... 9 -> 1 (method 0x1b4).
// - Cancel and OK as on the setup screen; GameOptionsOverlay.PICR (39, 46) and
//   ComputerPlayersLabel.PICR (302, 132).
// - Smarter Enemies (0x4a, 0x9c), Timed Nodes (0x29, 0x72) and Hacker Blips (0x45, 0x87), the
//   "R" boxes. They start unticked whatever the settings are; a click ticks or clears the box and
//   sets its option to match, so an untouched box keeps the option from the last game.
export const CUSTOM = {
  board: [28, 0, 4], color: [399, 0xa2], robot: [399 + 0x3d, 0xa2 - 3],
  more: [0x31, 0xe9], less: [0x31 + 1, 0xe9 + 0x5d], count: [0x31 + 0xe, 0xe9 + 0x41],
  textureButton: [0x241, 0xb4], texture: [0x241 + 4, 0xb4 + 4], enemies: [240, 50],
  cancel: [0x1e9 - 0x28, 0x17f], ok: [0x1e9 + 0x28, 0x17f], overlay: [39, 46], label: [302, 132],
  smart: [0x4a, 0x9c], timed: [0x29, 0x72], blips: [0x45, 0x87], help: [0x32, 0x1c4],
};
const BOARD_SIZES = [8, 16, 32, 64, 128];
const CUSTOM_BUTTONS = ['smart', 'timed', 'blips', 'ok', 'cancel', 'enemies', 'textureButton', 'more', 'less', 'robot', 'color', 'board'];

export class CustomLevelScreen {
  /** @param {{ boardSize?: number, tokens?: number, look?: number, texture?: number, aiType?: number, timedPosts?: boolean, blips?: boolean }} start */
  constructor({ boardSize = 8, tokens = 0, look = 0, texture = 0, aiType = 2, timedPosts = false, blips = false } = {}) {
    /** @type {string | null} the control under the mouse, for the help line */
    this.hover = null;
    this.ticks = 0; this.boardFrom = 0; this.pressed = null;
    this.boardSize = BOARD_SIZES.includes(boardSize) ? boardSize : 8;
    this.enemies = 1; this.tokens = tokens; this.look = look; this.texture = texture;
    this.settings = { aiType, timedPosts, blips };
    this.boxes = { smart: false, timed: false, blips: false };
  }
  advance(dt) { this.ticks += dt; }
  // The board size sheet's frame now: its list restarts when the size changes.
  boardFrame() { return Math.floor((this.ticks - this.boardFrom) / (this.boardSize >= 64 ? 3 : 5)) % 5; }
  addTokens(n) { this.tokens = Math.max(0, Math.min(180, this.tokens + n)); }
  // The game a press of OK starts.
  options() {
    return { custom: { boardSize: this.boardSize, enemies: this.enemies }, tokens: [this.tokens],
      ...this.settings, look: this.look, texture: this.texture };
  }
  // The control under a window point, by its picture's rectangle, topmost first. `board` is the
  // board size sprite's projected { left, top, w, h } from the renderer.
  hit(art, board, [h, v]) {
    return CUSTOM_BUTTONS.find(b => {
      let x, y, w, ht;
      if (b === 'board') ({ left: x, top: y, w, h: ht } = board);
      else if (b === 'textureButton') [x, y, w, ht] = [...CUSTOM[b], 41, 41];
      else { const img = [art[b]].flat()[0]; [x, y, w, ht] = [...CUSTOM[b], img.width, img.height]; }
      return h >= x && v >= y && h < x + w && v < y + ht;
    }) ?? null;
  }
  // A release over the pressed control acts; OK and Cancel return their name.
  release(art, board, point, option = false) {
    const b = this.pressed; this.pressed = null;
    if (!b || this.hit(art, board, point) !== b) return null;
    if (b in this.boxes) {
      const on = this.boxes[b] = !this.boxes[b];
      if (b === 'smart') this.settings.aiType = on ? 3 : 2;
      else this.settings[b === 'timed' ? 'timedPosts' : 'blips'] = on;
    } else if (b === 'board') {
      this.boardSize = BOARD_SIZES[(BOARD_SIZES.indexOf(this.boardSize) + 1) % 5]; this.boardFrom = this.ticks;
    } else if (b === 'enemies') this.enemies = this.enemies % 9 + 1;
    else if (b === 'more' || b === 'less') this.addTokens((b === 'more' ? 1 : -1) * (option ? 10 : 1));
    else if (b === 'color' || b === 'robot') this.look = (this.look + 1) % LOOK_COUNT;
    else if (b === 'textureButton') this.texture = (this.texture + 1) % TEXTURE_COUNT;
    else return b;
    return null;
  }
}

// The Saved Game screen (PowerGridGame::ShowLoadSavedGame @ 0x1003fc00): Load Game BG.PICR,
// the list (MakeSavedGameList(0x4b, 5): a ListController at window (75, 5) with bounds top 50,
// bottom 410 and lines 60 apart, so six lines: the column headings and five rows), OK and
// Cancel as on the setup screen, and the help line (STR# 1019 line 5) at (0x32, 0x1bc).
// - Headings (MakeColumnHeadings) on line 0, Geneva 9 bold underlined, yellow: "Color" centred
//   on the list's x, the rest from their left edges at +50, +150, +200, +250 and +375.
// - A row k (1-5) sits on v = 55 + 60k: a LittleBoomer.PICR in the save's colour centred on the
//   list's x, the player's name at +50 (13 rows higher), the level (+1), the tokens and the two
//   times (FillLineObjects' "%d/%d/%d  %d:%02d %s" and "%d/%d/%d %d:%02d %s"). Rows past the
//   list are hidden. No capture shows a filled row yet.
// - ListIndicator.PICR marks the selected row: right edge at the list's x - 20, centred on its
//   line (menus-1 31840: (8, 106), exact).
// - Selection (+0x92) and top row (+0x94): ↑ and ↓, read every 7 ticks (CheckScrollTime), and
//   the scroll buttons (0x254, 0x96) and (0x254, 0xee) step it; the buttons show frame 2,
//   disabled, at either end. Clicking a row does nothing (CheckMouseClick is empty).
// - OK (method 0x1ba) loads the selected save (CheckSavedGameList): bank item 0 = its tokens,
//   its robot choices, difficulty, timed posts and blips, then AnotherLevel resumes its level.
//   With no save it goes back to the main menu.
export const SAVED = {
  list: [75, 5], top: 50, spacing: 60, lines: 6, up: [0x254, 0x96], down: [0x254, 0xee],
  cancel: [0x1e9 - 0x28, 0x17f], ok: [0x1e9 + 0x28, 0x17f], help: [0x32, 0x1bc],
  columns: /** @type {[string, number, number][]} */ ([['Color', 0, 0x11], ['Player Name', 50, 0x10], ['Level', 150, 0x10], ['Tokens', 200, 0x10],
    ['Game Start Time', 250, 0x10], ['Last Game Time', 375, 0x10]]),
};
const SAVED_BUTTONS = ['ok', 'cancel', 'down', 'up'];

export class SavedGameScreen {
  /** @param {import('./saves.js').Save[]} saves */
  constructor(saves) {
    /** @type {string | null} the control under the mouse, for the help line */
    this.hover = null;
    this.saves = saves; this.selected = 0; this.topRow = 0; this.scrollTimer = 0; this.pressed = null;
  }
  canUp() { return this.selected >= 1; }
  canDown() { return this.selected < this.saves.length - 1; }
  // CheckScrolling @ 0x100927f0: keep the selection among the five rows shown.
  select(n) {
    const rows = SAVED.lines, k = n - this.topRow + 1;
    if (k < 1) this.topRow = n;
    else if (k >= rows) this.topRow = n - rows + 2;
    this.selected = n;
  }
  // ListController::PrivateChange @ 0x100924d0, once a pass.
  advance(dt, up, down) {
    this.scrollTimer -= dt;
    if (this.scrollTimer >= 1) return;
    this.scrollTimer = 7;
    let n = this.selected;
    if (up) n = Math.max(0, n - 1);
    if (down) n = Math.min(this.saves.length - 1, n + 1);
    this.select(n);
  }
  // The rows shown: [row number 1-5, save].
  rows() {
    const out = [];
    for (let k = 1; k < SAVED.lines; k++) { const s = this.saves[this.topRow + k - 1]; if (s) out.push([k, s]); }
    return out;
  }
  // The window row of line k.
  lineY(k) { return SAVED.list[1] + SAVED.top + k * SAVED.spacing; }
  enabled(b) { return b === 'up' ? this.canUp() : b === 'down' ? this.canDown() : true; }
  hit(art, [h, v]) {
    return SAVED_BUTTONS.find(b => {
      const img = art[b][0], [x, y] = SAVED[b];
      return this.enabled(b) && h >= x && v >= y && h < x + img.width && v < y + img.height;
    }) ?? null;
  }
  // A release over the pressed button acts; OK returns the selected save (or null when the list
  // is empty) and Cancel 'cancel'.
  release(art, point) {
    const b = this.pressed; this.pressed = null;
    if (!b || this.hit(art, point) !== b) return undefined;
    if (b === 'up') this.select(Math.max(0, this.selected - 1));
    else if (b === 'down') this.select(Math.min(this.saves.length - 1, this.selected + 1));
    else if (b === 'ok') return { ok: this.saves[this.selected] ?? null };
    else return { cancel: true };
    return undefined;
  }
}

// The name dialog (PowerGridGame::ChangePlayerName → DoEnterStringDialog @ 0x1008d490): the
// system's modal dialog DLOG 6001 with DITL 6001 and ParamText "Please enter your new name.".
// Mac OS 9 draws it, so the clone shows the empty dialog as menus-1 38629 caught it (its
// top-left at window (152, 166), with its frame and shadow) and types into it in Charcoal 12, fitted from 38895 and 39498.
// The field starts empty. Return or Enter is OK and Escape Cancel (MyFilter); OK returns the
// text and Cancel nothing. The rects are DITL 6001's, from the dialog's content at (157, 170).
export const NAME_DIALOG = {
  at: [152, 166], content: [157, 170], ok: [244, 81, 312, 101], cancel: [164, 81, 228, 101],
  field: [8, 43, 313, 59],
};
export class NameDialog {
  constructor() { this.text = ''; this.pressed = null; this.ticks = 0; }
  advance(dt) { this.ticks += dt; }
  // TextEdit's insertion point blinks with the caret time, 32 ticks on and 32 off.
  caretOn() { return Math.floor(this.ticks / 32) % 2 === 0; }
  hit([h, v]) {
    const [cx, cy] = NAME_DIALOG.content;
    return ['ok', 'cancel'].find(b => { const [l, t, r, bt] = NAME_DIALOG[b]; return h >= cx + l && v >= cy + t && h < cx + r && v < cy + bt; }) ?? null;
  }
  // A key: 'ok' or 'cancel' when it closes the dialog.
  key(e) {
    if (e.key === 'Enter') return 'ok';
    if (e.key === 'Escape' || (e.metaKey && e.key === '.')) return 'cancel';
    if (e.key === 'Backspace') this.text = this.text.slice(0, -1);
    else if (e.key.length === 1 && !e.metaKey && !e.ctrlKey && this.text.length < 255) this.text += e.key;
    this.ticks = 0;
    return null;
  }
  release(point) { const b = this.pressed; this.pressed = null; return b && this.hit(point) === b ? b : null; }
}
