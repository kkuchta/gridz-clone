#!/bin/bash
# Rebuilds the Ghidra project and every generated file under re/decomp from re/bin/Gridz.pef.
# Needs Ghidra 12.2 and JDK 25: GHIDRA=/path/to/ghidra_12.2_PUBLIC JAVA_HOME=/path/to/jdk25
set -euo pipefail
cd "$(dirname "$0")/../.."
: "${GHIDRA:?set GHIDRA to the Ghidra install dir}"
export PATH="$JAVA_HOME/bin:$PATH"
H="$GHIDRA/support/analyzeHeadless"
run() { "$H" re/ghidra Gridz -process Gridz.pef -noanalysis -scriptPath re/scripts "$@" >/tmp/gridz-ghidra.log 2>&1 || { tail -30 /tmp/gridz-ghidra.log; exit 1; }; }

rm -rf re/ghidra/Gridz.gpr re/ghidra/Gridz.rep
mkdir -p re/ghidra
"$H" re/ghidra Gridz -import re/bin/Gridz.pef >/tmp/gridz-ghidra.log 2>&1
# Second analysis pass picks up the functions only reachable through vtables.
run -postScript RecoverTVectFunctions.java
"$H" re/ghidra Gridz -process Gridz.pef >/tmp/gridz-ghidra.log 2>&1
run -postScript RecoverTVectFunctions.java
run -readOnly -postScript DumpVtables.java "$PWD/re/decomp/vtables.tsv"
run -postScript AnnotateVirtualCalls.java "$PWD/re/decomp/vtables.tsv"
run -readOnly -postScript DumpVtables.java "$PWD/re/decomp/vtables.tsv"
rm -rf re/decomp/raw re/decomp/by_class
run -readOnly -postScript ExportDecomp.java "$PWD/re/decomp/raw"
python3 -I re/scripts/split_decomp.py re/decomp/raw/all.c re/decomp/by_class
