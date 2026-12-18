# Capture: the About box and the Tool Palette Keys dialog during a game

A live recording at 640×480 from launch (code base `0x3e2cdc40`, the harness snapshot), with no pokes. Level 1 starts as in play-1. The game then opens About, and opens Controls → Set Custom Controls five times: it edits key 1 and cancels, edits it and confirms, reopens it, resets with Use Default Controls, and reopens it again. Ticks count from ⌘O.

**Cancel discards an edit, OK stores it at once, and Use Default Controls restores it.** The key table at `0xdb801d8` (64 bytes, logged at every `HandleMenu` return) holds Mac virtual key codes; byte 0 is tool key 1. It reads 0x12 ("1") until the OK at 11935, 0x0c ("Q") from that `HandleMenu` return (11952), and 0x12 again from Use Default Controls (12625). The dialog fills its fields from the table each time it opens: the third open shows Q, and the last shows 1.

## Timeline

`HandleMenu` (code+0xfbe0) gets `r3 = menu << 16 | item` and is called from code+0x10a2c (a menu-bar click) every time. It returns only after the dialog closes.

| Input tick | Action | `HandleMenu` | Key table byte 0 after |
|---|---|---|---|
| 0–4809 | ⌘O, New Game, OK. | | 0x12 |
| 10568–10625 | Apple menu, About Gridz. | 0x800001 at 10648 | |
| 10844 (down), 10845 (up) | OK (320, 402), held one tick. | returns 10857 | 0x12 |
| 10978–11037 | Controls → Set Custom Controls. | 0x850002 at 11059 | |
| 11261, 11287, 11369 | Click field 1 (212, 181), type Q, Cancel (277, 403). | returns 11386 | 0x12 |
| 11545–11602 | Set Custom Controls again. | 0x850002 at 11624 | |
| 11825, 11851, 11935 | Field 1, Q, OK (358, 403). | returns 11952 | **0x0c** |
| 12069–12124 | Set Custom Controls again; field 1 shows Q. | 0x850002 at 12147 | |
| 12391 | Cancel. | returns 12408 | 0x0c |
| 12549–12602 | Controls → Use Default Controls. | 0x850001 at 12624, returns 12625 | **0x12** |
| 12677–12738 | Set Custom Controls again; field 1 shows 1. | 0x850002 at 12761 | |
| 13009 | Cancel. | returns 13025 | 0x12 |

While a dialog is open the game stops, and the part of the screen the pulled-down menu covered stays near-white, srgb(248, 248, 248) (a tall strip on the left under the About box in frame 10700; a band under the Controls title in frame 11300), until the game redraws after `HandleMenu` returns.

## Files

- `frames/TICK.png`: every 30th tick, plus every tick in 10640–10910, 11050–11440, 11600–12000, 12250–12460, 12600–12660 and 12800–13140 whose screen differs from the tick before (1052 unchanged ticks are left out, so a missing tick looks like the one before it). PNG8, lossless.
- `handle-menu.jsonl`: one row per `HandleMenu` call: entry `tick` and `icount`, `r3`, `menu`, `item`, `lr`, `returnTick`, `returnIcount`, and `keyTableAtReturn` (the 64-byte table as hex, read at the return).
- `hooks.jsonl`: `Random` and `HandleMenu` returns from the replay, with `entry_caller`.
- `inputs.json`, `inputs_applied.jsonl`: the recording. `run.json`, `qemu_args.json`, `keys.jsonl`, `state.jsonl`: from the replay with `examples/gridz_dialog_regions.json`, which matched the recording.

This capture logs only the menus and dialogs, so ci.sh skips it.
