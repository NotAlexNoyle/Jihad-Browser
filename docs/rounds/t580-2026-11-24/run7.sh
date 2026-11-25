#!/bin/bash
# T-580, what the battery's end left (2026-11-24): Mojo's two readings, then the twenty cycles in the three shells.
# The battery is read first and between the parts (tools/device/battery.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
# The finger library and the runner were changed on the host while the device charged (two reviews' fixes: the log's
# rotation, the kills' count, the marks) and have not run since: one short script first, and no long run on a library
# that does not pass it.
$FR --shells enyo --round $D/final-lib --only flash-input-tap > $D/final-lib.out 2>&1; tail -1 $D/final-lib.out
grep -a 'FAIL\|CHECKS' $D/final-lib/finger-enyo-flash-input-tap.txt | cut -c1-200
grep -aq 'CHECKS [0-9]* FAILS 0' $D/final-lib/finger-enyo-flash-input-tap.txt || { echo "STOPPED: the library's own script did not pass; nothing long was run"; bash tools/device/close-usb-alert.sh 60 | tail -1; exit 1; }
$FR --shells mojo --round $D/final-mojo --clock --only flash-crash,flash-dialog-card-closed > $D/final-mojo.out 2>&1; tail -1 $D/final-mojo.out
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a 'dialog\|runaway\|jihad-flash\|blocklist\|lists\|hang watchdog' | cut -c1-200 | tail -60 > $D/final-mojo-daemon.txt
grep -a 'FAIL\|CHECKS\|rss-within' $D/final-mojo/finger-*.txt | grep -v daemon-tail | sed "s#$D/final-mojo/finger-##" | cut -c1-300
batt "after Mojo's two"
$FR --shells enyo,mochi,mojo --round $D/final-cycles2 --clock --only flash-life-cycles-tone,flash-life-cycles-instr,flash-life-cycles-game > $D/final-cycles2.out 2>&1; tail -1 $D/final-cycles2.out
grep -a 'FAIL\|CHECKS\|rss-within' $D/final-cycles2/finger-*.txt | grep -v daemon-tail | sed "s#$D/final-cycles2/finger-##" | cut -c1-300
grep -a -A18 'no load done' $D/final-cycles2/finger-*.txt | grep -v daemon-tail | cut -c1-260 | head -80
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
