#!/bin/bash
# T-703 (cavekit-flash.md R6, R10): duck-life-4's jump after SLOW, its whole time measured with both ends lifted: the
# engine's plugin hang timeout (dom.ipc.plugins.timeoutSecs=0) and the daemon's hang watchdog (JIHAD_HANG_EXIT_S=0),
# on a hand daemon (a corpus script's job daemon takes neither). game-round.py plays the start (START, the splash,
# PLAY, SLOW) and then 240 s of windows with --threads (the player's main thread's share of a core in each) and
# --winshots (each window's picture): when the computation ends and the race is drawn. The daemon's hang lines after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/secrets.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank PREF=dom.ipc.plugins.timeoutSecs=0 JIHAD_HANG_EXIT_S=0 2>&1 | tail -3
python3 -I tools/device/finger/flash/game-round.py enyo $D/g --only duck-life-4 --label lifted --seconds 240 --winshots --threads > $D/g.out 2>&1; tail -4 $D/g.out | cut -c1-240
grep -E '^PCPU|PCPU' $D/g.out | head -3
bash build/webos-oe/dev-sh.sh -t 60 $D/hang-dev.sh 2>&1 | tail -32
bash build/webos-oe/dev-sh.sh -t 120 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
