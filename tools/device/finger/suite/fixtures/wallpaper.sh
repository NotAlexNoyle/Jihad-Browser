#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# wallpaper.sh up|down SHELL (host side): a script that sets the system's wallpaper leaves it as it found it
# (cavekit-image-menu.md R7: "the round leaves the device's wallpaper and its Photos as it found them").
#   up:   the wallpaper preference kept on the device (/media/internal/.jihad-fl-wallpaper.json), unless a kept one is
#         there already: a run stopped before its down left the true one there, and a second up must not take the test's
#   down: that preference set again, the kept file removed, and the pictures a script's import left in the wallpaper
#         folder under the test's own names (jihad-*) removed, with the saved copy the import was made from.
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
rm -f /media/internal/.wallpapers/jihad-* /media/internal/.wallpapers/thumbs/jihad-* /media/internal/jihad-wallpaper-earth*
EOF
fi
bash "$ROOT/build/webos-oe/dev-sh.sh" -t 40 "$T" 2>&1 | tail -1
