#!/bin/bash
# x8: Motherload after the three shells' round (docs/rounds/t576-games-2026-11-22: Mojo 11 of 12, the hardware
# keyboard's legs 11, 9 and 11 of 12, and no picture of those). x8a: the script as it stands on the emulated hardware
# keyboard, a picture after every window (what the windows that did not react show). x8b: x8-games.json there (every
# one of a window's four actions carries a key: a dig, a flight up, NEW GAME with a push to a side, a dig). x8c, x8d:
# x8-games.json on the system keyboard in Mojo and Enyo.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/t576-count-2026-11-22/run.log 2>/dev/null; do sleep 30; done
echo "== $(date) kernel keyboard up"; bash $F up enyo
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only motherload --winshots --label x8a
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only motherload --winshots --label x8b --games $D/x8-games.json
echo "== $(date) kernel keyboard down"; bash $F down enyo
$GR mojo $D --only motherload --winshots --label x8c --games $D/x8-games.json
$GR enyo $D --only motherload --winshots --label x8d --games $D/x8-games.json
for l in x8a x8b x8c x8d; do python3 -I tools/device/finger/flash/game-sheets.py $D --label $l --prune > /dev/null; done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
