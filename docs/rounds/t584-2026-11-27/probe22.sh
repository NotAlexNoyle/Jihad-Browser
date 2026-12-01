#!/bin/bash
# T-584, probe 22 (2026-12-01): is the late single picture core 1's hot-plug? powerd's MPD rule ([mpdecision] in
# /var/preferences/com.palm.power/powerd.conf: core 1 up when the run queue's average is over 2.7 for 180 ms, down when
# under 2.1 for 270 ms) takes core 1 off and on 20-37 times in a clip's 90 s, and each late picture of probe21 came
# 67-215 ms after core 1 came back. Here, for the round only: the rule off (palm://com.palm.power/com/palm/power/
# mpdecision {"enable":false}) and core 1 brought on line (its online file, as the daemon does for a gesture), the
# Spark clip four times and H.264 twice in Enyo with cpuwatch beside each; then the rule on again ({"enable":true},
# powerd's own default; a trap does it too) and core 1 left to it.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "MPD on again: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"; rm -rf "$T"; }
trap restore EXIT
printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1; c=$(cat /sys/devices/system/cpu/cpu1/online); [ "$c" = 0 ] && echo 1 > /sys/devices/system/cpu/cpu1/online; echo "core 1 online: $(cat /sys/devices/system/cpu/cpu1/online)"\n' "'{\"enable\":false}'" > $T/off.sh
echo "$(date '+%F %T') begun $(bat)"
echo "MPD off: $($DS -t 30 $T/off.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"
k=0
for id in gap-spark gap-spark gap-h264 gap-spark gap-spark gap-h264; do
  k=$((k+1)); R=$D/probe22-$k-$id
  printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-p22-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 300\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite17 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  novacom get file:///tmp/fl-cpuwatch-p22-$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  cat $R-cpu.txt >> $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-enyo-$id.json $R-lines.txt 2>&1 | cut -c1-230
  echo "  core 1 went off line $(grep -c 'cpu1 online 0' $R-cpu.txt) times in the watch; core 0's clock changed $(grep -c 'cpu0 khz' $R-cpu.txt) times"
done
printf 'rm -f /tmp/fl-cpuwatch-p22-*.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
