#!/bin/bash
# T-578: is the plugin lane open while a Flash video plays on the instrumented page? (the lead of 2026-11-21: the page
# writes its report lines four times a second, each a change of the page's outside the movie.) One clip a run, the
# suite's own script, the lane's reading of the daemon's log around it: <shell>-<test>-lane.txt.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-lane-2026-11-22
for sh in ${SHELLS:-enyo}; do for t in ${TESTS:-flash-video-h264-360 flash-video-spark-360 flash-video-flowplayer}; do
  echo "== $(date) $sh $t"
  python3 -I tools/device/finger/finger-run.py --shells $sh --only $t --round $D/${TAG:-r}-$sh-$t 2>&1 | tail -4
  bash build/webos-oe/dev-sh.sh -t 60 $D/lane.sh $sh > $D/${TAG:-r}-$sh-$t-lane.txt 2>&1
  head -1 $D/${TAG:-r}-$sh-$t-lane.txt
done; done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
