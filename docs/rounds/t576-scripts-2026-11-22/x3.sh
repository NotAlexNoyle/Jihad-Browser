#!/bin/bash
# x3: Motherload's way from the left wall to the fuel pump (a push of 300 to 1400 ms after a run to the wall, a picture
# after each), and Wonderputt tapped at the first hole with the reaction's pictures in 64 x 48 cells.
# x4: the four games that reacted in every window of x2, a minute at its real pace (no picture after an action), with
# a picture after every window.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
$GR enyo $D --games $D/x3-games.json --actshots --label x3 --only motherload,wonderputt
$GR enyo $D --games $D/x4-games.json --winshots --label x4 --only alien-hominid,desktop-tower-defense,happy-wheels-demo,red-ball-4-v3
python3 -I tools/device/finger/flash/game-sheets.py $D --label x4 --prune > /dev/null
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
