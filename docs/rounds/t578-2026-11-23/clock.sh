#!/bin/bash
# T-578: run.sh's one failure (Mochi, flash-video-mediaelement: the rate's reading found the clip's last frame). The
# script as it stood, once in each shell with the clock of every step: where the ten seconds of the clip go.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/clock --clock \
  --only flash-video-mediaelement 2>&1 | tail -1
grep -a 'CLOCK\|flash-rate' $D/clock/finger-*-flash-video-mediaelement.txt | cut -c1-230
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
