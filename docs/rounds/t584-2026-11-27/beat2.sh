#!/bin/bash
# T-584: the two single-event failures left (README, "The late single pictures"), with the GPU timeline on
# (suite5: JIHAD_TICK_LONG_MS=100 JIHAD_GPU_TIMELINE=1), Enyo:
#  - the beat's paint: right after the plugin lane's beat ("the time is up") a tick of 63-251 ms "paint" with 44 ms of
#    the main thread's CPU; the timeline's "main layer paint" line says whether the engine's layer paint is that time
#    (the main thread waiting on its compositor) or not (then the frame's composite and read, gpuJobStart);
#  - the first key press after a load (its picture 148-317 ms after the tap, the rest 40-60): the ticks around it.
# Each run's daemon lines kept whole in a file. Queued after docs/rounds/t686-2026-11-27/frame2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/frame2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp); trap 'rm -f "$T"' EXIT
for t in flash-sync-video-spark-long flash-sync-app-keys-tl; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite5 --round $D/beat2 --clock --only $t > $D/beat2-$t.out 2>&1
  echo "$t: $(tail -1 $D/beat2-$t.out)"
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|\\\\[jihad-tl\\\\] t=[0-9]+ (main|publish|mark)|plugin (input|key|touch)|inject' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 600\n" > "$T"
  $DS -t 60 "$T" 2>&1 | grep -v '^novacom' | cut -c1-220 > $D/beat2-$t-daemon.txt
  echo "  $(wc -l < $D/beat2-$t-daemon.txt) daemon lines kept"
  grep -E 'long tick' $D/beat2-$t-daemon.txt | tail -n 12 | sed 's/^/  /'
  for j in $D/beat2/avsync-enyo-$t.json; do
    [ -f "$j" ] && python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); print('  offsets', ' '.join('%.0f' % e['offset'] for e in j['events']))" "$j" 2>&1
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
