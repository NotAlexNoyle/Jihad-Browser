#!/bin/bash
# T-576: run10.sh named no waiting call to the player. Which step of the queued click waits ("click step" lines).
# system's bar) the pump stands some 140 ms on 8 ms of CPU BEFORE the engine's events: in the queued click itself
# (GoannaRenderPage::ClickAt). Which call to the player waits: the engine's line for an event that waited 20 ms or
# more for the player's answer (JIHAD_PLUGIN_CALL_LOG_MS, built for this run). Taps on the sky, then clicks.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
for v in sky; do
  echo "== $(date) $v"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 JIHAD_PLUGIN_CALL_LOG_MS=20 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/$v-games.json --threads --label step1-$v
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|waited\|click step' | tail -2000 > $D/step1-$v-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
