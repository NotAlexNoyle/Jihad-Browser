#!/bin/bash
# T-584, beat3.sh again on the daemon of 2:08 PM (2026-11-28). beat3 (2:01-2:06 PM): no major fault in any long tick
# and almost no swap traffic, so swap is not the wait; each long paint (226-265 ms on 38-42 ms of CPU) came at a plugin
# lane's opening, and the keys' sounds came 84-167 ms after their pictures (median 125) on a device with a load of 3-4
# before the test. A long tick now says how long the main thread stood on the run queue (the other processes had the
# cores), its switches (waited, put off), and what it was seen doing every 10 ms (state and wchan). Here the bundle and
# that daemon pushed, and before each test the device's top CPU users. Queued after docs/rounds/t703-2026-11-27/handoff4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/handoff4.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/bundle-beat4.log 2>&1; echo "bundle: exit $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-beat4.log 2>&1; echo "push: exit $? $(tail -1 $D/push-beat4.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
mem() {
  printf "echo \"\$(grep -E '^(pswpin|pswpout) ' /proc/vmstat | tr '\\\\n' ' ')\$(grep -E '^(MemFree|SwapFree):' /proc/meminfo | tr -s ' ' | tr '\\\\n' ' ')load \$(cut -d' ' -f1-3 /proc/loadavg)\"\n" > "$T"
  $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | tail -1
}
for t in flash-sync-video-spark-long flash-sync-app-keys-tl; do
  echo "before $t: $(mem)"
  printf "top -b -n 1 2>/dev/null | head -16 | tail -10\n" > "$T"; $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-150 | sed 's/^/    top: /'
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite5 --round $D/beat4 --clock --only $t > $D/beat4-$t.out 2>&1
  echo "$t: $(tail -1 $D/beat4-$t.out)"
  echo "after $t: $(mem)"
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|\\\\[jihad-tl\\\\] t=[0-9]+ (main|publish|mark)|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed|every card behind' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 600\n" > "$T"
  $DS -t 60 "$T" 2>&1 | grep -v '^novacom' | cut -c1-420 > $D/beat4-$t-daemon.txt
  echo "  $(grep -c . $D/beat4-$t-daemon.txt) daemon lines kept"
  grep -E 'long tick|plugin-container|[Pp]lugin (crash|hang|died|exit)|gave no answer|memory shed' $D/beat4-$t-daemon.txt | tail -n 14 | sed 's/^/  /'
  j=$D/beat4/avsync-enyo-$t.json
  [ -f "$j" ] && python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); print('  offsets', ' '.join('-' if e.get('offset') is None else '%.0f' % e['offset'] for e in j['events']))" "$j" 2>&1
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
