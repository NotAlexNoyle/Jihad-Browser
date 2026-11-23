#!/bin/bash
# The two scripts with their readings moved clear of the clip's end, twice in each shell, with the clock.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-22
for n in 1 2; do
  python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/fixed-$n --clock \
    --only flash-video-flowplayer,flash-video-h264-mp4 2>&1 | tail -1
done
