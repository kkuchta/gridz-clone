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
  # The level and poked captures wait on the pokes (hacker-1 also on hackers).
  case "$c" in harness/captures/level18-1/|harness/captures/enslaver-1/|harness/captures/hacker-1/|harness/captures/level21-1/|harness/captures/enslaver-2/|harness/captures/scanner-1/|harness/captures/energy-gauge-1/|harness/captures/eye-spin-1/|harness/captures/addtoscene-1/|harness/captures/digits-1/|harness/captures/bullet-seeds-1/) continue ;; esac
  if out=$(node game/tools/compare-capture.mjs "$c" 2>&1); then
    echo "ok   $c"
  else
    echo "FAIL $c: the engine no longer matches the original's capture"
    echo "$out" | tail -4 | cut -c1-400
    fail=1
  fi
done
exit $fail
