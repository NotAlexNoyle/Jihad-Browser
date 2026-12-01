#!/bin/bash
# T-584, probe 25 (2026-12-01): probe 23 again with the hold asked through the system's luna-send (powerd ignored the daemon's own Luna call) and core 1 looked at twice a second while held: the daemon holds core 1 while a movie draws (powerd's MPD rule off, core 1 on line;
# on again three seconds after the last frame; JihadLunaService.cpp LunaServiceCoreHold). The daemon pushed. The clips
# with cpuwatch beside them (Spark four and H.264 two in Enyo, Spark two in Mochi and one in Mojo); the hold's lines;
# then the lane's, the sound's and the sync scripts in the three shells; at the end powerd's rule asked on and core 1
# watched going off line by itself again.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "MPD on (the round's end): $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe25-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe25-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe25-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
k=0
for run in enyo:gap-spark enyo:gap-spark enyo:gap-h264 enyo:gap-spark enyo:gap-spark enyo:gap-h264 mochi:gap-spark mochi:gap-spark mojo:gap-spark; do
  SH=${run%%:*}; id=${run#*:}; k=$((k+1)); R=$D/probe25-$k-$SH-$id
  printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-p25-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame|core hold' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite17 --only $id > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  novacom get file:///tmp/fl-cpuwatch-p25-$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  cat $R-cpu.txt >> $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | cut -c1-230
  echo "  core 1 off line $(grep -c 'cpu1 online 0' $R-cpu.txt) times in the watch; hold lines: $(grep 'core hold' $R-lines.txt | tail -3 | sed 's/.*core hold: //' | cut -c1-60 | tr '\n' '|')"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe25-reg --clock \
  --only flash-lane,flash-lane-beside,flash-sound-close,flash-sound,flash-sync-app-keys,flash-sync-app-piano,flash-background-card,flash-two-cards > $D/probe25-reg.out 2>&1; v $D/probe25-reg.out
grep -E 'DEVICE FAIL|^report:' $D/probe25-reg.out | cut -c1-200
printf 'rm -f /tmp/fl-cpuwatch-p25-*.log; sleep 6; /tmp/fl-cpuwatch 20 /tmp/fl-cpuwatch-p25-idle.log; echo "idle, after the round: core 1 off line $(grep -c "cpu1 online 0" /tmp/fl-cpuwatch-p25-idle.log) and on $(grep -c "cpu1 online 1" /tmp/fl-cpuwatch-p25-idle.log) times in 20 s; now $(cat /sys/devices/system/cpu/cpu1/online)"; rm -f /tmp/fl-cpuwatch-p25-idle.log\n' > $T/idle.sh
$DS -t 60 $T/idle.sh 2>&1 | grep -v '^novacom' | tail -1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
