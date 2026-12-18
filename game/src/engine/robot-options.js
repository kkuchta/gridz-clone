// The robot options screen (PowerGridGame::ShowRobotOptions @ 0x1003bb40, Game Control Stbl 1012).
// A level starts here instead of on the board when the token bank's item 0 (the human's carried
// tokens, +0xa78) is 5 or more (CheckRobotOptions @ 0x1003eea0). The tokens are a budget, not a
// payment: choosing a robot costs its level's price out of that budget (+0xaa8 less +0xaac
// spent), and the bank itself is unchanged. The six chosen slots (+0xa9c) become the next
// level's robot palette.
//
// Window points (UseFullScreen), top-left (positioning mode 0):
//   choice buttons (MakeRobotChoiceButtons @ 0x1003c380), 51 x 38: builders at h 0x20, strikers
//     0x72, hackers 200; levels I-V at v 0xb7, 0xec, 0x121, 0x156, 0x18b; each robot's name
//     (STR# 1016) centred at (h + 25, v + 45) in yellow;
//   chosen slots (MakeChosenPalette @ 0x1003d0c0), 54 x 57, at v 0x12, h 0x4a + 0x4a k;
//   Use (command 0x339) at (0x8c, 0x68) and Don't Use (0x33a) at (0x5c, 0x68) (MakeUseButtons);
//   the robot's movie (ChangeRobotMovie, 160 x 120) at (352, 127);
//   OK (0x329) at (0x166 + 0x28, 0x17f) and Cancel (0x333) at (0x166 - 0x28, 0x17f), 56 x 56
//     (MakeOKCancelButtons @ 0x10038990).
const COST = [0, 5, 10, 20, 40]; // MakeRobotChoiceButtons' last argument by level
const COLUMN = [0x20, 0x72, 200], ROW = [0xb7, 0xec, 0x121, 0x156, 0x18b];
export const CHOICE_SIZE = [51, 38], SLOT_SIZE = [54, 57], USE_SIZE = [48, 61];
export const MOVIE_AT = [352, 127];
export const USE_AT = [0x8c, 0x68], UNUSE_AT = [0x5c, 0x68];
export const OK_AT = [0x166 + 0x28, 0x17f], CANCEL_AT = [0x166 - 0x28, 0x17f], OK_SIZE = [56, 56];
export const SLOT_AT = k => [0x4a + 0x4a * k, 0x12];
const f32 = Math.fround;

// An abacus (AbacusController @ 0x1007a010, MakeAbacus @ 0x1003bf80): its tokens sit in two
// stacks on a pole at x, one standing on y 348 (+0x86) and one hanging from 348 - 220 (+0x8a),
// 10 apart, each drawn by its bottom centre (positioning mode 0x21). ChangeTokenCount(-n) sends
// n tokens up and (+n) n down; PrivateChange moves one token at a time, last in first out, at
// (target - y) / 10 a tick, and when it lands plays 0x6983 and lights it (state 0x7d1) if the
// stack it joined holds no more than `active` tokens, else dims it (0x7d2). The tokens are Things
// made in order, and they draw in that order whichever stack holds them (robot-options-1 18000:
// the hanging stack's lowest token covers the one above it).
export class Abacus {
  constructor(x, count) {
    this.x = x;
    this.down = Array.from({ length: count }, (_, i) => ({ y: f32(348 - 10 * i), dim: false })); // +0x7a
    this.tokens = this.down.slice(); // every token, in the order AddToken made them
    this.up = [];                   // +0x76
    this.toUp = 0; this.toDown = 0; // +0xa4, +0xa2
    this.active = count;            // +0xa8
    this.moving = null; this.target = 0; this.vel = 0;
  }
  change(n) { if (n < 1) this.toUp -= n; else this.toDown += n; }
  step(g) {
    if (!this.moving) {
      if (this.toDown > 0 && this.up.length) {
        this.moving = this.up.pop(); this.toDown--;
        this.target = f32(348 - 10 * this.down.length);
      } else if (this.toUp > 0 && this.down.length) {
        this.moving = this.down.pop(); this.toUp--;
        this.target = f32(128 + 10 * this.up.length);
      }
      if (this.moving) this.vel = f32(f32(this.target - this.moving.y) / 10);
      return;
    }
    const t = this.moving;
    let y = f32(t.y + f32(g.dt * this.vel));
    const into = this.vel >= 0 ? this.down : this.up;
    if (this.vel >= 0 ? y >= this.target : y <= this.target) {
      y = this.target;
      into.push(t);
      this.moving = null;
      g.sound(0x6983, null);
      t.dim = this.active < into.length;
    }
    t.y = y;
  }
}

// Button ids 0x759..0x767 are robot types 0x28..0x36; the palette's robot slots hold types.
const typeOf = id => id - 0x759 + 0x28, idOf = type => type - 0x28 + 0x759;

export class RobotOptions {
  /**
   * @param {number} budget the banked tokens, +0xa78 item 0
   * @param {number[]} choices the palette's six robot types (0 for none), +0xa9c
   * @param {number} level the level OK starts
   * @param {number[]} [bulletSeeds] its bullet pool's seeds, when a capture gives them
   */
  constructor(budget, choices, level, bulletSeeds) {
    this.level = level;
    this.bulletSeeds = bulletSeeds;
    this.budget = budget; // +0xaa8
    this.spent = 0;       // +0xaac
    // The 15 choice buttons; MakeRobotButton disables one whose price is over the whole budget.
    this.buttons = COST.flatMap((cost, level) => COLUMN.map((h, c) => ({ id: 0x759 + c * 5 + level, cost, at: [h, ROW[level]], enabled: budget >= cost })))
      .sort((a, b) => a.id - b.id);
    this.slots = [0, 0, 0, 0, 0, 0]; // Chosen Tool Control commands (button ids, 0 empty)
    this.selected = 0;                // +0xa90, 1-based button index
    this.pressed = null;              // the button the mouse went down on
    this.pressedFrame = 0;
    this.releasedFrame = 0;           // the pass that saw the mouse up, 0 while held
    this.done = null;                 // 'ok' or 'cancel'
    this.selectedAt = null;           // lastTime when the robot's movie started (the first pass's)
    // MakeAbaci: red tokens for the budget's tens at x 578, nine blue for its ones at 617.
    this.red = new Abacus(578, Math.trunc(budget / 10));
    this.blue = new Abacus(617, 9);
    this.slid = false;                // +0xab6, which way the next slide goes
    // ShowRobotOptions keeps each saved choice the remaining budget still covers.
    const saved = choices.map(t => (t ? idOf(t) : 0));
    for (const id of saved) {
      if (!id) continue;
      this.selected = id - 0x758;
      if (this.budget - this.spent >= this.button(id).cost) this.useRobot();
    }
    this.startTokenSlide();
    this.selected = 1; // ChangeRobotSelect(1)
  }
  // StartTokenSlide @ 0x1003d940: every token changes stacks, and the remaining budget's tens and
  // ones say how many of the red and blue ones light.
  startTokenSlide() {
    const tens = Math.trunc(this.budget / 10);
    this.red.change(this.slid ? tens : -tens);
    this.blue.change(this.slid ? 9 : -9);
    this.slid = !this.slid;
    const r = this.remaining << 16 >> 16, t = Math.trunc(r / 10);
    this.red.active = t;
    this.blue.active = r - t * 10;
  }
  button(id) { return this.buttons[id - 0x759]; }
  get remaining() { return this.budget - this.spent; }
  get choices() { return this.slots.map(id => (id ? typeOf(id) : 0)); }
  get selectedId() { return this.selected + 0x758; }
  get canUse() { return !this.slots.includes(this.selectedId) && this.slots.includes(0); } // CheckUseButtons
  get canUnuse() { return this.slots.includes(this.selectedId); }

  // UseRobot @ 0x1003d490: the selected robot takes the first empty slot and its price.
  useRobot() {
    const id = this.selectedId;
    if (this.slots.includes(id)) return false;
    const k = this.slots.indexOf(0);
    if (k < 0) return false;
    this.slots[k] = id;
    this.spent += this.button(id).cost;
    this.checkAvailable();
    return true;
  }
  // UnuseRobot @ 0x1003d630: its slot empties and its price comes back.
  unuseRobot() {
    const k = this.slots.indexOf(this.selectedId);
    if (k < 0) return false;
    this.slots[k] = 0;
    this.spent -= this.button(this.selectedId).cost;
    this.checkAvailable();
    return true;
  }
  // CheckAvailable @ 0x1003d820, for every choice button: one not chosen and over the remaining
  // budget is disabled.
  checkAvailable() {
    for (const b of this.buttons) b.enabled = this.slots.includes(b.id) || this.remaining >= b.cost;
  }

  // What a mouse-down at a screen point presses (the window starts below the 20-pixel menu bar).
  hit([h, sv]) {
    const v = sv - 20;
    /** @param {number[]} p @param {number[]} size */
    const inside = (p, size) => h >= p[0] && h < p[0] + size[0] && v >= p[1] && v < p[1] + size[1];
    const b = this.buttons.find(b => inside(b.at, CHOICE_SIZE));
    if (b) return b.enabled ? { name: 'select', id: b.id } : null;
    if (inside(USE_AT, USE_SIZE)) return this.canUse ? { name: 'use' } : null;
    if (inside(UNUSE_AT, USE_SIZE)) return this.canUnuse ? { name: 'unuse' } : null;
    if (inside(OK_AT, OK_SIZE)) return { name: 'ok' };
    if (inside(CANCEL_AT, OK_SIZE)) return { name: 'cancel' };
    return null;
  }

  // CheckHelpLine: the help string (STR# 1106) of the control under a screen point, 0 for none.
  // OK 1, Cancel 2 and Use 7, Don't Use 8 (MakeUseButtons); a chosen slot 5 (MakeChosenPalette);
  // a choice button 6. Like a click, it finds only controls with a command, so a disabled button
  // or an empty slot leaves the default line (robot-options-1 19600: the mouse rests on Use, off
  // since the robot is chosen).
  helpAt([h, sv]) {
    const v = sv - 20;
    /** @param {number[]} p @param {number[]} size */
    const inside = (p, size) => h >= p[0] && h < p[0] + size[0] && v >= p[1] && v < p[1] + size[1];
    if (this.buttons.some(b => b.enabled && inside(b.at, CHOICE_SIZE))) return 6;
    if (this.slots.some((id, k) => id && inside(SLOT_AT(k), SLOT_SIZE))) return 5;
    return this.canUse && inside(USE_AT, USE_SIZE) ? 7 : this.canUnuse && inside(UNUSE_AT, USE_SIZE) ? 8
      : inside(OK_AT, OK_SIZE) ? 1 : inside(CANCEL_AT, OK_SIZE) ? 2 : 0;
  }

  // One pass: a click presses a button. The first later pass with the mouse up releases it, and it
  // acts two passes after that; it shows its pressed frame from the pass after the press until it
  // acts. robot-options-1 fits this for all four clicks it logs, each down and up within 4 ticks:
  // Don't Use 19220 acts at 19253, Use 19544 at 19576 and 19770 at 19810, Don't Use 19978 at
  // 20023, each the 4th pass after the press; Hacker 3 (19655) moves the highlight at 19749,
  // also the 4th. Which code holds the click back is not known.
  step(game, input) {
    this.selectedAt ??= game.lastTime;
    if (input.click && !this.pressed) {
      const p = this.hit(input.click);
      if (p) { this.pressed = p; this.pressedFrame = game.frame; this.releasedFrame = 0; }
    }
    if (this.pressed && !this.releasedFrame && this.pressedFrame < game.frame && !input.down) this.releasedFrame = game.frame;
    if (this.pressed && this.releasedFrame && game.frame >= this.releasedFrame + 2) {
      const p = this.pressed;
      this.pressed = null;
      game.sound(27011, null); // Button Click
      if (p.name === 'select') { this.selected = p.id - 0x758; this.selectedAt = game.lastTime; } // 0x1bb
      else if (p.name === 'use') { if (this.useRobot()) this.startTokenSlide(); } // 0x539, UseRobot(1)
      else if (p.name === 'unuse') { if (this.unuseRobot()) this.startTokenSlide(); } // 0x53a
      else this.done = p.name;                                   // 0x329 OK, 0x333 Cancel
    }
    this.red.step(game);
    this.blue.step(game);
  }
}
