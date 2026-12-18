// Campaign save files (PGSavedGameFile), kept in the browser's localStorage instead of the Mac's
// Gridz folder. New Game makes one (NewSavedGameFile @ 0x10048680, from ShowNewGameOptions'
// OK): the name, the colour, level 0 and the start time. ShowGameSummery rewrites it after each
// won level (WriteSavedGameData @ 0x10093da0): the next level, the tokens carried, the six robot
// choices, the difficulty (+0xa60), timed posts, hacker blips and the time of writing.
// The Saved Game screen lists them in directory order: GetSavedGames @ 0x10093cd0 iterates the
// folder, which HFS keeps sorted by file name, and each file is named after the player and
// the start time in seconds.

const KEY = 'gridz.saves';

/**
 * @typedef {{ file: string, name: string, look: number, level: number, tokens: number,
 *   robots: number[], aiType: number, timedPosts: boolean, blips: boolean, start: number, last: number }} Save
 */

/** @returns {Save[]} */
function read() {
  try { return JSON.parse(localStorage.getItem(KEY) ?? '[]'); } catch { return []; }
}
function write(saves) { localStorage.setItem(KEY, JSON.stringify(saves)); }

/** @returns {Save[]} */
export function listSaves() {
  return read().sort((a, b) => a.file.toLowerCase() < b.file.toLowerCase() ? -1 : a.file.toLowerCase() > b.file.toLowerCase() ? 1 : 0);
}

export function createSave({ name, look, aiType = 2, timedPosts = false, blips = false }, now = Date.now()) {
  /** @type {Save} */
  const save = { file: `${name.slice(0, 23)} ${Math.floor(now / 1000)}`, name, look, level: 0, tokens: 0,
    robots: [], aiType, timedPosts, blips, start: now, last: now };
  write([...read(), save]);
  return save;
}

/** @param {Save} save */
export function writeSave(save, now = Date.now()) {
  save.last = now;
  write(read().map(s => (s.file === save.file ? save : s)));
}
