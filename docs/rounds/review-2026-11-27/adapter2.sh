#!/bin/bash
# The afternoon review's J-016 on the device: the adapter that thaws a touched frozen card through the manager (the
# card in front before frozen), pushed to the three shells; the card scripts again, and Mojo's keyboard-arbitration
# with its settle (J-020). After the T-687 run.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/review-2026-11-27
until grep -q '^exit' docs/rounds/t687-2026-11-27/run.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') push begun"
build/webos-oe/push-adapter.sh enyo mochi mojo > $R/adapter2-push.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $R/adapter2-push.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $R/adapter2 --clock --only flash-two-cards,flash-two-shells,flash-background-card,flash-input-tap,keyboard-arbitration > $R/adapter2.out 2>&1; tail -1 $R/adapter2.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
