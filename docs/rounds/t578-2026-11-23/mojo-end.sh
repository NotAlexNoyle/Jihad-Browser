#!/bin/bash
# T-578: verify.sh and verify2.sh, Mojo, flash-video-controls: in three runs of five the movie's last report stands
# 7 to 9 s before the clip's Play.Stop (the movie's own frame count stops with it; Enyo and Mochi: never in five). The
# same script with the daemon's count of the player's frames each second and its long ticks (mojo-end/): Mojo three
# times, Enyo once beside it.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23/mojo-end
for n in 1 2 3; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D --round $D/mojo-$n --clock --only controls-diag 2>&1 | tail -1
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D --round $D/enyo-1 --clock --only controls-diag 2>&1 | tail -1
grep -a -H 'vend \|vreportgap\|log: ' $D/*/finger-*.txt | cut -c1-260 > $D/readings.txt
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
