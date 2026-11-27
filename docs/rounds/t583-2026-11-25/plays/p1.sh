#!/bin/bash
# After the whole round (battery-round.sh, all 30 pieces): the plays that broke on a game begun new, looked at.
# p1: papas-burgeria with the name screen's CONTINUE tapped where it stands (0.58, 0.9; the play tapped 0.5, 0.95,
# between BACK and CONTINUE), a picture after every start step and every action: what a new game shows next.
# gemcraft as it is played, the same pictures: where its minute leaves the battle.
# p1w: achievement-unlocked and paper-airplane with a picture after every window (the window that is short).
# p1m, p1n: indestructo-copter on Mojo twice more (12.0 a second in the round, 14.0 and 14.4 in the two others).
# Then Mochi's flash-video-cartoon-end-of-the-world by its new floor.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t583-2026-11-25; D=$R/plays
GR="python3 -I tools/device/finger/flash/game-round.py"
# the round's own runner gone, and every piece done: otherwise nothing is played here
while ps -eo args | grep -q '[b]attery-round.sh'; do sleep 30; done
if [ "$(sort -u $R/whole.done | wc -l)" -lt 30 ]; then echo "$(date '+%F %T') the round did not end whole: nothing played"; echo "exit 9"; exit 9; fi
echo "$(date '+%F %T') begun: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
$GR enyo $D --games $D/p1-games.json --steps --actshots --label p1 --only papas-burgeria,gemcraft
$GR enyo $D --winshots --label p1w --only achievement-unlocked,paper-airplane
python3 -I tools/device/finger/flash/game-sheets.py $D --label p1w --prune > /dev/null
$GR mojo $D --label p1m --only indestructo-copter
$GR mojo $D --label p1n --only indestructo-copter
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/cartoon --clock --only flash-video-cartoon-end-of-the-world > $D/cartoon.out 2>&1
tail -1 $D/cartoon.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
