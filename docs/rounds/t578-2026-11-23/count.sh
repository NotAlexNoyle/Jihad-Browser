#!/bin/bash
# T-578: the VP6-alpha clip (15 frames a second) reads two ways on the screen from run to run in every shell: 13.4 to
# 14.7 a second with a spacing p90 of 123 to 145 ms, or 7.8 to 11.3 with a p90 of 176 to 186 ms (run.sh, verify.sh).
# Where the frames of the slow way go: the daemon's count of the player's frames each quarter second
# (JIHAD_PLUGIN_COUNT_MS: taken from the player, sent by the lane, published, lost) over six plays in Enyo, each
# play's lines kept apart with its reading of the screen (video-round.py, ten seconds).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/count
mkdir -p $D
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_PLUGIN_COUNT_MS=250 2>&1 | tail -1
seen=0
for i in 1 2 3 4 5 6; do
  python3 -I -B tools/device/finger/flash/video-round.py enyo $D --only i004-vp6a --label play$i
  novacom get file:///var/palm/jihad/enyo/daemon-gpu.log 2>/dev/null | grep -a 'plugin count\|lane ' > $D/all.txt
  tail -n +$((seen + 1)) $D/all.txt > $D/play$i-daemon.txt; seen=$(wc -l < $D/all.txt)
done
rm -f docs/rounds/t578-2026-11-23/count/all.txt
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
