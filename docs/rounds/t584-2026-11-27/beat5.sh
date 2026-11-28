#!/bin/bash
# T-584, beat4.sh again on the daemon of 3:10 PM (2026-11-28), on a clean device. beat4 (2:59-3:05 PM): the spark clip
# passed (-18..8 ms); the keys came 85-177 ms late on a device with 40 MB free and a second Mochi daemon left running
# by the frozen two-shells run (stopped since, the prefs put back); two long ticks were the main thread blocked writing
# the log (703 ms in generic_file_aio_write, 971 ms in do_get_write_access, ext3's journal). The daemon writes its log
# from a thread of its own now (stdout and stderr a pipe). Here the bundle and that daemon pushed, then the spark clip
# and the keys with the long-tick readings, the device's top CPU users before each.
# Queued first (the login sweep follows it).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/bundle-beat5.log 2>&1; echo "bundle: exit $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-beat5.log 2>&1; echo "push: exit $? $(tail -1 $D/push-beat5.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
mem() {
  printf "echo \"\$(grep -E '^(pswpin|pswpout) ' /proc/vmstat | tr '\\\\n' ' ')\$(grep -E '^(MemFree|SwapFree):' /proc/meminfo | tr -s ' ' | tr '\\\\n' ' ')load \$(cut -d' ' -f1-3 /proc/loadavg)\"\n" > "$T"
  $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | tail -1
}
for t in flash-sync-video-spark-long flash-sync-app-keys-tl; do
  echo "before $t: $(mem)"
  printf "top -b -n 1 2>/dev/null | head -16 | tail -10\n" > "$T"; $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-150 | sed 's/^/    top: /'
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite5 --round $D/beat5 --clock --only $t > $D/beat5-$t.out 2>&1
  echo "$t: $(tail -1 $D/beat5-$t.out)"
  echo "after $t: $(mem)"
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|\\\\[jihad-tl\\\\] t=[0-9]+ (main|publish|mark)|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed|every card behind' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 600\n" > "$T"
  $DS -t 60 "$T" 2>&1 | grep -v '^novacom' | cut -c1-420 > $D/beat5-$t-daemon.txt
  echo "  $(grep -c . $D/beat5-$t-daemon.txt) daemon lines kept"
  grep -E 'long tick|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed' $D/beat5-$t-daemon.txt | tail -n 14 | sed 's/^/  /'
  j=$D/beat5/avsync-enyo-$t.json
  [ -f "$j" ] && python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); print('  offsets', ' '.join('-' if e.get('offset') is None else '%.0f' % e['offset'] for e in j['events']))" "$j" 2>&1
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
