#!/bin/bash
# T-578: mojo-end2.sh named the event that stopped Mojo's movie: the content blocker's list update (Mojo's lists are
# older than four days; Enyo's and Mochi's are not), whose last step was one event of 5.5 to 7 s and whose compile went
# in slices of 200 to 600 ms. jihadContentBlocker.js now compiles in slices of 12 ms, writes the cache a file an event
# and builds each index in slices. The components pushed to the three shells; update/update-diag.test (the update
# brought to 25 s after the daemon's start, beside the 151 s clip): Mojo twice, Enyo once.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/update
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push.log 2>&1; echo "push rc $?"
for r in mojo-1 mojo-2 enyo-1; do
  python3 -I -B tools/device/finger/finger-run.py --shells ${r%-*} --suite $D --round $D/$r --clock --only update-diag 2>&1 | tail -1
  grep -a 'vreportgap\|log: .*blocker: \(update\|compiled\|after the compile\|cache\)' $D/$r/finger-*-update-diag.txt | cut -c1-420
  grep -a 'log: .*long tick' $D/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
