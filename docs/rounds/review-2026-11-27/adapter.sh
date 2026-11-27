#!/bin/bash
# The review's H-007 on the device: the adapter that stays frozen when its thaw is refused and thaws at a pen down
# with the daemon told, pushed to the three shells; then the scripts in which a card goes behind and comes back, a
# tap script and the smoke subset's page scripts.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/review-2026-11-27
FR="python3 -I -B tools/device/finger/finger-run.py"
while ps -eo args | grep -q '[p]lays/p3.sh\|[t]700-2026-11-27/final.sh'; do sleep 30; done
echo "$(date '+%F %T') push begun"
build/webos-oe/push-adapter.sh enyo mochi mojo > $R/adapter-push.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $R/adapter-push.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
$FR --shells enyo,mochi,mojo --round $R/adapter --clock --only flash-two-cards,flash-two-shells,flash-background-card,flash-sound-background,flash-app-postcards,flash-input-tap,flash-input-lock,drag-and-pinch-page > $R/adapter.out 2>&1; tail -1 $R/adapter.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
