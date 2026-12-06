#!/bin/bash
# T-697, hw16 (2026-12-06): where a hardware video falls some 430 ms behind the clock at its start (hw15: 5 to 20 skips
# to a key picture a run, the first at 400 to 485 ms behind). The 480-row play with the timeline and the long ticks,
# three times; each run's daemon log from the page's load to 12 s into the play kept whole. Nothing pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for k in 1 2 3; do
  R=$D/hw16-$k
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite11 --only hw-play-480-start > $R.out 2>&1
  echo "== $k $(grep -a -o 'frames=[0-9/]*' $R/finger-enyo-hw-play-480-start.txt 2>/dev/null | tail -1)"
  printf "L=\$(grep -a -n 'jihad-omx\\\\] create' /var/palm/jihad/enyo/daemon-gpu.log | tail -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-400)) /var/palm/jihad/enyo/daemon-gpu.log | head -n 9000 | gzip -c > /tmp/fl-hw16.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-hw16.gz > $R-start.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $R-start.txt.gz 2>/dev/null | grep -a -c .) lines kept; skips $(zcat $R-start.txt.gz 2>/dev/null | grep -a -c 'skips to the next key picture')"
done
printf 'rm -f /tmp/fl-hw16.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
