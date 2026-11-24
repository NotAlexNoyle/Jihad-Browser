#!/bin/bash
# T-578: the content blocker after its update's work went into slices (update4.sh): does it still block, from the
# cache as it stands (the suite's new blocking-rules.test, three shells), from a compile with no cache (Mojo, its
# meta.json taken away: blocking/blocking-cold.test, with the compile's own figures), and from the cache that compile
# wrote (blocking-rules.test in Mojo once more).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/blocking
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/cached --with internet --only blocking-rules 2>&1 | tail -1
bash build/webos-oe/dev-sh.sh -t 60 $D/no-cache.sh 2>&1 | tail -12
python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D --round $D/cold --with internet --only blocking-cold 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/after-cold --with internet --only blocking-rules 2>&1 | tail -1
grep -a -H 'CHECK\|WAIT\|log: ' $D/*/finger-*-blocking-*.txt | sed "s#$D/##; s/js-console (no source):0:0 //" | cut -c1-300
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
