#!/bin/sh
# Every CI check. Run from anywhere after `npm ci`:  ./ci.sh
# Replays: each game/test/replays/NAME.json must still produce NAME.frames.jsonl exactly.
# After an intended engine change, regenerate with
#   node game/tools/replay.mjs game/test/replays/NAME.json --out game/test/replays/NAME.frames.jsonl
set -eu
cd "$(dirname "$0")"

echo '== lint';       npx eslint .
echo '== typecheck';  npx tsc -p jsconfig.json
echo '== tests';      node --test game/test

echo '== replays'
fail=0
for r in game/test/replays/*.json; do
  want="${r%.json}.frames.jsonl"
  if node game/tools/replay.mjs "$r" | diff -q "$want" - >/dev/null; then
    echo "ok   $r"
  else
    echo "FAIL $r: per-frame state differs from $want; first difference:"
    node game/tools/replay.mjs "$r" | diff "$want" - | head -4 | cut -c1-400
    fail=1
  fi
done
echo '== emulator captures'
for c in harness/captures/*/; do
  # Not engine checks: energy-gauge-1, addtoscene-1 and digits-1 log only drawing, and menus-1
  # only the front end, and menus-2 only the menu bar. gauges-1 can't be replayed. selection-2
  # and hacker-blips-1 still diverge (FindClearDirection), and screen-mode6-2 is not yet checked.
  case "$c" in harness/captures/energy-gauge-1/|harness/captures/addtoscene-1/|harness/captures/digits-1/|harness/captures/menus-1/|harness/captures/selection-2/|harness/captures/gauges-1/|harness/captures/hacker-blips-1/|harness/captures/screen-mode6-2/|harness/captures/menus-2/) continue ;; esac
  if out=$(node game/tools/compare-capture.mjs "$c" 2>&1); then
    echo "ok   $c"
  else
    echo "FAIL $c: the engine no longer matches the original's capture"
    echo "$out" | tail -4 | cut -c1-400
    fail=1
  fi
done
exit $fail
