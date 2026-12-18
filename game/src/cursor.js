// The Mac cursor over the game, as Gridz sets it (PowerGridGame::UpdateMacCursor @ 0x1003df90 every
// pass): CURS 2100, an invisible one, while HalfScene::CheckMouseState has the mouse in the 3D view,
// where the game draws its own 3D cursor; CURS 2050, the pointing hand, over a clickable Thing
// (CheckClickedThing's +0x34: a palette button, a menu button, a summary sign); CURS 2000, the
// arrow, anywhere else. The loading picture shows acur 6501's spinning wait cursor (CURS
// 6520-6527). Dialogs use the arrow (UseArrowCursor). The captures (selection-3, menus-2) show the
// same. Each is drawn at the game's pixel size, so it scales with the screen.
import { enc } from './assets.js';

const DIR = '../original/resources/Gridz f/GridzTM/CURS';
// [files, hot spot h, v] from each CURS's last 4 bytes.
/** @type {Record<string, [string[], number, number]>} */
const SHAPES = { arrow: [['2000 Arrow.png'], 1, 1], hand: [['2050.png'], 6, 1],
  wait: [[6520, 6521, 6522, 6523, 6524, 6525, 6526, 6527].map(n => `${n}.png`), 7, 7] };

export class MacCursor {
  /** @param {HTMLElement} el the element whose CSS cursor shows it */
  constructor(el) { this.el = el; this.images = {}; this.scale = 1; this.css = {}; this.shown = ''; this.ready = this.load(); }
  async load() {
    await Promise.all(Object.entries(SHAPES).map(async ([name, [files]]) => {
      this.images[name] = await Promise.all(files.map(f => new Promise((resolve, reject) => {
        const i = new Image(); i.onload = () => resolve(i); i.onerror = reject; i.src = enc(`${DIR}/${f}`);
      })));
    }));
    this.build();
  }
  // Rebuild the CSS cursors for `scale` CSS pixels per game pixel (browsers cap cursors at 128).
  setScale(scale) { this.scale = Math.max(1, Math.min(4, Math.round(scale))); if (Object.keys(this.images).length) this.build(); }
  build() {
    const k = this.scale;
    for (const [name, frames] of Object.entries(this.images)) {
      const [, h, v] = SHAPES[name];
      this.css[name] = frames.map(img => {
        const c = document.createElement('canvas'); c.width = img.width * k; c.height = img.height * k;
        const x = c.getContext('2d'); x.imageSmoothingEnabled = false; x.drawImage(img, 0, 0, c.width, c.height);
        return `url(${c.toDataURL()}) ${h * k} ${v * k}, ${name === 'hand' ? 'pointer' : name === 'wait' ? 'wait' : 'default'}`;
      });
    }
    this.shown = '';
  }
  /** @param {'arrow' | 'hand' | 'wait' | 'none'} name @param {number} [ticks] the clock, for the wait cursor's spin */
  show(name, ticks = 0) {
    const frames = this.css[name];
    // acur 6501 steps one frame per SpinCursor call; every 8 ticks is assumed, not measured.
    const css = name === 'none' ? 'none' : frames ? frames[Math.floor(ticks / 8) % frames.length] : 'default';
    if (css !== this.shown) { this.el.style.cursor = css; this.shown = css; }
  }
}
