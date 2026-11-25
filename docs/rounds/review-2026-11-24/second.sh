#!/bin/bash
# After verify.sh's first runs (2026-11-24, 23:30): the corrected pan scripts on Enyo; Mojo's crash loop again with the
# daemon's log kept (its memory read 73 MB over the mark: the blocker's lists updated in the run?); two cards on Enyo
# with the daemon's whole log (when does the second movie stop invalidating itself: at the first movie's tap?); then
# what passed on Enyo in the other two shells, and the largest titles again where a still page failed a wait.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
show() { grep -a 'FAIL\|CHECKS' $1/finger-*.txt 2>/dev/null | grep -v daemon-tail | sed "s#$1/finger-##" | cut -c1-320; python3 -I -B -c "
import json,sys
for t in json.load(open('$1/finger-report.json'))['tests']:
    for l in t['checks']:
        if l.startswith(('STREAM','SOUND')) or 'stream-' in l or 'sound-' in l: print(t['shell'], t['id'], l[:330])"; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
$FR --shells enyo --round $D/pan2 --clock --only flash-page-pan-control,flash-page-pan > $D/pan2.out 2>&1; tail -1 $D/pan2.out
show $D/pan2
$FR --shells mojo --round $D/mojo-loop --clock --only flash-crash-loop > $D/mojo-loop.out 2>&1; tail -1 $D/mojo-loop.out
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a -i 'blocker\|purge\|memory\|jihad-flash\|load done' | cut -c1-220 > $D/mojo-loop-daemon.txt; wc -l < $D/mojo-loop-daemon.txt
show $D/mojo-loop
$FR --shells enyo --round $D/two2 --clock --only flash-two-cards > $D/two2.out 2>&1; tail -1 $D/two2.out
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'palm draw:\|  instance \|card frozen\|card thawed\|palm event\|pen \|inject \|NetStream\|flash audio\|audio' | cut -c1-200 > $D/two2-log.txt; wc -l < $D/two2-log.txt
batt "after the three"
$FR --shells mochi,mojo --round $D/others --clock --only flash-page-pan-control,flash-page-pan,flash-page-zoom,flash-page-rotate,flash-page-verify,flash-page-stack,flash-sound-read > $D/others.out 2>&1; tail -1 $D/others.out
show $D/others
$FR --shells enyo,mojo --round $D/largest2 --clock --only flash-largest-title > $D/largest2.out 2>&1; tail -1 $D/largest2.out
show $D/largest2
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
