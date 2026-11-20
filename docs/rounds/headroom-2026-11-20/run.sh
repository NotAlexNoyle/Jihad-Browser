#!/bin/bash
# cavekit-device-headroom.md R1 on engine 0126 (the Flash player in UX/APP; the Codex review's caution, 2026-11-20):
# headroom-stress.sh as on 2026-11-08 (Learn to Fly 3 in Mochi, YouTube's watch page in Enyo, stallwatch beside), then
# headroom-players.sh with two games in Mochi and Mojo, the players where the engine puts them (UX/APP) against moved to
# REST/DAEMONS (where they were before 0126), twice each in turn. Each under detached-run.sh (the USB probe).
# run.sh players: the four players passes alone (the first run's were void: the script found no LunaSysMgr)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/headroom-2026-11-20; F=tools/device/finger
TC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
T=$(mktemp -d)
if [ "${1:-}" != players ]; then
$TC -O2 -march=armv7-a -mfpu=neon -mfloat-abi=softfp -std=gnu99 -o $T/stallwatch $F/stallwatch.c && novacom put file:///tmp/stallwatch < $T/stallwatch && novacom run file://bin/chmod -- +x /tmp/stallwatch < /dev/null
echo "== $(date) stress"; bash $F/detached-run.sh -t 1200 -o $D/stress.log $F/headroom-stress.sh 600 > $D/stress.host.txt 2>&1; tail -2 $D/stress.host.txt
sleep 4 | novacom run file://bin/cat -- /media/internal/jihad-stream/stallwatch.log > $D/stress-stallwatch.log 2>/dev/null
sleep 60
fi
for k in 1 2; do
  echo "== $(date) players UX/APP $k"; bash $F/detached-run.sh -t 900 -o $D/players-uxapp-$k.log $F/headroom-players.sh 300 > $D/players-uxapp-$k.host.txt 2>&1; tail -1 $D/players-uxapp-$k.host.txt; sleep 45
  echo "== $(date) players REST/DAEMONS $k"; bash $F/detached-run.sh -t 900 -o $D/players-rest-$k.log $F/headroom-players.sh 300 REST/DAEMONS > $D/players-rest-$k.host.txt 2>&1; tail -1 $D/players-rest-$k.host.txt; sleep 45
done
rm -rf $T
echo "== $(date) done"
bash tools/device/close-usb-alert.sh 60
