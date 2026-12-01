#!/bin/bash
# T-584, probe 28 (2026-12-01): the core hold's touch trigger (a pen down on a movie holds core 1 for 5 s; touch OR
# playback; core 1 brought on line at the acquisition; a release in flight let finish first). The daemon pushed. The
# keys and the piano three times in the three shells (some 135 taps), the keys 6.5 s apart (each press just past the
# window), the hold's checks; each late tap (a picture over 250 ms or a sound outside the bar) listed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'echo "records: $(ls /tmp/jihad-core-hold.* 2>/dev/null | tr "\\n" " ")"; luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
late() { for f in "$@"; do [ -f "$f" ] && python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=[e for e in j['events'] if 'tap' in e]
late=[e for e in ev if (e.get('picture_wait') or 0) > 250 or (e.get('offset') is not None and not -45 <= e['offset'] <= 125)]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], '%d taps, %d late:' % (len(ev), len(late)), ' '.join('pic %s off %s' % (round(e.get('picture_wait') or -1), '-' if e.get('offset') is None else round(e['offset'])) for e in late))" "$f"; done; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe28-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe28-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe28-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for k in 1 2 3; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe28-$k --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe28-$k.out 2>&1; v $D/probe28-$k.out
  late $D/probe28-$k/avsync-*.json
  echo "$(date '+%F %T') pass $k done $(bat)"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe28-6s --clock --suite $D/suite19 > $D/probe28-6s.out 2>&1; v $D/probe28-6s.out
late $D/probe28-6s/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe28-hold --clock --suite $D/suite18 > $D/probe28-hold.out 2>&1; v $D/probe28-hold.out
grep -h 'core hold' $D/probe28-1/finger-enyo-flash-sync-app-keys-daemon-tail.txt 2>/dev/null | head -4 | cut -c1-140
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
