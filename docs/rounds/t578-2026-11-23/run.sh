#!/bin/bash
# T-578: the sixteen flash-video scripts in the three shells on engine 0131 and the daemon of 2026-11-23's evening
# (the pump returning at each plugin frame, the lane's copy with NEON, the lane's look at 0.8 s). Where the video
# rows stand after the day's work on the frame's way to the card (docs/rounds/t576-count-2026-11-22).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D --only flash-video-controls,flash-video-flowplayer,flash-video-h264-240,flash-video-h264-360,flash-video-h264-480,flash-video-h264-mp4,flash-video-mediaelement,flash-video-slow,flash-video-spark-240,flash-video-spark-360,flash-video-spark-480,flash-video-spark-sheep,flash-video-spark-small,flash-video-vp6-176,flash-video-vp6-272,flash-video-vp6a > $D/run.out 2>&1
tail -4 $D/finger-report.md | cut -c1-200
grep -c '\*\*pass\*\*' $D/finger-report.md; grep -c '\*\*fail\*\*' $D/finger-report.md
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
