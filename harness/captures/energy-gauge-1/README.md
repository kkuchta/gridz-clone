# Capture: when the red energy gauge redraws after a post is planted (play-1, ticks 10380–10560)

**Answer: the console draws the number before the payment.** The post planted at tick 10461 pays inside the pass whose ChangeTime ran at 10446, but that pass already drew 32 at 10458. The next pass copies 31 into the gauge at 10463 and draws it at 10476. The screen shows 32 through tick 10476 and 31 from tick 10477.

A `replay` of `play1` (the recording behind `captures/play-1/`), cut off after tick 10560: `replay play1 --ticks 10561 --every 30 --window 10440:10500 --regions examples/gridz_energy_gauge_regions.json` with frame hooks on the functions below. `--window` also saves every tick from 10440 to 10500.

## One pass, in instruction order

| Tick | icount | Hit |
|---|---|---|
| 10446 | 47463030159 | ChangeTime, now 101932 |
| 10446 | 47463045781 | SetEnergyValue(red gauge, 32), was 32 |
| 10446 | 47463051237 | SetEnergyValue(yellow gauge, 1), was 0 |
| 10458 | 47464887589 | DrawScore(red), draws **32** |
| 10458 | 47464899236 | DrawScore(yellow), draws 1 |
| 10461 | 47466460597 | PlayerPieceSprite::TakeEnergy(human 0xdf3f680, 1), live energy 32 |
| 10461 | 47466460615 | PowerGridGame::PlantPost |
| 10461 | 47466460760 | Board::PlantPost(x 8, z 7, owner 1, 10) |
| 10463 | 47467409420 | ChangeTime, now 101949 |
| 10463 | 47467411086 | SetEnergyValue(red, **31**), was 32 |
| 10476 | 47470122863 | DrawScore(red), draws **31** |

Each pass runs ChangeTime, then both SetEnergyValue calls (each copies a player's live energy into the gauge's +0x15a), then both DrawScore calls about 12 ticks later, near the end of the pass. Input handling comes after the draws: the click's TakeEnergy, then PlantPost. So a payment made by a click shows on screen one pass later. `PowerGridGame::TakeEnergy` (code+0x361d0) never ran in this window; the human's click calls `PlayerPieceSprite::TakeEnergy` directly.

The red gauge's digits change on screen at tick 10441 (31 → 32, drawn at 10440) and at 10477 (32 → 31, drawn at 10476).

## Files

- `gauge.jsonl`: every hit from tick 10380 to 10560 in icount order, with `tick` and `icount`.
  - ChangeTime rows carry `now` (r4).
  - SetEnergyValue rows carry `gauge` (r3), `value` (r4), and `old` (the long at +0x15a before the store).
  - DrawScore rows carry `gauge` and `drawn` (the long at +0x15a, the number it draws).
  - PlayerPieceSprite::TakeEnergy rows carry `player` (r3), `r4`, and `live_energy` (the long at +0x14e, before the take).
  - Board::PlantPost rows carry `board`, `x`, `z`, `owner`, and `r7`. PowerGridGame::PlantPost rows carry `game`.
  - `Random` rows are the Random return hook play-1 was recorded with (`result`).
  - The gauge field is a long (`SetEnergyValue__19VerticalGuageDirectFl` stores 4 bytes), and so is the player's energy.
- `frames/`: a screenshot at every tick from 10440 to 10500, plus every 30th tick from 10380 to 10560.
- `state.jsonl`: the harness state for those same ticks. `run.json`, `qemu_args.json`: as in the other captures.
