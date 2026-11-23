#!/bin/bash
# T-576, the rates under the stock browser's bar (the owner, 2026-11-22: work on it now). The kept thread readings say
# the stock player runs on core 1 beside LunaSysMgr and gets 82.5 % of it, ours on core 0 beside the card's thread and
# gets 76 %. The run that tells: the same three games in Enyo with the player's main thread held to core 1 and the
# daemon's threads to core 0 (JIHAD_PIN="2 1"), with the player alone held (JIHAD_PIN="2 3": the daemon free), and as
# shipped, by turns, twice; the thread sampler on in all.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-pin-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
G=${GAMES:-raft-wars,age-of-war,effing-meteors}
for n in 1 2; do
  echo "== $(date) as shipped $n"; $GR enyo $D --only $G --threads --label free$n
  echo "== $(date) pinned $n"; JIHAD_PIN="2 1" $GR enyo $D --only $G --threads --label pin$n
  echo "== $(date) the player alone pinned $n"; JIHAD_PIN="2 3" $GR enyo $D --only $G --threads --label ponly$n
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
