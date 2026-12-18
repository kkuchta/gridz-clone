# Capture: a Hacker Blip on the radar, level 21

A live recording of a new game with **Hacker Blips** ticked on the player setup screen (click at (343,128), tick 4786: `PostSprite::SetPostBlipState(1)`). A computer player's hacker damages one of player 1's posts, and the radar shows a blip there. Every tick from 11300 to 11520 is saved, from the pass before the damage until the blip is gone. After OK the player does nothing.

**This capture changes the game with two pokes,** kept in `run.json` under `pokes` (enslaver-2's recipe):

| Poke | Effect |
|---|---|
| `--poke code+0x48800:r3+0x15c=0014` | The new game starts on level 21 (tick 4938). |
| `--poke code+0x613c0:r4+0x14e=00001000` | At the first `AIPGController4::PrivateChange` (tick 10558), player 2's energy becomes 4096. It buys level-5 hackers (0x36), each with an Enslaver (0x31), from tick 10572. |

The game object is 0xdbaea40 and the code base 0x3e2cdc40.

## Files

- `frames/TICK.png`: every tick from 11300 to 11520, PNG8 (lossless for these frames). The radar is the red square at about (285–420, 20–150); the blip is at about (392–408, 127–143), next to player 1's square.
- `passes.jsonl`: for each frame, the game pass whose window blit is the last one before the screenshot.
- `blips.jsonl`: in instruction order, from 11300 to 11520: `ChangeTime`; every `PostSprite::ApplyDamage` (code+0x8bef0, `damage`); `PostSprite::ComputeMapLocation` (code+0x8c000); `PowerGridGame::MakeHackerBlip` (code+0x2fac0; r4 and r5 are the map location); its `Maker::Make` (code+0x7860); and every call on the blip Thing 0xdbb37c0: `Background::SetField` (code+0x8fd90), `SetTransferMode` (code+0x8fe70), `Thing::SetAlwaysUpdates` (code+0x20a0) and `Background::SetFrame` (code+0x8ff80). Rows on the blip carry `blip`: `type` (+0x10), `f12` (+0x12), `f20` (+0x20), `pos` (+0x64, three floats) and `raw` (0x140 bytes).
- `inputs.json`, `inputs_applied.jsonl`, `run.json`, `state.jsonl`, `qemu_args.json`: the recording.

## What it shows

- **Only damage to player 1's posts makes a blip.** `PostSprite::ApplyDamage` runs on other players' posts from tick 10634. The first hit on a player-1 post is at 11323: post 0xe11b0d0 at (42, 0, 42) takes −12 from code+0x8bd98. `ApplyDamage` then calls `ComputeMapLocation`, which gives (0x70, 0x70), and `MakeHackerBlip(game, 0x70, 0x70)`.
- **The blip is a `Background` on the radar, not a sprite on the board.** `Maker::Make` makes Thing 0xdbb37c0 (type 2, +0x20 = 0x11f) at (112, 112). Its z reads 49407.0. `MakeHackerBlip` sets transfer mode 0x24, always-updates, and field 3. Neither `Sprite_gdc::AddToScene`/`Project` nor `Background::AddToScene`/`Project` runs for it in this window.
- **Its animation runs frames 1, 2, 3, 2, 1, 0.** `SetFrame` is called from code+0x5ed0c at 11338 (1), 11356 (2), 11372 (3), 11386 (2), 11400 (1), 11472 (0) and 11485 (0). The screen follows. Counting white pixels in the 16×16 box at (392,127): 0 until 11336, 4 from 11337, 18 from 11370, 4 from 11470, and 0 from 11496.
