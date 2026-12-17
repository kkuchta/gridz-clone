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
