#!/bin/bash
# T-576: the games that were under the stock browser's bar, in the three shells, on engine 0131 and the daemon of
# 2026-11-23 afternoon (the pump returning at each plugin frame, the lane's copy with NEON, the popover shim's click
# listener asking the player nothing, the pen's click sent without a wait: docs/rounds/t576-count-2026-11-22).
# Every other entry is docs/rounds/t576-games-2026-11-22's, copied, so report.md is the whole corpus.
# A picture after every window (the sheets), then Desktop Tower Defense once more without pictures (they shift its
# waves: its rate is that reading).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-23; O=docs/rounds/t576-games-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
LIST=age-of-war,raft-wars,effing-meteors,desktop-tower-defense,indestructo-copter,paper-airplane,flight-of-the-hamsters
for f in stock soft enyo mochi mojo enyo-hw mochi-hw mojo-hw; do [ -f $D/$f.json ] || cp $O/$f.json $D/$f.json; done
for sh in enyo mochi mojo; do
  echo "== $(date) $sh"; $GR $sh $D --only $LIST --winshots; python3 -I -B tools/device/finger/flash/game-sheets.py $D --label $sh --prune > /dev/null
  $GR $sh $D --only desktop-tower-defense
done
python3 -I -B tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
