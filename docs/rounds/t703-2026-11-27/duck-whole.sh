#!/bin/bash
# T-703, duck-life-4's verdict (2026-11-28): with the engine waiting on a player that computes (0137), CONTINUE at
# y 0.912 and the food dragged to the duck, handoff4's duck3 reacted in 12 of 12 windows and went through the tutorial
# (the feeding, a second race, the running trainer, the shop). Here the title's script in the three shells.
# Queued after docs/rounds/t704-2026-11-27/pvz-sol.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz-sol.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/whole --clock --only flash-title-duck-life-4 > $D/whole.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole.out | cut -c1-200
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/whole/finger-*.txt 2>/dev/null | cut -c1-200 | head -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
