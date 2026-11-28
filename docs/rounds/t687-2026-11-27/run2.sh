#!/bin/bash
# T-687 again: image-menu-daemon in the three shells after eacdc138 (a framed image's lookup aborted the engine in
# every shell; pushed with scripts2.sh's daemon). Queued after docs/rounds/t686-2026-11-27/probe2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t687-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/probe2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/runs2 --clock --only image-menu-daemon > $D/runs2.out 2>&1; tail -1 $D/runs2.out
grep -h -E 'FAIL' $D/runs2/finger-*-image-menu-daemon.txt 2>/dev/null | cut -c1-200 | head -12
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
