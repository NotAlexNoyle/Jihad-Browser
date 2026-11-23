#!/bin/bash
# T-576: run11.sh: no step of the queued click (GoannaRenderPage::ClickAt) took 10 ms, and the pump still stood 150
# to 300 ms before the engine's events at a tap. So it is another of the pump's own jobs there. The stall sampler now
# brackets that stretch too (JihadStallBracket): where the main thread stands, sampled every 10 ms
# (JIHAD_STALL_SAMPLER=60), taps on the sky.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
novacom run file://bin/rm -- -f /tmp/jihad-stall.txt < /dev/null > /dev/null 2>&1
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 JIHAD_STALL_SAMPLER=60 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label stall2-sky
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|stall ' | tail -2000 > $D/stall2-daemon.txt
novacom get file:///tmp/jihad-stall.txt > $D/stall2-samples.txt 2>/dev/null
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
