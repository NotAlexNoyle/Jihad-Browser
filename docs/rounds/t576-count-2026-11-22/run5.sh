#!/bin/bash
# T-576: run4.sh's reading: in the battle's 45 s only three events of the engine's lasted 20 ms or more, yet the
# daemon's tick lines have a tick of 24 to 35 ms in every two seconds. So those ticks are not the engine's events:
# the tick's own paint, or a wait (a lock, the card's socket, the scheduler). The daemon now writes a line for every
# tick of 15 ms or more (JIHAD_TICK_LONG_MS): its wall time, the thread's own CPU time over it, the pump's and the
# paint's parts, the loop's gap before it. The same idle minute, twice.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t576-count-2026-11-22
GR="python3 -I -B tools/device/finger/flash/game-round.py"
until grep -q '^exit' docs/rounds/review-2026-11-22/verify6.log 2>/dev/null; do sleep 30; done
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo > /dev/null 2>&1; echo "push rc $?"
for n in 1 2; do
  echo "== $(date) long ticks $n"
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 JIHAD_TICK_LONG_MS=15 2>&1 | tail -1
  $GR enyo $D --only age-of-war --games $D/sky-games.json --threads --label tick$n-sky
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'long tick\|tick period\|plugin lane closed\|plugin lane open\|plugin count' | tail -3000 > $D/tick$n-daemon.txt
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
