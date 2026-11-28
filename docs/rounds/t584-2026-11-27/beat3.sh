#!/bin/bash
# T-584, beat2.sh again on the daemon handoff3.sh pushes (2026-11-28). beat2 (13:34-13:41): the spark clip's player was
# gone before its codec line (its end not in the log: the long-tick logger wrote every idle quiet period of 100 ms as a
# "long gap", 600 lines of them); the keys' ticks waited 0.5-2.2 s in "paint" with 2-3 ms of CPU and no layer paint
# beside them, on a device 6 h up with 198 MB in swap. The daemon of 1:42 PM logs a long tick's major faults (pages
# read back from swap: a wait with no CPU) and the loop's gap only after a busy tick. Here, around each test, the
# device's swap traffic and free memory; the daemon's player lines (its end: a crash, a hang, the guard's shed).
# Queued after docs/rounds/t703-2026-11-27/handoff3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/handoff3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp); trap 'rm -f "$T"' EXIT
mem() {
  printf "echo \"\$(grep -E '^(pswpin|pswpout) ' /proc/vmstat | tr '\\\\n' ' ')\$(grep -E '^(MemFree|SwapFree):' /proc/meminfo | tr -s ' ' | tr '\\\\n' ' ')load \$(cut -d' ' -f1-3 /proc/loadavg)\"\n" > "$T"
  $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | tail -1
}
for t in flash-sync-video-spark-long flash-sync-app-keys-tl; do
  echo "before $t: $(mem)"
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite5 --round $D/beat3 --clock --only $t > $D/beat3-$t.out 2>&1
  echo "$t: $(tail -1 $D/beat3-$t.out)"
  echo "after $t: $(mem)"
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|\\\\[jihad-tl\\\\] t=[0-9]+ (main|publish|mark)|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed|every card behind' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 600\n" > "$T"
  $DS -t 60 "$T" 2>&1 | grep -v '^novacom' | cut -c1-220 > $D/beat3-$t-daemon.txt
  echo "  $(grep -c . $D/beat3-$t-daemon.txt) daemon lines kept"
  grep -E 'long tick|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed' $D/beat3-$t-daemon.txt | tail -n 14 | sed 's/^/  /'
  j=$D/beat3/avsync-enyo-$t.json
  [ -f "$j" ] && python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); print('  offsets', ' '.join('-' if e.get('offset') is None else '%.0f' % e['offset'] for e in j['events']))" "$j" 2>&1
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
