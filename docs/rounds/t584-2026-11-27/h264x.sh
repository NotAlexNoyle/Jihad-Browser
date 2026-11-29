#!/bin/bash
# T-584, Enyo's H.264 step (2026-11-29). sync4 (1:28 PM, Enyo): the H.264 clip's sound went ~150 ms later at its ninth
# event (22 25 51 -13 62 18 36 73 | 186 205 193), no dropout in the recording; the daemon's log (sync4/enyo-daemon-after-
# h264.log) shows the shim's lead begun at the stream's start and ended at its drop, nothing between. Mochi's and Mojo's
# runs had no step. Here: the clip twice in Enyo with the sound server's latencies read twice a second (pa-lat.sh, beat8):
# does the step come again, and does the stream's latency jump with it. Queued after docs/rounds/t686-2026-11-27/rerun3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/rerun3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
novacom put file:///media/internal/fl-pa-lat.sh < $D/pa-lat.sh
for k in 1 2; do
  printf 'nohup sh /media/internal/fl-pa-lat.sh 100 /media/internal/fl-pa-lat-h%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' "$k" > $T/pa.sh
  $DS -t 20 $T/pa.sh 2>&1 | tail -1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/h264x-$k --clock --only flash-sync-video-h264 > $D/h264x-$k.out 2>&1
  grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/h264x-$k.out | cut -c1-140
  for j in $D/h264x-$k/avsync-enyo-*.json; do
    python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); t0 = j['events'][0]['picture'] if j['events'] else 0
print('  events (s from the first, offset):', '; '.join('%.1f %s' % ((e['picture'] - t0) / 1000, '-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']))" "$j"
  done
  printf 'n=0; while ! grep -q END /media/internal/fl-pa-lat-h%s.log 2>/dev/null && [ $n -lt 40 ]; do sleep 5; n=$((n+1)); done; echo done\n' "$k" > $T/w.sh
  $DS -t 240 $T/w.sh 2>&1 | tail -1
  novacom get file:///media/internal/fl-pa-lat-h$k.log > $D/h264x-$k/pa-lat.log < /dev/null
  python3 -I -B $D/pa-lat-sum.py $D/h264x-$k/pa-lat.log | head -12
done
novacom run file://bin/rm -- -f /media/internal/fl-pa-lat.sh /media/internal/fl-pa-lat-h1.log /media/internal/fl-pa-lat-h2.log < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
