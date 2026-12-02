#!/bin/bash
# T-584, probe 30 (2026-12-01): a first tap's picture (probe29: every run's first tap 100-310 ms against 45-60 for the
# rest; core 1 on line and the clock at its top at each). The lane's look lengthened by this thread's stalls in it (a
# slow first touch held the engine's paint-rect timer and the look shut the lane). The daemon pushed. The keys with
# the instrument and the keys and the piano twice in the three shells, each run's first tap and its lane closes; the
# lane's scripts.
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
closes() { grep -h -o 'plugin lane closed after [0-9]* frames: [^(]*([^)]*)' "$@" 2>/dev/null | sed 's/after [0-9]* frames: //' | sort | uniq -c | sort -rn | head -4; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe30-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe30-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe30-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe30-gap --clock --suite $D/suite20 > $D/probe30-gap.out 2>&1; v $D/probe30-gap.out
first $D/probe30-gap/avsync-*.json; closes $D/probe30-gap/finger-*-daemon-tail.txt
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe30-$k --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe30-$k.out 2>&1; v $D/probe30-$k.out
  first $D/probe30-$k/avsync-*.json
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe30-reg --clock --only flash-lane,flash-lane-beside,flash-sound > $D/probe30-reg.out 2>&1; v $D/probe30-reg.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
