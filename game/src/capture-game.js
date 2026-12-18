// A game set up as an emulator capture's run, with the pokes the capture made. compare-capture.mjs
// builds the description from the capture's logs and run.json and saves it as a replay's header;
// the browser's replay view (game/?replay=) reads it back. Both run the game the same way:
// newCaptureGame, then beforePass(i) before game pass i.
//
// Beyond the Game's own options, the description can carry:
//   customChoices        a custom game's robot choices: its robot options screen's OK goes
//                        straight to the level (custom-level-1)
//   p2Energy             player 2's energy as the first game pass begins (an energy poke at the
//                        first AIPGController4::PrivateChange, code+0x613c0)
//   robotTypes           {n: type}: purchase n (from 1) makes that robot instead of the tool's (type
//                        pokes at PlayerMakeRobot's entry, code+0x32e20); the price stays the tool's
//   gaugeEnergy          [pass, energy]: player 1's energy set at game pass `pass`'s CheckGuages (a
//                        poke at the nth CheckGuages, code+0x3b2c0, which runs once a pass)
//   freeze               [purchase, thawPass]: from that PlayerMakeRobot on, every robot's shared
//                        frame step (RobotWorkerController::PrivateChange, code+0x65230, poked to
//                        blr) is skipped, and from game pass thawPass (-1: never) it runs again
//                        (selection-1 and -2); the subclasses' own steps before it still run
//   tokenFields          [[pass, field, value]]: the human's `tokens` (+0x184) or `tokensCaptured`
//                        (+0x186) set before game pass `pass` (a poke at a DoClick, code+0x29c30;
//                        digits-2's 10657 DoClick is the last thing in its pass, and the next
//                        pass's CheckEnergy shows the new count 17k instructions later)
//   texts                what poked texts show (digits-2), each by the call's hit number:
//                        level {hit: n} for ShowLevelSummery's "Level %d" (code+0x41088 r5), on
//                        the hit-th level this run plays; count {hit: n} for CheckEnergy's
//                        SetText(long) (code+0x77e80 r4); pair {hit: [a, b]} for its "%d + %d"
//                        (code+0x77e98 r5, r6); summary {split, collected, left, total, percent}
//                        for ShowGameSummery's lines (code+0x3f5e8 r0 takes the "left on board"
//                        branch, +0x3f610 r5 and r6, +0x3f6d4 r4, +0x3f78c r4). They land on
//                        g.captureTexts, which render.js takes as ui.texts.
import { Game } from './engine/game.js';
import { WorkerController } from './engine/robots.js';

// The blr returns r3, the controller's address, so a frozen robot counts as changed.
const step = WorkerController.prototype.privateChange;
WorkerController.prototype.privateChange = function (r, g) { return g.captureFrozen ? true : step.call(this, r, g); };

/**
 * @param {any} levels
 * @param {any} h the description
 * @param {any} rng
 */
export function newCaptureGame(levels, h, rng) {
  const g = new Game({ levels, ...h, rng });
  if (g.options && h.customChoices) { g.options = null; g.robotChoices = h.customChoices; g.initSoundSet(1000); g.loadLevel(0); }
  return g;
}

/**
 * Applies the description's pokes to g and returns the hook to call before each game pass.
 * @param {any} g
 * @param {any} h
 */
export function applyCapturePokes(g, h) {
  if (h.p2Energy !== undefined) g.players[1].energy = h.p2Energy;
  if (h.robotTypes) {
    const buy = g.playerMakeRobot.bind(g);
    let n = 0;
    g.playerMakeRobot = (type, ...rest) => buy(h.robotTypes[++n] ?? type, ...rest);
  }
  let pass = -1;
  if (h.gaugeEnergy) {
    const check = g.checkGauges.bind(g), [at, energy] = h.gaugeEnergy;
    g.checkGauges = () => { if (pass === at) g.human.energy = energy; check(); };
  }
  if (h.freeze) {
    const buy = g.playerMakeRobot.bind(g);
    let n = 0;
    g.playerMakeRobot = (...a) => { if (++n === h.freeze[0]) g.captureFrozen = true; return buy(...a); };
  }
  if (h.texts) {
    // UIPGController::CheckEnergy @ 0x10077bd0 calls SetText only when (tokens, captured) differ
    // from its copy at +0xbc/+0xbe, which the controller's constructor sets to -1, so each level's
    // first pass sets it: SetText(long) with the tokens when none are captured, else "%d + %d". The
    // engine rebuilds the count every draw, so a poked string holds only until that pair changes.
    const { level = {}, count = {}, pair = {}, summary } = h.texts;
    /** @type {{ level?: string, tokens?: string, summary: any }} */
    const texts = g.captureTexts = { summary };
    let board = null, levels = 0, counts = 0, pairs = 0, seen = '';
    const check = g.checkEnergy.bind(g);
    g.checkEnergy = (/** @type {any} */ pl) => {
      check(pl);
      if (pl !== g.human || g.result) return;
      if (g.board !== board) { board = g.board; seen = ''; texts.level = level[++levels] === undefined ? undefined : `Level ${level[levels]}`; }
      const now = `${pl.tokens},${pl.tokensCaptured}`;
      if (now === seen) return;
      seen = now;
      if (!pl.tokensCaptured) texts.tokens = count[++counts] === undefined ? undefined : `${count[counts]}`;
      else texts.tokens = pair[++pairs] === undefined ? undefined : `${pair[pairs][0]} + ${pair[pairs][1]}`;
    };
  }
  return (/** @type {number} */ i) => {
    pass = i;
    for (const [at, field, v] of h.tokenFields ?? []) if (at === i) g.human[field] = (v << 16) >> 16;
    if (h.freeze && h.freeze[1] >= 0 && i >= h.freeze[1]) g.captureFrozen = false;
  };
}
