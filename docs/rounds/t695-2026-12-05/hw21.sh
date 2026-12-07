#!/bin/bash
# T-695/T-696, hw21 (2026-12-07): flash-after-html-video again (its HTML video started by a probe and looping, the open read
# from the whole log: hw20 missed it, the Flash part passing in the three shells).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $D/hw21 --clock --only flash-after-html-video > $D/hw21-$sh.out 2>&1
  grep -a -E "^\[$sh\].*: (pass|fail)" $D/hw21-$sh.out | sed 's/ — .*//' | cut -c1-100
  grep -h 'CHECK FAIL' $D/hw21/finger-$sh-*.txt 2>/dev/null | cut -c1-170 | head -6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
