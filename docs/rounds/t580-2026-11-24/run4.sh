#!/bin/bash
# T-580: two cards with movies (one shell, two shells), the largest titles, and a look at the card closed under the
# player's dialog. The daemon here logs a card's freeze and thaw and takes `inject target first`.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
$FR --shells enyo,mochi,mojo --suite $D/two --round $D/two/round --clock --only flash-two-cards > $D/two/round.out 2>&1; tail -1 $D/two/round.out
$FR --shells enyo,mochi,mojo --suite $D/two --round $D/two/shells --clock --only flash-two-shells > $D/two/shells.out 2>&1; tail -1 $D/two/shells.out
$FR --shells enyo,mochi,mojo --suite $D/largest --round $D/largest/round --clock > $D/largest/round.out 2>&1; tail -1 $D/largest/round.out
$FR --shells enyo --suite $D/dialog-look --round $D/dialog-look/enyo --clock > $D/dialog-look/enyo.out 2>&1; tail -1 $D/dialog-look/enyo.out
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'dialog\|InstantiatePlugin\|connect [0-9]\|plugin-crashed\|jihad-flash\|NPP_Destroy\|destroy' | cut -c1-200 | tail -60 > $D/dialog-look/enyo-daemon.txt
grep -a 'FAIL\|CHECKS\|memory-left\|rss-within' $D/two/round/finger-*.txt $D/two/shells/finger-*.txt $D/largest/round/finger-*.txt $D/dialog-look/enyo/finger-*.txt | sed "s#$D/##; s/finger-//" | cut -c1-330
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
