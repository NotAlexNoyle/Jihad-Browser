#!/bin/bash
# T-714, m7 (2026-12-07): the five links-way scripts that failed in m5 on the test's own faults (card-back's tap, the
# handoff line's wording; fixed in f8ee3725), run again: Enyo redirect-typed, script, tap-phone; Mochi script, tap-phone.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m7 --clock --only links-way-redirect-typed,links-way-script,links-way-tap-phone > $R/m7-enyo.out 2>&1
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R/m7 --clock --only links-way-script,links-way-tap-phone > $R/m7-mochi.out 2>&1
grep -h -E '^\[(enyo|mochi)\].*: (pass|fail|known|limit)' $R/m7-enyo.out $R/m7-mochi.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL\|card tapped in the card view, NO thaw' $R/m7/finger-*.txt 2>/dev/null | cut -c1-180 | head -20
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
