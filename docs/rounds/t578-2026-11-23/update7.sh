#!/bin/bash
# T-578: update6.sh and cold.sh: with the daemon's own word for its pace the update beside the clip leaves the movie
# alone again (longest wait 1.28 and 1.18 s) and in a quiet daemon takes 8.1 to 8.3 s for the compile and 5.5 to
# 6.9 s for the cache; the compile with no cache, beside its first page's load, 15.5 s (the kit: under 10). Now the
# pace has three words (quiet, work, plugin) and a first start's compile takes slices of 40 ms beside work that is
# no plugin's. The daemon rebuilt and pushed to the three shells: the compile with no cache in Mojo with its figures
# from the daemon's log (blocking/cold5*), the rules from that cache in the three shells, the update beside the
# clip in Mojo twice.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/update/push7.log 2>&1; echo "push rc $?"
bash build/webos-oe/dev-sh.sh -t 60 $D/blocking/no-cache.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/blocking/cold5 --with internet --only blocking-rules 2>&1 | tail -1
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a 'blocker: \|tick: ' | sed 's/.*js-console (no source):0:0 //' | cut -c1-400 > $D/blocking/cold5-daemon.txt
grep -a 'the compile\|after the compile' $D/blocking/cold5-daemon.txt | cut -c1-330
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/blocking/cached5 --with internet --only blocking-rules 2>&1 | tail -1
grep -a -H 'CHECKS' $D/blocking/cold5/finger-*.txt $D/blocking/cached5/finger-*.txt | sed "s#$D/blocking/##"
for r in mojo-15 mojo-16; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D/update --round $D/update/$r --clock --only update-diag 2>&1 | tail -1
  grep -a 'vreportgap\|log: .*blocker: \|log: .*stall [0-9]\|CHECK FAIL' $D/update/$r/finger-*-update-diag.txt | sed 's/.*js-console (no source):0:0 //' | grep -v 'excepted generic\|hiding on\|update: EasyList\|received' | sort -u | cut -c1-330
  grep -a 'log: .*long tick' $D/update/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
