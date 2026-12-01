#!/bin/bash
# T-584 (2026-12-01): the four sync scripts and the first key in the three shells, twice over, on the committed daemon
# (the core held while a movie draws, the lane with its paint rects, the 80 ms cap): where R14's bar stands now.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "MPD on (the round's end): $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/sync5-$k --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264 > $D/sync5-$k.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/sync5-$k.out | sed 's/ — .*//' | cut -c1-80
  for f in $D/sync5-$k/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); out=[e for e in j['events'] if e.get('offset') is not None and not -45 <= e['offset'] <= 125]
pw=[e.get('picture_wait') for e in j['events'] if 'tap' in e and (e.get('picture_wait') or 0) > 250]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'outside the bar:', ' '.join('%.0f' % e['offset'] for e in out) or '-', '| pictures over 250 ms:', ' '.join('%.0f' % p for p in pw) or '-')" "$f"; done
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/sync5-first-$k --clock --suite $D/suite9 > $D/sync5-first-$k.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/sync5-first-$k.out | sed 's/ — .*//' | cut -c1-80
  echo "$(date '+%F %T') pass $k done $(bat)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
