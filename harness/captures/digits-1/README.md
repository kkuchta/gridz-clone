# Capture: every digit in the token count, the level label, and the level summary

**This capture changes the game with pokes,** so the clone has to apply them too. It replays `hacker-1`'s inputs (two poked hackers win level 1) and pokes the numbers each text draws, so every digit 0–9 shows in each text. A replay of it matches its Random results.

| Poke | Text | Shows |
|---|---|---|
| `code+0x41088:r5=499602d2` | `ShowLevelSummery`'s "Level %d" format call | "Level 1234567890" |
| `code+0x77e80#1`, `#2:r4=499602d2` | `UIPGController::CheckEnergy`'s plain token count (`SetText(long)`) | "1234567890" |
| `code+0x29c30#3:r3+0x306>0x184=0005`, `#5:...>0x186=0001` | the human's tokens (+0x184) and captured tokens (+0x186), at the 3rd and 5th DoClick, so the "N + M" form appears | |
| `code+0x77e98:r5=00003039`, `r6=00010932` | the "%d + %d" format call | "12345 + 67890", whose leading 1 is off the left edge: "2345 + 67890" |
| `code+0x3f5e8:r0=00007000` | `ShowGameSummery`'s "all tokens collected?" compare, so it takes the "%d  (%d left on board)" branch | |
| `code+0x3f610:r5=499602d2`, `r6=3d5b2a34` | Tokens Collected | "1234567890  (1029384756  left…", cut off at the window's right edge |
| `code+0x3f6d4:r4=499602d2` | Total Tokens | "1234567890" |
| `code+0x3f78c:r4=000181cd` | Percent of Gridz Owned | "98765" |

`--poke` follows a pointer with `>`: `r3+0x306>0x184` writes at `*(r3+0x306) + 0x184`. `hooks.jsonl` logs each write with its tick.

## Frames to read

- `009690`, `009720`, `012000`: the plain token count "1234567890" at view (36, 20) and "Level 1234567890", both clean. In `009660` the help line's "None" overlaps the count.
- `012150`: "2345 + 67890" and the level label.
- `013110`, `013200`, `013350`: the summary, fully drawn. The values are clear; the home robot passes over the labels, not the values.
- `002400` ("Make your choice and click on it.") and `003000` ("Choose your color, enter your name, and click “OK”."): the only help-line text other than "None". These are the menu screens, where the help line sits elsewhere. During play the help line was set to the empty string every pass, and hovering the palette produced no help text.

## Files

- `text.jsonl`: from a replay with `examples/gridz_text_regions.json`. `SetText` rows: every `TextBackground::SetText(PUc)` call with its string, and `helpLine` true for the help line (`game+0xabc`). `StringWidth` rows: as in `hacker-1`'s `text.jsonl`.
- `hooks.jsonl` (Random results and pokes), `state.jsonl` (every 30th tick), `inputs.json`, `inputs_applied.jsonl`, `run.json`, `qemu_args.json`: from the recording, which used `examples/gridz_click_regions.json` and the click hooks.
