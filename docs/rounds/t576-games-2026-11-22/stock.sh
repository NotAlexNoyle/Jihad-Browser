#!/bin/bash
# T-576: the stock browser's minutes of the games whose scripts were rewritten on 2026-11-22, so that the bar is the
# same play (stock.json's entries of these games were the old scripts' until now: Desktop Tower Defense's 26.2 a
# second is four towers' game, ours 24 towers'). Motherload's comes with its script settled
# (docs/rounds/t576-scripts-2026-11-22, x8). The keys games on the emulated hardware keyboard, as its minutes always.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-22
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/t576-scripts-2026-11-22/x8.log 2>/dev/null; do sleep 30; done
cp $D/stock.json $D/stock-before.json
echo "== $(date) stock up"; bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
bash $F up enyo
JIHAD_KERNEL_KEYS=1 $GR stock $D --only alien-hominid,happy-wheels-demo,red-ball-4-v3 --winshots
bash $F down enyo
$GR stock $D --only desktop-tower-defense,wonderputt --winshots
python3 -I tools/device/finger/flash/game-sheets.py $D --label stock --prune > /dev/null
$GR stock $D --only desktop-tower-defense
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
