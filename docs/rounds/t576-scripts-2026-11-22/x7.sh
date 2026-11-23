#!/bin/bash
# x7: Motherload with its end taken as part of the minute. The tank is dry some 50 s into any game at the real pace
# (x6: the miner hardly moved and the game was over in the fifth window), and the pump's dialog did not open again
# after x1. Every window: the intro's dialog dismissed, GAME OVER's Continue and a dig, all at once; two seconds; NEW
# GAME; a dig. In play the taps fall on nothing; at the end Continue brings the title at the window's start and NEW
# GAME comes when the title takes it, so the new game loads over the next control.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
until grep -q '^exit' docs/rounds/t576-idle-2026-11-22/run2.log 2>/dev/null; do sleep 20; done
python3 -I tools/device/finger/flash/game-round.py enyo $D --games $D/x7-games.json --winshots --label x7 --only motherload
python3 -I tools/device/finger/flash/game-sheets.py $D --label x7 > /dev/null
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
