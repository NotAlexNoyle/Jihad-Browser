#!/bin/bash
# T-576 (2026-11-21, engine 0127): the minutes that did not react in every window, played again with a picture after
# each window (--winshots) and each window's own numbers kept (json "wins": changed cells under input, changed cells in
# the control read before it; reacted = the first at least half the second... see game-round.py). Enyo.
# Then Fantastic Contraption on its fixed script (flash-games.json: it stood on the tutorial's Victory! dialog) in the
# software path and the three shells, into the games round; then Red Ball 4's soak holding one state (--soak).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-windows-2026-11-21; G=docs/rounds/t576-games-2026-11-21; K=docs/rounds/t576-soaks-2026-11-21c
GR="python3 -I tools/device/finger/flash/game-round.py"
echo "== $(date) fantastic-contraption, soft"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -2
$GR enyo $G --only fantastic-contraption --label soft --winshots
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi mojo; do echo "== $(date) fantastic-contraption, $sh"; $GR $sh $G --only fantastic-contraption --winshots; done
echo "== $(date) the windows, enyo"
$GR enyo $D --only achievement-unlocked,alien-hominid,fancy-pants-1,happy-wheels-demo,super-mario-flash,sas-zombie-assault,red-ball-4-v3,qwop,motherload,gemcraft,wonderputt,bloons-td-5,desktop-tower-defense --winshots
echo "== $(date) Red Ball 4, the soak that holds one state"
$GR enyo $K --only red-ball-4-v3 --seconds 450 --soak --smaps --winshots --label enyo-soak
python3 -I tools/device/finger/flash/game-report.py $G > $G/report.md
echo "== $(date) done: $(tail -1 $G/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
