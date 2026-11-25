#!/bin/bash
# The corpus from one command, the three shells (cavekit-flash.md R13, T-582): the 37 games (53 scripts with the
# hardware-keyboard minutes), the apps, the videos. Some 12 hours. The battery is read first and last.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t582-2026-11-25
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "battery (before): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"; date
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/whole --clock --with internet --match 'flash-title-*,flash-app-*,flash-video-*' > $D/whole.out 2>&1; tail -1 $D/whole.out
date; echo "battery (after): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B -c "
import json, collections
r=json.load(open('$D/whole/finger-report.json')); c=collections.Counter((t['shell'], t['verdict']) for t in r['tests'])
print(sorted(c.items()))
for t in r['tests']:
    if t['verdict'] not in ('pass',): print(t['shell'], t['id'], t['verdict'], '|', ' / '.join(l[11:90] for l in t['checks'] if l.startswith('CHECK FAIL'))[:260])"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
