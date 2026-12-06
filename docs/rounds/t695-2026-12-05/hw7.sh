#!/bin/bash
# T-697 (first look), hw7 (2026-12-06): where a hardware picture's 33 ms go at 480 rows (hw3: 139 of 900 dropped where
# the decoder alone does 103 a second). A straight play of the 480-row and the 360-row clip in hardware on Enyo, the
# daemon's own GPU lines kept whole (ticks, pumps, paints, layers, uploads, bands) for gpu-read.py.
# Queued behind T-584's probe 85.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe85.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for id in hw-play-480-high hw-play-360-main hw-play-720-high; do
  R=$D/hw7-$id
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw7 --clock --merge --suite $D/suite2 --only $id > $R.out 2>&1
  echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw7/finger-enyo-$id.txt 2>/dev/null | tail -1
  printf "grep -a 'jihad-gpu\\\\]\\\\|jihad-omx\\\\]\\\\|jihad-tl\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 30000 | gzip -c > /tmp/fl-hw7.gz; ls -la /tmp/fl-hw7.gz | awk '{print \$5}'\n" > $T/g.sh
  echo "   log bytes (gz): $($DS -t 90 $T/g.sh 2>&1 | grep -v '^novacom' | tail -1)"
  novacom get file:///tmp/fl-hw7.gz > $R-gpu.txt.gz < /dev/null 2>/dev/null
  zcat $R-gpu.txt.gz 2>/dev/null | awk '{print $1, $2}' | sort | uniq -c | sort -rn | head -14
done
printf 'rm -f /tmp/fl-hw7.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
