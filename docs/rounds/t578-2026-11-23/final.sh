#!/bin/bash
# T-578: the suite's video scripts as the round leaves them, all nineteen in the three shells: the sixteen of run.sh
# (the rate read first and inside its clip, the audio watched from the first second, the seek's time, the bars of
# five stock runs, MediaElement's own load) and the three real pages (Getty's waits for its sound before the rate,
# Camtasia's tap on its start button). On the daemon and the blocker of update7.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23/final
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D --with internet --clock --only flash-video-controls,flash-video-flowplayer,flash-video-h264-240,flash-video-h264-360,flash-video-h264-480,flash-video-h264-mp4,flash-video-mediaelement,flash-video-slow,flash-video-spark-240,flash-video-spark-360,flash-video-spark-480,flash-video-spark-sheep,flash-video-spark-small,flash-video-vp6-176,flash-video-vp6-272,flash-video-vp6a,flash-video-real-getty,flash-video-real-jwplayer,flash-video-real-camtasia > $D.out 2>&1
tail -1 $D.out
grep -c '\*\*pass\*\*' $D/finger-report.md; grep '\*\*fail\*\*' $D/finger-report.md | cut -c1-330
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
