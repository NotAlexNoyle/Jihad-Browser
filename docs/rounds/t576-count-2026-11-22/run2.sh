#!/bin/bash
# T-576: run.sh's reading was that under a page's tap or a click the lane carries 77 % of the frames the daemon takes
# from the player, 90 % with nothing touched. Which frames: the daemon's count line now has the frames no lane frame
# carried, apart by whether a paint was put off in between for a buffer the card still held (the card's hold) or not
# (the daemon's own thread came late), and the put-off paints. The same idle minutes once each, the daemon verify3.sh
# pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/review-2026-11-22/verify3.log 2>/dev/null; do sleep 30; done
echo "== $(date) Enyo, counting the lost"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -2
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label sky3
$GR enyo $D --only age-of-war --games $D/click-games.json --threads --label click2
$GR enyo $D --only age-of-war --games $D/bar-games.json --threads --label bar3
$GR enyo $D --only raft-wars --threads --label play2
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
