# Gridz reverse engineering

The findings are in [docs/decompile/gridz-reference.md](../docs/decompile/gridz-reference.md). This folder holds the material behind them.

- `bin/` has the PowerPC PEF (`Gridz.pef`, the data fork of `Gridz™` 1.5.1) and its resource fork (`Gridz.rsrc`).
- `ghidra/` is the Ghidra 12.2 project. Open `ghidra/Gridz.gpr`. Functions carry their original CodeWarrior names, and every virtual call site has a `VCALL slot` comment.
- `decomp/raw/all.c` is every function's decompiled C. `functions.tsv` lists address, name, and size, and `symbols.tsv` lists named symbols.
- `decomp/by_class/` splits the same output into one file per C++ class.
- `decomp/vtables.tsv` maps each class's vtable slots to methods.
- `reference/gridz.mjs` has JS transcriptions of the random number generator, movement integration, and energy income.
- `scripts/` holds the Ghidra scripts. `rebuild.sh` regenerates `ghidra/` and `decomp/` from `bin/Gridz.pef`:

```sh
GHIDRA=/path/to/ghidra_12.2_PUBLIC JAVA_HOME=/path/to/jdk-25 re/scripts/rebuild.sh
```

`scripts/dis.py` disassembles a range of the PEF without Ghidra: `python3 re/scripts/dis.py re/bin/Gridz.pef 10067540 10067730` (needs `pip install capstone`). Words capstone can't decode, such as `fcmpo`, print as `.word` and the listing continues. Ghidra's decompiler sometimes drops arguments and float ops, so check a finding against this listing.

Analysis helpers in `scripts/` (run from the repo root; usage is in each file's first lines and in [docs/handoff/decompile.md](../docs/handoff/decompile.md)):

- Code scans over the PEF: `blscan.py` (callers of a function), `stwscan.py`, `stbscan.py`, `stfsscan.py`, `liscan.py`, `slotscan.py` (vtable slot calls), `vecscan.py`, `strref.py`, `cg.py` (call graph), `pefsec.py` (section table).
- Data section: `pefdata.py` and `pefdata_lib.py` unpack the pattern-initialised data; `pstr.py` prints a float or C string at an address. `rsrc.py` parses a resource fork.
- Harness object-id logs: `id-landmarks2.mjs`, `frontend-steps2.mjs`, `play-clusters.mjs`, `ctor-range.mjs`, `button-art.mjs`, `id-classes.mjs`, `id-runs.py`.
- `domethod-dispatch.py` follows each `DoMethod`'s compare tree in the machine code and lists what every control-script method id runs.
- `lr-vs-label.mjs` aligns the clone's labelled `Random` calls with a capture's call sites.
