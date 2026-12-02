#!/bin/bash
# T-584, probe 39 (2026-12-01): an incremental GC's slices at 10 ms (engine 0143, jihad.gc.interslice_budget_ms = 10;
# probe37/38: a first tap's picture held by 40 ms slices of a page's first GC). The engine and the prefs pushed. The keys
# with MOZ_GCTIMER (the slices' budget seen), the keys, and the keys' and the piano's sync scripts, in the three shells:
# each run's first tap.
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
build/webos-oe/make-device-bundle.sh > $D/probe39-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r; the pref in goanna.js: $(grep -c 'jihad.gc.interslice_budget_ms' build/webos-oe/device-bundle/defaults/pref/goanna.js 2>/dev/null)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe39-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/probe39-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe39-gc --clock --suite $D/suite23 > $D/probe39-gc.out 2>&1; v $D/probe39-gc.out
first $D/probe39-gc/avsync-*.json
for SH in enyo mochi mojo; do
  printf "grep -a -o 'Pause: [0-9.]*ms of [0-9]*ms budget' /var/palm/jihad/$SH/daemon-gpu.log | sed 's/.* of //' | sort | uniq -c | tr '\\\\n' ' '\n" > $T/gc.sh
  echo "   $SH slices' budgets: $($DS -t 30 $T/gc.sh 2>&1 | grep -v '^novacom' | tail -1)"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe39-first --clock --suite $D/suite21 > $D/probe39-first.out 2>&1; v $D/probe39-first.out
first $D/probe39-first/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe39-sync --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe39-sync.out 2>&1; v $D/probe39-sync.out
first $D/probe39-sync/avsync-*.json
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
