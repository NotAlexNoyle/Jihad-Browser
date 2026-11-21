#!/bin/bash
# T-576 games round, the re-readings of 2026-11-20 night, merged into this directory's results: Mojo's two passes again
# on the composited-layer fix (5c7133ba), and the three scripts fixed that evening (Age of War, Alien Hominid,
# Motherload) in every pass, the stock browser's Age of War (its bar) included.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-19
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
FIXED=age-of-war,alien-hominid,motherload
KEYS=achievement-unlocked,alien-hominid,bloxorz,fancy-pants-1,fireboy-watergirl,happy-wheels-demo,hobo-2,motherload,qb-typing,qwop,red-ball-4-v3,robot-unicorn-attack,run-3,sas-zombie-assault,super-mario-flash,bubble-tanks-2
echo "== $(date) stock"; $GR stock $D --only age-of-war
echo "== $(date) kernel keyboard up"; bash $F up enyo
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -3
echo "== $(date) soft"; JIHAD_KERNEL_KEYS=1 $GR enyo $D --only $FIXED --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi; do echo "== $(date) $sh-hw"; JIHAD_KERNEL_KEYS=1 $GR $sh $D --only alien-hominid,motherload --label $sh-hw; done
echo "== $(date) mojo-hw"; JIHAD_KERNEL_KEYS=1 $GR mojo $D --only $KEYS --label mojo-hw
echo "== $(date) kernel keyboard down"; bash $F down enyo
for sh in enyo mochi; do echo "== $(date) $sh"; $GR $sh $D --only $FIXED; done
echo "== $(date) mojo"; $GR mojo $D
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
