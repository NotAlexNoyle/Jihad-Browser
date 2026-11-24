#!/bin/bash
# T-578, "the first clip after a restart": on 2026-11-18 the first H.264 clip each shell played after a restart of the
# device drew late (3.5, 0.3 and 0.1 changes a second on the screen over its first ten seconds, the stock browser
# 9.5), and it was never measured again. The device restarted (PICKUP's way), the three jobs started, and the suite's
# flash-video-h264-240 with the clock in Enyo, Mochi and Mojo in that order: each shell's first H.264 clip since the
# restart, Enyo's the device's first.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/restart
bash build/webos-oe/dev-sh.sh -t 30 $D/reboot.sh 2>&1 | tail -1
sleep 60
n=0; until { echo 'echo BACK'; sleep 3; } | timeout 20 novacom run file://bin/sh 2>/dev/null | grep -q BACK; do n=$((n+1)); [ $n -gt 40 ] && { echo "the device did not come back"; exit 1; }; sleep 10; done
echo "the device answers again ($((60 + n * 10)) s and more after the restart was asked for)"
sleep 45
bash tools/device/close-usb-alert.sh 90
bash build/webos-oe/dev-sh.sh -t 60 $D/after.sh 2>&1 | tail -4
sleep 20
for s in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/$s --clock --only flash-video-h264-240 2>&1 | tail -1
done
grep -a -H 'CHECK\|WAIT ok.*video = \|CLOCK.*expect' $D/*/finger-*-flash-video-h264-240.txt | sed "s#$D/##; s/finger-[a-z]*-flash-video-h264-240.txt://; s/, reads [0-9]*, distinct [0-9]*,//; s/content [0-9,-]*: //" | cut -c1-190
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
