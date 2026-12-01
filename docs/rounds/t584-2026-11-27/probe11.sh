#!/bin/bash
# T-584, probe 11 (2026-11-30): the engine no longer tells the player "gained focus" at its element's focus (the
# piano's first press came in the same breath and did not sound), and the daemon's paint rects are on. The engine,
# the daemon and its components pushed whole to the three shells. The piano first; then the app sync scripts and the
# first key; the scripts whose keys go to a movie; the lane's and the page's scripts; the two clips.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe11-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe11-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe11-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe11-piano --clock --suite $D/suite6 --only piano-same-twice > $D/probe11-piano.out 2>&1; v $D/probe11-piano.out
for j in $D/probe11-piano/sound-*.json; do python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" "$j"; done
echo "$(date '+%F %T') the piano done"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe11-sync --clock --only flash-sync-app-piano,flash-sync-app-keys > $D/probe11-sync.out 2>&1; v $D/probe11-sync.out
for j in $D/probe11-sync/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'picture waits', [round(e.get('picture_wait') or -1) for e in j['events']], 'offsets', [round(e['offset']) if e.get('offset') is not None else None for e in j['events']])" "$j"; done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe11-first --clock --suite $D/suite9 > $D/probe11-first.out 2>&1; v $D/probe11-first.out
for j in $D/probe11-first/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'picture waits', [round(e.get('picture_wait') or -1) for e in j['events']])" "$j"; done
echo "$(date '+%F %T') the apps done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe11-keys --clock --only flash-input-keys,flash-key-modifiers,flash-input-keyhold,flash-focus-field,flash-input-kernel,flash-input-kbdrag,flash-input-tap,flash-input-lock > $D/probe11-keys.out 2>&1; v $D/probe11-keys.out
echo "$(date '+%F %T') the keys done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe11-lane --clock --only flash-lane,flash-page-pan,flash-page-pan-control,flash-page-zoom,flash-page-rotate,flash-page-stack,flash-page-verify,flash-wmode,flash-layout,flash-input-cover,flash-text,flash-video-controls,flash-two-cards,flash-background-card,flash-sync-video-spark,flash-sync-video-h264 > $D/probe11-lane.out 2>&1; v $D/probe11-lane.out
grep -E 'DEVICE FAIL|^report:' $D/probe11-lane.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
