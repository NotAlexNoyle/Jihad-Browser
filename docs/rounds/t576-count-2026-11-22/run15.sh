#!/bin/bash
# T-576: run14.sh named the tap's wait: the popover shim's click listener (jihadWebCompat.js) looked a property up
# on the click's target, and on a plugin's element that asks the player (NPObjWrapper_Resolve: HasProperty and
# HasMethod, calls that wait). The listener now calls Element.prototype.closest on the target and looks nothing up.
# This run: the engine as committed (0130, without run10's call log) and the component to the three shells; the
# idle minutes under taps and clicks; the games as played.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/run15-push.log 2>&1; echo "push rc $?"
for v in sky click sky; do
  k=$(ls $D | grep -c "^shim[0-9]*-$v.json")
  echo "== $(date) $v $((k + 1))"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/$v-games.json --threads --label shim$((k + 1))-$v
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|long input' | tail -2000 > $D/shim$((k + 1))-$v-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense,indestructo-copter,paper-airplane --threads --label play6
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
