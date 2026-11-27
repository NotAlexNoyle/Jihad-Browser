#!/bin/bash
# T-689: does a file the daemon saves into /media/internal reach the media index by itself (the Photos app lists db8's
# com.palm.media.image.file:1), and under which album. After J-016's adapter run. The file is removed after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t689-2026-11-27
until grep -q '^exit' docs/rounds/review-2026-11-27/adapter2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite --round $D/probe --clock --only photos-probe > $D/probe.out 2>&1; tail -1 $D/probe.out
bash build/webos-oe/dev-sh.sh -t 150 $D/db-find.sh 2>&1 | tail -16
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
