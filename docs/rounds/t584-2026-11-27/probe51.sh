#!/bin/bash
# T-584, probe 51 (2026-12-02): the harness's marks and waits read a file's size from its listing (fingerlib fl_fsize),
# not by reading the file through (wc -c: some 450 ms of a core at nice -1 before every tap). The sync, lane and sound
# scripts in the three shells (each run's first tap), and scripts heavy on marks and waits.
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
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe51-sync --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-lane,flash-sound > $D/probe51-sync.out 2>&1; v $D/probe51-sync.out
first $D/probe51-sync/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe51-marks --clock --only zoom-dtap-column,site-forms-offer-zoomed-in,settings-flick,personas-flick > $D/probe51-marks.out 2>&1; v $D/probe51-marks.out
grep -E 'DEVICE FAIL|^report:' $D/probe51-*.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
