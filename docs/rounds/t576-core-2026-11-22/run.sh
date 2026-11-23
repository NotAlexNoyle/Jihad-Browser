#!/bin/bash
# T-576, the rates under the stock browser's bar: the engine whose drawing thread holds itself to core 1 (asked again
# every two seconds; docs/rounds/t576-pin-2026-11-22 found the gain with a pin from outside). Three games in Enyo with
# the thread sampler: as shipped now (`hold1`, `hold2`), and between them the same engine told to leave the thread
# where the scheduler puts it (`none1`: a daemon started by hand with JIHAD_PLAYER_CORE=none).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-core-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
G=${GAMES:-raft-wars,age-of-war,effing-meteors}
echo "== $(date) hold 1"; $GR enyo $D --only $G --threads --label hold1
echo "== $(date) none 1"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLAYER_CORE=none 2>&1 | tail -2
$GR enyo $D --only $G --threads --label none1
bash build/webos-oe/dev-sh.sh -t 120 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
echo "== $(date) hold 2"; $GR enyo $D --only $G --threads --label hold2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
