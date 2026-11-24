#!/bin/bash
# T-578: update.sh's runs saw no update: the look at 25 s fell within 20 s of the page's start (the blocker puts an
# update off then, by a minute or more) and the script had read before it came. The look at 50 s and the reading at
# 130 s of the clip: Mojo twice, Enyo once (its lists are current: a look and no compile).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/update
for r in mojo-3 mojo-4 enyo-2; do
  python3 -I -B tools/device/finger/finger-run.py --shells ${r%-*} --suite $D --round $D/$r --clock --only update-diag 2>&1 | tail -1
  grep -a 'vreportgap\|log: .*blocker: ' $D/$r/finger-*-update-diag.txt | cut -c1-420
  grep -a 'log: .*long tick' $D/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
