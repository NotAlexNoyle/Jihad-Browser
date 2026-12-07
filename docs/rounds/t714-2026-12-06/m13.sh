#!/bin/bash
# T-714, m13 (2026-12-07): links-guard-view in the three shells (the drag's fling settled before the tap: m12's tap
# stopped the glide and clicked nothing). Nothing deployed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m13 --clock --only links-guard-view > $R/m13-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m13-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m13/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -12
done
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
