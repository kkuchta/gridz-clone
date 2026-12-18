// Controls → Set Custom Controls: DoCustomControlsDialog @ 0x10009c40 with DLOG/DITL 4000, cut from
// menus-2 (game/tools/extract-controls-dialog.py). ModalDialog holds the event loop, so the caller
// runs no passes while it is up. Each shown key field edits one entry of the control table
// (OpenCustomControlsDialog's SetKeyValue calls); the fields for 9, 0, B, R, N and space sit off the
// dialog. MyCCFilter @ 0x10009e80 turns every key-down into the focused field's key, Return
// included, and a modifier held alone (Command, Shift, Option, Control) into that modifier; a
// click on a field moves the focus. The field shows the key's name from the key-name list
// (GetKeyNamesID: STR# 13002 on the captured Mac). OK and Cancel close it; AnyBadValues accepts
// everything.
import { enc } from './assets.js';
import { MAC_KEY } from './keycodes.js';

const BAR_H = 20;
// DITL item -> control table index.
const ITEM_INDEX = { 6: 0, 7: 1, 8: 2, 9: 3, 10: 4, 11: 5, 12: 6, 13: 7, 20: 0xa, 21: 0xb, 22: 0xc, 26: 0xe };
const MODIFIERS = { 0x37: true, 0x38: true, 0x3a: true, 0x3b: true };

const picture = src => new Promise((resolve, reject) => {
  const i = new Image(); i.onload = () => resolve(i); i.onerror = reject; i.src = src;
});
export async function loadControlsDialogArt() {
  const [img, layout, names] = await Promise.all([picture('assets/controls-dialog.png'), fetch('src/controls-dialog.json').then(r => r.json()),
    fetch(enc('../original/resources/Gridz f/GridzTM/STR_/13002 Extended.json')).then(r => r.json()).then(j => j.decoded)]);
  return { img, layout, names };
}

export class ControlsDialog {
  // `table` is a copy of the saved control table, which the dialog edits.
  /** @param {number[]} [menuBox] the Controls menu's box, which menus-2 shows left white under it
   *  @param {number[]} [shift] how far the dialog moves on a screen larger than 640 x 480: the Dialog
   *  Manager shows it centred (menus-2 has it at (141, 71), not at its DLOG rect's (337, 159)), so by
   *  half the extra width and height */
  constructor(art, table, menuBox, shift = [0, 0]) {
    this.art = art; this.table = table; this.pressed = null; this.menuBox = menuBox; this.shift = shift;
    // The Dialog Manager focuses the first edit field. Its text shows unselected until a key sets
    // it (menus-2 13500); MyCCFilter then selects it (SelectDialogItemText 0-0x7fff).
    this.focus = 6; this.selected = false;
  }
  // A game-window point in the dialog's content coordinates (h, v).
  local([x, y]) { const [cx, cy] = this.art.layout.content, [sx, sy] = this.shift; return [x - sx - cx, y - sy + BAR_H - cy]; }
  itemAt(p) {
    const [h, v] = this.local(p), L = this.art.layout, inside = ([t, l, b, r]) => h >= l && h < r && v >= t && v < b;
    if (inside(L.ok)) return 'ok';
    if (inside(L.cancel)) return 'cancel';
    // TextEdit takes clicks a few pixels round the text box.
    return Object.keys(L.fields).map(Number).find(i => { const [t, l, b, r] = L.fields[i]; return inside([t - 3, l - 3, b + 3, r + 3]); }) ?? null;
  }
  press(p) {
    const it = this.itemAt(p);
    if (typeof it === 'number') { this.focus = it; this.selected = false; }
    else this.pressed = it;
  }
  // 'ok' or 'cancel' when the release closes the dialog (TrackControl).
  release(p) { const b = this.pressed; this.pressed = null; return b && this.itemAt(p) === b ? b : null; }
  // A key-down (auto-repeats go to TextEdit and are not handled here).
  key(e) {
    const code = MAC_KEY[e.code];
    if (code === undefined || e.repeat || code === 0x39) return; // Caps Lock sends no key-down
    if (e.metaKey && !MODIFIERS[code]) return; // the browser keeps Command keys
    this.table[ITEM_INDEX[this.focus]] = code; this.selected = true;
  }

  draw(ctx) {
    const { img, layout: L } = this.art, [ax, ay] = L.at, [cx, cy] = L.content;
    // The menu's saved bits go back over the window as white, and the game redraws only after
    // the dialog (menus-2 13500).
    if (this.menuBox) { const [l, t, r, b] = this.menuBox; ctx.fillStyle = '#f8f8f8'; ctx.fillRect(l, t - BAR_H, r - l, b - t); }
    ctx.save();
    ctx.translate(...this.shift);
    ctx.drawImage(img, ax, ay - BAR_H);
    for (const [item, [t, l]] of Object.entries(L.fields)) {
      const name = this.art.names[this.table[ITEM_INDEX[item]]] ?? '';
      const x = cx + l + 2, base = cy + t + 12 - BAR_H, w = this.textWidth(name);
      if (this.selected && Number(item) === this.focus) { ctx.fillStyle = '#ccf'; ctx.fillRect(x - 1, cy + t - BAR_H, w + 1, 16); }
      this.text(ctx, name, x, base);
    }
    for (const b of ['ok', 'cancel']) if (this.pressed === b) {
      const [t, l, bt, r] = L[b];
      ctx.save(); ctx.globalCompositeOperation = 'difference'; ctx.fillStyle = '#fff';
      ctx.beginPath(); ctx.roundRect(cx + l + 1, cy + t - BAR_H + 1, r - l - 2, bt - t - 2, 4); ctx.fill(); ctx.restore();
    }
    ctx.restore();
  }
  textWidth(s) {
    let w = 0;
    for (const ch of s) w += this.art.layout.glyphs[ch]?.adv ?? 7;
    return w;
  }
  // Charcoal 12 from the capture's glyphs, or the browser's nearest font for the rest.
  text(ctx, s, x, base) {
    for (const ch of s) {
      const g = this.art.layout.glyphs[ch];
      if (g) g.rows.forEach((row, r) => {
        for (let i = 0; i < row.length / 2; i++) {
          const a = parseInt(row.slice(2 * i, 2 * i + 2), 16) / 255;
          if (a > 0.02) { ctx.fillStyle = `rgba(0,0,0,${a})`; ctx.fillRect(x + g.lb + i, base + g.top + r, 1, 1); }
        }
      });
      else { ctx.fillStyle = '#000'; ctx.font = 'bold 12px Charcoal, Chicago, Geneva, sans-serif'; ctx.textBaseline = 'alphabetic'; ctx.fillText(ch, x, base); }
      x += g?.adv ?? 7;
    }
  }
}
