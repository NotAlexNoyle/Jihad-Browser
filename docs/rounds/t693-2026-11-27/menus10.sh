#!/bin/bash
# T-693, round 10 (2026-11-30): Mojo's hold that reached nothing in round 7 again: image-menu-page-hold six times (the
# script now shows the daemon's hold lines after it). Its other miss, image-menu-address (a page never asked of the
# test server: the network), is in round 11's sweep: its script now waits for the card's words, which the card of
# this round does not log yet.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
for i in 1 2 3 4 5 6; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/menus10-h$i --clock --only image-menu-page-hold > $D/menus10-h$i.out 2>&1
  echo "page-hold $i: $(grep -E '^\[mojo\].*: (pass|fail)' $D/menus10-h$i.out | sed 's/ — .*//' | cut -c1-110)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
