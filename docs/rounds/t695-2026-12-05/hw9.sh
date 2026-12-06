#!/bin/bash
# T-695, hw9 (2026-12-06): which part of a page breaks its frames (suite4's frames came out half painted with either
# decoder): suite5, one part at a time (a label and a caption over the video, rounded corners, a turn of three degrees,
# a tall page scrolled, zoomed and turned), each in hardware and in software on Enyo, the kept frames compared.
# Nothing pushed (the page is the host's). Queued behind T-584's probe 87.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe87.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for f in over round rot tall; do
  for m in hw sw; do
    R=$D/hw9-$m-$f
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw9 --clock --merge --suite $D/suite5 --only $m-$f > $R.out 2>&1
    echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
    grep -hE 'CHECK FAIL' $D/hw9/finger-enyo-$m-$f.txt 2>/dev/null | cut -c1-200
  done
done
python3 -I $D/hw-page-compare.py $D/hw9 enyo
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
