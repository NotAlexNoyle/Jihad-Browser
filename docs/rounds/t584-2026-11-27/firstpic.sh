#!/bin/bash
# T-584 (2026-11-30): the first picture after a load, Mochi (then Enyo and Mojo once each beside it): suite9's
# first-key three times in Mochi, the daemon's stamped lines read after each run and paired by late-read.py.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun"
build/webos-oe/push-engine-update.sh --daemon-only mochi mojo > $D/firstpic-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push (mochi mojo): exit $r $(tail -1 $D/firstpic-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for run in mochi-1 mochi-2 mochi-3 enyo-1 mojo-1; do
  SH=${run%-*}; R=$D/firstpic-$run
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|plugin lane: not open|palm event' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 80\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite9 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-90)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-first-key.json $R-lines.txt 2>&1 | cut -c1-330
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
