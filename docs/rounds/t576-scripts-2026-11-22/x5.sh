#!/bin/bash
# x4 again (its first run never began: the script file had been overwritten by x2's results): the four games that
# reacted in every window of x2, a minute at its real pace with a picture after every window.
# x5: Wonderputt tapped at the first hole with the reaction's pictures in 64 x 48 cells (x3's never ran: the device
# had the morning's frame reader), and Motherload at the pump by small pushes with a tap on "$5" after each.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/t576-account-2026-11-22/stock.log 2>/dev/null; do sleep 20; done
$GR enyo $D --games $D/x4-games.json --winshots --label x4 --only alien-hominid,desktop-tower-defense,happy-wheels-demo,red-ball-4-v3
python3 -I tools/device/finger/flash/game-sheets.py $D --label x4 --prune > /dev/null
$GR enyo $D --games $D/x5-games.json --actshots --label x5 --only motherload,wonderputt
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
