#!/bin/bash
# T-576: the card's side. Three or four frames a second are published by the lane and do not change the screen. The
# adapter's own paint log (the gate /var/palm/jihad/enyo/adapterlog, read once a LunaSysMgr): a line for every paint
# message it takes ([msgp]) and for every paint the card's host asks of it. One idle minute under taps.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
bash build/webos-oe/dev-sh.sh -t 60 tools/device/adapter-log.sh enyo on 2>&1 | tail -1
bash build/webos-oe/dev-sh.sh -t 120 tools/device/finger/sysmgr-restart.sh > /dev/null 2>&1; echo "restart rc $?"
bash tools/device/close-usb-alert.sh 60
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label card1-sky
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
novacom get file:///var/palm/jihad/enyo/adapter.log 2>/dev/null | tail -c 3000000 > $D/card1-adapter.log
bash build/webos-oe/dev-sh.sh -t 60 tools/device/adapter-log.sh enyo off 2>&1 | tail -1
bash build/webos-oe/dev-sh.sh -t 120 tools/device/finger/sysmgr-restart.sh > /dev/null 2>&1; echo "restart rc $?"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
