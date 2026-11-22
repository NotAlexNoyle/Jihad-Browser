#!/bin/bash
# 2026-11-22, engine 0129 (a press on a plugin starts no drag gesture of the page's either) and the daemon with Find's
# steps inside a field reworked after the review 2026-11-21b, in the three shells:
#   1. every find test of the suite (finger-<shell>-find-*.txt), with the new find-field-two
#   2. the drag games in Enyo, each window's picture and the lane's line (enyo.json "lane"): no page change at a drag
#   3. Happy Wheels on the emulated hardware keyboard with its own script there (flash-games.json "hw"): the round
#      docs/rounds/t576-games-2026-11-21b had 1-2 of 12 windows reacting on the script written for the system keyboard
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-0129-2026-11-22
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
echo "== $(date) find"
python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D \
  --only appmenu-find,find-ctrl-f,find-field-then-frame,find-field-two,find-hold-menu,find-navigate,find-none,find-own-pages,find-reopen,find-steps,find-text
echo "== $(date) drag games, enyo"
$GR enyo $D --only raft-wars,fantastic-contraption,ragdoll-cannon-2,paper-airplane,bubble-tanks-2 --winshots
echo "== $(date) kernel keyboard up"; bash $F up enyo
for sh in enyo mochi mojo; do echo "== $(date) $sh-hw"; JIHAD_KERNEL_KEYS=1 $GR $sh $D --only happy-wheels-demo --label $sh-hw --winshots; done
echo "== $(date) kernel keyboard down"; bash $F down enyo
python3 -I tools/device/finger/flash/game-sheets.py $D --prune > /dev/null
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
