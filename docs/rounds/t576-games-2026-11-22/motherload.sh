#!/bin/bash
# T-576: Motherload's legs of this round again with the script of x9 (docs/rounds/t576-scripts-2026-11-22: four
# pushes of 0.8 s in a window's measured five seconds), now tools/host/flash-games.json's: the software path, the
# hardware keyboard in each shell, each shell with a picture after every window, the stock browser. And the stock
# browser's Happy Wheels and Red Ball 4 once more (they did not start in stock.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-22
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/t576-count-2026-11-22/run3.log 2>/dev/null; do sleep 30; done
echo "== $(date) kernel keyboard up"; bash $F up enyo
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -1
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only motherload --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
for sh in enyo mochi mojo; do JIHAD_KERNEL_KEYS=1 $GR $sh $D --only motherload --label $sh-hw; done
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
JIHAD_KERNEL_KEYS=1 $GR stock $D --only motherload,happy-wheels-demo,red-ball-4-v3 --winshots
python3 -I tools/device/finger/flash/game-sheets.py $D --label stock --prune > /dev/null
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
echo "== $(date) kernel keyboard down"; bash $F down enyo
for sh in enyo mochi mojo; do $GR $sh $D --only motherload --winshots; python3 -I tools/device/finger/flash/game-sheets.py $D --label $sh --prune > /dev/null; done
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
