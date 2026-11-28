#!/bin/bash
# T-705, do samorost's scene buttons answer a tap at all (2026-11-28)? samorost4 (5:10-5:31 PM, the points in the
# intro's 950x750 stage): 2 of 12 windows reacted. Its pictures, against the scene rendered by JPEXS and fitted: the
# player letterboxes the scene's own 800x660 stage in the 950x750 box (0.536 both ways), so samorost3's points (the
# scene's own fractions) were nearly right, yet samorost3's pictures show no tap starting an animation, and explore2's
# grid had a point in the cableway's large button. Crimson Room's AS1 buttons answer every window. Here:
#   1. samorost5/samorost-scene-direct: the scene by itself in the instrumented page, the cableway and the hookah
#      tapped by stage point, each region to change within 6 s;
#   2. samorost5/samorost-scene-intro: the same after the intro (as the game plays it);
#   3. the minute in the stock browser (its own host of the same player), the points at the fitted places, a picture
#      after each tap;
#   4. the minute in Enyo the same.
# The scene alone answering and the intro's not: the level-0 load's (the player's, or our host's part in it); neither
# answering: the taps; the stock browser answering where Enyo does not: ours. Queued after
# docs/rounds/t686-2026-11-27/suite6.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/suite6.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/samorost5 --round $D/samorost5-runs --clock --only samorost-scene-direct,samorost-scene-intro > $D/samorost5.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/samorost5.out | cut -c1-140
grep -h -E 'CHECK|WAIT ok.*differs' $D/samorost5-runs/finger-*.txt 2>/dev/null | cut -c1-200 | head -12
p=$(pct); echo "battery ${p:-?} %"
if [ -z "$p" ] || [ "$p" -ge 45 ]; then
  bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
  python3 -I tools/device/finger/flash/game-round.py stock $D/stock5 --actshots --label stock5 --only samorost-intro > $D/stock5.out 2>&1; tail -1 $D/stock5.out | cut -c1-200
  bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
fi
p=$(pct); echo "battery ${p:-?} %"
if [ -z "$p" ] || [ "$p" -ge 45 ]; then
  python3 -I tools/device/finger/flash/game-round.py enyo $D/hot5 --actshots --label hot5 --only samorost-intro > $D/hot5.out 2>&1; tail -1 $D/hot5.out | cut -c1-200
fi
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
