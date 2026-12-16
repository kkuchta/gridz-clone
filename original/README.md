# Gridz 1.5.1 original files

This folder holds Gridz 1.5.1 (PowerPC, © 1997–2002 Green Dragon Creations) exactly as shipped, with both forks of every file, plus a decoded dump of every resource. [INDEX.md](INDEX.md) says what each resource type and ID holds.

## Source

The files come from the `Gridz™ 1.5` CD image on [Macintosh Repository](https://www.macintoshrepository.org/4710-gridz). The SHA-1s below match the ones the site lists.

| Download | SHA-1 | Used for |
|---|---|---|
| `gridz15.img_.zip` (id 47857) | `ae66d8fe3f0fa91b68693632cd18683525b60fce` | Everything here. Holds `gridz15.img`, an HFS volume named `Gridz™ 1.5` |
| `Gridz1.5Updater.hqx` (id 14476) | `f9eb05012917330a9d9f1f9f7d0ab60eda649827` | Not used; the CD already has 1.5.1 |
| `Gridz1.5Demo.hqx` (id 66298) | `b6955541bc3fc944699193de775e057345df1d4d` | Not used |

The image was mounted read-only on macOS, and each file was encoded with Apple's `macbinary encode`. The application's `vers` 1 resource reads `1.5.1 © 1997 - 2002 Green Dragon Creations, Inc.`. Its `SIZE` asks for 25,600,000 bytes. The volume also carries the bonus game *Last Contact*, which is not included here.

## Layout

- `macbinary/` has one MacBinary II file per original file, with data fork, resource fork, type/creator, and Finder flags intact. This is the canonical copy. `macbinary/Gridz f/GridzTM.bin` is the application (`APPL`/`GrdZ`).
- `resources/<file>/` holds the dump. Each resource is at `<TYPE>/<id>[ name].bin` (exact bytes), with `.png`, `.wav`, or `.json` conversions beside it. `file.json` records the file's type, creator, and fork sizes. Non-ASCII characters in names are replaced: `™`→`TM`, `ƒ`→`f`, and `#` or space in type codes → `_`.
- `resources/Gridz f/GridzTM/data_fork.pef` is the application's PowerPC code (a PEF container, `Joy!peff`). There are no `CODE` resources; `cfrg` 0 points at this fork.
- `resources/index.json` lists every resource: file, type, ID, name, size, attributes, and output paths.
- `tools/` has the Python scripts that produced `resources/` and `INDEX.md`.

## How the game stores its art

Most of the art does not use Mac resources. `Gridz™ Data/Gridz™ Bits` is a "Quilt Patchwork" file. Its only resource, `qDir` 1000, is a table of 60-byte entries giving type, ID, size, data-fork offset, and a group name such as `Builder1.PICR` or `Builder 1 Control`. The 3,122 records it points to are unpacked under `resources/Gridz f/GridzTM Data/GridzTM Bits/quilt/<group>/`.

The Quilt `PICT` records are not QuickDraw pictures. They are raw 8-bit indexed pixels with rows padded to a 16-byte multiple, and a `frms` record with the same ID gives the frame rectangles, stacked top to bottom. They are written as **indexed (palette) PNGs**, so each pixel keeps its exact palette index, coloured with the application's `clut` 1001 "Standard Palette". Index 0 is white and fills sprite backgrounds; the game very likely draws it as transparent, but the PNGs leave it opaque. Board textures (`Board.Map` `TILE`) are 128×128 with a 144-byte row stride. `clut` 1002 and 1003 (PowerGrid palettes) may apply to some screens; that has not been checked.

`Gridz™ Data/Graphics/Common/*.PICR` and the application hold real QuickDraw PICTs, rendered by `tools/pict.py`. Areas the picture never draws are transparent.

## Gaps and caveats

- `Lvls`, `Alst`, `Stbl`, and `#Img` are dumped here as 16-bit word arrays in `.json`. The field-by-field layout of `Lvls` 1000 "Game Progression" (31 campaign levels × 11 shorts) is in the [game logic reference](../docs/decompile/gridz-reference.md#levels). Decoding the `Stbl` and `Alst` tables belongs to the robot and AI work in `docs/decompile/`, since that code reads them.
- The 6 movie poster `PICT`s use QuickTime `rpza` compression and render only partially (their `.json` notes it). The same frames are in the movies.
- Each of the 18 movies (`Movies/*`) is also written as `movie.mov`, a playable flattened QuickTime file: Apple Graphics (`smc`) video at 320×240, 12 fps (two at 15 and one at 30). None has an audio track.
- Every `snd ` is uncompressed 8-bit mono. WAV headers need an integer rate, so rates like 22254.545 Hz are rounded; the exact Fixed rate and loop points are in each `.json`.
- `styl`, `BNDL`, colour tables for dialogs (`dctb`, `actb`, `ictb`, `mctb`), and `DLGX`/`dlgx` are kept raw only.
- The Read Me text is also in `text.txt`, converted from Mac Roman.

## Regenerating

Unpack the MacBinary files somewhere outside the repository, then run:

```sh
python3 -I original/tools/extract.py <dir with the macbinary tree> original
python3 -I original/tools/make_index.py original
```

The scripts need Python 3 with Pillow and NumPy, plus `ffprobe` for the movies.
