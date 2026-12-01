#!/bin/bash
# T-584, probe 13 (2026-12-01): the engine tells a movie's first pen down a pen up at its point first (the piano's
# first press), and gives the movie its focus at its element's focus again (the change of probe 11 reverted: it did
# not help the piano and a movie in Mochi stood at 5 frames a second after a pinch). Full push to the three shells.
# The piano in three shells and its control (the pen up off); Mochi's page-pan; the paint rects on and off on the two
# clips in Enyo, by turns, three times; the Flash scripts that tap, in three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
ons() { for j in "$@"; do [ -f "$j" ] && python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" "$j"; done; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe13-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe13-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe13-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe13-piano --clock --suite $D/suite6 --only piano-same-twice > $D/probe13-piano.out 2>&1; v $D/probe13-piano.out; ons $D/probe13-piano/sound-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe13-control --clock --suite $D/suite14 --only piano-first-up-off > $D/probe13-control.out 2>&1; v $D/probe13-control.out; ons $D/probe13-control/sound-*.json
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/probe13-pan --clock --only flash-page-pan > $D/probe13-pan.out 2>&1; v $D/probe13-pan.out
grep -h 'flash-rate' $D/probe13-pan/finger-mochi-flash-page-pan.txt | cut -c1-160
echo "$(date '+%F %T') the piano and the pan done $(bat)"
for k in 1 2 3; do for id in ab-spark-rects-off ab-spark-rects-on ab-h264-rects-off ab-h264-rects-on; do
  R=$D/probe13-ab-$k-$id
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite14 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-70) $(python3 -I -c "
import json,sys
try: j=json.load(open(sys.argv[1])); print('offsets', ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']))
except Exception as e: print('no read', e)" $R/avsync-enyo-$id.json)"
done; done
echo "$(date '+%F %T') the A/B done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe13-taps --clock \
  --only flash-input-tap,flash-input-hold,flash-input-drag-page,flash-app-piano,flash-app-drums,flash-app-calculator,flash-app-paint,flash-app-form,flash-game-sound,flash-title-bloxorz,flash-title-crimson-room,flash-title-impossible-quiz,flash-title-desktop-tower-defense,flash-sync-app-keys,flash-sync-app-piano > $D/probe13-taps.out 2>&1
v $D/probe13-taps.out
grep -E 'DEVICE FAIL|^report:' $D/probe13-taps.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
