#!/bin/bash
# T-578: update4.sh: an update beside the clip no longer shows in the movie (its longest wait between reports 1.17 and
# 1.16 s, as with no update), and blocking2.sh: the compile with no cache blocks as it should but takes 46 s and the
# cache after it 27 s, where both were some 12 s: in a daemon with nothing else to do one slice of 12 ms runs each
# 100 ms tick. Now a slice in a quiet daemon is 250 ms (beside work it stays 12), the tables' indexes are built on
# the texts as their files are written off the thread, and the lists are installed before the files' ends are waited
# for. Pushed to the three shells; the compile with no cache in Mojo, the rules from the cache it wrote in the three
# shells, and the update beside the clip in Mojo twice (the script waits for the blocker's own last line now: its
# wait for "video t=13" took the clip's thirteenth second for its hundred and thirtieth in five runs of ten).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/update/push5.log 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 60 $D/blocking/no-cache.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/blocking --round $D/blocking/cold2 --with internet --only blocking-cold 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/blocking/cached3 --with internet --only blocking-rules 2>&1 | tail -1
grep -a -H 'CHECK\|WAIT\|log: ' $D/blocking/cold2/finger-*.txt $D/blocking/cached3/finger-*.txt | sed "s#$D/blocking/##; s/js-console (no source):0:0 //" | grep -v 'excepted generic\|hiding on\|WAIT ok 1[4-7]-line\|WAIT ok 13-launch\|WAIT ok .*-line: .*blocked' | cut -c1-330
for r in mojo-11 mojo-12; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/update --round $D/update/$r --clock --only update-diag 2>&1 | tail -1
  grep -a 'vreportgap\|log: .*blocker: \|log: .*stall [0-9]\|CHECK FAIL' $D/update/$r/finger-*-update-diag.txt | sed 's/.*js-console (no source):0:0 //' | grep -v 'excepted generic\|hiding on\|update: EasyList' | cut -c1-330
  grep -a 'log: .*long tick' $D/update/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
