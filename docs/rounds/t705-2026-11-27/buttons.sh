#!/bin/bash
# T-705 (2026-11-29): which of samorost's first-scene buttons answer after the intro (buttons/samorost-scene-buttons.test),
# in Enyo; the flash server (8097) restarted first if it is down. Queued after docs/rounds/t584-2026-11-27/sync4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/sync4.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
curl -s -o /dev/null -w "8097 samorost page: %{http_code}\n" http://192.168.1.245:8097/title/samorost-intro
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/buttons --round $D/buttons-run --clock > $D/buttons.out 2>&1
grep -E '^\[enyo\]' $D/buttons.out | cut -c1-120
grep -h -E 'WAIT ok .*differs|CHECK FAIL' $D/buttons-run/finger-enyo-samorost-scene-buttons.txt 2>/dev/null | cut -c1-160
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
