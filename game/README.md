# Gridz in the browser

A JavaScript clone of Gridz 1.5.1, built to match the original tick for tick. The simulation (`src/engine/`) is separate from the drawing and sound code (`src/render.js`, `src/assets.js`). It reads the art, sounds, and level table straight from `original/`, and the random-number, movement, and energy code from `re/reference/gridz.mjs`.

## Running it

Serve the repository root over HTTP and open `/game/`:

```sh
python3 -m http.server 8000      # then open http://localhost:8000/game/?level=1
node --test game/test            # engine tests
node game/tools/replay.mjs run.json [--full] [--out frames.jsonl]
```

`?level=N` starts campaign level N, and `?type=2|3|4` picks the percent, timed, or flag game. Click an empty post corner to plant a post. Click one of your own tiles to buy the chosen robot there. To steer a robot, click it, then right-click where it should go. Up and Down move the camera, A and D slide it, and Left and Right turn it.

## Replays

The game has no fixed tick. Each pass of the loop advances the world by the ticks since the last pass, so a replay records one input per pass:

```json
{ "header": { "seed": 1, "sound": true, "level": 0, "gameType": 1, "aiType": 2 },
  "frames": [ { "now": 1234, "cam": 0, "cmds": [ { "click": [33, 0, 33], "tool": 40 } ] } ] }
```

- `now` is `TickCount()` for that pass. The engine applies `Controller::ChangeTime`: `dt = now - lastTime`, except on the first pass, where `dt` stays 0.
- From the emulator harness, take `now` and the game's `lastTime` from each frame's log entry. Do not use the harness `dt` field, which counts ticks between hook hits.
- If a frame carries `lastTime`, the replay stops with an error when the engine's clock disagrees.
- `sound` and `cam` (camera heading) are simulation inputs. Guide voice lines draw random numbers only when sound is on, and bored robots turn relative to the camera.

`replay.mjs` writes one JSON line per frame with the following fields:
- `now`, `dt`, the RNG seed, and the draw count;
- each player's energy, energy remainder, tile count, and percent;
- each robot's position, heading, armor, and state table;
- a hash of the board.

`--full` adds every board cell. In the browser, **Save replay** downloads the session and **Verify replay** re-runs it headless against the live state.

## Checking against the original

`node game/tools/compare-capture.mjs harness/captures/<name>` replays an emulator capture through the engine, using the capture's own frame times, and stops at the first frame where the random calls differ. For captures that log the camera (`camera-1`), it also compares robot and computer-player positions. `--trace` prints every frame, and `--ai` adds the computer player's timer and needs. `ci.sh` runs it on every committed capture.

Both level 1 captures match from the first game frame to the end: all random calls, in order and per frame, and every position the capture logs. The engine skips 14 random calls the original makes after building the level and before its first frame (ticks 9601–9675 in `new-game-1`), which are not mapped yet.

## What matches the original and what does not yet

Transcribed from the decompile (`docs/decompile/`):
- the frame order and `dt`;
- the shared random stream and every setup draw (AI constructors, `SetMoveTime`, `SetRobotLevels`, `MakeRobot` headings, `MakeTokens`);
- level loading and starting positions (decoded from the PowerPC jump table);
- planting, activation, walls, the flood-fill capture, and wall and post destruction;
- energy income and unit costs;
- the percent, timed, and elimination win checks;
- the robot steering core, `LimitMotion`, `IsPinned`, and pushes from `robots.md`, and every robot's state tables and animation steps, run from the original Control scripts (`game/tools/build-scripts.mjs` generates `src/engine/scripts.js`);
- collisions from `collisions.md`: box sizes, the area grid, slot order, the handler table, the AI sensors, the camera wake-up, and the pulse ring and flail ball handlers;
- the computer players from `ai-players.md`: difficulty 1 (`AIPGController3`), the difficulty 2 needs and state machine (`AIPGController4`), and the difficulty 3 event queue (`AIPGController5`), including the original's bugs.

Provisional, each marked in the code:
- the camera's pose, which bored robots turn towards and which wakes Things that lack the always-update flag; how the original moves it is not mapped, so replays carry it;
- the cursor and cursor-shadow handlers, which only select robots with the mouse;
- the level-specific robot subclasses (whip, flail, pulses, cannon, hover, back-off), which run their base class;
- the trail puff that Builder 4's boredom script spawns, which takes a Thing slot;
- the flag game, and the timed game's starting time;
- rendering, which is a flat top-down map rather than the original's 3D camera.
