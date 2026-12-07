#!/bin/bash
# T-697, yt11 (2026-12-07): YouTube turned to landscape and in full screen with the hardware decoder (suite12/yt-land-480), Enyo, twice.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt11-$k --clock --with internet --suite $D/suite12 --only yt-land-480 > $D/yt11-$k.out 2>&1
  grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt11-$k.out | sed 's/ — .*//' | cut -c1-100
  grep -a 'probe \(fs\|levels\|frames0\|frames60\|levels2\)' $D/yt11-$k/finger-enyo-yt-land-480.txt | cut -c1-300
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
