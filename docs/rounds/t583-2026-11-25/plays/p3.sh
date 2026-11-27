#!/bin/bash
# After p2 (read 2026-11-27): gemcraft's gems are made now (the lowest row, 27 mana each) and stood in no tower: a
# gem is DRAGGED from its slot to a tower. paper-airplane: a throw at a window's start and PLAY AGAIN at its middle,
# so that no flight runs on into the next control (its short windows had as much motion in the control as under
# input). On Enyo, a picture after every window, at the real pace.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t583-2026-11-25; D=$R/plays
GR="python3 -I tools/device/finger/flash/game-round.py"
while ps -eo args | grep -q '[t]700-2026-11-27/final.sh'; do sleep 30; done
echo "$(date '+%F %T') begun"
$GR enyo $D --games $D/p3-games.json --winshots --label p3w --only gemcraft,paper-airplane
python3 -I tools/device/finger/flash/game-sheets.py $D --label p3w --prune > /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
