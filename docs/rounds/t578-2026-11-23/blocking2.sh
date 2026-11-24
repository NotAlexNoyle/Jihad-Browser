#!/bin/bash
# T-578: blocking.sh: the four rules refuse in the three shells from the cache (the page's own image was read before
# all eight rows stood: the script waits for the eighth now); the cold script did not pass the lint (a pause before a
# show-log), so the run after it began with no cache and its first page loaded before the compile was done, as the
# kit says a first page may. Again: the cache away, the cold script (it waits for the compile, then loads the page),
# then blocking-rules.test from the cache that compile wrote, in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/blocking
bash build/webos-oe/dev-sh.sh -t 60 $D/no-cache.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D --round $D/cold --with internet --only blocking-cold 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/cached2 --with internet --only blocking-rules 2>&1 | tail -1
grep -a -H 'CHECK\|WAIT\|log: ' $D/cold/finger-*-blocking-*.txt $D/cached2/finger-*-blocking-*.txt | sed "s#$D/##; s/js-console (no source):0:0 //" | cut -c1-330
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
