#!/bin/bash
# The README's two toolbar pictures, from the device (the owner, 2026-11-23: the three interfaces' toolbars on
# https://riverstonerelay.org/, cropped to the toolbar, and one themed picture a variant).
#   docs/screenshots/toolbar-shots.sh SHOTS_DIR [URL]
# SHOTS_DIR gets the raw captures (not kept in the repository); toolbars.py composes docs/screenshots/toolbars.webp
# and toolbars-themed.webp from them. The device stands in portrait; one novacom session at a time.
#   plain:  each interface's card on the page, the screen by the system's screenshot service (<shell>-relay.png);
#           Mojo once more with the page scrolled to its end (mojo-relay-foot.png: its buttons over the page's quiet
#           foot; its own bar goes with a scroll, so the top is the first picture's).
#   themed: suite/readme-wear-<shell>.test through finger-run.py: a Persona of the project's own worn from
#           about:personas, the page opened and the frame kept in the same session (the runner gives each shell its
#           profile back after a run, so a Persona worn by a run is gone after it). FINGER_KEEP_PNG=1 keeps the frame
#           without loss. The cards' places in "Your Personas" are the bench's profiles' (each script checks the name
#           before it taps); the names are in themed.txt for the captions.
set -u
cd "$(dirname "$0")/../.."
. build/webos-oe/host-path.sh
S=${1:?usage: toolbar-shots.sh SHOTS_DIR [URL]}; URL=${2:-https://riverstonerelay.org/}
mkdir -p "$S"
bash tools/device/close-usb-alert.sh 60
for s in mojo:net.riverstonerelay.jihad-browser-mojo:foot enyo:net.riverstonerelay.jihad-browser: mochi:net.riverstonerelay.jihad-browser-mochi:; do
  n=${s%%:*}; r=${s#*:}; app=${r%%:*}; foot=${r#*:}
  bash build/webos-oe/dev-sh.sh -t 200 docs/screenshots/toolbar-shot-dev.sh $app "$URL" $n-relay $foot 2>&1 | tail -1 | cut -c1-120
  novacom get file:///tmp/readme-$n-relay.png > "$S/$n-relay.png" 2>/dev/null
  [ -n "$foot" ] && novacom get file:///tmp/readme-$n-relay-foot.png > "$S/$n-relay-foot.png" 2>/dev/null
done
for n in mojo enyo mochi; do
  FINGER_KEEP_PNG=1 python3 -I -B tools/device/finger/finger-run.py --suite docs/screenshots/suite --shells $n --round "$S/wear-$n" --only readme-wear-$n --with internet > /dev/null 2>&1
  grep -a -h 'CHECKS\|FAIL' "$S/wear-$n/finger-$n-readme-wear-$n.txt" | cut -c1-200
  cp "$S/wear-$n/kept/$n-readme-wear-$n-themed_.png" "$S/$n-themed.png"
  [ -f "$S/wear-$n/kept/$n-readme-wear-$n-themed-foot_.png" ] && cp "$S/wear-$n/kept/$n-readme-wear-$n-themed-foot_.png" "$S/$n-themed-foot.png"
done
printf 'mojo: Bubble Lagoon\nenyo: Meadow Morning\nmochi: Aurora Silk\n' > "$S/themed.txt"
bash tools/device/close-usb-alert.sh 60
python3 -I -B docs/screenshots/toolbars.py "$S" docs/screenshots/toolbars.webp
python3 -I -B docs/screenshots/toolbars.py "$S" docs/screenshots/toolbars-themed.webp themed
