#!/bin/bash
# The seven failures of the whole-corpus round (whole/, 2026-11-25), each played twice more in its own shell, to tell a
# minute's own spread from a change: a title's "reacted" one window short of twelve (achievement-unlocked on Enyo and
# Mojo, paper-airplane on Mochi and Mojo, super-mario-flash on Mochi), the keys that never reached fancy-pants-1 on
# Mochi, and learn-to-fly-3's card gone on Mojo.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t582-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "battery (before): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"; date
for n in 1 2; do
  $FR --shells enyo --round $D/rerun$n --clock --with internet --only flash-title-achievement-unlocked > $D/rerun$n-enyo.out 2>&1; tail -1 $D/rerun$n-enyo.out
  $FR --shells mochi --round $D/rerun$n --merge --clock --with internet --only flash-title-fancy-pants-1,flash-title-paper-airplane,flash-title-super-mario-flash > $D/rerun$n-mochi.out 2>&1; tail -1 $D/rerun$n-mochi.out
  $FR --shells mojo --round $D/rerun$n --merge --clock --with internet --only flash-title-achievement-unlocked,flash-title-learn-to-fly-3,flash-title-paper-airplane > $D/rerun$n-mojo.out 2>&1; tail -1 $D/rerun$n-mojo.out
done
date; echo "battery (after): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B -c "
import json
for n in (1,2):
    r=json.load(open('$D/rerun%d/finger-report.json'%n))
    for t in r['tests']: print(n, t['shell'], t['id'], t['verdict'], '|', ' / '.join(l[11:100] for l in t['checks'] if l.startswith('CHECK FAIL'))[:240])"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
