#!/bin/bash
# T-700, last: the daemon without the thaw's focus call (the review's H-012; the switch gone with it), pushed to the
# three shells; flash-two-cards and flash-focus-field again on it; Mojo's keyboard-arbitration twice more (its one
# failure in keys/: the address bar's sample taken a second after the page was ready differed from the bar read after
# the key, with no letter in the field; whether the sample met the bar still loading).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
T=docs/rounds/t700-2026-11-27
FR="python3 -I -B tools/device/finger/finger-run.py"
while ps -eo args | grep -q '[p]lays/p2.sh'; do sleep 30; done
echo "$(date '+%F %T') push begun"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $T/push2.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $T/push2.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
$FR --shells enyo,mochi,mojo --round $T/final --clock --only flash-two-cards,flash-focus-field > $T/final.out 2>&1; tail -1 $T/final.out
$FR --shells mojo --round $T/arb1 --clock --only keyboard-arbitration > $T/arb1.out 2>&1; tail -1 $T/arb1.out
$FR --shells mojo --round $T/arb2 --clock --only keyboard-arbitration > $T/arb2.out 2>&1; tail -1 $T/arb2.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
