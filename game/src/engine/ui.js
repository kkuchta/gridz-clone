// The human's 3D cursor and its selector: UIGroundLocation and UIPGSelector (player.md).
// The cursor is a type-0x18 Thing at priority 2 that follows the camera and drops to the ground
// under the mouse. The selector keeps the player-1 robot nearest the cursor, and a drag from it
// steers that robot (GuideRobot) or, held still, opens its command menu.
import { Thing, Controller, BOX } from './thing.js';
import { addAngle, distance } from './robots.js';
import { fmadds } from '../../../re/reference/gridz.mjs';
import { ROBOT_COMMANDS } from './ai.js';

const f32 = Math.fround;

// The 3D view in screen coordinates, placed by PGScene::SetViewOffset @ 0x10006b30 for screen
// mode m on its screen (640 x 480, 800 x 600 or 960 x 720; gridz-reference.md, "Screen modes 5
// and 6"): 160m x 81m, at column trunc(trunc((sw - 160m) / 2) / 32) * 32 and row
// (sh - 120m) / 2 + 5m + 134. Mode 4 gives (154, 0) to (478, 640). The view's registration column
// is its W / 2, and the Console (radar, palette, signs' rows) moves with the window by `console`
// against mode 4: (80, 5) in mode 5 and (160, 10) in mode 6. A larger screen moves it all
// (screen-mode6-1 drew mode 6 on a 1024 x 768 screen: the console at (192, 34)). play-1's logged
// cursor matches mode 4 to the bit in every frame it is on the ground; the screen-mode captures'
// parked mouse puts it where their cameras wake it.
const SCREENS = { 4: [640, 480], 5: [800, 600], 6: [960, 720] };
/** @param {number} [mode] @param {number[]} [screen] the display's width and height, if larger */
export function viewRect(mode = 4, screen = undefined) {
  const m = SCREENS[mode] ? mode : 4, [sw, sh] = screen ?? SCREENS[m];
  const left = Math.trunc(Math.trunc((sw - 160 * m) / 2) / 32) * 32, top = (sh - 120 * m) / 2 + 5 * m + 134;
  return { top, left, bottom: top + 81 * m, right: left + 160 * m, regH: left + 80 * m,
    console: [left + (160 * m - 640) / 2, top - 154] };
}
export const VIEW = viewRect(4);
// SetScale(64, -64, 2) and SetCameraDistance(-6) (Camera::Camera via SpriteCamera).
const SX = 64, SY = -64, SZ = 2, DIST = -6;
// UIPGSelector constants (table at 0x100a47b8) and the distance ValidateClosestThing allows
// (DAT_100b7748, half a tile).
const C = { zero: 0, gain: 10, deg: f32(57.29578), half: 180, flatX: 2700, flatNegX: 90, minDrag: 20, half1: 0.5, rectY: 8, rectInit: 4 };
// HandleDragRect's table (0x100a4748): where each of the 12 segments sits between the drag's
// start (0) and end (1), as (x, z) fractions, going round the rectangle.
const RECT_POINTS = [[0, 0], [0, 0.33], [0, 0.67], [0, 1], [0.33, 1], [0.67, 1], [1, 1], [1, 0.67], [1, 0.33], [1, 0], [0.67, 0], [0.33, 0]]
  .map(p => p.map(f32));
const KEEP_DIST = 3;
// MakeCommandMenu: menu widths for builders, strikers and hackers; items are 14 pixels apart.
const MENU_W = { builder: 0x50, striker: 0x78, hacker: 0x6e };

export function inView([h, v], view = VIEW) {
  return v >= view.top && v < view.bottom && h >= view.left && h < view.right;
}

// The radar map's 128 x 128 port, (0x120, 5) in the window under the 20-pixel menu bar. DoClick's
// IsPointInRadar keeps a click there relative to the port's corner: [h, v], or null outside it.
export function radarPoint([h, v], view = VIEW) {
  const x = h - view.console[0] - 0x120, y = v - view.console[1] - 25;
  return x >= 0 && x < 128 && y >= 0 && y < 128 ? [x, y] : null;
}

// Tool states (+0x2f8). PowerGridGame::DoMethod maps state 0x73b + k to method 0x51f + k: 0x51f
// is the post tool, and each robot class takes ten states, its five levels first: builders
// 0x73c-0x740, strikers 0x746-0x74a, hackers 0x750-0x754 (methods 0x520, 0x52a, 0x534 + level,
// each PlayerMakeRobot(type, cost); SetCursorTool lists the same states). The Select tool is
// state 0x743 (CheckCursorIcon shows it while Option is down); its click buys and plants nothing.
export const TOOL_POST = 0x73b, TOOL_SELECT = 0x743;
export const toolState = type => (type === 0x27 ? TOOL_POST : 0x73c + 10 * Math.floor((type - 0x28) / 5) + (type - 0x28) % 5);
export const toolType = state => {
  if (state === TOOL_POST) return 0x27;
  const k = state - 0x73c, c = Math.floor(k / 10), lvl = k % 10;
  return state && k >= 0 && c < 3 && lvl < 5 ? 0x28 + 5 * c + lvl : null;
};

// A palette button (MakePaletteButton @ 0x10035f70 with a PGButtonController). Its door only
// shows whether it is active, and the renderer animates it from the human's energy.
export class PaletteButton {
  /** @param {number} h @param {number | null} tool @param {number} key @param {number} points */
  constructor(h, tool, key, points) {
    this.rect = { top: PALETTE_TOP, left: h, bottom: PALETTE_TOP + 32, right: h + 32 }; // screen
    this.tool = tool;       // the tool state its command selects; null for an empty slot
    this.key = key;         // +0x88, index into the control keys (1-9, 0), or -1
    this.points = points;   // +0x84, SetPointsToUse: the energy the button needs
    this.active = false;    // +0x7e, IsButtonActive
  }

  // PGButtonController::PrivateChange @ 0x1006ac70: an active button with a key clicks itself
  // while that key is down. (Its door timer runs out on the level's first pass, whose dt covers
  // the level load, so it changes nothing.)
  change(g) {
    if (this.active && this.key >= 0 && g.keys.has(g.controls[this.key])) g.clickButton(this);
  }

  // CheckButtonDoor @ 0x1006b070, from CheckPaletteButtons every pass.
  checkButtonDoor(energy) { this.active = energy >= this.points; }
}

// The control table (0x100b7798, the prefs file's 18 bytes at 0x232) as SetDefaultControls @
// 0x1000c200 fills it: palette keys 1-9 and 0 (indices 0-9), then ← ↑ ↓ (0xa-0xc), B (0xd),
// → (0xe), R, N and space (0xf-0x11). The game reads it every pass, so Controls menu changes
// apply at once.
export const DEFAULT_CONTROLS = Object.freeze([0x12, 0x13, 0x14, 0x15, 0x17, 0x16, 0x1a, 0x1c, 0x19, 0x1d,
  0x7b, 0x7e, 0x7d, 0x0b, 0x7c, 0x0f, 0x2d, 0x31]);
export const CTL = { LEFT: 0xa, UP: 0xb, DOWN: 0xc, RIGHT: 0xe };
// The palette strip's top row in screen coordinates; buttons are 32 pixels apart from h 82.
const PALETTE_TOP = 157, PALETTE_LEFT = 82;
// The robot choices (+0xa9c, six slots) offline: builder 1, striker 1, hacker 1, then empty
// (PowerGridGame's constructor and ClearGame store 0x759, 0x75e, 0x763). The between-level
// robot choice screen that changes them is not ported.
export const DEFAULT_ROBOT_CHOICES = [0x28, 0x2d, 0x32, 0, 0, 0];

// MakePalette @ 0x1002e860: Select (points 0), Post (points 1), the six robot slots (the robot's
// cost, or an empty button needing 0x7fff), and two empty buttons. Each draws its door timer
// (PGButtonController::SetTimer(20 + (Random() * 30 >> 16))).
export function makePalette(rng, choices, cost) {
  const at = i => PALETTE_LEFT + 32 * i;
  const button = (i, tool, key, points) => {
    rng.random('MakePalette button timer');
    return new PaletteButton(at(i), tool, key, points);
  };
  const out = [button(0, TOOL_SELECT, 0, 0), button(1, TOOL_POST, 1, 1)];
  choices.forEach((type, i) => out.push(type ? button(i + 2, toolState(type), i + 2, cost(type)) : button(i + 2, null, -1, 0x7fff)));
  // Offline the last two are empty; their keys (0x19, 0x1d) are past the palette keys.
  for (const i of [8, 9]) out.push(button(i, null, -1, 0x7fff));
  return out;
}

/** @returns {PaletteButton | null} the button under a screen point */
export function paletteButtonAt(palette, [h, v], view = VIEW) {
  h -= view.console[0]; v -= view.console[1];
  return palette.find(b => v >= b.rect.top && v < b.rect.bottom && h >= b.rect.left && h < b.rect.right) ?? null;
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
    // +0xf8, a KeyedCollection of the selected pieces in the order they were added; each also has
    // its select flag set. AddWithKey appends without checking, so a piece the sensor and the
    // cursor both report in one pass is listed twice (selection-2, release pass).
    this.selected = [];
    this.nextIndex = 0;       // +0xfc, GetNextSelection's place in that list
    this.rectSelect = false;  // +0xf7: a selection rectangle is being drawn
    this.rectStart = [0, 0, 0]; // +0x104: the cursor where the rectangle began
    this.rectEnd = [0, 0, 0];   // +0x110: the cursor when it was last over the view
    this.segments = [];       // +0x100: the rectangle's 12 corner and edge markers
    this.rectSensor = null;   // +0x120: the sensor that selects the robots inside it
  }

  // MakeRectSegments @ 0x10075270 and MakeSelectionRectSensor @ 0x10075880, from
  // TestCursor3dSprite after the players are made. The segments are Sprite_gdc Things (Maker
  // class 0x9c, controller 6) drawing RectSelection.PICR; Sprite_gdc's constructor makes them type
  // 0x11, which no collision handler takes. The sensor is a Maker 0xad / 0x49 Thing following the
  // cursor (neither position nor facing). All start hidden at the origin; the sensor's box is +-4
  // until a drag sizes it. The segments file into the camera's list every pass, hidden or not.
  // The sensor is a SensorSprite2 (priority 0, always updating, always in the scene until the
  // first HideSelectionRect), which MakeSelectionRectSensor @ 0x10075880 hides as type 0.
  makeRect(world, cursor) {
    for (let k = 0; k < 12; k++) {
      const s = new Thing(0x11, 0, [0, 0, 0]);
      s.rectPart = true;
      s.alwaysInScene = true;
      s.visible = false;
      this.segments.push(world.add(s));
      s.buildBox(world);
    }
    const r = new Thing(0, 0, [0, 0, 0], [[-C.rectInit, -C.rectInit, -C.rectInit], [C.rectInit, C.rectInit, C.rectInit]]);
    r.rectPart = true;
    r.alwaysUpdates = r.alwaysInScene = true;
    r.visible = false;
    r.controller = new RectSensorController(cursor);
    this.rectSensor = world.add(r);
    r.buildBox(world);
  }

  // ShowSelectionRect @ 0x100757b0 and HideSelectionRect @ 0x10075660. Shown, the sensor is a
  // type-0x19 sensor, always in the scene and always changed, so it tests every Thing; hidden, it
  // is type 0 and leaves the scene.
  showRect(show) {
    for (const s of this.segments) s.visible = show;
    const r = this.rectSensor;
    r.visible = show;
    r.type = show ? 0x19 : 0;
    r.force = r.alwaysInScene = show;
  }

  // HandleDragRect @ 0x100753e0: lay the segments round the rectangle from the drag's start to
  // the cursor, centre the sensor on it, and size its box to half the rectangle (8 high).
  handleDragRect(c, g, done) {
    const end = this.visible ? (this.rectEnd = c.pos.slice()) : this.rectEnd;
    const st = this.rectStart;
    let dx = f32(end[0] - st[0]), dz = f32(end[2] - st[2]);
    this.segments.forEach((s, k) => {
      s.pos = [f32(f32(dx * RECT_POINTS[k][0]) + st[0]), C.zero, f32(f32(dz * RECT_POINTS[k][1]) + st[2])];
      s.buildBox(g.world);
    });
    let x = st[0], z = end[2];
    if (end[0] <= x) { dx = -dx; x = end[0]; }
    if (end[2] <= st[2]) dz = -dz; else z = st[2];
    const hx = f32(C.half1 * dx), hz = f32(C.half1 * dz), r = this.rectSensor;
    r.pos = [f32(x + hx), C.zero, f32(z + hz)];
    r.lo = [-hx, -C.rectY, -hz]; r.hi = [hx, C.rectY, hz];
    r.buildBox(g.world);
    if (!done) { this.unselectPieces(g); this.showRect(true); }
    else { this.dragging = false; this.showRect(false); }
  }

  // UIPGSelector::PrivateChange @ 0x10074b00, then UIGroundLocation::PrivateChange @ 0x10073d00.
  privateChange(c, g) {
    this.validateClosestThing(c);
    if (g.result) { this.gameOver = true; this.target = null; }
    // FollowController on the camera, facing as it does.
    c.pos = g.camera.pos.map(f32);
    c.rot = g.camera.rot.slice();
    const [h, v] = g.mouse;
    const seen = inView(g.mouse, g.view);
    if (seen) this.view = [v - g.view.top, h - g.view.left];
    this.visible = false;
    if (!this.gameOver && seen && this.view[0] >= 0x38 && this.view[1] > 0) {
      this.visible = true;
      const y = c.pos[1];
      const k = f32(f32(f32(-y * SY) * DIST) / SZ);
      const z = f32(k / f32(this.view[0] + 1));
      const x = f32(f32(f32(f32(z * SZ) / DIST) * f32(this.view[1] - (g.view.regH - g.view.left))) / SX);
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
    if (!this.target.alive || distance(this.target.pos, c.pos) > KEEP_DIST) this.target = null;
  }

  // PossibleTarget @ 0x100745f0, from Cursor_Robot: keep the player-1 robot nearest the cursor.
  // While a drag is on, it is CheckForAnotherSelection @ 0x10075a10 instead: a rectangle being
  // drawn selects the robot.
  possibleTarget(c, robot, g) {
    if (robot.owner !== 1) return;
    if (this.dragging) { if (this.rectSelect) this.selectPiece(g, robot, false); return; }
    if (robot.controller?.stbl === 0x3e9) return;
    if (this.target && this.target.alive && dist3(c.pos, robot.pos) >= dist3(c.pos, this.target.pos)) return;
    this.target = robot;
  }

  // SelectPiece @ 0x10074d30. Selecting an unselected piece first unselects the others, unless a
  // selection rectangle is being drawn. With `toggle`, a piece already selected stays so, or with
  // Shift (KeyMap byte 7 bit 0) is unselected and forgotten.
  selectPiece(g, piece, toggle) {
    if (!piece) return;
    if (!piece.selected && !this.rectSelect) this.unselectPieces(g);
    if (toggle && piece.selected) {
      if (!g.keys.has(0x38)) return;
      piece.selected = false;
      this.selected.splice(this.selected.indexOf(piece), 1); // RemoveFromKey: the first entry
      this.target = null;
      return;
    }
    piece.selected = true;
    // The KeyedCollection and its collection are made on the level's first add: 2 ids.
    if (!this.listMade) { this.listMade = true; g.world.skipIds(2); }
    this.selected.push(piece);
  }

  // UnselectPieces @ 0x10074f10: not while Shift is down.
  unselectPieces(g) {
    if (g.keys.has(0x38)) return;
    for (const p of this.selected) p.selected = false;
    this.selected = [];
  }

  // StartDrag @ 0x10074c00. Without a target it starts a selection rectangle at the cursor
  // (not once the game is over).
  startDrag(c, g) {
    this.dragging = true;
    this.start = this.off.slice();
    this.startView = this.view.slice();
    if (!this.target) {
      if (!this.gameOver) { this.rectStart = c.pos.slice(); this.rectSelect = true; this.unselectPieces(g); }
      return true;
    }
    this.selectPiece(g, this.target, true);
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
  // Without a target it draws the selection rectangle instead; a target that is gone ends the drag.
  endDrag(c, g, done) {
    const t = this.target;
    if (!t) this.handleDragRect(c, g, done);
    else if (!t.alive) { this.target = null; done = true; }
    else {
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
        if (done) this.selectPiece(g, t, false);
      }
    }
    if (done) { this.dragging = false; this.rectSelect = false; }
  }

  // GetNextSelection @ 0x100750c0: after VerifyPiece drops the dead, step the cursor round the
  // selected list (wrapping to 0 at its length) at most once per entry, and return the first piece
  // of the kind (0 builders, 1 strikers, 2 hackers) or, with `exclude`, of any other type.
  getNextSelection(exclude, kind) {
    this.selected = this.selected.filter(p => p.alive);
    const n = this.selected.length, lo = 0x28 + 5 * kind;
    for (let k = 0; k < n; k++) {
      if (++this.nextIndex >= n) this.nextIndex = 0;
      const p = this.selected[this.nextIndex];
      if ((p.type >= lo && p.type <= lo + 4) !== exclude) return p;
    }
    return null;
  }

  // CheckCommandMenu @ 0x10075ad0. Holding the mouse within 10 pixels of the drag start for
  // 6 ticks opens the robot's command menu, one 14-pixel item per command with the current
  // command under the mouse. Releasing gives the robot that command number, then sends the
  // target type's command for it (GetCommand reads row type, slot item of the table
  // SetRobotCommands fills from slot 1) to every listed piece, after VerifyPiece drops the dead
  // ones: a piece listed twice gets it twice, and a striker in the list gets a builder's state.
  // Released on the menu's margin, the item is -1, whose slot (the row before's last) is 0.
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
        const n = (ROBOT_COMMANDS[t.type]?.length ?? 1) - 1;
        const w = t.type <= 0x2c ? MENU_W.builder : t.type <= 0x31 ? MENU_W.striker : MENU_W.hacker;
        const [v, h] = this.view, top = v - (t.commandNumber - 1) * 14 - 7;
        // Items 0..n, each 14 high, inset by (-4, -8) as a whole.
        this.menu = { top, n, rect: { top: top - 8, left: h - (w >> 1) - 4, bottom: top + 14 * (n + 1) + 8, right: h + (w >> 1) + 4 } };
        this.item = -1;
      } else {
        // FindIndex over the items' rects: each 14 rows high and 54 pixels wide, centred on the
        // menu, so the menu's sides and its 8-pixel top and bottom margins keep it open but pick
        // nothing (command-menu-1's edge probes, a builder's 80-pixel menu: h 378-431 of 361-448).
        // Other robots' wider menus are assumed to keep the 54-pixel items.
        const k = Math.floor((this.view[0] - this.menu.top) / 14), h = this.view[1];
        const centre = (this.menu.rect.left + this.menu.rect.right) >> 1;
        const inside = h >= centre - 27 && h < centre + 27;
        this.item = inside && k >= 0 && k <= this.menu.n ? k + 1 : -1;
      }
    } else if (this.menu) {
      // The release does no hit test: it sends the item the previous pass found.
      t.commandNumber = this.item;
      const state = (this.item >= 1 && ROBOT_COMMANDS[t.type]?.[this.item - 1]) || 0;
      this.selected = this.selected.filter(p => p.alive);
      for (const p of this.selected) p.controller.checkState?.(p, g, state); // CheckPieceState
      this.menu = null;
    }
    if (!this.menu) this.item = -1;
    return open;
  }
}

// The selection rectangle's sensor: a FollowController on the cursor that follows neither its
// position nor its facing, so Sensor_Sprite reports each robot it touches to the selector.
// FollowController::PrivateChange @ 0x10076850 returns true every pass while it has a target, so
// the sensor joins the changed list even while hidden.
class RectSensorController extends Controller {
  /** @param {Thing} target */
  constructor(target) { super(); this.target = target; }
  privateChange() { return !!this.target; }
}

// Sprite_gdc made by TestCursor3dSprite: type 0x18, priority 2, always updates. Its box is a
// Sprite_gdc's, (-2, -0.1, -2) to (2, 4, 2) (player.md): selection-3 12409 has it touch a builder
// 2.6 units from the cursor along z, which a +-0.75 box misses.
export function makeCursor() {
  const c = new Thing(0x18, 0, [0, 0, 0], BOX.sprite);
  c.priority = 2;
  c.alwaysUpdates = true;
  c.controller = new SelectorController();
  return c;
}

// UIPGSelector::PossibleTarget's own distance: two fused multiply-adds, then sqrt.
function dist3(a, b) {
  const dx = f32(a[0] - b[0]), dy = f32(a[1] - b[1]), dz = f32(a[2] - b[2]);
  return f32(Math.sqrt(fmadds(dz, dz, fmadds(dx, dx, f32(dy * dy)))));
}
/** @param {number[]} p @param {{ top: number, left: number, bottom: number, right: number }} r */
function inRect([v, h], r) { return v >= r.top && v < r.bottom && h >= r.left && h < r.right; }
