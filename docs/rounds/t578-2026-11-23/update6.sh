#!/bin/bash
# T-578: update5.sh: with a slice's length told by the slices' own spacing (250 ms when the last one ended 60 ms
# before) the compile with no cache came to 10.8 s and its cache to 7.2 s, but beside the clip the long slices
# came too (the lane's ticks end at each frame of the player's, and a slice waits its turn): the movie's longest wait
# 1.6 and 2.2 s where update4.sh's short slices left 1.16. Now the daemon says when its tick goes quiet and when it
# takes up work again ("jihad-daemon-quiet", Main.cpp and EngineHost), and the blocker's slices are 250 ms or 12 ms
# by that. The daemon rebuilt and pushed to the three shells; update5.sh's runs again.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/update/push6.log 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 60 $D/blocking/no-cache.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/blocking --round $D/blocking/cold3 --with internet --only blocking-cold 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/blocking/cached4 --with internet --only blocking-rules 2>&1 | tail -1
grep -a -H 'CHECK\|WAIT\|log: ' $D/blocking/cold3/finger-*.txt $D/blocking/cached4/finger-*.txt | sed "s#$D/blocking/##; s/js-console (no source):0:0 //" | grep -v 'excepted generic\|hiding on\|WAIT ok 1[4-7]-line\|WAIT ok 13-launch\|WAIT ok .*-line: .*blocked' | cut -c1-330
for r in mojo-13 mojo-14; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/update --round $D/update/$r --clock --only update-diag 2>&1 | tail -1
  grep -a 'vreportgap\|log: .*blocker: \|log: .*stall [0-9]\|CHECK FAIL' $D/update/$r/finger-*-update-diag.txt | sed 's/.*js-console (no source):0:0 //' | grep -v 'excepted generic\|hiding on\|update: EasyList' | cut -c1-330
  grep -a 'log: .*long tick' $D/update/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
