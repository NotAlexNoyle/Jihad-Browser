#!/bin/bash
# T-701: bar-focus-diag on Mojo, three times. Last in the queue.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t701-2026-11-27
until grep -q '^exit' docs/rounds/t706-2026-11-27/levers.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
for k in 1 2 3; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/suite --round $D/run$k --clock --only bar-focus-diag > $D/run$k.out 2>&1
  grep -h "CHECK" $D/run$k/finger-mojo-bar-focus-diag.txt 2>/dev/null | cut -c1-200
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
