#!/bin/bash
# T-580: the round's scripts from the suite in the three shells on the daemon of run5 (the runaway script ended, a
# card's freeze and thaw logged, `inject target first`) with the tap on a stopped movie's box: flash-crash,
# flash-two-cards, flash-two-shells, flash-largest-title, flash-dialog-card-closed, then the three cycle scripts
# (a failed `launch` now prints the daemon's last lines).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
$FR --shells enyo,mochi,mojo --round $D/final --clock --only flash-crash,flash-two-cards,flash-two-shells,flash-largest-title,flash-dialog-card-closed > $D/final.out 2>&1; tail -1 $D/final.out
grep -a 'FAIL\|CHECKS' $D/final/finger-*.txt | grep -v daemon-tail | sed "s#$D/final/finger-##" | cut -c1-300
$FR --shells enyo,mochi,mojo --round $D/final-cycles --clock --only flash-life-cycles-tone,flash-life-cycles-instr,flash-life-cycles-game > $D/final-cycles.out 2>&1; tail -1 $D/final-cycles.out
grep -a 'FAIL\|CHECKS\|rss-within' $D/final-cycles/finger-*.txt | grep -v daemon-tail | sed "s#$D/final-cycles/finger-##" | cut -c1-300
grep -a -A18 'no load done' $D/final-cycles/finger-*.txt | grep -v daemon-tail | cut -c1-260 | head -80
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
