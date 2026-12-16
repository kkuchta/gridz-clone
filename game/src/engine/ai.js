// Computer players. Creation is exact, including every random draw; decisions are a hook.
//
// Difficulty (+0xa60) picks the class in CreateOtherPlayer @ 0x10031540:
//   1 AIPGController3: does nothing and never draws a random number, so it is exact as is.
//   2 AIPGController4, 3 AIPGController5: decide every moveTime ticks. Their decision logic is
//     being mapped in the robot and AI decompile thread; `decide` below is where it goes.
import { Controller } from './thing.js';
import { getRobotCost } from './constants.js';

export class AIController extends Controller {
  constructor(aiType, rng, settings) {
    super();
    this.aiType = aiType;
    if (aiType === 2 || aiType === 3) {
      // AIPGController4::__ct @ 0x10060ff0 (AIPGController5 calls it first).
      this.unknownD4 = 30 + rng.getRandom(21, 'AIPG4 ct +0xd4') - 10;
      this.searchAngle = Math.fround(rng.getRandom(360, 'AIPG4 ct angle'));
      this.searchStep = Math.fround(rng.getRandom(16, 'AIPG4 ct step') + 15);
      this.setMoveTime(rng, settings.moveTimeMin, settings.moveTimeMax);
      this.setRobotLevels(rng, settings.robotLevels);
    }
  }

  // SetMoveTime @ 0x100648a0
  setMoveTime(rng, min, max) {
    this.moveTime = min;
    if (min < max) this.moveTime += rng.getRandom(max - min + 1, 'SetMoveTime');
  }

  // SetRobotLevels @ 0x10064ae0, copied as written, including the probe counter checked after
  // the step and the builder pair forced to {lo=1} or {hi=1}.
  setRobotLevels(rng, a) {
    let s = rng.getRandom(6, 'SetRobotLevels');
    for (let n = 0, done = false; !done;) {
      if (a[s] === 0) done = true;
      else if (++s > 5) s = 0;
      if (++n > 5) done = true;
    }
    const at = k => a[(s + k) % 6];
    let bLo = at(0), sLo = at(1), hLo = at(2), bHi = at(3), sHi = at(4), hHi = at(5);
    if (bHi < bLo) [bLo, bHi] = [bHi, bLo];
    if (bLo === 0) bHi = 1; else bLo = 1;
    if (sHi < sLo) [sLo, sHi] = [sHi, sLo];
    if (hHi < hLo) [hLo, hHi] = [hHi, hLo];
    this.levels = { builder: [bLo, bHi], striker: [sLo, sHi], hacker: [hLo, hHi] };
    this.costs = {
      builder: getRobotCost(0x28),
      striker: getRobotCost((sLo || sHi) + 0x2c),
      hacker: getRobotCost((hLo || hHi) + 0x31),
    };
  }

  // AIPGController4::PrivateChange @ 0x100613c0 (type 1 uses AIPGController::PrivateChange,
  // whose decisions have no effect). The timer compare is unsigned, as in the original.
  privateChange(piece, game) {
    if (this.killed) return false;
    if (!piece.inGame) return false;
    this.moveTimer = ((this.moveTimer ?? 0) + game.dt) | 0;
    if ((this.moveTimer >>> 0) > (this.moveTime >>> 0)) {
      if (this.aiType === 3) this.moveTimer = 0;
      else this.moveTimer = (this.moveTimer - (this.moveTime ?? 0)) | 0;
      if (this.aiType !== 1) this.decide(piece, game);
    }
    game.checkEnergy(piece);
    return false;
  }

  // Hook for the AIPGController4/5 decision (ComputeVariables, ComputeNeeds, CheckNeeds in
  // docs/decompile/ai-players.md). Draws no random numbers until it is ported.
  decide(_player, _game) {}
  postSpotAvailable(_px, _py) {}
}
