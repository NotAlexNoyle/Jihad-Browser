#!/bin/bash
# T-580: the daemon that ends the player's runaway script when nobody can answer its question; the second card opened
# by the shell's new-card button; the two-shells script with its two taps in the card view; the largest titles again.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
S=/tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/432ebdfd-41a2-4cee-9727-e7c0fd36d262/scratchpad
FR="python3 -I -B tools/device/finger/finger-run.py"
bash build/webos-oe/in-container.sh --arm build/webos-oe/build-daemon-arm.sh > $S/daemon-build.log 2>&1; echo "daemon rc $?"
build/webos-oe/make-device-bundle.sh > $S/bundle.log 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $S/push.log 2>&1; echo "push rc $?"
$FR --shells enyo --suite $D/dialog-look --round $D/dialog-look/enyo2 --clock > $D/dialog-look/enyo2.out 2>&1; tail -1 $D/dialog-look/enyo2.out
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'dialog\|InstantiatePlugin\|connect [0-9]\|plugin-crashed\|jihad-flash\|hang watchdog' | cut -c1-200 | tail -40 > $D/dialog-look/enyo2-daemon.txt
$FR --shells enyo,mochi,mojo --suite $D/two --round $D/two/round2 --clock --only flash-two-cards > $D/two/round2.out 2>&1; tail -1 $D/two/round2.out
$FR --shells enyo,mochi,mojo --suite $D/two --round $D/two/shells2 --clock --only flash-two-shells > $D/two/shells2.out 2>&1; tail -1 $D/two/shells2.out
$FR --shells enyo,mojo --suite $D/largest --round $D/largest/round2 --clock > $D/largest/round2.out 2>&1; tail -1 $D/largest/round2.out
grep -a 'FAIL\|CHECKS' $D/dialog-look/enyo2/finger-*look.txt $D/two/round2/finger-*.txt $D/two/shells2/finger-*.txt $D/largest/round2/finger-*.txt | sed "s#$D/##; s/finger-//" | cut -c1-330
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
