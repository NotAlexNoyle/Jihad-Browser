#!/bin/bash
# T-584, the plain scripts again (2026-11-28). The keys came 102-177 ms after their pictures in beat3-5 (median ~140)
# against 21-126 (median 66) in lead.sh this morning (09:37); the afternoon runs were suite5's, with JIHAD_TICK_LONG_MS
# and JIHAD_GPU_TIMELINE on (a line for every long tick, pump and publish), the morning's the plain scripts. Here the
# four sync scripts as the suite has them (no switch) in Enyo, on the log-thread daemon, the device's memory and load
# before: back near 66, the switches weighed on what they measured; near 140, the device's state did.
# Queued after docs/rounds/t686-2026-11-27/sweep.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/sweep.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf "echo \"\$(grep -E '^(MemFree|SwapFree):' /proc/meminfo | tr -s ' ' | tr '\\\\n' ' ')load \$(cut -d' ' -f1-3 /proc/loadavg) up \$(cut -d' ' -f1 /proc/uptime)\"\n" > "$T"
echo "before: $($DS -t 30 "$T" 2>&1 | grep -v '^novacom' | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/beat6 --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264 > $D/beat6.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/beat6.out | cut -c1-140
for j in $D/beat6/avsync-enyo-*.json; do
  python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); o = [e.get('offset') for e in j['events']]; v = sorted(x for x in o if x is not None)
print('  %-32s' % sys.argv[1].split('avsync-enyo-')[1][:-5], ' '.join('-' if x is None else '%.0f' % x for x in o), '(median %.0f)' % v[len(v) // 2] if v else '')" "$j"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
