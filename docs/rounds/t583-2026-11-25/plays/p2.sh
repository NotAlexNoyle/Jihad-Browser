#!/bin/bash
# After p1 (its pictures read 2026-11-27): the plays tried as rewritten, on Enyo.
# gemcraft: a new game shows two more panels after the start ("Creating gems", "Place gems into towers"), the old
#   play's taps asked for a gem of a grade its 135 mana does not buy, no gem stood in a tower, and the game was lost
#   after some fifty seconds (DEFEAT, "Back to the map", the map). Tried: the two panels dismissed in the start, a gem
#   of the lowest row made and put in a tower, twice. A picture after every action.
# achievement-unlocked: the elephant hopped on its platform all minute. Tried: longer pushes left and right, so that
#   it leaves the platform. A picture after every window.
# paper-airplane: after the first throw the plane lies on the floor and the drags meet nothing. As it is played, a
#   picture after every action, to see what a throw and PLAY AGAIN leave.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t583-2026-11-25; D=$R/plays
GR="python3 -I tools/device/finger/flash/game-round.py"
while ps -eo args | grep -q '[t]700-2026-11-27/after.sh'; do sleep 30; done
echo "$(date '+%F %T') begun"
$GR enyo $D --games $D/p2-games.json --actshots --label p2 --only gemcraft
$GR enyo $D --games $D/p2-games.json --winshots --label p2w --only achievement-unlocked
python3 -I tools/device/finger/flash/game-sheets.py $D --label p2w --prune > /dev/null
$GR enyo $D --actshots --label p2a --only paper-airplane
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
