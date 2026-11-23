#!/bin/bash
# T-576, the rates under the stock browser's bar: the engine whose pump of the player's loop comes when the loop's next
# timer is due (it came 4 ms after each frame's work). Three games in Enyo with the thread sampler, twice (`exact1`,
# `exact2`), and between them the same engine with the old pump (`old1`: a daemon started by hand with
# JIHAD_PLUGIN_PUMP_EXACT=0).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-pump-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
G=${GAMES:-raft-wars,age-of-war,effing-meteors}
echo "== $(date) exact 1"; $GR enyo $D --only $G --threads --label exact1
echo "== $(date) old 1"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_PUMP_EXACT=0 2>&1 | tail -2
$GR enyo $D --only $G --threads --label old1
bash build/webos-oe/dev-sh.sh -t 120 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
echo "== $(date) exact 2"; $GR enyo $D --only $G --threads --label exact2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
