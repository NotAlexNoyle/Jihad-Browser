#!/bin/bash
# The two Mojo failures of run.sh played again, three times each, with the clock of every step.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-22
for n in 1 2 3; do
  python3 -I tools/device/finger/finger-run.py --shells mojo --round $D/mojo-again-$n --clock \
    --only flash-video-flowplayer,flash-video-h264-mp4 2>&1 | tail -1
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
