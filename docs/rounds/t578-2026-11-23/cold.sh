#!/bin/bash
# T-578: the compile with no cache, its own figures. update6.sh's cold script waited for a line that had come before
# its first step (the compile is done within the page's load now). So: the cache's meta.json away, the suite's
# blocking-rules.test in Mojo (its page loaded after the lists are in place), and the blocker's lines read from the
# daemon's log of that run afterwards (blocking/cold4-daemon.txt).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/blocking
bash build/webos-oe/dev-sh.sh -t 60 $D/no-cache.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/cold4 --with internet --only blocking-rules 2>&1 | tail -1
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a 'blocker: \|tick: ' | sed 's/.*js-console (no source):0:0 //' | cut -c1-400 > $D/cold4-daemon.txt
grep -a 'compiled\|the compile\|after the compile\|cache' $D/cold4-daemon.txt | cut -c1-330
grep -a 'CHECK\|WAIT' $D/cold4/finger-mojo-blocking-rules.txt | cut -c1-200
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
