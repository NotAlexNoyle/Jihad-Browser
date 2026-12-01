#!/bin/bash
# T-584, probe 29 (2026-12-01): where a late tap is held (the touch hold in place, probe28: still about 1 tap in 25
# late). The keys with each stage's frame gaps, the long ticks, the hold's lines and cpuwatch beside them, twice in
# each shell; late-read.py lays each late tap against them.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
k=0
for SH in enyo mochi mojo enyo mochi mojo; do
  k=$((k+1)); R=$D/probe29-$k-$SH
  printf 'nohup /tmp/fl-cpuwatch 150 /tmp/fl-cpuwatch-p29-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame|core hold' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 400\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite20 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  novacom get file:///tmp/fl-cpuwatch-p29-$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  cat $R-cpu.txt >> $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-gap-keys.json $R-lines.txt 2>&1 | cut -c1-230
  echo "  hold lines: $(grep 'core hold' $R-lines.txt | sed 's/.*core hold: //' | cut -c1-45 | tr '\n' '|')"
done
printf 'rm -f /tmp/fl-cpuwatch-p29-*.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
