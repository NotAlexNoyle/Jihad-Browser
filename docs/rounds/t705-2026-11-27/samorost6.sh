#!/bin/bash
# T-705 (2026-11-29): samorost-intro's minute with the start waiting 75 s after the bottle (buttons.sh: the scene comes
# 53-71 s after it; the 45 s left the first windows on the intro's film), each window pictured, Enyo; then the script in
# the three shells if Enyo's minute reacts. Queued after docs/rounds/t584-2026-11-27/h264x.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/h264x.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
curl -s -o /dev/null -w "8097 samorost page: %{http_code}\n" http://192.168.1.245:8097/title/samorost-intro
python3 -I tools/device/finger/flash/game-round.py enyo $D/plays6 --winshots --label s6 --only samorost-intro > $D/plays6.out 2>&1; tail -1 $D/plays6.out | cut -c1-200
if grep -q -E 'reacted +([4-9]|1[0-2])/12' $D/plays6.out; then
  python3 -I -B tools/device/finger/finger-run.py --round $D/whole6 --clock --with internet --only flash-title-samorost-intro > $D/whole6.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole6.out | cut -c1-300
fi
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
