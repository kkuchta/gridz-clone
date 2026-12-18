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
  return (/** @type {number} */ i) => {
    pass = i;
    if (h.freeze && h.freeze[1] >= 0 && i >= h.freeze[1]) g.captureFrozen = false;
  };
}
