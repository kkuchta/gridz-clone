#!/usr/bin/env bash
# Downloads the Gridz 1.5 CD image from Macintosh Repository, checks its SHA-1, and unzips it to harness/work/.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
work="$here/work"; mkdir -p "$work"
id=47857
zip="$work/gridz15.img_.zip"
sha1=ae66d8fe3f0fa91b68693632cd18683525b60fce
if [ ! -f "$zip" ] || [ "$(sha1sum "$zip" | cut -d' ' -f1)" != "$sha1" ]; then
  page="$(mktemp)"; jar="$(mktemp)"
  # The site serves an interstitial page whose form carries a one-time token "d".
  curl -sSL -A 'Mozilla/5.0' -c "$jar" -b "$jar" -o "$page" "https://www.macintoshrepository.org/download.php?id=$id"
  d="$(grep -o 'name="d" value="[^"]*"' "$page" | sed 's/.*value="//;s/"$//' || true)"
  if [ -z "$d" ]; then
    echo "Macintosh Repository refused the download (guests may download once every 10 minutes)." >&2
    echo "Retry later, or download gridz15.img_.zip from https://www.macintoshrepository.org/4710-gridz into $work/." >&2
    exit 1
  fi
  curl -sSL -A 'Mozilla/5.0' -c "$jar" -b "$jar" -e "https://www.macintoshrepository.org/download.php?id=$id" \
    --data-urlencode "d=$d" -d via_http=1 -o "$zip" "https://www.macintoshrepository.org/download.php?u=0&id=$id&go=1"
  rm -f "$page" "$jar"
fi
echo "$sha1  $zip" | sha1sum -c -
(cd "$work" && unzip -o -q gridz15.img_.zip gridz15.img)
echo "Gridz CD image: $work/gridz15.img"
