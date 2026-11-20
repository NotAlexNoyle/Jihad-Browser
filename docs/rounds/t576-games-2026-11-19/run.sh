#!/bin/bash
# T-576 games round on engine 0126 (2026-11-19/20): the software path's minute (Enyo, every game, hardware keys), the
# hardware-keyboard minutes of the keys games in the three shells, then every game's minute on the system keyboard.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-19; mkdir -p $D
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
KEYS=achievement-unlocked,alien-hominid,bloxorz,fancy-pants-1,fireboy-watergirl,happy-wheels-demo,hobo-2,motherload,qb-typing,qwop,red-ball-4-v3,robot-unicorn-attack,run-3,sas-zombie-assault,super-mario-flash,bubble-tanks-2
cp docs/rounds/t576-games-2026-11-16/stock.json $D/stock.json
echo "== $(date) kernel keyboard up"; bash $F up enyo
# the software path: the Enyo daemon started by hand with the GPU compositor off (daemon-start.sh waits for its card)
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -3
echo "== $(date) soft"; JIHAD_KERNEL_KEYS=1 $GR enyo $D --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi mojo; do echo "== $(date) $sh-hw"; JIHAD_KERNEL_KEYS=1 $GR $sh $D --only $KEYS --label $sh-hw; done
echo "== $(date) kernel keyboard down"; bash $F down enyo
for sh in enyo mochi mojo; do echo "== $(date) $sh"; $GR $sh $D; done
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
