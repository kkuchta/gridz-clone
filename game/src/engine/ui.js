// The human's 3D cursor and its selector: UIGroundLocation and UIPGSelector (player.md).
// The cursor is a type-0x18 Thing at priority 2 that follows the camera and drops to the ground
// under the mouse. The selector keeps the player-1 robot nearest the cursor, and a drag from it
// steers that robot (GuideRobot) or, held still, opens its command menu.
import { Thing, Controller } from './thing.js';
import { addAngle } from './robots.js';

const f32 = Math.fround;

// The 3D view in screen coordinates: 640 x 324 (UseWindow), placed by PGScene::SetViewOffset
// at row 20 + 134. play-1's logged cursor matches this to the bit in every frame it is on the ground.
export const VIEW = { top: 154, left: 0, bottom: 478, right: 640 };
// SetScale(64, -64, 2) and SetCameraDistance(-6) (Camera::Camera via SpriteCamera), and the
// view's centre column.
const SX = 64, SY = -64, SZ = 2, DIST = -6, CENTER_H = 320;
// UIPGSelector constants (table at 0x100a47b8) and the distance ValidateClosestThing allows
// (DAT_100b7748, half a tile).
const C = { zero: 0, gain: 10, deg: f32(57.29578), half: 180, flatX: 2700, flatNegX: 90, minDrag: 20 };
const KEEP_DIST = 3;
// MakeCommandMenu: menu widths for builders, strikers and hackers; items are 14 pixels apart.
const MENU_W = { builder: 0x50, striker: 0x78, hacker: 0x6e };

export function inView([h, v]) {
  return v >= VIEW.top && v < VIEW.bottom && h >= VIEW.left && h < VIEW.right;
}

export class SelectorController extends Controller {
  constructor() {
    super();
    this.off = [0, 0, 0];     // +0xb4: the ground point relative to the camera
    this.start = [0, 0, 0];   // +0xc0: the same at drag start
    this.view = [0, 0];       // +0xdc: mouse (v, h) relative to the view
    this.startView = [0, 0];  // +0x11c
    this.visible = false;     // +0xe9, IsMouseVisible
    this.dragging = false;    // +0xe8
    this.target = null;       // +0xe0, the robot the drag works on
    this.savedRot = 0;        // +0xf2, the target's heading at drag start
    this.menuTimer = 0;       // +0x130
    this.menu = null;         // +0x124 / +0x128: the open command menu
    this.item = -1;           // +0x126
  }

  // UIPGSelector::PrivateChange @ 0x10074b00, then UIGroundLocation::PrivateChange @ 0x10073d00.
  privateChange(c, g) {
    this.validateClosestThing(c);
    if (g.result) { this.gameOver = true; this.target = null; }
    // FollowController on the camera, facing as it does.
    c.pos = g.camera.pos.map(f32);
    c.rot = g.camera.rot.slice();
    const [h, v] = g.mouse;
    const seen = inView(g.mouse);
    if (seen) this.view = [v - VIEW.top, h - VIEW.left];
    this.visible = false;
    if (!this.gameOver && seen && this.view[0] >= 0x38 && this.view[1] > 0) {
      this.visible = true;
      const y = c.pos[1];
      const k = f32(f32(f32(-y * SY) * DIST) / SZ);
      const z = f32(k / f32(this.view[0] + 1));
      const x = f32(f32(f32(f32(z * SZ) / DIST) * f32(this.view[1] - CENTER_H)) / SX);
      this.off = [x, -y, z];
      // MoveBy in the cursor's frame; its heading is the camera's, always 0 offline.
      for (let i = 0; i < 3; i++) c.pos[i] = f32(c.pos[i] + this.off[i]);
    }
    if (this.dragging) this.endDrag(c, g, false);
    return true;
  }

  // ValidateClosestThing @ 0x10074fe0: forget the target once it is gone or over half a tile away.
  validateClosestThing(c) {
    if (this.dragging || !this.target) return;
    if (!this.target.alive || dist3(this.target.pos, c.pos) > KEEP_DIST) this.target = null;
  }

  // PossibleTarget @ 0x100745f0, from Cursor_Robot: keep the player-1 robot nearest the cursor.
  possibleTarget(c, robot) {
    if (robot.owner !== 1 || this.dragging) return;
    if (robot.controller?.stbl === 0x3e9) return;
    if (this.target && this.target.alive && dist3(c.pos, robot.pos) >= dist3(c.pos, this.target.pos)) return;
    this.target = robot;
  }

  // StartDrag @ 0x10074c00. Without a target it would start a selection rectangle, which only
  // changes which robots are selected.
  startDrag(c, g) {
    this.dragging = true;
    this.start = this.off.slice();
    this.startView = this.view.slice();
    const t = this.target;
    if (t && t.alive) {
      this.menuTimer = 6;
      this.savedRot = t.rot[1];
      t.controller?.playGuideStartSound?.(t, g);
    }
    return true;
  }

  // EndDrag @ 0x10074820. While the button is held it runs every frame with `done` false and
  // keeps steering the robot for one tick; on release it steers it for twice the drag length.
  endDrag(c, g, done) {
    const t = this.target;
    if (t && !t.alive) this.target = null;
    else if (t) {
      const d = [0, 1, 2].map(i => f32(this.off[i] - this.start[i]));
      let m = f32(C.gain * f32(d[0] + d[2]));
      if (m < C.zero) m = -m;
      let angle;
      if (d[2] === C.zero) angle = d[0] > C.zero ? C.flatX : C.flatNegX;
      else {
        angle = addAngle(f32(f32(Math.atan(f32(d[0] / d[2]))) * C.deg), C.zero);
        if (C.zero < d[2]) angle = addAngle(angle, C.half);
      }
      angle = addAngle(angle, c.rot[1]);
      if (t.controller?.guide) {
        const menu = this.checkCommandMenu(t, g, done);
        if (menu) t.controller.guide(t, g, this.savedRot, 1);
        else if (!done) t.controller.guide(t, g, angle, 1);
        else if (m >= C.minDrag) {
          t.controller.guide(t, g, angle, Math.trunc(m) << 1);
          t.controller.playGuideEndSound?.(t, g);
        }
      }
    }
    if (done) this.dragging = false;
  }

  // CheckCommandMenu @ 0x10075ad0. Holding the mouse within 10 pixels of the drag start for
  // 6 ticks opens the robot's command menu, one 14-pixel item per command with the current
  // command under the mouse. Releasing over an item gives the robot that command.
  checkCommandMenu(t, g, done) {
    let open = false;
    if (!done) {
      const moved = Math.abs(this.view[0] - this.startView[0]) + Math.abs(this.view[1] - this.startView[1]);
      if (moved < 11) {
        this.menuTimer -= g.dt;
        if (this.menuTimer < 1) { this.menuTimer = 0; open = true; }
      } else if (this.menu) open = inRect(this.view, this.menu.rect);
      if (!open) this.menu = null;
      else if (!this.menu) {
        const n = (g.commandsFor(t.type)?.length ?? 1) - 1;
        const w = t.type <= 0x2c ? MENU_W.builder : t.type <= 0x31 ? MENU_W.striker : MENU_W.hacker;
        const [v, h] = this.view, top = v - (t.commandNumber - 1) * 14 - 7;
        // Items 0..n, each 14 high, inset by (-4, -8) as a whole.
        this.menu = { top, n, rect: { top: top - 8, left: h - (w >> 1) - 4, bottom: top + 14 * (n + 1) + 8, right: h + (w >> 1) + 4 } };
        this.item = -1;
      } else {
        const k = Math.floor((this.view[0] - this.menu.top) / 14);
        this.item = k >= 0 && k <= this.menu.n ? k + 1 : -1;
      }
    } else if (this.menu) {
      t.commandNumber = this.item;
      const state = g.commandsFor(t.type)?.[this.item] ?? 0;
      if (state) t.controller.checkState?.(t, g, state);
      this.menu = null;
    }
    if (!this.menu) this.item = -1;
    return open;
  }
}

// Sprite_gdc made by TestCursor3dSprite: type 0x18, priority 2, always updates.
export function makeCursor() {
  const c = new Thing(0x18, 0, [0, 0, 0]);
  c.priority = 2;
  c.alwaysUpdates = true;
  c.controller = new SelectorController();
  return c;
}

function dist3(a, b) {
  const dx = f32(a[0] - b[0]), dy = f32(a[1] - b[1]), dz = f32(a[2] - b[2]);
  return f32(Math.sqrt(dz * dz + dx * dx + dy * dy));
}
/** @param {number[]} p @param {{ top: number, left: number, bottom: number, right: number }} r */
function inRect([v, h], r) { return v >= r.top && v < r.bottom && h >= r.left && h < r.right; }
