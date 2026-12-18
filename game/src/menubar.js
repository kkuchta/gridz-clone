// The Mac OS menu bar above the game window, cut from the captures (game/tools/extract-menubar.py):
// the Apple, File, Edit, Controls and Help titles, the clock and the Gridz application menu.
// Only Gridz's File menu (MENU 129: Pause ⌘P, Quit ⌘Q) works. MenuSelect holds the event loop
// while a menu is down, so the caller runs no passes then and the next one catches up the ticks.
import { ROOT, enc } from './assets.js';

const BAR_H = 20;
// The File title's box, the menu's top left, and each item's rows, in screen pixels.
const TITLE = { left: 37, right: 72 }, MENU_X = 37, MENU_Y = 19, MENU_W = 109, MENU_H = 41;
const ITEMS = [{ name: 'pause', top: 21, bottom: 38 }, { name: 'quit', top: 40, bottom: 57 }];
// HandleMenu marks Pause with a check (mark 0x12) while the game is paused. No capture shows it,
// so this is drawn in the menu font's two-pixel strokes.
const CHECK = ['.......##', '......##.', '.....##..', '##..##...', '.####....', '..##.....'];
const CHECK_X = 44, CHECK_Y = 26;
export const PAUSED_W = 640, PAUSED_H = 460;

const picture = src => new Promise((resolve, reject) => {
  const i = new Image(); i.onload = () => resolve(i); i.onerror = reject; i.src = src;
});

export async function loadMenuBarArt() {
  const [bar, title, menu, pause, quit, paused, clock] = await Promise.all([
    picture('assets/menubar.png'), picture('assets/file-title.png'), picture('assets/file-menu.png'),
    picture('assets/file-menu-pause.png'), picture('assets/file-menu-quit.png'),
    picture(enc(`${ROOT}/Graphics/Common/GamePaused.PICR/PICT/1000 Untitled.png`)),
    fetch('src/clock.json').then(r => r.json())]);
  return { bar, title, menu: { none: menu, pause, quit }, paused, clock };
}

// ShowPausedMessage: GamePaused.PICR centred in the game window, every pass while paused.
export function drawPaused(ctx, art) {
  ctx.drawImage(art.paused, (PAUSED_W - art.paused.width) >> 1, (PAUSED_H - art.paused.height) >> 1);
}

export class MenuBar {
  /** @param {HTMLCanvasElement} canvas 640 x 60, over the top of the screen
   *  @param {{ isPaused: () => boolean, choose: (item: string) => void }} hooks */
  constructor(art, canvas, hooks) {
    this.art = art; this.canvas = canvas; this.ctx = canvas.getContext('2d'); this.hooks = hooks;
    this.open = false; this.item = null; this.pressedAt = 0; this.clockText = ''; this.clockImage = null;
    const grab = (type, f) => addEventListener(type, e => { if (f(e, this.point(e))) { e.stopPropagation(); e.preventDefault(); } }, true);
    grab('mousedown', (e, [x, y]) => {
      if (this.open) { this.item = this.hit(x, y); if (!this.item) this.close(); return true; }
      if (e.button === 0 && y >= 0 && y < BAR_H && x >= TITLE.left && x < TITLE.right) {
        this.open = true; this.item = null; this.pressedAt = performance.now(); return true;
      }
      return y >= 0 && y < BAR_H && x >= 0 && x < 640;
    });
    grab('mousemove', (e, [x, y]) => { if (!this.open) return false; this.item = this.hit(x, y); return true; });
    grab('mouseup', (e, [x, y]) => {
      if (!this.open) return false;
      const item = this.hit(x, y);
      // A quick click, or a release on the title, leaves the menu down until the next click.
      if (item) { this.close(); hooks.choose(item); }
      else if (performance.now() - this.pressedAt > 500 && !(y < BAR_H && x >= TITLE.left && x < TITLE.right)) this.close();
      this.pressedAt = 0;
      return true;
    });
  }

  close() { this.open = false; this.item = null; }

  point(e) {
    const r = this.canvas.getBoundingClientRect(), k = this.canvas.width / r.width;
    return [(e.clientX - r.left) * k, (e.clientY - r.top) * k];
  }

  hit(x, y) {
    if (x < MENU_X + 1 || x >= MENU_X + MENU_W - 2) return null;
    return ITEMS.find(i => y >= i.top && y < i.bottom)?.name ?? null;
  }

  // The clock box shows the time as "h:mm AM", right-aligned at x 542 (the Date & Time control
  // strip's 12-hour format in the captures).
  clock() {
    const d = new Date(), h = d.getHours();
    const text = `${h % 12 || 12}:${String(d.getMinutes()).padStart(2, '0')} ${h < 12 ? 'AM' : 'PM'}`;
    if (text === this.clockText) return this.clockImage;
    const { glyphs, advance, right, top } = this.art.clock;
    const width = [...text].reduce((s, c) => s + advance[c], 0);
    const img = new ImageData(width, 17);
    for (let i = 0; i < img.data.length; i += 4) img.data.set([216, 216, 216, 255], i);
    let x = 0;
    for (const c of text) {
      (glyphs[c] ?? []).forEach((row, r) => row.forEach((v, k) => {
        const i = 4 * (r * width + x + k); img.data[i] = img.data[i + 1] = img.data[i + 2] = v;
      }));
      x += advance[c];
    }
    this.clockText = text;
    return (this.clockImage = { img, x: right - width, y: top });
  }

  draw() {
    const ctx = this.ctx, art = this.art;
    ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
    ctx.drawImage(art.bar, 0, 0);
    const c = this.clock();
    ctx.putImageData(c.img, c.x, c.y);
    if (!this.open) return;
    ctx.drawImage(art.title, TITLE.left, 0);
    ctx.drawImage(art.menu[this.item ?? 'none'], MENU_X, MENU_Y);
    if (this.hooks.isPaused()) {
      ctx.fillStyle = this.item === 'pause' ? '#f8f8f8' : '#000';
      CHECK.forEach((row, r) => [...row].forEach((ch, k) => { if (ch === '#') ctx.fillRect(CHECK_X + k, CHECK_Y + r, 1, 1); }));
    }
  }
}
export const MENU_BAR_CANVAS = { w: 640, h: MENU_Y + MENU_H };
