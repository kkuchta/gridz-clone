#!/bin/sh
# Builds the public site (GitHub Pages) into _site/, or the directory given:
#   sh game/tools/build-site.sh [out]    then serve out/ and open /game/
# The page reads its art, sounds and levels from ../original/ and its maths from ../re/ by
# relative paths, so the site keeps the repository's layout and works under any subpath. It holds
# only tracked files the page loads: game/{index.html,src,assets}, re/reference/gridz.mjs, and
# original/resources/Gridz f/ without the raw resource dumps (*.bin, except the level table),
# the QuickTime movies (assets/movies has their strips) or the PowerPC code.
set -eu
cd "$(dirname "$0")/../.."
out=${1:-_site}
rm -rf "$out"
mkdir -p "$out"
git ls-files -z -- game/index.html game/src game/assets re/reference/gridz.mjs 'original/resources/Gridz f' |
  grep -zv -e '\.bin$' -e '\.mov$' -e '\.pef$' |
  xargs -0 cp --parents -t "$out"
cp --parents -t "$out" 'original/resources/Gridz f/GridzTM/Lvls/1000 Game Progression.bin'
# The site root forwards to the game, keeping ?level=N and the like.
cat > "$out/index.html" <<'EOF'
<!doctype html>
<meta charset="utf-8">
<title>Gridz</title>
<script>location.replace('game/' + location.search + location.hash)</script>
<a href="game/">Play Gridz</a>
EOF
echo "$out: $(find "$out" -type f | wc -l) files, $(du -sh "$out" | cut -f1)"
