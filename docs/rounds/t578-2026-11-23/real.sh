#!/bin/bash
# T-578, R8's real pages: the suite's three new scripts (flash-video-real-getty, -jwplayer, -camtasia; written after
# real-look.sh's pictures) in the three shells, with the clock.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23/real
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D --with internet --clock \
  --only flash-video-real-getty,flash-video-real-jwplayer,flash-video-real-camtasia 2>&1 | tail -1
grep -a -H 'CHECK\|WAIT' $D/finger-*.txt | sed "s#$D/finger-##; s/flash-video-real-//; s/, reads [0-9]*, distinct [0-9]*,//; s/content [0-9,-]*: //; s/colours.*hash/hash/; s/rows.*//" | cut -c1-200
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
