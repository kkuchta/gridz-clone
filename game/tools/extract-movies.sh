#!/bin/sh
# Turns the robot movies (STR# 1015 Robot Movie Names, QuickTime "Graphics" 320 x 240 at 12 fps,
# which browsers cannot decode) into game/assets/movies/N.png for N = 1..15: each frame halved to
# the robot options screen's 160 x 120 movie box, stacked top to bottom, in one 256-colour palette.
# QuickTime halves it by keeping the even rows and columns (field=top on the rows, then on the
# columns between two transposes); robot-options-1 17800 shows Builder 1's frame 18 that way to
# the pixel.
# Usage, from the repository root: sh game/tools/extract-movies.sh
set -eu
src="original/resources/Gridz f/GridzTM Data/Movies"
out=game/assets/movies
mkdir -p "$out"
n=0
for name in "Builder 1" "Builder 2" "Builder 3" "Builder 4" "Builder 5" "Striker 1" "Striker 2" "Striker 3" \
  "Striker 4" "Striker 7" "Hacker 1" "Hacker 2" "Hacker 3" "Hacker 4" "Hacker 5"; do
  n=$((n + 1))
  mov="$src/$name Movie/movie.mov"
  frames=$(ffprobe -v error -count_frames -select_streams v:0 -show_entries stream=nb_read_frames -of csv=p=0 "$mov")
  ffmpeg -v error -y -i "$mov" -vf "format=rgb24,field=top,transpose=1,field=top,transpose=2,tile=1x$frames,split[a][b];[a]palettegen=max_colors=256:stats_mode=full[p];[b][p]paletteuse=dither=none" \
    -frames:v 1 "$out/$n.png"
  echo "$n $name: $frames frames"
done
