#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# icon-personas.sh up|down SHELL (host side): the five test Personas of cavekit-mojo-toolbar-icons.md (White, Black, Red,
# Blue-icons, Ink; render/goanna/test/personas/make-icon-personas.py) for mojo-toolbar-icons.test (T-724).
#   up    the five packages made (a host cache) and put in /media/internal/downloads for about:personas' Install from
#         file; the device's own framework pictures (palm-menu-button.png, menu-icon-{back,forward,new}.png) copied to
#         the host cache tools/host/mojo-icons/bar-read.py and check.py read (read there to measure only: never shipped)
#   down  the five packages taken out of the downloads folder, and the picture the browser copied of each into the
#         shell's profile (jihad-themes/<the picture's sha256, 24 hex>-header.png): by name, names the test made, and
#         nothing else (the allow-list rule). The Personas themselves leave with the profile's prefs, which daemon-stop.sh
#         has put back as it found them (the Persona the device wore before the round worn again, or none). Their card
#         pictures' marks (<a hash of the header's path, time and size>-thumb.png.small, jihadPersonas.js) carry names the
#         test cannot know, so the browser removes them itself: about:personas, opened once in the shell's card now that
#         the prefs are back, prunes every card picture no installed Persona names (pruneThumbs), and the card is closed.
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"; . "$ROOT/build/webos-oe/host-path.sh"
CACHE="${XDG_CACHE_HOME:-$HOME/.cache}/jihad-mojo-icons"; PK="$CACHE/personas"; FW="$CACHE/framework"
case "${2:-mojo}" in
  enyo) ID=net.riverstonerelay.jihad-browser;; mochi) ID=net.riverstonerelay.jihad-browser-mochi;; *) ID=net.riverstonerelay.jihad-browser-mojo;;
esac
THEMES=/media/cryptofs/apps/usr/palm/applications/$ID/profile/jihad-themes
mkdir -p "$PK" "$FW"
LIST=$(python3 -I -B "$ROOT/render/goanna/test/personas/make-icon-personas.py" "$PK") || { echo "icon personas: not made"; exit 1; }
if [ "$1" = up ]; then
  novacom run file://bin/mkdir -- -p /media/internal/downloads </dev/null >/dev/null 2>&1
  n=0; while read -r f h; do novacom put "file:///media/internal/downloads/$f" < "$PK/$f" && n=$((n + 1)); done <<< "$LIST"
  # the framework's pictures wherever this device's Mojo keeps them (the novacom reply needs stdin held open)
  d=$(sleep 4 | novacom run file://bin/busybox -- find /usr/palm/frameworks/mojo -name palm-menu-button.png 2>/dev/null | head -1 | tr -d '\r')
  got=0
  if [ -n "$d" ]; then
    d=${d%/*}
    for p in palm-menu-button.png menu-icon-back.png menu-icon-forward.png menu-icon-new.png; do
      novacom get "file://$d/$p" > "$FW/$p.part" 2>/dev/null && [ -s "$FW/$p.part" ] && mv "$FW/$p.part" "$FW/$p" && got=$((got + 1))
    done
  fi
  echo "icon personas: $n of 5 put; the framework's pictures from ${d:-(none found)}: $got of 4"
else
  files=""; for f in $(echo "$LIST" | cut -d' ' -f1); do files="$files /media/internal/downloads/$f"; done
  for h in $(echo "$LIST" | cut -d' ' -f2); do files="$files $THEMES/$h-header.png"; done
  T=$(mktemp); trap 'rm -f "$T"' EXIT
  cat > "$T" <<EOS
# the names only (BusyBox rm -f is quiet about the ones never made)
rm -f $files
# about:personas once, the prefs back: the browser prunes the card pictures no installed Persona names; the card closed
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"$ID","params":{"target":"about:personas"}}' >/dev/null 2>&1
sleep 15
n=0
for pid in \$(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"$ID"' | grep processid | sed 's/.*"processid": *"\([0-9]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'\$pid'"}' >/dev/null 2>&1; n=\$((n + 1))
done
echo "icon personas: the five packages and their profile pictures removed by name; about:personas opened once (its card pictures pruned), \$n card(s) closed"
EOS
  bash "$ROOT/build/webos-oe/dev-sh.sh" -t 60 "$T" 2>&1 | tail -1
fi
