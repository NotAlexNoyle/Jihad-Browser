#!/bin/bash
# After the plays were written again (2026-11-27) and the finger library's review fixes: first the short scripts on
# the changed library and adapter (the turned card, a wait quiet, the bar's comparison), then the five titles whose
# play changed, in the three shells, into their own round (their stored baseline is of the old plays' minutes).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
echo "$(date '+%F %T') begun: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
$FR --shells enyo,mochi,mojo --round $D/lib --clock --only keyboard-arbitration,flash-page-rotate,flash-clipboard-out > $D/lib.out 2>&1; tail -1 $D/lib.out
$FR --shells enyo,mochi,mojo --round $D/rerun-a --clock --only flash-title-papas-burgeria,flash-title-gemcraft,flash-title-achievement-unlocked,flash-title-achievement-unlocked-hw,flash-title-paper-airplane > $D/rerun-a.out 2>&1; tail -1 $D/rerun-a.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
