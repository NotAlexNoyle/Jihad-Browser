#!/bin/bash
# T-576: where a touch's frames go. docs/rounds/t576-idle-2026-11-22 left two things unknown: the stock browser's own
# loss under the same taps (three windows read), and whether the player draws fewer frames under a touch or draws
# them and they do not reach the screen. Age of War left alone, as there (the first four windows are the battle):
#   stock-sky1,2  stock-bar1,2   the stock browser, taps on the sky and on the system's bar
#   sky1,2  bar1,2  click1       Enyo, the daemon counting the player's frames every quarter second
#                                (JIHAD_PLUGIN_COUNT_MS=250: <label>-age-of-war-counts.txt has, for every control
#                                and window, the frames taken from the player, carried by the lane and published by
#                                the normal path a second, beside the screen's flips and changes)
#   play1                        the three games as they are played, counted the same way
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/review-2026-11-22/verify2.log 2>/dev/null; do sleep 30; done
echo "== $(date) stock"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
for n in 1 2; do
  $GR stock $D --only age-of-war --games $D/sky-games.json --threads --label stock-sky$n
  $GR stock $D --only age-of-war --games $D/bar-games.json --threads --label stock-bar$n
done
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
echo "== $(date) Enyo, counting"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -2
for n in 1 2; do
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label sky$n
  $GR enyo $D --only age-of-war --games $D/bar-games.json --threads --label bar$n
done
$GR enyo $D --only age-of-war --games $D/click-games.json --threads --label click1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors --threads --label play1
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
