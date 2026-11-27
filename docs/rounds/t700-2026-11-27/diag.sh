#!/bin/bash
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
T=docs/rounds/t700-2026-11-27
while ps -eo args | grep -q '[p]lays/p3.sh\|[r]eview-2026-11-27/adapter.sh'; do sleep 30; done
python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $T/suite --round $T/diag --clock --only kbd-arb-diag > $T/diag.out 2>&1; tail -1 $T/diag.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
