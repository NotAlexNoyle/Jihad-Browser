#!/bin/bash
# T-714, m1 (2026-12-06): the email and phone links' hold menus on the device for the first time (T-707..T-710, pushed
# by t695's hw13): the ten email-menu-* and phone-menu-* scripts in the three shells; the menus' frames kept. Queued
# behind hw13.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t714-2026-12-06
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw13.log 2>/dev/null; do sleep 20; done
grep -q 'card JS mojo: exit 0' docs/rounds/t695-2026-12-05/hw13.log || { echo "hw13 did not push the shells: not run"; echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/m1 --clock --match 'email-menu-*,phone-menu-*' > $D/m1.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/m1.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/m1/finger-*.txt 2>/dev/null | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
