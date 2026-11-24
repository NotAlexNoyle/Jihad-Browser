#!/bin/bash
# T-578: after verify.sh. flash-video-controls with the seek's time read at the stream's first report at the target
# (the Seek.Notify of verify.sh's form still carried the time before the seek) on the test page asked for afresh
# (?v=2: Enyo and Mojo had the page of before in their caches), and flash-video-vp6a again (two of verify.sh's six
# runs under its bar). Twice in each shell with the clock.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23
for n in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/fixed2-$n --clock \
    --only flash-video-controls,flash-video-vp6a 2>&1 | tail -1
  grep -c '\*\*pass\*\*' $D/fixed2-$n/finger-report.md; grep '\*\*fail\*\*' $D/fixed2-$n/finger-report.md | cut -c1-300
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
