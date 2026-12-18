// The Mac OS menu bar above the game window, cut from the captures (game/tools/extract-menubar.py):
// the bar with its clock, and Gridz's menus (SetUpMenus @ 0x1000fb20): Apple 128, File 129,
// Edit 130 and Controls 133, plus the system's Help menu. A menu is blue while the game runs in real
// time and the Mac OS's grey while real-time mode is off (paused), as menus-2 shows. MenuSelect
// holds the event loop while a menu is down, so the caller runs no passes then and the next one
// catches up the ticks. A release on an enabled item calls hooks.choose(menu, item); the caller
// decides what it does (HandleMenu), and a system Help item does nothing.
import { ROOT, enc } from './assets.js';

const BAR_H = 20;
const MENUS = ['apple', 'file', 'edit', 'controls', 'help'];

const picture = src => new Promise((resolve, reject) => {
  const i = new Image(); i.onload = () => resolve(i); i.onerror = reject; i.src = src;
});

export async function loadMenuBarArt() {
  const layout = await fetch('src/menubar.json').then(r => r.json());
  const [bar, paused, clock, check, checkHl] = await Promise.all([picture('assets/menubar.png'),
    picture(enc(`${ROOT}/Graphics/Common/GamePaused.PICR/PICT/1000 Untitled.png`)),
    fetch('src/clock.json').then(r => r.json()), picture('assets/menus/check.png'), picture('assets/menus/check-hl.png')]);
  const menus = {};
  await Promise.all(MENUS.map(async name => {
    const style = {};
    for (const s of ['blue', 'grey']) {
      const [title, body, hl] = await Promise.all([`${name}-title-${s}`, `${name}-${s}`, `${name}-${s}-hl`].map(f => picture(`assets/menus/${f}.png`)));
      style[s] = { title, body, hl };
    }
    menus[name] = { ...layout.menus[name], ...style };
  }));
  return { bar, paused, clock, check, checkHl, menus };
}

// ShowPausedMessage: GamePaused.PICR centred in the game window, every pass while paused.
export function drawPaused(ctx, art) {
  ctx.drawImage(art.paused, (ctx.canvas.width - art.paused.width) >> 1, (ctx.canvas.height - art.paused.height) >> 1);
}

// The bar across a wider screen (screen-mode5-1, screen-mode6-2): the menu titles stay at the left,
// and the right end (the clock, the Control Strip's divider, the Gridz application menu and the
// rounded corner) moves right by the extra width, with plain bar between. Every pixel but the clock
// matches both captures.
const BAR_SPLIT = 400;
function wideBar(bar, w) {
  const c = document.createElement('canvas');
  c.width = w; c.height = bar.height;
  const x = c.getContext('2d'), dx = w - bar.width;
  x.drawImage(bar, 0, 0, BAR_SPLIT, bar.height, 0, 0, BAR_SPLIT, bar.height);
  x.drawImage(bar, BAR_SPLIT, 0, 1, bar.height, BAR_SPLIT, 0, dx, bar.height);
  x.drawImage(bar, BAR_SPLIT, 0, bar.width - BAR_SPLIT, bar.height, BAR_SPLIT + dx, 0, bar.width - BAR_SPLIT, bar.height);
  return c;
}

export class MenuBar {
  /** @param {HTMLCanvasElement} canvas as wide as the screen, over its top, tall enough for the Edit menu
   *  @param {{ grey: () => boolean, marked: () => boolean, choose: (menu: string, item: string) => void, overBar?: (ctx: CanvasRenderingContext2D) => void }} hooks
   *  overBar draws what the game puts over the bar, under any open menu */
  constructor(art, canvas, hooks) {
    this.art = art; this.canvas = canvas; this.ctx = canvas.getContext('2d'); this.hooks = hooks;
    this.open = null; this.item = null; this.pressedAt = 0; this.clockText = ''; this.clockImage = null;
    const grab = (type, f) => addEventListener(type, e => { if (f(e, this.point(e))) { e.stopPropagation(); e.preventDefault(); } }, true);
    grab('mousedown', (e, [x, y]) => {
      const title = y >= 0 && y < BAR_H ? this.titleAt(x) : null;
      if (this.open) {
        this.item = this.hit(x, y);
        if (title) this.open = title;
        else if (!this.item) this.close();
        this.pressedAt = performance.now();
        return true;
      }
      if (e.button === 0 && title) { this.open = title; this.item = null; this.pressedAt = performance.now(); return true; }
      return y >= 0 && y < BAR_H && x >= 0 && x < this.canvas.width;
    });
    grab('mousemove', (e, [x, y]) => {
      if (!this.open) return false;
      // Dragging across the bar moves to the menu under the mouse (MenuSelect).
      const title = y >= 0 && y < BAR_H && (e.buttons & 1) ? this.titleAt(x) : null;
      if (title) this.open = title;
      this.item = this.hit(x, y);
      return true;
    });
    grab('mouseup', (e, [x, y]) => {
      if (!this.open) return false;
      const menu = this.open, item = this.hit(x, y);
      // A quick click on a title leaves its menu down until the next click (Mac OS 8's sticky menus).
      if (item) { this.close(); hooks.choose(menu, item); }
      else if (performance.now() - this.pressedAt > 500 || this.titleAt(x) !== menu || y >= BAR_H) this.close();
      this.pressedAt = 0;
      return true;
    });
  }

  close() { this.open = null; this.item = null; }

  point(e) {
    const r = this.canvas.getBoundingClientRect(), k = this.canvas.width / r.width;
    return [(e.clientX - r.left) * k, (e.clientY - r.top) * k];
  }

  titleAt(x) { return MENUS.find(n => x >= this.art.menus[n].title[0] && x < this.art.menus[n].title[1]) ?? null; }

  // The enabled item under a point in the open menu, or null (AdjustMenus' enabling is fixed).
  hit(x, y) {
    const m = this.open && this.art.menus[this.open];
    if (!m || x < m.box[0] + 2 || x >= m.box[2] - 2) return null;
    return m.items.find(i => i.enabled && y >= i.top && y < i.bottom)?.name ?? null;
  }

  // The clock box shows the time as "h:mm AM", right-aligned at x 542 on a 640-wide screen, and as
  // much further right as the screen is wider (the Date & Time control strip's 12-hour format in the
  // captures).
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
    const w = this.canvas.width;
    ctx.clearRect(0, 0, w, this.canvas.height);
    if (this.wide?.width !== w) this.wide = w === art.bar.width ? art.bar : wideBar(art.bar, w);
    ctx.drawImage(this.wide, 0, 0);
    const c = this.clock();
    ctx.putImageData(c.img, c.x + w - art.bar.width, c.y);
    this.hooks.overBar?.(ctx);
    if (!this.open) return;
    const m = art.menus[this.open], s = m[this.hooks.grey() ? 'grey' : 'blue'], [l, t] = m.box;
    ctx.drawImage(s.title, m.title[0], 0);
    ctx.drawImage(s.body, l, t);
    const item = m.items.find(i => i.name === this.item);
    if (item) ctx.drawImage(s.hl, 0, item.top - t, s.hl.width, item.bottom - item.top, l, item.top, s.hl.width, item.bottom - item.top);
    // HandleMenu's ✓ (mark 0x12) on Pause, which only the Pause item sets and clears.
    if (this.open === 'file' && this.hooks.marked()) ctx.drawImage(this.item === 'pause' ? art.checkHl : art.check, l, 21);
  }
}
// Tall enough for the Edit menu, the longest (rows 19-130).
export const MENU_BAR_CANVAS = { w: 640, h: 131 };

// Game::AboutGame: the About dialog, DLOG 2002 (a dBoxProc box at screen rect 57,165,405,469) with
// DITL 2002's items. ModalDialog holds the event loop until OK, Return or Enter, so the caller
// runs no passes meanwhile. ^0 is vers 1's short string; the game counts as registered, with no
// name, so ^1-^3 are empty. The frame and the text are drawn in the Platinum look, not cut from a
// capture.
const ABOUT = { top: 57, left: 165, w: 304, h: 348, ok: [318, 120, 338, 188] };
/** @type {[number[], string[]][]} */
const ABOUT_TEXT = [
  [[244, 100, 292, 264], ['Copyright © 1997 - 2001 ', 'Green Dragon Creations, Inc.', 'www.greendragon.com']],
  [[152, 12, 164, 60], ['1.5.1']],
  [[173, 12, 194, 104], ['Registered to:']],
];
export async function loadAboutArt() {
  const dir = '../original/resources/Gridz f/GridzTM/PICT';
  const [pict, logo] = await Promise.all(['1000 Try 1.png', '1001 GDC Logo.png'].map(f => picture(enc(`${dir}/${f}`))));
  return { pict, logo };
}
export class AboutDialog {
  constructor(art) { this.art = art; this.pressed = false; }
  // The point in dialog coordinates from a game-window point (the window starts at screen row 20).
  local([x, y]) { return [x - ABOUT.left, y + BAR_H - ABOUT.top]; }
  onOk(p) { const [x, y] = this.local(p), [t, l, b, r] = ABOUT.ok; return x >= l && x < r && y >= t && y < b; }
  press(p) { this.pressed = this.onOk(p); }
  // True when the release closes the dialog (TrackControl: released on the button it went down on).
  release(p) { const hit = this.pressed && this.onOk(p); this.pressed = false; return hit; }
  draw(ctx) {
    ctx.save();
    ctx.translate(ABOUT.left, ABOUT.top - BAR_H);
    ctx.fillStyle = '#000'; ctx.fillRect(0, 0, ABOUT.w, ABOUT.h);
    ctx.fillStyle = '#fff'; ctx.fillRect(1, 1, ABOUT.w - 2, ABOUT.h - 2);
    ctx.fillStyle = '#ddd'; ctx.fillRect(2, 2, ABOUT.w - 3, ABOUT.h - 3);
    ctx.fillStyle = '#888'; ctx.fillRect(ABOUT.w - 2, 2, 1, ABOUT.h - 3); ctx.fillRect(2, ABOUT.h - 2, ABOUT.w - 3, 1);
    ctx.drawImage(this.art.pict, 64, 3);
    ctx.drawImage(this.art.logo, 32, 236);
    ctx.fillStyle = '#000'; ctx.font = '12px Charcoal, Chicago, Geneva, Verdana, sans-serif'; ctx.textBaseline = 'alphabetic';
    for (const [[t, l], lines] of ABOUT_TEXT) lines.forEach((s, i) => ctx.fillText(s, l, t + 12 + 16 * i));
    // The default button: OK with its heavy ring.
    const [t, l, b, r] = ABOUT.ok;
    ctx.lineWidth = 3; ctx.strokeStyle = '#000';
    ctx.beginPath(); ctx.roundRect(l - 3.5, t - 3.5, r - l + 7, b - t + 7, 7); ctx.stroke();
    ctx.lineWidth = 1; ctx.fillStyle = this.pressed ? '#555' : '#eee';
    ctx.beginPath(); ctx.roundRect(l + 0.5, t + 0.5, r - l - 1, b - t - 1, 4); ctx.fill(); ctx.stroke();
    ctx.fillStyle = this.pressed ? '#fff' : '#000'; ctx.textAlign = 'center';
    ctx.fillText('OK', (l + r) / 2, t + 14);
    ctx.restore();
  }
}
