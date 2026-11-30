#!/bin/bash
# T-691, round 8 (2026-11-30): Mochi's card after its daemon is started again under it (suite8), twice, with the
# card's own [subscribe] lines beside each run: whether the system tells a subscriber its service went away.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[hold\\]\\|\\[subscribe\\]" | tail -12 | cut -c1-33,90-230\n' > $T/cardlog.sh
echo "$(date '+%F %T') begun"
for i in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus8-$i --clock --suite $D/suite8 > $D/menus8-$i.out 2>&1
  echo "run $i: $(grep -E '^\[mochi\].*: (pass|fail)' $D/menus8-$i.out | sed 's/ — .*//' | cut -c1-110)"
  $DS -t 40 $T/cardlog.sh > $D/menus8-$i-cardlog.txt 2>&1; sed 's/^/  /' $D/menus8-$i-cardlog.txt | tail -6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
