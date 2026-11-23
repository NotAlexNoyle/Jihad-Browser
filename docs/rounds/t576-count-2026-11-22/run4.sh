#!/bin/bash
# T-576: run3.sh's reading: with the pump returning at each frame nothing is "lost late" with nothing touched, and
# the screen still shows 29 of the player's 32 frames; the daemon's tick lines have a tick of 24 to 35 ms in every
# two seconds (70 and 213 ms now and then): longer than a frame, so two frames reach the card 4 ms apart and it shows
# one. What those ticks are: the same idle minute with the daemon's stall sampler on (an engine event longer than
# 20 ms sampled every 10 ms: its modules in the log, the samples in /tmp/jihad-stall.txt).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/review-2026-11-22/verify5.log 2>/dev/null; do sleep 30; done
echo "== $(date) the stalls"
novacom run file://bin/rm -- -f /tmp/jihad-stall.txt < /dev/null > /dev/null 2>&1
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_STALL_SAMPLER=20 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label stall1-sky
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'tick period\|stall \|plugin lane closed\|plugin lane open\|the next whole frame' | tail -600 > $D/stall1-daemon.txt
novacom get file:///tmp/jihad-stall.txt > $D/stall1-samples.txt 2>/dev/null
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
