#!/bin/bash
# T-576: run16.sh named the pen-up's remaining wait: the pen's click event, the one pen event still sent to the
# player with a wait (PluginInstanceParent::NPP_HandleEvent -> CallNPP_HandleEvent). Engine patch 0131 sends the
# click and the double click as the down, up and move go since 0112. The engine to the three shells; the idle
# minutes under taps and clicks; six games as played.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/run17-push.log 2>&1; echo "push rc $?"
for v in sky click sky; do
  k=$(ls $D | grep -c "^pen[0-9]*-$v.json")
  echo "== $(date) $v $((k + 1))"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=40 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/$v-games.json --threads --label pen$((k + 1))-$v
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long pump\|long input' | tail -2000 > $D/pen$((k + 1))-$v-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense,indestructo-copter,paper-airplane --threads --label play7
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
