#!/bin/bash
# T-696, hw10 (2026-12-06): Mochi's resume after the give-back, three times, with the media state machine's and the
# reader's own log (suite6/gb-pause-log; hw8: once the reader fed the rest of the clip while the clock stood).
# The log's media lines from the pause on kept whole for each run. Queued behind hw9.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/hw9.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for k in 1 2 3; do
  R=$D/hw10-$k-mochi
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/hw10 --clock --merge --suite $D/suite6 --only gb-pause-log > $R.out 2>&1
  echo "== $k $(grep -E '^\[mochi\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw10/finger-mochi-gb-pause-log.txt 2>/dev/null | cut -c1-200
  grep -a -o 'tm [a-z]*=[0-9a-z]* [a-z]*' $D/hw10/finger-mochi-gb-pause-log.txt 2>/dev/null | sort -u | tr '\n' ';'; echo
  printf "L=\$(grep -a -n 'give back: the video is paused' /var/palm/jihad/mochi/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$L /var/palm/jihad/mochi/daemon-gpu.log | grep -a 'jihad-omx\\\\|MediaDecoder\\\\|MediaFormatReader\\\\|StateMachine\\\\|Dormant\\\\|Seek' | head -2500 | gzip -c > /tmp/fl-hw10.gz; ls -la /tmp/fl-hw10.gz | awk '{print \$5}'\n" > $T/g.sh
  echo "   media lines (gz bytes): $($DS -t 90 $T/g.sh 2>&1 | grep -v '^novacom' | tail -1)"
  novacom get file:///tmp/fl-hw10.gz > $R-media.txt.gz < /dev/null 2>/dev/null
  zcat $R-media.txt.gz 2>/dev/null | grep -a -i 'dormant\|seek\|state.*->\|Exit\|Enter\|drain\|give back\|EOS\|end of' | cut -c1-170 | head -40
done
printf 'rm -f /tmp/fl-hw10.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
