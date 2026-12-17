#!/usr/bin/env bash
# Downloads the Mac OS 9.2.2 Universal install CD image (April 2002 edition) and checks it.
# Apple never licensed redistributing this image; the project owner approved using it.
# Macintosh Repository serves files over 100 MB only to signed-in members, so this
# fetches the identical zip from a Macintosh Garden mirror. Its SHA-1 matches the
# one Macintosh Repository publishes for macos-922-uni.zip.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
dir="$here/work/os9"; mkdir -p "$dir"
zip="$dir/macos-922-uni.zip"
sha1=4d5cedf3c6d16fa5dbcec450f96a6a18597bcee7
if [ ! -f "$zip" ] || [ "$(sha1sum "$zip" | cut -d' ' -f1)" != "$sha1" ]; then
  curl -sSL -A 'Mozilla/5.0' -o "$zip" https://gardenmirror.oldapplestuff.com/apps/macos-922-uni.zip
fi
echo "$sha1  $zip" | sha1sum -c -
(cd "$dir" && unzip -o -q -j macos-922-uni.zip macos-922-uni/macos-922-uni.iso)
echo "2cfb856b1678336493301bec0a0ecdfa  $dir/macos-922-uni.iso" | md5sum -c -
echo "Mac OS 9.2.2 install CD: $dir/macos-922-uni.iso"
