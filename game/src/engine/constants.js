// Numbers read from the decompiled game. Addresses point at the code they come from.

// Thing types (docs/decompile/gridz-reference.md, "Thing types").
export const T = {
  BULLET: 0x10, SENSOR: 0x16, CURSOR: 0x18, SENSOR2: 0x19, SHADOW: 0x1a,
  WALL_X: 0x20, WALL_Z: 0x21, PULSE_RING: 0x22, WHIP: 0x23, FLAIL_BALL: 0x24,
  POST: 0x27,
  BUILDER1: 0x28, BUILDER5: 0x2c,
  STRIKER1: 0x2d, STRIKER5: 0x31,
  HACKER1: 0x32, HACKER5: 0x36,
  HOME: 0x37,
  PLAYER: 0x13, // PlayerPieceSprite::__ct sets type 0x13 (0xa3 is its class)
};

export const isBuilder = t => t >= 0x28 && t <= 0x2c;
export const isStriker = t => t >= 0x2d && t <= 0x31;
export const isHacker = t => t >= 0x32 && t <= 0x36;
export const isRobot = t => t >= 0x28 && t <= 0x37;
export const robotLevel = t => (t === T.HOME ? 0 : ((t - 0x28) % 5) + 1);

// PowerGridGame::GetEnergyCost @ 0x10031e80.
const ENERGY_COST = {
  0x27: 1,
  0x28: 20, 0x29: 30, 0x2a: 45, 0x2b: 68, 0x2c: 101,
  0x2d: 40, 0x2e: 60, 0x2f: 90, 0x30: 135, 0x31: 203,
  0x32: 60, 0x33: 90, 0x34: 135, 0x35: 203, 0x36: 304,
};
export function getEnergyCost(type) {
  const c = ENERGY_COST[type];
  if (c === undefined) throw new Error(`GetEnergyCost: no cost for type 0x${type.toString(16)}`);
  return c;
}

// SetRobotCosts @ 0x1003da90 fills PowerGridGame+0x922 + 2*type for types 0x27..0x37.
// Type 0x27 is 0 here (GetEnergyCost says 1), and 0x37 is 0.
export function getRobotCost(type) {
  if (type === 0x27 || type === 0x37) return 0;
  return ENERGY_COST[type] ?? 0;
}

// Energy accumulation rate set by PopulateLevel1 (+0xa70).
export const ENERGY_ACCUM_RATE = 35;
export const START_ENERGY = 25; // PlayerPieceSprite::__ct, +0x14e
export const ENERGY_MAX = 0x7fff;

// World units per tile during play (Board::InitNewBoard -> SetWorldPerTile, 6.0).
export const WORLD_PER_TILE = 6;
export const HALF_TILE = 3;

// Game types (+0x320). ShowChoices resets to 1, the base game.
export const GAME = { BASE: 1, PERCENT: 2, TIMED: 3, FLAGS: 4 };

// Game controller states.
export const STATE = { PLAYING: 0x3e9, GAME_OVER: 0x359, ARROW_UP: 0x33b, ARROW_DOWN: 0x33c };

// Sound ids (snd resources in Gridz Data/Sound).
export const SND = {
  ACTIVATE_POST: 27001,       // 0x6979, Worker_Post for player 1
  ENEMY_ACTIVATE_POST: 27002, // 0x697a, Worker_Post for others
  BUILDER_DEATH: 27008,
  HACKER_DEATH: 27010,
  BUTTON_CLICK: 27011,
  TILE_CAPTURE: 27012,        // 0x6984, Board::ChangeOwner for player 1
  BAD_POST: 27013,            // 0x6985, Board::PlantPost failed (player 1)
  GOOD_POST: 27014,           // 0x6986, Board::PlantPost succeeded (player 1)
  CAPTURE_TOKEN: 27015,
  LOSE_TOKEN: 27016,
  HACKER_ATTACK: 27017,       // 0x6989
  ENEMY_HACKER_ATTACK: 27021, // 0x698d
};

// Offsets NearHomeTile @ 0x10083220 adds to a tile, from the table at 0x100a4924 (dy, dx).
export const NEAR_HOME_OFFSETS = [
  [-1, -1], [-1, 0], [-1, 1], [0, -1], [0, 0], [0, 1], [1, -1], [1, 0], [1, 1],
];

// GetStartingPosition @ 0x10039980. Player 1 starts at (size-2, size-2). The others come from
// the jump table at r2-0x1f0c (and the nested ones at r2-0x1f30, -0x1f58, -0x1f84), decoded
// from the PowerPC code. Keyed by player count (+0x316), then player number.
export function getStartingPosition(players, player, size) {
  const S = size, h = Math.trunc(S / 2);
  if (player === 1) return [S - 2, S - 2];
  const ring = { 2: [h, 1], 3: [h, S - 2], 4: [1, h], 5: [S - 2, h], 6: [1, 1], 7: [S - 2, 1], 8: [1, S - 2] };
  let p;
  switch (players) {
    case 2: p = { 2: [1, 1] }; break;
    case 3: p = { 2: [h, 1], 3: [1, h] }; break;
    case 4: p = { 2: [1, 1], 3: [S - 2, 1], 4: [1, S - 2] }; break;
    case 5: p = { 2: ring[2], 3: ring[3], 4: ring[4], 5: ring[5] }; break;
    case 6: p = { 2: ring[2], 3: ring[3], 4: ring[4], 5: ring[5], 6: ring[6] }; break;
    case 7: p = { 2: ring[2], 3: ring[3], 4: ring[4], 5: ring[5], 6: ring[6], 7: ring[7] }; break;
    case 8: p = { ...ring }; break;
    case 9: p = { ...ring, 9: [h - 1, h - 1] }; break;
    case 10: p = {
      2: [h, 0], 3: [h, S - 1], 4: [0, h], 5: [S - 1, h], 6: [1, 1], 7: [S - 2, 1], 8: [1, S - 2],
      9: [Math.trunc(S / 3) + 1, h], 10: [Math.trunc((2 * S) / 3), h - 1],
    }; break;
    default: throw new Error(`GetStartingPosition: ${players} players`);
  }
  // Player numbers outside the case leave the outputs unset in the original; callers never do it.
  return p[player] ?? null;
}

// Ten player looks, in the order the art files name them ("bar, <colour>.PICR").
export const LOOKS = [
  'light purple', 'orange', 'dark blue', 'hot pink', 'yellow',
  'dark purple', 'light blue', 'dark green', 'red', 'light green',
];
