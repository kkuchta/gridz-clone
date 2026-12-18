// node --test game/test   (run from the repository root)
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { Sound, SET } from '../src/sound.js';

// A stand-in AudioContext that records which sounds start and stop.
function fakeContext(log) {
  return {
    state: 'running', destination: {},
    createGain() { return { gain: {}, connect() {} }; },
    createBufferSource() {
      const src = { playbackRate: {}, connect() {}, start() { log.push(`start ${src.buffer.id}`); }, stop() { log.push(`stop ${src.buffer.id}`); } };
      return src;
    },
  };
}

test('sounds outside the set are silent, and the 13th sound cuts off the oldest', async () => {
  const log = [];
  const ids = [27001, 27002, 27003, 27004, 27005, 27006, 27007, 27008, 27010, 27011, 27012, 27013, 27014];
  const sound = new Sound({}, { [SET.MAIN]: ids, [SET.TITLE]: [30000] }, /** @type {any} */ (fakeContext(log)));
  for (const id of [...ids, 30000]) sound.buffers.set(id, Promise.resolve({ audio: { id }, rate: 1 }));
  sound.useSet(SET.MAIN);
  sound.play(30000);
  for (const id of ids.slice(0, 12)) sound.play(id);
  await new Promise(r => setTimeout(r));
  assert.deepEqual(log, ids.slice(0, 12).map(id => `start ${id}`));
  log.length = 0;
  sound.play(27014);
  await new Promise(r => setTimeout(r));
  assert.deepEqual(log, ['stop 27001', 'start 27014']);
  log.length = 0;
  sound.useSet(SET.TITLE);
  assert.equal(log.length, 12);
});
