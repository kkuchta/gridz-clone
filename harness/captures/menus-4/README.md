# Capture: a saved game resumed, and a second New Game

A live recording at 640×480 from launch, on the machine rebuilt on 2026-12-18 (code base `0x3e2cdc40`), with no pokes. It ends in the second game's level 1 at tick 30990. Ticks count from ⌘O. Steps and screenshots as in menus-3 (`steps.jsonl`, `shots/`).

| Step | Ids made |
|---|---|
| ⌘O to the main menu | 292 (the pointer crossed Custom Level's help text) |
| New Game, OK (level 1 setup and its first 600 ticks) | 71, 1407 + 14 |
| ⌘Q in play, back to the main menu | 117 |
| **Saved Game**: one entry, "Harness", level 1, 0 tokens (starting a game saves it) | 186 |
| Clicking the entry, then OK: the game resumes on level 1 | 0, then 779 |
| ⌘Q, back to the main menu | 117 |
| New Game, OK (a second new game) | 71, 764 + 14 |

The resumed level and the second new level each take about half of the first level's setup ids, as win-1 found for a second New Game: art loaded by the first game stays alive (605 `AnimWorld`s at the end).

Files as in menus-3. The id replay matched all 104 shared screens.
