// Board (global 0x100b8abc): a (2N+1) x (2N+1) lattice of cells. Both coordinates even: a
// post site. One odd: a wall between two posts. Both odd: a tile. Each function below is a
// transcription of the Board method with the same name; addresses are in the comments.
//
// Cell fields (20-byte records at Board+0x2c2):
//   thing  +0   Thing of the post, wall, or token
//   owner  +8   byte; 0 none, 0xFE blocked
//   flags  +9   1 active post/wall or owned tile, 2 planted post, 4 damaged, 0x20 token
//   mark   +10  temporary owner used by the flood fills (signed char)
//   home   +0xb home-tile owner
//   token  +0xd 1 when a token sits on the tile

import { NEAR_HOME_OFFSETS, SND, T, WORLD_PER_TILE, HALF_TILE } from './constants.js';

const f32 = Math.fround;

export function tileCorner2World(px, py) { return [f32(px * WORLD_PER_TILE), 0, f32(py * WORLD_PER_TILE)]; }
export function tileCenter2World(tx, ty) {
  return [f32(f32(tx * WORLD_PER_TILE) + HALF_TILE), 0, f32(f32(ty * WORLD_PER_TILE) + HALF_TILE)];
}
// World2Tile @ 0x10013880: float divide, truncate toward zero.
export function world2Tile(pos) {
  return [Math.trunc(f32(pos[0] / WORLD_PER_TILE)), Math.trunc(f32(pos[2] / WORLD_PER_TILE))];
}

export class Board {
  // game supplies: makePost(px, py, player, timed, armor) -> Thing, spark(thing), fire(thing), removeThing(thing),
  // sound(id, thing), addEnergy(player, n), takeEnergy(player, n, force), setGameLoser(player)
  constructor(size, game) {
    this.N = size;                // +0x280
    this.stride = 2 * size + 1;   // +0x2c6
    this.count = this.stride * this.stride; // +0x2ca
    this.game = game;
    this.thing = new Array(this.count).fill(null);
    this.owner = new Uint8Array(this.count);
    this.flags = new Uint8Array(this.count);
    this.mark = new Int8Array(this.count);
    this.home = new Uint8Array(this.count);
    this.token = new Uint8Array(this.count);
    // Board+0x118: 8-byte record per tile. Byte +0xb gives +500 energy (3) or -250 (2) on
    // capture. InitNewBoard zeroes it and nothing found so far sets it (open item 5).
    this.tileBonus = new Uint8Array(size * size);
    this.ownedTiles = new Int32Array(256); // +0x2d8, filled by tallyOwnedTiles
    this.timedPosts = false;
  }

  idx(cx, cy) { return cx + this.stride * cy; }
  postIdx(px, py) { return 2 * px + this.stride * 2 * py; }
  tileIdx(tx, ty) { return 2 * tx + 1 + this.stride * (2 * ty + 1); }

  isTileOnMap(tx, ty) { return tx >= 0 && tx < this.N && ty >= 0 && ty < this.N; } // Ground @ 0x1007e150
  isPostOnMap(px, py) { return px >= 0 && px <= this.N && py >= 0 && py <= this.N; } // @ 0x10083610

  // GetTileOwner(x, y) @ 0x10080fc0
  getTileOwner(tx, ty) { return this.isTileOnMap(tx, ty) ? this.owner[this.tileIdx(tx, ty)] : 0xfe; }
  getTileOwnerAt(pos) { const [tx, ty] = world2Tile(pos); return this.getTileOwner(tx, ty); }
  getPostOwner(px, py) { return this.owner[this.postIdx(px, py)]; }
  getPostThing(px, py) { return this.thing[this.postIdx(px, py)]; }
  getOwnedTiles(p) { return this.ownedTiles[p]; } // @ 0x100808d0
  isHomeTile(tx, ty) { return this.home[this.tileIdx(tx, ty)]; } // @ 0x10082f70

  // NearHomeTile @ 0x10083220: any home tile in the 3x3 block around (tx, ty).
  nearHomeTile(tx, ty) {
    for (const [dy, dx] of NEAR_HOME_OFFSETS) {
      if (this.isTileOnMap(tx + dx, ty + dy) && this.isHomeTile(tx + dx, ty + dy)) return true;
    }
    return false;
  }

  // FindFurthestPost @ 0x100833b0: the post sites within 4 tiles of the Thing (x outer, y inner,
  // up to 4 tiles before and 3 after), owned by its owner (`mine`) or not, other than `exclude`;
  // the one whose post is strictly furthest away, or null.
  findFurthestPost(thing, mine, exclude) {
    const [tx, ty] = world2Tile(thing.pos);
    let best = 0, found = null;
    for (let x = 2 * tx - 8; x < 2 * tx + 8; x += 2) {
      for (let y = 2 * ty - 8; y < 2 * ty + 8; y += 2) {
        if (x < 0 || y < 0 || x >= this.stride || y >= this.stride) continue;
        const i = x + this.stride * y, t = this.thing[i];
        if ((this.owner[i] === thing.owner) !== mine || !t || t === exclude) continue;
        const dx = f32(t.pos[0] - thing.pos[0]), dy = f32(t.pos[1] - thing.pos[1]), dz = f32(t.pos[2] - thing.pos[2]);
        const d = f32(Math.sqrt(f32(f32(f32(dx * dx) + f32(dy * dy)) + f32(dz * dz))));
        if (best < d) { best = d; found = t; }
      }
    }
    return found;
  }

  addToken(tx, ty, thing) { // @ 0x10082e60
    const i = this.tileIdx(tx, ty);
    this.token[i] = 1; this.flags[i] = 0x20; this.thing[i] = thing;
  }
  getToken(tx, ty) { const i = this.tileIdx(tx, ty); return this.token[i] ? this.thing[i] : null; } // @ 0x10082ef0

  // FindNearestActiveTile @ 0x10081b30: nearest tile with flags exactly 1 within `radius` tiles
  // of loc (squared tile distance under 500, x outer, first strictly nearer wins). With `mine`
  // set the tile must be p's, otherwise it must not be. Moves loc to its centre.
  findNearestActiveTile(loc, p, radius, mine) {
    const [lx, lz] = world2Tile(loc);
    const x0 = Math.max(lx - radius, 0), x1 = Math.min(lx + radius, this.N - 1);
    const z0 = Math.max(lz - radius, 0), z1 = Math.min(lz + radius, this.N - 1);
    let best = 500, found = false;
    for (let x = x0; x <= x1; x++) {
      for (let z = z0; z <= z1; z++) {
        const i = this.tileIdx(x, z);
        if (this.flags[i] !== 1 || (this.owner[i] === (p & 0xff)) !== !!mine) continue;
        const d = (lx - x) * (lx - x) + (lz - z) * (lz - z);
        if (d < best) { const c = tileCenter2World(x, z); loc[0] = c[0]; loc[1] = c[1]; loc[2] = c[2]; found = true; best = d; }
      }
    }
    return found;
  }

  damagePost(px, py) { this.flags[this.postIdx(px, py)] |= 4; } // @ 0x10083340
  repairPost(px, py) { this.flags[this.postIdx(px, py)] &= 0xfb; } // @ 0x100835a0

  // PostNextToEnemy @ 0x100818d0: any of the four tiles around the post owned by someone else.
  postNextToEnemy(px, py, p) {
    let r = false;
    for (const [tx, ty] of [[px, py], [px - 1, py - 1], [px - 1, py], [px, py - 1]]) {
      const o = this.getTileOwner(tx, ty);
      if (o !== p && o !== 0 && o !== 0xfe) r = true;
    }
    return r;
  }

  // OwnedPostAdjacent @ 0x10082810: a neighbour post site (any flags) owned by p.
  ownedPostAdjacent(px, py, p) {
    const s = this.stride, c = this.postIdx(px, py);
    const own = i => i >= 0 && i < this.count && this.owner[i] === (p & 0xff);
    let r = false;
    if (py > 0 && own(c - 2 * s)) r = true;
    if (px > 0 && own(c - 2)) r = true;
    if (py < this.N && own(c + 2 * s)) r = true;
    if (px < this.N && own(c + 2)) r = true;
    return r;
  }

  // OwnedTileAdjacent @ 0x100812e0: one of the four tiles touching the post owned by p.
  ownedTileAdjacent(px, py, p) {
    const s = this.stride, c = this.postIdx(px, py);
    const own = i => i >= 0 && i < this.count && this.owner[i] === (p & 0xff);
    let r = false;
    if (py > 0 && px > 0 && own(c - s - 1)) r = true;
    if (py > 0 && px < this.N && own(c - s + 1)) r = true;
    if (py < this.N && px > 0 && own(c + s - 1)) r = true;
    if (py < this.N && px < this.N && own(c + s + 1)) r = true;
    return r;
  }

  // PlantPost @ 0x1007eac0. Ghidra drops the success path as unreachable; this follows the
  // disassembly: on success the post Thing is made (type 0x27, owner p), the cell gets the
  // Thing, flags 2 and owner p, and the post is returned. Player 1 hears Good Post (0x6986) on
  // success and Bad Post (0x6985) otherwise. `armor` is the new post's armor (SetStats at
  // 0x1007ecb4): 10 for a planted post, 0x14 for a home post, which also skips the adjacency test.
  plantPost(px, py, p, armor) {
    let post = null;
    const i = this.postIdx(px, py);
    if (this.flags[i] === 0 && !this.postNextToEnemy(px, py, p)) {
      let ok = false;
      if (armor === 0x14) ok = true;
      else if (this.ownedPostAdjacent(px, py, p) && !this.ownedTileAdjacent(px, py, p)) ok = true;
      if (ok) {
        post = this.game.makePost(px, py, p, this.timedPosts, armor);
        if (post) {
          this.thing[i] = post;
          this.flags[i] = 2;
          this.owner[i] = p;
        }
      }
    }
    if (p === 1) this.game.sound(post ? SND.GOOD_POST : SND.BAD_POST, null);
    return post;
  }

  // ActivatePost @ 0x1007ed80. Activates a planted post owned by p, then builds a wall to each
  // active neighbour post p owns where no wall stands. The +x and +y checks use `< N`.
  activatePost(px, py, p) {
    const s = this.stride, c = this.postIdx(px, py), cx = 2 * px, cy = 2 * py;
    if (!(this.flags[c] & 2) || this.owner[c] !== p) return false;
    const post = this.thing[c];
    const ok = post !== null;
    if (ok) {
      this.game.postStateChanged?.(post, 0x7d1);
      this.flags[c] = 1;
      this.owner[c] = p;
      post.setPostActive(true, this.game);
    }
    const linked = n => (this.flags[n] & 1) !== 0 && this.owner[n] === p;
    if (px > 0 && linked(c - 2) && this.flags[c - 1] === 0) this.createWallX(cx - 1, cy, p);
    if (px < this.N && linked(c + 2) && this.flags[c + 1] === 0) this.createWallX(cx + 1, cy, p);
    if (py > 0 && linked(c - 2 * s) && this.flags[c - s] === 0) this.createWallZ(cx, cy - 1, p);
    if (py < this.N && linked(c + 2 * s) && this.flags[c + s] === 0) this.createWallZ(cx, cy + 1, p);
    return ok;
  }

  // CreateWallX @ 0x1007f1a0: wall cell (cx, cy) runs along x, so its tiles are above and below.
  createWallX(cx, cy, p) {
    const i = this.idx(cx, cy);
    this.flags[i] = 1; this.thing[i] = null; this.owner[i] = p;
    this.game.wallCreated?.(cx, cy, p);
    this.clearTempOwner();
    if (cy - 1 > 0 && this.findTileOwner(cx, cy - 1, p) === p) this.changeOwner(p);
    this.clearTempOwner();
    if (cy + 1 < this.stride - 1 && this.findTileOwner(cx, cy + 1, p) === p) this.changeOwner(p);
  }

  // CreateWallZ @ 0x1007f2f0: wall cell runs along z; its tiles are left and right.
  createWallZ(cx, cy, p) {
    const i = this.idx(cx, cy);
    this.flags[i] = 1; this.thing[i] = null; this.owner[i] = p;
    this.game.wallCreated?.(cx, cy, p);
    this.clearTempOwner();
    if (cx - 1 > 0 && this.findTileOwner(cx - 1, cy, p) === p) this.changeOwner(p);
    this.clearTempOwner();
    if (cx + 1 < this.stride - 1 && this.findTileOwner(cx + 1, cy, p) === p) this.changeOwner(p);
  }

  clearTempOwner() { this.mark.fill(0); } // @ 0x1007f440

  // FindTileOwner @ 0x10081fa0: recursive flood fill from tile cell (cx, cy). Returns p when the
  // region is closed by p's walls. It may pass through another player's wall unless the tile
  // beyond is owned by that same player. Directions run up, down, left, right, and the first
  // one that fails stops the search (marks already set stay set).
  findTileOwner(cx, cy, p) {
    const s = this.stride, i = this.idx(cx, cy);
    if (this.mark[i] !== 0) return this.mark[i];
    this.mark[i] = p;
    const wall = n => (this.owner[n] << 24) >> 24; // signed char
    // up
    let c = wall(i - s);
    if (c === 0) { if (cy - 2 > 0) c = this.findTileOwner(cx, cy - 2, p); }
    else if (c !== p && cy - 2 > 0 && c !== this.owner[i - 2 * s]) c = this.findTileOwner(cx, cy - 2, p);
    if (c !== p) return 0;
    // down
    c = wall(i + s);
    if (c === 0) { if (cy + 2 < s - 1) c = this.findTileOwner(cx, cy + 2, p); }
    else if (c !== p && cy + 2 < s - 1 && c !== this.owner[i + 2 * s]) c = this.findTileOwner(cx, cy + 2, p);
    if (c !== p) return 0;
    // left
    c = wall(i - 1);
    if (c === 0) { if (cx - 2 > 0) c = this.findTileOwner(cx - 2, cy, p); }
    else if (c !== p && cx - 2 > 0 && c !== this.owner[i - 2]) c = this.findTileOwner(cx - 2, cy, p);
    if (c !== p) return 0;
    // right
    c = wall(i + 1);
    if (c === 0) { if (cx + 2 < s - 1) c = this.findTileOwner(cx + 2, cy, p); }
    else if (c !== p && cx + 2 < s - 1 && c !== this.owner[i + 2]) c = this.findTileOwner(cx + 2, cy, p);
    return c === p ? p : 0;
  }

  // ChangeOwner @ 0x1007f4a0: every tile marked p becomes p's, row by row. Enemy posts on its
  // corners are destroyed. Returns the number of tiles.
  changeOwner(p) {
    let n = 0;
    for (let cy = 1, ty = 0; cy < this.stride - 1; cy += 2, ty++) {
      for (let cx = 1, tx = 0; cx < this.stride - 1; cx += 2, tx++) {
        const i = this.idx(cx, cy);
        if (this.mark[i] !== p) continue;
        const b = tx + this.N * ty;
        if (this.tileBonus[b] === 3) { this.tileBonus[b] = 0; this.game.addEnergy(p, 500); }
        else if (this.tileBonus[b] === 2) { this.tileBonus[b] = 0; this.game.takeEnergy(p, 250, true); }
        this.owner[i] = p;
        this.flags[i] = 1;
        this.checkAdjacentPosts(cx, cy, p);
        n++;
      }
    }
    if (p === 1) this.game.sound(SND.TILE_CAPTURE, null);
    this.game.tilesCaptured?.(p, n);
    return n;
  }

  // CheckAdjacentPosts @ 0x10081640: destroy enemy posts on the four corners of tile cell (cx, cy).
  checkAdjacentPosts(cx, cy, p) {
    const s = this.stride;
    const enemy = (x, y) => { const o = this.owner[this.idx(x, y)]; return o !== p && o !== 0 && o !== 0xfe; };
    const half = v => Math.trunc(v / 2);
    if (cx - 1 > -1 && cy - 1 > -1 && enemy(cx - 1, cy - 1)) this.destroyPost(half(cx - 1), half(cy - 1), false);
    if (cx + 1 < s && cy - 1 > -1 && enemy(cx + 1, cy - 1)) this.destroyPost(half(cx + 1), half(cy - 1), false);
    if (cx + 1 < s && cy + 1 < s && enemy(cx + 1, cy + 1)) this.destroyPost(half(cx + 1), half(cy + 1), false);
    if (cx - 1 > -1 && cy + 1 < s && enemy(cx - 1, cy + 1)) this.destroyPost(half(cx - 1), half(cy + 1), false);
  }

  // DestroyPost @ 0x1007f740. Frees the post and the walls on its sides. The original checks the
  // +x and +y walls with `< N-1`, so a post on column or row N-1 keeps its wall towards N.
  destroyPost(px, py, recompute) {
    const s = this.stride, c = this.postIdx(px, py), cx = 2 * px, cy = 2 * py;
    if (this.flags[c] === 0) return;
    const t = this.thing[c];
    if (t) { this.game.spark(t); this.game.removeThing(t); }
    this.thing[c] = null; this.flags[c] = 0; this.owner[c] = 0;
    if (px > 0 && this.flags[c - 1] === 1) this.destroyWallX(cx - 1, cy, recompute);
    if (px < this.N - 1 && this.flags[c + 1] === 1) this.destroyWallX(cx + 1, cy, recompute);
    if (py > 0 && this.flags[c - s] === 1) this.destroyWallZ(cx, cy - 1, recompute);
    if (py < this.N - 1 && this.flags[c + s] === 1) this.destroyWallZ(cx, cy + 1, recompute);
  }

  // DestroyWallX @ 0x1007f990. With recompute set and the tiles on both sides not both still the
  // wall owner's, the wall owner's tiles reachable from either side lose their owner.
  destroyWallX(cx, cy, recompute) {
    const s = this.stride, i = this.idx(cx, cy);
    const t = this.thing[i];
    if (t) this.game.removeThing(t);
    const c = (this.owner[i] << 24) >> 24;
    this.thing[i] = null; this.flags[i] = 0; this.owner[i] = 0;
    this.game.wallDestroyed?.(cx, cy);
    if (!recompute) return;
    const a = i - s >= 0 ? this.owner[i - s] : 0xff;
    const b = i + s < this.count ? this.owner[i + s] : 0xff;
    if (c === a && c === b) return;
    this.clearTempOwner();
    if (cy - 1 > 0) this.checkTileOwner(cx, cy - 1, c);
    if (cy + 1 < s - 1) this.checkTileOwner(cx, cy + 1, c);
    this.removeOwner();
  }

  // DestroyWallZ @ 0x1007fb30
  destroyWallZ(cx, cy, recompute) {
    const s = this.stride, i = this.idx(cx, cy);
    const t = this.thing[i];
    if (t) this.game.removeThing(t);
    const c = (this.owner[i] << 24) >> 24;
    this.thing[i] = null; this.flags[i] = 0; this.owner[i] = 0;
    this.game.wallDestroyed?.(cx, cy);
    if (!recompute) return;
    const a = i - 1 >= 0 ? this.owner[i - 1] : 0xff;
    const b = i + 1 < this.count ? this.owner[i + 1] : 0xff;
    if (c === a && c === b) return;
    this.clearTempOwner();
    if (cx - 1 > 0) this.checkTileOwner(cx - 1, cy, c);
    if (cx + 1 < s - 1) this.checkTileOwner(cx + 1, cy, c);
    this.removeOwner();
  }

  // CheckTileOwner @ 0x10081d00: clear p's tiles connected to (cx, cy) through open edges and
  // mark them 0xFF for RemoveOwner.
  checkTileOwner(cx, cy, p) {
    const s = this.stride, i = this.idx(cx, cy);
    const o = this.owner[i];
    if (o === 0xfe || o !== (p & 0xff)) return;
    this.owner[i] = 0;
    this.mark[i] = -1;
    if (this.owner[i - s] === 0 && cy - 2 > 0 && this.owner[i - 2 * s] === (p & 0xff)) this.checkTileOwner(cx, cy - 2, p);
    if (this.owner[i + s] === 0 && cy + 2 < s - 1 && this.owner[i + 2 * s] === (p & 0xff)) this.checkTileOwner(cx, cy + 2, p);
    if (this.owner[i - 1] === 0 && cx - 2 > 0 && this.owner[i - 2] === (p & 0xff)) this.checkTileOwner(cx - 2, cy, p);
    if (this.owner[i + 1] === 0 && cx + 2 < s - 1 && this.owner[i + 2] === (p & 0xff)) this.checkTileOwner(cx + 2, cy, p);
  }

  // RemoveOwner @ 0x1007fcd0: tiles marked 0xFF lose ownership. Losing a home tile puts its
  // owner out of the game (SetGameLoser).
  removeOwner() {
    for (let cy = 1; cy < this.stride - 1; cy += 2) {
      for (let cx = 1; cx < this.stride - 1; cx += 2) {
        const i = this.idx(cx, cy);
        if (this.mark[i] !== -1) continue;
        this.flags[i] = 0; this.owner[i] = 0;
        if (this.home[i] !== 0) {
          this.game.setGameLoser(this.home[i]);
          this.home[i] = 0;
        }
      }
    }
  }

  // RemovePlayer @ 0x10082420: clear p's tiles, then p's posts (freeing their Things) and walls.
  removePlayer(p) {
    const s = this.stride;
    for (let cy = 1; cy < s - 1; cy += 2) {
      for (let cx = 1; cx < s - 1; cx += 2) {
        const i = this.idx(cx, cy);
        if (this.owner[i] !== p) continue;
        this.thing[i] = null; this.flags[i] = 0; this.owner[i] = 0; this.mark[i] = 0; this.home[i] = 0;
      }
    }
    const clearWall = i => {
      if (this.owner[i] !== p) return;
      this.thing[i] = null; this.flags[i] = 0; this.owner[i] = 0; this.mark[i] = 0; this.home[i] = 0;
      this.game.wallDestroyed?.(i % s, Math.floor(i / s));
    };
    for (let cy = 0; cy <= s - 1; cy += 2) {
      for (let cx = 0; cx <= s - 1; cx += 2) {
        const i = this.idx(cx, cy);
        // A post site is cleared only when it holds a Thing.
        if (this.owner[i] === p && this.thing[i]) {
          this.game.fire(this.thing[i]); // Fire, then UseThing(0)
          this.game.removeThing(this.thing[i]);
          this.thing[i] = null; this.flags[i] = 0; this.owner[i] = 0; this.mark[i] = 0; this.home[i] = 0;
        }
        if (cy > 0) clearWall(this.idx(cx, cy - 1));
        if (cy < s - 1) clearWall(this.idx(cx, cy + 1));
        if (cx > 0) clearWall(this.idx(cx - 1, cy));
        if (cx < s - 1) clearWall(this.idx(cx + 1, cy));
      }
    }
  }

  // CreateHomeTile @ 0x10080910: the home tile is owned outright, then its four corner posts are
  // force-planted (armor 0x14) and activated, which builds the four walls.
  createHomeTile(p, tx, ty) {
    const i = this.tileIdx(tx, ty);
    this.owner[i] = p; this.home[i] = p; this.flags[i] = 1;
    this.plantPost(tx, ty, p, 0x14);
    this.plantPost(tx + 1, ty, p, 0x14);
    this.plantPost(tx + 1, ty + 1, p, 0x14);
    this.plantPost(tx, ty + 1, p, 0x14);
    this.activatePost(tx, ty, p);
    this.activatePost(tx + 1, ty, p);
    this.activatePost(tx + 1, ty + 1, p);
    this.activatePost(tx, ty + 1, p);
  }

  // DrawMap @ 0x1007fe10 counts each owner's tiles while drawing the radar map. That happens
  // during the scene build, after collisions, so energy reads the previous frame's counts.
  tallyOwnedTiles() {
    this.ownedTiles.fill(0, 0, 11); // the original clears entries 0..10 only
    for (let cy = 1; cy < this.stride - 1; cy += 2) {
      for (let cx = 1; cx < this.stride - 1; cx += 2) this.ownedTiles[this.owner[this.idx(cx, cy)]]++;
    }
  }
}

export { T };
