#!/bin/bash
# explore2 (2026-11-28): the first exploration stood 48 taps on the intro's asteroid: it waits on a tap of the bottle at the
# asteroid's top (0.5, 0.16), given in the start now. Queued after docs/rounds/t703-2026-11-27/handoff2.sh.
# T-705: which places of samorost's first scene (lyzar1) answer a tap. The intro waited out (47 s after the first tap),
# then a 5x5 grid of taps over the scene with a picture after every tap (--actshots, explore2.json laid over the play):
# the places whose picture changes make the play. Queued after docs/rounds/t703-2026-11-27/busy.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q "^exit" docs/rounds/t703-2026-11-27/handoff2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I tools/device/finger/flash/game-round.py enyo $D/explore2 --actshots --games $D/explore2.json --label ex2 --only samorost-intro > $D/explore2.out 2>&1; tail -1 $D/explore2.out | cut -c1-200
ls $D/explore2 | grep -c -- '-a[0-9]*\.jpg'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
