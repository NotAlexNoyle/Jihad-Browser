#!/bin/bash
# The two passes' fixes on the device, and the first runs of what was written while it charged (2026-11-24). After
# T-580's last run (docs/rounds/t580-2026-11-24/run7.sh), which read the build that was on the device before this.
#   1. the battery; the bundle of 13:35 or newer pushed whole to the three shells (engine 0132-0134, the daemon, the guard)
#   2. the guard and the pen in the three shells: flash-crash (the hold by its timer, a finger's tap still starts the
#      movie), flash-crash-loop (R10's new criterion), flash-input-tap and flash-input-lock (0133), flash-two-shells and
#      flash-largest-title (their pauses were milliseconds)
#   3. Enyo alone, first runs, to be read and corrected before the other shells spend the battery on them: flash-two-cards
#      (0132's lines of each instance: the daemon's log kept), the six flash-page-*, flash-sound-read, one corpus game
# The frames under each round's kept/ are looked at before any number is believed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
show() { grep -a 'FAIL\|CHECKS\|STREAM\|SOUND' $1/finger-*.txt 2>/dev/null | grep -v daemon-tail | sed "s#$1/finger-##" | cut -c1-320; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
bash build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push.log 2>&1; echo "push exit $?"; tail -3 $D/push.log | cut -c1-200
sed -i -E 's/(on device "[^"]*") \{[0-9a-f]+.*$/\1 {the device}/' $D/push.log
bash tools/device/close-usb-alert.sh 60 | tail -1
$FR --shells enyo,mochi,mojo --round $D/guard --clock --only flash-crash,flash-crash-loop,flash-input-tap,flash-input-lock,flash-two-shells,flash-largest-title > $D/guard.out 2>&1; tail -1 $D/guard.out
show $D/guard
# Mojo's flash-crash read 43 and 56 MB over its mark twice (run6, run7), Enyo's and Mochi's under 30: its own run, the
# daemon's log kept whole for what grew (the blocker's lists, the memory's own lines)
$FR --shells mojo --round $D/mojo-crash --clock --only flash-crash > $D/mojo-crash.out 2>&1; tail -1 $D/mojo-crash.out
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a -i 'blocker\|blocklist\|lists\|compile\|purge\|memory\|rss\|jihad-flash\|load done' | cut -c1-220 > $D/mojo-crash-daemon.txt; wc -l < $D/mojo-crash-daemon.txt
show $D/mojo-crash
batt "after the guard's round"
$FR --shells enyo --round $D/first --clock --only flash-two-cards > $D/first-two.out 2>&1; tail -1 $D/first-two.out
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'palm draw:\|  instance \|card frozen\|card thawed\|host-driven\|show req' | cut -c1-260 > $D/first-two-instances.txt; wc -l < $D/first-two-instances.txt
$FR --shells enyo --round $D/first --merge --clock --only flash-page-pan-control,flash-page-pan,flash-page-zoom,flash-page-rotate,flash-page-verify,flash-page-stack,flash-sound-read,flash-title-crimson-room > $D/first.out 2>&1; tail -1 $D/first.out
show $D/first
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
