#!/bin/bash
# T-576: under taps the pump lasts 150 to 300 ms on some 15 ms of CPU, at about every tap (tick1-daemon.txt), and the
# stall sampler saw no event of the engine's that long. Where in the pump: "long pump" lines (JIHAD_TICK_LONG_MS=40:
# the queued input before the engine's events, the events, what comes after). Taps on the sky, clicks put to the
# daemon, taps on the system's bar.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
for v in sky click bar; do
  echo "== $(date) $v"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/$v-games.json --threads --label pump1-$v
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|long tick\|long lane frame\|plugin count' | tail -3000 > $D/pump1-$v-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
