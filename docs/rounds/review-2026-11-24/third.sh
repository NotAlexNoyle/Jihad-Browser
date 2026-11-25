#!/bin/bash
# The focus given back with the card (engine 0135, 2026-11-25 00:15): the bundle pushed whole, then flash-two-cards in
# the three shells with the second card held to 5 a second (Enyo's daemon log kept for each instance's counts), the
# background scripts (a card behind still sounds and comes back: R9, R10), Mojo's crash scripts with the blocker's
# look put off, the pan scripts with a third pinch.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-24
FR="python3 -I -B tools/device/finger/finger-run.py"
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
show() { grep -a 'FAIL\|CHECKS\|flash-rate' $1/finger-*.txt 2>/dev/null | grep -v daemon-tail | sed "s#$1/finger-##" | cut -c1-300; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
bash build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push2.log 2>&1; echo "push exit $?"; tail -2 $D/push2.log | cut -c1-200
sed -i -E 's/(on device "[^"]*") \{[0-9a-f]+.*$/\1 {the device}/' $D/push2.log
bash tools/device/close-usb-alert.sh 60 | tail -1
$FR --shells enyo --round $D/focus --clock --only flash-two-cards > $D/focus-enyo.out 2>&1; tail -1 $D/focus-enyo.out
novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a '  instance \|card frozen\|card thawed\|palm event 0x100\|gainFocus' | cut -c1-200 > $D/focus-enyo-log.txt; wc -l < $D/focus-enyo-log.txt
$FR --shells mochi,mojo --round $D/focus --merge --clock --only flash-two-cards > $D/focus-others.out 2>&1; tail -1 $D/focus-others.out
show $D/focus
$FR --shells enyo,mochi,mojo --round $D/behind --clock --only flash-sound-background,flash-background-card,flash-two-shells > $D/behind.out 2>&1; tail -1 $D/behind.out
show $D/behind
$FR --shells mojo --round $D/mojo2 --clock --only flash-crash,flash-crash-loop > $D/mojo2.out 2>&1; tail -1 $D/mojo2.out
show $D/mojo2
$FR --shells enyo,mochi,mojo --round $D/pan3 --clock --only flash-page-pan-control,flash-page-pan > $D/pan3.out 2>&1; tail -1 $D/pan3.out
show $D/pan3
python3 -I -B -c "
import json
for t in json.load(open('$D/pan3/finger-report.json'))['tests']:
    for l in t['checks']:
        if 'stream-' in l: print(t['shell'], t['id'], l[:120])"
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
