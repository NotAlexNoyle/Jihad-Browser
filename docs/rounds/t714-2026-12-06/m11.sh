#!/bin/bash
# T-714, m11 (2026-12-07): links-guard-view (the pinch centred on its link; screenshots round the first picture) and
# links-guard-rate (the refresh drop Enyo's alone) in the three shells. Nothing deployed (m10 did).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m11 --clock --only links-guard-view,links-guard-rate > $R/m11-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m11-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m11/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -12
done
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
