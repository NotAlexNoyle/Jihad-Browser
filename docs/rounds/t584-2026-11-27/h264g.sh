#!/bin/bash
# T-584 (2026-12-01): (1) the hold-release script again, three shells (the movie launched after the mark). (2) H.264's
# late pictures in Mochi (h264z: 0 of 6, pictures 50-142 ms late, scattered; the lead on time each run): each stage's
# frame gaps, the long ticks and core 1's changes laid against each late picture (suite17's gap-h264), four runs.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "MPD on (the round's end): $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/h264g-hold --clock --suite $D/suite18 --only hold-release > $D/h264g-hold.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/h264g-hold.out | sed 's/ — .*//' | cut -c1-80
for k in 1 2 3 4; do
  R=$D/h264g-$k
  printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-g%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame|core hold' /var/palm/jihad/mochi/daemon-gpu.log | tail -n 300\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R --clock --suite $D/suite17 --only gap-h264 > $R.out 2>&1
  echo "$(grep -E '^\[mochi\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  novacom get file:///tmp/fl-cpuwatch-g$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  cat $R-cpu.txt >> $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-mochi-gap-h264.json $R-lines.txt 2>&1 | cut -c1-230
done
printf 'rm -f /tmp/fl-cpuwatch-g*.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
