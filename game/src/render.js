// Draws a Game the way Gridz 1.5.1 does, into its 640×460 window. Reads game state only.
//
// The 3D view is a level pinhole camera that only turns about y (SpriteCamera::
// PrivateBuildCurrentViewMatrix builds a pure y rotation). Its projection was fitted to the
// original's screenshots and checked against UIGroundLocation's click inversion: a point at
// depth d and height h below the camera lands F·h/d below row CY, and F·r/d right of CX. The
// view starts at row 134 under the Console art (PGScene::SetViewOffset). Heading 0 looks down
// −z, and heading 90 down −x, the same convention robots use.
import { LOOKS, lookOf, mapColor, playerTexture, robotLists, tinted, helpPage } from './assets.js';
import { T, isRobot } from './engine/constants.js';
import { BLADE_SCRIPT } from './engine/scripts.js';
import { ArmController, Hacker5Controller, addAngle } from './engine/robots.js';
import { toolType, TOOL_SELECT } from './engine/ui.js';
import { world2Tile } from './engine/board.js';
import { LABELS as MENU_LABELS, HELP_AT as MENU_HELP_AT, SETUP, CUSTOM, SAVED, NAME_DIALOG, OPTIONS_AT, helpLine, HELP_HUB, HELP_COMPASS, TUTORIAL_TEXT, CREDIT_LINES } from './menus.js';
import { MOVIE_AT, USE_AT, UNUSE_AT, OK_AT, CANCEL_AT, SLOT_AT } from './engine/robot-options.js';

// The window fills the screen under the 20-row menu bar: 640 × 460 in screen mode 4, 800 × 580 in
// mode 5 and 960 × 700 in mode 6, on each mode's own screen. A capture may run a mode on a larger
// screen (screen-mode6-1: mode 6 on 1024 × 768), and its replay names that screen. The mode m scales sizes and
// offsets only; the art and F stay as in mode 4 (gridz-reference.md, "Screen modes 5 and 6 scale
// the view, not the art"). PGScene::SetViewOffset @ 0x10006b30 puts the scene's origin at
// left trunc(trunc((screenW − 160m) / 2) / 32) · 32 and top (screenH − 120m) / 2 + 5m. The view
// (UseWindow in StartGame) is 160m × 81m from the origin plus (0, 134), with its registration point
// at the middle of its top edge, so the horizon (CY) is the row above it. The Console sits at the
// origin plus ComputeShiftH's (160m − 640) / 2 across, drawn in its mode-4 coordinates.
// In mode 4 the view is 324 rows tall, and the two rows under it stay black in every capture.
export let W = 640, H = 460;
let VIEW_X = 0, VIEW_Y = 134, VIEW_W = 640, VIEW_H = 324, CX = 320, CY = 133, MODE = 4, SHIFT = 0, OX = 0, OY = 0;
const F = 192, STRIP_Y = 134, SCREENS = { 4: [640, 480], 5: [800, 600], 6: [960, 720] };
export function setScreenMode(m, screen) {
  MODE = SCREENS[m] ? m : 4;
  const [sw, sh] = screen ?? SCREENS[MODE];
  W = sw; H = sh - 20;
  const left = Math.trunc(Math.trunc((sw - 160 * MODE) / 2) / 32) * 32, top = (sh - 120 * MODE) / 2 + 5 * MODE - 20;
  SHIFT = (160 * MODE - 640) / 2;
  VIEW_X = left; VIEW_Y = top + STRIP_Y; VIEW_W = 160 * MODE; VIEW_H = 81 * MODE;
  CX = VIEW_X + VIEW_W / 2; CY = VIEW_Y - 1;
  OX = left + SHIFT; OY = top;
}
// The view's first row and the row past its last, in the window.
export const viewRows = () => [VIEW_Y, VIEW_Y + VIEW_H];
// Camera::GetScale(d) is d · 2 / 6 (SetScale z over SetCameraDistance), and AnimWorld::DrawFrame
// shrinks a sheet's art by its #Img scale over that, so art draws at its own size at depth
// 3 · scale: 9 for robots and posts, 6 for tokens and the home robot.
const ART_DEPTH = 3;
// MakeRobot puts the home robot's eyes on their own Thing 3 units above the tower, with a
// SpinController turning it 3.75° per tick of dt (table 0xa4160). Their control's default list,
// Alst 1000, shows frame 1. Their heading is their own, from 0, and its first turn uses the
// controller's dt since level setup made it (4796 ticks in play-1): 3.75 × (lastTime − that time)
// mod 360, where that time is the first pass's lastTime − dt (eye-spin-1, every frame).
const EYES_HEIGHT = 3, EYES_SPIN = 3.75, EYES_FRAME = 1;
const eyesStart = new WeakMap(), cursorIcons = new WeakMap();
// Each level builds a new board (Game.loadLevel), and the console sprites, the home robot's eyes
// and the cursor icon start over with it, so their state is kept per board. levelPass counts the
// passes since the level was loaded: game.frame keeps counting across levels.
const boardStart = new WeakMap(), seenGames = new WeakSet(), firstSeen = new WeakMap();
function levelPass(game) {
  let start = boardStart.get(game.board);
  if (start === undefined) {
    start = seenGames.has(game) ? game.frame - 1 : 0;
    seenGames.add(game); boardStart.set(game.board, start);
  }
  return game.frame - start;
}
// Whether `now` (a state the pass just set) has held since an earlier pass of this level. The
// console and summary draw before the pass that changes them catches up, so they show such a
// change one pass late (hacker-1's level end: see drawSummary).
function sincePass(game, key, now) {
  if (!firstSeen.has(game.board)) firstSeen.set(game.board, new Map());
  const seen = firstSeen.get(game.board), pass = levelPass(game);
  if (!now) { seen.delete(key); return false; }
  if (!seen.has(key)) seen.set(key, pass);
  return seen.get(key) < pass;
}
const BLACK = 0xff000000;

export function cameraPose(game) {
  const pos = game.camPos ?? game.camera.pos, a = (game.cam * Math.PI) / 180;
  return { pos, fx: -Math.sin(a), fz: -Math.cos(a), rx: Math.cos(a), rz: -Math.sin(a) };
}

// World point to screen: [x, y, depth], or null behind the camera.
// The title scene's view starts at the window's top, so its centre row is −1.
// PieceSprite::AddToScene and Sprite_gdc::AddToScene place a point the same way, every step in
// float32 (gridz-reference.md, "Sprites are placed by float32 division, truncated toward zero"):
// depth = (z · 2) / −6 for the camera-space z (Camera::GetScale), and each offset is
// trunc((x · 64) / depth) and trunc((y · −64) / depth), truncated toward zero before the centre
// is added. A quotient a hair under a whole pixel can round up to it in float32: enslaver-1
// 17850's posts land on v + 160 and v + 110, and camera-1 14340's cursor on its mouse row, while
// play-1 13290's cursor stays a row above its mouse.
function project(cam, x, y, z, cy = CY) {
  const f = Math.fround, dx = f(f(x) - f(cam.pos[0])), dy = f(f(y) - f(cam.pos[1])), dz = f(f(z) - f(cam.pos[2]));
  const d = dx * cam.fx + dz * cam.fz, r = f(dx * cam.rx + dz * cam.rz);
  if (d < 0.5) return null;
  const depth = f(f(f(-d) * 2) / -6);
  return [CX + Math.trunc(f(f(r * 64) / depth)), cy + Math.trunc(f(f(dy * -64) / depth)), d];
}

// FastBoard::IsLocationVisible, which PieceSprite::AddToScene asks before drawing a robot, post,
// token or home tower (play-1 10470 and 16440 hide the tokens that fail it): the point must be ahead of the camera by less than 6 tiles (36 units), and its
// side offset in tiles, times 128 in 16.16 fixed point, plus 8 must stay under the clipping
// table's 378 (17.34 units). The cursor is a plain Sprite_gdc and skips it.
function locationVisible(cam, x, z) {
  const fz = cam.pos[2] - z;
  if (fz < 0 || Math.floor((fz / 6) * 128) >= 768) return false;
  return Math.abs(Math.round(((cam.pos[0] - x) / 6) * 65536)) * 128 + 0x80000 < 378 * 65536;
}

// Screen point in the 3D view to the ground point under it, or null above the horizon.
export function screenToWorld(game, sx, sy) {
  const cam = cameraPose(game), h = cam.pos[1], dy = sy - CY;
  if (sy < VIEW_Y || dy <= 0 || h <= 0) return null;
  const d = (h * F) / dy, r = ((sx - CX) * d) / F;
  return [cam.pos[0] + cam.fx * d + cam.rx * r, 0, cam.pos[2] + cam.fz * d + cam.rz * r];
}

// Ground: every row of the view lies at one depth, so it is texture-mapped row by row, like the
// original's FastBoard. Unowned tiles use the board texture, owned ones their player's texture.
// Walls have no art of their own (CreateWallX/Z store no Thing, and FastBoard copies only tile
// images): an owned tile's texture has its border built in, and that border is the wall you see.
// DrawBoardTilesPPC_BoardBuffer_NoRotation @ 0x1005cb30 walks the view's rows in 16.16 fixed
// point from the bottom up. View row R lies at depth trunc(−192 · camY / (R + 1));
// FixMul by 0x5555 (a third), twice, turns that into the texel step per column (depth / 9; a tile
// is 128 texels) and FixMul by 0x155555 (128 / 6) turns world units into texels. A row starts at
// camX · 128/6 − 320 · step and its texel row is camZ · 128/6 − depth · 128/6. Rows stop 768 texels
// past the bottom row's (323) depth, and each side blanks whole 4-pixel blocks, ((half − 378) / step + 2)
// >> 2 of them, where half = (view width / 2) · step (BuildRectangleOffsets' 378 texels, in every
// screen mode, so a wider view blanks more of each far row). The draw reads an 8×8-tile buffer that
// UpdateBoardBuffer @ 0x10084370 refills around the camera's tile, wrapping texels at 1024, so a far
// row more than 7 tiles beyond the camera's tile repeats the tiles 8 nearer.
const X2Fix = v => Math.round(v * 65536);
const fixMul = (a, b) => Math.floor((a * b) / 65536);
function drawGround(ctx, game, art, cam, buf) {
  const b = game.board, N = b.N, out = buf.u32, w = VIEW_W;
  const tex = [art.board];
  for (const p of game.players) tex[p.owner] = playerTexture(art, p.owner);
  const Y = X2Fix(cam.pos[1]), X0 = fixMul(X2Fix(cam.pos[0]), 0x155555), Z0 = fixMul(X2Fix(cam.pos[2]), 0x155555);
  const zOf = R => fixMul(Math.trunc((-192 * Y) / (R + 1)) * 64, 0x5555);
  const limit = zOf(VIEW_H - 1) - 768 * 65536;
  // The buffer holds tiles cx − 3 … cx + 4 and cz − 7 … cz; a texel outside it reads the tile 8 tiles
  // nearer, which shares its slot.
  const [cx, cz] = world2Tile(cam.pos).map(v => Math.min(Math.max(v, 0), N - 1));
  const wrap = (t, lo) => lo + (((t - lo) % 8) + 8) % 8;
  for (let row = 0; row < VIEW_H; row++) {
    let o = row * w;
    const z = zOf(row);
    if (Y <= 0 || z - limit < 1) { out.fill(BLACK, o, o + w); continue; }
    const step = fixMul(fixMul(Math.trunc((-192 * Y) / (row + 1)), -0x5555), 0x5555);
    const half = fixMul(step, (VIEW_W / 2) * 65536);
    const blank = half > 378 * 65536 ? (Math.trunc((half - 378 * 65536) / step) + 2) >> 2 : 0;
    const tz = (z + Z0) >> 16, tileZ = wrap(Math.floor(tz / 128), cz - 7), fz = ((tz % 128) + 128) % 128;
    let X = X0 - half + step * 4 * blank;
    out.fill(BLACK, o, o + 4 * blank); o += 4 * blank;
    for (let x = 4 * blank; x < w - 4 * blank; x++, o++, X += step) {
      const tx = Math.floor(X / 65536), tileX = wrap(Math.floor(tx / 128), cx - 3);
      if (tileX < 0 || tileZ < 0 || tileX >= N || tileZ >= N) { out[o] = BLACK; continue; }
      const owner = b.owner[b.tileIdx(tileX, tileZ)];
      const t = (owner && owner !== 0xfe && tex[owner]) || art.board;
      out[o] = t[fz * 128 + (((tx % 128) + 128) % 128)];
    }
    out.fill(BLACK, o, o + 4 * blank);
  }
  ctx.putImageData(buf.data, VIEW_X, VIEW_Y);
}

// Robot art: the animation list's current step picks the sheet frame, and the heading less the
// view angle picks the view (0 faces the camera).
// The mirror flag is the sprite's own byte (+0x116, Sprite_gdc::Project passes it to ChangeFrame),
// and ChangeFrame writes it only in some layouts: every view of a robot-layout sheet sets or
// clears it, the four-range layout only sets it, and a sheet of one frame or of every view leaves
// it. So a token whose ActiveToken ring once drew mirrored stays mirrored, flat on Token.PICR too
// (token-lost-1 24750). `thing` keeps the flag; without one it starts clear.
const mirrors = new WeakMap();
function robotImage(sheet, frame, heading, cam, thing) {
  let k = 0, flip = thing ? mirrors.get(thing) ?? false : false;
  if (sheet.turn > 1 && sheet.frames.length > 1) {
    // AnimWorld::ChangeFrame @ 0x10057830: AddAngle(AddAngle(heading, 180), −bearing), then
    // trunc(0.5 + f32(angle / step)), all in float32 (fitted-rules.md R7).
    const rel = addAngle(addAngle(heading, 180), -cam), step = Math.fround(360 / sheet.turn);
    k = Math.trunc(0.5 + Math.fround(rel / step)) % sheet.turn;
    const half = sheet.turn / 2;
    if (sheet.stored < sheet.turn && sheet.turn !== 2 * (sheet.stored - 1)) {
      // A sheet whose stored frames cover only a quarter turn (ActiveToken.PICR: 7 of 24, 0° to
      // 90°) repeats them in four ranges, mirrored in the second and fourth (gridz-reference.md,
      // "A sprite's view comes from half its bearing").
      const q = half + sheet.stored - 1;
      if (k >= q) { k = sheet.turn - k; flip = true; } else if (k >= half) k -= half;
      else if (k >= sheet.stored) { k = half - k; flip = true; }
    } else if (sheet.stored < sheet.turn) {
      flip = k > half;
      if (flip) k = sheet.turn - k;
    }
  }
  if (thing) mirrors.set(thing, flip);
  const i = sheet.frames[frame * sheet.stored + k] ? frame * sheet.stored + k : k;
  return { img: sheet.frames[i], flip };
}

// FlailPieceSprite::AddToScene draws the frames RotateBlades and RotateFlail (AnimWorld::ChangeFrame)
// left in the controller each pass; the blades carry their sticky mirror flag (+0x15a), and the
// flail's 24-of-24 sheet never mirrors.
function flailParts(art, c) {
  return {
    under: [{ img: art.heloBlades.frames[c.bladesFrame], place: art.heloBlades, flip: c.bladesFlip }],
    over: [{ img: art.flailChain.frames[c.flailFrame], place: art.flailChain, flip: false }],
  };
}

// Sprite_gdc::Project's view angle for a Thing at pos: half its bearing from the camera, in
// degrees, atan(dx / dz) · 57.29578 · 0.5. The camera's heading does not enter it.
function viewAngle(cam, pos) {
  const f = Math.fround, dx = f(f(pos[0]) - f(cam.pos[0])), dz = f(f(pos[2]) - f(cam.pos[2]));
  if (dz === 0) return 0;
  // f32(atan(f32(dx / dz))) · 57.2957763671875 · 0.5, normalised by AddAngle, plus 180 behind.
  return addAngle(f(f(f(Math.atan(f(dx / dz))) * 57.2957763671875) * 0.5), dz > 0 ? 180 : 0);
}

// CheckCursorIcon @ 0x1003b110, as a robot type, 0x27 for the post, or 0 for no icon.
const OPTION_KEY = 0x3a;
function toolIcon(game, held, pos) {
  if (held || !toolType(game.tool)) return 0;
  const b = game.board, [tx, tz] = world2Tile(pos), tile = b.getTileOwner(tx, tz);
  let icon = toolType(game.tool);
  if (tile === 1) { if (icon === 0x27) icon = 0; } else if (tile === 0) icon = b.ownedPostAdjacent(tx, tz, 1) ? 0x27 : 0;
  else icon = 0;
  return icon === 0x27 && game.human.energy === 0 ? 0 : icon;
}

function drawSprites(ctx, game, art, ui, cam) {
  const list = [];
  // Things file into the camera's list in the order of their slots in the global Thing list
  // (UpdateThings walks it); `slot` is that slot.
  const slots = new Map(game.world.things.map((t, i) => [t, i]));
  // place is the sheet's #Img header: its scale and anchor offset.
  // CheckAddToScene files a Thing only while the camera's box has woken it (+0x26) or it is
  // always in the scene (+0x27, the cursor's case), so a post planted this pass shows from the
  // next (play-1 10470, nine ticks after the plant at 10461). Only posts are gated: the engine
  // leaves tokens unwoken that the original draws (play-1 11340).
  const add = (slot, pos, img, place, owner, extra = {}, piece = true, woken = true) => {
    if (!woken || (piece && !locationVisible(cam, pos[0], pos[2]))) return;
    const p = project(cam, pos[0], pos[1], pos[2]);
    if (!p || !img) return;
    list.push({ slot, p, z: p[2], img, place, owner, ...extra });
  };
  const b = game.board, N = b.N;
  for (let py = 0; py <= N; py++) {
    for (let px = 0; px <= N; px++) {
      const i = b.postIdx(px, py), f = b.flags[i];
      if (!f) continue;
      const { pole } = lookOf(b.owner[i]), poles = art.posts[pole];
      const post = b.thing[i];
      // The post's Power Pole script picks the frame (Post.frame): 0 while planted, then the
      // activation loop, and a hit's frame, whose Alst 1002 names Damaged Posts.PICR (enslaver-2
      // 13800, a flail's hit on the home corner post).
      // A damaged post shows its Power Pole script's Alst 1002, Damaged Posts frame pole − 1
      // (token-lost-1 24300: player 1's pole 2 draws the round head, frame 1).
      const img = f & 4 ? art.damagedPosts[pole - 1] : post ? (post.controller.alst === 1002 ? art.damagedPosts : poles.frames)[post.frame(pole)] : f & 1 ? poles.active : poles.planted;
      // A planted post draws at its Thing's position, which for the (0, 0) corner is (0.01, 0.01)
      // (enslaver-1 17850, where the hundredth moves the corner post's edge by a pixel).
      add(slots.get(post) ?? -1, post?.pos ?? [px * 6, 0, py * 6], img, art.postPlace, b.owner[i], {}, true, post?.woken ?? true);
    }
  }
  // MakeWhipPulse makes each of the Enslaver's nine whip pieces a PieceSprite showing Pulse.PICR,
  // always in the scene and centred on its point (positioning mode 0x11).
  const whip = new Set();
  for (const t of game.world.each()) if (t.controller instanceof ArmController) for (const p of t.controller.pieces) whip.add(p);
  for (const t of game.world.each()) {
    const slot = slots.get(t);
    if (whip.has(t)) add(slot, t.pos, art.pulse.frames[0], art.pulse, t.owner, { center: true });
    // A token on an owned tile is in Token Control's state 1001, whose list draws ActiveToken.PICR,
    // the upright ring, turned by the token's spin (camera-1 14340); back on an unowned tile it lies
    // flat again (Token.PICR). Both draw in the colour of `modeOwner`, the player the token's transfer
    // mode holds: the tile's owner, or 0 (its own red) after an update that captures or frees it
    // or reaches its step's deadline (camera-1 14340: passes of 10 ticks or more keep it red).
    else if (t.token && t.controller?.alst === 1001 && art.activeToken) {
      const { img, flip } = robotImage(art.activeToken, 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, img, art.activeToken, t.modeOwner ?? 0, { flip });
    } else if (t.token) {
      const { img, flip } = robotImage(art.token, 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, img, art.token, t.modeOwner ?? 0, { flip });
    }
    // MakeRobot gives Builder 5 and Hacker 5 a shadow (T.SHADOW, which its ShadowController keeps
    // on the ground under the robot while it runs; it is not always-update, so it shows only while
    // woken): an UnderSprite centred on its point (mode 0x11) showing Shadow Control's Alst 1000,
    // ShadowDither.PICR in mode 0x24. UnderSprite::Project @ 0x10085bc0 swaps the z it files by
    // for a constant (TOC -0x1bfd) and AddToScene puts the real one back for drawing; the
    // constant files it behind every sprite (enslaver-2 13800, under its Hacker 5).
    else if (t.type === T.SHADOW) { if (art.shadow) add(slot, t.pos, art.shadow.frames[0], art.shadow, 0, { center: true, ground: true }, true, t.woken); }
    // The Select tool's rectangle: MakeRectSegments' 12 Sprite_gdc markers showing
    // RectSelection.PICR centred on their points, in the scene whenever ShowSelectionRect shows
    // them (hacker-1 12900's yellow balls).
    else if (t.rectPart && t.type === 0x11) { if (t.visible) add(slot, t.pos, art.rectMark.frames[0], art.rectMark, 0, {}, false); }
    // A trail (TrailSprite: sparks, fire, puffs, thrown parts and debris) is a pooled Sprite_gdc
    // centred on its point (mode 0x11), showing the art and frame of Trail Control's current
    // animation step; Alst 1000, a spark's one waiting pass, is Blank.PICR. It skips
    // IsLocationVisible but, lacking the always-update flag, shows only while the camera wakes it.
    else if (t.type === 1 && t.controller?.alst) {
      // Colour: each step's SetFrame (Sprite_gdc's) sets the step's transfer mode unless it is -1.
      // Sparks, fire, Z, gear and shock parts say plain 0x24; SmallSparks and Robot Debris say -1
      // and keep the mode ThrowSpark or ThrowPart gave them, the exploded robot's player colour |
      // 0x24, so they draw in that robot owner's colour (throwOwner).
      const anim = art.trails[t.controller.alst];
      if (!anim) continue;
      const idx = t.controller.idx, owner = anim.modes[idx] === -1 ? t.throwOwner ?? 0 : 0;
      const { img, flip } = robotImage(anim.sheet, anim.frames[idx] ?? 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, img, anim.sheet, owner, { center: true, flip }, false, t.woken);
    }
    // A level-1 striker's blade (MakeBlade) is a Sprite_gdc too, standing on its point (mode
    // 0x21, striker-blade-1 at 18234 and 18295), showing Striker 1 Missile Control's step; it
    // lacks the always-update flag, so it shows while woken.
    else if (t.controller?.script === BLADE_SCRIPT) {
      const anim = art.blade?.[t.controller.alst];
      if (!anim) continue;
      const { img, flip } = robotImage(anim.sheet, anim.frames[t.controller.idx] ?? 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, img, anim.sheet, 0, { flip }, false, t.woken);
    }
    // A bullet (BulletSprite: pulse rings, cannonballs, Boomer parts and their explosions) is also
    // a pooled Sprite_gdc centred on its point (mode 0x11) showing Bullet Control's current step.
    // Every step says transfer mode 0x24 through Sprite_gdc::SetFrame, so no bullet takes its
    // shooter's colour. It always updates, and is in the scene while the camera's countdown or
    // wake holds (Thing::IsInScene).
    else if (t.bulletId !== undefined) {
      const anim = art.bullets[t.controller.alst];
      if (!anim) continue;
      const { img, flip } = robotImage(anim.sheet, anim.frames[t.controller.idx] ?? 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, img, anim.sheet, 0, { center: true, flip }, false, t.countdown > 0 || t.woken);
    }
    else if (t.type === T.HOME) {
      const base = robotImage(art.towerBase, 0, t.rot[1], viewAngle(cam, t.pos), t);
      add(slot, t.pos, base.img, art.towerBase, t.owner, { flip: base.flip });
    } else if (t.homeEyes) {
      // The eyes are their own PieceSprite (MakeRobot's case 0x37, filed right after the tower), 3
      // units up and always in the scene; IsLocationVisible hides them with the tower: at
      // hacker-1 14700 player 3's tower is 30 units to the side and neither shows.
      const home = t.controller.target;
      if (!eyesStart.has(game.board)) eyesStart.set(game.board, game.lastTime - (levelPass(game) <= 1 ? game.dt : 0));
      const spin = (EYES_SPIN * ((game.lastTime - eyesStart.get(game.board)) >>> 0)) % 360;
      const eyes = robotImage(art.towerEyes, EYES_FRAME, spin, viewAngle(cam, home.pos), t);
      add(slot, [home.pos[0], home.pos[1] + EYES_HEIGHT, home.pos[2]], eyes.img, art.towerEyes, home.owner, { flip: eyes.flip });
    } else if (isRobot(t.type)) {
      const lists = robotLists(art, t.type), c = t.controller;
      if (!lists) continue;
      const anim = lists[c?.alst] ?? lists[1000];
      const { img, flip } = robotImage(anim.sheet, anim.frames[c?.idx] ?? 0, t.rot[1], viewAngle(cam, t.pos), t);
      // FlailPieceSprite::AddToScene (Hacker 5) draws HeloBlades.PICR under the robot and
      // Hacker5Chain.PICR over it, in mode 0x24 (no player colour), with the frames RotateBlades and
      // RotateFlail pick from the angles the controller turns each pass.
      const parts = c instanceof Hacker5Controller && art.heloBlades && art.flailChain ? flailParts(art, c) : {};
      add(slot, t.pos, img, anim.sheet, t.owner, { flip, selected: t.selected, ...parts }, true, t.woken);
    }
  }
  // The 3D cursor (TestCursor3dSprite), where the simulation put it while the mouse is in the
  // view: Arrow.PICR, cycling its six frames (Cursor Control). Its controller's nextStepTime stays
  // 1, so CheckNextStep moves the frame once every pass, before that pass's Project (selection-3
  // cursor-copyframe.jsonl: frame 5 in the 12474 pass, 0 in 12481, 1 in 12490). Opponents' pieces
  // draw nothing: EnemyAI.PICR is blank.
  // The tool icon is the type-0x11 priority-3 Thing that follows the cursor (slot 769 after
  // TestCursor3dSprite's type-2 outline in 768, level18-1 setup-thing-slots.jsonl).
  const iconThing = game.world.things.find((t, i) => i >= 768 && t?.type === 0x11);
  const cursor = game.cursor, arrowAt = everyPass(game, 'cursor', art.arrow.frames.length), arrow = art.arrow.frames[arrowAt];
  // PrivateUpdate draws the scene before it runs CheckCursorIcon, so each pass shows the tool icon
  // the previous pass chose after its draw (enslaver-1 13380 still shows the Saw just after the
  // purchase put the post tool back), at the cursor's current position. That choice saw the tool
  // and board as this draw does, but the cursor, the mouse button and Option as the previous pass
  // had them (bullet-seeds-1 12170 shows none after the purchase click's pass). A level's first
  // pass shows the picture the icon starts with, player 1's post (play-1 9660, enslaver-2 10530).
  let icon = 0;
  if (cursor) {
    const held = ui.down || game.keys?.has(OPTION_KEY);
    let st = cursorIcons.get(game.board);
    if (!st) cursorIcons.set(game.board, (st = { frame: game.frame, shown: 0x27, pos: cursor.pos.slice(), held }));
    if (st.frame !== game.frame) Object.assign(st, { frame: game.frame, shown: toolIcon(game, st.held, st.pos), pos: cursor.pos.slice(), held });
    icon = st.shown;
  }
  if (cursor?.controller.visible) {
    add(slots.get(cursor), cursor.pos, arrow, art.arrow, 0, {}, false);
    // The tool icon (MakeToolDisplayIcon) follows the cursor 2 units up, facing heading 180.
    // CheckCursorIcon picks its picture each pass: none while the button or Option is down or
    // with Select; over your own tile the robot tool's (the post tool shows none); over an
    // unowned tile next to your post, player 1's post, unless you have no energy; else none.
    const at = [cursor.pos[0], cursor.pos[1] + 2, cursor.pos[2]];
    // The icon is priority 3, so it files after everything else.
    const iconSlot = slots.get(iconThing) ?? 768;
    if (icon === 0x27) add(iconSlot, at, art.posts[lookOf(1).pole].planted, art.postPlace, 1);
    else if (icon) {
      const sheet = robotLists(art, icon)?.[1000]?.sheet;
      if (sheet) { const { img, flip } = robotImage(sheet, 0, 180, viewAngle(cam, at)); add(iconSlot, at, img, sheet, 1, { flip }); }
    }
  }
  // The camera's in-view list (CheckAddToScene sends only type-2 Things, such as text lines,
  // elsewhere; the cursor is type 0x18) is an OrderedCollection sorted by ProjectedZSort: a Thing
  // starts at slot ((int)(65536 · z) + 0x40000001) >> 14 & 0x7ff, z its camera-space z (minus the
  // depth), so 4 slots per unit, back to front, and takes the first free slot from there. A Thing
  // filed later whose slot is taken lands after the ones holding it: at play-1 16020 the cursor,
  // filed last (priority 2), is pushed past a post and a nearer robot and draws over the robot,
  // while at 14490 it gets its own slot behind a post 0.23 units nearer.
  // Every Thing that is woken or always in the scene files, except type 2, whether or not it draws:
  // sensors, player pieces, the Enslaver's arm (Blank.PICR), hidden rectangle markers, and robots
  // IsLocationVisible culls only while drawing. They take slots and push later Things further
  // back (enslaver-2 draw-order.jsonl: 251-276 filed a pass, highest slot 2105).
  // The tool icon files every pass at the cursor, with or without a picture, and FastBoard keys
  // 49151 (its +0x84), so it takes a front slot (selection-3 draw-order.jsonl, 12400-12418).
  const filed = new Set(list.map(s => s.slot));
  const always = t => t.alwaysInScene || t === cursor || t.rectPart || whip.has(t) || t.type === T.PLAYER || t.type === 0x12 || t === iconThing;
  game.world.things.forEach((t, i) => {
    if (!t?.alive || filed.has(i) || t.type === 2 || !(t.woken || always(t))) return;
    if (t.type === 0x12) { list.push({ slot: i, z: -49151, filler: true }); return; }
    const at = t === iconThing && cursor ? cursor.pos : t.pos;
    const f = Math.fround, dx = f(f(at[0]) - f(cam.pos[0])), dz = f(f(at[2]) - f(cam.pos[2]));
    list.push({ slot: i, z: dx * cam.fx + dz * cam.fz, filler: true });
  });
  list.sort((a, b) => a.slot - b.slot);
  const used = new Set();
  for (const s of list) {
    if (s.ground) continue;
    // fctiwz saturates (NaN gives the most negative integer), and a Thing at or behind the camera
    // (z ≥ 0) keys 0.
    const v = Math.trunc(Math.fround(65536 * Math.fround(-s.z)));
    const q = Number.isNaN(v) ? -0x80000000 : Math.max(-0x80000000, Math.min(0x7fffffff, v));
    let i = s.z <= 0 ? 0 : ((((q + 0x40000001) | 0) >> 14) & 0x7ff);
    while (used.has(i)) i++;
    used.add(i);
    s.at = i;
  }
  // Shadows (UnderSprites, filed by a constant far z) draw first, in Thing order.
  list.sort((a, b) => Number(!!b.ground) - Number(!!a.ground) || (a.ground ? 0 : a.at - b.at));
  ctx.save();
  ctx.beginPath(); ctx.rect(VIEW_X, VIEW_Y, VIEW_W, VIEW_H); ctx.clip();
  for (const s of list) {
    if (s.filler) continue;
    const [x, y, d] = s.p, { scale, dx, dy } = s.place, k = (ART_DEPTH * scale) / d;
    if (s.selected) {
      // PieceSprite::AddToScene draws the selection image under the robot, centred on its ground
      // point (mode 0x11): PieceSelector.PICR. PrivateUpdate's SetSelectionFrame picks frame
      // (time >> 3) mod 3 (AnimWorld::ChangeFrame, shift and count from the #Img header) from the
      // time it was passed, the previous pass's; the ring's source rows in bullet-seeds-1's
      // draws.jsonl give frames 1, 0, 1, 2, 0 at 10923, 12185, 12194, 12201, 12208.
      // It passes the robot's own mirror flags (+0x116, +0x117), so the ring flips with the robot
      // (bullet-seeds-1 10923: the Striker 4 and its ring both go through the mirrored scaler).
      const sel = art.selector, ring = sel.frames[((game.lastTime - game.dt) >>> 3) % sel.frames.length];
      drawFrame(ctx, ring, ring, x, y, copyScale(d, sel.scale), true, 0, 0, s.flip);
    }
    for (const u of s.under ?? []) drawFrame(ctx, u.img, u.img, x, y, copyScale(d, u.place.scale), false, u.place.dx, u.place.dy, u.flip);
    const img = s.owner ? tinted(s.img, s.owner) : s.img;
    if (s.img.full) drawFrame(ctx, img, s.img, x, y, copyScale(d, scale), s.center, dx, dy, s.flip);
    else {
      const [ax, ay] = (s.center ? s.img.center : s.img.anchor) ?? [img.width / 2, img.height];
      // Frames outside a sheet: anchored at their bottom centre (positioning mode 0x21), moved by
      // the sheet's offset; a mirrored frame mirrors its anchor.
      drawAt(ctx, img, x + (dx - (s.flip ? img.width - ax : ax)) * k, y + (dy - ay) * k, k, s.flip);
    }
    for (const o of s.over ?? []) drawFrame(ctx, o.img, o.img, x, y, copyScale(d, o.place.scale), false, o.place.dx, o.place.dy, o.flip);
  }
  // TestCursor3dSprite also makes the cursor's outline (Maker class 0x9c, template 0x2a: Arrow
  // Outline Display Control, ArrowOutline.PICR), a type-2 Thing following the cursor. CheckAddToScene
  // sends type-2 Things to the scene's own list instead of the camera's, which draws after it, so
  // the outline shows over anything standing in front of the cursor (bullet-seeds-1 12179, play-1's
  // post at 10463 in energy-gauge-1). It shows the cursor's frame.
  const cur = list.find(s => !s.filler && s.img === arrow);
  if (cur && art.arrowOutline) {
    const o = art.arrowOutline, img = o.frames[arrowAt % o.frames.length], [x, y, d] = cur.p;
    drawFrame(ctx, img, img, x, y, copyScale(d, o.scale), false, o.dx, o.dy, false);
  }
  ctx.restore();
}

// MultiWorld::CopyFrame @ 0x10059550 divides by s = f32(depth / sheet scale), depth being
// Camera::GetScale's f32(f32(z · 2) / 6), and every size and offset it lays out is
// trunc(f32(n / s)) (fitted-rules.md R1: at depth 10.8 a scale-3 sheet's 46 pixels are 40).
const copyScale = (d, scale) => Math.fround(Math.fround(Math.fround(d * 2) / 6) / scale);
const copyLength = (n, s) => Math.trunc(Math.fround(n / s));

// MultiWorld::CopyFrame lays a frame out in whole pixels. The uncropped frame is copyLength(size)
// across, its left edge h − (w >> 1) from the screen point, and its top v − (h >> 1) when centred
// (mode 0x11) or v − h when it stands on the point (mode 0x21). The crop (`frame`'s PNT# place)
// is scaled on its own to copyLength(crop size) and placed copyLength(crop offset + #Img offset)
// inside it; a mirrored frame mirrors its crop's place across the frame. Sprite_gdc::AddToScene
// puts the point's h at the centre plus (int)(x · F / scale), truncated toward zero, and its v at
// the projection truncated plus 1. The hooked draws of bullet-seeds-1 (draws.jsonl) give every
// pulse ring at 12185-12209, the cannonball at 10923, and the posts, the Builder4 and its
// PieceSelector ring at 12185 by this rule. `img` is the frame's pixels, tinted or not.
function drawFrame(ctx, img, frame, x, y, s, center, dx, dy, flip) {
  const L = n => copyLength(n, s);
  const [fw, fh] = frame.full, [cx0, cy] = frame.crop, w = L(img.width), h = L(img.height);
  const cx = flip ? fw - cx0 - img.width : cx0, ox = center ? 0 : dx, oy = center ? 0 : dy;
  const left = CX + Math.trunc(x - CX) - (L(fw) >> 1) + L(cx + ox);
  const top = Math.trunc(y) + 1 - (center ? L(fh) >> 1 : L(fh)) + L(cy + oy);
  const bottom = VIEW_Y + VIEW_H, right = VIEW_X + VIEW_W;
  if (w <= 0 || h <= 0 || top >= bottom || left >= right) return;
  // OffScreen::Copy clips the left edge, then the right: an edge that cuts c pixels drops
  // trunc(c · source / destination) source columns, from the frame's own end on that side, or from
  // the opposite end for a mirrored frame (enslaver-2 12000 and 15000, bullet-seeds-1 14130).
  const cutL = Math.max(0, VIEW_X - left), cutR = Math.max(0, left + w - right);
  if (w - cutL - cutR <= 0) return;
  const sh = shrunk(img, w, h, Math.min(h, bottom - top), cutL, cutR, flip);
  drawAtXY(ctx, sh, left + cutL, top, sh.width, sh.height, flip);
}

// A frame shrunk to w × h the way the original's scalers (ScalePixMapTransparent and its
// variants) do it: they step through the source in 16.16 fixed point, step = X2Fix(src / dst),
// and pixel i reads source pixel (i · step) >> 16. A canvas samples pixel centres and picks
// other ones. When the view's bottom edge leaves only `vis` of the h rows, the scaler gets
// proportionally fewer source rows, rounded up, and spreads them over those (bullet-seeds-1 at
// 12201: 22 of the frame's 90 rows for the 11 of 46 rows left; near robots at the view's foot,
// such as level21-1 13200 and play-1 16440, fit only the rounded-up count). A side edge leaving
// `visW` of the w columns does the same to the columns, from the frame's right end when the cut
// is on the left (`fromRight`).
const shrinks = new WeakMap();
function shrunk(img, w, h, vis, cutL = 0, cutR = 0, mirror = false) {
  let m = shrinks.get(img);
  if (!m) shrinks.set(img, (m = new Map()));
  const key = `${w}x${h}x${vis}x${cutL}x${cutR}x${mirror}`;
  if (m.has(key)) return m.get(key);
  const f = Math.fround, srcH = vis < h ? img.height - Math.trunc(((h - vis) * img.height) / h) : img.height;
  // Columns the left and right cuts drop, in that order; a mirrored frame drops them from the
  // other end of the source.
  const qL = Math.trunc((cutL * img.width) / w), w1 = img.width - qL, d1 = w - cutL;
  const qR = Math.trunc((cutR * w1) / d1), srcW = w1 - qR, visW = d1 - cutR;
  const x0 = mirror ? qR : qL;
  const src = img.getContext('2d').getImageData(0, 0, img.width, img.height).data;
  const out = document.createElement('canvas');
  out.width = visW; out.height = vis;
  const x = out.getContext('2d'), d = x.createImageData(visW, vis);
  // The normal scaler steps 16.16 by X2Fix(f32(source / destination)); the mirrored one
  // (0x1004fb50) adds the float32 step to a float32 accumulator and truncates it.
  const cols = [], rows = [];
  if (mirror) {
    const stx = f(srcW / visW), sty = f(srcH / vis);
    for (let i = 0, a = 0; i < visW; i++, a = f(a + stx)) cols.push(Math.trunc(a));
    for (let j = 0, a = 0; j < vis; j++, a = f(a + sty)) rows.push(Math.trunc(a));
  } else {
    const sx = Math.round(f(srcW / visW) * 65536), sy = Math.round(f(srcH / vis) * 65536);
    for (let i = 0; i < visW; i++) cols.push(Math.floor((i * sx) / 65536));
    for (let j = 0; j < vis; j++) rows.push(Math.floor((j * sy) / 65536));
  }
  for (let j = 0; j < vis; j++) {
    const r = Math.min(img.height - 1, rows[j]);
    for (let i = 0; i < visW; i++) {
      const a = (r * img.width + Math.min(img.width - 1, x0 + cols[i])) * 4, b = (j * visW + i) * 4;
      for (let q = 0; q < 4; q++) d.data[b + q] = src[a + q];
    }
  }
  x.putImageData(d, 0, 0);
  m.set(key, out);
  return out;
}

// Draws an image scaled by k with its top left at (left, top), mirrored when flip is set.
function drawAt(ctx, img, left, top, k, flip) { drawAtXY(ctx, img, left, top, img.width * k, img.height * k, flip); }
function drawAtXY(ctx, img, left, top, w, h, flip) {
  if (!flip) { ctx.drawImage(img, left, top, w, h); return; }
  ctx.save(); ctx.translate(left + w, top); ctx.scale(-1, 1);
  ctx.drawImage(img, 0, 0, w, h);
  ctx.restore();
}

// The Console art covers the window above the view. Under it, the 640 × 36 strip from row 134 is
// opaque too: the original copies ConsoleStrip.PICR (the Console's own rows there), the spring
// ball and RobotNames.PICR over the view each pass (hacker-1 console-draws.jsonl). Below the
// strip the Console's black is see-through.
const STRIP_H = 36;
function consoleOverlay(art) {
  if (art.consoleOverlay) return art.consoleOverlay;
  const c = document.createElement('canvas');
  c.width = art.console.width; c.height = art.console.height;
  const x = c.getContext('2d');
  x.drawImage(art.console, 0, 0);
  x.drawImage(art.robotNames, 501, STRIP_Y);
  const top = STRIP_Y + STRIP_H, d = x.getImageData(0, top, c.width, c.height - top), p = d.data;
  for (let i = 0; i < p.length; i += 4) if (p[i] + p[i + 1] + p[i + 2] < 24) p[i + 3] = 0;
  x.putImageData(d, 0, top);
  return (art.consoleOverlay = c);
}

// UI sprites step like Controller::CheckNextStep: each 5-tick step lasts until the first pass
// at or after its end, at most one step per pass, and the next step's 5 ticks count from that
// pass. So at the emulator's 14 ticks per pass they change on every pass. State is kept per level
// and advances once per new game.frame, since the page draws more often than the game steps.
const uiAnims = new WeakMap();
function stepper(game, key, start, ticks = 5) {
  if (!uiAnims.has(game.board)) uiAnims.set(game.board, new Map());
  const all = uiAnims.get(game.board);
  if (levelPass(game) < 1) return { a: { ...start }, due: false };
  let a = all.get(key);
  if (!a) all.set(key, a = { ...start, next: game.lastTime + ticks, pass: game.frame });
  const due = a.pass !== game.frame && game.lastTime >= a.next;
  a.pass = game.frame;
  if (due) a.next = game.lastTime + 5;
  return { a, due };
}

// A looping UI animation list, as [ticks, frame] steps, stepped like the sprites above: the
// frame it shows this pass.
function loopFrame(game, key, steps, start = 0) {
  const { a, due } = stepper(game, key, { i: start }, steps[start][0]);
  if (due) { a.i = (a.i + 1) % steps.length; a.next = game.lastTime + steps[a.i][0]; }
  return steps[a.i][1];
}
// Spring Controller and Spring Ball Controller's Alst 1000. The spring sits at screen (61, 242),
// under the red pipe; the spring ball fills x 418-501 of the 640 × 36 strip under the Console,
// between ConsoleStrip and RobotNames (hacker-1 console-draws.jsonl). Both copy opaque (mode 0).
// Both are made during level setup, so their first 5-tick step has run out by the level's first
// pass, whose lastTime covers the load, and CheckNextStep moves them one step in on it: the spring
// ball shows that step, while the Console repaint covers the spring's. From there they step once a
// pass (gridz-reference.md, "A level's first pass repaints the console background").
const SPRING = [[5, 0], [5, 1], [5, 2], [5, 3], [5, 2], [5, 1]];
const SPRING_BALL = [[8, 0], [8, 1], [8, 2], [6, 3], [6, 2], [8, 1]];
// Green Dots is made at level setup, so its first 5-tick step is already due on the level's first
// pass, whose dt covers the load: it shows frame 1 there (play-1 9649).
// A frame index that steps once every pass, showing 1 on a level's first: the cursor's Cursor
// Control, whose nextStepTime stays 1 (its frame matches at all six play-1 game ticks).
function everyPass(game, key, n) {
  const { a } = stepper(game, key, { i: 0 });
  if (a.seen !== game.frame) { a.seen = game.frame; a.i = (a.i + 1) % n; }
  return a.i;
}
function cycle(game, key, n) {
  const { a, due } = stepper(game, key, { i: 1 % n });
  if (due) a.i = (a.i + 1) % n;
  return a.i;
}
// A palette door (Button Door Control): frame 0 is shut and 8 open. Alst 1001 opens it through
// frames 0 to 8 and Alst 1002 shuts it through 8 to 0, 5 ticks a frame. The door's timer
// (20 to 50 ticks) has always run out on a level's first pass, whose dt covers the level load,
// so every door starts opening then. Once a list ends, the door shuts on that same pass if its
// button is unaffordable or empty (CheckButtonDoor), or opens if a shut one became affordable;
// a door in motion finishes first. Matches play-1 frames-level-start pass by pass.
function doorFrame(game, i, want) {
  const { a, due } = stepper(game, `door${i}`, { opening: true, k: 0 });
  if (due) {
    if (a.k < 8) a.k++;
    else if (a.opening !== want) { a.opening = want; a.k = 0; }
  }
  return a.opening ? a.k : 8 - a.k;
}

// A palette button's look (PGButtonController, its Button Control script): frame 0 at rest, frame
// 3 while the mouse holds it down (state 0x579), and once clicked (ClickSelf: 0x579 then 0x57b)
// Alst 1002 loops, 10 ticks a step: frames 0-3 for Select, 0 1 2 3 2 1 for the others.
// StartButtonAnimation (method 0x532) stops the button animating before (state 0x7d2, frame 0),
// as CloseDoor does when the button's door shuts. A click lands in Game::Update, after the
// pass's draw, so the loop's first step shows on the next pass (hacker-1 12900's Select, level21-1
// 18000's Post). CheckPaletteButtons' own click on Post goes through ClickSelf too.
const LOOP = { select: [0, 1, 2, 3], other: [0, 1, 2, 3, 2, 1] }, presses = new WeakMap();
function buttonPress(game) {
  let st = presses.get(game.board);
  // A level starts with its Post button already clicked, so the loop steps from the first pass
  // (play-1 10530, hacker-1 10500 and its level 2 at 14700).
  if (!st) presses.set(game.board, st = { pass: -1, button: game.palette.find(b => b.tool === game.tool), k: 0, next: 0, held: null, tool: game.tool, shown: null });
  if (st.pass === game.frame) return st;
  st.pass = game.frame;
  // The loop steps in UpdateThings, before the draw.
  if (st.button && game.lastTime >= st.next) {
    st.k = (st.k + 1) % LOOP[buttonTool(st.button) === 'select' ? 'select' : 'other'].length;
    st.next = game.lastTime + 10;
  }
  // What this pass draws: the held button shows frame 3, and like a click, a mouse-down on it shows
  // from the next pass (selection-3: Select pressed in the 12344 pass first shows held at 12351).
  st.shown = { button: st.button, k: st.k, held: st.held, tool: st.tool };
  // A button whose door shuts this pass (its robot now unaffordable) still shows its loop frame
  // on this pass and stops from the next (hacker-1 10860, enslaver-1 13380, just after a buy).
  if (st.button && !st.button.active) st.button = null;
  const released = st.held && !game.pressed ? st.held : null;
  const auto = !released && game.tool !== st.tool ? game.palette.find(b => b.tool === game.tool) : null;
  const clicked = released ?? auto;
  if (clicked && clicked.tool !== null) { st.button = clicked; st.k = 0; st.next = game.lastTime + 10; }
  st.held = game.pressed; st.tool = game.tool;
  return st;
}
function buttonFrame(press, button, tool) {
  const { shown } = press;
  if (shown.held === button) return 3;
  if (shown.button !== button) return 0;
  return LOOP[tool === 'select' ? 'select' : 'other'][shown.k];
}

// Tool palette on the console's lower pipe: the engine's MakePalette buttons, 32 pixels apart
// from x 82. Offline they are Select, Post, builder 1, striker 1, hacker 1, then empty slots on
// every level (level18-1 shows the saw), and a button's door opens while it is active.
const PALETTE_X = 82, PALETTE_Y = 137;
const buttonTool = b => (b.tool === TOOL_SELECT ? 'select' : b.tool === null ? undefined : toolType(b.tool));

// The gauges' top left corners: their rects in hacker-1 console-draws.jsonl, which are in screen
// coordinates, less the 20-pixel menu bar.
const GAUGES = [[5, 454], [29, 443], [55, 436], [81, 437], [108, 446]], gaugeFrames = new WeakMap();
function drawHud(ctx, game, art, ui) {
  ctx.drawImage(consoleOverlay(art), 0, 0);
  // The coil left of the red ball is five AnimGauges (PowerGridGame::MakeGuages) over the
  // Console art. Every pass each copies its BaseGuage.PICR frame into a 76 × 16 offscreen, lays
  // Guage.PICR's current frame over it (transparent), and copies that to the window. The Guage
  // frame steps once per pass toward trunc(ratio · 7), drawing 1, 2, 3 on a level's first three
  // passes (hacker-1 gauges.jsonl). CheckGuages sets the ratios (game.gauges); with the post or
  // select tool they are 0.5.
  // The ring, gauges, gauge bars, ball, YellowRingTop and YellowRingRight and the spring draw
  // straight to the window every pass. On a level's first pass (Game+0x269) Render then calls
  // PGScene::RenderBackground, which copies the clean Console offscreen (with the hooks
  // MakePlayerHooks stamped into it) over the window, before the view and the radar. So that pass
  // shows none of those pieces (fitted-rules.md R10; play-1 9660), while the strip, which goes
  // through the view, shows.
  const pass = levelPass(game), first = pass <= 1;
  let g = gaugeFrames.get(game.board);
  if (!g) gaugeFrames.set(game.board, g = { pass: 0, frames: GAUGES.map(() => 0) });
  if (pass >= 1 && g.pass !== pass) {
    g.pass = pass;
    g.frames = g.frames.map((f, i) => f + Math.sign(Math.trunc(Math.fround(game.gauges[i] * art.gauges.length)) - f));
  }
  const spring = loopFrame(game, 'spring', SPRING, 1);
  if (!first) ctx.drawImage(art.spring[spring], 242, 41);
  ctx.drawImage(art.springBall[loopFrame(game, 'springBall', SPRING_BALL, 1)], 418, STRIP_Y);
  // The yellow ring round the red ball goes over the spring ball (mode 0x24): its bottom piece 36
  // rows into the strip's offscreen at x 502, and its top piece straight to the window at screen
  // (-36, 471), so only its last row shows. Its right-hand pieces fall past x 640.
  ctx.drawImage(art.yellowRingBottom, 502, STRIP_Y + 36);
  if (!first) quads(ctx, art.yellowRingTop, 471, -56);
  // The right-hand pieces show only in screen modes 5 and 6. YellowRingRight goes to the window at
  // (640, −33) (hacker-1 console-draws.jsonl). YellowRingBottomRight is at (640, 0x84) in mode 4, but
  // MakePalette puts it 1 row above the strip in modes 5 and 6 (screen-mode5-1 14010), which also
  // close the strip's ends past the Console with Black80.PICR or Black160.PICR at (−shift, 134) and
  // (640, 134), under the ring.
  if (MODE > 4) {
    if (!first) quads(ctx, art.yellowRingRight, 640, -33);
    ctx.drawImage(art.stripEnds[MODE], -SHIFT, STRIP_Y);
    ctx.drawImage(art.stripEnds[MODE], 640, STRIP_Y);
    ctx.drawImage(art.yellowRingBottomRight, 640, STRIP_Y - 1);
  }
  if (!first) GAUGES.forEach(([top, left], i) => {
    ctx.drawImage(art.gaugeBases[i], left, top);
    ctx.drawImage(art.gauges[Math.min(g.frames[i], art.gauges.length - 1)], left, top);
  });
  // Palette (MakePalette): ten buttons, each under a door 3 pixels above it that slides up to
  // open (doorFrame). Over them the Green Dots highlight, 1 pixel below the chosen button,
  // alternates its two 5-tick frames. Like the button loop it moves on the pass after the click
  // that changes the tool (enslaver-1 13380 still marks the Saw after the purchase that put the
  // post tool back; hacker-1 10860).
  const press = buttonPress(game);
  game.palette.forEach((button, i) => {
    const x = PALETTE_X + 32 * i, tool = buttonTool(button);
    if (tool !== undefined && art.buttons[tool]) ctx.drawImage(art.buttons[tool][buttonFrame(press, button, tool)], x, PALETTE_Y);
    if (typeof tool === 'number' && tool !== 0x27) robotLists(art, tool); // load before the ball shows it
    ctx.drawImage(art.doors[doorFrame(game, i, tool !== undefined && button.active)], x, PALETTE_Y - 3);
  });
  const chosen = game.palette.findIndex(b => b.tool === press.shown.tool);
  const dots = art.greenDots[cycle(game, 'dots', 2)];
  if (chosen >= 0) ctx.drawImage(dots, PALETTE_X + 32 * chosen, PALETTE_Y + 1);
  // Radar (Board::DrawMap) at (0x120, 5): one cell per tile in the owner's colour, unowned ones
  // included. The MapLocation sprite follows your piece (CreateMapLocation in NewPlayer), centred
  // on 128 · its tile / board size. Sprites clip to AlignWorld::GetPortRect, the 128 × 128 map less
  // its bottom row (+0xa6 = 1; play-1 9690 at the home edge shows only the diamond's top two rows).
  const b = game.board, N = b.N, cell = Math.floor(128 / N);
  for (let tz = 0; tz < N; tz++) {
    for (let tx = 0; tx < N; tx++) {
      const o = b.getTileOwner(tx, tz);
      if (o === 0xfe) continue;
      ctx.fillStyle = mapColor(o);
      ctx.fillRect(288 + tx * cell, 5 + tz * cell, cell, cell);
    }
  }
  // On the first pass it still shows the piece's start in the far corner tile, since
  // MovePlayerToHomeTile runs after that pass's updates (play-1 9660).
  const [mx, mz] = first ? [N - 1, N - 1] : world2Tile(game.human.pos), loc = art.mapLocation;
  ctx.save(); ctx.beginPath(); ctx.rect(288, 5, 128, 127); ctx.clip();
  ctx.drawImage(loc, 288 + Math.trunc((128 * mx) / N) - (loc.width >> 1), 5 + Math.trunc((128 * mz) / N) - (loc.height >> 1));
  // Hacker blips (MakeHackerBlip) sit at the same kind of point, centred like the marker
  // (inferred; no capture shows one), showing HackerBlip.PICR's frame for their step.
  for (const t of game.world.each()) {
    if (!t.blip || !art.blip) continue;
    const img = art.blip[t.controller.step()[6]];
    ctx.drawImage(img, 288 + t.pos[0] - (img.width >> 1), 5 + t.pos[1] - (img.height >> 1));
  }
  ctx.restore();
  // One gauge per player (ComputeBarLocation): the bar hangs from row 36 by the percent owned,
  // with the energy below it in Tiny Monaco digits. MakePlayerHooks stamped each player's hook
  // (STR# 2000) into the Console at the top of its bar, 7 pixels left of it, and in a percent game
  // Line.PICR at (54, 36) plus the target's share of the bar's 89 rows.
  const n = game.players.length, step = Math.floor(114 / n), hookX = 0xb9 - (step >> 1) - 16;
  for (const p of game.players) {
    const hook = art.hooks[lookOf(p.owner).name];
    if (hook) ctx.drawImage(hook, hookX - (p.owner - 1) * step, 0);
  }
  if (game.target && art.line) ctx.drawImage(art.line, 0x36, 0x24 + Math.floor((89 * game.target) / 100));
  if (!first) for (const p of game.players) {
    const x = hookX + 7 - (p.owner - 1) * step;
    // VerticalGuageDirect::AddToScene slides the bar up by trunc(f32(89 · (100 − pct)) / 100) of its
    // 89 rows, and DrawScore puts the digits 2 rows below what shows.
    // A player that has lost shows an empty gauge and no digits, from the pass after the one that
    // knocked it out, like the rest of the console (enslaver-2 13800's players 3, 9 and 10, whose
    // bars are empty though their last percent was 1; hacker-1's loser at 13200).
    const lost = sincePass(game, `lost${p.owner}`, !!p.hasLost);
    const pct = lost ? 0 : Math.max(0, Math.min(100, p.pct));
    const bottom = 36 + 89 - Math.trunc(Math.fround(Math.fround(89 * (100 - pct)) / 100));
    const bar = art.bars[lookOf(p.owner).name];
    ctx.save(); ctx.beginPath(); ctx.rect(x, 36, 8, bottom - 36); ctx.clip();
    ctx.drawImage(bar, x, bottom - bar.height);
    ctx.restore();
    // The gauge copies all 89 rows, black below the bar, over the top of the hook (hacker-1 12900).
    // The hook shows only on a level's first pass (play-1 9660).
    ctx.fillStyle = '#000';
    ctx.fillRect(x, bottom, 8, 36 + 89 - bottom);
    if (lost) continue;
    String(Math.min(p.gauge, 99999)).split('').forEach((ch, i) => ctx.drawImage(art.digits[+ch], x, bottom + 2 + 6 * i));
  }
  // The ball copies to the window after the coil gauges, over the top gauge's corner; a capture
  // view that shows a gauge from a later pass than the ball needs the gauge as it was before.
  ui.beforeBall?.(ctx);
  if (!first) drawBall(ctx, game, art);
  // ShowLevelSummery @ 0x10041030 adds the level line only for a saved campaign (+0xbc6); a Custom
  // Level game has none (custom-level-1).
  if (!ui.custom) textLine(ctx, art, ui.texts?.level ?? `Level ${game.level + 1}`, 0x26, STRIP_Y + 0x2c, 0, YELLOW, 'geneva9b', false, TEMPLATE_CHARS);
  // The token ring is covered on the first pass too, so the Console's ENERGY lettering shows. The
  // help line (MakeHelpLine at (50, 20) in the view, mode 0x20: bottom left) is a TextBackground
  // whose InitFromFile sets its text to its template's name, "None". CheckHelpLine, which runs
  // after each pass's render, is the first to call SetText, so only the first pass shows "None"
  // (gridz-reference.md, "A level's first pass repaints the console background").
  drawTokens(ctx, game, art, !first, ui.texts?.tokens);
  if (first) textLine(ctx, art, 'None', 50 - SHIFT, STRIP_Y + 20, 0x20, YELLOW);
}

// Text (TextBackground::SetText). A line draws into its own offscreen, ⌊size · (length + 1) · 2/3⌋
// wide (length at least minChars: see TEMPLATE_CHARS) and size + ⌊(size + 1)/2⌋ tall, with its baseline ⌊size/2⌋ above the bottom and its pen at
// the left, or, in positioning mode 0x11, at ⌊width/2⌋ − ⌊StringWidth/2⌋. It draws the string at
// (+1, +1) in black first, then in its colour. The offscreen sits at the point by the mode: its
// low digit 0 puts the left edge there and 1 the middle; its high digit 0 the top, 1 the middle
// and 2 the bottom. Lines are Geneva 9 bold (TextBackground's default) unless SetTextTraits says
// otherwise. Geneva 9, 12 and 18 bold come from the font (game/tools/extract-geneva.py); Monaco 12 and
// Geneva 36 are measured from captures (game/tools/extract-glyphs.py), and a character they don't
// show yet falls back to a browser font.
const YELLOW = '#ffff00', RED = '#ff0000', GREEN = '#00ff00';
// The offscreen grows to fit each SetText and never shrinks, and many lines are first given their
// template's "This is a long string to make sure": the level label and the token count keep its
// 210-pixel port, so a longer count only clips at its edges (digits-1's StringWidth log: port 210
// for "1234567890", which a 66-pixel port would cut at the left).
const TEMPLATE_CHARS = 34;
const FONT_SIZE = { geneva9b: 9, geneva12b: 12, monaco12b: 12, geneva18b: 18, geneva36b: 36 };
const glyphCanvases = new Map();
function glyphCanvas(g, color) {
  const key = `${color}${g.rows.join('/')}`;
  let c = glyphCanvases.get(key);
  if (!c) {
    c = document.createElement('canvas');
    c.width = g.rows[0]?.length || 1; c.height = g.rows.length || 1;
    const x = c.getContext('2d');
    x.fillStyle = color;
    g.rows.forEach((row, y) => [...row].forEach((v, i) => { if (v === '#') x.fillRect(i, y, 1, 1); }));
    glyphCanvases.set(key, c);
  }
  return c;
}
function textLine(ctx, art, text, x, y, mode, color, font = 'geneva9b', underline = false, minChars = 0) {
  const size = FONT_SIZE[font], glyphs = art.glyphs[font] ?? {};
  const fallback = `bold ${size}px ${font.startsWith('monaco') ? 'Monaco, Menlo, monospace' : 'Geneva, Verdana, sans-serif'}`;
  ctx.font = fallback;
  const advance = ch => {
    const g = glyphs[ch];
    return g ? g.adv ?? g.lb + (g.rows[0]?.length ?? 0) + 1 : Math.round(ctx.measureText(ch).width);
  };
  const w = Math.trunc((size * (Math.max(text.length, minChars) + 1) * 2) / 3), h = size + Math.trunc((size + 1) / 2);
  const left = x - ((mode & 0xf) === 1 ? w >> 1 : 0), top = y - [0, h >> 1, h][mode >> 4];
  // StringWidth adds each glyph's own width (`sw`, game/tools/extract-geneva.py): the drawn advance
  // below 12 points, the smoothed outline font's from 12 up (MacWindow::DrawString turns smoothing
  // off only to draw).
  const width = [...text].reduce((n, ch) => n + (glyphs[ch]?.sw ?? advance(ch)), 0);
  const pen = left + (mode === 0x11 ? (w >> 1) - (width >> 1) : 0), base = top + h - (size >> 1);
  ctx.save();
  ctx.beginPath(); ctx.rect(left, top, w, h); ctx.clip();
  for (const [dx, c] of [[1, '#000000'], [0, color]]) {
    let px = pen + dx;
    for (const ch of text) {
      const g = glyphs[ch];
      if (g?.rows.length) ctx.drawImage(glyphCanvas(g, c), px + g.lb, base + dx + g.top);
      else if (!g) { ctx.fillStyle = c; ctx.fillText(ch, px, base + dx); }
      px += advance(ch);
    }
    // QuickDraw's underline: the row under the baseline across the string, broken a pixel either
    // side of any descender crossing it (menus-1 31840's column headings).
    if (underline) {
      const gap = new Set();
      let gx = pen + dx;
      for (const ch of text) {
        const g = glyphs[ch];
        g?.rows.forEach((row, r) => { if (base + g.top + r === base + 1) [...row].forEach((v, i) => { if (v === '#') for (const d of [-1, 0, 1]) gap.add(gx + g.lb + i + d); }); });
        gx += advance(ch);
      }
      ctx.fillStyle = c;
      for (let ux = pen + dx; ux < pen + dx + width; ux++) if (!gap.has(ux)) ctx.fillRect(ux, base + dx + 1, 1, 1);
    }
  }
  ctx.restore();
}

// The scanner ball (RedBallDirect, an AnimGauge at (524, 19)) shows the tool. When the tool
// state changes (method 0x515, SetGuages), NextInsideImage shuts the ball, one RedBall frame per
// pass, unless the new tool's picture is already inside. CheckDoors swaps the picture in once
// the ball is shut and opens it again to frame 6. The Select tool has no picture, so the ball
// just shuts. A level starts with the Post tool and an empty, shut ball. While open, the ball
// draws RedBallBase, then the picture's frame scaled by SetInsideScale (the latest tool's: 0.9
// for the post, 0.7 builders, 0.6 strikers, 0.55 hackers, from PTR_DAT_100ab1c4 + 0x94..0xa0;
// see ballScale) and centred
// on the ball's middle 64 × 64 (InsetRect by w/8 + w/16), trimmed as ballAxis says, then the
// ball frame, whose middle is clear. DrawInsideRobot steps the picture's frame every pass once a picture is in, shut or
// not, from 0 up to its last and back (scanner-1, pass by pass). A robot's picture is its control's sheet (MakeObjectTemplates); the post's is player
// 1's power pole (+0xa52).
const BALL_X = 524, BALL_Y = 19, BALL_OPEN = 6, BALL_INSET = 18, BALL_SIDE = 64;
const balls = new WeakMap();
// SetGuages sets the scale from the tool on every change, even when the picture stays, so a
// builder left inside after a purchase reverts the tool to Post draws at the post's 0.9
// (play-1 13290 and 14490). Select's is 1.0, as is the ball's own default.
const ballScale = type => (type === 0x27 ? 0.9 : type ? [0.7, 0.6, 0.55][Math.floor((type - 0x28) / 5)] : 1);
// DrawInsideRobot sizes the picture's (trimmed) frame along each axis in whole pixels:
// s = trunc(f32(n · scale)), centred on 50 in the ball's 100 × 100 offscreen. A frame scaled past
// the 64-pixel inset loses t = (s − 64) >> 1 pixels from each side, s − 2t remain, and the
// source loses trunc(f32(t / scale)) pixels a side; so a drawn frame can end at 83. Returns
// [dst offset, dst size, src offset, src size]; fits every draw in scanner-1's and
// bullet-seeds-1's scanner-inside.jsonl.
const f32 = Math.fround;
function ballAxis(n, scale) {
  const k = f32(scale), s = Math.trunc(f32(n * k)), t = s > BALL_SIDE ? (s - BALL_SIDE) >> 1 : 0;
  const st = t ? Math.trunc(f32(t / k)) : 0, d = s - 2 * t;
  return [BALL_INSET + (BALL_SIDE >> 1) - (d >> 1), d, st, n - 2 * st];
}
const ballCrops = new WeakMap();
function ballCrop(img, x, y, w, h) {
  if (!x && !y && w === img.width && h === img.height) return img;
  let m = ballCrops.get(img);
  if (!m) ballCrops.set(img, (m = new Map()));
  const key = `${x},${y},${w},${h}`;
  if (!m.has(key)) {
    const c = document.createElement('canvas');
    c.width = w; c.height = h;
    c.getContext('2d').drawImage(img, -x, -y);
    m.set(key, c);
  }
  return m.get(key);
}
const ballPicture = (art, type) => (type === 0x27 ? art.posts[lookOf(1).pole]?.frames : robotLists(art, type)?.[1000]?.sheet.frames);
function drawBall(ctx, game, art) {
  let b = balls.get(game.board);
  if (!b) balls.set(game.board, b = { tool: game.tool, next: game.tool, scale: 1, inside: null, pending: null, k: 0, target: 0, frame: 0, up: false, pass: game.frame });
  if (b.pass !== game.frame) {
    b.pass = game.frame;
    // SetGuages runs after the ball has drawn (scanner-1), so the ball reacts to the tool as the
    // previous pass left it, one change per pass: level21-1's press on a closed button at 11259
    // and CheckPaletteButtons putting Post back the next pass both reach it, so it opens on the
    // post. bullet-seeds-1's passes 12170-12205 show RedBall frames 5 down to 1 (passes.jsonl).
    const tool = b.next;
    b.next = game.tool;
    if (tool !== b.tool) {
      b.tool = tool;
      const next = toolType(tool) ?? null;
      b.scale = ballScale(next);
      if (next !== b.inside) { b.target = 0; b.pending = next; }
    }
    b.k += Math.sign(b.target - b.k);
    if (b.k === 0 && b.target === 0 && b.pending) {
      b.inside = b.pending; b.pending = null; b.frame = 0; b.up = false; b.target = BALL_OPEN;
    }
    if (b.inside) {
      const n = ballPicture(art, b.inside)?.length ?? 1;
      b.frame += b.up ? 1 : -1;
      if (b.frame < 0) { b.frame = 0; b.up = true; } else if (b.frame >= n) { b.frame = n - 1; b.up = false; }
    }
  }
  // RedBallDirect::AddToScene (AnimGauge::AddToScene) redraws its 100 × 100 offscreen whole every
  // pass, open or shut: RedBallBase as an opaque copy, then DrawInsideRobot's current picture
  // whenever one is set, then the RedBall frame in mode 0x24 (hacker-1 13200's shut ball shows
  // the picture through its rim; a level starts with none, so only the base shows).
  if (!b.off) { b.off = document.createElement('canvas'); b.off.width = b.off.height = 100; }
  const o = b.off.getContext('2d');
  o.imageSmoothingEnabled = false;
  o.drawImage(tinted(art.ballBase, 1), 0, 0);
  const frames = b.inside && ballPicture(art, b.inside);
  const img = frames?.[Math.min(b.frame, frames.length - 1)];
  if (img) {
    const [x, w, sx, sw] = ballAxis(img.width, b.scale), [y, h, sy, sh] = ballAxis(img.height, b.scale);
    o.drawImage(shrunk(ballCrop(img, sx, sy, sw, sh), w, h, h), x, y);
  }
  o.drawImage(tinted(art.ball[b.k], 1), 0, 0);
  ctx.drawImage(b.off, BALL_X, BALL_Y);
}

// Token display (NewPlayer's EnergyBarDirect, fed by UIPGController::PrivateChange): the
// EnergyRingBase picture with TOKENS on the left pipe, and a yellow ring that slides up it. The
// ring shows ⌊10 · tokens / 180⌋ of EnergyRings' frames, each moved down by RING_DROP, and its
// shown frame steps one per draw toward that. Below it the count is yellow text centred at
// (36, 20) in the view: the tokens, then " + " and the captured ones when there are any
// (PlayerPieceSprite +0x184 and +0x186).
const RING_X = 6, RING_Y = 36, RING_DROP = [66, 66, 56, 51, 41, 31, 21, 16, 6, 0], RING_RANGE = 180;
const ringFrames = new WeakMap();
// `text`, when given, replaces the count's string (a capture that pokes it: see showCaptureTicks).
function drawTokens(ctx, game, art, ring, text) {
  const pl = game.human, have = pl.tokens ?? 0, captured = pl.tokensCaptured ?? 0;
  // EnergyBarDirect::AddToScene @ 0x10086d10 steps the shown frame once per draw toward
  // trunc(f32(tokens / 180) · 10), so only on passes that draw it (fitted-rules.md R8).
  const n = art.rings.length, target = Math.max(0, Math.min(n - 1, Math.trunc(Math.fround((have + captured) / RING_RANGE) * 10)));
  let st = ringFrames.get(game.board);
  if (!st) ringFrames.set(game.board, st = { frame: 0, pass: -1 });
  if (ring && st.pass !== game.frame) { st.pass = game.frame; st.frame += Math.sign(target - st.frame); }
  const frame = st.frame;
  if (ring) {
    ctx.drawImage(art.ringBase, RING_X, RING_Y);
    ctx.drawImage(art.rings[frame], RING_X, RING_Y + RING_DROP[frame]);
  }
  textLine(ctx, art, text ?? (captured ? `${have} + ${captured}` : `${have}`), 36, STRIP_Y + 20, 0x11, YELLOW, 'geneva9b', false, TEMPLATE_CHARS);
}

// A Console piece copied 1:1 to the window in transparent mode 0x24 goes through
// PixMapCopy8to16_Transparent @ 0x1005bbb0, which writes whole groups of 4 source pixels per row
// (width >> 2 passes) and never the remainder, so its last width & 3 columns don't show:
// YellowRingTop's 169 give 168, YellowRingRight's 53 give 52 (screen-mode6-2). Neither piece is
// clipped at the window's sides, so the width is the frame's.
function quads(ctx, img, x, y) {
  const w = img.width & ~3;
  ctx.drawImage(img, 0, 0, w, img.height, x, y, w, img.height);
}

const buffers = new WeakMap();
// A pass draws in two parts, as the original does: the view at the engine's render point
// (Game.step's draw), and the Console, whose pieces go straight to the window later in the pass,
// once the pass is over (CheckPaletteButtons, CheckGameOver and CheckGuages have run).
export function render(ctx, game, art, ui) { renderView(ctx, game, art, ui); renderConsole(ctx, game, art, ui); }
export function renderConsole(ctx, game, art, ui) { ctx.save(); ctx.translate(OX, OY); drawHud(ctx, game, art, ui); ctx.restore(); }
// The Console pieces that go straight to the screen above the window: YellowRingTop and, in modes
// 5 and 6, YellowRingRight reach up over the Mac menu bar, covering its right end and the clock
// while the game runs (play-1, screen-mode5-1, screen-mode6-2; menus-2 shows the bar whole only
// while paused). `ctx` is the menu bar's, in screen coordinates, and only its 20 rows take them.
// Like the rest of these pieces, the level's first pass doesn't show them.
export function renderMenuBarConsole(ctx, game, art) {
  if (levelPass(game) < 2) return;
  ctx.save();
  ctx.beginPath(); ctx.rect(0, 0, ctx.canvas.width, 20); ctx.clip();
  ctx.translate(OX, OY + 20);
  quads(ctx, art.yellowRingTop, 471, -56);
  if (MODE > 4) quads(ctx, art.yellowRingRight, 640, -33);
  ctx.restore();
}
export function renderView(ctx, game, art, ui) {
  if (buffers.get(ctx)?.data.width !== VIEW_W || buffers.get(ctx).data.height !== VIEW_H) {
    const data = ctx.createImageData(VIEW_W, VIEW_H);
    buffers.set(ctx, { data, u32: new Uint32Array(data.data.buffer) });
  }
  const buf = buffers.get(ctx);
  ctx.imageSmoothingEnabled = false;
  ctx.fillStyle = '#000';
  ctx.fillRect(0, 0, W, H);
  const cam = cameraPose(game);
  drawGround(ctx, game, art, cam, buf);
  drawSprites(ctx, game, art, ui, cam);
  // CheckGameOver sets the result after the draw, so the summary shows from the next pass.
  if (game.result) drawSummary(ctx, game, art, ui.texts?.summary);
}

// ShowGameSummery (Game Control state 0x359, method 0x1b0) first draws in the pass after the one
// whose CheckGameOver ends the game, and leaves the scene running behind it. hacker-1 ends in its
// 12866 pass: frame 12900 still shows the running board and the loser's gauge digits (its radar
// square is already gone), and the summary and the digits change with the 13093 pass. Points are in the view, x from its middle (320): signs
// centred on y 0xff, done at −100 and next level (a win) or try again at +100; the message
// centred on y 0x4b in red Geneva 12 bold; on a win, labels at −100 in Geneva and values at +100
// in Monaco (font 4), both 12 bold, on rows 0x73, 0x9b and 0xc3 (hacker-1 13200, enslaver-2
// 15330). Values: GetTokens' collected (+0x186) with what is
// left of the level's tokens, collected plus carried (+0x184), and GetPercentOwned (+0xa6).
export function summaryButtons(game, art) {
  const s = art.summary, y = VIEW_Y + 0xff;
  return [['done', s.done, CX - 100, y], game.result.winner === 1 ? ['next', s.next, CX + 100, y] : ['again', s.again, CX + 100, y]]
    .map(([name, img, x]) => ({ name, img, left: x - (img.width >> 1), top: y - (img.height >> 1) }));
}

// `poked` replaces the lines' numbers where a capture pokes them (capture-game.js's texts.summary).
function drawSummary(ctx, game, art, poked = {}) {
  const text = art.summary.text, win = game.result.winner === 1;
  for (const b of summaryButtons(game, art)) ctx.drawImage(b.img, b.left, b.top);
  textLine(ctx, art, text[win ? 0 : 1], CX, VIEW_Y + 0x4b, 0x11, RED, 'geneva12b');
  if (!win) return;
  const pl = game.human, collected = pl.tokensCaptured ?? 0, carried = pl.tokens ?? 0, total = game.settings.tokens;
  const p = poked, shown = p.collected ?? collected;
  const values = [(p.split ?? collected !== total) ? `${shown}  (${p.left ?? total - collected} left on board)` : `${shown}`,
    `${p.total ?? carried + collected}`, `${p.percent ?? Math.trunc(pl.pct)}`];
  [0x73, 0x9b, 0xc3].forEach((y, i) => {
    textLine(ctx, art, text[2 + i], CX - 100, VIEW_Y + y, 0x10, YELLOW, 'geneva12b');
    textLine(ctx, art, values[i], CX + 100, VIEW_Y + y, 0x10, YELLOW, 'monaco12b');
  });
}

// The Toolbots loading picture (StartGame shows it while a level is set up).
export function renderLoading(ctx, picture) {
  ctx.fillStyle = '#000';
  ctx.fillRect(0, 0, W, H);
  if (picture) ctx.drawImage(picture, 0, 0);
}

// Title screen (ShowAbout, NextTitleStep). The camera is the stationary player's, at (24, 15, −6.4)
// facing heading 180. The letters G R I D Z hang at x 33, z 2.4, from y 10.2 down in steps of 3.2.
// Each robot spins at its rate in degrees per tick, recoloured by its transfer mode's colour
// number.
const TITLE_ROBOTS = [
  { pos: [20, 7.5, 1.4], rate: 5, color: 0 },
  { pos: [25.8, -12.5, 9.1], rate: -5, color: 5 },
  { pos: [31.6, 4.25, 9.1], rate: -2.5, color: 3 },
  { pos: [13.4, -7, 9.1], rate: -5, color: 2 },
];
// The step after each NextTitleStep: steps 1-3 wait 60 ticks, step 4 waits 300, step 5 leaves.
const TITLE_WAITS = [60, 60, 60, 300];

// The title's timer (PowerGridGameController::PrivateChange): ShowAbout starts it at 1. Each
// frame with the timer positive subtracts that frame's dt; at ≤ 0 it is set to 0 and the next
// step runs, which restarts it, so the overshoot is lost. A step's sprite is first drawn on the
// next frame, when the camera wakes it. Driving it with a capture's frame times reproduces the
// capture's arrival ticks.
export class TitleSequence {
  constructor() {
    this.timer = 1;
    this.step = 0;       // +0xa68: items added so far
    this.frame = 0;
    this.shown = [];     // per robot: { frame it was added, its heading }
    this.done = false;   // step 5 sent state 0x321
  }
  advance(dt) {
    this.frame++;
    for (const [i, r] of this.shown.entries()) if (r.frame < this.frame) r.heading += TITLE_ROBOTS[i].rate * dt;
    if (this.done || this.timer <= 0) return;
    this.timer -= dt;
    if (this.timer > 0) return;
    this.timer = 0;
    this.step++;
    if (this.step > TITLE_WAITS.length) { this.done = true; return; }
    this.shown.push({ frame: this.frame, heading: 0 });
    this.timer = TITLE_WAITS[this.step - 1];
  }
}

export function renderTitle(ctx, title, seq, art = null) {
  ctx.imageSmoothingEnabled = false;
  ctx.drawImage(title.bg, 0, 0);
  const cam = { pos: [24, 15, -6.4], fx: 0, fz: 1, rx: -1, rz: 0 };
  const list = [];
  // Letters (scale 3, whole frames) and robots are Sprite_gdcs standing on their points (mode
  // 0x21), laid out by CopyFrame like any sprite, with the robots' PNT# crops and #Img dy
  // (fitted-rules.md R3). The title scene's centre row is −1 and its point's v adds 1, as on the
  // Custom Level screen: the same rows as R3's centre 0 with registration v 0 (play-1 1740's
  // letters match to within 15-48 pixels each).
  title.letters.forEach((img, i) => list.push({ p: project(cam, 33, 10.2 - 3.2 * i, 2.4, -1), img, frame: { full: [img.width, img.height], crop: [0, 0] }, place: { scale: 3, dx: 0, dy: 0 }, flip: false }));
  const visible = seq.shown.filter(r => r.frame < seq.frame);
  visible.forEach((s, i) => {
    const r = TITLE_ROBOTS[i], sheet = title.robots[i];
    const { img, flip } = robotImage(sheet, 0, s.heading, 180);
    const look = LOOKS.find(l => l.number === r.color);
    list.push({ p: project(cam, ...r.pos, -1), img: tinted(img, 0, look), frame: img, place: sheet, flip });
  });
  list.sort((a, b) => b.p[2] - a.p[2]);
  for (const { p: [x, y, d], img, frame, place, flip } of list) {
    drawFrame(ctx, img, frame, x, y, copyScale(d, place.scale), false, place.dx, place.dy, flip);
  }
  if (visible.length) {
    // Step 1 adds these with Builder 1 (NextTitleStep): MakeTextLine(0xe1, 0x181, version, 0x11)
    // and MakeTextLine(0xd2, 0x1ad, copyright, 0x10), Geneva 9 bold TextBackground lines in green
    // (fitted-rules.md R4). The bitmap font comes with the game art; until it loads, a browser
    // font stands in.
    for (const [text, x, y, mode] of [[title.version, 0xe1, 0x181, 0x11], ['© 1997, 1998 Green Dragon Creations, Inc.', 0xd2, 0x1ad, 0x10]]) {
      if (art) { textLine(ctx, art, text, x, y, mode, GREEN); continue; }
      ctx.font = 'bold 9px Geneva, Verdana, sans-serif';
      ctx.fillStyle = GREEN; ctx.fillText(text, mode === 0x11 ? x - (ctx.measureText(text).width >> 1) : x, y + 3);
    }
  }
}

// The robot options screen (robot-options.js) over its background, in the order ShowRobotOptions
// makes its Things: the abaci (tokens, then AbacusTop at (565, 88) and the remaining budget in
// yellow at (598, 354), centred), the chosen slots, the choice buttons with their names, Use and
// Don't Use, the help line (mode 0x20 at (0x4a, 0x66)), the robot's movie, OK and Cancel. A
// button shows frame 1 while pressed and the disabled ones frame 2.
const OPTION_LABELS = [['Builders', 0x39, 0xaf], ['Strikers', 0x8b, 0xaf], ['Hackers', 0xe1, 0xaf], ['Free', 0xe, 0xc9],
  ['5', 0xe, 0xfe], ['10', 0xe, 0x133], ['20', 0xe, 0x168], ['40', 0xe, 0x19d]];
const TOKENS_LABEL_Y = 368;
export function renderOptions(ctx, game, art, oart) {
  const o = game.options, down = game.frame > o.pressedFrame ? o.pressed : null;
  const frame = (frames, enabled, pressed) => frames[!enabled ? 2 : pressed ? 1 : 0];
  ctx.imageSmoothingEnabled = false;
  ctx.drawImage(oart.bg, 0, 0);
  for (const [ab, lit, dim] of [[o.red, oart.red, oart.redDim], [o.blue, oart.blue, oart.blueDim]]) {
    for (const t of ab.tokens) {
      const img = t.dim ? dim : lit;
      ctx.drawImage(img, ab.x - (img.width >> 1), Math.round(t.y) - img.height);
    }
  }
  ctx.drawImage(oart.top, 565, 88);
  textLine(ctx, art, `${o.remaining}`, 598, 354, 0x11, YELLOW);
  textLine(ctx, art, 'Tokens', 598, TOKENS_LABEL_Y, 0x11, YELLOW); // MakeAbaci's second text line
  o.slots.forEach((id, k) => ctx.drawImage(oart.icons[id ? id - 0x758 : 0], ...SLOT_AT(k)));
  for (const b of o.buttons) {
    const i = b.id - 0x759;
    ctx.drawImage(frame(oart.choices[i], b.enabled, down?.id === b.id), b.at[0], b.at[1]);
    textLine(ctx, art, oart.names[i], b.at[0] + 25, b.at[1] + 45, 0x11, YELLOW);
  }
  // MakeRobotChoiceButtons' highlights, BlueRect on the selected button (+0x2fe, MoveButtonHilite)
  // and BigBlueRect on the slot holding that robot (+0x302, CheckUseButtons; hidden when no
  // slot does), then its text lines: the column heads, "Free" and the prices, centred in yellow.
  const sel = o.buttons.find(b => b.id === o.selectedId);
  if (sel) ctx.drawImage(oart.hilite, ...sel.at);
  const k = o.slots.indexOf(o.selectedId);
  if (k >= 0) ctx.drawImage(oart.bigHilite, ...SLOT_AT(k));
  for (const [t, x, y] of OPTION_LABELS) textLine(ctx, art, t, x, y, 0x11, YELLOW);
  ctx.drawImage(frame(oart.use, o.canUse, down?.name === 'use'), ...USE_AT);
  ctx.drawImage(frame(oart.unuse, o.canUnuse, down?.name === 'unuse'), ...UNUSE_AT);
  const help = o.helpAt(game.mouse);
  textLine(ctx, art, help ? oart.hover[help - 1] : oart.help, 0x4a, 0x66, 0x20, YELLOW);
  // TestMovie plays the selected robot's movie in the 160 x 120 box: QuickTime runs it in real
  // time, 5 ticks a frame, and holds the last frame until a pass's AddToScene sees it done and
  // restarts it. robot-options-1's first movie restarts every 240 ticks on average (47 frames,
  // 17955 to 19390), so one loop here is a frame longer than the movie. The original also
  // advances the movie between passes, which a pass-by-pass picture can't show.
  const movie = oart.movies[o.selected - 1];
  if (movie) {
    const n = movie.height / 120, k = Math.min(n - 1, Math.floor((((game.lastTime - (o.selectedAt ?? game.lastTime)) >>> 0) % (5 * n + 5)) / 5));
    ctx.drawImage(movie, 0, k * 120, 160, 120, MOVIE_AT[0], MOVIE_AT[1], 160, 120);
  }
  ctx.drawImage(oart.ok[down?.name === 'ok' ? 1 : 0], ...OK_AT);
  ctx.drawImage(oart.cancel[down?.name === 'cancel' ? 1 : 0], ...CANCEL_AT);
}

// The main menu (menus.js): background, buttons in the order ShowChoices makes them, the ring
// labels in yellow Geneva 9 bold centred on their points, and the help line.
export function renderMenu(ctx, art, menuArt, menu) {
  ctx.imageSmoothingEnabled = false;
  ctx.drawImage(menuArt.bg, 0, 0);
  for (const s of menu.sprites(menuArt)) ctx.drawImage(s.img, s.x, s.y);
  menuArt.labels.forEach((t, i) => textLine(ctx, art, t, ...MENU_LABELS[i], 0x11, YELLOW));
  textLine(ctx, art, helpLine(menu, 'menu', menuArt.hoverHelp, menuArt.helpLine), ...MENU_HELP_AT, 0x20, YELLOW);
}

// ChangeTextureChoice copies the whole texture (STR# 1900) into the 32 x 32 display, keeping
// the top-left pixel of each block (a 128-pixel texture keeps columns 0, 4, 8, ...; menus-1
// 38185, exact). A canvas scaled with smoothing off samples block centres instead.
const swatches = new WeakMap();
function textureSwatch(img) {
  let c = swatches.get(img);
  if (c) return c;
  const src = img.getContext('2d').getImageData(0, 0, img.width, img.height), sx = img.width / 32, sy = img.height / 32;
  c = document.createElement('canvas'); c.width = c.height = 32;
  const x = c.getContext('2d'), out = x.createImageData(32, 32);
  for (let v = 0; v < 32; v++) for (let h = 0; h < 32; h++) {
    const i = (Math.floor(v * sy) * img.width + Math.floor(h * sx)) * 4;
    out.data.set(src.data.subarray(i, i + 4), (v * 32 + h) * 4);
  }
  x.putImageData(out, 0, 0); swatches.set(img, c);
  return c;
}

// The player-setup screen (menus.js SetupScreen). The colour button and robot draw with transfer
// mode colour | 0x24, so they take the human's look; a pressed OK or Cancel shows frame 1.
export function renderSetup(ctx, art, setupArt, screen) {
  ctx.imageSmoothingEnabled = false;
  const a = setupArt, at = k => SETUP[k];
  ctx.drawImage(a.bg, 0, 0);
  ctx.drawImage(a.overlay, ...at('overlay'));
  const look = LOOKS[screen.look];
  ctx.drawImage(tinted(a.color, 1, look), ...at('color'));
  ctx.drawImage(tinted(a.robot, 1, look), ...at('robot'));
  ctx.drawImage(textureSwatch(tinted(art.textures[screen.texture], 1, look)), ...at('texture'));
  // The name is drawn under the name button, whose black covers a long name from x 521
  // (menus-1 39129).
  textLine(ctx, art, screen.name, ...at('nameText'), 0x11, YELLOW, 'geneva18b');
  ctx.drawImage(a.name[0], ...at('name'));
  for (const b of ['cancel', 'ok']) ctx.drawImage(a[b][screen.pressed === b ? 1 : 0], ...at(b));
  for (const b of ['smart', 'timed', 'blips']) ctx.drawImage(a[b][screen[b] ? 1 : 0], ...at(b));
  textLine(ctx, art, helpLine(screen, 'setup', a.setupHover, a.helpLine), ...at('help'), 0x20, YELLOW);
}

// The Custom Level screen's board size sprite: a plain Sprite_gdc (class 0x9c) centred (mode
// 0x11) on world (28, 0, 4) seen from the title's camera, art size at depth 3 · scale. Sprite_gdc::
// AddToScene and MultiWorld::CopyFrame lay it out in whole pixels like any sprite (drawFrame):
// the 8 sheet's frames land at (206, 235), all of frame 3's pixels on menus-1 34609.
export function customBoard(cart, screen) {
  const f = cart.boards[screen.boardSize][screen.boardFrame()];
  const [x, y, d] = project({ pos: [24, 15, -6.4], fx: 0, fz: 1, rx: -1, rz: 0 }, ...CUSTOM.board, -1);
  const s = copyScale(d, f.scale), w = copyLength(f.full[0], s), h = copyLength(f.full[1], s);
  return { f, s, x, y, left: CX + Math.trunc(x - CX) - (w >> 1), top: Math.trunc(y) + 1 - (h >> 1), w, h };
}

// The Custom Level screen (menus.js CustomLevelScreen), in the order ShowGameOptions makes it.
// `a` holds the setup screen's art with this screen's over it.
export function renderCustom(ctx, art, a, screen) {
  ctx.imageSmoothingEnabled = false;
  const at = k => CUSTOM[k], look = LOOKS[screen.look], down = b => (screen.pressed === b ? 1 : 0);
  ctx.drawImage(a.bg, 0, 0);
  const b = customBoard(a, screen);
  drawFrame(ctx, b.f.img, b.f, b.x, b.y, b.s, true, 0, 0, false);
  ctx.drawImage(tinted(a.color, 1, look), ...at('color'));
  ctx.drawImage(tinted(a.robot, 1, look), ...at('robot'));
  ctx.drawImage(a.more[down('more')], ...at('more'));
  ctx.drawImage(a.less[down('less')], ...at('less'));
  textLine(ctx, art, `${screen.tokens}`, ...at('count'), 0x11, '#0000ff', 'geneva12b');
  ctx.drawImage(textureSwatch(tinted(art.textures[screen.texture], 1, look)), ...at('texture'));
  textLine(ctx, art, helpLine(screen, 'custom', a.customHover, a.customHelp), ...at('help'), 0x20, YELLOW);
  ctx.drawImage(a.enemies[screen.enemies], ...at('enemies'));
  for (const n of ['cancel', 'ok']) ctx.drawImage(a[n][down(n)], ...at(n));
  ctx.drawImage(a.overlay, ...at('overlay'));
  ctx.drawImage(a.label, ...at('label'));
  for (const n of ['smart', 'timed', 'blips']) ctx.drawImage(a[n][screen.boxes[n] ? 1 : 0], ...at(n));
}

// The Saved Game screen (menus.js SavedGameScreen), in the order ShowLoadSavedGame makes it.
// `a` holds the setup screen's art with this screen's over it.
export function renderSaved(ctx, art, a, screen) {
  ctx.imageSmoothingEnabled = false;
  const [lx] = SAVED.list, down = b => (screen.pressed === b ? 1 : 0);
  ctx.drawImage(a.bg, 0, 0);
  for (const [t, dx, mode] of SAVED.columns) textLine(ctx, art, t, lx + dx, screen.lineY(0), mode, YELLOW, 'geneva9b', true);
  for (const [k, s] of screen.rows()) {
    const y = screen.lineY(k), clock = (t, sep) => {
      const d = new Date(t), h = d.getHours() % 12 || 12;
      return `${d.getMonth() + 1}/${d.getDate()}/${d.getFullYear()}${sep}${h}:${String(d.getMinutes()).padStart(2, '0')} ${d.getHours() < 12 ? 'AM' : 'PM'}`;
    };
    textLine(ctx, art, s.name, lx + 50, y - 13, 0x10, YELLOW);
    const boomer = tinted(a.boomer, 1, LOOKS[s.look] ?? LOOKS[0]);
    ctx.drawImage(boomer, lx - (boomer.width >> 1), y - (boomer.height >> 1));
    textLine(ctx, art, `${s.level + 1}`, lx + 150, y, 0x10, YELLOW);
    textLine(ctx, art, `${s.tokens}`, lx + 200, y, 0x10, YELLOW);
    textLine(ctx, art, clock(s.start, '  '), lx + 250, y, 0x10, YELLOW);
    textLine(ctx, art, clock(s.last, ' '), lx + 375, y, 0x10, YELLOW);
  }
  for (const b of ['up', 'down']) ctx.drawImage(a[b][screen.enabled(b) ? down(b) : 2], ...SAVED[b]);
  const row = screen.selected - screen.topRow + 1;
  if (row < SAVED.lines) ctx.drawImage(a.indicator, lx - 20 - a.indicator.width, screen.lineY(row) - (a.indicator.height >> 1));
  for (const n of ['cancel', 'ok']) ctx.drawImage(a[n][down(n)], ...SAVED[n]);
  textLine(ctx, art, helpLine(screen, 'saved', a.savedHover, a.savedHelp), ...SAVED.help, 0x20, YELLOW);
}

// The name dialog (menus.js NameDialog) over whatever screen opened it. Charcoal's characters are
// coverage maps drawn in black over the field's white; the pen starts one pixel inside the
// field and moves by each character's fitted advance, rounded to the pixel.
export function renderNameDialog(ctx, art, dialog) {
  const font = art.charcoal, [cx, cy] = NAME_DIALOG.content, [fl, ft, fr, fb] = NAME_DIALOG.field;
  ctx.drawImage(art.nameDialog, ...NAME_DIALOG.at);
  ctx.save();
  ctx.beginPath(); ctx.rect(cx + fl, cy + ft, fr - fl, fb - ft); ctx.clip();
  let pen = cx + fl + 1;
  for (const ch of dialog.text) {
    const g = font.glyphs[ch];
    if (g?.rows.length) {
      g.rows.forEach((row, r) => {
        for (let i = 0; i < row.length / 2; i++) {
          const a = parseInt(row.slice(2 * i, 2 * i + 2), 16) / 255;
          if (a) { ctx.fillStyle = `rgba(0,0,0,${a})`; ctx.fillRect(Math.floor(pen + 0.5) + g.lb + i, g.top - 20 + r, 1, 1); }
        }
      });
    } else if (!g) { ctx.fillStyle = '#000'; ctx.font = 'bold 12px Charcoal, Chicago, sans-serif'; ctx.fillText(ch, Math.floor(pen + 0.5), cy + ft + 13); }
    pen += g?.adv || (g ? (g.rows[0].length / 2) + 2 : ctx.measureText(ch).width);
  }
  ctx.restore();
  if (dialog.caretOn()) { ctx.fillStyle = '#000'; ctx.fillRect(Math.floor(pen + 0.5), cy + ft + 1, 1, 15); }
}

// The options screen's monitor: a Sprite_gdc showing a scale-6 sheet (whole frames, no offset),
// standing (mode 0x21) on world (13, 0, 4) seen from the title's camera, laid out by CopyFrame and
// drawn by the 16.16 scaler like the title's sprites (fitted-rules.md R5).
const OPTIONS_CAM = { pos: [24, 15, -6.4], fx: 0, fz: 1, rx: -1, rz: 0 }, MONITOR_SCALE = 6;
export function optionsMonitor(oart, screen) {
  const img = oart.screens[screen.screenMode][0];
  const [x, y, d] = project(OPTIONS_CAM, ...OPTIONS_AT.monitor, -1);
  const s = copyScale(d, MONITOR_SCALE), w = copyLength(img.width, s), h = copyLength(img.height, s);
  return { x, y, s, left: CX + Math.trunc(x - CX) - (w >> 1), top: Math.trunc(y) + 1 - h, k: w / img.width };
}

// The sound and screen options (menus.js OptionsScreen), in the order ShowOptions makes them.
export function renderOptionsScreen(ctx, oart, screen) {
  ctx.imageSmoothingEnabled = false;
  ctx.drawImage(oart.bg, 0, 0);
  const mon = optionsMonitor(oart, screen);
  for (const s of screen.sprites(oart, mon)) {
    if (s.name === 'monitor') drawFrame(ctx, s.img, { full: [s.img.width, s.img.height], crop: [0, 0] }, mon.x, mon.y, mon.s, false, 0, 0, false);
    else drawAt(ctx, s.img, s.x, s.y, s.k, false);
  }
}

// Help (menus.js HelpScreen). The hub: its background, the buttons in the order ShowMainHelp
// makes them, then the four labels (mode 0). A page: its background, ShowExtraTutorialStuff's
// lines (or a robot page's portrait, name, class and movie), then the navigation. Returns false
// while the page's picture is still loading.
export function renderHelp(ctx, art, hart, help, ticks) {
  ctx.imageSmoothingEnabled = false;
  if (help.view === 'hub') {
    ctx.drawImage(hart.bg, 0, 0);
    for (const c of help.controls(hart)) ctx.drawImage(help.frame(c), ...c.at);
    for (const [t, x, y] of HELP_HUB.labels) textLine(ctx, art, t, x, y, 0, YELLOW);
    return true;
  }
  if (help.view === 'credits') {
    ctx.fillStyle = '#000'; ctx.fillRect(0, 0, 640, 460);
    ctx.drawImage(hart.credits, 320 - (hart.credits.width >> 1), 230 - (hart.credits.height >> 1));
    for (const [x, y, i] of CREDIT_LINES) textLine(ctx, art, hart.creditText[i - 1], x, y, 0x20, '#cacaca');
    return true;
  }
  const bg = helpPage(hart, hart.sets[help.set][help.page - 1]);
  if (!bg) return false;
  ctx.fillStyle = '#000'; ctx.fillRect(0, 0, 640, 460);
  ctx.drawImage(bg, 320 - (bg.width >> 1), 230 - (bg.height >> 1));
  if (help.set === 1066) {
    for (const [x, y, id, mode] of TUTORIAL_TEXT[help.page] ?? []) {
      hart.text[id].forEach((t, k) => textLine(ctx, art, t, x, y + 14 * k, mode, YELLOW));
    }
    ctx.drawImage(hart.compass, ...HELP_COMPASS.base);
    for (const [t, x, y] of HELP_COMPASS.labels) textLine(ctx, art, t, x, y, 0, YELLOW);
  } else {
    // ShowExtraRobotStuff: ChangeRobotMovie's box at (271, 34) with the robot's movie in it, its
    // portrait (STR# 1069) at (0, 268), and its name (Geneva 36 bold) and class (Geneva 18 bold)
    // centred on (122, 60) and (122, 100).
    const i = help.page - 1;
    ctx.drawImage(hart.box, 271, 34);
    const movie = hart.movies[i];
    if (movie) {
      const n = movie.height / 120, k = Math.floor(ticks / 5) % n;
      ctx.drawImage(movie, 0, k * 120, 160, 120, 271, 34, 320, 240);
    }
    const portrait = helpPage(hart, hart.portraits[i]);
    if (portrait) ctx.drawImage(portrait, 0, 268);
    textLine(ctx, art, hart.robotNames[i], 122, 60, 0x11, YELLOW, 'geneva36b');
    textLine(ctx, art, hart.classes[i], 122, 100, 0x11, YELLOW, 'geneva18b');
  }
  for (const c of help.controls(hart)) ctx.drawImage(help.frame(c), ...c.at);
  return true;
}
