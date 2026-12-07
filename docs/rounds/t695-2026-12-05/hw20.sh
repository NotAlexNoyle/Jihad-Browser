#!/bin/bash
# T-695/T-696, hw20 (2026-12-07): flash-after-html-video in Enyo, Mochi and Mojo (R1: "Flash video in another card plays
# after": an HTML video on the hardware decoder paused, the decoder given back, then a Flash H.264 video in a second card).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $D/hw20 --clock --only flash-after-html-video > $D/hw20-$sh.out 2>&1
  grep -a -E "^\[$sh\].*: (pass|fail)" $D/hw20-$sh.out | sed 's/ — .*//' | cut -c1-100
  grep -h 'CHECK FAIL' $D/hw20/finger-$sh-*.txt 2>/dev/null | cut -c1-170 | head -6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
