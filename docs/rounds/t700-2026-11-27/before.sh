#!/bin/bash
# T-700, the run that can only come out one way: flash-focus-field on the engine the device has (queue through 0135,
# where an element's blur is still Palm's lose-focus), in the three shells. Expected: the rate after the field's tap
# under its floor (4 to 6 a second), every other step passing. Waits for the round's follow-up plays (plays/p1.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
T=docs/rounds/t700-2026-11-27
while ps -eo args | grep -q '[b]attery-round.sh\|[p]lays/p1.sh'; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $T/before --clock --only flash-focus-field > $T/before.out 2>&1
tail -1 $T/before.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
