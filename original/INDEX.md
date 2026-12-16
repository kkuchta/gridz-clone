# Gridz 1.5.1 resource index

Generated from `resources/index.json`, which lists every resource with its size, attributes, and output files. Each resource sits at `resources/<file>/<TYPE>/<id>[ name].bin` with its conversions beside it. In folder names, `#` and spaces in type codes become `_` (`ICN#` → `ICN_`, `snd ` → `snd_`).

## What each type holds

| Type | Holds |
|---|---|
| `#Img` | Sprite sheet header, 9 words → `.json` (meaning not yet decoded) |
| `ALRT` | Alert template → `.json` |
| `Alst` | Animation list → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/` |
| `BNDL` | Finder bundle (raw only) |
| `CURS` | 16×16 cursor + mask → `.png` |
| `DITL` | Dialog item list → `.json` |
| `DLGX` | Appearance dialog extension (raw only) |
| `DLOG` | Dialog template → `.json` |
| `FREF` | File reference → `.json` |
| `GrdZ` | Creator signature string → `.json` |
| `ICN#` | 32×32 icon + mask → `.png` |
| `ICON` | 32×32 1-bit icon → `.png` |
| `Lvls` | Campaign table, 31 levels × 11 shorts → `.json` as words; fields are documented in `docs/decompile/gridz-reference.md` (Levels) |
| `MENU` | Menu → `.json` |
| `PICT` | QuickDraw picture → `.png` |
| `PNT#` | One point per frame, likely the sprite hot spot → `.json` |
| `SIZE` | Memory partition and flags → `.json` |
| `STR#` | String list → `.json` |
| `Slst` | Sound ID list for a screen → `.json` (-2/-1 look like markers) |
| `Stbl` | State table for a control or bot → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/` |
| `WIND` | Window template → `.json` |
| `actb` | Alert colour table (raw only) |
| `acur` | Animated cursor frame list → `.json` |
| `cfrg` | Code fragment entry: the PowerPC code is the data fork (`data_fork.pef`) |
| `cicn` | Colour icon → `.png` |
| `clut` | Colour table → `.png` swatch + `.json`. 1001 Standard Palette is the one every Quilt image uses |
| `dctb` | Dialog colour table (raw only) |
| `dlgx` | Appearance dialog extension (raw only) |
| `icl4` | 32×32 4-bit icon → `.png` |
| `icl8` | 32×32 8-bit icon → `.png` |
| `icm#` | 16×12 mini icon + mask → `.png` |
| `icm4` | mini 4-bit icon → `.png` |
| `icm8` | mini 8-bit icon → `.png` |
| `icns` | Icon family → `.png` (largest) |
| `ics#` | 16×16 icon + mask → `.png` |
| `ics4` | 16×16 4-bit icon → `.png` |
| `ics8` | 16×16 8-bit icon → `.png` |
| `ictb` | Item colour table (raw only) |
| `mctb` | Menu colour table (raw only) |
| `moov` | QuickTime movie header; merged with the data fork into a playable `movie.mov` |
| `plst` | Carbon property list (empty) |
| `pltt` | Palette Manager palette → `.png` swatch + `.json` |
| `pnot` | QuickTime preview reference (raw only) |
| `qDir` | Quilt Patchwork directory: 60-byte entries (type, id, size, offset into data fork, group name). Unpacked under `quilt/` |
| `snd ` | Sampled sound, 8-bit unsigned mono → `.wav` (+ `.json` with exact Fixed sample rate and loop points) |
| `styl` | TextEdit style run for the Read Me (raw only) |
| `vers` | Version (1.5.1) → `.json` |

## Gridz ƒ/Gridz™

| Type | Count | IDs |
|---|---|---|
| `ALRT` | 8 | 501–12002 |
| `BNDL` | 1 | 128 |
| `CURS` | 15 | 132–6527 |
| `DITL` | 21 | 300–6001 |
| `DLGX` | 22 | 300–6001 |
| `DLOG` | 14 | 300–6001 |
| `FREF` | 4 | 128, 129, 130, 131 |
| `GrdZ` | 1 | 0 |
| `ICN#` | 3 | -16455, 128, 129 |
| `ICON` | 2 | 401, 402 |
| `Lvls` | 1 | 1000 |
| `MENU` | 4 | 128, 129, 130, 133 |
| `PICT` | 4 | 1000, 1001, 1003, 11000 |
| `SIZE` | 1 | -1 |
| `STR#` | 110 | 301–13003 |
| `Slst` | 1 | 1005 |
| `WIND` | 1 | 1000 |
| `actb` | 3 | 501, 601, 12002 |
| `acur` | 2 | 128, 6501 |
| `cfrg` | 1 | 0 |
| `cicn` | 2 | 401, 402 |
| `clut` | 3 | 1001, 1002, 1003 |
| `dctb` | 13 | 300–6001 |
| `dlgx` | 14 | 300–6001 |
| `icl4` | 3 | -16455, 128, 129 |
| `icl8` | 3 | -16455, 128, 129 |
| `icm#` | 3 | -16455, 128, 129 |
| `icm4` | 3 | -16455, 128, 129 |
| `icm8` | 3 | -16455, 128, 129 |
| `icns` | 1 | -16455 |
| `ics#` | 28 | -16455–1400 |
| `ics4` | 3 | -16455, 128, 129 |
| `ics8` | 28 | -16455–1400 |
| `ictb` | 15 | 300–6001 |
| `mctb` | 1 | 133 |
| `plst` | 1 | 0 |
| `pltt` | 3 | 1000, 1001, 2002 |
| `vers` | 2 | 1, 2 |

Named: `Lvls` 1000 Game Progression; `PICT` 1000 Try 1; `PICT` 1001 GDC Logo; `PICT` 1003 Dragonhand-Close w words; `PICT` 11000 Last Contact BuyMe; `Slst` 1005 Net Game Option Sound IDs; `clut` 1001 Standard Palette; `clut` 1002 PowerGrid2 Palette; `clut` 1003 PowerGrid1 Palette

## Gridz ƒ/Gridz™ Data/Sound

| Type | Count | IDs |
|---|---|---|
| `Slst` | 5 | 1000, 1001, 1002, 1003, 1004 |
| `snd ` | 50 | 27001–30001 |

Named: `Slst` 1000 Main Sound IDs; `Slst` 1001 Title Screen Sound IDs; `Slst` 1003 Robot Choices Sound IDs; `Slst` 1002 Options Screen IDs; `Slst` 1004 Background Only Sound IDs

| ID | Name | Rate (Hz) | Samples |
|---|---|---|---|
| 27001 | Activate Post | 22050.00 | 12193 |
| 27002 | Enemy Activate Post | 39062.00 | 20792 |
| 27003 | Buzz Attack | 22050.00 | 14527 |
| 27004 | Boss Whip Crack | 22050.00 | 19130 |
| 27005 | Boss Successful Attack | 22050.00 | 44736 |
| 27006 | Sledge Hammer Swing | 22050.00 | 8010 |
| 27007 | Flail Attack | 22050.00 | 21632 |
| 27008 | Builder Death | 22050.00 | 21299 |
| 27010 | Hacker Death | 5563.64 | 14020 |
| 27011 | Button Click | 22254.55 | 6977 |
| 27012 | Tile Capture | 22050.00 | 6784 |
| 27013 | Bad Post | 11127.27 | 8516 |
| 27014 | Good Post | 22050.00 | 11646 |
| 27015 | Capture Token | 22050.00 | 26370 |
| 27016 | Lose Token | 22050.00 | 28397 |
| 27017 | Hacker Attack | 22050.00 | 11872 |
| 27018 | Pulse Fire | 22050.00 | 24179 |
| 27019 | Ballistic Fire | 11127.27 | 15167 |
| 27020 | Bommer Boom | 22050.00 | 50432 |
| 27021 | Enemy Hacker Attack | 22254.55 | 33920 |
| 28001 | Ping Select | 22050.00 | 18948 |
| 28002 | Spec Select | 22050.00 | 17220 |
| 28003 | Hook Select | 22050.00 | 16452 |
| 28004 | Pulse Select | 22050.00 | 25540 |
| 28006 | Buzz Select | 22050.00 | 26628 |
| 28007 | Ripper Select | 22050.00 | 26308 |
| 28009 | Boomer Select | 22050.00 | 20036 |
| 28010 | Boss Select | 22050.00 | 42180 |
| 28011 | Pounder Select | 22050.00 | 27716 |
| 28013 | Sledge Select | 22050.00 | 38148 |
| 28014 | Icky Select | 22050.00 | 23172 |
| 28022 | Spec Command | 22050.00 | 19460 |
| 28023 | Pulse Command | 22050.00 | 19140 |
| 28025 | D’ Bug Command | 22050.00 | 18948 |
| 28026 | Buzz Command | 22050.00 | 18564 |
| 28027 | Ripper Command | 22050.00 | 13380 |
| 28028 | Boomer Command | 22050.00 | 21700 |
| 28029 | Ballistic Command | 22050.00 | 27588 |
| 28030 | Boss Command | 22050.00 | 28612 |
| 28032 | Crash Command | 22050.00 | 13892 |
| 28033 | Sledge Command | 22050.00 | 39236 |
| 28034 | Icky Command | 22050.00 | 18948 |
| 29001 | Background Sound 1 | 22050.00 | 156800 |
| 29002 | Background Sound 2 | 22050.00 | 156801 |
| 29003 | Background Sound 3 | 22050.00 | 156685 |
| 29004 | Background Sound 4 | 22050.00 | 133660 |
| 29005 | Background Sound 5 | 22050.00 | 19121 |
| 29006 | Background Sound 6 | 22050.00 | 76074 |
| 30000 | Roar | 22050.00 | 95232 |
| 30001 | Title Screen Sound | 5563.64 | 13749 |

## (volume root)

| File | Resources (type and IDs) |
|---|---|
| Gridz Read Me | `styl` 128 |
| ToolBot Power Supply | `styl` 128 |

## Gridz ƒ

| File | Resources (type and IDs) |
|---|---|
| Gridz Read Me | `styl` 128 |
| Icon | `ICN#` -16455; `icl4` -16455; `icl8` -16455; `ics#` -16455; `ics4` -16455; `ics8` -16455 |

## Gridz ƒ/Gridz™ Data

| File | Resources (type and IDs) |
|---|---|
| Gridz™ Bits | `qDir` 1000 |
| Icon | `ICN#` -16455; `icl4` -16455; `icl8` -16455; `ics#` -16455; `ics4` -16455; `ics8` -16455 |

## Gridz ƒ/Gridz™ Data/Control Files

| File | Resources (type and IDs) |
|---|---|
| Base Game Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002 |
| Basics Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| BlipsCheckBox Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| BlipsCheckBox R Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| BoardSize Button Control 2 | `Alst` 1000, 1001, 1002, 1003, 1004; `Stbl` 1000–1009 |
| Commands Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Down Button Control | `Alst` 1000, 1001, 1002; `Stbl` 1000, 1001, 1002 |
| Enemy Count Control 2 | `Alst` 1000–1008; `Stbl` 1000–1017 |
| Enemy Count Control N | `Alst` 1000–1009; `Stbl` 1000–1019 |
| Energy Suck Button Control | `Alst` 1000, 1001, 1002; `Stbl` 1000, 1001 |
| Energy Vortex Control | `Alst` 1000; `Stbl` 1000 |
| Flag Control | `Alst` 1000; `Stbl` 1000 |
| Flag Game Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002 |
| Game Control 2 | `Stbl` 1000–1017 |
| Grid Bomb Button Control | `Alst` 1000, 1001, 1002; `Stbl` 1000, 1001 |
| Hacker Blip Control | `Alst` 1000; `Stbl` 1000 |
| Net Cancel Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Net OK Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Net Player Control | `Alst` 1000; `Stbl` 1000 |
| NetGridz Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Percent Game Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002 |
| Recycle Post Button Control | `Alst` 1000, 1001, 1002; `Stbl` 1000, 1001 |
| Small Cancel Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Small OK Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| SmartCheckBox Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| SmartCheckBox R Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| Timed Game Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002 |
| TimedCheckBox Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| TimedCheckBox R Control | `Alst` 1000, 1001; `Stbl` 1000, 1001, 1002, 1003 |
| Tool Tech Button Control | `Alst` 1000, 1001; `Stbl` 1000, 1001 |
| Trail Control 2 | `Alst` 1000–1011; `Stbl` 1000–1012 |
| Up Button Control | `Alst` 1000, 1001, 1002; `Stbl` 1000, 1001, 1002 |

## Gridz ƒ/Gridz™ Data/Graphics/Common

| File | Resources (type and IDs) |
|---|---|
| 14netgridz.PICR | `PICT` 1000 |
| 15joinAppleTalk.PICR | `PICT` 1000 |
| 16joinInternet.PICR | `PICT` 1000 |
| 16joinInternetGS.PICR | `PICT` 1000 |
| 17netGameOptions.PICR | `PICT` 1000 |
| 18netRobotOptions.PICR | `PICT` 1000 |
| 19netGameChanges.PICR | `PICT` 1000 |
| BaseGameType.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| Black160.PICR | `PICT` 1000 |
| Black80.PICR | `PICT` 1000 |
| BlipsCheckBox.PICR | `PICT` 1000, 1001 |
| BlipsCheckBoxR.PICR | `PICT` 1000, 1001 |
| Board.Map | `PICT` 1000–1006 |
| ColorBall.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| ComputerPlayersLabel.PICR | `PICT` 1000 |
| Console.PICR | `PICT` 1000 |
| Credits2.PICR | `PICT` 1000 |
| DownButton.PICR | `PICT` 1000, 1001, 1002 |
| EnergySuckButton.PICR | `#Img` 1000; `PICT` 1000–1007 |
| EnergySuckIcon.PICR | `PICT` 1000 |
| EnergyVortex.PICR | `#Img` 1000; `PICT` 1000; `PNT#` 1000 |
| Flag.PICR | `#Img` 1000; `PICT` 1000–1015 |
| FlagBlip.PICR | `#Img` 1000; `PICT` 1000 |
| FlagGameType.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| GameOptionsOverlay.PICR | `PICT` 1000 |
| GamePaused.PICR | `PICT` 1000 |
| GameSizeMed2.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003, 1004 |
| GameSizeSmall2.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003, 1004 |
| GameSizeTiny2.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003, 1004 |
| GridBombButton.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003 |
| GridBombIcon.PICR | `PICT` 1000 |
| HackerBlip.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003 |
| Help Background2.PICR | `PICT` 1000 |
| Line.PICR | `PICT` 1000 |
| Loading2.PICR | `PICT` 1000 |
| Net Game Options BG.PICR | `PICT` 1000 |
| Net Robot Options BG.PICR | `PICT` 1000 |
| NetCancelButton.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| NetOKButton.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| NewGameOverlay.PICR | `PICT` 1000 |
| PercentGameType.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| Presents2.PICR | `PICT` 1000 |
| RecyclePostButton.PICR | `#Img` 1000; `PICT` 1000, 1001, 1002, 1003 |
| SmallCancelButton.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| SmallOKButton.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| SmartEnemyCheckBox.PICR | `PICT` 1000, 1001 |
| SmartEnemyCheckBoxR.PICR | `PICT` 1000, 1001 |
| SubHelpButton1.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| SubHelpButton2.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| SubHelpButton3.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| SubHelpButton4.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| TimedGameType.PICR | `#Img` 1000; `PICT` 1000, 1001 |
| TimedPostCheckBox.PICR | `PICT` 1000, 1001 |
| TimedPostCheckBoxR.PICR | `PICT` 1000, 1001 |
| ToolBotsBuyMe.PICR | `PICT` 1000 |
| UpButton.PICR | `PICT` 1000, 1001, 1002 |
| cerial | `PICT` 1000 |
| circles | `PICT` 1000 |
| heavy | `PICT` 1000 |
| rain | `PICT` 1000 |
| straight | `PICT` 1000 |

## Gridz ƒ/Gridz™ Data/Movies

| File | Resources (type and IDs) |
|---|---|
| Builder 1 Movie | `PICT` 15445; `moov` 128; `pnot` 0 |
| Builder 2 Movie | `PICT` 3114; `moov` 128; `pnot` 0 |
| Builder 3 Movie | `PICT` 2558; `moov` 128; `pnot` 0 |
| Builder 4 Movie | `PICT` 3114; `moov` 128; `pnot` 0 |
| Builder 5 Movie | `PICT` 2558; `moov` 128; `pnot` 0 |
| Builder 6 Movie | `PICT` 2558; `moov` 128; `pnot` 0 |
| Hacker 1 Movie | `moov` 128 |
| Hacker 2 Movie | `moov` 128 |
| Hacker 3 Movie | `moov` 128 |
| Hacker 4 Movie | `moov` 128 |
| Hacker 5 Movie | `moov` 128 |
| Striker 1 Movie | `moov` 128 |
| Striker 2 Movie | `moov` 128 |
| Striker 3 Movie | `moov` 128 |
| Striker 4 Movie | `moov` 128 |
| Striker 5 Movie | `moov` 128 |
| Striker 6 Movie | `moov` 128 |
| Striker 7 Movie | `moov` 128 |

## Gridz™ Bits: Quilt groups

All sprites, backgrounds, buttons and bot animations live here, 3122 records in 372 groups. Types inside groups:

- `PICT`: Raw 8-bit pixels, not QuickDraw. Rows padded to a 16-byte multiple; frames stacked top to bottom per `frms`. Written as indexed `.png` (one `.fNN.png` per frame) using clut 1001, so palette indices survive exactly
- `frms`: Frame rectangles of the matching PICT record → `.json`
- `#Img`: Sprite sheet header, 9 words → `.json` (meaning not yet decoded)
- `PNT#`: One point per frame, likely the sprite hot spot → `.json`
- `ANAM`: Name of the PICR group an animation plays → `.json`
- `Alst`: Animation list → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/`
- `Stbl`: State table for a control or bot → `.json` as words; fields are left to the robot and AI decompile in `docs/decompile/`
- `TILE`: 128×128 board texture, 8-bit, row stride 144 → `.png`
- `RECT`: Tile rectangle → `.json`

| Group | Records | Frames |
|---|---|---|
| Game Control | Stbl×15 |  |
| ColorSwatches.PICR | #Img×1, frms×1, PICT×1 | 30 |
| Presents.PICR | frms×1, PICT×1 | 1 |
| Builder1.PICR | #Img×1, PNT#×1, frms×48, PICT×48 | 48 |
| Striker1.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Striker3.PICR | #Img×1, PNT#×1, frms×24, PICT×24 | 24 |
| Hacker2.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| TitleScreen.PICR | frms×1, PICT×1 | 1 |
| BlankPlayer.PICR | #Img×1, frms×1, PICT×1 | 1 |
| LetterG.PICR | #Img×1, frms×1, PICT×1 | 1 |
| LetterR.PICR | #Img×1, frms×1, PICT×1 | 1 |
| LetterI.PICR | #Img×1, frms×1, PICT×1 | 1 |
| LetterD.PICR | #Img×1, frms×1, PICT×1 | 1 |
| LetterZ.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Choices Background.PICR | frms×1, PICT×1 | 1 |
| MMOptions Button.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Options Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| MMHelp Button.PICR | #Img×1, PNT#×1, frms×15, PICT×15 | 15 |
| Help Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| New Game Button.PICR | #Img×1, frms×1, PICT×1 | 1 |
| New Game Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Saved Game Button.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Saved Game Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Custom Level Button.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Custom Level Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| MMNet Play Button.PICR | #Img×1, PNT#×1, frms×12, PICT×12 | 12 |
| NetPlay Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| MMQuit Button.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Quit Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Game Options Background.PICR | frms×1, PICT×1 | 1 |
| GameSizeTiny.PICR | #Img×1, PNT#×1, frms×5, PICT×5 | 5 |
| BoardSize Button Control | Alst×5, ANAM×5, Stbl×10 |  |
| GameSizeSmall.PICR | #Img×1, PNT#×1, frms×5, PICT×5 | 5 |
| GameSizeMed.PICR | #Img×1, PNT#×1, frms×5, PICT×5 | 5 |
| GameSizeLarge.PICR | #Img×1, PNT#×1, frms×5, PICT×5 | 5 |
| GameSizeHuge.PICR | #Img×1, PNT#×1, frms×5, PICT×5 | 5 |
| PlayerColorButton.PICR | frms×1, PICT×1 | 1 |
| Player Color Button Control | Alst×1, ANAM×1, Stbl×2 |  |
| ColorRobotButton.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Player Color Robot Control | Alst×1, ANAM×1, Stbl×2 |  |
| MoreTokens.PICR | frms×1, PICT×1 | 2 |
| More Tokens Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| LessTokens.PICR | frms×1, PICT×1 | 2 |
| Less Tokens Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Digits32.PICR | #Img×1, frms×1, PICT×1 | 10 |
| Enemy Count Control | Alst×9, ANAM×9, Stbl×18 |  |
| TextureDisplay.PICR | frms×1, PICT×1 | 1 |
| Plain Tile | frms×1, PICT×1 | 1 |
| Blank41.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Next Texture Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| OKButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| OK Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| CancelButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| Cancel Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Lightning Tile | frms×1, PICT×1 | 1 |
| Tile 3 | frms×1, PICT×1 | 1 |
| Robot Options Background.PICR | frms×1, PICT×1 | 1 |
| Blank.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Abacus Control | Alst×1, ANAM×1, Stbl×1 |  |
| RedToken.PICR | frms×1, PICT×1 | 1 |
| Red Token Control | Alst×2, ANAM×2, Stbl×2 |  |
| DimmedRedToken.PICR | frms×1, PICT×1 | 1 |
| BlueToken.PICR | frms×1, PICT×1 | 1 |
| Blue Token Control | Alst×2, ANAM×2, Stbl×2 |  |
| DimmedBlueToken.PICR | frms×1, PICT×1 | 1 |
| AbacusTop.PICR | frms×1, PICT×1 | 1 |
| BigPaletteIcons.PICR | #Img×1, frms×1, PICT×1 | 17 |
| Chosen Tool Control | Alst×16, ANAM×16, Stbl×1 |  |
| BuilderChoice1.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Builder 1 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BuilderChoice2.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Builder 2 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BuilderChoice3.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Builder 3 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BuilderChoice4.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Builder 4 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BuilderChoice5.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Builder 5 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| StrikerChoice1.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Striker 1 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| StrikerChoice2.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Striker 2 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| StrikerChoice3.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Striker 3 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| StrikerChoice4.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Striker 4 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| StrikerChoice7.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Striker 5 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HackerChoice1.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Hacker 1 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HackerChoice2.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Hacker 2 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HackerChoice3.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Hacker 3 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HackerChoice4.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Hacker 4 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HackerChoice5.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Hacker 5 Choice Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BlueRect.PICR | frms×1, PICT×1 | 1 |
| Blue Rect Control | Alst×1, ANAM×1, Stbl×1 |  |
| BigBlueRect.PICR | frms×1, PICT×1 | 1 |
| Big Blue Rect Control | Alst×1, ANAM×1, Stbl×1 |  |
| UseButton.PICR | frms×1, PICT×1 | 3 |
| Use Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| DontUseButton.PICR | frms×1, PICT×1 | 3 |
| Don't Use Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| SmallMovieBox.PICR | frms×1, PICT×1 | 1 |
| Loading.PICR | frms×1, PICT×1 | 1 |
| EyeBall.PICR | PNT#×1, frms×5, PICT×5 | 5 |
| Bullet Control | Alst×6, ANAM×6, Stbl×5 |  |
| SmallSparks.PICR | #Img×1, frms×1, PICT×1 | 6 |
| Sparks.PICR | #Img×1, PNT#×1, frms×8, PICT×8 | 8 |
| PulseRing.PICR | #Img×1, PNT#×1, frms×21, PICT×21 | 21 |
| Robot Debris 2.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Cannonball.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Pulse.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Trail Control | Alst×11, ANAM×11, Stbl×12 |  |
| Z.PICR | #Img×1, frms×1, PICT×1 | 8 |
| GearPart.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| ShockPart.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Robot Debris 1.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Robot Debris 3.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Robot Debris 4.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Board.Map | RECT×1, TILE×7 | 7 |
| BlackBackground.PICR | frms×1, PICT×1 | 1 |
| PieceSelector.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Console.PICR | frms×1, PICT×1 | 1 |
| hook, light purple.PICR | frms×1, PICT×1 | 1 |
| hook, orange.PICR | frms×1, PICT×1 | 1 |
| hook, dark blue.PICR | frms×1, PICT×1 | 1 |
| hook, hot pink.PICR | frms×1, PICT×1 | 1 |
| hook, yellow.PICR | frms×1, PICT×1 | 1 |
| hook, dark purple.PICR | frms×1, PICT×1 | 1 |
| hook, light blue.PICR | frms×1, PICT×1 | 1 |
| hook, dark green.PICR | frms×1, PICT×1 | 1 |
| hook, red.PICR | frms×1, PICT×1 | 1 |
| hook, light green.PICR | frms×1, PICT×1 | 1 |
| Arrow.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| EnergyRingBG.PICR | frms×1, PICT×1 | 1 |
| EnergyRingBase.PICR | #Img×1, frms×1, PICT×1 | 1 |
| EnergyRings.PICR | #Img×1, frms×1, PICT×1 | 10 |
| BaseVerticalBar.PICR | frms×1, PICT×1 | 1 |
| bar, light purple.PICR | frms×1, PICT×1 | 1 |
| TinyMonacoNumbers.PICR | #Img×1, frms×1, PICT×1 | 10 |
| MapLocation.PICR | frms×1, PICT×1 | 1 |
| EnemyAI.PICR | #Img×1, frms×1, PICT×1 | 1 |
| AI Player 2 Control | Alst×1, ANAM×1, Stbl×6 |  |
| bar, orange.PICR | frms×1, PICT×1 | 1 |
| bar, dark blue.PICR | frms×1, PICT×1 | 1 |
| bar, hot pink.PICR | frms×1, PICT×1 | 1 |
| bar, yellow.PICR | frms×1, PICT×1 | 1 |
| bar, dark purple.PICR | frms×1, PICT×1 | 1 |
| bar, light blue.PICR | frms×1, PICT×1 | 1 |
| bar, dark green.PICR | frms×1, PICT×1 | 1 |
| bar, red.PICR | frms×1, PICT×1 | 1 |
| bar, light green.PICR | frms×1, PICT×1 | 1 |
| Cursor Control | Alst×1, ANAM×1, Stbl×2 |  |
| RectSelection.PICR | #Img×1, frms×1, PICT×1 | 1 |
| ArrowOutline.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| Arrow Outline Display Control | Alst×1, ANAM×1, Stbl×1 |  |
| PostButton.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Tool Display Icon Control | Alst×1, ANAM×1, Stbl×1 |  |
| BaseGaugeSize.PICR | frms×1, PICT×1 | 1 |
| Gauge Control | Alst×1, ANAM×1, Stbl×2 |  |
| BaseGuage.PICR | frms×1, PICT×1 | 5 |
| Guage.PICR | frms×1, PICT×1 | 7 |
| RedBallBase.PICR | frms×1, PICT×1 | 1 |
| Red Ball Control | Alst×1, ANAM×1, Stbl×2 |  |
| RedBallBase1.PICR | frms×1, PICT×1 | 1 |
| RedBall.PICR | #Img×1, frms×1, PICT×1 | 7 |
| Builder 1 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Builder1Bored.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| Builder2.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Builder 2 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Builder3.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Builder 3 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Builder3Bored.PICR | #Img×1, PNT#×1, frms×8, PICT×8 | 8 |
| Builder4.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Builder 4 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Builder4Bored.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| Builder5.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Builder 5 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Builder5Bored.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Striker 1 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Striker1Bored.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| Striker2.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Striker 2 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Striker 3 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Striker3Bored.PICR | #Img×1, PNT#×1, frms×8, PICT×8 | 8 |
| Striker4.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Striker 4 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Striker4Bored.PICR | #Img×1, PNT#×1, frms×6, PICT×6 | 6 |
| Striker7.PICR | #Img×1, PNT#×1, frms×24, PICT×24 | 24 |
| Striker 7 Control | Alst×3, ANAM×3, Stbl×8 |  |
| Hacker1.PICR | #Img×1, PNT#×1, frms×39, PICT×39 | 39 |
| Hacker 1 Control | Alst×4, ANAM×4, Stbl×9 |  |
| Hacker 2 Control | Alst×4, ANAM×4, Stbl×9 |  |
| Hacker3.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Hacker 3 Control | Alst×4, ANAM×4, Stbl×9 |  |
| Hacker4.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Hacker 4 Control | Alst×4, ANAM×4, Stbl×9 |  |
| Hacker5.PICR | #Img×1, PNT#×1, frms×13, PICT×13 | 13 |
| Hacker 5 Control | Alst×3, ANAM×3, Stbl×8 |  |
| SecurityTowerBase.PICR | #Img×1, PNT#×1, frms×7, PICT×7 | 7 |
| Security Base Control | Alst×1, ANAM×1, Stbl×1 |  |
| SecurityTowerEyes.PICR | #Img×1, PNT#×1, frms×26, PICT×26 | 26 |
| Security Eyes Control | Alst×2, ANAM×2, Stbl×1 |  |
| ShadowSolid.PICR | frms×1, PICT×1 | 1 |
| Shadow Control | Alst×2, ANAM×2, Stbl×2 |  |
| ShadowDither.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Striker1Missile.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Striker 1 Missile Control | Alst×1, ANAM×1, Stbl×1 |  |
| Enslaver Arm Control | Alst×1, ANAM×1, Stbl×1 |  |
| HeloBlades.PICR | #Img×1, PNT#×1, frms×4, PICT×4 | 4 |
| Hacker5Chain.PICR | #Img×1, PNT#×1, frms×24, PICT×24 | 24 |
| ConsoleStrip.PICR | frms×1, PICT×1 | 1 |
| SelectionButton.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Select Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| ButtonDoor.PICR | #Img×1, frms×1, PICT×1 | 9 |
| Button Door Control | Alst×4, ANAM×4, Stbl×4 |  |
| Post Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Builder1Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Builder 1 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Striker1Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Striker 1 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Hacker1Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Hacker 1 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Builder2Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Builder 2 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Striker2Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Striker 2 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Hacker2Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Hacker 2 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Empty Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| GreenDots.PICR | #Img×1, frms×1, PICT×1 | 2 |
| Green Dots Control | Alst×1, ANAM×1, Stbl×1 |  |
| RobotNames.PICR | #Img×1, frms×1, PICT×1 | 1 |
| YellowRingBottom.PICR | frms×1, PICT×1 | 1 |
| YellowRingTop.PICR | frms×1, PICT×1 | 1 |
| YellowRingRight.PICR | frms×1, PICT×1 | 1 |
| Spring.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Spring Controller | Alst×1, ANAM×1, Stbl×1 |  |
| SpringBall.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Spring Ball Controller | Alst×1, ANAM×1, Stbl×1 |  |
| YellowRingBottomRight.PICR | frms×1, PICT×1 | 1 |
| Power Pole 4.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 4 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Damaged Posts.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 3.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 3 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 4 | frms×1, PICT×1 | 1 |
| Power Pole 10.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 10 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 5 | frms×1, PICT×1 | 1 |
| Power Pole 7.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 7 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 6 | frms×1, PICT×1 | 1 |
| Power Pole 1.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 1 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 7 | frms×1, PICT×1 | 1 |
| Power Pole 8.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 8 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 8 | frms×1, PICT×1 | 1 |
| Power Pole 6.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 6 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Tile 9 | frms×1, PICT×1 | 1 |
| Power Pole 9.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 9 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Power Pole 2.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 2 Control | Alst×3, ANAM×3, Stbl×3 |  |
| Power Pole 5.PICR | #Img×1, PNT#×1, frms×10, PICT×10 | 10 |
| Power Pole 5 Control | Alst×3, ANAM×3, Stbl×3 |  |
| EndGameButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| End Game Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| TryAgainButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| Try Again Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Striker3Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Striker 3 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Builder3Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Builder 3 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Hacker3Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Hacker 3 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Builder4Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Builder 4 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Striker4Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Striker 4 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Hacker4Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Hacker 4 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| NextLevelButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| Next Level Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Builder5Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Builder 5 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Striker7Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Striker 7 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| Hacker5Button.PICR | #Img×1, frms×1, PICT×1 | 4 |
| Hacker 5 Button Control | Alst×3, ANAM×3, Stbl×2 |  |
| New Game Options.PICR | frms×1, PICT×1 | 1 |
| Player Name Button.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Player Name Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Token.PICR | #Img×1, frms×1, PICT×1 | 1 |
| Token Control | Alst×2, ANAM×2, Stbl×2 |  |
| ActiveToken.PICR | #Img×1, PNT#×1, frms×7, PICT×7 | 7 |
| Load Game BG.PICR | frms×1, PICT×1 | 1 |
| Saved Game List Control | Alst×2, ANAM×2, Stbl×2 |  |
| LittleBoomer.PICR | frms×1, PICT×1 | 1 |
| ScrollUpButton.PICR | frms×1, PICT×1 | 3 |
| Scroll Up Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| ScrollDownButton.PICR | frms×1, PICT×1 | 3 |
| Scroll Down Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| ListIndicator.PICR | frms×1, PICT×1 | 1 |
| OptionsBackground.PICR | frms×1, PICT×1 | 1 |
| ScreenHuge.PICR | #Img×1, frms×1, PICT×1 | 7 |
| ScreenSize Button Control | Alst×5, ANAM×5, Stbl×11 |  |
| ScreenLarge.PICR | #Img×1, frms×1, PICT×1 | 7 |
| ScreenMed.PICR | #Img×1, frms×1, PICT×1 | 7 |
| ScreenSmall.PICR | #Img×1, frms×1, PICT×1 | 7 |
| ScreenTiny.PICR | #Img×1, frms×1, PICT×1 | 7 |
| Speaker.PICR | #Img×1, frms×1, PICT×1 | 3 |
| Sound Button Control | Alst×1, ANAM×1, Stbl×2 |  |
| Sound Rings.PICR | #Img×1, frms×1, PICT×1 | 9 |
| Sound Rings Control | Alst×9, ANAM×9, Stbl×9 |  |
| DoneButton.PICR | #Img×1, frms×1, PICT×1 | 2 |
| Done Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Help Background.PICR | frms×1, PICT×1 | 1 |
| WhatDoIDoFirst.PICR | frms×1, PICT×1 | 2 |
| WhatFirst Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| WhatDoThePacketsDo.PICR | frms×1, PICT×1 | 2 |
| WhatPackets Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| WhoseIdeaWasThis.PICR | frms×1, PICT×1 | 2 |
| WhoseIdea Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| Credits.PICR | frms×1, PICT×1 | 1 |
| 1terminologyback | frms×1, PICT×1 | 1 |
| CompassBase.PICR | frms×1, PICT×1 | 1 |
| HelpDoneButton.PICR | frms×1, PICT×1 | 3 |
| Help Done Button Control | Alst×2, ANAM×2, Stbl×2 |  |
| HelpNextArrow.PICR | frms×1, PICT×1 | 3 |
| Help Next Arrow Control | Alst×3, ANAM×3, Stbl×3 |  |
| HelpPrevArrow.PICR | frms×1, PICT×1 | 3 |
| Help Prev Arrow Control | Alst×3, ANAM×3, Stbl×3 |  |
| 2startinggameback | frms×1, PICT×1 | 1 |
| 3goalback | frms×1, PICT×1 | 1 |
| 4 howtoplayback | frms×1, PICT×1 | 1 |
| 5thetoolbarback | frms×1, PICT×1 | 1 |
| 6capturingback | frms×1, PICT×1 | 1 |
| 7controllingback | frms×1, PICT×1 | 1 |
| 8toolbotcreationback | frms×1, PICT×1 | 1 |
| 9buildercomback | frms×1, PICT×1 | 1 |
| 10strikercomback | frms×1, PICT×1 | 1 |
| 11hackercomback | frms×1, PICT×1 | 1 |
| 12choosingback | frms×1, PICT×1 | 1 |
| 13choosingback | frms×1, PICT×1 | 1 |
| ToolBot Help BG.PICR | frms×1, PICT×1 | 1 |
| HelpNextButton.PICR | frms×1, PICT×1 | 3 |
| Help Next Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| HelpPrevButton.PICR | frms×1, PICT×1 | 3 |
| Help Prev Button Control | Alst×3, ANAM×3, Stbl×3 |  |
| BigMovieBox.PICR | frms×1, PICT×1 | 1 |
| Builder 1 Portrait.PICR | frms×1, PICT×1 | 1 |
| Builder 2 Portrait.PICR | frms×1, PICT×1 | 1 |
| Builder 3 Portrait.PICR | frms×1, PICT×1 | 1 |
| Builder 4 Portrait.PICR | frms×1, PICT×1 | 1 |
| Builder 5 Portrait.PICR | frms×1, PICT×1 | 1 |
| Striker 1 Portrait.PICR | frms×1, PICT×1 | 1 |
| Striker 2 Portrait.PICR | frms×1, PICT×1 | 1 |
| Striker 3 Portrait.PICR | frms×1, PICT×1 | 1 |
| Striker 4 Portrait.PICR | frms×1, PICT×1 | 1 |
| Striker 7 Portrait.PICR | frms×1, PICT×1 | 1 |
| Hacker 1 Portrait.PICR | frms×1, PICT×1 | 1 |
| Hacker 2 Portrait.PICR | frms×1, PICT×1 | 1 |
| Hacker 3 Portrait.PICR | frms×1, PICT×1 | 1 |
| Hacker 4 Portrait.PICR | frms×1, PICT×1 | 1 |
| Hacker 5 Portrait.PICR | frms×1, PICT×1 | 1 |
