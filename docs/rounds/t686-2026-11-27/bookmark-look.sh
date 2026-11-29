#!/bin/bash
# T-686 R3.5 (2026-11-29): each shell's share menu and history/bookmarks panel pictured (bookmark-look/), for the
# places R3.5's bookmark script needs. Queued after docs/rounds/t584-2026-11-27/h264ab.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/h264ab.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --suite $D/bookmark-look --round $D/bookmark-look-runs --clock > $D/bookmark-look.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/bookmark-look.out | cut -c1-120
ls $D/bookmark-look-runs/kept 2>/dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
