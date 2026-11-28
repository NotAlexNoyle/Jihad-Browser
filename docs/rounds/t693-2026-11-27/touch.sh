#!/bin/bash
# T-693: the shells' image menus by touch, the first look: image-menu-touch-probe (and -link, on 8079's kinds page) in
# the three shells, each menu pictured on the whole screen to measure its entries for the touch scripts. The card JS of
# T-690..T-692 reached the device with t686's push (job 7).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/secrets.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
if ! ss -ltn 2>/dev/null | grep -q ':8079 '; then
  setsid nohup python3 -I render/goanna/test/jihad-image-server.py 8079 /tmp/jihad-image-server.log >/dev/null 2>&1 < /dev/null &
  sleep 3
fi
echo "server: $(ss -ltn | grep -c ':8079 ') listening"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --suite $D/suite --round $D/touch --clock > $D/touch.out 2>&1; tail -1 $D/touch.out
ls $D/touch/kept 2>/dev/null | head -20
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
