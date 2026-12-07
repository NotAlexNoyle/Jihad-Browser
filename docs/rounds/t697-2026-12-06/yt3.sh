#!/bin/bash
# T-697, yt3 (2026-12-07): the hardware YouTube run traced (suite12/yt-hw-trace), twice, Enyo; the daemon's log from
# the first decoder's creation kept whole (gz). Nothing pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf "rmdir /media/internal/jihad-stream 2>/dev/null; echo scratch: \$(ls -d /media/internal/jihad-stream 2>/dev/null)\n" > $T/sc.sh; $DS -t 20 $T/sc.sh 2>&1 | grep -v ^novacom
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for k in 1 2; do
  R=$D/yt3-$k
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --with internet --suite $D/suite12 --only yt-hw-trace > $R.out 2>&1
  echo "== $k $(grep -a '^\[enyo\].*: \(pass\|fail\)' $R.out | sed 's/ — .*//' | cut -c1-80) $(grep -a -o 'probe after-40s.*' $R/finger-enyo-yt-hw-trace.txt 2>/dev/null | cut -c1-230)"
  printf "L=\$(grep -a -n 'jihad-omx\\\\] create' /var/palm/jihad/enyo/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-300)) /var/palm/jihad/enyo/daemon-gpu.log | head -n 30000 | gzip > /tmp/fl-yt3.gz; ls -l /tmp/fl-yt3.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-yt3.gz > $R-log.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $R-log.txt.gz 2>/dev/null | grep -a -c .) lines kept; omx lines $(zcat $R-log.txt.gz 2>/dev/null | grep -a -c 'jihad-omx')"
done
printf 'rm -f /tmp/fl-yt3.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
