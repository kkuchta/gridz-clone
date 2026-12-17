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
// Timed Nodes calls Board::SetTimedPosts. Hacker Blips (SetPostBlipState) is kept but not read yet.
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
