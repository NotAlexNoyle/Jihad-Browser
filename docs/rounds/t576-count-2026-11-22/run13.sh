#!/bin/bash
# T-576: run12.sh: at a tap the main thread stands in pthread_cond_timedwait before the engine's events (the stall
# sampler over that stretch: 202 of some 250 samples of the stalls of 100 ms and more). Which queued input it is:
# "long input: kind N" lines (JIHAD_TICK_LONG_MS; the kinds are BrowserPageGoanna.h's PM_ values), taps on the sky.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label input1-sky
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|long input\|clickAt\|mouseSend\|pen ' | tail -2000 > $D/input1-daemon.txt
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
