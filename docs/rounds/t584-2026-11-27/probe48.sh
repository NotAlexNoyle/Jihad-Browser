#!/bin/bash
# T-584, probe 48 (2026-12-01): core 1 brought on line by a thread of its own (probe47: the core hold's write held the
# daemon's main thread 106-273 ms in the kernel's hot-plug, synchronize_sched, just after each first press; the gesture
# path's held the card's reader thread). The daemon pushed. The piano stamped (Mochi twice, Enyo, Mojo): legs.py and
# the main thread's ticks in synchronize_sched; the sync scripts; the gesture scripts (T-516's path).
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
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe48-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe48-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe48-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
k=0
for SH in mochi enyo mochi mojo; do
  k=$((k+1)); R=$D/probe48-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite26 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-piano-legs.json $R-frames.txt 1,2,3
  printf "grep -a -c 'long tick.*synchronize_sched' /var/palm/jihad/$SH/daemon-gpu.log; grep -a 'core 1 asked on line' /var/palm/jihad/$SH/daemon-gpu.log | head -1\n" > $T/ss.sh
  echo "  main-thread ticks in the hot-plug, core 1 asked: $($DS -t 30 $T/ss.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ' | cut -c1-120)"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe48-sync --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe48-sync.out 2>&1; v $D/probe48-sync.out
first $D/probe48-sync/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe48-gest --clock --only zoom-dtap-column,pan-long-flick,drag-and-pinch-page,flash-page-zoom > $D/probe48-gest.out 2>&1; v $D/probe48-gest.out
grep -E 'DEVICE FAIL|^report:' $D/probe48-gest.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
