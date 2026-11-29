#!/bin/bash
# T-584, what in the sound path grows with the device's uptime (2026-11-28). beat7 (7:45-7:55 PM): the restart took the
# app sounds back, the keys 104-168 ms after their pictures at 12 h up (beat6, median 142) to 60-108 (median 86) two
# minutes after it, the piano 165 to 76, the videos unchanged (37, -1); the first key 269 (the sink waking from idle).
# So a state that grows with use, not a change of ours. The sound server's latency lines are not in the system log (its
# default level). Here they are read live: each sink's configured latency and the range PulseAudio allows it, the
# player's stream's buffer and sink latency every 500 ms through the keys script; at ~4 h up (after tonight's rounds),
# then the device restarted and the same fresh. A range's low end or a sink latency that grows is the sound server's
# watermark (raised after each underrun); a buffer latency that grows is the stream's own. Queued after
# docs/rounds/t686-2026-11-27/suite7.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/suite7.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
novacom put file:///media/internal/fl-pa-lat.sh < $D/pa-lat.sh
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cat > $T/state.sh <<'EOS'
echo "up $(cut -d' ' -f1 /proc/uptime) s"
pacmd list-sinks 2>/dev/null | grep -E 'index:|name:|state:|latency|max request|max rewind|flags:'
pactl list sinks 2>/dev/null | grep -E 'Sink #|Name:|State:|Latency:|Flags:'
echo "== modules"
pacmd list-modules 2>/dev/null | grep -E 'name:|argument:' | grep -A1 -E 'module-(alsa|udev|detect|suspend)' | cut -c1-200
echo "== config"
grep -h -v -E '^[[:space:]]*([;#]|$)' /etc/pulse/daemon.conf 2>/dev/null | head -20
grep -h -E 'alsa|tsched|fragment|suspend' /etc/pulse/default.pa /etc/pulse/system.pa 2>/dev/null | grep -v '^[[:space:]]*#' | head -12
EOS
measure() { # LABEL
  $DS -t 60 $T/state.sh 2>&1 | grep -v '^novacom' > $D/beat8-$1-state.txt; grep -i -E '^up|latency' $D/beat8-$1-state.txt | head -8
  printf 'nohup sh /media/internal/fl-pa-lat.sh 150 /media/internal/fl-pa-lat-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' "$1" > $T/pa.sh
  $DS -t 20 $T/pa.sh 2>&1 | tail -1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/beat8-$1 --clock --only flash-sync-app-keys > $D/beat8-$1.out 2>&1
  grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/beat8-$1.out | cut -c1-140
  for j in $D/beat8-$1/avsync-enyo-*.json; do
    python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); o = [e.get('offset') for e in j['events']]; v = sorted(x for x in o if x is not None)
print('  %-24s' % sys.argv[1].split('avsync-enyo-')[1][:-5], ' '.join('-' if x is None else '%.0f' % x for x in o), '(median %.0f)' % v[len(v) // 2] if v else '')" "$j"
  done
  printf 'n=0; while ! grep -q END /media/internal/fl-pa-lat-%s.log 2>/dev/null && [ $n -lt 40 ]; do sleep 5; n=$((n+1)); done; echo done\n' "$1" > $T/w.sh
  $DS -t 240 $T/w.sh 2>&1 | tail -1
  novacom get file:///media/internal/fl-pa-lat-$1.log > $D/beat8-$1/pa-lat.log < /dev/null
  python3 -I -B $D/pa-lat-sum.py $D/beat8-$1/pa-lat.log
}
echo "== at $(date '+%-I:%M %p'), the device up since the 7:45 PM restart"
measure grown
p=$(pct); echo "battery ${p:-?} %"
if [ -n "$p" ] && [ "$p" -lt 45 ]; then echo "no restart below 45 %"; else
  printf 'echo "up $(cut -d" " -f1 /proc/uptime) s; $(grep -o "lastboot=[a-z]*" /proc/cmdline)"\nnohup sh -c "sleep 3; reboot" >/dev/null 2>&1 &\n' > $T/reboot.sh
  echo "$(date '+%F %T') restart: $($DS -t 30 $T/reboot.sh 2>&1 | grep -v '^novacom' | tail -1)"
  sleep 60
  n=0; until { echo 'echo BACK'; sleep 3; } | timeout 20 novacom run file://bin/sh 2>/dev/null | grep -q BACK; do n=$((n+1)); [ $n -gt 40 ] && { echo "the device did not come back"; echo "exit 1"; exit 1; }; sleep 10; done
  echo "$(date '+%F %T') the device answers again"
  sleep 45
  bash tools/device/close-usb-alert.sh 90 | tail -1
  printf 'echo "up $(cut -d" " -f1 /proc/uptime) s; $(grep -o "lastboot=[a-z]*" /proc/cmdline); charger $(cat /sys/power/charger/currentlimit 2>/dev/null)"\nfor j in jihad jihad-mochi jihad-mojo; do start $j >/dev/null 2>&1; echo "$j: $(status $j 2>&1)"; done\n' > $T/after.sh
  $DS -t 60 $T/after.sh 2>&1 | grep -v '^novacom' | tail -4
  sleep 20
  novacom put file:///media/internal/fl-pa-lat.sh < $D/pa-lat.sh
  echo "== fresh"
  measure fresh
fi
novacom run file://bin/rm -- -f /media/internal/fl-pa-lat.sh /media/internal/fl-pa-lat-grown.log /media/internal/fl-pa-lat-fresh.log < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
