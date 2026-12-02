#!/bin/bash
# T-584, probe 54 (2026-12-02): the video sync scripts (Spark, H.264) twice in the three shells on today's daemon and
# engine (the core hold by touch or rate with leases, core 1's write off the main thread, the lane off the main thread):
# sync5 had H.264 2 of 6 in Mochi (a whole-clip step), h264z scattered late pictures.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe54-$k --clock --only flash-sync-video-spark,flash-sync-video-h264 > $D/probe54-$k.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe54-$k.out | sed 's/ — .*//' | cut -c1-110
  for f in $D/probe54-$k/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=j['events']
out=[e for e in ev if e.get('offset') is not None and not -45 <= e['offset'] <= 125]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], '%d events, median %s, outside the bar: %s' % (len(ev), round(j.get('offset_median') or 0), ' '.join(str(round(e['offset'])) for e in out) or 'none'))" $f; done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
