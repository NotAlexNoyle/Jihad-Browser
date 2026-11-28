#!/bin/bash
# T-705: which places of samorost's first scene (lyzar1) answer a tap. The intro waited out (47 s after the first tap),
# then a 5x5 grid of taps over the scene with a picture after every tap (--actshots, explore.json laid over the play):
# the places whose picture changes make the play. Queued after docs/rounds/t703-2026-11-27/busy.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/busy.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I tools/device/finger/flash/game-round.py enyo $D/explore --actshots --games $D/explore.json --label ex --only samorost-intro > $D/explore.out 2>&1; tail -1 $D/explore.out | cut -c1-200
ls $D/explore | grep -c -- '-a[0-9]*\.jpg'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
