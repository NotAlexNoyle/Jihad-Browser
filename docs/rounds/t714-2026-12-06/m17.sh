#!/bin/bash
# T-714, m17 (2026-12-07): links-menu-open, -long, -events and -image in the three shells, and links-way-tap-phone as the
# app-watch fixture's regression (its new readings: bookmarks, thumbnails, the stored words).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m17 --clock --only links-way-tap-phone,links-menu-open,links-menu-long,links-menu-events,links-menu-image > $R/m17-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m17-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m17/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -12
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
