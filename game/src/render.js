// Draws a Game onto a canvas. Reads game state only; never writes it.
// Top-down view: the original's 3D camera is replaced by a flat map, rotated by the camera heading.
import { playerColor, robotFrames } from './assets.js';
import { T, isRobot } from './engine/constants.js';

export const VIEW = 640;

export function render(ctx, game, art, ui) {
  const b = game.board, N = b.N;
  const px = VIEW / (N * 6);              // pixels per world unit
  ctx.save();
  ctx.fillStyle = '#000';
  ctx.fillRect(0, 0, VIEW, VIEW);
  ctx.translate(VIEW / 2, VIEW / 2);
  ctx.rotate((-game.cam * Math.PI) / 180);
  ctx.translate(-VIEW / 2, -VIEW / 2);
  ctx.scale(px, px);

  // Tiles: unowned tiles use the player's chosen texture; owned ones are tinted.
  const tile = art.tiles[ui.texture ?? 0];
  for (let ty = 0; ty < N; ty++) {
    for (let tx = 0; tx < N; tx++) {
      ctx.drawImage(tile, tx * 6, ty * 6, 6, 6);
      const o = b.getTileOwner(tx, ty);
      if (o && o !== 0xfe) {
        ctx.globalAlpha = b.isHomeTile(tx, ty) ? 0.85 : 0.55;
        ctx.fillStyle = playerColor(o);
        ctx.fillRect(tx * 6, ty * 6, 6, 6);
        ctx.globalAlpha = 1;
      }
    }
  }

  // Walls.
  ctx.lineWidth = 0.6;
  ctx.lineCap = 'round';
  for (let cy = 0; cy < b.stride; cy++) {
    for (let cx = 0; cx < b.stride; cx++) {
      if ((cx + cy) % 2 !== 1) continue;
      const i = b.idx(cx, cy);
      if (!(b.flags[i] & 1)) continue;
      ctx.strokeStyle = playerColor(b.owner[i]);
      ctx.beginPath();
      if (cx % 2 === 1) { ctx.moveTo((cx - 1) * 3, cy * 3); ctx.lineTo((cx + 1) * 3, cy * 3); }
      else { ctx.moveTo(cx * 3, (cy - 1) * 3); ctx.lineTo(cx * 3, (cy + 1) * 3); }
      ctx.stroke();
    }
  }

  // Tokens, posts, robots, in that order.
  const things = [...game.world.each()];
  for (const t of things) if (t.token) sprite(ctx, art.token, t.pos, 4, game.cam);
  for (let py = 0; py <= N; py++) {
    for (let x = 0; x <= N; x++) {
      const i = b.postIdx(x, py), f = b.flags[i];
      if (!f) continue;
      const look = ((b.owner[i] - 1) % 10) + 1;
      const frames = art.posts[look];
      const img = f & 4 ? art.damaged : f & 1 ? frames.active : frames.planted;
      sprite(ctx, img, [x * 6, 0, py * 6], f & 1 ? 3.2 : 2.4, game.cam);
    }
  }
  for (const t of things) {
    if (!isRobot(t.type)) continue;
    const frames = robotFrames(art, t.type);
    const n = Array.isArray(frames) ? frames.length : 1;
    const k = Math.round(((((t.rot[1] - game.cam) % 360) + 360) % 360) / (360 / n)) % n;
    const size = t.type === T.HOME ? 4.5 : 5;
    ctx.fillStyle = playerColor(t.owner);
    ctx.globalAlpha = 0.6;
    ctx.beginPath(); ctx.ellipse(t.pos[0], t.pos[2], 1.6, 1.6, 0, 0, Math.PI * 2); ctx.fill();
    // Robots the camera has not woken are frozen; draw them faded.
    ctx.globalAlpha = t.woken ? 1 : 0.35;
    if (Array.isArray(frames)) sprite(ctx, frames[k], t.pos, size, game.cam);
    ctx.globalAlpha = 1;
    if (ui.selected === t.id) {
      ctx.strokeStyle = '#fff'; ctx.lineWidth = 0.3;
      ctx.beginPath(); ctx.arc(t.pos[0], t.pos[2], 2.6, 0, Math.PI * 2); ctx.stroke();
    }
  }
  // The camera's wake box: robots inside it run.
  const c = game.camera;
  ctx.strokeStyle = 'rgba(255,255,255,0.7)'; ctx.lineWidth = 0.4; ctx.setLineDash([1.5, 1]);
  ctx.strokeRect(c.min[0], c.min[2], c.max[0] - c.min[0], c.max[2] - c.min[2]);
  ctx.setLineDash([]);
  ctx.restore();
}

// Draws an upright sprite centred on a world point, counter-rotated against the camera.
function sprite(ctx, img, pos, size, cam) {
  if (!img) return;
  const s = size / Math.max(img.width, img.height);
  ctx.save();
  ctx.translate(pos[0], pos[2]);
  ctx.rotate((cam * Math.PI) / 180);
  ctx.drawImage(img, (-img.width * s) / 2, (-img.height * s) / 2, img.width * s, img.height * s);
  ctx.restore();
}

// Screen point to world point (inverse of the transform above).
export function screenToWorld(game, x, y) {
  const N = game.board.N, px = VIEW / (N * 6);
  const a = (game.cam * Math.PI) / 180;
  const dx = x - VIEW / 2, dy = y - VIEW / 2;
  const rx = dx * Math.cos(a) - dy * Math.sin(a), ry = dx * Math.sin(a) + dy * Math.cos(a);
  return [(rx + VIEW / 2) / px, 0, (ry + VIEW / 2) / px];
}
