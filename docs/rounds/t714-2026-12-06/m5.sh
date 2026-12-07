#!/bin/bash
# T-711..T-714, m5 (2026-12-07): m4 deployed T-712 and was stopped after one script (the app watcher, started in a ( )
# subshell, was ended by the next dev-sh call's cleanup; now a plain pipeline). Nothing deployed: the eleven links-way
# scripts in Enyo, Mochi and Mojo, the menus' regression (Enyo), then T-697's YouTube round (yt1).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m5 --clock --match 'links-way-*' > $R/m5-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m5-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m5/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -20
  echo "$(date '+%F %T') $sh done $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m3 --clock --only email-menu-copy,email-menu-logs,phone-menu-copy > $R/m3.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $R/m3.out | sed 's/ — .*//' | cut -c1-110
bash docs/rounds/t697-2026-12-06/yt1.sh > docs/rounds/t697-2026-12-06/yt1.log 2>&1
tail -14 docs/rounds/t697-2026-12-06/yt1.log
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
