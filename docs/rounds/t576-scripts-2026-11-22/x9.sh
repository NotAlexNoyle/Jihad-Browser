#!/bin/bash
# x9: Motherload once more. x8's pictures: the script as it stood, on the hardware keyboard, sat in the fuel
# vendor's dialog from the third window on (x8a: "12 of 12" was the sky going round behind the dialog), and x8's own
# script missed a window in Mojo again (x8c, w8: 38 of 123 pictures new, the miner 107 ft down with the tank low).
# A window's measured five seconds held one push of half a second, or two: a miner deep down, where nothing but he
# moves, was in motion for less than half of them. x9-games.json: the first two actions are four pushes of 0.8 s
# (dig, a side, dig, the other side) with one pause, then NEW GAME and a dig after the five seconds.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/readme-2026-11-23/shots.log 2>/dev/null; do sleep 30; done
$GR mojo $D --only motherload --winshots --label x9a --games $D/x9-games.json
$GR mojo $D --only motherload --winshots --label x9b --games $D/x9-games.json
$GR enyo $D --only motherload --winshots --label x9c --games $D/x9-games.json
$GR mochi $D --only motherload --winshots --label x9d --games $D/x9-games.json
echo "== $(date) kernel keyboard up"; bash $F up enyo
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only motherload --winshots --label x9e --games $D/x9-games.json
echo "== $(date) kernel keyboard down"; bash $F down enyo
for l in x9a x9b x9c x9d x9e; do python3 -I tools/device/finger/flash/game-sheets.py $D --label $l --prune > /dev/null; done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
