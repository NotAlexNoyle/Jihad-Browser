#!/bin/bash
# T-584, probe 15 (2026-12-01): the lane after the review of 2026-12-01 (a composite asked is looked into for 200 ms and
# shuts the lane unless a paint of the movie's own rect explains it; the blind time long only within a second of a
# beat; the look after the blind time; the component's answer marked "P", frames' paint events left out, the watch off
# on a page with no movie). The daemon and its components pushed. The new script flash-lane-beside, the lane's own,
# Mochi's first key, the two clips, the first picture and the app sync scripts, in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe15-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe15-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe15-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe15 --clock \
  --only flash-lane-beside,flash-lane,flash-input-cover,flash-wmode,flash-sync-video-spark,flash-sync-video-h264,flash-sync-app-keys,flash-sync-app-piano > $D/probe15.out 2>&1
v $D/probe15.out
grep -h 'CHECK FAIL' $D/probe15/finger-*-flash-lane-beside.txt 2>/dev/null | cut -c1-200
for f in $D/probe15/avsync-*-flash-sync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'offsets', ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']), '| picture waits', ' '.join('%.0f' % (e.get('picture_wait') or -1) for e in j['events'] if 'tap' in e))" "$f"; done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe15-first --clock --suite $D/suite9 > $D/probe15-first.out 2>&1; v $D/probe15-first.out
for j in $D/probe15-first/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'picture waits', [round(e.get('picture_wait') or -1) for e in j['events']])" "$j"; done
grep -E 'DEVICE FAIL|^report:' $D/probe15.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
