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
