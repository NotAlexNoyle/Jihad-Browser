#!/bin/bash
# T-580: the round's fixes in the three shells, the kernel's record of every process killed by a signal with a core
# kept throughout (teardown/signals-up.sh; a killed-by-KILL player is not in it, an abort is):
# - the daemon's components and the flashoff package to Mochi and Mojo (Enyo has them);
# - teardown/leave.test in Mochi and Mojo (Enyo's is teardown/enyo/);
# - the suite's new flash-crash in the three shells;
# - the three cycle scripts in the three shells, on fingerlib's log mark that survives the log's rotation and its
#   daemon pid that is not a just-forked child.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
build/webos-oe/push-engine-update.sh --daemon-only mochi mojo > /dev/null 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 30 $D/teardown/signals-up.sh 2>&1 | tail -2
python3 -I -B tools/device/finger/finger-run.py --shells mochi,mojo --suite $D/teardown --round $D/teardown/others --clock 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/crash --clock --only flash-crash 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/cycles2 --clock --only flash-life-cycles-tone,flash-life-cycles-instr,flash-life-cycles-game > $D/cycles2.out 2>&1
tail -1 $D/cycles2.out
bash build/webos-oe/dev-sh.sh -t 30 $D/teardown/signals-down.sh 2>&1 | tail -12 | tee $D/signals.txt
grep -a 'FAIL\|CHECKS\|resident' $D/teardown/others/finger-*.txt $D/crash/finger-*.txt $D/cycles2/finger-*.txt | sed "s#$D/##; s/finger-//; s/flash-life-cycles-//" | cut -c1-210 | head -70
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
