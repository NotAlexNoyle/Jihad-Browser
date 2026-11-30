#!/bin/bash
# T-693, round 12 (2026-11-30): the image's menu with a Persona worn (image-menu-persona), the three interfaces; and
# whatever of round 11's list is named in $1 (a comma list of script ids to run again), when given.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus12 --clock --only image-menu-persona${1:+,$1} > $D/menus12.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus12.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus12.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
