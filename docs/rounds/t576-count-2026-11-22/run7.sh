#!/bin/bash
# T-576: run6.sh's reading: a lane frame's copy took 19 ms on 5.5 ms of the thread's CPU and the card's message 9 ms
# on none: the daemon's main thread, in webOS's REST/DAEMONS group, waits for the card's and the system's threads
# (UX) at every frame. The main thread now joins UX/APP while a lane is open (jihadLaneCpuGroupTick). The same
# idle minutes with it (the default) and without (JIHAD_LANE_CGROUP=none), by turns, then the games as played.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
for v in ux:UX/APP rest:none ux:UX/APP rest:none; do
  n=${v%%:*}; e=${v#*:}; k=$(ls $D | grep -c "^$n[0-9]*-sky.json")
  echo "== $(date) $n $((k + 1))"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=15 JIHAD_LANE_CGROUP=$e 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label $n$((k + 1))-sky
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long lane frame\|lane cpu group\|long tick' | tail -3000 > $D/$n$((k + 1))-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense --threads --label play4
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
