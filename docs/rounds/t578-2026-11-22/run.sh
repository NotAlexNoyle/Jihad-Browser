#!/bin/bash
# T-578 on the daemon whose plugin lane opens again at once after a change of the page's
# (docs/rounds/t578-lane-2026-11-22): four games in Enyo first (nothing lost where the page stands still), then the
# suite's sixteen flash-video-* scripts in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-22
echo "== $(date) games, enyo"
python3 -I tools/device/finger/flash/game-round.py enyo $D --only raft-wars,helicopter,age-of-war,desktop-tower-defense
echo "== $(date) videos"
python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D \
  --only flash-video-controls,flash-video-flowplayer,flash-video-h264-240,flash-video-h264-360,flash-video-h264-480,flash-video-h264-mp4,flash-video-mediaelement,flash-video-slow,flash-video-spark-240,flash-video-spark-360,flash-video-spark-480,flash-video-spark-sheep,flash-video-spark-small,flash-video-vp6-176,flash-video-vp6-272,flash-video-vp6a 2>&1 | tail -3
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
