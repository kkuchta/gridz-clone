# Capture: the front end from launch, with every Help section and a click through the title

A live recording at 640×480 from launch, on a machine rebuilt from scratch on 2026-12-18 (code base `0x3e2cdc40`, as for the older captures), with no pokes. It ends on the main menu at tick 31245. Ticks count from ⌘O.

Steps, in `steps.jsonl` order (each row has `press`, the tick the input went in, and `tick`, when its screenshot `shots/TICK-NAME.png` was taken):

- **The title is cut short:** a click at (320, 240) at 1526 brings up the main menu by 2129.
- **Hovers** over each main-menu button: New Game, Saved Game, Custom Level, Help, Options, Net Play, Quit, then New Game again (90 ticks each).
- **About** (Apple menu) and **Set Custom Controls** (Controls menu), each opened twice. About is closed with OK both times; custom controls with Cancel the first time and OK the second, with nothing changed. `hooks.jsonl` has each `HandleMenu` (0x800001 About, 0x850002 custom controls).
- **Options** opened twice, each closed with Done.
- **Help:** How To Play (Next, Next, Previous, Done), Controls (Next, Previous, Done), Toolbot Technology (Done), NetGridz (Next, Previous, Done), Toolbots (its own viewer: Next, Next, Previous, Done at (590, 445)), Credits (a click anywhere returns), then the hub's Done.

## Objects made per step (`frontend-object-ids.jsonl`)

From a replay with `examples/gridz_object_id_frontend_regions.json` (the hooks of menus-1's README), which matched all 105 shared screens. 2260 objects are made and 2126 destroyed; rows as in play-1's `frontend-object-ids.jsonl`, with class names (`finalClass`) and every help-line `SetText`.

| Step | Ids |
|---|---|
| launch to the title, title before the click, the click to the main menu | 159, 17, 115 (291 in all, as from launch without the click) |
| hovers | New Game 1, Help 1, the rest 0 |
| About, custom controls (both times, OK or Cancel) | 0 |
| Options, its Done | 33, 117; the second time 33, 116 |
| Help hub, each Done back to it | 60 |
| How To Play, Next, Next, Previous | 76, 84, 89, 0 (Previous back to a page already built makes nothing) |
| Controls, Next, Previous | 83, 106, 83 |
| Toolbot Technology | 88 |
| NetGridz, Next, Previous | 89, 81, 89 |
| Toolbots, each Next and Previous | 38 each |
| Credits | 113 |
| the hub's Done to the main menu | 115 |

## Files

- `frontend-object-ids.jsonl`, `steps.jsonl`, `shots/` (PNG8, lossless).
- `polls.jsonl`: every `ChangeTime`, `DoClick`, `KeyboardSnapShot` and `CopyKeys` hit, in instruction order.
- `hooks.jsonl` (Random, HandleMenu), `inputs.json`, `inputs_applied.jsonl`, `keys.jsonl`, `state.jsonl` (every 300th tick), `run.json`, `qemu_args.json`: the recording.
