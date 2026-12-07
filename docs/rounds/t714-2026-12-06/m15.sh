#!/bin/bash
# T-714, m15 (2026-12-07): links-guard-view in the three shells with the tap waiting 8 s and saying how long its click
# took (m14: the Phone link's tap after the Email app's return and a drag was followed, but its clickAt came past the
# tap's 4 s; is the click late for a person, and by how much).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m15 --clock --only links-guard-view > $R/m15-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m15-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m15/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -6
  grep -a -h 'tap at .*clickAt' $R/m15/finger-$sh-links-guard-view.txt | cut -c1-120
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
