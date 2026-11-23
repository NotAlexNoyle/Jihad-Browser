#!/bin/bash
# T-576: the lane's copy sixteen pixels a step (engine patch 0130, NEON), where one pixel at a time it took 5.5 ms of
# the core the card's thread and the system's UI share. The engine pushed to the three shells; the same idle minute
# twice (the copy's time in the "long lane frame" lines with JIHAD_TICK_LONG_MS=1: every frame), then the games as
# played. Against rest1, rest2 (run7) and each1, each2 (run3) of the same day.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/run8-push.log 2>&1; echo "push rc $?"
for n in 1 2; do
  echo "== $(date) neon $n"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=1 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label neon$n-sky
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long lane frame' | tail -3000 > $D/neon$n-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense --threads --label play5
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
