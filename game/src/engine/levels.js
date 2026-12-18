// Lvls 1000 "Game Progression": big-endian short count, then count records of 11 shorts.
// Field meanings are in docs/decompile/gridz-reference.md (Levels).

export const LEVELS_PATH = 'original/resources/Gridz f/GridzTM/Lvls/1000 Game Progression.bin';

export function parseLevels(bytes) {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const count = view.getInt16(0, false);
  const levels = [];
  for (let i = 0; i < count; i++) {
    const w = [];
    for (let k = 0; k < 11; k++) w.push(view.getInt16(2 + (i * 11 + k) * 2, false));
    levels.push({
      boardSize: w[0],
      enemies: w[1],
      tokens: w[2],
      moveTimeMin: w[3],
      moveTimeMax: w[4],
      robotLevels: w.slice(5, 11),
    });
  }
  return levels;
}

// PowerGridGame::LoadNextLevel @ 0x1003f070: copy record `index` into the game settings.
// Players (+0x316) counts you too, so it is enemies + 1.
export function levelSettings(levels, index) {
  const l = levels[index];
  if (!l) throw new Error(`no level ${index}; the table has ${levels.length}`);
  return {
    boardSize: l.boardSize,
    players: l.enemies + 1,
    tokens: l.tokens,
    moveTimeMin: l.moveTimeMin,
    moveTimeMax: l.moveTimeMax,
    robotLevels: l.robotLevels.slice(),
  };
}

// AnotherLevel @ 0x10040290, its branch straight after the Custom Level screen: no Lvls record,
// no tokens on the board, AI move time 20-40, and the computer players' robot levels rolled from
// the token count t (bank item 0). The top three rise by t's tier, which spends it; what is left
// lifts the first three, drawing GetRandom(3) or GetRandom(2) for each from 30 up. Those are its
// only random draws.
export function customSettings({ boardSize, enemies }, t, rng) {
  const robotLevels = [1, 1, 1, 0, 0, 0];
  for (const [min, level] of [[120, 5], [60, 4], [30, 3], [15, 2]]) {
    if (t < min) continue;
    robotLevels.fill(level, 3); t -= min; break;
  }
  for (let i = 0; i < 3; i++) {
    if (t >= 60) robotLevels[i] = 2 + rng.getRandom(3, 'custom robot level');
    else if (t >= 30) robotLevels[i] = 2 + rng.getRandom(2, 'custom robot level');
    else if (t >= 15) robotLevels[i] = 2;
  }
  return { boardSize, players: enemies + 1, tokens: 0, moveTimeMin: 20, moveTimeMax: 40, robotLevels };
}
