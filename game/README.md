# Gridz in the browser

A JavaScript clone of Gridz 1.5.1, built to match the original tick for tick. The simulation (`src/engine/`) is separate from the drawing and sound code (`src/render.js`, `src/assets.js`, `src/sound.js`). It reads the art, sounds, and level table straight from `original/`, and the random-number, movement, and energy code from `re/reference/gridz.mjs`.

## Running it

Serve the repository root with `game/tools/serve.py` and open `/game/`. It serves the page under the current commit (`/v/<commit>/game/`) and tells the browser to check every file, so a browser never runs files from before a push. In an Amp orb, `.amp/services.yaml` declares it as the `gridz-http` service, so `amp orb services ensure` starts it with its portal at `/game/`. A plain static server such as `python3 -m http.server` works too, but a browser may then keep running old files for hours after they change.

```sh
python3 game/tools/serve.py 8000  # then open http://localhost:8000/game/?level=1
node --test game/test            # engine tests
node game/tools/replay.mjs run.json [--full] [--out frames.jsonl]
```

`?level=N` starts campaign level N, and `?type=2|3|4` picks the percent, timed, or flag game. Clicks work as in the original. A palette button (or keys 1–9) picks its tool once you can afford it. A click in the view fires the tool at the 3D cursor, the ground point under the mouse. The post plants on the nearest corner for 1 energy. A robot tool buys that robot when the cursor is on your own tile, plants a free post on an unowned one, and goes back to the post once you can no longer afford it. To steer a robot, pick Select, click the robot, then right-click where it should go; the original's drag steering is not ported yet. The arrow keys slide your piece, and the camera above it, across the board, twice as fast with Shift and again with Caps Lock; it never turns.

## Replays

The game has no fixed tick. Each pass of the loop advances the world by the ticks since the last pass, so a replay records one input per pass:

```json
{ "header": { "seed": 1, "sound": true, "level": 0, "gameType": 1, "aiType": 2 },
  "frames": [ { "now": 1234, "keys": [126], "mouse": [320, 345], "click": [320, 345] } ] }
```

- `now` is `TickCount()` for that pass. The engine applies `Controller::ChangeTime`: `dt = now - lastTime`, except on the first pass, where `dt` stays 0.
- From the emulator harness, take `now` and the game's `lastTime` from each frame's log entry. Do not use the harness `dt` field, which counts ticks between hook hits.
- If a frame carries `lastTime`, the replay stops with an error when the engine's clock disagrees.
- `sound` and `keys` are simulation inputs. Guide voice lines draw random numbers only when sound is on. `keys` lists the Mac key codes held that frame (← 0x7b, → 0x7c, ↓ 0x7d, ↑ 0x7e, Shift 0x38, Caps Lock 0x39); the arrows slide the human's piece, and the camera follows it 5 units up. The digit keys (0x12–0x1d) press palette buttons.
- `mouse` is the game's mouse point `[h, v]` in Mac screen pixels (the 640×480 screen, menu bar included), as the pass sees it; it holds until a frame gives a new one. `click` is the point of a mouseDown that `DoClick` handled before the pass, and `down` says the button is still held. Scripted runs can instead pass `cmds` such as `{ "click": [33, 0, 33], "tool": 40 }`, which plants or buys at a world point.

`replay.mjs` writes one JSON line per frame with the following fields:
- `now`, `dt`, the RNG seed, and the draw count;
- each player's energy, energy remainder, tile count, and percent;
- each robot's position, heading, armor, and state table;
- a hash of the board;
- the tool and the 3D cursor.

`--full` adds every board cell. In the browser, **Save replay** downloads the session and **Verify replay** re-runs it headless against the live state.

## Checking against the original

`node game/tools/compare-capture.mjs harness/captures/<name>` replays an emulator capture through the engine, using the capture's own frame times, and stops at the first frame where the random calls differ. It also checks that level setup makes the same draws, with none skipped. For captures that log the camera (`camera-1`), it also compares token tiles and the positions of robots, computer players, and the camera. For captures that log the click path (`play-1`'s `clicks.jsonl`), it replays the player's mouse, clicks and arrow keys, and checks the tool, the cursor, and every post planted, each frame. The arrow keys come from the camera's moves, since they reach Gridz later than `inputs.json` says. `--trace` prints every frame, and `--ai` adds the computer player's timer and needs. `ci.sh` runs it on every committed capture.

`play-1`, a hand-played game, matches on all 339 frames: plants, three builders bought from the palette, pans, and the computer player's first striker. The two unplayed level 1 captures match from the first game frame to the end: all random calls, in order and per frame, and every position the capture logs. The engine skips 14 random calls the original makes after building the level and before its first frame (ticks 9601–9675 in `new-game-1`), which are not mapped yet.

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
- the human's piece and the camera from `player.md`: the arrows slide the piece a fixed 1.2 units per frame, `LimitMotion` clamps it, and the camera rides 5 units above it, waking Things that lack the always-update flag;
- the palette's tool states for robots (state 0x73b + k runs method 0x51f + k, read from the jump table), the button hit rectangles, and the default robot choices (builder, striker, hacker 1); the robot choice screen between levels is not ported;
- the cursor and cursor-shadow handlers, which only select robots with the mouse;
- the level-specific robot subclasses (whip, flail, pulses, cannon, hover, back-off), which run their base class;
- the trail puff that Builder 4's boredom script spawns, which takes a Thing slot;
- the flag game, and the timed game's starting time;
- rendering details: the phase of the home robot's spinning eyes (counted from when the renderer first draws them), and the human taking look 0 (red) with each computer player taking the next look.

## Drawing

`src/render.js` draws the 640×460 game window the way the original does. The original's screen is 640×480, with a 20-pixel menu bar above the window. The page shows the window at the largest whole number of screen pixels per game pixel that fits the browser window, so it never stretches. The 3D view is a level camera 5 units above your piece, facing −z (it never turns in single-player play), with a 192-pixel focal length and its centre at (320, 133). It starts under the Console art at row 134. The ground is texture-mapped row by row, like the original's FastBoard. Only a window of the board is drawn, 17.7 units to either side of the camera and 42.5 units ahead. Robots, posts, tokens and the home tower are stricter (FastBoard::IsLocationVisible): they draw only less than 36 units ahead and 17.34 to either side. The cursor skips that test. Unowned tiles use the board texture. Owned tiles use their player's texture from STR# 1900, in the player's colour. Walls have no art of their own: an owned tile's texture has a border built in, and that border is the wall you see. Robots draw the sheet frame that their animation list's current step names, at the view that matches their heading less half their bearing from the camera (`Sprite_gdc::Project`). Each sheet's `#Img` header sets its scale and anchor offset, so art draws at its own size at depth 3 × scale: 9 for robots and posts, 6 for tokens and the home robot. The frames were cropped to their pixels when the game was built, and each sheet's PNT# records where each crop sat in the uncropped frame. A frame is anchored at the uncropped frame's bottom centre, then moved by the `#Img` offset. That is why the home robot's head swings off the tower's axis as it turns. The home robot's eyes sit 3 units above its tower and spin at 3.75° per tick. Their clock starts when level setup makes them, so their first turn covers the whole level load (eye-spin-1). The robot you have selected stands on the PieceSelector ring, which steps one of its three frames every 8 ticks. The console shows the tool palette (Select, Post, builder 1, striker 1 and hacker 1 on every level, as the original has offline), a radar map with every tile in its owner's recoloured red, unowned ones dark red, and a black diamond at your piece, one gauge per player under its hook, with the percent owned as the bar and the energy as the number (a percent game also marks the target with a line), and the TOKENS pipe on the left, whose yellow ring rises with your tokens above their count. The engine does not count a player's tokens yet, so the display reads `tokens` and `tokensCaptured` on the human player and shows 0 until they exist. Each of the ten palette buttons sits under a sliding door (ButtonDoor.PICR, 9 frames). As in the original, every door starts opening on the level's first pass. Doors then step one 9-frame animation at a time, 5 ticks per frame and at most one frame per pass. Once a door is fully open, it shuts again if its tool is unaffordable or the slot is empty. The chosen tool has the Green Dots box, which alternates its two frames the same way. On a level's first frame the console is still bare, as in the original: every door is shut, the gauges have no digits, the ball is missing, the left pipe reads ENERGY, and the help line says "None". The scanner ball on the right shows the current tool. When you pick a tool, the ball shuts one frame per pass, swaps in that tool's picture, and opens again. The picture is a robot's sheet or player 1's power pole. It is shrunk by the latest tool's factor: 0.9 for the post, 0.7 for builders, 0.6 for strikers, and 0.55 for hackers. The factor changes even when the picture doesn't, so after a purchase reverts the tool to Post, a builder still inside draws at 0.9. Its frames play forward and back, one per pass, and scanner-1 matches this pass by pass. Select only shuts the ball, and a level starts with it shut. Other players' pieces are invisible, just as in the original (EnemyAI.PICR is blank). The spinning, ringed top on the ground is your 3D cursor (Arrow.PICR, 6 frames at 5 ticks each), drawn where the simulation places it while the mouse is over the view. Two units above it floats the tool icon. Over an unowned tile next to your post it shows the post you would plant, over your own tile the robot you would buy, and otherwise nothing. The original picks that picture after it draws, so each pass shows the previous pass's choice: just after a purchase the robot still floats there for a pass. Sprites draw back to front the way the original's in-view list orders them: each takes the slot for its quarter-unit depth bucket (ProjectedZSort), or the next free one, in the order the global Thing list holds them. So the cursor, which comes last, draws over a nearer robot whose bucket is taken but behind a nearer post (play-1 16020 and 14490). A post or robot shows only once the camera has woken it, so a new one appears from the pass after it is made. The Enslaver's whip is nine Pulse.PICR balls centred on its points. A spark, from a whip strike or a destroyed post, is a cloud that plays Sparks.PICR's eight frames centred above the struck point, while the camera keeps it awake. Thrown small sparks and robot debris draw in the exploded robot's owner's colour; sparks, fire, Z puffs and gear and shock parts never take a colour (each animation step's transfer mode decides). Bullets (Builder 4's pulse rings, Striker 4's cannonballs, the Boomer's parts, and the sparks they explode into) draw the same way from Bullet Control's animations, never in their shooter's colour, while the camera's box holds them. Centred sprites (whip pieces, trails and bullets) are laid out in whole pixels the way AnimWorld::DrawFrame does it, and shrunk by taking source pixel ⌊i · size / scaled size⌋, which puts bullet-seeds-1's cannonball on the original's pixels exactly; the pulse rings land about a pixel up and left of the original's. Text is the original's bitmap fonts, measured glyph by glyph from the captures (`game/tools/extract-glyphs.py` writes `src/glyphs.json`; no Apple font file is used), laid out the way TextBackground lays out a line, with its black shadow one pixel down and right: the level label and help line in Geneva 9 bold, the summary in Geneva 12 bold with Monaco 12 bold numbers. A character no capture shows yet falls back to a browser font. Centred lines use StringWidth, which at 12 points measures the smoothed outline font rather than the bitmap, so the two summary messages centre on the widths the harness logged. When a level ends, the summary shows over the running scene: the result in red and, after a win, the tokens and percent owned, with "done" and "next level" or "try again" signs that work. The simulation places the camera: 11 units up and 12 units behind your home tile at the start, and then wherever the arrow keys slide your piece (docs/decompile/player.md).

Before the game, the Toolbots loading picture shows while the art loads. Then the title screen plays its timed steps: the GRIDZ letters, the version and copyright, and four spinning robots seen from the title camera. A click or a key skips it, and `?level=N` goes straight to the game. The title's layout matches the `play-1` capture. Its steps run the original's timer: 60, 60, 60, then 300 ticks of summed frame `dt`, checked once per frame, with each new sprite drawn from the next frame. Fed play-1's frame times, it shows the robots on the same frames as the capture.

## Sound

`src/sound.js` plays the original's sampled `snd` effects at their exact sample rates. It only reacts to what the simulation reports and never changes the game. As in 1.5.1, sounds play on 12 channels taken oldest first, so a 13th overlapping sound cuts off the oldest. Only sounds in the current sound set play: the title loads `Slst` 1001 and each level loads `Slst` 1000, and loading a set silences every channel. The Presents screen's Roar plays as the title starts, but only when the browser already allows the page to play audio. The palette click comes from the engine, which emits it whenever a button clicks itself.

1.5.1 plays no music and ignores the volume settings. Its looped-sound and song routines are empty stubs, so the Background Sounds (29001–29006) it picks for a set never play. Its effect volume reaches only an empty `ChangeSoundVolume`. The sound and music-mode prefs only mark a Sound menu that 1.5.1 does not ship. Every effect therefore plays at full level, whatever the prefs say.

Most robot sounds use `StartSoundEffectIfInScene`, which plays only for a Thing the camera has woken. A `sound` event with `inScene: false` is skipped. Events without that field play.
