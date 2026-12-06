#!/bin/bash
# T-711/T-713/T-714, m2b (2026-12-06): m2 stopped after two scripts (the app watcher never counted an opening: Email,
# Phone and Messaging run in the background; card-back's tap hit a link when the system went straight back to the card).
# The fixture and the page fixed: the eleven links-way scripts in Enyo; the menus' regression in Enyo (m3); then
# YouTube with the hardware decoder (t697 yt1).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
echo "$(date '+%F %T') start"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m2b --clock --match 'links-way-*' > $R/m2b.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $R/m2b.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $R/m2b/finger-*.txt 2>/dev/null | cut -c1-200 | head -40
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m3 --clock --only email-menu-copy,email-menu-logs,phone-menu-copy > $R/m3.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $R/m3.out | sed 's/ — .*//' | cut -c1-110
echo "$(date '+%F %T') links done"
bash docs/rounds/t697-2026-12-06/yt1.sh > docs/rounds/t697-2026-12-06/yt1.log 2>&1
tail -12 docs/rounds/t697-2026-12-06/yt1.log
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
