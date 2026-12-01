#!/bin/bash
# T-584, probe 19 (2026-12-01): the stream opened ahead only while a movie lives (the engine's plugin child tells the
# shim how many movies its process holds; at none the shim closes its handle and opens no other), and the shim's cap
# at 80 ms by default. Full push. The stream's close, the first sound and the sync apps, the sound scripts and two
# cards with movies, in the three shells; the shim's lines of one run kept.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe19-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe19-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe19-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe19 --clock \
  --only flash-sound-close,flash-sync-app-keys,flash-sync-app-piano,flash-sound,flash-app-mp3,flash-sound-background,flash-sound-read,flash-two-cards,flash-app-drums > $D/probe19.out 2>&1
v $D/probe19.out
grep -h 'jihad-alsa' $D/probe19/finger-enyo-flash-sound-close-daemon-tail.txt | tail -14 | cut -c1-160 | sed 's/^/  enyo shim: /'
for f in $D/probe19/avsync-*-flash-sync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'offsets', ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']), '| picture waits', ' '.join('%.0f' % (e.get('picture_wait') or -1) for e in j['events']))" "$f"; done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe19-first --clock --suite $D/suite9 > $D/probe19-first.out 2>&1; v $D/probe19-first.out
for j in $D/probe19-first/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'picture/sound waits', [(round(e.get('picture_wait') or -1), round(e.get('sound_wait') or -1)) for e in j['events']])" "$j"; done
grep -E 'DEVICE FAIL|^report:' $D/probe19.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
