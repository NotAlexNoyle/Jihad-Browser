#!/bin/bash
# T-576: run2.sh's reading: every frame the lane did not carry was "lost late" (the daemon took the player's next
# frame before it had painted the one it held), none for a buffer the card still held. The pump now returns at the
# event that brings a frame while the lane is open. The same idle minutes with it (the default) and without
# (JIHAD_PUMP_EACH_PLUGIN_FRAME=0), by turns, the daemon verify4.sh pushed; the daemon's log of each kept (its tick
# lines: the pump's and the paint's time).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/review-2026-11-22/verify4.log 2>/dev/null; do sleep 30; done
for v in each:1 old:0 each:1 old:0; do
  n=${v%%:*}; e=${v#*:}; k=$(ls $D | grep -c "^$n[0-9]*-sky.json")
  echo "== $(date) $n $((k + 1))"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_PUMP_EACH_PLUGIN_FRAME=$e 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label $n$((k + 1))-sky
  $GR enyo $D --only age-of-war --games $D/click-games.json --threads --label $n$((k + 1))-click
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'tick period\|stall \|plugin lane closed\|plugin lane open' | tail -400 > $D/$n$((k + 1))-daemon-ticks.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
$GR enyo $D --only raft-wars,age-of-war,effing-meteors,desktop-tower-defense --threads --label play3
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
