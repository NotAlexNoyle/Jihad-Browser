#!/bin/bash
# T-584, the four sync scripts on a fresh device (2026-11-28). beat6 (5:03-5:10 PM), the plain scripts with no switch:
# the keys 104-168 ms after their pictures (median 142), the piano 156-174 (165), the H.264 clip -61 to 62 (4), the
# spark clip -12 to 21 (0); this morning's lead.sh (9:37 AM, the device 2 h up) had the keys at 21-126 (66). So not the
# afternoon's switches: the device's state after 9 h up, or a change of ours since the morning. One state that grows
# with use: the sound server's own buffering, which PulseAudio raises after each underrun of its sink ("increasing
# minimal latency", the watermark) and lowers only slowly. Here: the sound server's lines on latency and underruns read
# from the system log, then the device restarted (allowed for convenience above 40 % charge; it then charges at 500 mA
# until the cable is replugged), the three jobs started, and the same four scripts in Enyo: back near 66, the state;
# near 140, a change of ours. Queued after docs/rounds/t686-2026-11-27/logs2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/logs2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cat > $T/pulse.sh <<'EOS'
echo "up $(cut -d' ' -f1 /proc/uptime) s"
for f in /var/log/messages; do
  echo "== $f: $(grep -a -c -i 'pulseaudio' $f) sound server lines"
  grep -a -i 'pulseaudio' $f | grep -a -i -E 'latency|watermark|underrun|overrun|rewind|xrun' | tail -12 | cut -c1-220
done
pid=$(pidof pulseaudio); echo "pulseaudio pid ${pid:-none}, $(grep -E '^(VmRSS|Threads)' /proc/$pid/status 2>/dev/null | tr -s ' \t' ' ' | tr '\n' ' ')"
[ -n "$pid" ] && cat /proc/$pid/cmdline | tr '\0' ' ' && echo
for c in /proc/asound/card*/pcm*p/sub*/hw_params; do [ -f "$c" ] && { echo "== $c"; cat "$c"; }; done 2>/dev/null | head -30
EOS
$DS -t 60 $T/pulse.sh 2>&1 | grep -v '^novacom' | tee $D/beat7-pulse.txt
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
echo "after the restart: $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/beat7 --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264 > $D/beat7.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/beat7.out | cut -c1-140
for j in $D/beat7/avsync-enyo-*.json; do
  python3 -I -c "
import json, sys; j = json.load(open(sys.argv[1])); o = [e.get('offset') for e in j['events']]; v = sorted(x for x in o if x is not None)
print('  %-32s' % sys.argv[1].split('avsync-enyo-')[1][:-5], ' '.join('-' if x is None else '%.0f' % x for x in o), '(median %.0f)' % v[len(v) // 2] if v else '')" "$j"
done
$DS -t 60 $T/pulse.sh 2>&1 | grep -v '^novacom' > $D/beat7-pulse-after.txt; head -3 $D/beat7-pulse-after.txt
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
