#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# wallpaper.sh up|down SHELL (host side): a script that sets the system's wallpaper leaves it as it found it
# (cavekit-image-menu.md R7: "the round leaves the device's wallpaper and its Photos as it found them").
#   up:   the wallpaper preference kept on the device (/media/internal/.jihad-fl-wallpaper.json), unless a kept one is
#         there already: a run stopped before its down left the true one there, and a second up must not take the test's
#   down: that preference set again, the kept file removed, and the pictures a script's import left in the wallpaper
#         folder removed BY THEIR OWN NAMES (jihad-*, anim-<hex>.png), with the daemon's scratch folder if a run left
#         one. Nothing else in the system's wallpaper folder is ever touched.
# On 2026-11-28 a probe's tap meant to close Mojo's image menu landed on Set Wallpaper and the owner's wallpaper became a
# 73-byte test picture (grey). finger-run.py also compares the wallpaper at a run's start and end and puts it back.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
. "$ROOT/build/webos-oe/host-path.sh" 2>/dev/null
T=$(mktemp); trap 'rm -f "$T"' EXIT
K=/media/internal/.jihad-fl-wallpaper.json
if [ "$1" = up ]; then
  cat > "$T" <<EOF
[ -s $K ] || luna-send -n 1 palm://com.palm.systemservice/getPreferences '{"keys":["wallpaper"]}' 2>/dev/null | sed -n 's/^{ *"wallpaper": *\({[^}]*}\).*/\1/p' > $K
[ -s $K ] && echo "wallpaper kept: \$(cut -c1-120 $K)" || echo "wallpaper: none read"
EOF
else
  cat > "$T" <<EOF
if [ -s $K ]; then
  luna-send -n 1 palm://com.palm.systemservice/setPreferences "{\"wallpaper\":\$(cat $K)}" > /dev/null 2>&1 && echo "wallpaper put back: \$(cut -c1-120 $K)" && rm -f $K
fi
# ONLY the names the scripts' own imports make (jihad-*, and anim-<six hex digits>.png of image-menu-wallpaper-gif), by
# name. NEVER "whatever a kept list does not name": on 2026-11-30 that test was written with grep -x, which this
# device's BusyBox grep does not have; it failed for every file and the loop removed every wallpaper the owner had
# imported (01, 02, 19, 22 and the default), and photos.sh the same way two pictures at the top of the media storage.
rm -f /media/internal/.wallpapers/jihad-* /media/internal/.wallpapers/thumbs/jihad-* /media/internal/jihad-wallpaper-earth*
rm -f /media/internal/.wallpapers/anim-[0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f].png /media/internal/.wallpapers/thumbs/anim-[0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f].png
rm -f /media/internal/.jihad-scratch/jihad-* /media/internal/.jihad-scratch/anim-* 2>/dev/null; rmdir /media/internal/.jihad-scratch 2>/dev/null
EOF
fi
bash "$ROOT/build/webos-oe/dev-sh.sh" -t 40 "$T" 2>&1 | tail -1
