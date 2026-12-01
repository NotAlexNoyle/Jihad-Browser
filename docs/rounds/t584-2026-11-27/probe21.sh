#!/bin/bash
# T-584, probe 21 (2026-12-01): (1) the second review's fixes pushed whole (the engine tells the shim before the
# player's NPP_Destroy; the shim opens ahead only for the first movie and not while the player's stream plays; the
# lane looks a second for the blind time's paints): the stream's close and the lane's scripts in the three shells.
# (2) Is a late single picture a CPU hot-plug? cpuwatch (this folder) logs each change of core 1's being on line and of
# core 0's clock, with the wall clock, beside each stage's frame gaps and the main thread's long ticks: the Spark clip
# five times and H.264 three in Enyo, each late picture laid against them.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
TC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
$TC -O2 -march=armv7-a -mfloat-abi=softfp -std=gnu99 -o $T/cpuwatch $D/cpuwatch.c || { echo "exit 1"; exit 1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe21-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe21-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe21-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe21-close --clock \
  --only flash-sound-close,flash-lane,flash-lane-beside,flash-sound,flash-sync-app-keys > $D/probe21-close.out 2>&1; v $D/probe21-close.out
echo "$(date '+%F %T') the fixes checked $(bat)"
novacom put file:///tmp/fl-cpuwatch < $T/cpuwatch; novacom run file://bin/chmod -- 755 /tmp/fl-cpuwatch < /dev/null
k=0
for id in gap-spark gap-h264 gap-spark gap-spark gap-h264 gap-spark gap-h264 gap-spark; do
  k=$((k+1)); R=$D/probe21-$k-$id
  printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh 2>&1 | tail -1 >/dev/null
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 300\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite17 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  novacom get file:///tmp/fl-cpuwatch-$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  cat $R-cpu.txt >> $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-enyo-$id.json $R-lines.txt 2>&1 | cut -c1-230
  echo "  core 1 went off line $(grep -c 'cpu1 online 0' $R-cpu.txt) times and on $(grep -c 'cpu1 online 1' $R-cpu.txt) in the watch; core 0's clock changed $(grep -c 'cpu0 khz' $R-cpu.txt) times"
done
printf 'rm -f /tmp/fl-cpuwatch-*.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
