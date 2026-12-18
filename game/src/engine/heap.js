// A model of the MSL heap (gridz-reference.md, "Memory"), for the objects the engine makes. Only
// addresses matter: RobotWorkerController's blacklist (+0xb0) remembers a Thing by address, so a
// new Thing built in a dead one's memory inherits the mark.
//
// One chunk, next-fit: the free blocks form a circular list with a rover, and the chunk's unused
// top is one more free block of unbounded size. An allocation walks from the rover and takes the
// first block that fits, splitting off the rest when more than 0x5f bytes remain; the rover then
// moves to the block after the winner (the leftover when it split). A free inserts the block just
// before the rover, makes it the rover, and merges it with free blocks touching it on either side.
// Text buffers, display objects and collection arrays share the real heap and can take a freed
// block first; nothing here models them.
export const block = n => Math.max(0x60, (n + 0x17) & ~0xf);

// MakeObject sizes (operator new) of the objects the engine allocates.
export const SIZE = {
  piece: 0x14e, post: 0x154, postController: 0x7a, sensor: 0x134, follow: 0xa6, shadow: 0x138,
  blade: 0x134, bladeController: 0x82, eyesController: 0xaa, flail: 0x15e, arm: 0x14e, armController: 0xe6, controller: 0x76,
};
// Each robot type's controller (MakeRobot's Maker templates).
export const ROBOT_CONTROLLER = {
  0x28: 0x172, 0x29: 0x172, 0x2a: 0x178, 0x2b: 0x178, 0x2c: 0x176, 0x2d: 0x192, 0x2e: 0x192, 0x2f: 0x19c,
  0x30: 0x19e, 0x31: 0x1a2, 0x32: 0x178, 0x33: 0x17c, 0x34: 0x178, 0x35: 0x17c, 0x36: 0x182, 0x37: 0x76,
};

export class Heap {
  constructor() {
    this.free = [{ addr: 0x1000, size: Infinity }]; // circular, in list order
    this.rover = 0;
    this.log = null; // set to an array to record [kind, 'alloc' | 'free', addr]
  }
  alloc(n, kind = '') {
    const need = block(n), list = this.free;
    for (let k = 0; k < list.length; k++) {
      const i = (this.rover + k) % list.length, b = list[i];
      if (b.size < need) continue;
      const addr = b.addr;
      if (b.size - need > 0x5f) { b.addr += need; b.size -= need; this.rover = i; }
      else { list.splice(i, 1); this.rover = list.length ? i % list.length : 0; }
      this.log?.push([kind, 'alloc', addr]);
      return { addr, size: need };
    }
    throw new Error('heap: no block'); // the top block never runs out
  }
  release(blk, kind = '') {
    if (!blk) return;
    this.log?.push([kind, 'free', blk.addr]);
    const list = this.free;
    const b = { addr: blk.addr, size: blk.size };
    list.splice(this.rover, 0, b);
    let i = this.rover;
    const prev = list.findIndex(o => o.addr + o.size === b.addr);
    if (prev >= 0) {
      list[prev].size += b.size; list.splice(i, 1);
      i = prev > i ? prev - 1 : prev;
    }
    const cur = list[i], next = list.findIndex(o => o.addr === cur.addr + cur.size);
    if (next >= 0) {
      cur.size += list[next].size; list.splice(next, 1);
      if (next < i) i--;
    }
    this.rover = i;
  }
}
