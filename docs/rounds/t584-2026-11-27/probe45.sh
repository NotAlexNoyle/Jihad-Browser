#!/bin/bash
# T-584, probe 45 (2026-12-01): the lane's frames off the main thread ON BY DEFAULT (15 ms): every Flash script of the
# lane, the sound and the sync in the three shells, the Spark and H.264 clips, the keys and the piano twice; the
# off-main counts after each run (the daemon tails).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
first() { for f in "$@"; do [ -f "$f" ] && python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=[e for e in j['events'] if 'tap' in e]
late=[e for e in ev if (e.get('picture_wait') or 0) > 250 or (e.get('offset') is not None and not -45 <= e['offset'] <= 125)]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| late %d' % len(late))" "$f"; done; }
offs() { for f in "$1"/finger-*-daemon-tail.txt; do n=$(grep 'a frame off the main thread' "$f" | tail -1 | sed 's/.*(\([0-9]*\) so far.*noted \([0-9]*\), copied \([0-9]*\), answered as shown \([0-9]*\), unpaired \([0-9]*\)).*/off \1, noted \2, copied \3, shown \4, unpaired \5/'); [ -n "$n" ] && echo "   $(basename $f -daemon-tail.txt | cut -c8-): $n"; done; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe45-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe45-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe45-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe45-reg --clock \
  --only flash-lane,flash-lane-beside,flash-sound,flash-sound-close,flash-background-card,flash-two-cards,flash-sync-app-keys,flash-sync-app-piano > $D/probe45-reg.out 2>&1; v $D/probe45-reg.out
grep -E 'DEVICE FAIL|^report:' $D/probe45-reg.out | cut -c1-200
first $D/probe45-reg/avsync-*.json; offs $D/probe45-reg
echo "$(date '+%F %T') $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe45-clips --clock --suite $D/suite17 > $D/probe45-clips.out 2>&1; v $D/probe45-clips.out
offs $D/probe45-clips
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe45-sync --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe45-sync.out 2>&1; v $D/probe45-sync.out
first $D/probe45-sync/avsync-*.json; offs $D/probe45-sync
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
