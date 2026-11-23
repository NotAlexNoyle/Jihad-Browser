#!/bin/bash
# T-576: run13.sh: the wait is the pen-up of a tap (PM_UP, 46 of 48 taps, 115 to 250 ms on 8 ms of CPU), in
# pthread_cond_timedwait. Who calls it: the sampler now keeps, with each sample, the stack's words that point into
# libxul's code (/tmp/jihad-stall-stacks.txt).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
novacom run file://bin/rm -- -f /tmp/jihad-stall.txt /tmp/jihad-stall-stacks.txt < /dev/null > /dev/null 2>&1
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 JIHAD_STALL_SAMPLER=60 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label stall3-sky
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|stall ' | tail -2000 > $D/stall3-daemon.txt
novacom get file:///tmp/jihad-stall-stacks.txt > $D/stall3-stacks.txt 2>/dev/null
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
