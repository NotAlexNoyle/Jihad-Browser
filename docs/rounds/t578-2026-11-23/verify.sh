#!/bin/bash
# T-578: the scripts as changed after run.sh, twice in each shell with the clock of every step:
#   flash-video-mediaelement  loads its page again itself and reads the rate first, 3 s long (clock.sh: the runner's
#                             own steps took 4 to 10 s of the clip's ten before the script's first line)
#   flash-video-controls      the seek's time on the page's clock (vseekms: the press's line to the stream's
#                             Seek.Notify, 2 s or less; vseekt: the stream's time as it says so)
#   flash-video-h264-360, flash-video-spark-small, flash-video-vp6a
#                             the audio watched from the stream's first reported second, not from the fourth
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23
for n in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/fixed-$n --clock \
    --only flash-video-mediaelement,flash-video-controls,flash-video-h264-360,flash-video-spark-small,flash-video-vp6a 2>&1 | tail -1
  grep -c '\*\*pass\*\*' $D/fixed-$n/finger-report.md; grep '\*\*fail\*\*' $D/fixed-$n/finger-report.md | cut -c1-300
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
