#!/bin/bash
# T-576: run18.sh: the adapter is asked to paint for every paint message it takes (3090 of 3101), so the frames
# published and not shown are lost after it, in the system's composite: two frames too close together. The main
# thread in UX/APP while a lane is open was worse in run7, when a lane frame cost 5.5 ms of CPU there; the copy is
# 1.1 ms now and the tap's waits are gone. The same A/B again (ux3, rest3, ux4, rest4), then the games as played
# with the thread in UX/APP (play8).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
for v in ux:UX/APP rest:none ux:UX/APP rest:none; do
  n=${v%%:*}; e=${v#*:}; k=$(ls $D | grep -c "^$n[0-9]*-sky.json")
  echo "== $(date) $n $((k + 1))"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=15 JIHAD_LANE_CGROUP=$e 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label $n$((k + 1))-sky
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long lane frame\|lane cpu group\|long tick' | tail -3000 > $D/$n$((k + 1))-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_LANE_CGROUP=UX/APP 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense --threads --label play8
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
