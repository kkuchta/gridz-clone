#!/usr/bin/env node
// Replay a recorded input + tick-delta sequence and dump per-frame state as JSON Lines.
//   node game/tools/replay.mjs <replay.json> [--full] [--out frames.jsonl]
// Run from the repository root.
import { readFileSync, writeFileSync } from 'node:fs';
import { parseLevels, LEVELS_PATH } from '../src/engine/levels.js';
import { runReplay } from '../src/engine/replay.js';

const args = process.argv.slice(2);
const file = args.find(a => !a.startsWith('--'));
if (!file) { console.error('usage: replay.mjs <replay.json> [--full] [--out file]'); process.exit(2); }
const outAt = args.indexOf('--out');
const levels = parseLevels(readFileSync(LEVELS_PATH));
const replay = JSON.parse(readFileSync(file, 'utf8'));
const { frames } = runReplay(levels, replay, { full: args.includes('--full') });
const text = frames.map(f => JSON.stringify(f)).join('\n') + '\n';
if (outAt >= 0) writeFileSync(args[outAt + 1], text); else process.stdout.write(text);
