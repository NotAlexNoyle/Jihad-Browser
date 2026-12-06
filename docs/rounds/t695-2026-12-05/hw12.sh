#!/bin/bash
# T-718, hw12 (2026-12-06): which kinds of element a CSS rotation hides (suite9, jihad-rotate.html), Enyo, the video
# decoded in hardware and in software; the daemon's GPU lines of each kept. Queued behind T-584's probe 89.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe89.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for m in hw sw; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw12 --clock --merge --suite $D/suite9 --only $m-rotate > $D/hw12-$m.out 2>&1
  echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $D/hw12-$m.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-gpu\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 400 | gzip -c > /tmp/fl-hw12.gz\n" > $T/g.sh
  $DS -t 60 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-hw12.gz > $D/hw12-$m-gpu.txt.gz < /dev/null 2>/dev/null
done
printf 'rm -f /tmp/fl-hw12.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
