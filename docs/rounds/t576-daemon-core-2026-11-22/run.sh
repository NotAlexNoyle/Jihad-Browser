#!/bin/bash
# T-576: the daemon's main thread (10 to 13 % of a core while a movie's lane is open: a copy of every frame into the
# card's slot) runs on core 1 beside the player, where the stock browser's player has LunaSysMgr alone for company.
# Is it that? Age of War and Raft Wars in Enyo by turns, three times: as shipped (`free<n>`), and with every thread of
# the daemon held to core 0 and the player left alone (`d0-<n>`, JIHAD_PIN="3 1"). The screen's counts of every
# control and window are in the threads files (CNT).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-daemon-core-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
G=${GAMES:-raft-wars,age-of-war}
until grep -q '^exit' docs/rounds/t576-scripts-2026-11-22/x5.log 2>/dev/null; do sleep 20; done
for n in 1 2 3; do
  echo "== $(date) as shipped $n"; $GR enyo $D --only $G --threads --label free$n
  echo "== $(date) the daemon on core 0, $n"; JIHAD_PIN="3 1" $GR enyo $D --only $G --threads --label d0-$n
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
