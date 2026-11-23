#!/bin/bash
# T-576: the six games whose scripts were rewritten on 2026-11-22 (the owner: keep scripting until every window
# reacts; docs/rounds/t576-scripts-2026-11-22), on the software path, on the emulated hardware keyboard and as a
# person without one plays them, in the three shells. Engine 0129 as committed, the daemon of the working tree.
# Every other game's entry is docs/rounds/t576-games-2026-11-21b's, copied, so report.md is the whole corpus.
#   soft.json   the six on the software path (the keys games on the hardware keyboard, as before)
#   <shell>-hw  the four keys games on the emulated hardware keyboard
#   <shell>     the six, a picture after every window (the sheets), then Desktop Tower Defense once more without
#               pictures (they shift its waves: its rate is that reading)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-22; O=docs/rounds/t576-games-2026-11-21b
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
SIX=alien-hominid,desktop-tower-defense,happy-wheels-demo,motherload,red-ball-4-v3,wonderputt
KEYS=alien-hominid,happy-wheels-demo,motherload,red-ball-4-v3
until grep -q '^exit' docs/rounds/review-2026-11-22/verify.log 2>/dev/null; do sleep 30; done
for f in stock soft enyo mochi mojo enyo-hw mochi-hw mojo-hw; do [ -f $D/$f.json ] || cp $O/$f.json $D/$f.json; done
echo "== $(date) kernel keyboard up"; bash $F up enyo
echo "== $(date) soft"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -2
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only $SIX --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi mojo; do echo "== $(date) $sh-hw"; JIHAD_KERNEL_KEYS=1 $GR $sh $D --only $KEYS --label $sh-hw; done
echo "== $(date) kernel keyboard down"; bash $F down enyo
for sh in enyo mochi mojo; do
  echo "== $(date) $sh"; $GR $sh $D --only $SIX --winshots; python3 -I tools/device/finger/flash/game-sheets.py $D --label $sh --prune > /dev/null
  $GR $sh $D --only desktop-tower-defense
done
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
