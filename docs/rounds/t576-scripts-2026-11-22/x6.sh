#!/bin/bash
# x6: Motherload by the ore processor's dialog, which opens when the miner comes to its door and holds it there
# (x5's a15): a run right to it, then in every window a push off and a push back. A minute at its real pace, a picture
# after every window; then the same with a picture after every action.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/t576-daemon-core-2026-11-22/run.log 2>/dev/null; do sleep 20; done
$GR enyo $D --games $D/x6-games.json --winshots --label x6 --only motherload
python3 -I tools/device/finger/flash/game-sheets.py $D --label x6 > /dev/null
$GR enyo $D --games $D/x6-games.json --actshots --label x6a --only motherload
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
