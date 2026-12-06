#!/bin/bash
# T-697, hw17 (2026-12-06): hw16 with the decoder module's per-picture trace (JIHAD_OMX_TRACE): do the hardware's
# pictures stop coming in the play's first seconds (the video 470 to 980 ms behind the clock within a second), or come
# and are not used? Twice; the daemon log from the decoder's creation kept whole. Nothing pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for k in 1 2; do
  R=$D/hw17-$k
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite11 --only hw-play-480-trace > $R.out 2>&1
  echo "== $k $(grep -a -o 'frames=[0-9/]*' $R/finger-enyo-hw-play-480-trace.txt 2>/dev/null | tail -1)"
  printf "L=\$(grep -a -n 'jihad-omx\\\\] create' /var/palm/jihad/enyo/daemon-gpu.log | tail -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-400)) /var/palm/jihad/enyo/daemon-gpu.log | head -n 9000 | gzip -c > /tmp/fl-hw17.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-hw17.gz > $R-start.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $R-start.txt.gz 2>/dev/null | grep -a -c .) lines kept; skips $(zcat $R-start.txt.gz 2>/dev/null | grep -a -c 'skips to the next key picture')"
done
printf 'rm -f /tmp/fl-hw17.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
