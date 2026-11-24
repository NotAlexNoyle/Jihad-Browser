#!/bin/bash
# T-580: run.sh's three scripts ran to their ends in Enyo, every cycle's checks passing, and failed on one line each:
# the memory's reading read nothing (fingerlib's pattern wanted spaces after "VmRSS:", the kernel writes a tab).
# That fixed: first a look at a card whose player is killed (crash-look/), then the three cycle scripts in the three
# shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t580-2026-11-24
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/crash-look --round $D/crash-look/enyo --clock 2>&1 | tail -1
grep -a 'CHECK\|probe\|plugin-container sent\|rss\|PROBE' $D/crash-look/enyo/finger-enyo-look-crash.txt | cut -c1-230
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/cycles --clock --only flash-life-cycles-tone,flash-life-cycles-instr,flash-life-cycles-game > $D/cycles.out 2>&1
tail -1 $D/cycles.out
grep -a 'FAIL\|CHECKS\|rss\|resident' $D/cycles/finger-*-flash-life-cycles-*.txt | sed "s#$D/cycles/finger-##; s/flash-life-cycles-//" | cut -c1-230 | head -60
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
