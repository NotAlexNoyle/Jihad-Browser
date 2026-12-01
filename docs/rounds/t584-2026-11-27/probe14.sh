#!/bin/bash
# T-584, probe 14 (2026-12-01): is the piano's silent first press the sound shim's? The engine as committed (the focus
# and pen-up experiments of probes 11 and 13 reverted, neither helped), the daemon without the hover before a raw
# press (probe 12: no help). Full push; then piano-same-twice in Enyo as shipped and with each of the shim's knobs off
# (suite15: the delay offset, the buffer cap, the stream opened ahead, all three).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
av() { for j in "$@"; do [ -f "$j" ] && python3 -I -c "
import json,sys
j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], [(round((e.get('tap',0)-j['t0'])/1000,1), e.get('picture_wait') and round(e['picture_wait']), e.get('sound_wait') and round(e['sound_wait'])) for e in j['events']])" "$j"; done; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe14-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe14-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe14-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe14-base --clock --suite $D/suite6 --only piano-same-twice > $D/probe14-base.out 2>&1; v $D/probe14-base.out; av $D/probe14-base/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe14 --clock --suite $D/suite15 > $D/probe14.out 2>&1; v $D/probe14.out; av $D/probe14/avsync-*.json
for f in $D/probe14/finger-enyo-piano-shim-*-daemon-tail.txt; do echo "  $(basename $f | cut -c13-40): $(grep -c 'jihad-alsa' $f) shim lines; $(grep -m1 'opened flash' $f | cut -c1-120)"; done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
