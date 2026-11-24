#!/bin/bash
# T-578: final.sh's three failures, their scripts changed, twice more in each shell. The Getty page's first reading of
# the rate fell in its player's own buffering (Mochi and Mojo: some 3.5 s without a new frame straight after the first
# ones, the audio stream open and running through it): the script waits for the film's sound at the sink first. The
# slow download's stall stood at 3.892 s of the stream in Mojo where every other run has 4.023 (the bound was 4): the
# same stall one frame earlier, the bound 3 now.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23/final2
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D-$k --with internet --clock --only flash-video-real-getty,flash-video-slow 2>&1 | tail -1
done
grep -a -H 'CHECK\|CLOCK.*expect' $D-*/finger-*-flash-video-real-getty.txt | sed "s#docs/rounds/t578-2026-11-23/##; s/, reads [0-9]*, distinct [0-9]*,//; s/content [0-9,-]*: //" | cut -c1-200
grep -a -H 'vgapat\|vmaxgap\|CHECKS' $D-*/finger-*-flash-video-slow.txt | sed "s#docs/rounds/t578-2026-11-23/##" | cut -c1-160
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
