// Replays: a session header plus one input record per pass of the event loop.
//
//   { "header": { "seed": 1, "sound": true, "level": 0, "gameType": 1, "aiType": 2 },
//     "frames": [ { "now": 1234, "keys": [126], "mouse": [320, 345], "click": [320, 345], "cmds": [] }, ... ] }
//
// `now` is TickCount() for the pass. Leave it out and give `dt` for synthetic runs. Harness
// captures also carry the game's own `lastTime`; when present, runReplay checks that the engine
// derived the same clock (the harness's own `dt` field counts ticks between hook hits and is
// not used). `mouse`, `click` and `down` are the player's mouse (see game.js). Commands, for
// scripted runs: { click: [x, y, z], tool: type } plants or buys at a world point like a click on the
// board, { guide: { robot, angle, ticks } } steers a robot, { order: { robot, state } } gives it
// a command state. `nextLevel: { bulletSeeds? }` leaves an ended level through its summary
// screen before the pass, as the Next Level or Try Again button does.
import { Game } from './game.js';

/**
 * @param {object[]} levels
 * @param {{ header?: object, frames: { lastTime?: number, [input: string]: any }[] }} replay
 * @param {{ onFrame?: (snap: object, game: Game) => void, full?: boolean }} [options]
 */
export function runReplay(levels, replay, { onFrame, full = false } = {}) {
  const h = replay.header ?? {};
  const game = new Game({ levels, ...h });
  const out = [];
  for (const f of replay.frames) {
    const before = game.lastTime;
    if (f.lastTime !== undefined && f.lastTime !== before) {
      throw new Error(`frame ${game.frame + 1}: harness lastTime ${f.lastTime}, engine ${before}`);
    }
    game.step(f);
    const snap = game.snapshot(full);
    out.push(snap);
    onFrame?.(snap, game);
    game.events.length = 0;
  }
  return { game, frames: out };
}

// Recorder used by the browser: everything the simulation reads, frame by frame.
export class Recorder {
  constructor(header) { this.header = { ...header }; this.frames = []; }
  push(frame) { this.frames.push(JSON.parse(JSON.stringify(frame))); }
  toJSON() { return { header: this.header, frames: this.frames }; }
}
