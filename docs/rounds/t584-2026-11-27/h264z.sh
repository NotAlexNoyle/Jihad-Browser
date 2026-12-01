#!/bin/bash
# T-584 (2026-12-01, h264z: six runs in Mochi, where sync5 caught it): H.264's step (the sound 170-250 ms later from mid-clip on, in a third of the runs, any shell).
# The shim's video lead (JihadAlsaShim.c) begins at the first write after the hardware decoder is seen open and ends
# only with the stream: a decoder opened late or again would make exactly such a step. The clip four times in Enyo
# with the shim's trace on (each half second's writes, the stream's open, prepare, drop, close), every shim line of the
# run kept whole, and the sound server's latencies twice a second (pa-lat.sh). The trace's switch file is made here and
# removed at the end.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun $(bat)"
novacom put file:///media/internal/fl-pa-lat.sh < $D/pa-lat.sh
echo 'echo 1 > /media/internal/.jihad-flash-alsa-trace; ls /media/internal/.jihad-flash-alsa-trace' > $T/on.sh
echo 'rm -f /media/internal/.jihad-flash-alsa-trace /media/internal/fl-pa-lat.sh /media/internal/fl-pa-lat-z*.log; ls /media/internal/.jihad-flash-alsa-trace 2>&1 | tail -1' > $T/off.sh
echo "trace on: $($DS -t 30 $T/on.sh 2>&1 | tail -1)"
for k in 1 2 3 4 5 6; do
  R=$D/h264z-$k
  printf 'nohup sh /media/internal/fl-pa-lat.sh 100 /media/internal/fl-pa-lat-z%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' "$k" > $T/pa.sh
  $DS -t 20 $T/pa.sh 2>&1 | tail -1
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R --clock --only flash-sync-video-h264 > $R.out 2>&1
  grep -E '^\[mochi\].*: (pass|fail|known|limit)' $R.out | sed 's/ — .*//' | cut -c1-100
  python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); t0 = j['events'][0]['picture'] if j['events'] else 0
print('  events (s from the first, offset):', '; '.join('%.1f %s' % ((e['picture'] - t0) / 1000, '-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']))" $R/avsync-mochi-flash-sync-video-h264.json
  printf "grep -a -E 'jihad-alsa|vidc|OMX|decoder|hardware video' /var/palm/jihad/mochi/daemon-gpu.log | tail -n 400\n" > $T/lines.sh
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-shim.txt
  echo "  shim: $(grep -c 'trace +' $R-shim.txt) trace windows; $(grep -c 'sound led by' $R-shim.txt) lead begun; $(grep -c 'lead ended' $R-shim.txt) lead ended; $(grep -c 'opened flash' $R-shim.txt) opens"
  grep -E 'sound led by|lead ended|opened flash|trace .*: (open|prepare|drop|close)' $R-shim.txt | tail -12 | cut -c1-150 | sed 's/^/    /'
  printf 'n=0; while ! grep -q END /media/internal/fl-pa-lat-z%s.log 2>/dev/null && [ $n -lt 40 ]; do sleep 5; n=$((n+1)); done; echo done\n' "$k" > $T/w.sh
  $DS -t 240 $T/w.sh 2>&1 | tail -1
  novacom get file:///media/internal/fl-pa-lat-z$k.log > $R/pa-lat.log < /dev/null
  python3 -I -B $D/pa-lat-sum.py $R/pa-lat.log | head -8
done
echo "trace off: $($DS -t 30 $T/off.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
