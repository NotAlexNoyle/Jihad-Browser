#!/bin/bash
# T-700 after: the bundle of 2026-11-27 10:25 (engine 0136: an element's blur tells a movie nothing; the daemon with
# the JIHAD_THAW_FOCUS switch; the blocker's log line fixes) pushed to the three shells, then:
#   after     flash-focus-field (before: 6.6 to 6.8 a second after the field's tap in the three shells, floor 12)
#   keys      the scripts a movie's focus and keys were proven with, and the two cards
#   nofocus   flash-two-cards with the thaw telling no movie it has the focus (the review's H-012)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
T=docs/rounds/t700-2026-11-27
FR="python3 -I -B tools/device/finger/finger-run.py"
echo "$(date '+%F %T') push begun"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $T/push.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $T/push.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
$FR --shells enyo,mochi,mojo --round $T/after --clock --only flash-focus-field > $T/after.out 2>&1; tail -1 $T/after.out
$FR --shells enyo,mochi,mojo --round $T/keys --clock --only flash-two-cards,flash-input-keys,flash-input-keyhold,flash-input-kernel,keyboard-arbitration,flash-input-tap,flash-input-lock > $T/keys.out 2>&1; tail -1 $T/keys.out
$FR --shells enyo,mochi,mojo --suite $T/suite --round $T/nofocus --clock --only flash-two-cards-nofocus > $T/nofocus.out 2>&1; tail -1 $T/nofocus.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
