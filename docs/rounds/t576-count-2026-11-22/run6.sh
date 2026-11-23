#!/bin/bash
# T-576: run5.sh's reading: in the busy stretch nearly every lane frame's tick lasted 15 to 45 ms, in the paint, on
# 4 to 10 ms of the thread's own CPU: the paint waits. Which part: the copy from the player's surface, the rows'
# cleaning, or the publish with the card's message ("long lane frame", JIHAD_TICK_LONG_MS). The same idle minute.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=15 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label lane1-sky
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long lane frame\|long tick\|plugin count' | tail -4000 > $D/lane1-daemon.txt
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
