#!/bin/bash
# T-697, yt9 (2026-12-07): what YouTube offers and picks, and what it sees of the device (suite12/yt-quality-why). Read only.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt9 --clock --with internet --suite $D/suite12 --only yt-quality-why > $D/yt9.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt9.out | sed 's/ — .*//' | cut -c1-100
grep -a 'probe \(levels\|device\)' $D/yt9/finger-enyo-yt-quality-why.txt | cut -c1-3000
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
