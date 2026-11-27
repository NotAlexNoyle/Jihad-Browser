#!/bin/bash
# After J-019's change to fingerlib's fl_bring (turned): flash-page-rotate in the three shells, the one script that taps
# while turned. Its movie taps go by the movie's own rect (fl_flash_tap), not through fl_bring, so this is the turned
# scripts' regression check only; no queued script reaches the new branch (no script taps an element turned). Last.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-27
until grep -q '^exit' docs/rounds/t701-2026-11-27/diag.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --round $D/turned --clock --only flash-page-rotate > $D/turned.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/turned.out | cut -c1-200
grep -h "outside the card's view" $D/turned/finger-*.txt 2>/dev/null | head -3
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
