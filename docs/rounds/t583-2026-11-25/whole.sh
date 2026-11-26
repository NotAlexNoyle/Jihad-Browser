#!/bin/bash
# The whole corpus again from the one command, the three shells (cavekit-flash.md R12, T-583), after two changes that
# every title's minute has to be read under: a title's saved data is removed before it (game-round.py), and
# learn-to-fly-3 has a play. The device was restarted first (37 hours up under novacom). A short script in each shell
# goes before the long run: a chain that does not work after the restart stops here, not fifteen hours later.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "battery (before): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"; date
$FR --shells enyo,mochi,mojo --round $D/first --clock --only flash-input-tap,flash-title-crimson-room > $D/first.out 2>&1; tail -1 $D/first.out
if ! tail -1 $D/first.out | grep -q ' 0 failed'; then echo "the short scripts failed: the long run is not started"; grep -h 'CHECK FAIL\|WAIT FAIL' $D/first/finger-*.txt | cut -c1-200; exit 1; fi
$FR --shells enyo,mochi,mojo --round $D/whole --clock --with internet --match 'flash-title-*,flash-app-*,flash-video-*' > $D/whole.out 2>&1; tail -1 $D/whole.out
date; echo "battery (after): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B -c "
import json, collections
r=json.load(open('$D/whole/finger-report.json')); c=collections.Counter((t['shell'], t['verdict']) for t in r['tests'])
print(sorted(c.items()))
for t in r['tests']:
    if t['verdict'] not in ('pass',): print(t['shell'], t['id'], t['verdict'], '|', ' / '.join(l[11:90] for l in t['checks'] if l.startswith('CHECK FAIL'))[:260])"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
